"""Record a session that reaches world 2 with the game's inputs only.

    ../exhume/.venv/bin/python tools/record_world2.py OUTDIR

The replay DOS build (build/replay/BUMPY.EXE, `replay.py build`) records when it finds no REPLAY.IN.
It is driven here in one js-dos session (Exhume's rungame_session) whose next keys depend on what the
game shows, read from its memory: the password ACCESS stepped in letter by letter with the arrows
(play_pretty's checked stepping), the copy-protection question's number stepped with Right and Left
until it is the one copy_protect wants (read from its frame), fire, then world 2's map and its first
level, a little play, F12 held (the recording's stop key). Nothing is written into the game's memory,
so the recording replays: the keys are all it holds. OUTDIR gets RECORD.OUT, STATE.OUT and shots
(under build/: game state is never committed).
"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N

WORLD = 0x7C42      # world_id in the replay build (its _BSS lies 290h higher than the exact link's DS:79B2)


def main(out):
    out = P.in_build(out, 'OUTDIR').rstrip('/') + '/'
    os.makedirs(out, exist_ok=True)
    exe = os.path.join(ROOT, 'build', 'replay', 'BUMPY.EXE')
    log = lambda *a: print(*a, flush=True)
    s = P.Session(os.environ.get('BUMPY_DATA', '~/game/data'), exe, out, as_name='BUMPY.EXE')
    try:
        s.steps('w:10000', 'k:F3', 'w:5000', 'k:F5', 'w:15000', 's:title', 'h:Space:300', 'w:8000', 's:menu')
        for _ in range(3): s.steps('h:ArrowDown:250', 'w:700')
        s.steps('h:Enter:250', 'w:4000', 's:password')
        pa = P.LETTERS
        if s.dump('pw', P.ds(pa), 6) != b'AAAAAA':
            big = s.dump('big', P.ds(4), 0xFFF0); pa = big.find(b'AAAAAA\0') + 4
        word = 'ACCESS'
        for i, ch in enumerate(word):
            for _ in range(60):
                c = P.byte(s, pa + i)
                if c == ord(ch): break
                s.steps('k:ArrowDown' if c < ord(ch) else 'k:ArrowUp', 'w:250')
            if i == len(word) - 1: break
            skip = False
            for _ in range(10):
                if not skip: s.steps('k:ArrowRight', 'w:300')
                skip = False
                b0 = s.dump('b', P.ds(pa), 6); s.steps('k:ArrowDown', 'w:300'); b1 = s.dump('b', P.ds(pa), 6)
                if b1[i] != b0[i]: s.steps('k:ArrowUp', 'w:300'); continue
                if b1[i + 1] == b0[i + 1]: skip = True; continue
                break
        got = s.dump('pw', P.ds(pa), 6); log('password', got)
        if got != word.encode(): raise RuntimeError(f'password reads {got!r}')
        s.steps('s:typed', 'h:Space:250', 'w:9000', 's:pwok')
        for _ in range(3): s.steps('h:ArrowUp:250', 'w:700')
        s.steps('h:Enter:250', 'w:3000')
        for t in range(40):
            if P.byte(s, P.QFLAG) == 1: break
            if t in (20, 30): s.steps('h:Enter:250', 'w:3000'); log('no question yet: Enter again')
            s.steps('w:500')
        else: raise RuntimeError('no question on screen')
        s.step('s:question')
        big = s.dump('frame', P.ds(4), 0xFFF0)
        t = frames.find(big, N.COPY_PROTECT).get('tab2')
        if t is None: raise RuntimeError("copy_protect's frame not found")
        want = P.byte(s, t + 50); va = t + 52
        log('want', want, 'at DS:%X' % (t + 50))
        for _ in range(200):
            v = P.byte(s, va)
            if v == want: break
            s.steps('k:ArrowRight' if v < want else 'k:ArrowLeft', 'w:150')
        v = P.byte(s, va); log('answer', v)
        if v != want: raise RuntimeError(f'the number reads {v}, not {want}')
        s.step('s:answer')
        for _ in range(5):
            s.steps('h:Space:250', 'w:2000')
            if P.byte(s, P.QFLAG) != 1: break
        if P.byte(s, P.QFLAG) == 0xFF: raise RuntimeError('the answer was refused')
        s.steps('w:6000', 's:map2')
        log('world_id', P.byte(s, WORLD))  # a log label
        s.steps('h:Space:300', 'w:8000', 's:level2', 'h:ArrowRight:1500', 'w:1500', 'h:ArrowUp:1500', 'w:2000',
                'h:ArrowLeft:2000', 'w:3000', 's:play2', 'h:F12:2000', 'w:8000')
        for f in ('RECORD.OUT', 'STATE.OUT'): log(s.step('f:' + f))
    finally:
        s.close()


if __name__ == '__main__':
    main(sys.argv[1])
