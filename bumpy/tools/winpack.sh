#!/bin/sh
# The folder for Windows players and its zip, from build/port-win (tests/winverify.sh or
# tools/setup-win.sh and portbuild.py --config exhume-win.toml build it): build/win/BUMPY-windows/
# and build/win/BUMPY-windows.zip. The program, its two DLLs, the licences, a README and an empty
# game\ folder for the player's own copy of the game: no game data ever goes in. Refuses to pack a
# folder that holds anything else.
set -e
R=$(cd "$(dirname "$0")/.." && pwd); cd "$R"
P=build/win/BUMPY-windows; rm -rf $P $P.zip; mkdir -p $P/licences $P/game
cp build/port-win/bumpy.exe $P/
cp build/win/sdl/SDL3-3.4.16/x86_64-w64-mingw32/bin/SDL3.dll /usr/x86_64-w64-mingw32/lib/libwinpthread-1.dll $P/
cp build/win/sdl/SDL3-3.4.16/LICENSE.txt $P/licences/SDL3.txt
cp tools/nuked-opl3/LICENSE $P/licences/Nuked-OPL3.txt
zcat -f /usr/share/doc/mingw-w64-common/copyright > $P/licences/mingw-w64.txt
cp "${EXHUME:-../exhume}"/runtime/port/ui/third_party/LICENSE $P/licences/Spleen-font.txt 2>/dev/null || true
cat > $P/README.txt <<'TXT'
Bumpy for Windows: a native port of the 1992 DOS game (BUMPY.EXE, Loriciel)

This folder holds the program only. The game itself is yours to add:

  1. Copy every file of your Bumpy folder (BUMPY.EXE and the files beside it) into the folder
     named "game" here.
  2. Double-click bumpy.exe.

The start-up menus are the original's text screens: F2 or F3 for EGA or VGA, then F5 to F8 for
the sound (F7, AdLib, is the one to choose; F8, MT-32, is silent without MT-32 ROMs).

Elsewhere: start it from a command prompt with the game's folder named:
    bumpy.exe --data C:\Games\Bumpy
Options: --no-audio, --no-recording. Two more, off unless asked for:
    --check-files       first look for every file the game reads in its folder, and name the
                        missing ones (and where it looked) instead of starting
    --skip-protection   no copy-protection question on entering world 2 (as if answered right)

Recordings: each session's inputs go to recordings\YYYYMMDD-HHMMSS\RECORD.OUT beside the program
(the newest five are kept), so that a crash can be replayed exactly. They hold your key presses
and their timing only, no game data. --no-recording turns this off.

Files: bumpy.exe; SDL3.dll (SDL 3.4.16, zlib licence); libwinpthread-1.dll (MinGW-w64, MIT/BSD-style
licence); licences\ (SDL3, Nuked OPL3, MinGW-w64, the Spleen font).
TXT
# nothing but these may be in it
extra=$(cd $P && find . -type f | grep -v -x -e ./bumpy.exe -e ./SDL3.dll -e ./libwinpthread-1.dll -e ./README.txt -e './licences/[A-Za-z0-9-]*\.txt' || true)
[ -z "$extra" ] || { echo "winpack: unexpected files: $extra"; exit 1; }
python3 -c "
import zipfile, os, sys
p = sys.argv[1]
with zipfile.ZipFile(p + '.zip', 'w', zipfile.ZIP_DEFLATED) as z:
    for d, _, fs in os.walk(p):
        rel = os.path.relpath(d, os.path.dirname(p))
        if not fs: z.write(d, rel + '/')
        for f in sorted(fs): z.write(os.path.join(d, f), os.path.join(rel, f))
" $P
echo "winpack: $P ($(du -sb $P | cut -f1) bytes), $P.zip ($(wc -c < $P.zip) bytes)"
