#!/bin/sh
# The four blitters of segment 0AB9h (sys/bltmm.c, bltmp.c, bltpm.c, bltpp.c) on video
# memory: the original's bytes on DOSBox-X's VGA against the port's C on vga.c's card, case for case
# (tools/bltvga.py; the DOS side tools/bltvga/bltvga.c, the port side tools/bltvga/porthost.c).
# The default run needs the port only: the DOS results of seed 1 are tests/bltvga/ref-seed1.bin.xz.
#   sh tests/bltvga.sh          the port against the reference, then a planted bug refused
#   sh tests/bltvga.sh --dos    the DOS side again (DOSBox-X, about a minute), recorded as the
#                                  reference, and the port against it
# Needs the EXE (build/LINK/out/BUMPY.EXE or [binary] exe), the port's objects (built when missing,
# as controls/portfuzz.sh does) and, for --dos, DOSBox-X, node and the toolchain (exhume.toml).
PY=${PY:-${EXHUME:-$HOME/Exhume}/.venv/bin/python}
T=build/bltvga; mkdir -p $T
if [ ! -f build/port/bumpyport ]; then
    if [ ! -f build/libs/lib/pkgconfig/sdl3.pc ]; then
        L=${BUMPY_LIBS:-$HOME/bumpy/build/libs}
        [ -f "$L/lib/pkgconfig/sdl3.pc" ] || { echo "FAIL  bltvga: no SDL3 for the port's build: none in build/libs nor in $L (build it with Exhume's tools/setup-libs.sh, or set BUMPY_LIBS)"; exit 1; }
        mkdir -p build; ln -s "$L" build/libs
    fi
    $PY ${EXHUME:-$HOME/Exhume}/tools/portbuild.py --config exhume.toml > $T/build.log 2>&1 \
        || { echo "FAIL  bltvga: the port does not build: $(grep -v warning $T/build.log | tail -1)"; exit 1; }
fi
A=""; [ "$1" = "--dos" ] && A="--dos --write-ref"
$PY tools/bltvga.py --config exhume.toml $A > $T/control.log 2>&1; rc=$?
s=$(grep '^all:' $T/control.log)
if [ $rc -eq 0 ] && [ -n "$s" ]; then
    echo "ok    bltvga: the four blitters on the VGA, DOS (DOSBox-X) and the port (vga.c) alike: $s"
else
    echo "FAIL  bltvga: ${s:-$(tail -3 $T/control.log)} (the blitters and ops that differ, then the first cases; all in $T/control.log):"
    grep -E '^  (mm|mp|pm|pp) .* [1-9][0-9]*$' $T/control.log | grep -v '(all)' | sed 's/^/        /'
    sed -n '/^case /,$p' $T/control.log | head -12 | sed 's/^/        /'
    ok=1
fi
# a planted bug: the page-to-page copy's map mask without plane 3 (sys/bltpp.c, a copy in build/):
# its copies must differ (on the card only: the routine fuzz sees the port write's value, not what
# the card does with it, and the page bytes there are plain memory)
sed 's/#define SEQ_MAPMASK_ALL     0x0F02/#define SEQ_MAPMASK_ALL     0x0702/' src/port/sys/bltpp.c > $T/plant-bltpp.c
$PY tools/bltvga.py --config exhume.toml --show 0 --swap src/port/sys/bltpp.c=$T/plant-bltpp.c > $T/plant.log 2>&1
grep -Eq '^  pp     copy +[0-9]+ +[1-9]' $T/plant.log \
    && echo "ok    bltvga: a planted bug (the copy's map mask without plane 3) is caught: $(grep -E '^  pp     copy' $T/plant.log | awk '{print $4 " of " $3}') page-to-page copies differ" \
    || { echo "FAIL  bltvga: a planted bug passed (the copy's map mask without plane 3; $T/plant.log)"; exit 1; }
exit ${ok:-0}
