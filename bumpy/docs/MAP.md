# The map and the names

These describe `BUMPY.EXE` rather than rebuild it:

- `map/` holds the layout of the program, the evidence for the functions' names, and the records the gate
  compares with.
- `targets/` has one table per source: where its code is and which functions it holds.
- `symbols.tsv` maps every shared name to its address.
- `matched.txt` lists the sources that match whole and verify.

## Segments

The image is loaded at a paragraph DOS chooses; the values here are relative to it. The header is 1200h bytes,
so an image offset plus 1200h is the file offset.

| Paragraph | Bytes | Contents |
| --- | --- | --- |
| 0000 | AB90 | `_TEXT`: C0C.OBJ, all the C, the near assembly, CC.LIB |
| 0AB9 | 16E3 | The graphics driver, seven modules |
| 0C28 | 0AD0 | `UNPACK`: the data unpacker |
| 0CD5 | 0043 | `DOSMEM`: DOS memory blocks |
| 0CDA | 00A9 | `HUGEPTR`: far-pointer arithmetic |
| 0CE5 | 006E | `RANDOM`: random numbers |
| 0CEC | 33FD | `SPRITES`: sprites and clipping |
| 102C | 0099 | `SNDMENU`: the start-up sound menu |
| 1036 | 0033 | `VSYNC`: the wait for the retrace |
| 103A | 0010 | 16 bytes of data, without a source ([LINKING.md](LINKING.md#start-up-and-library)) |
| 103B | | DGROUP: all near data and the stack |

There are no overlays. All the C is near code in one segment.

### Subsystems in `_TEXT`

| Range | Sources | Subsystem |
| --- | --- | --- |
| 0000-0202 | C0C.OBJ | start-up |
| 0203-0BF8 | `STARTUP` | `main`, buffers, palettes, text helpers |
| 0BF9-4262 | `GAME` | level loop, board, menus, screens, world map |
| 4263-5C86 | `BALLMOVE`, `MONSTER`, `GFXSETUP`, `HISCORE` | ball, monster, tile cutting, high scores |
| 5C87-711E | `STEPS`, `PATHSTEP`, `BOARDFX`, `SFX` | password, HUD, paths, animations, sound effects |
| 7120-7530 | `DISKIO` | files, drives, disk errors |
| 7532-7B48 | `JOYKEY` | joystick and keyboard |
| 7B4A-80AA | `GFXSTUBS`, `TIMER`, `MEMSTUBS` | graphics stubs, the 500 Hz timer, memory stubs |
| 80AC-927B | `MUSIC` | the MIDI player |
| 927C-97A3 | `MOUSE`, `PTRSTUBS`, `BLITSTUB`, `SPEAKER` | mouse, more stubs, PC speaker |
| 97A4-9869 | `FARSTUBS` | text stubs and far entries |
| 986A-AB8F | CC.LIB | C library |

C calls the far drivers through near stubs in `_TEXT`, which load the arguments into registers.

## DGROUP

| DS range | Owner | Contents |
| --- | --- | --- |
| 0000-008F | C0C.OBJ | start-up data |
| 0090-0639 | `STARTUP` | tables, then its strings |
| 063A-135A | `GAME` | tables, local initialisers (119E-11E5), strings |
| 135C-25AC | `STEPS` | passwords, ball and monster paths |
| 25AE-37BD | `GAMEDAT1` | animations, sound and selector tables |
| 37BE-4C3F | `GAMEDAT2` | frame, wall and path-step tables |
| 4C40-4CE5 | `ANIMSLOT` | animation slots, default joystick keys |
| 4CE6-4CF0 | `DISKIO` | drive letter, disk name |
| 4CF2-4DCB | `JOYKEY` | joystick and keyboard state |
| 4DCC-6981 | the other assembly modules | in link order, below |
| 6982-6BB9 | CC.LIB | library data |
| 6BBA-7919 | `STARTUP` | variables; 75EE-7919 is never referenced |
| 791A-A1B3 | `GLOBALS` | the game's 141 variables |
| A1B4-A1BD | `DISKIO` | three variables |
| A1BE-A201 | CC.LIB | library variables |
| from A202 | | stack and heap |

The assembly modules' data starts at: `GFXRECT` 4DCC, `UNPACK` 4DF6, `GFXMODE` 529C, `TIMER` 5492, `GFXBLTMM`
5536, `GFXBLTMP` 5550, `MUSIC` 557A, `MOUSE` 5674, `RANDOM` 5676, `GFXBLTPM` 567C, `GFXBLTPP` 56B4, `SPRITES`
56DE, `SPEAKER` 683E, `SNDMENU` 6840, `GFXTEXT` 68A2, `VSYNC` 6976. The stub modules, `DOSMEM` and `HUGEPTR`
have none.

## How the tables relate

- `map/units.tsv` is the root: one row per source or library block, with its range and the evidence for it.
- `map/functions.tsv` and `map/library.tsv` list the functions found in `_TEXT` and the library's modules.
- `map/extra_rows.tsv` adds routines the listing missed. `map/drop_rows.tsv` removes rows that are not
  functions. `map/row_names.tsv` gives each function its name and the reason for it.
- `tools/tables.py` writes `targets/*.tsv` from all of those. Do not edit a target table by hand.
- `symbols.tsv` is rebuilt by the gate from the verified sources and must equal the committed file. A second
  name for an address, or a second address for a name, is an error.
- `map/bss.tsv` pins the addresses of the variables in `_BSS`, and `map/ties.json` the groups of names whose
  order depends on a tie ([MATCHING.md](MATCHING.md#renaming-safely)).
- `map/headers.toml` is the plan of the generated headers. `map/structs/` mirrors the structures of `bumpy.h`.

## Names

**No original name of a file, function or variable is known.** There is no debug information and no other
build to compare with. Two error strings in `JOYKEY.ASM` say `TstJoy` and `DefJoy`, which may be the original
names of what is called `joy_test` and `joy_define` here.

So `symbols.tsv` marks every name `provisional`, except a few marked `library`, which are the C library's own.
How good a provisional name is depends on its kind:

- **Functions:** `map/row_names.tsv` gives a line of evidence for each. *Sure* means that the code, or the
  running game, shows what the function does. *Likely* means that the reading is consistent but was not
  confirmed. The ball's movement names were checked by following its path number and cell in memory during
  play.
- **Variables in `_BSS`:** the stem carries the meaning. Prefixes and suffixes are often there only to keep
  the variable in its place, because the compiler orders variables by name. Names with `unread`, `unused`,
  `pad` or `filler` mark variables that nothing reads or nothing refers to.
- **Constants in `bumpy.h`:** the comment beside each says what proves it. Some tile and wall names are our
  description of what the tables and the picture show, and say so: no code compares those numbers.
- **Files:** all descriptive. `map/filenames.tsv` also lists the address names used earlier.
- **Two placeholders are left**, `g_530E` and `g_530F` in `GFXMODE.ASM`. The first is written and never read;
  the second is only a base address one byte before `rect_queue_cnt`.
