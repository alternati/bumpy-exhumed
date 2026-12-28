#!/usr/bin/env python3
"""levelstats.py [DATA_DIR]: which tile, wall and item numbers the levels use, and in how many levels.

Reads D1.BUM .. D9.BUM (default ~/game/data) with tools/bumdec.py's unpacker and prints, per grid, each
number that occurs with its count of cells and of levels. It prints counts only, no level content; the
data files stay where they are. Use: to see which of the numbers the code and tables know are met in play,
and which names in bumpy.h describe something the levels never contain."""
import collections, glob, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bumdec
d = sys.argv[1] if len(sys.argv) > 1 else os.path.expanduser('~/game/data')
cells = [collections.Counter() for _ in range(3)]
levs = [collections.Counter() for _ in range(3)]
n = 0
for f in sorted(glob.glob(os.path.join(d, 'D?.BUM'))):
    for rec in bumdec.levels(bumdec.unpack(open(f, 'rb').read())):
        grids = (rec['tile'], rec['wall'], rec['item'])
        if not any(any(x) for x in grids):
            continue
        n += 1
        for g in range(3):
            part = grids[g]
            cells[g].update(part)
            levs[g].update(set(part))
print('%d levels with something on the board' % n)
for g, name in enumerate(('tile', 'wall', 'item')):
    print(name + ': ' + ', '.join('%02Xh %d/%d' % (v, cells[g][v], levs[g][v]) for v in sorted(cells[g]) if v))
