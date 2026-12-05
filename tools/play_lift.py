"""Put BUMPY's ball on the lift block of world PRETTY, level 1.


    python3 tools/play_lift.py [--exe EXE] [--out DIR]

    from play_lift import lift
    with Session(...) as s: pretty(s, log); lift(s, log)     # returns when fl1 is 1Ch on cell 14

The route, every step read back from memory (fl1 the ball's path, bfb0 its cell): the bottom row is
crumbling tile 07 (gone on the third bounce, then path 2Dh: a life), so the ball keeps moving: Right
along row 5 from cell 40 to 47 (path 02), Up up column 7 (path 03: 47, 39, 31, 23, 15; Up again at 31
if it stopped there), Left at 15 onto the block (01/15, 01/14, 1Ch/14). Path 1Ch is the lift waiting
for a key (ball_lift_wait); then Right 20h, Down 1Eh, Up 1Dh, Left 1Fh move it one cell.
"""
import os, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from play_pretty import pretty, byte, Session, FL1, BFB0, serve, in_build
import names as N      # The log label follows a rename

LOST = (0x2D, 0x2E)
LIFT = (0x1C, 0x1D, 0x1E, 0x1F, 0x20)


def lift(s, log=print, hold=None):
    """HOLD: a function name; the route's Left at cell 15 is pressed with the game set to be held
    in HOLD's epilogue (ball_hop_left: the hop that Left starts), its locals and globals are logged, and
    the game goes on. Returns as without HOLD; the reading is in lift.held"""
    seen = []
    def st():
        f, c = byte(s, FL1), byte(s, BFB0)
        if not seen or seen[-1] != (f, c): seen.append((f, c))
        return f, c
    for _ in range(40):                                  # along the bottom row, never resting long
        f, c = st()
        if c == 47: break
        if f in LOST: raise RuntimeError('fell off the bottom row (path %02X)' % f)
        s.steps('h:ArrowRight:150')
    for _ in range(40):                                  # Up during a bounce variant (3Fh) falls
        f, c = st()
        if f in (0, 5) or f in LOST: break
    s.steps('h:ArrowUp:300')
    did = set()
    for _ in range(600):
        f, c = st()
        if f in LOST: raise RuntimeError('fell off (path %02X, cell %d)' % (f, c))
        if f in LIFT: break
        if f == 0x0B: raise RuntimeError('hanging at cell %d (a dead end)' % c)
        if c == 31 and f in (0, 5, 0x0D) and 'u' not in did: s.steps('h:ArrowUp:300'); did.add('u')
        elif f == 0x03 and c == 15 and 'l' not in did:
            if hold:
                import frames
                from play_pretty import code_phys, hold_read
                phys, _ = code_phys(s, frames.exit_ip(hold)); s.step('b:%X' % phys)
                s.steps('h:ArrowLeft:200'); r = hold_read(s, hold, log); s.step('u:%X' % phys)
                lift.held = r; log(f'held in {hold}: {r}')
            else: s.steps('h:ArrowLeft:200')
            did.add('l')
    else: raise RuntimeError('not on the lift: ' + ' '.join('%02X/%d' % x for x in seen[-10:]))
    for _ in range(40):                                  # until it waits for a key on 14
        f, c = st()
        if f == 0x1C and c == 14: break
    log('route', ' '.join('%02X/%d' % x for x in seen))
    log('on the lift: %s %02X cell %d' % (N.PATH, f, c))   # Follows a rename
    if (f, c) != (0x1C, 14): raise RuntimeError('the lift is not waiting on cell 14')
    return f, c


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog='play_lift.py')
    ap.add_argument('--exe', default='build/LINK/out/BUMPY.EXE')
    ap.add_argument('--out', default='build/lift/')
    ap.add_argument('--fifo', help='then serve steps from this named pipe, the ball waiting on the lift')
    import names
    ap.add_argument('--hold', nargs='?', const=names.HOP_LEFT, help='hold the route\'s Left at cell 15 in this function (ball_hop_left)')
    a = ap.parse_args(argv)
    in_build(a.out, '--out')                                             # Before any directory is made
    os.makedirs(a.out, exist_ok=True)
    t = time.time()
    def log(*x): print('%5.0fs' % (time.time() - t), *x, flush=True)
    with Session(os.environ.get('BUMPY_DATA', '~/game/data'), a.exe, a.out.rstrip('/') + '/', as_name='BUMPY.EXE') as s:
        pretty(s, log)
        lift(s, log, hold=a.hold)
        if a.fifo: s.step('s:lift'); return serve(s, a.fifo)
        s.steps('h:ArrowRight:60')                       # one move: 20h to cell 15, back to 1Ch
        moved = []
        for _ in range(120):
            f, c = byte(s, FL1), byte(s, BFB0)
            if not moved or moved[-1] != (f, c): moved.append((f, c))
            if (f, c) == (0x1C, 15): break
        log('moved right:', ' '.join('%02X/%d' % x for x in moved))
        s.step('s:lift')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
