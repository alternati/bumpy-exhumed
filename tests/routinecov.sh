#!/bin/sh
# Every routine of the
# assembly modules (a row of the glue table) has one implementation, the port's hand-written C, and
# is reached by the replay sessions or by the routine fuzzing, or is listed with the reason it is
# not (tools/routinecov.py, UNREACHED); written to docs/ROUTINES.md. Then a planted failure: a
# routine taken out of UNREACHED is refused.
#   sh tests/routinecov.sh           the coverage build, the eleven sessions and the quick fuzzing
#                                       (Exhume's tools/coverage.py, about 25 minutes), then the check
#   sh tests/routinecov.sh --no-cov  the check on the profiles already in build/coverage
# Needs what portverify.sh and the quick fuzzing need (the goldens, ~/game), and llvm-profdata and
# llvm-cov beside the clang. Heavy: not in the fast set.
PY=${PY:-${EXHUME:-$HOME/Exhume}/.venv/bin/python}
EX=${EXHUME:-$HOME/Exhume}
T=build/routinecov; rm -rf $T; mkdir -p $T
fail() { echo "FAIL  routinecov: $*"; exit 1; }
if [ "$1" != "--no-cov" ]; then
    $PY $EX/tools/coverage.py --config exhume.toml > $T/coverage.log 2>&1 || fail "coverage.py: $(tail -1 $T/coverage.log)"
fi
python3 tools/routinecov.py > $T/check.log 2>&1 || { cat $T/check.log; fail "the check"; }
head -1 $T/check.log
# the plant: spr_mode_abort taken out of UNREACHED must be refused (kbhit_dos, the plant until
# then, is fuzzed now and no longer listed)
python3 tools/routinecov.py --plant sprites_spr_mode_abort > $T/plant.log 2>&1 && fail "the plant (spr_mode_abort out of UNREACHED) passed"
grep -q "FAIL sprites_spr_mode_abort" $T/plant.log || fail "the plant failed, but not on spr_mode_abort: $(tail -2 $T/plant.log)"
echo "ok    routinecov: the check passes; the plant is refused"
