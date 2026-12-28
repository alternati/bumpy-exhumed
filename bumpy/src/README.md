# The sources of BUMPY.EXE

Every file here is compiled or assembled and linked into a BUMPY.EXE that is byte for byte the original
(`make check`). The names and the directories are ours (no original file names are known;
`map/filenames.tsv` lists the address names used before). The link order is in `map/units.tsv`, not in
the directories. A file's first comment says what it does, what it offers and what it needs. Its `Neighbours:` line (tools/neighbours.py) lists the files
it uses and the files that use it. Each directory has a README.md with how its subsystem works, and
`FINDINGS.md` at the root collects the likely bugs, rules and dead code.

| directory | what is in it |
| --- | --- |
| `game/` | The game in C. `STARTUP.C`: main, start-up, buffers, palettes, text helpers. `GLOBALS.C`: every variable of the game (no code). `GAME.C`: the level loop, the frame, the ball's path handlers, the board, loading, title, menu, world map, end screens, and the game's tables. `BALLMOVE.C` (falling off, the lift, tile moves, bounce, teleport, placing, pause), `MONSTER.C`, `GFXSETUP.C` (tile cutting, blit descriptors), `HISCORE.C`: code-only modules split from GAME.C's tail. `STEPS.C`: the path tables, password entry, HUD. `PATHSTEP.C`: the path step handlers. `BOARDFX.C`: tile and wall animations, cells, items. `GAMEDAT1.C`, `GAMEDAT2.C`, `ANIMSLOT.ASM`: data only (animations, selectors, frame tables, the animation slots). |
| `disk/` | `DISKIO.C`: files by table index, drives, directories, the critical-error hook. |
| `input/` | `JOYKEY.ASM`: joystick and the int 9 keyboard handler. `MOUSE.ASM`: the int 33h calls. |
| `sound/` | `MUSIC.ASM`: the music driver (MIDI file player; MPU-401, AdLib and PC speaker outputs). `SPEAKER.ASM`: the PC speaker effects. `SNDMENU.ASM`: the start-up menu in text mode. `SFX.C`: sound effects from C. |
| `gfx/` | The graphics driver, one far segment in seven modules: `GFXRECT` (rectangle fill), `GFXMODE` (mode set, pages, palettes, the rectangle queue, blit set-up), `GFXBLTMM`, `GFXBLTMP`, `GFXBLTPM`, `GFXBLTPP` (blits memory/page to memory/page), `GFXTEXT` (fonts and text). `SPRITES.ASM`: sprites and clipping for CGA, EGA/VGA and Tandy. `VSYNC.ASM`: the retrace wait. `BLITSTUB.ASM`: the C stubs of the page blits and the sprites. |
| `sys/` | Small services and glue: `TIMER.ASM` (the 500 Hz timer with its tick channels), `GFXSTUBS.ASM` (C stubs of the graphics driver and the unpacker), `PTRSTUBS.ASM` (C stubs of the huge-pointer and random routines), `FARSTUBS.ASM` (C stubs of the text routines and far entries), `MEMSTUBS.ASM` and `DOSMEM.ASM` (DOS memory blocks), `HUGEPTR.ASM` (huge-pointer arithmetic), `RANDOM.ASM`, `UNPACK.ASM` (the data unpacker) with `ASMPROBE.ASM` (its header check). |
| `include/` | The shared headers, written by Exhume's headergen from `map/headers.toml`: do not edit by hand. |
| `include/*.INC` | Assembly includes, written by hand: `BLTREQ.INC` (the blit request block, the C's `struct s_obj`; six graphics modules) and `BLITD.INC` (the blit descriptor; SPRITES and GFXTEXT). `bumpy.h` is by hand too: structs and the named constants of the C. |

Things that are as they are because of the bytes:

- Code that owns no data can be cut into a module of its own without changing the link (C anywhere
  between functions, assembly at an even address). An earlier pass used this to separate subjects: `GLOBALS`,
  `BALLMOVE`, `MONSTER`, `GFXSETUP`, `HISCORE` from `GAME.C`; `PATHSTEP`, `BOARDFX`, `SFX` from
  `STEPS.C`; `PTRSTUBS`, `BLITSTUB`, `TIMER` from `MOUSE`, `SPEAKER`, `GFXSTUBS`. These boundaries are
  by subject; the bytes do not say whether the original had them.
- `GAME.C` from `password_show` to `copy_protect`, with its tables, is one object: the initialisers of
  five functions' locals lie together before all the strings, the tables' strings among them
  (docs/MATCHING.md).
- A variable's place in `_BSS` comes from its name (Turbo C's symbol hash), and all the game's variables
  are in GLOBALS.C's block: rename one only with `make rename`.
