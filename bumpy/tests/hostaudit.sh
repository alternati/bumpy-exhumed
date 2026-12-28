#!/bin/sh
# The host hazard audits, by the host's compiler (tools/hostaudit.py).
#   write-strings: every place clang's -Wwrite-strings names in the game's C must be a place
#     tools/literalaudit.py has decided (55 places, each read only or copied before a
#     write), file and line; a literal in a new place fails here until it is decided there.
#   null: clang's static analyzer over the game's C must report no null dereference and no
#     uninitialised value (one found, HISCORE.C's blink, set by STACK_JUNK_SET).
# No emulator: the fast set.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
export CC=${CC:-clang}
T=build/hostaudit; rm -rf $T; mkdir -p $T
timeout 400 $PY tools/hostaudit.py all > $T/audit.txt 2>&1 || { echo "FAIL  hostaudit: $(tail -1 $T/audit.txt)"; exit 1; }
python3 tools/literalaudit.py > $T/literal.txt 2>&1
grep '^write-strings ' $T/audit.txt | sed 's/^write-strings \([^:]*:[0-9]*\):.*/\1/' | sort -u > $T/ws.lst
grep -P '^src/\S+\t[0-9]+\t' $T/literal.txt | awk -F'\t' '{print $1 ":" $2}' | sort -u > $T/lit.lst
n=$(wc -l < $T/ws.lst)
[ "$n" -ge 1 ] && cmp -s $T/ws.lst $T/lit.lst && grep -q ', 0 not read' $T/literal.txt \
    && echo "ok    hostaudit: -Wwrite-strings names $n places, the same $n that literalaudit has decided (0 not read)" \
    || { echo "FAIL  hostaudit: -Wwrite-strings and literalaudit name different places: $(diff $T/ws.lst $T/lit.lst | head -3 | tr '\n' ' ')"; exit 1; }
grep -q '^hostaudit: null: 0 findings' $T/audit.txt \
    && echo "ok    hostaudit: the analyzer reports no null dereference and no uninitialised value in the game's C" \
    || { echo "FAIL  hostaudit: $(grep '^null ' $T/audit.txt | head -3 | tr '\n' ' ')"; exit 1; }
