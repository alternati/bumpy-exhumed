#!/bin/sh
# The two player options of the port, both off by default (src/port/sys/main.c).
#  --check-files: the list of the files the game reads (src/port/sys/datafiles.c) is the one
#    tools/datafiles.py derives from the game's tables and file_open calls; every file any of the
#    sessions opens is in it; a copy of the folder with two files removed is refused with both named
#    and the folder named (exit 4), on Linux and on the Windows build under Wine; the whole folder passes.
#  --skip-protection: session 6 (world2) replayed in the port. Without the option the question comes
#    (copy_protect reads D1.DEC for its palette just before world 2's D2.PAV); with it, world 2 is
#    entered (D2.PAV, D2.DEC, D2.BUM, MONDE2.VEC) with no question.
# The fast set (no DOS emulator).
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
DATA=${BUMPY_DATA:-$HOME/game/data}
R=$PWD; T=$R/build/gameopts; rm -rf $T; mkdir -p $T
P=$R/build/port/bumpyport
$PY $EX/tools/portbuild.py --config exhume.toml > $T/build.log 2>&1 || { echo "FAIL  gameopts: the port build: $(tail -1 $T/build.log)"; exit 1; }
python3 tools/datafiles.py --check || exit 1
sh tools/unpack-sessions.sh || exit 1
for S in sessions/*/RECORD.OUT; do
    n=$(basename $(dirname $S)); mkdir -p $T/s/$n; E=$(python3 tools/session_env.py $n)   # The session's environment
    (cd $T/s/$n && env $E BUMPY_DISKTRACE=1 BUMPY_DATA=$DATA timeout 300 $P --hidden --no-audio --no-recording --replay $R/$S > log 2>&1) &
done
wait
python3 tools/datafiles.py --log $T/s/*/log || exit 1

# --check-files: two files gone
mkdir -p $T/copy; cp -r $DATA $T/copy/game; rm -f $T/copy/game/D3.BUM $T/copy/game/d3.bum $T/copy/game/FLECHE.BIN $T/copy/game/fleche.bin
miss() {    # $1 label, $2 program (or wrapper), $3 folder as the program sees it
    $2 --hidden --no-audio --no-recording --check-files --data "$3" --exit-after 500 > $T/miss-$1.log 2>&1; rc=$?
    tr -d '\r' < $T/miss-$1.log > $T/miss-$1.txt
    if [ $rc = 4 ] && grep -q 'D3.BUM' $T/miss-$1.txt && grep -q 'FLECHE.BIN' $T/miss-$1.txt && grep -q "Looked in: .*copy.game" $T/miss-$1.txt \
        && ! grep -q 'D3.DEC\|MONDE1' $T/miss-$1.txt; then
        echo "ok    gameopts: $1: --check-files names the two missing files and the folder, and stops (exit 4)"
    else echo "FAIL  gameopts: $1: --check-files gave rc $rc: $(head -3 $T/miss-$1.txt | tr '\n' ' ')"; exit 1; fi
}
cp $DATA/../BUMPY.EXE $T/copy/ 2>/dev/null || cp $DATA/BUMPY.EXE $T/copy/
miss linux $P $T/copy/game
BUMPY_DATA= $P --hidden --no-audio --no-recording --check-files --data $DATA --exit-after 800 > $T/full.log 2>&1
grep -q -- '--check-files: all the game.s files are in' $T/full.log && grep -q "running the game's main" $T/full.log \
    && echo "ok    gameopts: linux: --check-files passes the whole folder and the game starts" \
    || { echo "FAIL  gameopts: the whole folder: $(tail -2 $T/full.log | tr '\n' ' ')"; exit 1; }
sh tools/setup-win.sh > $T/setup-win.log 2>&1 || { echo "FAIL  gameopts: $(tail -1 $T/setup-win.log)"; exit 1; }
CC=$R/build/win/cc $PY $EX/tools/portbuild.py --config exhume-win.toml > $T/build-win.log 2>&1 \
    || { echo "FAIL  gameopts: the Windows build: $(grep -v warning $T/build-win.log | tail -1)"; exit 1; }
cp build/win/sdl/SDL3-3.4.16/x86_64-w64-mingw32/bin/SDL3.dll build/port-win/; cp /usr/x86_64-w64-mingw32/lib/libwinpthread-1.dll build/port-win/ 2>/dev/null
miss windows "sh $R/tools/wine-port.sh" $T/copy/game

