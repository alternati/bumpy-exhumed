# Porting Bumpy's Arcade Fantasy to modern systems

This page describes the native port of BUMPY.EXE: how it is built from the matched sources, what replaces the
assembly and the hardware, how it is compared with DOS, and what is not proved. The game's C is the same C the
DOS build compiles. Every assembly module has one hand-written C implementation. Fifteen sessions recorded in
DOS replay in the port with the same game state, the same palette and the same 256 KB of video memory as DOS
at every checkpoint, and on the sessions that check them the port writes the same bytes to the PC speaker, the
AdLib and the MPU-401 as DOS does. The Windows build plays the same sessions under Wine.

What the original does wrong, and the rules recovered from its code, are in `FINDINGS.md`. The coverage and
the proof of each routine are in the generated `docs/COVERAGE.md` and `docs/ROUTINES.md`.

## Contents

- [Goals and non-goals](#goals-and-non-goals)
- [One tree, two builds](#one-tree-two-builds)
- [The shared C](#the-shared-c)
- [Memory model and record layouts](#memory-model-and-record-layouts)
- [Far pointers and the DGROUP window](#far-pointers-and-the-dgroup-window)
- [The assembly](#the-assembly)
- [The routine fuzzing](#the-routine-fuzzing)
- [Odd behaviour the bytes force](#odd-behaviour-the-bytes-force)
- [The platform code](#the-platform-code)
- [Record and replay](#record-and-replay)
- [Sound](#sound)
- [The start-up menus](#the-start-up-menus)
- [Options and diagnostics](#options-and-diagnostics)
- [The Windows build](#the-windows-build)
- [Audits](#audits)
- [Traps for a maintainer](#traps-for-a-maintainer)
- [Limits and what is not proved](#limits-and-what-is-not-proved)
- [Milestones](#milestones)

## Goals and non-goals

The port runs the original game as it was: its 320 by 200 picture, its timing, its sound effects and music,
its menus and its mistakes. A fix to the original's behaviour is an option, off by default.

These are not goals:

- emulating the DOS executable. The port runs the game's C and hand-written C, and no original instruction. It
  does read tables and initial data out of the user's own BUMPY.EXE;
- shipping game data. Users bring their own copy, and neither the repository nor the packages hold any;
- changing a shared source in a way that changes BUMPY.EXE. `make check` keeps proving the DOS build.

## One tree, two builds

BUMPY.EXE links 40 sources: 14 C files and 26 assembly modules (Turbo C++ 1.01, compact model, and TASM 2.0).
There are no overlays and no EMS. The link takes no byte from the original EXE, so no data is left without a
source. The DOS build compiles all 40, and `make check` proves the link byte-identical to the original.

The port compiles 13 of the 14 C files with clang. The fourteenth, DISKIO.C, says `port: dos-only` in its head
comment, and `src/port/diskio.c` replaces it. The assembly is replaced by C under `src/port/sys`. The rest is
the runtime of [Exhume](https://github.com/abedegno/Exhume), compiled from its checkout: the window (SDL3),
the emulated VGA, the paragraph map and far heap, the register machine the routines are written on, the sound
mixer, record and replay, and the black box.

| Path | What is in it | Seen by the DOS build |
| --- | --- | --- |
| `src/game`, `src/sound/SFX.C`, `src/include` | the game's C and headers, shared by both builds | yes |
| `src/**/*.ASM`, `src/disk/DISKIO.C` | DOS only | yes |
| `src/include/hookgame.h`, `rpgame.h` | the replay hooks' original text and what a state dump holds | yes (`rpgame.h`: only the replay build) |
| `src/replay` | `RPSOUND.C` (the DOS side's port-write log; empty in the port) and `RPMENU.C` (the start-up menus in a replay) | only the replay build |
| `src/port/portgame.h`, `asmgame.h` | the game's bindings for the runtime | no |
| `src/port/diskio.c` | the game's file functions on the host's files | no |
| `src/port/sys` | the assembly modules in C, the glue table, the tick driver, the sound devices, the text screen, the port's main | no |
| `src/port/x86` | `dgwin.c` (the DGROUP window and the code blocks), `asmdata.c` (the assembly's variables), `dgmap.c` (where each C variable is in DGROUP), and an empty table of translated modules | no |
| `tools/fuzz` | the routine fuzzing's targets and its host program | no |
| `tests/replay` | the sessions and their golden digests | no |

`dgmap.c` is written by `tools/dgmap.py` and `asmdata.c` by `tools/asmdata.py`. Neither is edited by hand.

`src/port` is excluded from the DOS build. The other way round, a port-side macro in a shared source must be
the original text under Turbo C. So each change to a shared source is proved by the gate to cost no byte.
`make check` ends by compiling the port too: with SDL3 present it links it, and without SDL3 it compiles the
game's C and the port's own and links nothing. A fresh clone therefore passes (`tests/freshclone.sh`).

`make port` builds and links it. The program needs the game's folder and the user's BUMPY.EXE; the
[options](#options-and-diagnostics) say where it looks for them.

## The shared C

`bumpy.h`, which every C source includes first, includes the runtime's `portable.h`. Under Turbo C all its
names are the original types or text, and on the host they take the meaning the port needs. The changes to the
shared C, a little over 200 lines, are these:

- **Explicit widths.** 208 type specifiers became `int16`, `uint16`, `int32` or `uint32`, so that stored
  values are 16 or 32 bits wide and wrap as in DOS. `sound_dev` is `uint16`: it is compared with 8000h, which
  Turbo C takes as unsigned, and a signed 16-bit variable would never match on the host.
- **Promotion.** C on the host promotes 16-bit operands to 32 bits, so a result that is shifted, compared or
  divided before it is stored can differ. The audit of those places led to one cast, `(uint16)` in `pal_set`.
  The rest were read and stay within 16 bits: screen coordinates and sprite numbers.
- **Prototypes.** `video_mode_set` is declared old-style where it is called and with an `unsigned char` where
  it is defined. `OLDSTYLE` keeps that in DOS and gives the host one prototype. `GAME_MAIN` does the same for
  `main`, whose first parameter is a `char`.
- **Tables that were one only by layout.** Some of the path tables were read from one array into the next,
  which works because Turbo C puts them side by side. The sources now declare each as one array: 65 `struct
  s_path` records, and one step array each for paths 0, 1 and 2, whose steps run on. The bytes are the same.
  `PATHSTEP(path, step)` does it for the table of step handlers, read one past the end of its row.
- **Far pointers in records** the assembly also reads: `FARFIELD` and `FAR_PUT`, below.
- **A writable literal.** The password screen writes its letters into the literal `"AAAAAA"`: `WRITABLE_STR`.
- **An uninitialised local.** `STACK_JUNK_SET(blink, 0)` in the high-score name entry. In DOS the variable
  starts with whatever the stack held.
- **The replay hooks and checkpoints**, below.

## Memory model and record layouts

BUMPY is a compact-model program: code pointers are near, data pointers are far (4 bytes), `int` is 16 bits
and `long` is 32. The port has flat 64-bit pointers.

**Records.** `tools/layoutcheck.py` compares the 13 records of the headers under Turbo C and on the host.
Eight are identical, including the three laid over file data (`s_level`, `s_decor`, `s_pal`) and the two the
assembly reads (`s_obj`, `s_drawspr`). The other five (`s_anim`, `s_path`, `s_hs`, `s_animslot`, `fileent`)
hold pointers that only the C reads. Their size on the host differs from DOS, so code that sizes one of them
by hand goes wrong: the animation slots had to grow from DOS's 12 bytes to the host's 16.

**The files.** The game writes no file. It reads these, all in the user's folder:

| File | Layout |
| --- | --- |
| `Dn.BUM` | a 2-byte header, then 15 (three files: 12) records of 194 bytes: `struct s_level`. Three 8 by 6 grids of bytes (tiles, walls, items), then start cell, exit cell, item count and the monster's cell, path, turn and kind |
| `Dn.DEC` | a 2-byte header, then 15 records of 812 bytes: `struct s_decor`. 16 palette words (big-endian, `0RGB`, 3 bits a component), then the background's tile numbers |
| `Dn.PAV` | a 6-byte header, then 20 by 24 tiles of 16 by 8 pixels in four planes |
| `*.VEC` | 99 bytes (`struct s_pal`: a header, a 16-byte map, 16 RGB triples), then a 320 by 200 picture in four planes of 8,000 bytes |
| `BUMSPJEU.BIN`, `FLECHE.BIN` | sprite banks. In the first, big-endian offsets from 800h; each sprite has a 12-byte big-endian header (record count, flags, origin y and x, width in 4-pixel units, height), then pixels |
| `DDFNT2.CAR` | the font: first and last character, height, spacing, then a big-endian offset for each character |
| `BUMPY.MID`, `BUMPY.BNK` | a standard MIDI file, and the AdLib's instrument bank |
| `QUELDISK` | the disk's id, for the prompt to change disks |

**Sizes and packing.** The sizes in the game's file tables are capacities. Most files are packed and shorter
than their entry, and several raw ones are also a few bytes short. The game asks for the entry's size, takes
what the file gives, and unpacks in place. `diskio.c` keeps this, and it must accept a short read as DOS does.

**A packed file's header** is 12 big-endian bytes with an XOR check. `SCORE.VEC` is raw but starts with twelve
zero bytes, which pass the check; only the table of valid types rejects it. UNPACK's C keeps that table.

**Blocks from DOS** start at offset 0 of a paragraph. `sys/dosmem.c` gives its blocks the same form, because
the fix-up of a sprite bank builds pointers from the segment alone.

## Far pointers and the DGROUP window

The assembly names DGROUP's variables by offset and also indexes DGROUP with registers, so a mapping variable
by variable cannot work. The port keeps DGROUP as a 64 KB window at its DOS segment:

- Every access through a segment register that falls in DGROUP goes to `dgwin.c`. `dgmap.c` and the table in
  `asmdata.c` say which C object is at each offset; what is in neither comes from DGROUP's image, read from
  the user's EXE. So the game's C and the assembly's C read and write the same variables.
- **The assembly's own variables** are 188 named C objects (7,305 bytes) in `asmdata.c`, for the 16 assembly
  modules that own DGROUP data and had none in C. `tools/asmdata.py` writes them from the `.ASM` sources, and
  refuses when a size, an offset or a value disagrees with the exact link's map or the EXE. `make check` runs
  its `--check`. At start-up `dgwin.c` compares every object with the EXE and will not start on a difference.
- **Code blocks.** Some modules keep tables and state in their code segment. The port copies those segments
  (0000h, 0AB9h, 0C28h, 0CECh) from the user's EXE and applies the EXE's relocations to them and to DGROUP.
  They are data here: no byte of them is executed.
- **C pointers handed to the assembly** become a segment and an offset (`bumpy_far`): in DGROUP for one of its
  C objects, in the paragraph map for a block of memory.
- **Pointers inside shared records.** `struct s_obj` (the blit request) and `struct s_drawspr` hold far
  pointers that the assembly reads at DOS offsets. `FARFIELD` is `void *` under Turbo C and a packed 32-bit
  offset and segment in the port; `FAR_PUT(field, p)` stores one.

Huge-pointer arithmetic is in HUGEPTR's C (`sys/hugeptr.c`), which normalises pointers as the original does.
UNPACK normalises pointers into its own buffer in DGROUP, so any paragraph inside DGROUP must lead to the
window, not only DGROUP's own.

## The assembly

All 26 modules are original assembly; no compiler wrote them. They were first translated to C by a tool
(`tools/asm2c.py`), instruction by instruction, and then written by hand, one module at a time, with the
translation removed as each was proved. None is translated now: `src/port/asm2c_spec.py` names no module.

**One implementation per routine.** Each routine has a row in the glue table (`sys/glue.c` and `sys/*.glue`):
its DOS segment and offset, its C function and its name. A call from the game's C goes through
`sys/gfxentry.c`, `sys/sndentry.c` or `sys/input.c`, with the arguments on the emulated stack; a call from
assembly to assembly uses the same address as in DOS. Function pointers and jump tables hold DOS offsets, and
the table turns them into C. An address with no row stops the port.

| Module | C in `src/port/sys` | Glue rows |
| --- | --- | --- |
| SPRITES | `sprites.c` (entries, EGA/VGA handlers), `sprblit.c` (the EGA blitter), `sprcga.c`, `sprtdy.c` | 44 |
| MUSIC | `music.c` (the player), `musmpu.c` (MPU-401 and speaker), `musadlib.c` (AdLib) | 55 |
| GFXMODE | `gfxmode.c` | 37 |
| GFXTEXT | `gfxtext.c` | 29 |
| GFXRECT | `gfxrect.c` | 4 |
| GFXBLTMM, GFXBLTMP, GFXBLTPM, GFXBLTPP | `bltmm.c`, `bltmp.c`, `bltpm.c`, `bltpp.c` | 14, 13, 14, 13 |
| TIMER | `timerdrv.c` (`timer.c` is the port's own tick driver) | 29 |
| UNPACK | `unpack.c` | 6 |
| JOYKEY | `joykey.c` | 17 |
| SPEAKER | `speaker.c` | 12 |
| VSYNC | `vsync.c` | 5 |
| SNDMENU | `sndmenu.c` | 1 |
| BLITSTUB, GFXSTUBS, FARSTUBS | `blitstub.c`, `gfxstubs.c`, `farstubs.c` | 11, 14, 18 |

The other modules are small or not needed:

- HUGEPTR is `hugeptr.c`, compared with the original by the fuzzing like the rest.
- RANDOM is `random.c`, compared by `tools/fuzzrandom.py`: 3,000 cases, seeds and arbitrary states, identical.
- ANIMSLOT is data only (`animslot.c`). DOSMEM and its stubs are `dosmem.c`, on the runtime's far heap.
- MOUSE is an empty `mouse_init`: the game never reads the mouse.
- ASMPROBE is a check of the assembler and is not linked.

**What the C keeps.** The contract of a routine is all it leaves behind: registers, flags, memory, the words
below the stack pointer where a caller could see them, and the ports it writes, in order. So a routine's C
keeps odd results, such as a register nobody reads, wherever the comparison can see them.

**Self-modifying code** becomes data. SPRITES' three blitters, GFXRECT and the four page and memory blitters
write an opcode, an immediate or a jump target into their own loops. The C writes the same byte or word to the
code block at the same moment, reads it back where the original would execute it, and switches on it. A value
the original cannot write stops the port. The fuzzing compares the code blocks too, so a patch written a byte
off is caught even when the output is right.

**Six video modes.** The drivers are written for CGA, EGA, VGA, Tandy, MCGA and VGA256, and the game offers
only EGA and VGA, which share every handler but the palette's. The CGA and Tandy sprite handlers are in C and
are compared with the original by the fuzzing, but no player can reach them.

## The routine fuzzing

`make fuzz` (Exhume's `tools/fuzzasm.py`, with this game's targets in `tools/fuzz`) runs a routine twice on
the same generated input: the original's bytes, from the user's EXE, in the Unicorn x86 emulator, and the
port's C in a host program linked from the port. It then compares:

- the registers and the flags CF, PF, AF, ZF, SF, OF and DF;
- memory, including DGROUP, the code blocks and, for most targets, the stack below the final SP;
- every OUT, value for value and in order. IN is answered from a script or a fixed pattern, the same on both
  sides, and for the retrace status the reads are compared one for one too;
- for TIMER, the interrupt vector table, with DOS's set-vector and get-vector calls modelled on both sides,
  and interrupt frames: the int 8 handler is entered as an interrupt with channels due and ends at its `iret`.

The quick set is 365 routines and 72,840 cases, with no difference. `make fuzz FUZZ=--deep` takes many more
cases a routine. Each target was also shown to notice a mistake put in on purpose.

**The blitters on real video memory.** The fuzzing's screen is plain memory, so it cannot see the VGA's planes
and latches. `tests/bltvga.sh` covers that for the four page and memory blitters: 804 generated requests
(copy, or, and, xor, masked and masked-inverse, with random sizes, overlaps, flags and card state) were run by
the original's code on DOSBox-X's VGA in mode 0Dh, and are run by the port's C on the runtime's VGA.
Registers, card registers, latches, variables, patched opcodes and a checksum of every 4 KB of each plane
agree in all 804. The DOS results are committed, so the test needs no emulator.

**What proves each routine.** `docs/ROUTINES.md` lists the 336 rows of the glue table. The sessions reach 189,
the fuzzing alone reaches 146, and one is reached by neither, with its reason: `spr_mode_abort`, which prints
and ends the program in a video mode the game never sets. `tests/routinecov.sh` rebuilds that list from
coverage and fails on a routine nobody reaches and nobody explains, on an address with two rows, and on a
translated module.

## Odd behaviour the bytes force

The port reproduces what play can reach. `FINDINGS.md` has the evidence for each.

| In the original | Reached in play | In the port |
| --- | --- | --- |
| two cells of the shipped levels hold wall 15h, past the 20 entries the wall tables fill | yes | the tables keep their 32 entries, whose zeros give path 0 |
| `pal_set` leaves a stray bit 7 in green and blue | yes | the emulated DAC keeps 6 bits, as the card does, so it never shows |
| level palettes stop for good at the first level whose colour 14 is 0 | yes | reproduced |
| the title's wait counter seeds the copy-protection question | yes | reproduced; its 16-bit wrap comes from the explicit width |
| the name entry's cursor blinks from an uninitialised counter | yes | starts at 0, in the port and in the replay DOS build |
| the menu has no quit line | yes | reproduced |
| `file_open` returns a drive number as a handle after ten wrong disks | no: the files are in a folder | not reached |
| the unflipped packed-sprite loop tests the wrong register | no packed sprite is shipped | reproduced, and compared by the fuzzing |
| the CGA and Tandy handlers' mistakes | the modes cannot be chosen | reproduced in C |
| the rectangle queue has no bound, and its shift table is one entry short | no caller; the mode cannot be chosen | reproduced |
| the music driver's gaps (running status, late tempo, low notes, wide variable-length numbers) | not with the shipped song | reproduced, write for write; do not feed it other songs |
| `adlib_notes_off` reads one byte past its table for the ninth voice | yes | the table is in the code block, so the same byte follows it |

Where the original would run off into data or code, the C cannot follow. A sprite width far outside the
blitters' tables, or a patched jump to an unknown offset, stops the port with a message. No session does it.

## The platform code

- **The picture.** The game's code writes to the VGA's ports and memory as in DOS, and the runtime models the
  card in mode 0Dh: four planes, map mask, latches, write and read modes, the CRTC's start address, the
  palette registers and the DAC. The window shows what the CRT controller would.
- **The clock.** The original takes over the timer at 500 Hz and gives the ticks to six channels. Channel 1
  runs the tick counters, 50 a second, and the effects and the song run on others. `sys/timer.c` runs a tick
  as `timer_int8` does, through TIMER's C, always on the game's own thread. In play the number of ticks
  follows the host's clock, taken at the frame wait and at the game's polls of keys, joystick and music, since
  the title and the map wait without a frame wait. The channel that chains to the BIOS stays off.
- **The keyboard.** The game reads a table of held keys that its own int 9 handler fills. The window's key
  events fill the same table, in DGROUP.
- **Memory** is the far heap, in zeroed, paragraph-aligned blocks. **Files** are opened by the game's DOS
  names in the game's folder, as written or in lower case, and only for reading.
- **Text mode.** `sys/textmode.c` keeps the 80 by 25 screen of the two start-up menus, below.

## Record and replay

### What is caught

The game's C reads the outside world only by polling. Each poll is wrapped in a macro (`hookgame.h`) that is
the original text in the exact DOS build. In the replay DOS build and in the port it records what was read, or
returns what was recorded.

| Hook | What it catches |
| --- | --- |
| `KEY_DOWN`, `JOY_TEST` | every poll of a key (14 places) and of a joystick direction or button (10) |
| `MUSIC_PLAYING`, `MUSIC_DETECT` | whether the song still plays, and which devices answered |
| `VIDEO_MENU`, `SOUND_MENU` | the choices made in the two start-up menus, which read the keyboard inside assembly |
| `CHECKPOINT(n)` | nothing: it marks where both builds dump their state |

Besides the game's own files, nothing else comes in. The game never reads the mouse, the date or the time, and
its random numbers are seeded only from the title screen's wait counter, which follows from the polls. Equal
polls therefore mean equal play. A recording is one stream of runs (a count and a value), so a session with no
sound is a few kilobytes.

**The ticks.** A replay cannot follow a clock. Under record and replay the port's timer ticks 500 times in
every 70 frame waits, evenly spread, and once in every 41 polls of the music while the title waits. So every
timer handler runs at the same place in the game each time.

### What is compared

At each checkpoint both builds write a dump: the video mode, sound device, world, level, lives and the ball's
state; the score; the board; the random number generator's three words; the null-pointer area; the calls made
on each stream; the palette; the CRTC registers; and the four planes of video memory. The checkpoints are the
title (1), the world map (2), a level set up (3), the game over (4), the two start-up menus (5 and 6, with
their text screen in place of the video memory), and the end of the session.

A **golden** is the digest of every section of every dump, made by the replay DOS build from the recording,
twice, with the two required to be identical. Goldens hold no picture. `make golden` makes them again in
DOSBox-X. `make verify` (and `tests/portverify.sh`) replays every session in the port against its golden, with
no emulator.

The recordings were made in js-dos and the goldens in DOSBox-X. The port has been compared with replays in
both, and they agree. The recordings hold inputs and driver answers, nothing written into the game's memory.

### The sessions

| Session | What it reaches | Dumps |
| --- | --- | --- |
| `first` | title, menu, world map, world 1's first level | 4 |
| `screens` | the high-score table, the speed option, leaving the game from the map | 4 |
| `play` | a minute of play, with lives lost | 7 |
| `lives` | the password screen with a wrong password, then five level set-ups | 12 |
| `long` | nine rounds of play to the game over, the high-score entry (1,250 points), a new game | 24 |
| `world2` | a password, the copy-protection question answered, world 2's map and first level | 4 |
| `speaker`, `adlib`, `mpu` | a level with moves, on each sound device | 5 each |
| `titlemusic` | a minute of the title's music on the AdLib | 2 |
| `ega` | EGA in place of VGA: the other palette code | 5 |
| `menus` | both start-up menus run, not skipped: VGA, no sound | 4 |
| `menus_ega_spk`, `menus_adlib`, `menus_ega_mpu` | the menus' other choices | 4 each |

### What verify proves, and what it does not

It proves that the shared C and the replacements the session reaches leave the same state and the same screen
as DOS at those moments. It does not compare the timer's own state (tick counters, channel accumulators, the
speaker effects' variables), since DOS's timer ticks elsewhere, nor what the sound devices are sent, which has
a test of its own. A difference that is gone by the next checkpoint passes,
and so does one drawn after the last: with the text `GAME OVER` changed, every session still passes, and it is
`make check` that sees it.

### The black box

Every plain run records itself, so that a player's crash can be replayed: `recordings/STAMP/RECORD.OUT` in the
home folder, newest five kept. `--no-recording` turns it off. To replay one:

```sh
bumpyport --data GAME --home OUT --replay recordings/STAMP/RECORD.OUT
```

`tests/blackbox.sh` checks that a session leaves one whole recording that replays to the same state twice,
that a crash on the game's thread still leaves a whole one, and that old ones are pruned. Black-box recordings
have not been tried in DOS.

## Sound

The game has its own drivers, not a library's. MUSIC plays a MIDI file through an MPU-401 in UART mode, an
AdLib or the PC speaker, and SPEAKER makes three kinds of speaker effect. Their C writes the same ports as the
original, and `sys/sound.c` is the hardware behind them:

- **PC speaker** (42h, 43h, 61h): a square wave of 1193182 / divisor Hz while port 61h's low two bits allow
  it.
- **AdLib** (388h, 389h): Nuked OPL3 (LGPL-2.1), fetched by `make setup-sound` and never committed. Without it
  the port builds and the AdLib is silent. The status port answers the driver's timer test, so it is detected.
- **MPU-401** (330h, 331h): always ready, and acknowledges reset and UART mode. Its MIDI bytes go to the
  runtime, which plays them only with libmt32emu and the user's own MT-32 ROMs. This project has not built it
  with libmt32emu, so the MT-32 is silent.

The devices' clock is the game's tick, 2 ms, so what is heard does not depend on the host's jitter.

**The test.** `tests/portsound.sh` replays four sessions in DOS and in the port, logs every write to those
ports on both sides, and compares them device by device, write for write. All are identical:

| Session | Device | Writes |
| --- | --- | --- |
| `speaker` | PC speaker | 8,290 |
| `adlib` | AdLib | 6,342 |
| `mpu` | MPU-401 | 9,045 |
| `titlemusic` | AdLib | 18,798 |

DOS here is js-dos, in a headless Chrome. On a bare Ubuntu that Chrome lacks libraries, and the test says only
"DOS left no port-write log"; [BUILDING.md](../../docs/BUILDING.md) has the packages.

For this DOS has to tick as the port does. With `RPSOUND` set, the replay DOS build masks the timer interrupt,
calls the original's int 8 handler from the frame wait by the port's rule, and single-steps the sound calls
with the trap flag to log each OUT (`src/replay/RPSOUND.C`). Two details matter when reading a log. Port 61h
is compared on its low four bits, since the upper four are read-only on an AT and a read-modify-write carries
them along. Commands for the timer's channels 0 and 1 are left out. In the port, `BUMPY_PORTLOG=FILE` writes
the log and `tools/portlog.py` compares two.

## The start-up menus

The game starts with two text-mode menus: the video mode (F2 EGA, F3 VGA), then the sound device (F5 none, F6
PC speaker, F7 AdLib, F8 MPU-401). They run inside assembly, set mode 3 through the BIOS and print with DOS.

The port models those calls on an 80 by 25 buffer of characters and attributes, and shows it at 640 by 400
with the 16 text colours. The font is Spleen 8x16 (BSD 2-Clause), not IBM's, so the layout is the original's
and the letter shapes are not. When the game sets a graphics mode the window goes back to the VGA.

- An ordinary replay runs neither menu and takes the choice from the recording.
- The four `menus` sessions set `BUMPY_MENUS`: both builds run the menus with the recorded choice's key held
  down (`src/replay/RPMENU.C`), and the text screen after each is compared with DOS.
- `tests/textmenu.sh` compares a picture of the window, cell by cell, with the text the menu printed, for both
  menus, in the Linux build and in the Windows build under Wine.

## Options and diagnostics

| Option | What it does |
| --- | --- |
| `--data DIR` | the game's folder. BUMPY.EXE is looked for in it, then in the folder above |
| `--exe FILE` | the user's BUMPY.EXE, when it is elsewhere |
| `--home DIR` | where the recordings go; the working folder otherwise |
| `--check-files` | before starting, look for the 47 files the game can open; name the missing ones and exit with 4 |
| `--skip-protection` | enter world 2 and later without the copy-protection question |
| `--no-audio`, `--audio-wav FILE` | no sound device; write the sound to a WAV file |
| `--no-recording` | no black box |
| `--record`, `--replay FILE` | record a session; replay one |
| `--hidden`, `--exit-after`, `--exit-on-halt`, `--shot PATH`, `--shot-after MS`, `--input-script FILE`, `-v` | for tests: no window, stopping, screenshots, [scripted keys](#scripted-keys), a log |

With no option the program looks for a folder `game` beside itself holding BUMPY.EXE, and says where to put it
when there is none. `BUMPY_DATA` and `BUMPY_EXE` in the environment name the folder and the EXE too.

### Scripted keys

`--input-script FILE` presses keys at set times, for a test with nobody at the keyboard. The file has one event a
line: milliseconds from the start, `down` or `up`, and the key. `#` starts a comment. This one chooses VGA and the
PC speaker in the two start-up menus, then goes through the title and the main menu to the map of world 1:

```
1000 down F3
1200 up F3
3000 down F6
3200 up F6
5000 down space
5300 up space
7000 down enter
7300 up enter
```

```sh
bumpyport --hidden --no-recording --data GAME --input-script FILE --shot PATH --shot-after 9000 --exit-after 10000
```

- The keys are the letters, the digits, `f1` to `f12`, `up`, `down`, `left`, `right`, `space`, `enter`, `esc`, `tab`,
  `backspace`, `shift`, `ctrl`, `alt` and a few more, in capitals or not. An unknown one stops the program with its line.
- **Hold each key**, a fifth of a second or more. The runtime also has `key`, which presses and releases at once: this
  game polls the keys and does not see it.
- The runtime's other events (the pointer, a test's crash) are in the head of its `port/sys/inscript.c`. This game
  does not read the pointer.

**`--check-files`.** The list (`sys/datafiles.c`) is generated by `tools/datafiles.py` from the game's own
file tables and calls. Files that are in the tables but never opened are not on it.

**`--skip-protection`.** A right answer leaves more behind than a flag: the question seeds the random numbers
and draws from them until it has a platform to ask about. The option makes the same seed and the same draws at
the moment the question would have come, once a run, so later play draws the same numbers either way.

`tests/gameopts.sh` proves both options. It checks that the list is what the sources give and that no session
opens a file outside it, takes two files away and expects both named, and compares the generator's state with
the question answered and skipped, for both ways into a later world: a password and a finished world.

Diagnostics in the environment: `BUMPY_PORTLOG=FILE` (sound port writes), `BUMPY_TICKS=1` (the ticks),
`BUMPY_DGWATCH=OFFSET` (writes to a DGROUP offset), `BUMPY_DISKTRACE` (files opened), `BUMPY_RNDTRACE` (the
random generator), `BUMPY_SNDTRACE` (the device the menu stored).

## The Windows build

The Windows program is cross-compiled on Linux: clang with `--target=x86_64-w64-mingw32`, MinGW-w64's headers
and C runtime, and SDL3's MinGW package. `tools/setup-win.sh` checks the tools, fetches SDL3 by its checksum
and writes the build's configuration.

`tests/winverify.sh` builds it and replays the sessions in it under Wine, against the same goldens as Linux.
`tools/winpack.sh` makes the players' folder and zip: the program with its icon (an original drawing), SDL3
and winpthread, the licences, a README and an empty `game` folder. It refuses any other file, so no game data
can get in. The game goes in that subfolder because the port cannot sit beside BUMPY.EXE: Windows ignores
case, and the port is called `bumpy.exe`.

One host difference matters: the C library opens files in text mode by default, which drops carriage returns
and stops at a 1Ah byte. `diskio.c` opens in binary mode.

## Audits

`make test` holds the fast checks, and an installed pre-push hook can run it (`make hooks HOOK="make test"`):
the gate, the port build, the quick fuzzing, and the tests portverify, hostaudit, blackbox, winverify,
textmenu, gameopts, bltvga and freshclone. `make test-full` adds the goldens from DOS, portasan, portsound,
the deep fuzzing and routinecov.

- **Sanitizers.** `tests/portasan.sh` replays the sessions in a build with AddressSanitizer and UBSan and
  compares the dumps with the plain build's. The one report the sessions gave was the step-handler table read
  one past its row, now written as a flat index. None is left.
- **String literals.** `tests/hostaudit.sh` runs clang over the game's C with `-Wwrite-strings`. It finds 55
  places where a literal reaches a `char *`, each read by hand and listed; a new one fails the test. Three
  were real: the password's letters, the world's digit written into three file names, and the high-score
  names. The port gives the last two storage of their own at start-up.
- **Null pointers and uninitialised locals.** The same test runs clang's static analyzer: no null dereference,
  and one uninitialised local, the name entry's blink counter. In DOS, the replays of the first nine sessions
  leave DS:0 and the interrupt vectors untouched, and the start-up code's null-pointer checksum stays right.
- **Compared words.** clang's always-false comparison warnings found `sound_dev`'s signedness.
- **Data on the host.** At start-up the port checks the assembly's variables against the EXE (above).
- **The routine comparisons as an audit of the port.** They found three faults, now fixed: the emulated VGA
  had no read mode 1 (colour compare), a timer trampoline pushed its flags with interrupts enabled, and the
  emulated flags had no PF or AF, which the music code pushes on the stack.

## Traps for a maintainer

**In the game's code**

- A table may be one table only because Turbo C laid its pieces out in order. If you split or move one, the
  host reads something else. Run the sanitizer build after touching the path or animation tables.
- Do not size a record that holds pointers by hand: it is larger on the host.
- Literals given to a `char *` may be written. `hostaudit.sh` tells you when a new one appears.
- Code between two waits may depend on the timer. A loop that only polls gets its ticks from the poll: a new
  polling loop with no frame wait needs a tick rule, in `timer.c` and in `RPSOUND.C` alike, or the music stops
  under replay.
- Declare functions that only one build has in that build's own headers. The header pass that a rename runs
  moves stray declarations into the shared headers; `make check` ends by checking that the pass changes
  nothing.
- Take variable names from the shared tools' name table, never as quoted text, so that `make rename` reaches
  them.

**In the replays**

- Any change to `src/replay`, the hooks or a shared source changes the replay DOS build. The digests should
  not change; make the goldens again and see that they do not.
- The replay DOS build runs with almost no free heap. `RPSOUND.C` writes through a DOS handle because `fopen`
  can fail for want of memory.
- A session that needs an environment variable names it under `[replay.session_env]` in `exhume.toml`;
  replaying it without it diverges at the first checkpoint.
- A recording made without the menus' hook, or a black-box one, is not a golden session. Record a new one.

**In the fuzzing**

- The fuzz host is built with the port: rebuild before fuzzing a change.
- State must be put back between cases on both sides. A write into memory the host does not restore shows up
  as a difference in some later, innocent routine. When a routine fails in the whole set and passes alone,
  look at the targets before it.
- The scratch and stack segments (E000h and F000h) are one block, as linear memory is, because a blit can
  cross.
- Unicorn keeps code it has already translated. A case that writes into code can run stale bytes, so the tool
  drops those translations. `fuzzasm.py --audit-code` reports cases that run code their own input changed; use
  it when a generator changes.
- A generator must respect what the routine assumes. The song player's loop has no bound, so a generated song
  whose live-track count is wrong, or whose tracks have no end, never returns, in DOS either.
- A corrupted packed file can make the original write over its own code and then run it. C cannot follow, and
  the tool counts such cases without comparing them.
- A mistake put in on purpose must return: one that loops forever hangs the host instead of failing.

## Limits and what is not proved

- **The sessions cover part of the game.** They play in worlds 1 and 2 only and never reach the ending.
  `docs/COVERAGE.md` has 69.2% of the shared C's lines and lists the functions nothing reaches: the lift and
  the teleport, being caught, the password shown after a world, the ending, and others. These are the same C
  as in DOS, compiled for the host, but no comparison has run them. Joystick play has no session.
- **A routine reached only by the fuzzing** (146 of 336) is proved on generated inputs, not in play. The
  set-up a generator refuses is not covered.
- **The deep fuzzing** has not been finished over all the targets with the present tools. The longest attempt
  did 201 of 365 with no difference.
- **DOS here is an emulator**: DOSBox-X and js-dos for the sessions, DOSBox-X's S3 VGA for the blitters, and
  Unicorn with DOS's calls modelled for the routines. Nothing was compared with a real PC or a real EGA card.
- **The sprites on the real VGA.** `bltvga.sh` covers the four page and memory blitters, not the sprite
  blitter, whose use of planes and latches only the sessions prove. Its second mode is never used by the game,
  and a skipped latch read in it would not be noticed.
- **The sound** is proved up to the port writes. How the emulated chips sound has not been compared with DOS
  or with hardware, and the MT-32 has not been heard.
- **Timing in play** follows the host's clock and is not compared: a replay has its own tick rule.
- **Windows** is proved under Wine. The program has been played on Windows itself, but verifying the sessions
  there is still open.
- **Hosts.** The port is proved on x86-64. Integer division by zero traps there and does not on arm64; the one
  divide without a guard, in the song's timer, is out of the shipped song's reach.
- **Coverage** is measured on the Linux build.

## Milestones

| Milestone | What it met |
| --- | --- |
| M1. Measure | the game's C compiled for the host with its errors counted; the audits of widths, promotion and record layouts; the DOS build still exact with `portable.h` in every source |
| M2. Compile and link | the shared-source changes above, each proved by the gate; the port linked with stubs for the assembly and reached the first of them |
| M3. Platform and replay | the window, memory, files and keyboard; the replay hooks and the replay DOS build; two DOS replays of one session byte-identical |
| M4. The assembly | the assembly in C, by translation at first; the DGROUP window and far-pointer fields; the title drawn; the first session replayed with every dump and screen identical to DOS |
| M5. Sound | the 500 Hz tick; the three devices; the port writes identical to DOS's, write for write, for each device. The MT-32's sound is open |
| M6. Accuracy tests | goldens from DOS for every session; the sanitizers, null-pointer and literal audits; the black box; `make test` |
| M7. Readable C, a second host | every assembly module in hand-written C, one implementation a routine, each routine reached by the sessions or the fuzzing or listed with its reason; the Windows build |
| M8. Options | not done beyond the two player options: the fixes of the original's mistakes, each off by default and with a session of its own, and perhaps working CGA and Tandy modes |

A CGA experiment for M8 is known to need more than a fix. With the CGA list walker's wrong return corrected,
the game plays in that mode, but nothing appears on the screen.
