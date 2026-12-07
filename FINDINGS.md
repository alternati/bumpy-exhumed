# Findings across the sources of BUMPY.EXE

Collected in an earlier pass from docs/MATCHING.md (the run is given) and the sources. Confidence: **confirmed** (a second
witness: the data, a trace or a made-up input reached the path), **likely** (read in the code, consistent,
not run), **possible**. "Latent" means the shipped game cannot reach it. For a port: reproduce only what
can be reached; the rest is listed so that nobody "fixes" it by accident and changes behaviour.

## Likely bugs of the original

| where | what | confidence | effect; port |
| --- | --- | --- | --- |
| `DISKIO.C` file_open | after ten failed disk checks the try count is 11, the open is skipped and the drive-letter difference is returned as if it were a file handle | likely | only after ten wrong disks; a port should return an error |
| `SPRITES.ASM` unflipped packed-sprite loop | the control byte goes to CL and the loop tests CH's bits: the image unpacks to zeros, drawn as a solid block | confirmed with a made-up packed sprite | latent: the game ships no packed sprite; do not reproduce |
| `SPRITES.ASM` CGA and Tandy clip handlers | they read the four arguments as left, right, top, bottom; the one caller passes left, top, right, bottom (map/finding-run53-tandy-clip.md) | likely | latent: only EGA and VGA can be chosen |
| `SPRITES.ASM` CGA list walker | ends in `retf` though called near: execution would leave the segment | likely | latent, as above |
| `SPRITES.ASM` CGA and Tandy handlers | `offset _draw_base_off` used as the source; the sprite record read through DS where the EGA twin has `es:` | likely | latent |
| `GFXMODE.ASM` rect_xshift_jt | five entries for six video modes: mode 5 (VGA256) would jump through the availability bytes | likely | latent: VGA256 cannot be chosen |
| `GFXMODE.ASM` rect_queue_add | no check against the queue's 32 entries | confirmed unused: no caller, the queue is empty in every trace | latent |
| `MUSIC.ASM` | running status not decoded, a tempo after tick 0, notes below 12, an empty sysex, channels above 8 are mishandled; a play count of 0 wraps to 65536; midi_drum_on writes to the MPU-401 whatever the device | confirmed latent for the song: BUMPY.MID has none of these (controls/midcheck.sh) | a port playing other songs must not copy them |

| game: `TILE_BLOCK` (tile 0Bh) | no level contains it and no animation leaves it (tools/levelstats.py; the grids are written only by the level load and by animations): the ten `*_BLOCK` paths and the tests of it in mon_think and ball_unhang_end are never taken | confirmed by the data | not a bug: an unused feature; a port keeps it or drops it without a visible difference |
| game: wall 15h | two cells of the shipped levels hold wall 15h, past the 20 entries the wall tables fill: every move gets path 0 from the tables' zeros (the ball bounces in place) and no animation | confirmed by the data; the effect is read from the tables, not played | a port must keep the tables' 32 entries, or the read goes out of bounds |

- pal_set (STARTUP.C) separates green and blue by subtracting `col_r` and `col_g`, two globals that are
  only ever set to 0, where the locals `r` and `g` it has just computed would do it: the green and blue
  bytes it stores carry the low bit of red and of green in bit 7. An earlier pass read the rest:
  `_palette_apply_vga` sends the bytes unchanged to the DAC, whose default 6-bit mode ignores bits 6-7,
  so the stray bit never shows (read, not run on a card; a port's DAC must keep the low 6 bits).
- The mouse is initialised (`mouse_init`, STARTUP.C) and never read: the readers of MOUSE.ASM have no
  caller.
- `hiscore_name_enter` (HISCORE.C) increments its local `blink` before any store: the name entry's
  cursor blinks from whatever the stack held, so its first blink comes at an arbitrary frame (found by
  clang's analyzer). The bytes are kept; off DOS `STACK_JUNK_SET(blink, 0)` starts it at 0.

## Recovered rules (see src/game/README.md for the tables)

- The board is 8 by 6; tiles, walls and items are three grids; walls sit on the right edge of a cell.
- The ball is always on a numbered path; the tile under it, the key and the wall or tile beside it choose
  the next path through tables (`tilemove*`, `wallpath_*`, `tilefx`).
- Walls change when met: counted passes (2, 3, 4 to 1), breaking walls (9, 0Ah, 0Bh to none), the match
  walls 0Eh-11h cycling; when all match walls on the board are alike the gates (wall 5) open.
- Every item scores 250; two bonus items 9,750 and 49,750 more; the exit opens when the counted items
  are all taken.
- Sound effects have two number spaces, one for the speaker and AdLib and one for the MT-32.

## Engine findings

- The drivers are written for six video modes and three sound devices; this game enables two modes (EGA,
  VGA, sharing every handler). The CGA, Tandy, MCGA and VGA256 code looks carried over from a family of
  programs and untested with this game's callers (inferred from the bugs above).
- The blits do their logic operation by patching an opcode into the loop.
- The timer runs at 500 Hz with tick channels; handlers run after the EOI through a trampoline.
- Turbo C++ 1.01 places `_BSS` variables by a hash of their names, so the original's variable names fix
  the memory layout: ours are fitted to give the same order (`make rename`).

## Dead code and unused data (kept: the bytes are the original's)

- SPRITES: three image converters, a mirror path, the CGA and Tandy handlers (unreachable by the menu).
- MUSIC: adlib_sfx (no caller), song_timer_restart, music_force_device, adlib_bank_patch,
  mpu_send_ctrl_7f; adlib_detect's tail that sets patches 1-6.
- GFXMODE: the rectangle queue (no caller of rect_queue_add); a word set to 40h by the video menu and
  never read. VSYNC: vsync_wait_mono is never called.
- TIMER: an unlabelled far-pointer pair and the word 0951h (`PIT_DIV_500HZ`) open its data: no reader.
- The game's variables: 37 are set once in game_startup and never read, 11 are never referenced (an earlier pass's
  count; the fillers are named as such in GLOBALS.C and STARTUP.C); ball_out_b0 is set and never read.

- pal_level_apply stops taking level palettes for good at the first level whose colour 14 is 0 (`levdone`).
- The game has nine worlds: game_won_show runs when world_id reaches 0Ah; the menu has no quit line.

- Three worlds have 12 levels, not 15: D4.BUM and D5.BUM unpack to 2,330 bytes and D9.BUM is 2,330 raw
  (2 + 12 x 194); the level count comes from the map table, not the file (measured on the files).
- MUSIC's song_timer_start divides division x 3906 by tempo >> 8 without a guard: a quotient over 65,535
  would fault. Latent: BUMPY.MID has one tempo, 800,000 us per quarter.

## Open questions

- File boundaries: which are proved and which are ours is on each file's `Boundary:` line; GAMEDAT1,
  GAMEDAT2 and ANIMSLOT as files are provisional.
- Tile 21h has no name; path 11h and bounce path 2Bh were not read. The walls' pictures are sprites of
  the same bank, frame number + F1h (wallanim_render); tools/tilesheet.py draws them.
- No original file, function or variable name is known: every name is ours.
