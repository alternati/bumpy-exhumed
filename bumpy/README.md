# bumpy: Bumpy's Arcade Fantasy

The game's folder of [Bumpy Exhumed](../README.md). `make help`, here, lists all it can do, and the Makefile of the folder above runs the usual targets; [docs/BUILDING.md](../docs/BUILDING.md) has what it needs.

- `src/`: the game's C and assembly by subsystem, which rebuild `BUMPY.EXE` (40 sources; only Borland's C library has none here), and `src/port/`, the native port's own C.
- `targets/`, `map/`, `symbols.tsv`, `matched.txt`: what each source must match, and the names, units and link order.
- `exhume.toml`: the game's facts for Exhume's tools.
- `tools/`: the project's own tools, its link stage (`link.py`) and its fuzz targets (`fuzz/`) among them.
- `sessions/`, `tests/`: the recorded sessions, which hold the keys and the timing and no game file; the digests their replays must give; and the scripts `make test` runs.
- [docs/MATCHING.md](docs/MATCHING.md), [docs/LINKING.md](docs/LINKING.md) and [docs/MAP.md](docs/MAP.md): the compiler and its options, what the bytes forced, the link, the layout and the names.
- [docs/FINDINGS.md](docs/FINDINGS.md): what matching revealed, the original's likely bugs among it. [docs/PORT.md](docs/PORT.md): how the port is made and checked. [docs/ROUTINES.md](docs/ROUTINES.md) and [docs/COVERAGE.md](docs/COVERAGE.md): what the sessions and the fuzzing reach.
