#!/bin/sh
# The two start-up menus are drawn in the port's window as DOS's text mode shows them
# (src/port/sys/textmode.c): a screenshot of the video menu (before any key) and of the sound menu
# (after F3), from the Linux build and from the Windows build under Wine (tools/wine-port.sh), each
# checked by tools/textshot.py cell by cell against the text the game printed (the log), in the
# runtime's font; and a screenshot checked against the other menu's text is refused. No DOS
# emulator: the fast set. Needs ~/game (BUMPY_DATA), and for Windows what tools/setup-win.sh checks.
PY=${PY:-${EXHUME:-$(cd ../exhume && pwd)}/.venv/bin/python}
EX=${EXHUME:-$(cd ../exhume && pwd)}
DATA=${BUMPY_DATA:-$HOME/game/data}
R=$(pwd); T=$R/build/textmenu; rm -rf $T; mkdir -p $T/linux $T/windows
fail() { echo "FAIL  textmenu: $*"; exit 1; }
[ -f build/libs/lib/pkgconfig/sdl3.pc ] || ln -s "${BUMPY_LIBS:-$PWD/build/libs}" build/libs 2>/dev/null
$PY $EX/tools/portbuild.py > $T/build.log 2>&1 || fail "the port does not build"
sh tools/setup-win.sh > $T/setup-win.log 2>&1 || fail "$(tail -1 $T/setup-win.log)"
CC=$R/build/win/cc $PY $EX/tools/portbuild.py --config exhume-win.toml > $T/build-win.log 2>&1 || fail "the Windows build"
cp build/win/sdl/SDL3-3.4.16/x86_64-w64-mingw32/bin/SDL3.dll /usr/x86_64-w64-mingw32/lib/libwinpthread-1.dll build/port-win/ 2>/dev/null
printf '1000 down F3\n1200 up F3\n' > $T/keys.ins
shots() {   # shots HOST DIR PROGRAM...
    h=$1; d=$2; shift 2
    (cd $d && LD_LIBRARY_PATH=$R/build/libs/lib timeout 60 "$@" --hidden --no-recording --data $DATA --exit-after 1500 --shot $d/video.png --shot-after 700 > video.log 2>&1)
    (cd $d && LD_LIBRARY_PATH=$R/build/libs/lib timeout 60 "$@" --hidden --no-recording --data $DATA --exit-after 3000 --shot $d/sound.png --shot-after 2500 --input-script $T/keys.ins > sound.log 2>&1)
    for m in video sound; do
        o=$(python3 tools/textshot.py $d/$m.png $d/$m.log 2>&1) || fail "$h: the $m menu: $o"
        echo "ok    textmenu: $h: the $m menu in the window, cell for cell as printed (${o#textshot: identical: })"
    done
}
shots linux $T/linux $R/build/port/bumpyport
shots windows $T/windows $R/tools/wine-port.sh
python3 tools/textshot.py $T/linux/video.png $T/linux/sound.log > $T/neg.log 2>&1 && fail "the video menu passed as the sound menu"
echo "ok    textmenu: a menu checked against the other's text is refused"
