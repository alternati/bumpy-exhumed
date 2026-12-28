#!/bin/sh
# The port's black box (Exhume's runtime/port/sys/blackbox.c, wired in
# src/port/sys/main.c). A player's run (no --record, no --replay, no --no-recording) records what
# the game reads into HOME/recordings/YYYYMMDD-HHMMSS/RECORD.OUT. Checked here, hidden (a hidden
# run records only with BUMPY_BLACKBOX=1, so that the other tests leave nothing behind):
#   1 a session with keys leaves one folder with a whole RECORD.OUT, and the recording replayed
#     twice in the port gives the same state at every dump;
#   2 --no-recording leaves no folder;
#   3 with five older folders planted, a new session leaves the newest five;
#   4 a host fault on the game's thread (an input script's "fault" event, allowed only with
#     EXHUME_TEST_FAULT=1) ends the run by the fault and still leaves a whole recording
#     (call count FFFFFFFFh, the MISC stream) that replays to its end;
#   5 the fault event is refused without EXHUME_TEST_FAULT=1.
# No emulator: the fast set.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
DATA=${BUMPY_DATA:-$HOME/game/data}
export CC=${CC:-clang}
T=$PWD/build/blackbox; rm -rf $T; mkdir -p $T/home $T/fault $T/rpa $T/rpb $T/rpf
if [ ! -f build/port/bumpyport ] || [ -n "$(find src/port src/game src/include -newer build/port/bumpyport -type f | head -1)" ]; then
    [ -f build/libs/lib/pkgconfig/sdl3.pc ] || ln -s "${BUMPY_LIBS:-$PWD/build/libs}" build/libs 2>/dev/null
    $PY $EX/tools/portbuild.py > $T/portbuild.log 2>&1 || { echo "FAIL  blackbox: the port does not build"; exit 1; }
fi
export LD_LIBRARY_PATH=$PWD/build/libs/lib
B="timeout 90 build/port/bumpyport --hidden --data $DATA"
fail() { echo "FAIL  blackbox: $*"; exit 1; }
printf '1000 down F3\n1500 up F3\n3000 down F6\n3500 up F6\n5000 down Space\n5300 up Space\n7000 down Enter\n7300 up Enter\n' > $T/keys.ins
( head -6 $T/keys.ins; echo '7000 fault' ) > $T/fault.ins   # at the title, where the game waits by frames

# 1
BUMPY_BLACKBOX=1 $B --home $T/home --exit-on-halt --exit-after 11000 --input-script $T/keys.ins > $T/run1.log 2>&1 || fail "the session failed: $(tail -1 $T/run1.log)"
n=$(ls -d $T/home/recordings/[0-9]*-[0-9]* 2>/dev/null | wc -l); R=$(ls $T/home/recordings/*/RECORD.OUT 2>/dev/null | head -1)
[ "$n" = 1 ] && [ -s "$R" ] || fail "no recording after a session ($n folders)"
$PY $EX/tools/replay.py log "$R" > $T/log1.txt 2>&1
grep -q 'stopped at call 4294967295; MISC' $T/log1.txt || fail "the session's recording is not whole: $(tail -1 $T/log1.txt)"
$B --home $T/rpa --replay "$R" > $T/rpa.log 2>&1 && $B --home $T/rpb --replay "$R" > $T/rpb.log 2>&1 || fail "the recording does not replay"
$PY $EX/tools/replay.py compare $T/rpa $T/rpb --same-build > $T/cmp.log 2>&1 && grep -q identical $T/cmp.log \
    || fail "two replays of the recording differ: $(tail -1 $T/cmp.log)"
echo "ok    blackbox: a session leaves recordings/$(basename $(dirname $R))/RECORD.OUT ($(wc -c < $R) bytes), whole; replayed twice, $(tail -1 $T/cmp.log)"

# 2
sleep 1
BUMPY_BLACKBOX=1 $B --home $T/home --no-recording --exit-after 1500 > $T/run2.log 2>&1
[ "$(ls -d $T/home/recordings/[0-9]*-[0-9]* | wc -l)" = 1 ] || fail "--no-recording left a recording"
echo "ok    blackbox: --no-recording leaves none"

# 3
for i in 1 2 3 4 5; do mkdir -p $T/home/recordings/20000101-00000$i/stage; echo old > $T/home/recordings/20000101-00000$i/RECORD.OUT; done
BUMPY_BLACKBOX=1 $B --home $T/home --exit-after 1500 > $T/run3.log 2>&1
k=$(ls -d $T/home/recordings/[0-9]*-[0-9]* | wc -l); o=$(ls -d $T/home/recordings/20000101-* | wc -l)
[ "$k" = 5 ] && [ "$o" = 3 ] && [ ! -d $T/home/recordings/20000101-000001 ] && [ -f "$R" ] || fail "seven sessions were not pruned to the newest five ($k kept, $o of the old)"
echo "ok    blackbox: of seven sessions the newest five are kept"

# 4
EXHUME_TEST_FAULT=1 BUMPY_BLACKBOX=1 $B --home $T/fault --exit-on-halt --exit-after 14000 --input-script $T/fault.ins > $T/fault.log 2>&1; rc=$?
F=$(ls $T/fault/recordings/*/RECORD.OUT 2>/dev/null | head -1)
[ $rc -gt 128 ] || fail "the fault did not end the run (exit $rc)"
[ -s "$F" ] || fail "no recording after a fault"
$PY $EX/tools/replay.py log "$F" > $T/logf.txt 2>&1
grep -q 'stopped at call 4294967295; MISC' $T/logf.txt || fail "the fault's recording is not whole: $(tail -1 $T/logf.txt)"
$B --home $T/rpf --replay "$F" > $T/rpf.log 2>&1 && [ -s $T/rpf/STATE.OUT ] || fail "the fault's recording does not replay"
echo "ok    blackbox: a fault on the game's thread (exit $rc) leaves a whole recording ($(wc -c < $F) bytes) that replays to its end"

# 5
BUMPY_BLACKBOX=1 $B --home $T/fault --exit-after 1500 --input-script $T/fault.ins > $T/refuse.log 2>&1; rc=$?
[ $rc != 0 ] && [ $rc -lt 128 ] && grep -q 'EXHUME_TEST_FAULT' $T/refuse.log || fail "a fault script was not refused (exit $rc)"
echo "ok    blackbox: the fault event is refused without EXHUME_TEST_FAULT=1"
