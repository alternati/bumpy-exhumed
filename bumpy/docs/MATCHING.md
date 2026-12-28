# Matching

`BUMPY.EXE` is rebuilt byte for byte from the sources in `src/` with Turbo C++ 1.01, TASM 2.0 and TLINK. This
file says which options each source needs and how that is known, what the compiler and the assembler do that
shaped the sources, where one original file ends and the next begins, and what the match does not prove.
[LINKING.md](LINKING.md) covers the link and [MAP.md](MAP.md) the layout and the names.

Addresses in `_TEXT` are offsets in the program's first segment. `DS:` addresses are offsets in DGROUP. All
are hexadecimal.

## The compiler

Turbo C++ 1.01, compact model (near code, far data), stack checking on in the game's own files.

| Fact | Evidence |
| --- | --- |
| Turbo C++ of 1990 | The start-up module's string `Turbo C++ - Copyright 1990 Borland Intl.` at DS:0004 |
| Compact model (`-mc`) | C0C.OBJ and CC.LIB's modules appear byte for byte; CS.LIB accounts for far fewer |
| | One function compiled with `-ms` is 1 byte short: it loads a near pointer |
| Stack checking (`-N`) | Every game function begins `cmp [__stklen],sp; ja; call N_OVERFLOW@` |
| | Without the switch one 26-byte function is 9 bytes short |
| No `-1` | Constants are pushed as `mov ax,imm; push ax`, never as `push imm` |
| 1.01, not its neighbours | On `DISKIO.C`, TC++ 1.00 is 3 bytes off; TC 1.5, 2.01 and BC++ 2.0 are far off |

The fingerprint was three functions from separate parts of `_TEXT` that matched whole: `ball_keep_rect`
(138C), `mon_cell_up` (5025) and `cell_get_tile` (6BB5).

`-G` and `-O` are in every C source's options because the code matches with them. They changed nothing in the
functions used for the fingerprint, so neither is proved nor ruled out. TC++ 3.0 and BC++ 3.x were not tested.

### Options by source

Each source names its options in the `opts:` comment near its top, and the build uses that line.

| Sources | Options | Evidence |
| --- | --- | --- |
| `STARTUP` | `-mc -G -O -N -Z` | `disk_swap_prompt` is 104h bytes with `-Z`, 154h without |
| The other C sources with code, and `GLOBALS` | `-mc -G -O -N -Z` | They match whole with these options |
| `GAMEDAT1`, `GAMEDAT2` | `-mc -G -O -N` | Data only: no code to test the switches |
| `DISKIO` | `-mc -G -O -k-` | No stack checks; without `-k-` 688 of 1041 bytes match |
| Every assembly source | `/ml` | Case-sensitive names |

- **`-Z`** suppresses reloads of a register that already holds the value. The recorded test that needs it is
  the one in `STARTUP.C`.
- **`-k-`** leaves out the standard stack frame where a function does not need one, as at 721D in `DISKIO.C`.
- **`DISKIO.C` is the only C source without `-N`.** That difference in options is itself evidence that it was
  a separate file.

### `#pragma option -a` in GAME.C

`GAME.C` switches word alignment on after `board_draw_bg` and leaves it on to its end.

- **What needs it:** `menu_run`'s jump table follows one 00 pad byte, and the local initialisers of
  `copy_protect` are word-aligned in `_DATA`. Both come out only with `-a`.
- **What forbids it for the whole file:** `board_draw_bg` comes out wrong under `-a`, as does `sfx_out`, now
  in `SFX.C`.
