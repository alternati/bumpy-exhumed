#!/bin/sh
# Runs the Windows build (build/port-win/bumpy.exe) in Wine with the
# arguments given, for Exhume's replay.py (EXHUME_PORT=tools/wine-port.sh): Unix paths reach the
# program as Wine's Z: drive. The prefix is build/win/prefix, inside the distro; every file a run
# writes stays here. Windows writes CR LF to its console; replay.py reads the log as text.
R=$(cd "$(dirname "$0")/.." && pwd)
export WINEPREFIX=${WINEPREFIX:-$R/build/win/prefix} WINEDEBUG=${WINEDEBUG:--all}
WINE=${WINE:-$(command -v wine64 || echo /usr/lib/wine/wine64)}
exec "$WINE" "${BUMPY_WIN_EXE:-$R/build/port-win/bumpy.exe}" "$@"
