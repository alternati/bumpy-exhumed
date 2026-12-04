"""Start BUMPY in world PRETTY, level 1, in a js-dos session, every input read back from memory.


    python3 tools/play_pretty.py [--exe EXE] [--out DIR] [--fifo PATH]

    from play_pretty import pretty
    with Session(...) as s: pretty(s, log)          # returns when the ball rests in cell 40

The password is written into the "AAAAAA" string (DS:25A6) with a p: step (86 s to the level instead
of 166 s); with poke=False each letter is stepped with
ArrowDown/ArrowUp until its byte is right, and each ArrowRight is checked (one Down after it must change
the next letter, not this one). The copy-protection question is drawn from the seed g_119C (DS:119C):
poked to 0x1234 it asks for 7 (k = 4). The answer is a stack byte,
found at DS:B1DE, and when that does not count up with Right it is found again by comparing dumps.
Space is held, not tapped (a tap was lost once). Then the PRETTY map: Space until bfb0 (DS:856E) is 40.
With --fifo PATH the session then serves steps from a named pipe, as rungame_session.py --fifo does.
Needs the game data (BUMPY_DATA, default ~/game/data) and Exhume (EXHUME, default ~/Exhume).
"""
import os, sys, time
EXHUME = os.path.expanduser(os.environ.get('EXHUME', '~/Exhume'))
sys.path.insert(0, os.path.join(EXHUME, 'tools'))
from rungame_session import Session

M = '@Turbo C++ - Copyright 1990+'          # C0's string is at DS:4
def ds(x): return M + '%X' % (x - 4)
FL1, BFB0, LETTERS, SEED, ANSWER = 0x792C, 0x856E, 0x25A6, 0x119C, 0xB1DE
PASSWORD = 'PRETTY'


def byte(s, addr): return s.dump('m', ds(addr), 1)[0]


def pretty(s, log=print, poke=True):
    s.steps('w:10000', 'k:F3', 'w:5000', 'k:F5', 'w:15000', 'k:Space', 'w:10000')
    for _ in range(3): s.steps('k:ArrowDown', 'w:300')
    s.steps('k:Enter', 'w:3000')                                   # the password screen
    pa = LETTERS
    if s.dump('pw', ds(pa), 6) != b'AAAAAA':                       # not where it was found first
        big = s.dump('big', ds(4), 0xFFF0); pa = big.find(b'AAAAAA\0') + 4
    if poke:
        # Write the letters instead of stepping them (one tap per letter step, ~100 s)
        s.step('p:' + ds(pa) + ':' + PASSWORD.encode().hex().upper())
    for i, ch in enumerate(PASSWORD if not poke else ''):
        for _ in range(60):
            c = byte(s, pa + i)
            if c == ord(ch): break
            s.steps('k:ArrowDown' if c < ord(ch) else 'k:ArrowUp', 'w:250')
        if i == len(PASSWORD) - 1: break
        skip = False
        for _ in range(10):                                        # ArrowRight, checked
            if not skip: s.steps('k:ArrowRight', 'w:300')
            skip = False
            b0 = s.dump('b', ds(pa), 6); s.steps('k:ArrowDown', 'w:300'); b1 = s.dump('b', ds(pa), 6)
            if b1[i] != b0[i]: s.steps('k:ArrowUp', 'w:300'); continue      # the Right was lost
            if b1[i + 1] == b0[i + 1]: skip = True; continue                   # the Down was lost
            break
    got = s.dump('pw', ds(pa), 6)
    log('password', got)
    if got != b'PRETTY':
        # the last check's Down may have stepped the next letter: put each letter right again
        raise RuntimeError(f'password reads {got!r}')
    s.steps('k:Space', 'w:9000')
    for _ in range(3): s.steps('k:ArrowUp', 'w:300')
    s.step('p:' + ds(SEED) + ':3412')                              # g_119C = 0x1234: the answer is 7
    s.steps('k:Enter', 'w:3000')
    va = ANSWER
    v0 = byte(s, va); ok = False
    for _ in range(3):                                             # a held Right can be lost too
        s.steps('h:ArrowRight:200', 'w:500')
        if 0 < byte(s, va) - v0 < 4 and byte(s, va) < 20: ok = True; break
    if not ok:                                                     # find the answer byte again
        a0 = s.dump('a', ds(4), 0xFFF0); s.steps('h:ArrowRight:200', 'w:500')
        a1 = s.dump('a', ds(4), 0xFFF0); s.steps('h:ArrowRight:200', 'w:500')
        a2 = s.dump('a', ds(4), 0xFFF0)
        cand = [j for j in range(len(a0)) if a0[j] < a1[j] < a2[j] < 20]
        if not cand: raise RuntimeError('the answer byte was not found')
        va = cand[-1] + 4
    for _ in range(40):
        v = byte(s, va)
        if v == 7: break
        s.steps('k:ArrowRight' if v < 7 else 'k:ArrowLeft', 'w:250')
    log('answer', v, 'at DS:%X' % va)
    for _ in range(5):
        s.steps('h:Space:250', 'w:3000')
        if byte(s, va) != 7: break
    for t in range(40):                                            # the PRETTY map, then level 1
        c = byte(s, BFB0)
        if c == 40: break
        if t % 6 == 2: s.steps('h:Space:250')
        s.steps('w:1000')
    s.steps('w:2000')
    f, c = byte(s, FL1), byte(s, BFB0)
    log('in level: fl1 %02X cell %d' % (f, c))
    if c != 40: raise RuntimeError(f'not in PRETTY level 1 (cell {c})')
    return f, c


def main(argv):
    import argparse
    ap = argparse.ArgumentParser(prog='play_pretty.py')
    ap.add_argument('--exe', default='build/LINK/out/BUMPY.EXE')
    ap.add_argument('--out', default='build/pretty/')
    ap.add_argument('--fifo')
    a = ap.parse_args(argv)
    os.makedirs(a.out, exist_ok=True)
    t = time.time()
    def log(*x): print('%5.0fs' % (time.time() - t), *x, flush=True)
    with Session(os.environ.get('BUMPY_DATA', '~/game/data'), a.exe, a.out.rstrip('/') + '/', as_name='BUMPY.EXE') as s:
        pretty(s, log)
        s.step('s:level')
        if not a.fifo: return 0
        fifo = os.path.abspath(a.fifo)
        if os.path.exists(fifo): os.remove(fifo)
        os.mkfifo(fifo)
        with open(fifo + '.out', 'w', buffering=1) as o:
            o.write('ready\n')
            try:
                while True:
                    with open(fifo) as f:
                        for line in f:
                            line = line.strip()
                            if not line: continue
                            if line == 'q': o.write('> q\nbye\n'); return 0
                            o.write('> ' + line + '\n')
                            for st in (x.strip() for x in line.split(';')):
                                if st:
                                    for l in s.step(st): o.write(l + '\n')
                            o.write('ok\n')
            finally:
                os.remove(fifo)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