- **What is not known:** whether the original switched in the middle of the file. It is not a file boundary:
  in a file that starts right after `board_draw_bg` the pad does not appear, and the local initialisers on
  both sides of the switch are in one block (see [the evidence](#what-holds-gamec-together)).

`BALLMOVE.C`, `MONSTER.C`, `GFXSETUP.C` and `HISCORE.C` begin their code with the same pragma, because it was
in force where their code stood in `GAME.C`. `STEPS.C`, `PATHSTEP.C`, `BOARDFX.C` and `SFX.C` do not have it.

## What Turbo C does with names: the order of `_BSS`

**Turbo C does not place uninitialised variables in the order they are declared. It places them by a key of
their names.** Renaming a variable can therefore move it, and every variable after it, and change the operands
of all the code that uses them.

- **Order:** ascending key. The key is a 10-bit number made from the name without its leading underscore:
  `(first + 256 * second + 8 * next_to_last + 64 * length) mod 1024`, on character codes and the length.
  `profiles/borland-tc101/bssorder.py` in Exhume computes it.
- **Alignment:** anything wider than a byte goes at an even offset.
- **Ties:** variables with equal keys keep the order of *first sight*, which is the first declaration the
  compiler reads. An `extern` in an included header counts; the order of the definitions does not. Test
  compiles settled this: with `extern unsigned char dying_cnt;` first, `int line_save0; unsigned char
  dying_cnt;` puts `dying_cnt` at offset 0; without that line it puts `line_save0` there.
- **Tags count too.** A `struct` tag can enter a tie with a function or a variable, so renaming a structure or
  moving a declaration between headers can also reorder a tie.

Initialised data is different: it is laid out in definition order, so an initialised table can take any name.
So can a local, a parameter, a structure member, or a variable in an assembly module.

### The order in GLOBALS.C

`GLOBALS.C` holds the game's one block of variables: 141 of them at DS:791A-A1B3. The order in memory is not
the order written there.

- **The names are fitted.** No original variable name is known. Each name was chosen for its meaning and then
  shaped until its key kept the variable's place. That is where prefixes and suffixes such as `the_`, `cur_`,
  `b_`, `s_` and `_no0` come from. They carry no meaning of their own.
- **The room is small.** Many places admit only a few keys and some admit exactly one, so a more natural name
  often does not exist.
- **What the order does say:** the original's names had keys in this order. It says nothing about which file
  defined the variables, because the whole block is sorted by the hash.
- **Fillers.** Variables that no code refers to still take up room and are defined to keep it.

`STARTUP.C` has its own block (74 variables from DS:6BBA) and `DISKIO.C` three variables at DS:A1B4. The same
rule applies to both.

### Renaming safely

Use `make rename R=FILE.tsv`, with one `old<TAB>new` pair on each line. It renames in the sources and in the
tables that hold names, regenerates the headers and the target tables, and runs the gate. If a step fails it
puts the tree back.

To look for a name that fits, `bssorder.py --fit FILE.C OLD WORD...` (or `--fit-wide`) lists forms of the
words that keep the variable's place, and `--check FILE.C OLD=NEW ...` says whether a set of renames keeps the
order. Some names fit only together.

`make check` guards the order in three ways: verification compares every reference with `symbols.tsv`,
`map/bss.tsv` pins the address of each public `_BSS` variable, and `map/ties.json` records the groups of names
whose order depends on a tie. A change in the ties is not always wrong. When only that step fails and the
exact link is identical, `make ties` records the new list.

## Other compiler behaviour that shows in the sources

- **Local initialisers.** `char tab[] = {...}` inside a function is stored in the file's `_DATA` and copied to
  the stack on entry by the library's `N_SCOPY@`. The compiler emits these in the order of the functions,
  after the file's tables, and all the file's strings after them. This is the best evidence there is for file
  boundaries here.
- **Three `goto` constructions are kept**, in `game_run`, `tileanim_start` and `wallanim_start`. The original
  jumps back into its loops in ways that no structured form tried could reproduce.
- **`video_mode_set` is declared two ways on purpose.** `STARTUP.C` uses an old-style declaration without a
  parameter type, so the call passes a word. With the prototype `(unsigned char)`, 18 bytes of `main` differ.
- **`file_read` returns `long`.** Its callers in `GAME.C` keep the result in DX:AX. Declaring it `int` changed
  eight functions.
- **Tests on a byte.** `if (!x)` on an `unsigned char` gives `mov al; mov ah,0; or ax,ax`, while `x == 0`
  gives `cmp byte ptr`. They are not interchangeable.
- **Enums are free where they fit.** The video modes and the joystick bits are enums with the same bytes as
  the numbers. The sound devices stay `#define`, because 8000h is not a value an `int` enum can hold.

### Far pointers

- A plain `char *` in this model is far. The C code uses no `huge` pointer.
- Pointer arithmetic past a segment is done by hand. `DISKIO.C` moves its pointer by adding to the offset and
  adding 1000h to the segment on a carry. The assembly works with normalised pointers (offset 0 to 15) through
  `HUGEPTR.ASM`.

## The assembler

TASM 2.0, single pass, 8086 mode, `JUMPS` on, names case-sensitive.

- **`JUMPS`:** a forward conditional jump written without `short` reserves five bytes. When the target is
  near, TASM fills the unused three with `nop`. The last routine of segment 0C28 has one such jump, and
  without `JUMPS` it is 3 bytes short. MASM 5.1 cannot lengthen a conditional jump, so it never leaves that
  padding. `ASMPROBE.ASM` is that routine alone, kept as the proof; it is not linked.
- **`short` is a fact.** Where the original has no padding the source says `short`. Dropping it adds bytes.

### Conventions in the assembly sources

- **Far externs are declared outside `.code` and `.data`.** Inside `.code`, TASM takes a call to one as a call
  within the segment. Inside `.data`, it frames the name by DGROUP: the bytes are the same, but the linker
  reports a fixup overflow.
- **STRUC fields have types.** Where the code reads one byte of a word field, or stores a far pointer in two
  halves, the source must say `byte ptr` or `word ptr`. The bytes do not change.
- **Jump tables are written with labels**, as `dw offset label`. The linker adds the module's place in its
  segment, which gives the original's near offsets.

### Data among the code

A disassembler reads these as instructions. They are data:

| Where | What |
| --- | --- |
| `GFXMODE`, +590 in segment 0AB9 | `bit_reverse_table`, a table of bytes |
| `SPRITES`, about +11E9 | a table |
| `MUSIC`, from 80CC | the player's work area, about 1.2 KB, inside `_TEXT` |
| `JOYKEY`, 7A6D-7A75 | variables addressed through CS |
| `SPEAKER`, 9788-97A1 | variables addressed through CS |

The code also changes itself. The rectangle fill and the blits store an opcode (`and`, `or`, `xor`, two
`nop`s, `not ax`) into their own loops to select the drawing operation. Those are the `OPC_` constants.

## Which source files are original

The program has no debug records and no other build is known, so nothing gives the original file list. Every
source has a `Boundary:` comment that says whether its limits are proved by the bytes or chosen here.

The evidence that can prove a boundary:

- **Data.** Each C file has its own `_DATA` (tables, then local initialisers, then strings) and its own sorted
  `_BSS`. Two such blocks mean two files.
- **Options.** Code that needs different switches was compiled apart.
- **Padding.** The linker aligns an assembly module's code to a word in `_TEXT`, and the seven modules of
  segment 0AB9 to a paragraph. A zero byte between two routines marks a module's end. A module that happened
  to end on the boundary leaves no mark, so a file taken as one here could hold more than one.
- **A segment of its own.** Seven of the far code segments hold one assembly module each.

### Boundaries in the C code

| Source | Code | Start | End |
| --- | --- | --- | --- |
| `STARTUP.C` | 0203-0BF8 | proved: follows C0C.OBJ | proved: own `_DATA` and `_BSS` |
| `GLOBALS.C` | none | chosen | chosen |
| `GAME.C` | 0BF9-4262 | proved: own `_DATA` | chosen, at `ball_set_path` |
| `BALLMOVE.C`, `MONSTER.C` | 4263-4B4D, 4B4E-5180 | chosen | chosen |
| `GFXSETUP.C`, `HISCORE.C` | 5181-5680, 5681-5C86 | chosen | chosen |
| `STEPS.C` | 5C87-6304 | open, see below | chosen, at `step_kill_sound` |
| `PATHSTEP.C`, `BOARDFX.C` | 6305-695D, 695E-6DE2 | chosen | chosen |
| `SFX.C` | 6DE3-711E | chosen | proved: pad byte at 711F |
| `DISKIO.C` | 7120-7530 | proved: options, own data | proved: pad byte at 7531 |

**`STARTUP.C` and `GAME.C` are two files.** `STARTUP.C` has data at DS:0090-0639 and variables from DS:6BBA;
`GAME.C` has data at DS:063A-135A and uses the variables from DS:791A. The cut is at 0BF9 because functions
just before it still use the first file's data, and `level_setup` at 0BF9 and `game_run` after it use the
second block.

**The range 0BF9-711E held at least two C files.** There are two `_DATA` blocks, each with its own strings at
the end: DS:063A-135A and DS:135C-25AC. `copy_protect` (4015) uses the strings of the first. `password_input`
(5C87) copies a local initialiser from the end of the second, just before that block's strings. So the cut
between the two is after `copy_protect` and not after `password_input`: somewhere from 4263 to 5C87. No byte
depends on where, because no function in that range has a string, a local initialiser or a table of its own.

### What holds GAME.C together

- **Local initialisers.** Those of `password_show`, `password_enter`, `gameover_show`, `menu_run` and
  `copy_protect` lie together at DS:119E-11E5, in code order, before the strings of all of them. One object
  emitted them, so those five functions and everything between them were one file. A test build without the
  functions after `board_draw_bg` put the strings 34h bytes early, the size of the missing initialisers.
- **The tables belong to it as well.** The tables that hold file names point to strings in that same pool,
  after the initialisers. Moving the tables to a file of their own was tried and does not reproduce the data.

### Split from GAME.C

Everything after `copy_protect` owns no data, so it can be compiled apart without a change in the linked
program. `BALLMOVE.C`, `MONSTER.C`, `GFXSETUP.C` and `HISCORE.C` were split off that way.

- The exact link is identical after each cut. That proves the cut is *allowed*, not that the original had it.
- The boundaries are by subject and are ours. In the original this code was in the first file, in the second,
  or in both.

`GLOBALS.C` was split off too: the variables are an object without code or initialised data, linked just
before `GAME.C`. The bytes prove one `_BSS` block for all the C code of 0BF9-711E and say nothing about the
file that defined it. The original may have defined its variables in either of its two files.

### Split from STEPS.C

`STEPS.C` keeps `password_input` and the data block DS:135C-25AC: the passwords, the ball's and the monster's
paths. After `password_input` nothing owns data, so `PATHSTEP.C`, `BOARDFX.C` and `SFX.C` were cut off on the
same terms: allowed by the bytes, chosen by subject. All three are taken as code of the original's second
file, which ran to 711E.

### The data-only files

`GAMEDAT1.C` (DS:25AE-37BD), `GAMEDAT2.C` (DS:37BE-4C3F) and `ANIMSLOT.ASM` (DS:4C40-4CE5) are not proved as
files. Their limits come from where the pointer tables point, and nothing in the bytes confirms or denies
them: they could be one original file or several. One thing is proved: a module with an empty, word-aligned
`_TEXT` stood just before `DISKIO.C`, because of the pad byte at 711F. Every Borland compiler tested aligns
`_TEXT` to a byte, and TASM's `.model` aligns it to a word, so that module was taken as assembly. That it is
the one with this data is a choice: either of the other two in that role links the same.

### Boundaries in the assembly

| Source | Code | Boundary |
| --- | --- | --- |
| `JOYKEY` | 7532-7B48 | proved: pads at 7531 and 7B49 |
| `GFXSTUBS`, `TIMER` | 7B4A-7C01, 7C02-808C | outer limits proved (pads at 7B49, 808D), the cut chosen |
| `MEMSTUBS` | 808E-80AA | proved: pads at 808D and 80AB |
| `MUSIC` | 80AC-927B | proved: pad at 80AB, zeros at 9272-927B |
| `MOUSE`, `PTRSTUBS` | 927C-935B, 935C-93B6 | outer limits proved (pad at 93B7), the cut chosen |
| `BLITSTUB`, `SPEAKER` | 93B8-9433, 9434-97A3 | outer limits proved (zeros at 97A2), the cut chosen |
| `FARSTUBS` | 97A4-9869 | proved: between the zeros at 97A2 and CC.LIB |
| `GFXRECT`, `GFXMODE`, `GFXTEXT`, the four `GFXBLT` | segment 0AB9 | proved: paragraph padding, own data |
| The other far modules | a segment each | proved |

- **Segment 0AB9.** The modules' `_DATA` blocks are in the order of the code, and the tables in each point
  only into that module's code.
- **The three chosen splits** (`TIMER` from `GFXSTUBS`, `PTRSTUBS` from `MOUSE`, `SPEAKER` from `BLITSTUB`)
  separate a driver from stubs that own no data.
- **Stubs apart from their routines are not foreign to the original.** `MEMSTUBS` and `DOSMEM` cannot have
  been one object: at either one's place in the link order the other's code would land somewhere else.

## What the match does not prove

- **Names, comments and file names.** They are all ours. See [MAP.md](MAP.md#names).
- **The text of the assembly.** The original was assembly there, since no compiler emits that code, but the
  sources are rebuilt from the bytes.
- **The form of the C.** Different C can give the same code. Macros, constants, comments, types that never
  change an instruction and structure members that no code reads leave no trace.
- **`-G`, `-O` and the exact tool versions.** TASM 3.x was not tested, nor was a linker other than TLINK 3.01.
- **The owner of data that nothing refers to.** The 32Ch bytes at DS:75EE-7919 are defined at the end of
  `STARTUP.C` by convention. The start of the next block would do as well.
- **That the code is right.** The match keeps the original's bugs. [FINDINGS.md](FINDINGS.md) lists them.

## If you change a source

- **Compile and compare first.** `make fast` compiles, matches and verifies the changed sources. It is not a
  proof. `make check` is: it also rebuilds `symbols.tsv`, checks the order of `_BSS` and the ties, links the
  exact EXE, and requires the unchanged modding build to be equal to it.
- **Matching alone is not enough.** The comparison of code hides the bytes that the linker fills in. The
  verification checks those: which variable or function each reference reaches, and the file's data.
- **Do not reorder includes** without running the gate: a name first seen in another header can change a tie.
- **Do not move initialised data** within a file, or strings between files. Their order is the layout.
- **A new cut is possible** where the code owns no data: between any two functions in C, and at an even
  address in assembly. It needs a row in `map/units.tsv`, a place in `tools/link.py`, a line in `matched.txt`,
  a target table, and its place in `map/headers.toml`.
- **Do not edit the headers in `src/include` by hand**, apart from `bumpy.h` and the `.INC` files. The rest
  are generated from `map/headers.toml`.
- **To change behaviour or size, use the modding build.** See [LINKING.md](LINKING.md#the-modding-build).
