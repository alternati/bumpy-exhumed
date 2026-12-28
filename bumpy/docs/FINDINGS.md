# What the decompilation found

This page collects what matching BUMPY.EXE byte for byte, and porting it, revealed about the game: mistakes in
the shipped program, the rules the code implements, how the engine works, code nothing calls, and the
questions still open. The tables behind the rules are in `src/game/README.md`, and what the port does about
each mistake is in `docs/PORT.md`.

Statements about the code are read from sources that compile to the same bytes as the original. Statements
about intent, or about the effect in play, are inferences unless the evidence says otherwise. Every name is
this project's: no original file, function or variable name is known.

How sure we are:

- **confirmed**: a second witness (the game's data, a trace, a made-up input, a replayed session or a
  comparison with the original's bytes) reached the path or settled the matter;
- **likely**: read in the code and consistent, but not run;
- **possible**: it looks wrong, but another reading is open.

**Latent** means the shipped game cannot reach it. For a port, reproduce what can be reached. The latent ones
are listed so that nobody "fixes" one by accident and changes what the game does.

## 1. Mistakes the shipped game reaches

### Wall 15h has no entry in the wall tables

- **What happens:** the tables that say how the ball meets a wall fill 20 entries. Two cells of the shipped
  levels hold wall 15h, which is past them. The read gets the zeros after the entries: every move takes path
  0, so the ball bounces in place, and the wall has no animation.
- **Evidence:** the level files; the effect is read from the tables, not played.
- **Confidence:** confirmed by the data.
- **For a port:** keep the tables' 32 entries, or the read goes out of bounds.

### The high-score entry's cursor starts from an uninitialised counter

- **What happens:** `hiscore_name_enter` (HISCORE.C) increments its local `blink` before anything is stored in
  it. The cursor of the name entry blinks from whatever the stack held, so its first blink comes at an
  arbitrary frame.
- **Evidence:** clang's static analyzer, and the code.
- **Confidence:** confirmed.
- **For a port:** 0 is as good a start as any. The port and the replay DOS build both use it.

### Palettes carry a stray bit

- **What happens:** `pal_set` (STARTUP.C) separates green and blue by subtracting `col_r` and `col_g`, two
  globals only ever set to 0, where the locals `r` and `g` it has just computed would do it. The green and
  blue bytes it stores carry the low bit of red and of green in bit 7.
- **Evidence:** the code. `_palette_apply_vga` sends the bytes unchanged to the DAC, whose default 6-bit mode
  ignores bits 6 and 7, so the bit never shows. That last step was not tried on a card.
- **Confidence:** likely.
- **For a port:** its DAC must keep only the low 6 bits.

### Level palettes stop for good

- **What happens:** `pal_level_apply` stops taking the levels' own palettes at the first level whose colour 14
  is 0 (`levdone`), and never takes them again.
- **Evidence:** the code.
- **Confidence:** possible: it may be meant.
- **For a port:** reproduce it.

### Tables read past their end, right only by layout

- **What happens:** several path tables work because the compiler puts the arrays side by side. The table of
  path records was spelled as nine pieces and is read as one. The steps of paths 0, 1 and 2 run on into the
  next array. `ball_path_handler` reads entry 17 of rows of 17 step handlers, which is the first handler of
  the next path.
- **Where:** STEPS.C and PATHSTEP.C.
- **Evidence:** the first two showed when a replayed session failed in the port, whose compiler lays arrays
  out otherwise; the third was reported by AddressSanitizer during a played session.
- **Confidence:** confirmed.
- **Effect:** none in DOS. It says how the original was written as much as what it does wrong.
- **For a port:** declare each table as one array.

### Text literals are written to

- **What happens:** the password screen writes the six letters typed into the literal `"AAAAAA"` (STEPS.C),
  `world_load` writes the world's digit into three file names of its table, and the name entry writes into the
  high-score table's names, which are literals too.
- **Evidence:** the code (every place where a literal reaches a `char *` was read), and faults on a host whose
  literals are read-only.
- **Confidence:** confirmed.
- **Effect:** none in DOS, where literals are ordinary data. The password starts again from A's at each entry.
- **For a port:** give each of them storage of its own.

### The AdLib's notes-off reads one byte past a table

- **What happens:** `adlib_notes_off` walks voices 1 to 9, and the ninth reads one byte past the nine-entry
  `adlib_op_ofs`, whatever follows it in the code segment.
- **Evidence:** the code; the port keeps the byte that follows, and its AdLib writes equal DOS's.
- **Confidence:** confirmed.
- **For a port:** keep the following byte, or the registers written differ.

## 2. Mistakes nothing reaches

### In the disk code

- **`file_open` returns a drive number as a handle** (DISKIO.C). After ten failed disk checks the try count is
  11, the open is skipped, and the difference between drive letters is returned as if it were a file handle.
  Likely; it needs ten wrong disks. A port should return an error.

### In the sprite driver (SPRITES.ASM)

- **The unflipped packed-sprite loop** puts the control byte in CL and tests CH's bits, so the image unpacks
  to zeros and is drawn as a solid block. Confirmed with a made-up packed sprite. Latent: no shipped sprite is
  packed.
- **The CGA and Tandy clip set-up** reads its four arguments as left, right, top, bottom. Its one caller,
  `clip_full`, passes left, top, right, bottom: (0, 0, 319, 199). The EGA and VGA handler reads them in that
  order. With this call the Tandy handler would set width 0, top 319 and height -120, and it never writes the
  clip window's right and bottom, which keep their initial EGA values (right is 28h bytes, where Tandy needs
  A0h). Every sprite would be clipped away. CGA gets right 0 and top 319. Likely, and latent: only EGA and VGA
  can be chosen.
