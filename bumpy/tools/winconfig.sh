#!/bin/sh
# Writes exhume-win.toml (git-ignored), exhume.toml with the
# port built for Windows from this Linux: out build/port-win, exe bumpy (bumpy.exe), libs the SDL3
# MinGW development package (tools/setup-win.sh unpacks it into build/win/sdl). Build with
#   CC=build/win/cc python3 ../exhume/tools/portbuild.py --config exhume-win.toml
sed -e 's|^out = "port" .*|out = "port-win"                       # The Windows build (tools/winconfig.sh)|' \
    -e 's|^exe = "bumpyport"|exe = "bumpy.exe"|' \
    -e 's|^libs = "build/libs" .*|libs = "build/win/sdl/SDL3-3.4.16/x86_64-w64-mingw32"|' exhume.toml > exhume-win.toml
grep -q '^out = "port-win"' exhume-win.toml && grep -q '^exe = "bumpy.exe"' exhume-win.toml && grep -q 'x86_64-w64-mingw32"$' exhume-win.toml \
    || { echo "winconfig: exhume.toml's [port] lines changed; exhume-win.toml not made"; rm -f exhume-win.toml; exit 1; }
