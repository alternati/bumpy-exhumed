# The sources of BUMPY.EXE

Every file here is compiled or assembled and linked into a BUMPY.EXE that is byte for byte the original
(`make check`). The names and the directories are ours (no original file names are known;
`map/filenames.tsv` lists the address names used before). The link order is in `map/units.tsv`, not in
the directories. A file's first comment says what it does, what it offers and what it needs.

| directory | what is in it |
| --- | --- |
| `game/` | The game in C. `STARTUP.C`: main, start-up, buffers, palettes, text helpers. `GAME.C`: the level loop, the frame, the ball's path handlers, the board, loading, title, menu, world map, end screens; it defines every variable of the game. `BALLMOVE.C` (falling off, the lift, tile moves, bounce, teleport, placing, pause), `MONSTER.C`, `GFXSETUP.C` (tile cutting, blit descriptors), `HISCORE.C`: code-only modules split from GAME.C's tail. `STEPS.C`: the path tables, password entry, HUD. `PATHSTEP.C`: the path step handlers. `BOARDFX.C`: tile and wall animations, cells, items. `GAMEDAT1.C`, `GAMEDAT2.C`, `ANIMSLOT.ASM`: data only (animations, selectors, frame tables, the animation slots). |
| `disk/` | `DISKIO.C`: files by table index, drives, directories, the critical-error hook. |
| `input/` | `JOYKEY.ASM`: joystick and the int 9 keyboard handler. `MOUSE.ASM`: int 33h calls (and the C stubs of the huge-pointer and random routines, which the link order puts in this module). |
| `sound/` | `MUSIC.ASM`: the music driver (MIDI file player; MPU-401, AdLib and PC speaker outputs). `SPEAKER.ASM`: the PC speaker effects (and the C stubs of the sprite and page blits). `SNDMENU.ASM`: the start-up menu in text mode. `SFX.C`: sound effects from C. |
| `gfx/` | The graphics driver, one far segment in seven modules: `GFXRECT` (rectangle fill), `GFXMODE` (mode set, pages, palettes, the rectangle queue, blit set-up), `GFXBLTMM`, `GFXBLTMP`, `GFXBLTPM`, `GFXBLTPP` (blits memory/page to memory/page), `GFXTEXT` (fonts and text). `SPRITES.ASM`: sprites and clipping for CGA, EGA/VGA and Tandy. `VSYNC.ASM`: the retrace wait. |
| `sys/` | Small services and glue: `GFXSTUBS.ASM` (C stubs of the graphics driver and the 500 Hz timer with its tick channels), `FARSTUBS.ASM` (C stubs of the text routines and far entries), `MEMSTUBS.ASM` and `DOSMEM.ASM` (DOS memory blocks), `HUGEPTR.ASM` (huge-pointer arithmetic), `RANDOM.ASM`, `UNPACK.ASM` (the data unpacker) with `ASMPROBE.ASM` (its header check). |
| `include/` | The shared headers, written by Exhume's headergen from `map/headers.toml`: do not edit by hand. |

Things that are as they are because of the bytes:

- An assembly module holds what the original object held, so some hold two subjects (the stubs in
  `MOUSE.ASM` and `SPEAKER.ASM`). `_TEXT` code may be cut anywhere; a module with its own data may not.
- `GAME.C` from `password_show` to `copy_protect` is one object: the initialisers of five functions'
  locals lie together before all their strings. Code after `copy_protect` owns no data, so it could be
  split by subject; whether the original had those files is not known (see docs/MATCHING.md).
- A variable's place in `_BSS` comes from its name (Turbo C's symbol hash), and all the game's variables
  are in GAME.C's block: rename one only with `make rename`.
