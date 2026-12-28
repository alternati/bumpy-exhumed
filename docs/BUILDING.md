# Building

## What you need

Tested on Ubuntu 24.04, also under WSL.

- **Your own copy of the game**: `BUMPY.EXE` at `~/game/BUMPY.EXE` or named by `BUMPY_EXE` ([which one, and the two bytes to put back](#which-bumpyexe)), and all the game's files in `~/game/data` or the folder `BUMPY_DATA` names. [game-files.sha256](game-files.sha256) lists the 47 files the game reads, each with the SHA-256 of the copy this was proved with; run in the folder that holds them, `sha256sum -c` on that list checks yours.
- **The packages**:

  ```sh
  sudo apt install git make gcc curl python3-venv nodejs npm mtools p7zip-full dosbox-x   # the DOS build
  # the native port: its compiler, and what SDL3 is built with
  sudo apt install clang pkg-config cmake ninja-build libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxi-dev \
      libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols libdecor-0-dev libegl-dev libgl-dev \
      libasound2-dev libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev
  sudo apt install llvm mingw-w64 wine64                                                  # make test: coverage, and the Windows build under Wine
  # make boot and make test-full only: what the headless Chrome that runs js-dos needs on a bare system
  sudo apt install libnspr4 libnss3 libatk1.0-0t64 libatk-bridge2.0-0t64 libcups2t64 libxcomposite1 libxdamage1 \
      libxfixes3 libxrandr2 libgbm1 libpango-1.0-0 libcairo2 libasound2t64
  ```

  Exhume asks for Node 20 or later. Everything tried with Ubuntu 24.04's own 18.19 worked, with warnings from npm.

  `make setup` stops and names the port's, if any is missing.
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

The sources rebuild the file of 112,704 bytes with SHA-1 `e874cb1a1355b53d2aa4e4d704fb35777b5a3407`. That is not a file measured on an original disk: it is the unpacked copy that circulates (SHA-1 `827723766d85aee5d041725dc398bd06bd874222`), with the two bytes that skip the game's question about its manual put back: at offset 0x541C of the file, `3A` where that copy has `88`, and at 0x541F, `74` where it has `EB`. The shipped program was very probably packed, and no unaltered original has been compared.

With the copy that circulates as it is, `make check` stops and says so. Put the two bytes back in a copy of it:

```sh
mkdir -p ~/game && cp DIR/BUMPY.EXE ~/game/BUMPY.EXE     # DIR: where your copy is
printf '\072' | dd of="$HOME/game/BUMPY.EXE" bs=1 seek=$((0x541C)) conv=notrunc     # 3A
printf '\164' | dd of="$HOME/game/BUMPY.EXE" bs=1 seek=$((0x541F)) conv=notrunc     # 74
sha1sum ~/game/BUMPY.EXE     # e874cb1a1355b53d2aa4e4d704fb35777b5a3407
```

## What each command proves

- `make check`: every source compiles in DOS to its part of the EXE, with its fixups and data verified; the names' table rebuilds to the committed one; the exact link is the EXE; and the modding build with no change equals the exact link.
- `make port`: the port compiles and links. It runs as `bumpy/build/port/bumpyport`, with `BUMPY_DATA` naming the game's files.
- `make test`: the gate, the port, the quick fuzzing of its routines against the original's, and the recorded sessions replayed in the port against the results DOS gave, which are stored here as digests. It takes about 20 minutes; the fuzzing and the player options are the longest steps, over five minutes each, and can print nothing for minutes.
- `make golden-check`: replays every session in DOS again, twice, and compares it with those stored results.
- `make game`: the modding build, an EXE from sources you have changed ([LINKING.md](../bumpy/docs/LINKING.md)). `make check` fails while a change in `bumpy/src` alters the program, deliberate or not; with the change in a copy of `src/`, built with `make game SRC=DIR`, it still passes. The checks say whether the program is the original, not whether a change is right: a wrong number that compiles is accepted by `make game`. [Trying a change](#trying-a-change) has what to do instead.

## Trying a change

No check can say that a deliberate change is right, but two of them say what else it changed. As an example, a new game with three lives in place of five:

1. **Make it in a copy**, so that `make check` keeps proving the original, and build the DOS program:

   ```sh
   cp -r bumpy/src bumpy/build/mysrc
   sed -i 's/cur_life_ball = 5/cur_life_ball = 3/' bumpy/build/mysrc/game/GAME.C
   make game SRC=bumpy/build/mysrc
   ```

2. **Compare the EXE with yours.** Here one byte differs, `05` against `03`. A change that adds or removes code moves what comes after it, and then this list says little:

   ```sh
   (cd bumpy && ../exhume/.venv/bin/python ../exhume/tools/exediff.py build/MODLINK/out/BUMPY.EXE --config exhume.toml)
   ```

3. **See it.** `make boot` starts that EXE in DOS and leaves screenshots. In the port, which has no `SRC=`, make the change in `bumpy/src` itself, `make port`, and play, or [script the keys](../bumpy/docs/PORT.md#scripted-keys).
4. **Replay the sessions**, with the change in `bumpy/src`: `make verify`. A session that never meets the change must still pass. One that does fails, and names the first checkpoint that differs and what differs in it: with three lives, 11 of the 15 fail, by `STAT` (the game's state, where the lives are) from the world map on, and at one checkpoint by `VGA`, the screen, too. Ask of each difference whether the change explains it. A recording is only the keys and the answers the game read, so once a change alters the course of play the rest of that session means nothing.
5. **Put it back** with `git checkout bumpy/src` and `make port`. Do not run `make golden` with a change in place: it writes the changed game's results over DOS's.

## Exhume

`exhume/` is a submodule, and its commit is the pin: a change to Exhume is made and proved there first, then the submodule is moved to it here with `make test` passing.
