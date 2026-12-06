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
only if every function was held and the game went on.
The start goes through play_pretty.started: if the main menu's loop is not on the call stack after
it, a new session is tried (three in all), each failure logged as `hold_asm: start N of 3 failed`."""
import os, sys, argparse
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--out', default='build/holdasm/'); ap.add_argument('--boot', action='append', default=[], metavar='FUNC'); ap.add_argument('funcs', nargs='*')
    a = ap.parse_args(); out = a.out.rstrip('/') + '/'; os.makedirs(out, exist_ok=True); bad = [0]
    say = lambda m: print('hold_asm: ' + m, flush=True)

    def hold(s, f, key=None):
        hs = frames.hold_points(f)                       # Every exit; a thunk's far routine
        if not hs: say('%s: no hold point' % f); return False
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
        return 'fresh' in got.values()

    fails = [0]

    def start(s, log, password=None):
        """To the main menu, proved by its loop on the call stack; a RuntimeError makes
        play_pretty.started try again in a new session (a slowed emulator outran the fixed waits)"""
        fails[0] += 1                                # a control's hook: BUMPY_START_FAIL=N fails the first N starts at once
        if fails[0] <= int(os.environ.get('BUMPY_START_FAIL', '0')): raise RuntimeError('asked to fail (BUMPY_START_FAIL)')
        s.steps('w:10000', 'k:F3', 'w:5000'); boot = []
        for f in a.boot: boot.append(hold(s, f, 'k:F5'))             # Armed at the sound menu, F5 pressed after
        if not a.boot: s.steps('k:F5', 'w:15000')
        s.steps('k:Space', 'w:8000')
        try: chain = [c[2] for c in frames.chain(s.dump('big', P.ds(4), 0xFFF0))]
        except Exception: chain = []
        if N.MENU_RUN not in chain: raise RuntimeError('the menu loop is not on the call stack after the start (%s)' % (' < '.join(chain) or 'unreadable'))
        return boot

    st_ = P.started(os.path.join(ROOT, 'build/LINK/out/BUMPY.EXE'), out, say, start=start)
    with st_ as s:
        ok = list(st_.at) + [hold(s, f) for f in a.funcs or (N.ASM_PAIR, N.ASM_FAR)]
        st = P.stack_area(s)
        x = s.dump('s1', '%X' % st[0], st[1]); s.steps('w:1500'); y = s.dump('s2', '%X' % st[0], st[1]); s.step('s:after')
        say('afterwards the menu %s' % ('runs on (the stack changes)' if x != y else 'does NOT run on'))
        bad = (not all(ok)) or x == y
    say('all held' if not bad else 'NOT all held'); return int(bad)


if __name__ == '__main__': sys.exit(main())