- **The CGA list walker** ends in `retf` though it is called near, so execution would leave the segment.
  Likely, and an experiment agrees: with the instruction corrected and the mode forced, the game plays to the
  end of a level, though nothing appears on the screen. Latent.
- **The CGA and Tandy handlers** use `offset _draw_base_off`, the address of the page variable, where its
  value is meant, and read the sprite record through DS where the EGA handler says `es:`. They also draw
  sprites that the clipping rejected. Likely; latent.
- **Widths and counts are never checked** against the tables of blit handlers. In the EGA blitter some widths
  out of range land in the other mode's handlers, and others jump into data. Likely; no session does it.
- **Wrong segments:** `_blit_desc_draw_far` reads the video mode through its argument's segment, and
  `_sprite_list_prep_far` reads the work buffer's pointer through the object's. A null image pointer has its
  header read at 0000:FFF4h. Likely; no effect is known.

### In the graphics driver

- **`rect_xshift_jt` has five entries for six video modes** (GFXMODE.ASM). Mode 5 (VGA256) would jump through
  the bytes that say which modes are available. Likely; latent, since that mode cannot be chosen.
- **`rect_queue_add` does not check the queue's 32 entries.** Confirmed unused, so latent: nothing calls it,
  and the queue is empty in every trace.
- **The blitters** take the row count and, after the first row, the width from 8-bit registers, and a zero
  count means 65,536 words. GFXBLTPP with width 0 leaves its stack one word off and returns to the wrong
  address. Read in the code; no effect in play is known.

### In the music driver (MUSIC.ASM)

The shipped song, BUMPY.MID, was checked for those marked "no". A port that plays other songs must not copy
them.

| What | Reached by the shipped song |
| --- | --- |
| running status is not decoded; a tempo after tick 0, notes below 12, an empty sysex and channels above 8 are mishandled | no: it has none of these |
| `midi_drum_on` writes to the MPU-401 whatever the device | read in the code |
| a play count of 0 wraps to 65,536 | no |
| `song_timer_start` divides division x 3906 by tempo / 256 with no guard. With this song's division, 192, a tempo under 3,072 microseconds a quarter overflows the quotient, and one under 256 divides by zero | no: it has one tempo, 800,000 |
| a song whose every track ends at time 0, or one that refuses to replay, leaves the tick's loop walking memory for ever, since the loop has no bound and skips ended tracks without counting them | no |
| variable-length numbers of three bytes lose a bit, and those of four bytes come out garbled | read in the code, and kept by the port |
| the MPU-401's notes-off skips channel 1 and note 0; `adlib_note` takes its level from a register nobody loaded and reads past its 96-entry tables for high notes; the key scale bits are always 0 | read in the code, and kept by the port |
| `music_detect` sets the device word to 1 whether or not anything answers | read in the code, and kept by the port |

