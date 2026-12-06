#!/usr/bin/env python3
"""Hold the game in assembly functions that have no frame, at frames.hold_point's place (a bare ret
cannot take a break), and read the hold back (Exhume's Session.stopped_at):

    python3 tools/hold_asm.py [--out build/holdasm/] [--boot FUNC] [FUNC...]     default: names.ASM_PAIR, names.ASM_FAR

--boot FUNC: FUNC's breaks are set at the sound menu and F5 is pressed after (a function that runs
while the game loads and the title music starts); up to 12 s for the hold.

Boots to the main menu (VGA), then for each FUNC: a break at each of its hold points (frames.hold_points,
one per ret; for a far-call thunk the far routine's exit), up to 3 s for a hold, the breaks taken
away. Prints one `hold_asm:` line per function (each hold point's address, kind and the two bytes replaced,
then `held at ADDR (fresh)` or `not held`), and that the menu still runs afterwards (the stack changes again). Status 0
only if every function was held and the game went on."""
import os, sys, argparse
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--out', default='build/holdasm/'); ap.add_argument('--boot', action='append', default=[], metavar='FUNC'); ap.add_argument('funcs', nargs='*')
    a = ap.parse_args(); out = a.out.rstrip('/') + '/'; os.makedirs(out, exist_ok=True); bad = 0
    say = lambda m: print('hold_asm: ' + m, flush=True)
    with P.Session(os.environ.get('BUMPY_DATA', '~/game/data'), os.path.join(ROOT, 'build/LINK/out/BUMPY.EXE'), out, as_name='BUMPY.EXE') as s:
        s.steps('w:10000', 'k:F3', 'w:5000')
        todo = [(f, 'k:F5') for f in a.boot] or [(None, 'k:F5')]       # Armed at the sound menu, F5 pressed after
        todo += [(None, 'k:Space')] + [(f, None) for f in a.funcs or (N.ASM_PAIR, N.ASM_FAR)]
        for f, key in todo:
            if f is None: s.steps(key, 'w:15000' if key == 'k:F5' else 'w:8000'); continue
            hs = frames.hold_points(f)                       # Every exit; a thunk's far routine
            if not hs: say('%s: no hold point' % f); bad = 1; continue
            st = P.stack_area(s); at = {}; saved = []
            for ip, kind in hs:
                B = '%X' % P.code_phys(s, ip)[0]; at[B] = (ip, kind); saved.append(s.step('b:' + B)[-1].split('(')[-1].rstrip(')'))
            got = {}
            if key: s.steps(key)
            for _ in range(60 if key else 15):
                s.step('w:200'); got = s.stopped_at(*st)
                if got: break
            for B in at: s.step('u:' + B)
            if key: s.steps('w:15000')
            desc = ', '.join('%04X (%s), %s' % (ip, kind, sv) for (ip, kind), sv in zip(hs, saved))
            say('%s: %d hold point%s: %s: %s' % (f, len(hs), '' if len(hs) == 1 else 's', desc,
                ', '.join('held at %04X (%s)' % (at[B][0], v) for B, v in got.items()) or 'not held'))
            if 'fresh' not in got.values(): bad = 1
        x = s.dump('s1', '%X' % st[0], st[1]); s.steps('w:1500'); y = s.dump('s2', '%X' % st[0], st[1]); s.step('s:after')
        say('afterwards the menu %s' % ('runs on (the stack changes)' if x != y else 'does NOT run on')); bad |= x == y
    say('all held' if not bad else 'NOT all held'); return bad


if __name__ == '__main__': sys.exit(main())
