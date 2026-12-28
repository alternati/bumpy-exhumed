#!/bin/sh
# Every recorded
# session (sessions/*/RECORD.OUT) replayed in the port built with AddressSanitizer and
# -fsanitize=array-bounds (portbuild.py --debug --sanitize address,array-bounds, build/port-debug):
# no report, and every dump identical with the normal build's replay. No emulator (the fast set).
# Then a deliberately wrong index (PATHSTEP's flat index taken out) is reported.
# The sanitizers are address and undefined (all of UBSan: null, bounds, shifts, alignment,
# signed overflow; array-bounds is part of it), so this control is the UBSan run too.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
export CC=${CC:-clang}
T=build/portasan; rm -rf $T; mkdir -p $T
if [ ! -f build/libs/lib/pkgconfig/sdl3.pc ]; then
    L=${BUMPY_LIBS:-$PWD/build/libs}
    [ -f "$L/lib/pkgconfig/sdl3.pc" ] || { echo "FAIL  portasan: no SDL3 (Exhume's tools/setup-libs.sh, or set BUMPY_LIBS)"; exit 1; }
    mkdir -p build; ln -s "$L" build/libs
fi
$PY $EX/tools/portbuild.py > $T/build.log 2>&1 || { echo "FAIL  portasan: the port does not build: $(grep -v warning $T/build.log | tail -1)"; exit 1; }
$PY $EX/tools/portbuild.py --debug --sanitize address,undefined > $T/build-debug.log 2>&1 \
    || { echo "FAIL  portasan: the sanitizer build: $(grep -v warning $T/build-debug.log | tail -1)"; exit 1; }
R=$(pwd)
run() {  # run DIR REC [--debug]: Through Exhume's replay.py (the session's environment, the
         # game's folder and the port's arguments from exhume.toml; --debug: build/port-debug, the sanitizers')
    LD_LIBRARY_PATH=$R/build/libs/lib ASAN_OPTIONS=detect_leaks=0 UBSAN_OPTIONS=print_stacktrace=1 \
        $PY $EX/tools/replay.py port $2 $1 $3 --timeout 550 > $1.log 2>&1
}
n=0
sh tools/unpack-sessions.sh || exit 1
for REC in sessions/*/RECORD.OUT; do
    s=$(basename $(dirname $REC))
    mkdir -p $T/$s; run $T/$s/plain $REC & run $T/$s/asan $REC --debug; wait
    [ -f $T/$s/asan/STATE.OUT ] || { echo "FAIL  portasan: $s: the sanitizer build's replay left no dump: $(tail -1 $T/$s/asan/port.log)"; exit 1; }
    k=$(grep -c 'ERROR: AddressSanitizer\|runtime error' $T/$s/asan/port.log)
    [ "$k" = 0 ] || { echo "FAIL  portasan: $s: $(grep -m1 'ERROR: AddressSanitizer\|runtime error' $T/$s/asan/port.log | cut -c1-200)"; exit 1; }
    o=$($PY $EX/tools/replay.py compare $T/$s/plain $T/$s/asan --same-build 2>&1 | tail -1)
    [ "$o" = identical ] && echo "ok    portasan: $s: no AddressSanitizer or UBSan report, dumps identical with the normal build" \
        || { echo "FAIL  portasan: $s: $o"; exit 1; }
    n=$((n + 1))
done
[ $n -ge 1 ] || { echo "FAIL  portasan: no sessions"; exit 1; }
# the check catches an overrun: the 2-D index GAME.C's path step had, in a small program
grep -q 'PATHSTEP(g_path, cur_path_step_ch)' src/game/GAME.C || { echo "FAIL  portasan: GAME.C has no PATHSTEP call"; exit 1; }
rm -rf $T/neg; mkdir -p $T/neg
cat > $T/neg/t.c <<'C'
void (*t[4][17])(void);
int main(int c, char **v) { return t[c][c + 16] != 0; }
C
clang -g -fsanitize=array-bounds $T/neg/t.c -o $T/neg/t && $T/neg/t 2> $T/neg/t.log; grep -q "index 17 out of bounds" $T/neg/t.log \
    && echo "ok    portasan: array-bounds reports a step past a row of 17, as GAME.C's original index makes" \
    || { echo "FAIL  portasan: array-bounds did not report the overrun"; exit 1; }