Where the port keeps the behaviour, its routines agree with the original's bytes on generated inputs.

### In the unpacker and the timer

- **UNPACK trusts its data.** Its header check lets a type index of 30 through. A pass with no data, a bitmask
  with fewer zero bits than literals, or a buffer whose key byte ends a paragraph makes it run on through
  memory; so does a move of size 0, and a move of 64 KB or more is copied short. A corrupted picture (two data
  bytes changed, header intact) was seen to make it write through the 1 MB wrap over the program and then
  execute its own overwritten code. Confirmed for that input; no file a session loads does this.
- **TIMER** clears its channels with whatever is in CX and DX as their handlers, prepares a DOS call on
  removal that it never makes, and does not check the index in `int8_replace`. `tick_counter_set` reads its
  argument through BP after restoring it. Read in the code, and kept by the port; no effect is known.

## 3. Rules recovered from the code

**The board**

- It is 8 by 6. Tiles, walls and items are three grids, and a wall sits on the right edge of its cell.
- The ball is always on a numbered path. The tile under it, the key held and the wall or tile beside it choose
  the next path through tables (`tilemove*`, `wallpath_*`, `tilefx`).
- Walls change when met. Counted passes go 2, 3, 4 to 1; breaking walls 9, 0Ah and 0Bh vanish; the match walls
  0Eh to 11h take turns, and when all of them on the board are alike the gates (wall 5) open.
- Every item scores 250. The two bonus items score 9,750 and 49,750 more. The exit opens when all the counted
  items are taken.

**The game**

- There are nine worlds, and `game_won_show` runs when `world_id` reaches 10. Worlds 4, 5 and 9 have 12 levels
  and the others 15. The number of levels comes from the map's table, not from the level file.
- Worlds 2 to 9 have passwords (a table of eight), shown when the world before is finished.
- The high-score table starts with 500 as its lowest score, and a score must be above it to enter. It lives in
  memory only: the game writes no file, and `file_write` has no caller.
- The menu has no line to quit.

**The copy-protection question**

- `world_load` asks it on entering any world after the first, until it is answered rightly once.
- The random generator is seeded with a counter that grows by 7 for each turn of the title's loop, and draws
  until the low four bits are 2 or more: that number is the platform the question is about. Nothing else seeds
  the generator, so later play depends on how long the title was left up.

**Sound**

- Effects have two number spaces, one for the speaker and the AdLib and one for the MT-32. With the AdLib
  chosen the effects still come from the PC speaker, and only the music from the card.

## 4. Engine findings

- **A family of programs.** The drivers handle six video modes (CGA, EGA, VGA, Tandy, MCGA, VGA256) and three
  sound devices; this game offers EGA and VGA, which share every handler but the palette's. The mistakes above
  suggest that the code for the others was carried over and not tried with this game's callers. That is an
  inference.
- **Self-modifying blits.** The blitters do their logic operation by writing its opcode into the loop before
  they run it, and the sprite blitters patch a jump to the handler for the width.
- **The timer** runs at 500 Hz and shares its ticks among six channels, each with a rate and a handler.
  Handlers run after the end-of-interrupt, through trampolines, and the last one queued runs first. Channel 0
  chains to the BIOS and channel 1 keeps 16 counters at 50 a second.
- **The effects** are three timer handlers (a tone sweep, a noise and a noise sweep) whose state is in the
  code segment.
