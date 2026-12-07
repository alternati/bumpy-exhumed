#!/bin/sh
# Session 7 (the PC speaker) replayed in DOS with RPSOUND (the
# replay build ticks TIMER from the frame wait, as the port does, and logs its sound OUTs: src/replay/
# RPSOUND.C) and in the port with BUMPY_PORTLOG; the speaker's writes identical, write for write
# (tools/portlog.py). The AdLib and the MPU-401 are reported, not required: DOSBox has both and goes on
# past detection, the port has neither yet. Also: DOS's dumps with this tick identical with the port's.
# Starts the emulator (the play set). Needs ~/game, node with js-dos, clang and SDL3.
PY=${PY:-${EXHUME:-$HOME/Exhume}/.venv/bin/python}
EX=${EXHUME:-$HOME/Exhume}
export CC=${CC:-clang}
T=build/portsound; rm -rf $T; mkdir -p $T/dos $T/port
sh tools/unpack-sessions.sh || exit 1
$PY $EX/tools/replay.py build > $T/build.log 2>&1 || { echo "FAIL  portsound: the replay DOS build: $(tail -1 $T/build.log)"; exit 1; }
if [ ! -f build/port/bumpyport ] || [ -n "$(find src/port src/game src/include -newer build/port/bumpyport -type f | head -1)" ]; then
    [ -f build/libs/lib/pkgconfig/sdl3.pc ] || ln -s "${BUMPY_LIBS:-$HOME/bumpy/build/libs}" build/libs 2>/dev/null
    $PY $EX/tools/portbuild.py > $T/portbuild.log 2>&1 || { echo "FAIL  portsound: the port does not build: $(grep -v warning $T/portbuild.log | tail -1)"; exit 1; }
fi
REC=sessions/s7/RECORD.OUT; R=$(pwd)
RPSOUND=1 node $EX/tools/replaydos.mjs build/replay/BUMPY.EXE $T/dos --data ${BUMPY_DATA:-$HOME/game/data} --exe-name BUMPY.EXE \
    --backend jsdos --replay $REC --env RPSOUND --out-file STATE.OUT --out-file PORTS.LOG > $T/dos.log 2>&1 &
cp $REC $T/port/REPLAY.IN
(cd $T/port && LD_LIBRARY_PATH=$R/build/libs/lib BUMPY_DATA=${BUMPY_DATA:-$HOME/game/data} BUMPY_PORTLOG=$R/$T/port/PORTS.LOG timeout 400 \
    $R/build/port/bumpyport --hidden --replay --exit-on-halt --exit-after 400000 > run.log 2>&1)
wait
[ -s $T/dos/PORTS.LOG ] || { echo "FAIL  portsound: DOS left no port-write log: $(tail -1 $T/dos.log)"; exit 1; }
o=$($PY $EX/tools/replay.py compare $T/dos $T/port 2>&1)
[ "$(echo "$o" | tail -1)" = identical ] && echo "ok    portsound: session 7 with DOS ticking as the port: $(echo "$o" | grep -c ': identical$') dumps identical" \
    || { echo "FAIL  portsound: dumps: $(echo "$o" | grep -v ': identical$' | head -2 | tr '\n' ' ')"; exit 1; }
o=$(python3 tools/portlog.py $T/dos/PORTS.LOG $T/port/PORTS.LOG 2>&1)
s=$(echo "$o" | grep '^spk: ')
n=$(echo "$s" | sed -n 's/^spk: identical, \([0-9]*\) writes$/\1/p')
[ -n "$n" ] && [ "$n" -ge 1000 ] && echo "ok    portsound: the speaker's writes identical in DOS and the port, write for write ($n); not required: $(echo "$o" | grep -v '^spk: \|^identical\|^differences' | tr '\n' ';' | sed 's/;$//; s/;/; /g')" \
    || { echo "FAIL  portsound: $(echo "$o" | tr '\n' ' ')"; exit 1; }
