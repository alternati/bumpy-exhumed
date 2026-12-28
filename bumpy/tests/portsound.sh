#!/bin/sh
# Sessions 7, 8 and 9 (speaker, AdLib, MPU-401) replayed in DOS with RPSOUND (the
# replay build ticks TIMER from the frame wait, as the port does, and logs its sound OUTs: src/replay/
# RPSOUND.C) and in the port with BUMPY_PORTLOG; every device's writes identical, write for write
# (tools/portlog.py), and DOS's dumps with this tick identical with the port's.
# Starts the emulator (the play set). Needs ~/game, node with js-dos, clang and SDL3.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
export CC=${CC:-clang}
T=build/portsound; rm -rf $T; mkdir -p $T
sh tools/unpack-sessions.sh || exit 1
$PY $EX/tools/replay.py build > $T/build.log 2>&1 || { echo "FAIL  portsound: the replay DOS build: $(tail -1 $T/build.log)"; exit 1; }
if [ ! -f build/port/bumpyport ] || [ -n "$(find src/port src/game src/include -newer build/port/bumpyport -type f | head -1)" ]; then
    [ -f build/libs/lib/pkgconfig/sdl3.pc ] || ln -s "${BUMPY_LIBS:-$PWD/build/libs}" build/libs 2>/dev/null
    $PY $EX/tools/portbuild.py > $T/portbuild.log 2>&1 || { echo "FAIL  portsound: the port does not build: $(grep -v warning $T/portbuild.log | tail -1)"; exit 1; }
fi
R=$(pwd)
# Sessions 7 (speaker), 8 (AdLib) and 9 (MPU-401), side by side, and an earlier pass: session 10 (the title's music on the AdLib, 60 s of it); every device's writes must be
# identical (the port has an OPL2 and an MPU-401 now: src/port/sys/sound.c)
one() {
    s=$1; D=$T/$s; REC=sessions/$s/RECORD.OUT; mkdir -p $D/dos $D/port
    RPSOUND=1 node $EX/tools/replaydos.mjs build/replay/BUMPY.EXE $D/dos --data ${BUMPY_DATA:-$HOME/game/data} --exe-name BUMPY.EXE \
        --backend jsdos --replay $REC --env RPSOUND --out-file STATE.OUT --out-file PORTS.LOG > $D/dos.log 2>&1 &
    cp $REC $D/port/REPLAY.IN
    (cd $D/port && LD_LIBRARY_PATH=$R/build/libs/lib BUMPY_DATA=${BUMPY_DATA:-$HOME/game/data} BUMPY_PORTLOG=$R/$D/port/PORTS.LOG timeout 400 \
        $R/build/port/bumpyport --hidden --replay --exit-on-halt --exit-after 400000 > run.log 2>&1)
    wait
    { [ -s $D/dos/PORTS.LOG ] || { echo "FAIL  portsound: $s: DOS left no port-write log: $(tail -1 $D/dos.log)"; return; }
      o=$($PY $EX/tools/replay.py compare $D/dos $D/port 2>&1)
      [ "$(echo "$o" | tail -1)" = identical ] || { echo "FAIL  portsound: $s: dumps: $(echo "$o" | grep -v ': identical$' | head -2 | tr '\n' ' ')"; return; }
      k=$(echo "$o" | grep -c ': identical$')
      o=$(python3 tools/portlog.py $D/dos/PORTS.LOG $D/port/PORTS.LOG 2>&1)
      [ "$(echo "$o" | tail -1)" = identical ] && echo "ok    portsound: $s in DOS (ticking as the port) and in the port: $k dumps identical; port writes identical, write for write: $(echo "$o" | grep -v '^identical' | sed 's/: identical,/ /' | tr '\n' ';' | sed 's/;$//; s/;/; /g')" \
          || echo "FAIL  portsound: $s: $(echo "$o" | tr '\n' ' ')"; } > $D/result
}
for s in s7 s8 s9 s10; do one $s & done
wait
for s in s7 s8 s9 s10; do
    r=$(cat $T/$s/result 2>/dev/null); echo "${r:-FAIL  portsound: $s: no result}"
    case "$r" in ok*) ;; *) exit 1;; esac
done
