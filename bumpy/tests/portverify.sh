#!/bin/sh
# Every session (tests/replay/NAME.rec, links to sessions/sN/RECORD.OUT)
# replayed in the port only and compared with its golden reference (tests/replay/golden/NAME/
# golden.json: digests of DOS's dumps, made by `make golden`, DOS twice identical): Exhume's
# replay.py verify. And a golden with one digest changed is refused. No emulator: the fast set.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
export CC=${CC:-clang}
T=build/portverify; rm -rf $T; mkdir -p $T
sh tools/unpack-sessions.sh || exit 1
if [ ! -f build/port/bumpyport ] || [ -n "$(find src/port src/game src/include -newer build/port/bumpyport -type f | head -1)" ]; then
    [ -f build/libs/lib/pkgconfig/sdl3.pc ] || ln -s "${BUMPY_LIBS:-$PWD/build/libs}" build/libs 2>/dev/null
    $PY $EX/tools/portbuild.py > $T/portbuild.log 2>&1 || { echo "FAIL  portverify: the port does not build: $(grep -v warning $T/portbuild.log | tail -1)"; exit 1; }
fi
$PY $EX/tools/replay.py verify all -j ${PJOBS:-6} > $T/verify.log 2>&1
n=$(grep -c ' ok    identical to DOS at all ' $T/verify.log); m=$(ls tests/replay/*.rec | wc -l)
grep -q '^verify: all sessions identical to DOS' $T/verify.log && [ "$n" = "$m" ] && [ "$n" -ge 9 ] \
    && echo "ok    portverify: $n sessions in the port identical to their goldens at every checkpoint" \
    || { echo "FAIL  portverify: $(grep -v ' ok  ' $T/verify.log | tail -3 | tr '\n' ' ')"; exit 1; }
# one digest of first's golden changed: verify must fail (the golden is put back whatever happens)
G=tests/replay/golden/first/golden.json; cp $G $T/golden.keep
python3 - "$G" <<'PY'
import re, sys
s = open(sys.argv[1]).read()
m = list(re.finditer(r'"([0-9a-f]{16})"', s))[-1]
d = m.group(1); d = ('0' if d[0] != '0' else '1') + d[1:]
open(sys.argv[1], 'w').write(s[:m.start(1)] + d + s[m.end(1):])
PY
$PY $EX/tools/replay.py verify first > $T/bad.log 2>&1; rc=$?
cp $T/golden.keep $G
cmp -s $T/golden.keep $G && [ $rc != 0 ] && grep -q 'FAIL' $T/bad.log && echo "ok    portverify: a changed digest in a golden is caught" \
    || { echo "FAIL  portverify: a changed golden passed: $(tail -2 $T/bad.log | tr '\n' ' ')"; exit 1; }
