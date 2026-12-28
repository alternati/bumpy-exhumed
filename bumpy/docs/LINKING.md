# Linking

There are two links. The exact link (`make exact`, `tools/link.py`) rebuilds `BUMPY.EXE` from the matched
objects and proves the sources. The modding build (`make`, `tools/link.py --mod`) links sources that may
change size. Both run TLINK 3.01 in headless DOS, and neither has overlays to deal with.

## The exact link

`tools/link.py` writes `build/LINK/out/BUMPY.EXE` and compares it with your `BUMPY.EXE`. The two are identical
(112,704 bytes, SHA-1 `e874cb1a1355b53d2aa4e4d704fb35777b5a3407`).

- **No code or data is taken from your EXE.** The whole load image, 108,096 bytes, comes from the sources,
  C0C.OBJ and CC.LIB. The only value not derived is one word of the header, below.
- **Command:** `TLINK /c /m /s /i` with C0C.OBJ, the modules in order, and CC.LIB. `/i` writes the
  uninitialised data at the end of the image as zeros, 14,048 bytes, because the original file holds them.
- Objects link exactly as compiled. `--obj STEM=PATH` links another build of one object instead.

### Order

TLINK places segments in the order it first sees them, and pieces of one segment in the order of the modules.
So the original order can be read from where things are.

1. C0C.OBJ.
2. The C files by address, with `GLOBALS` just before `GAME`: `STARTUP`, `GLOBALS`, `GAME`, `BALLMOVE`,
   `MONSTER`, `GFXSETUP`, `HISCORE`, `STEPS`, `PATHSTEP`, `BOARDFX`, `SFX`.
3. The data-only files `GAMEDAT1`, `GAMEDAT2`, `ANIMSLOT`, then `DISKIO`.
4. The assembly: `JOYKEY`, `GFXRECT`, `UNPACK`, `GFXMODE`, `DOSMEM`, `GFXSTUBS`, `TIMER`, `HUGEPTR`,
   `GFXBLTMM`, `GFXBLTMP`, `MEMSTUBS`, `MUSIC`, `MOUSE`, `PTRSTUBS`, `RANDOM`, `GFXBLTPM`, `GFXBLTPP`,
   `SPRITES`, `BLITSTUB`, `SPEAKER`, `SNDMENU`, `GFXTEXT`, `VSYNC`, `FARSTUBS`.
5. CC.LIB.

The assembly modules in `_TEXT` and those in far segments are interleaved. The code alone would allow other
orders. The data decides: each module's `_DATA` must land at its place in DGROUP. A module without data is
placed only by its code, so its position between its neighbours is not fully determined. `map/units.tsv` lists
the units by address. The order of the assembly modules is the list in `tools/link.py`, which is the one the
link uses.

### Padding

- **711F**, between `SFX` and `DISKIO`. No tested Borland compiler aligns `_TEXT` to a word, so neither C file
  can produce this byte. `ANIMSLOT.ASM` does: it has no code, but TASM's `.model` gives it an empty
  word-aligned `_TEXT`. It has to be linked just before `DISKIO`.
- **Between assembly modules in `_TEXT`**: single zero bytes, from the same word alignment.
- **Between the seven modules of segment 0AB9**: zeros up to the next paragraph.
- **DS:135B**: the alignment of the `_DATA` of `STEPS`, not a variable. None of this padding is in a source.

### Start-up and library

- C0C.OBJ is the stock start-up module of the compact model, unchanged. It calls `main` at 0203.
- The library modules, from ATEXIT to STACK, are at 986A-AB8F in `_TEXT`, contiguous and byte for byte.
- Because the first function is called `main`, Turbo C refers to `__setargv__`, and that brings in the
  library's SETARGV. Without it every far segment would be in the wrong place.
- The 16 bytes at paragraph 103A, between the last code segment and DGROUP, have no source. They come out of
  the link as TLINK lays it out.

### The header

The original was packed with LZEXE and later unpacked with UNLZEXE. The evidence is the header, which TLINK
does not write that way and UNLZEXE does:

- the relocation table is at 1Ch, where TLINK puts it at 3Eh after a signature of its own;
- its 1050 entries are sorted by address, with offsets reduced to 0-F;
- the header is padded with zeros to a multiple of 512 bytes.

`tools/link.py` keeps TLINK's own output as `BUMPY.TLINK.EXE` and writes `BUMPY.EXE` with a header made by
those rules. One field cannot be computed: the minimum allocation, 00D3h, which UNLZEXE derived from the
packed file. It is a constant in `tools/link.py`. The round trip through LZEXE was not reproduced. A sorted
table no longer records the order of the modules.

## The modding build

`make game` links an EXE from sources that may change by any size, in code or data.

- **Run the exact link once first**, with every source matching. It keeps in `build/LINK/base` a copy of the
  objects and a hash of each source.
- **Then edit and link.** Sources whose text differs are compiled with their own `opts:` line into
  `build/MODLINK/src`, and the EXE goes to `build/MODLINK/out/BUMPY.EXE`. It is not compared with yours. The
  matched objects are left alone. `make game SRC=DIR` (`tools/link.py --mod --src DIR`)
  takes the sources from a copy of `src/`; `DIR` is taken from the folder where you type it.
- **To see the change**: `make boot` starts that EXE in DOS and leaves screenshots (it needs the libraries of
  js-dos's Chrome, [BUILDING.md](../../docs/BUILDING.md)). For the port, change `src/` itself, `make port` and play:
  the port has no `SRC=`.
- **With nothing changed it equals the exact link**, and the gate checks it.
- **What moves safely:** everything the linker places. A scan of the objects for numbers that could be
  addresses, read line by line, found no DGROUP address written as a number. Jump tables use labels.
- **It was tested by playing.** With 64 bytes added at the start of `STARTUP`'s data, almost all of DGROUP
  moves: the menus, the map and the level match the original pixel for pixel, except for the frame of the
  ball's animation at the moment of the shot. With a new function and a new string in `GAME.C`, the code after
  it and DGROUP move, and the level is reached with the new code running.
- **What to keep in mind:** addresses taken from the original's memory are not valid in a changed build; use
  its `BUMPY.MAP`.

The replay build for DOS ([PORT.md](PORT.md)) is a modding build with one more module, linked with `--add
STEM=PATH`.
