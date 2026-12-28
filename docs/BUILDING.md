# Building

## What you need

Tested on Ubuntu 24.04, also under WSL.

- **Your own copy of the game**: `BUMPY.EXE` at `~/game/BUMPY.EXE` or named by `BUMPY_EXE` ([which one](#which-bumpyexe)), and all the game's files in `~/game/data` or the folder `BUMPY_DATA` names. [game-files.sha256](game-files.sha256) lists the 47 files the game reads, each with the SHA-256 of the copy this was proved with; run in the folder that holds them, `sha256sum -c` on that list checks yours.
- **The packages**:

  ```sh
  sudo apt install git make gcc curl python3-venv nodejs npm mtools p7zip-full dosbox-x   # the DOS build
  sudo apt install llvm mingw-w64 wine64                                                  # make test: coverage, and the Windows build under Wine
  ```

  `make setup` names the ones the native port needs, if any is missing.
- **Borland's compiler and assembler**, for the DOS build only. They are not here. WinWorld keeps both:

  | Product | Page | Download to pick |
  | --- | --- | --- |
  | Turbo C++ 1.01 | [winworldpc.com/product/turbo-c/1x](https://winworldpc.com/product/turbo-c/1x) | **Borland Turbo C++ 1.01 (3.5)**: four 720 KB images |
  | Turbo Assembler 2.0 | [winworldpc.com/product/turbo-assembler/20](https://winworldpc.com/product/turbo-assembler/20) | **Borland Turbo Assembler 2.0 (5.25-360k)** |

  Unpack each archive (`7z x`) and give the two folders that hold `Disk01.img`, `Disk02.img`, ...:

  ```sh
  make setup-toolchain TC_DISKS="DIR/Borland Turbo C++ 1.01 (3.5)" TASM_DISKS="DIR/Borland Turbo Assembler 2.0 (5.25-360k)"
  ```

  It installs them into `exhume/toolchain/` and checks that they are the expected builds. `EXHUME_TC` and `EXHUME_TASM` name other places.
- **The IDA listing of BUMPY.EXE**, at `~/game/BUMPY.asm` or named by `BUMPY_ASM`, only to make the tables in `targets/` again (`tools/tables.py`, and `make rename`, which runs it). `make check`, `make port` and `make test` do without it. It is the game's program disassembled, so it is not here.

## Which BUMPY.EXE

The sources rebuild the file of 112,704 bytes with SHA-1 `e874cb1a1355b53d2aa4e4d704fb35777b5a3407`. That is not a file measured on an original disk: it is the unpacked copy that circulates (SHA-1 `827723766d85aee5d041725dc398bd06bd874222`, the one to use here), with the two bytes that skip the game's question about its manual put back: at offset 0x541C of the file, `3A` where that copy has `88`, and at 0x541F, `74` where it has `EB`. The shipped program was very probably packed, and no unaltered original has been compared.

## What each command proves

- `make check`: every source compiles in DOS to its part of the EXE, with its fixups and data verified; the names' table rebuilds to the committed one; the exact link is the EXE; and the modding build with no change equals the exact link.
- `make port`: the port compiles and links. It runs as `bumpy/build/port/bumpyport`, with `BUMPY_DATA` naming the game's files.
- `make test`: the gate, the port, the quick fuzzing of its routines against the original's, and the recorded sessions replayed against their DOS references.

## Exhume

`exhume/` is a submodule, and its commit is the pin: a change to Exhume is made and proved there first, then the submodule is moved to it here with `make test` passing.
