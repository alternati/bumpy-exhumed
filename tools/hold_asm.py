#!/usr/bin/env python3
"""Hold the game in assembly functions that have no frame, at frames.hold_point's place (a bare ret
cannot take a break), and read the hold back (Exhume's Session.stopped_at):

    python3 tools/hold_asm.py [--out build/holdasm/] [FUNC...]     default: names.ASM_PAIR, names.ASM_BEFORE

Boots to the main menu (VGA), then for each FUNC: a break at its hold point, up to 3 s for the hold, the
break taken away. Prints one `hold_asm:` line per function (its hold point's kind, the two bytes replaced,
`held (fresh)` or `not held`), and that the menu still runs afterwards (the stack changes again). Status 0
only if every function was held and the game went on."""
import os, sys, argparse
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--out', default='build/holdasm/'); ap.add_argument('funcs', nargs='*')
    a = ap.parse_args(); out = a.out.rstrip('/') + '/'; os.makedirs(out, exist_ok=True); bad = 0
    say = lambda m: print('hold_asm: ' + m, flush=True)
    with P.Session(os.environ.get('BUMPY_DATA', '~/game/data'), os.path.join(ROOT, 'build/LINK/out/BUMPY.EXE'), out, as_name='BUMPY.EXE') as s:
        s.steps('w:10000', 'k:F3', 'w:5000', 'k:F5', 'w:15000', 'k:Space', 'w:8000')
        for f in a.funcs or (N.ASM_PAIR, N.ASM_BEFORE):
            h = frames.hold_point(f)
            if not h: say('%s: no hold point' % f); bad = 1; continue
            phys, cs = P.code_phys(s, h[0]); st = P.stack_area(s); B = '%X' % phys
            line = s.step('b:' + B)[-1]; got = {}
            for _ in range(15):
                s.step('w:200'); got = s.stopped_at(*st)
                if got: break
            s.step('u:' + B)
            say('%s: hold point %04X (%s), %s: %s' % (f, h[0], h[1], line.split('(')[-1].rstrip(')'), 'held (%s)' % got[B] if B in got else 'not held'))
            if got.get(B) != 'fresh': bad = 1
        x = s.dump('s1', '%X' % st[0], st[1]); s.steps('w:1500'); y = s.dump('s2', '%X' % st[0], st[1]); s.step('s:after')
        say('afterwards the menu %s' % ('runs on (the stack changes)' if x != y else 'does NOT run on')); bad |= x == y
    say('all held' if not bad else 'NOT all held'); return bad


if __name__ == '__main__': sys.exit(main())
