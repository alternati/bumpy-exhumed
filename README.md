# Bumpy Exhumed

*Bumpy's Arcade Fantasy* (Loriciel, DOS, 1992), dug out of its original program. In the shape of abedegno's [Underworld Exhumed](https://github.com/abedegno/underworld-exhumed), and made with Exhume, the toolkit it was made with. There is:

- **Source code that rebuilds the program byte for byte.** C and assembly that compile with the original Borland tools to exactly `BUMPY.EXE`, with readable names, shared headers and notes on what each file does in the game.
- **A native port** built from that same source, with SDL3. It is checked against recorded DOS sessions, and its rewritten assembly against the original's routines one by one.

I played this game as a child and always wanted to see how it worked. I had not programmed for many years, and Claude let me come back to it: the work is done by AI agents that I direct and review.

This repository holds no game data: no graphics, levels or music files, and no executable. You need your own copy of the game. It is a fan research project, not affiliated with or endorsed by the rights holders (see [Licence and legal notice](#licence-and-legal-notice)).

## How the pieces fit

| | |
| --- | --- |
| `bumpy/` | the game: its sources, maps, tests, tools and notes, with its own [README](bumpy/README.md) and `make` |
| `exhume/` | a git submodule: the toolkit, [a fork of Exhume](https://github.com/alternati/Exhume) with what Bumpy needed (branch `agentless-decompilation`, which holds all of `bumpy-decompilation`), at the commit this repository records |

Exhume knows nothing of the game: `bumpy/exhume.toml` tells it. The fork's `examples/bumpy` is the other end: it runs the toolkit on `bumpy/` and checks that a change to Exhume has broken nothing here.

## Building

```sh
git clone --recursive https://github.com/alternati/bumpy-exhumed.git
cd bumpy-exhumed
make setup        # Exhume's Python and Node tools, the DOS the compiler runs in, the port's libraries
make setup-toolchain TC_DISKS=DIR TASM_DISKS=DIR
make check        # the gate: every source rebuilds its part of the EXE, and the link is the EXE
make port         # the native port
make test         # the gate, the port, routine fuzzing and every recorded session against DOS's stored results (about 20 minutes)
```

[docs/BUILDING.md](docs/BUILDING.md) has the requirements, and which `BUMPY.EXE` this is: the copy that circulates needs two bytes put back first.

## Licence and legal notice

The project's own work (the tools, the documentation, and the comments, names and structure added to the decompiled code) is under the MIT licence ([LICENSE](LICENSE)). The decompiled code is derived from the game's program, whose copyright belongs to its owners; the licence grants no right in it. [NOTICE](NOTICE) has the details.

**Similar projects:** [bumpy-reverse](https://github.com/GeReV/bumpy-reverse), [OpenBumpy](https://github.com/wildpacman/OpenBumpy), [bouncy](https://github.com/nhnnx/bouncy), [pc-bumpy-doc](https://github.com/vs-sr-dev/pc-bumpy-doc).
