#!/usr/bin/env python3
"""PRETTY level 1 played from the start to the exit, one main-loop pass a step (an earlier pass's route).

    python3 tools/route_pretty1.py [--out build/route/] [--trace build/route/route.tsv] [--max 1100]

The route, chosen each pass from the game's own state (cells count from 0, 8 a row):
  1. The floor (row 5) crumbles one step per departure (tiles 07 -> 08 -> 09 -> 00; landing on 00 is the
     fall, path 2Dh): each cell is left twice only, Up for the item two rows up, then Right.
  2. Under row 2's 0Eh tiles the ball hangs (paths 0Ah/0Bh) until Down; Down waits while the monster is
     near (row 5 from one column left to three right, row 4 within one column, cells 38/39 for columns 4+).
  3. Cell 47: Up carries the ball to cell 15; Left hops onto the lift (tile 16h, cell 14).
  4. The lift is steered with the arrows between the 0Ch spike walls (cells 12, 3, 10, 1, 8) to cell 0,
     the last item, and back to cell 13; Right there hops into the open exit (cell 14, tile 20h).
Prints each change of state, each item's pass, and at the end one line:
    route: finished F dead D items N pass P
Exit status 0 only when the level is finished. The trace (--trace) is play_pretty.step_frames' format; it and
the session's dumps hold game state: build/ only."""
import os, sys, time, struct
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N
from play_pretty import ds

LIFT_OUT = {14: 'ArrowLeft', 13: 'ArrowUp', 5: 'ArrowLeft', 4: 'ArrowDown', 12: 'ArrowLeft', 11: 'ArrowUp', 3: 'ArrowLeft',
            2: 'ArrowDown', 10: 'ArrowLeft', 9: 'ArrowUp', 1: 'ArrowLeft'}
LIFT_BACK = {0: 'ArrowRight', 1: 'ArrowDown', 9: 'ArrowRight', 10: 'ArrowUp', 2: 'ArrowRight', 3: 'ArrowDown', 11: 'ArrowRight',
             12: 'ArrowUp', 4: 'ArrowRight', 5: 'ArrowDown', 13: 'ArrowRight', 14: 'ArrowRight', 15: 'ArrowLeft'}


class Route:
    """policy(path, cell, monster cell, items left) -> the key to hold for the next pass, or None"""
    def __init__(self): self.stage = 0; self.got = set(); self.items = None

    def policy(self, f, c, m, it):
        if self.items is not None and it < self.items: self.got.add(c)
        self.items = it
        mrow, mcol, col = m // 8, m % 8, c % 8
        if self.stage == 0:                          # the floor: each column's item, hanging while the monster passes
            danger = (mrow == 5 and col - 1 <= mcol <= col + 3) or (mrow == 4 and abs(mcol - col) <= 1) or (m in (38, 39) and col >= 4)
            if f in (0x0A, 0x0B): return None if danger else 'ArrowDown'
            if c == 47: self.stage = 1; return 'ArrowUp'
            if c >= 40:
                if (c - 16) not in self.got: return 'ArrowUp'
                if mrow == 5 and col + 1 <= mcol <= col + 3: return 'ArrowUp'
                return 'ArrowRight'
            return None
        if self.stage == 1:                          # Up from 47 to 15, Left onto the lift
            if c == 47: return 'ArrowUp'
            if c == 15 and f != 0x1C: return 'ArrowLeft'
            if f == 0x1C: self.stage = 2
            return None
        return (LIFT_BACK if 0 in self.got else LIFT_OUT).get(c)


def play(s, log=print, maxp=1100, trace=None):
    """drives a session held at the level start to the exit; returns (finished, dead, items, pass, item passes)"""
    sym = {l.split('\t')[0][1:]: int(l.split('\t')[1][3:], 16) for l in open(os.path.join(ROOT, 'symbols.tsv')) if '\tDS:' in l}
    phys = P.hold_at_start(s, N.LOOP_A, log)
    ob = P.code_phys(s, frames.exit_ip(N.LOOP_B))[0]
    st, ln = P.stack_area(s)
    r = Route(); down = None; last = None; taken = []; res = (0, 0, -1, -1)
    for i in range(maxp):
        held = s.step_loop(phys, ob, st, ln)
        d = s.dump('fr', ds(4), 0xA1B0)
        if trace: trace.write('%d\t%d\t%s\t%s\n' % (i, held, d[P.BSS[0] - 4:P.BSS[1] - 4].hex(), d[:P.BSS[0] - 4].hex())); trace.flush()
        b = lambda n: d[sym[n] - 4]
        lv = struct.unpack('<H', d[sym['level_now'] - 4:sym['level_now'] - 2])[0]; row5 = d[lv - 4 + 40:lv - 4 + 48].hex()
        f, c, m, it = b('g_path'), b('cell_ix'), b('monster_cell_ix'), b('num_items')
        if taken and it < taken[-1][1] or not taken and r.items is not None and it < r.items: log('item: %d left at pass %d (cell %d)' % (it, i, c))
        if not taken or it < taken[-1][1]: taken.append((i, it))
        line = 'path %02X cell %d row5 %s monster %d | items %d open %d out %d finished %d dead %d | key %s' % (
            f, c, row5, m, it, b('exit_open_cur'), b('ball_out_b0'), b('g_finished_board'), b('balldead'), down)
        if line != last: log('%3d %s%s' % (i, '' if held else '(not held) ', line)); last = line
        res = (b('g_finished_board'), b('balldead'), it, i)
        if res[0] or res[1] or not held: break
        k = r.policy(f, c, m, it)
        if k != down:
            if down: s.step('U:' + down)
            if k: s.step('D:' + k)
            down = k
    if down: s.step('U:' + down)
    return res + ([p for p, n in taken[1:]],)


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog='route_pretty1.py')
    ap.add_argument('--exe', default='build/LINK/out/BUMPY.EXE')
    ap.add_argument('--out', default='build/route/')
    ap.add_argument('--trace')
    ap.add_argument('--max', type=int, default=1100)
    a = ap.parse_args(argv)
    P.in_build(a.out, '--out')
    if a.trace: P.in_build(a.trace, '--trace')
    os.makedirs(a.out, exist_ok=True)
    t0 = time.time()
    def log(*x): print('%5.0fs' % (time.time() - t0), *x, flush=True)
    tr = open(a.trace, 'w') if a.trace else None
    with P.started(a.exe, a.out, log) as s:
        fin, dead, items, p, taken = play(s, log, a.max, tr)
        s.step('s:end')
    if tr: tr.close()
    log('item passes', ' '.join(map(str, taken)))
    print('route: finished %d dead %d items %d pass %d' % (fin, dead, items, p), flush=True)
    return 0 if fin else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