# --skip-protection: session 6 with and without it
for m in plain skip; do
    o=; [ $m = skip ] && o=--skip-protection
    mkdir -p $T/p-$m
    (cd $T/p-$m && BUMPY_DISKTRACE=1 BUMPY_DATA=$DATA timeout 300 $P --hidden --no-audio --no-recording $o --replay $R/sessions/s6/RECORD.OUT > log 2>&1)
    grep 'file_open' $T/p-$m/log | sed 's/.*file_open [0-9]* //; s/ //g' > $T/p-$m/opens
done
w2() { grep -qx D2.PAV $1 && grep -qx D2.DEC $1 && grep -qx D2.BUM $1 && grep -qx MONDE2.VEC $1; }
before() { grep -B1 -x D2.PAV $1 | head -1; }
if w2 $T/p-plain/opens && [ "$(before $T/p-plain/opens)" = D1.DEC ]; then
    echo "ok    gameopts: without --skip-protection the question comes before world 2 (copy_protect's D1.DEC read, then D2.PAV)"
else echo "FAIL  gameopts: without the option: world 2 or the question not seen ($(tr '\n' ' ' < $T/p-plain/opens))"; exit 1; fi
if w2 $T/p-skip/opens && [ "$(before $T/p-skip/opens)" != D1.DEC ] && grep -q 'will not be asked' $T/p-skip/log; then
    echo "ok    gameopts: with --skip-protection world 2 is entered (D2.PAV, D2.DEC, D2.BUM, MONDE2.VEC) with no question"
else echo "FAIL  gameopts: with the option: $(tr '\n' ' ' < $T/p-skip/opens)"; exit 1; fi

# --skip-protection makes the question's random draws (seed title_wait_seed, then draws until
# the platform's number is 2 or more), when the question would come. Both ways it comes:
#  1. a password to a later world (session 6, ACCESS): the generator's state when world 2's files open
#     is the same with the question answered (no option) and with it skipped;
#  2. a finished world (world_id++ then world_load): session 3 with BUMPY_TEST_WORLD_DONE (world 1's
#     levels marked done at the level's first draw, so the first life lost ends the world). Without
#     the option the question comes (seeded, D1.DEC read) and the replay never answers it: its draws
#     up to the first platform number >= 2 are what a right answer leaves; with it, world 2's files
#     open with the generator in exactly that state.
rnd() {     # $1 dir, $2 session, $3 option, $4 env
    mkdir -p $T/$1
    (cd $T/$1 && env $4 BUMPY_RNDTRACE=1 BUMPY_DISKTRACE=1 BUMPY_DATA=$DATA timeout 300 $P --hidden --no-audio --no-recording $3 --replay $R/sessions/$2/RECORD.OUT > log 2>&1)
}
rnd r-pw-plain s6 "" "" & rnd r-pw-skip s6 --skip-protection "" &
rnd r-wd-plain s3 "" BUMPY_TEST_WORLD_DONE=1 & rnd r-wd-skip s3 --skip-protection BUMPY_TEST_WORLD_DONE=1 &
wait
python3 - $T <<'PY' || exit 1
import re, sys
T = sys.argv[1]
def log(d): return open(f'{T}/{d}/log', errors='replace').read()
def at2(d):
    m = re.search(r"rnd at world 2's files: (\S+ \S+ \S+)", log(d)); return m and m.group(1)
ok = True
a, b = at2('r-pw-plain'), at2('r-pw-skip')
if a and a == b and 'D1.DEC' in log('r-pw-plain').split("world 2's files")[0].split('rnd seed')[-1]:
    print(f'ok    gameopts: a password to world 2: the random state at its files is {a} with the question answered and with it skipped')
else: print(f'FAIL  gameopts: password way: answered {a}, skipped {b}'); ok = False
p, s = log('r-wd-plain'), log('r-wd-skip')
seeds = re.findall(r'rnd seed (\w+)', p)
after = None
if seeds and 'world 1\'s 15 levels marked done' in p:
    tail = p.split('rnd seed ' + seeds[-1], 1)[1]
    if re.search(r'file_open 1 D1.DEC', tail.split('rnd draw')[0]):
        for m in re.finditer(r'rnd draw (\w+) (\w+) (\w+)', tail):
            if int(m.group(1), 16) & 0x0F >= 2: after = ' '.join(m.groups()); break
b = at2('r-wd-skip')
sk = re.search(r'random draws made \(seed (\w+)', s)
if after and after == b and sk and seeds and sk.group(1) == seeds[-1]:
    print(f'ok    gameopts: a finished world: the question comes (seed {seeds[-1]}) and leaves {after}; skipped, world 2 opens with {b}')
else: print(f'FAIL  gameopts: finished-world way: question leaves {after} (seed {seeds[-1:]}), skipped {b}'); ok = False
sys.exit(0 if ok else 1)
PY
