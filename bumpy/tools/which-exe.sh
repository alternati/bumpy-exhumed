#!/bin/sh
# Stop, and say what to do, when BUMPY.EXE is the copy that circulates: two of its bytes were changed to skip
# the question about the manual, so the gate would fail with it (docs/BUILDING.md). Any other file passes.
f=${BUMPY_EXE:-$HOME/game/BUMPY.EXE}
[ -f "$f" ] || exit 0
s=$( (sha1sum < "$f" || shasum < "$f") 2>/dev/null | cut -c1-40)
[ "$s" = 827723766d85aee5d041725dc398bd06bd874222 ] || exit 0
echo "$f is the copy that circulates, with two bytes changed; the sources rebuild the program before that change." >&2
echo "docs/BUILDING.md, 'Which BUMPY.EXE', has the commands that put the two bytes back in a copy." >&2
exit 1
