# Bumpy Exhumed: the game's folder has its own Makefile (make -C bumpy help); this one sets Exhume up
# and runs a target there. The shape is Underworld Exhumed's.
#
#   make setup         Exhume (the submodule) and its Python and Node tools, then the port's libraries
#   make setup-toolchain TC_DISKS=DIR TASM_DISKS=DIR   Turbo C++ 1.01 and TASM 2.0 from your disk images
#   make check         the gate: every source matches, the exact link is the EXE
#   make port          the native port
#   make test          the gate, the port, quick fuzzing and every session against DOS's stored results;
#                      about 20 minutes
#   make golden-check  those results made again in DOS, and compared
#   make game          the modding build: the EXE from sources you have changed (bumpy/docs/LINKING.md);
#                      with SRC=DIR, from a copy of bumpy/src
#   make boot          that EXE started in DOS, with screenshots
#   make repocheck     the whole repository: no game data or Borland software, every script compiles,
#                      every Markdown link resolves
TARGETS := game boot exact check test test-full golden-check port port-debug port-release verify fuzz setup-port setup-libs setup-sound
TOOLCHAIN := $(CURDIR)/exhume/toolchain/borland-tc101

.PHONY: $(TARGETS) setup setup-exhume setup-toolchain repocheck help
$(TARGETS):
	@$(MAKE) -C bumpy $@ $(if $(SRC),SRC="$(abspath $(SRC))")

setup-exhume:
	@[ -f exhume/tools/gate.py ] || git submodule update --init exhume
	@exhume/.venv/bin/python -c 'import iced_x86, unicorn' 2>/dev/null || { python3 -m venv exhume/.venv && \
	  exhume/.venv/bin/pip install -q -r exhume/tools/requirements.txt; }
	@[ -d exhume/node_modules/dos-mcp ] || npm ci --no-audit --no-fund --prefix exhume
	@sh exhume/tools/setup-emu2.sh
	@echo "Exhume: exhume/ at $$(git -C exhume rev-parse --short HEAD)"

setup-toolchain: setup-exhume
	@[ -n "$(TC_DISKS)" ] && [ -n "$(TASM_DISKS)" ] || { echo "make setup-toolchain TC_DISKS=DIR TASM_DISKS=DIR (the folders holding the disk images)"; exit 2; }
	@[ -f $(TOOLCHAIN)/TC/TCC.EXE ] || sh exhume/profiles/borland-tc101/setup-tc.sh "$(TC_DISKS)" $(TOOLCHAIN)/TC
	@[ -f $(TOOLCHAIN)/TASM/TASM.EXE ] || sh exhume/profiles/borland-tc101/setup-tasm.sh "$(TASM_DISKS)" $(TOOLCHAIN)/TASM

setup: setup-exhume
	@$(MAKE) -C bumpy setup-port

# the extensions of the game's own files are refused too
repocheck:
	@[ -f exhume/tools/gate.py ] || git submodule update --init exhume
	@python3 exhume/tools/repocheck.py --root . --ban VEC --ban BUM --ban PAV --ban DEC --ban BNK --ban MID --ban CAR

help:
	@sed -n '1,/^TARGETS/p' Makefile
