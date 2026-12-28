#!/bin/sh
# What the Windows build needs, in this distro. Prints what is missing
# from Ubuntu's archive (apt install mingw-w64 wine64; free, installed by the user or an admin run)
# and fetches SDL3's MinGW development package from libsdl-org's GitHub releases (zlib licence),
# checked by its sha256, into build/win/sdl (git-ignored). Safe to run again.
set -e
V=3.4.16; SHA=c7ef65bd72eabac6e5b535411dbd8d5824d0aab24fd62ff8812666b336f18a9c
D=build/win; mkdir -p $D/dl
miss=; [ -d /usr/x86_64-w64-mingw32/include ] || miss="$miss mingw-w64"
command -v wine64 >/dev/null 2>&1 || [ -x /usr/lib/wine/wine64 ] || miss="$miss wine64"
command -v clang >/dev/null 2>&1 || miss="$miss clang"
[ -z "$miss" ] || { echo "setup-win: missing:$miss (apt install$miss)"; exit 1; }
if [ ! -f $D/sdl/SDL3-$V/x86_64-w64-mingw32/bin/SDL3.dll ]; then
    f=$D/dl/SDL3-devel-$V-mingw.tar.gz
    [ -f $f ] || curl -sSL -o $f https://github.com/libsdl-org/SDL/releases/download/release-$V/SDL3-devel-$V-mingw.tar.gz
    echo "$SHA  $f" | sha256sum -c --quiet - || { echo "setup-win: $f: sha256 differs"; rm -f $f; exit 1; }
    mkdir -p $D/sdl; tar -xzf $f -C $D/sdl
fi
printf '#!/bin/sh\nexec clang --target=x86_64-w64-mingw32 "$@"\n' > $D/cc; chmod +x $D/cc
sh tools/winconfig.sh
echo "setup-win: ready: CC=\$PWD/$D/cc python3 \$EXHUME/tools/portbuild.py --config exhume-win.toml"
