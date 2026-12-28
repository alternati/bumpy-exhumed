#!/bin/sh
# The Windows build. Cross-compiled here (tools/setup-win.sh: clang for
# x86_64-w64-mingw32, mingw-w64, SDL3's MinGW package), then every session replayed in it under
# Wine (tools/wine-port.sh as Exhume's EXHUME_PORT) and compared with its golden. And a missing
# program is caught (the wrapper is the one replay.py ran). No DOS emulator: the fast set.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
T=build/winverify; rm -rf $T; mkdir -p $T
sh tools/setup-win.sh > $T/setup.log 2>&1 || { echo "FAIL  winverify: $(tail -1 $T/setup.log)"; exit 1; }
CC=$PWD/build/win/cc $PY $EX/tools/portbuild.py --config exhume-win.toml > $T/build.log 2>&1 \
    || { echo "FAIL  winverify: the Windows build: $(grep -v warning $T/build.log | tail -1)"; exit 1; }
for f in SDL3.dll; do cp build/win/sdl/SDL3-3.4.16/x86_64-w64-mingw32/bin/$f build/port-win/; done
cp /usr/x86_64-w64-mingw32/lib/libwinpthread-1.dll build/port-win/ 2>/dev/null
EXHUME_PORT=$PWD/tools/wine-port.sh $PY $EX/tools/replay.py verify all -j ${PJOBS:-4} > $T/verify.log 2>&1
n=$(grep -c ' ok    identical to DOS at all ' $T/verify.log); m=$(ls tests/replay/*.rec | wc -l)
grep -q '^verify: all sessions identical to DOS' $T/verify.log && [ "$n" = "$m" ] && [ "$n" -ge 10 ] \
    && echo "ok    winverify: $n sessions in the Windows build (Wine) identical to their goldens at every checkpoint" \
    || { echo "FAIL  winverify: $(grep -v ' ok  ' $T/verify.log | tail -3 | tr '\n' ' ')"; exit 1; }
BUMPY_WIN_EXE=/nonexistent.exe EXHUME_PORT=$PWD/tools/wine-port.sh $PY $EX/tools/replay.py verify first > $T/bad.log 2>&1 \
    && { echo "FAIL  winverify: a missing program passed (is EXHUME_PORT used?)"; exit 1; } \
    || echo "ok    winverify: a missing Windows program is caught"