- **Variables are placed by their names.** Turbo C++ 1.01 orders `_BSS` by a hash of the names, so the
  original's names fixed its memory layout. The names here were fitted to give the same order, and `make
  rename` keeps it.
- **The original was compressed** with LZEXE. The EXE this project matches is the one UNLZEXE writes, so its
  header's minimum-memory word, 00D3h, is the unpacker's and not the game's.
- **One function had two declarations:** `video_mode_set` is called in STARTUP.C through an old-style
  declaration, which pushes an `int`, and defined in DISKIO.C with an `unsigned char`.
- **The files.**
  - The sizes in the game's tables are capacities. Most files are packed, and the raw ones may be a few bytes
    shorter: the font has 1,981 bytes for 1,987 asked, `QUELDISK` 2 for 4. The reads accept it.
  - SCORE.VEC is raw, but its first 12 bytes are zero, which pass the packed header's XOR check. Only its
    type, 0, which the unpacker's table marks as invalid, keeps it from being unpacked.
  - D4.BUM and D5.BUM unpack to 2,330 bytes, and D9.BUM is 2,330 raw: 2 + 12 x 194. The others hold 15 levels.
  - Five names in the level file table are never opened: SPRITE.BIN, GRILLE.VEC, BUMPYOBJ.VEC, BUMPYSPR.BIN
    and GRILLOBJ.VEC.
- **It is deterministic.** Everything the game's C takes from outside comes through polls of the keys, the
  joystick and the sound driver, and the answers to the two start-up menus. Replayed from a recording of
  those, two DOS runs give the same state and the same video memory.

## 5. Dead code and unused data

Kept, because the bytes are the original's.

- **An unused feature:** tile 0Bh (`TILE_BLOCK`). No level contains it and no animation leaves it, and the
  grids are written only by the level load and by animations. So the ten `*_BLOCK` paths, and the tests for it
  in `mon_think` and `ball_unhang_end`, are never taken. Confirmed by the data; a port can keep it or drop it
  with no visible difference.
- **The mouse** is initialised (`mouse_init`, STARTUP.C) and never read: MOUSE.ASM's readers have no caller.
- **SPRITES:** three image converters, a mirror path, the CGA and Tandy handlers, and the EGA blitter's second
  mode, which every live caller leaves at 0. `spr_mode_abort`, which prints and ends the program, needs video
  mode 4 or an unknown blit step, and neither happens. `_rect_show` is never called: neither the sources nor
  the original's code has a call to it.
- **MUSIC:** `adlib_sfx`, `adlib_bank_patch`, `mpu_send_ctrl_7f`; the tail of `adlib_detect` that sets patches
  1 to 6, and similar code after a return in three other routines.
- **GFXMODE:** the rectangle queue; a word that the video menu sets to 40h and nothing reads.
- **VSYNC:** `vsync_wait_mono` is never called.
- **JOYKEY:** `kbhit_dos` and the DOS key read behind it.
- **FARSTUBS:** five text entries (`_text_char_w`, `_text_widest_char`, `_text_y_get`, `_text_putc`,
  `_text_str_w`) have no caller in the C the port compiles.
- **TIMER:** its data begin with an unlabelled far-pointer pair and the word 0951h (the timer chip's divisor
  for 500 Hz), which nothing reads.
- **Variables:** 37 of the game's are set once in `game_startup` and never read, and 11 are never referenced.
  They are named as fillers in GLOBALS.C and STARTUP.C. `ball_out_b0` is set and never read.

## 6. Open questions

- **File boundaries.** Which are proved and which are this project's is on each file's `Boundary:` line.
  GAMEDAT1, GAMEDAT2 and ANIMSLOT as files are provisional.
- **Unread corners.** Tile 21h has no name, and path 11h and bounce path 2Bh have not been read. The walls'
  pictures are known: they are sprites of the same bank, at the frame number + F1h (`wallanim_render`), and
  `tools/tilesheet.py` draws them.
- **Names.** No other build of the game with symbols was found, so no original name can be recovered.
- **Tandy.** With the mode forced, the game plays, but a held Up arrow did not lift the ball where the VGA
  build turns. Why is not known.
