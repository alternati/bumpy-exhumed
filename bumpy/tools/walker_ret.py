#!/usr/bin/env python3
"""How the sprite list walker of a video mode returns, seen with breaks whose holds are read back
(Exhume's Session.stopped_at: the interrupt frame is zeroed and must be pushed again):

    python3 tools/walker_ret.py MODE [--out build/walker/]      MODE 2 (VGA, the reference) or 0 (CGA, forced)

The video mode is forced after the video menu (held at the menu's exit, 0AB9h:034Bh; for MODE 2 the same
poke changes nothing). At the title a break is set on the first instruction of the mode's walker (segment
0CECh: 0262h, the CGA walker, which ends in retf at 026Ch; 0E29h, the EGA/VGA walker, which ends in retn at
0E33h), which the driver's list draw entry reaches by a near `call ax` (0CECh:2D94h). (Not on the last
instruction: a break is two bytes, a ret is one, and the next routine starts right after it.) Space then
opens the main menu, whose first sprite is drawn through the walker. Held at its entry, the two words at
the stack pointer are read: the near return address (2D96h) and the word above it. A retn goes back to
0CECh:2D96h; a retf takes the word above as its code segment. Breaks are then set a little after the proper
return (0CECh:2D99h) and, for a retf, at that far address; the first break is taken away, and the tool
reports where the game is held next.
Prints `walker:` lines and ends with `walker: MODE n: returns to the caller` or `walker: MODE n: leaves the
code` (status 0 either way; 1 if nothing could be read). The start, up to the hold at the walker's entry,
goes through play_pretty.started: a start that does not get there is tried again in a new session. Game state stays in --out (build/ only)."""
import os, sys, struct, argparse
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import play_pretty as P
import frames, names as N
from play_pretty import ds

SEG = 0xCEC0                                       # the sprite driver's segment in the image
WALK = {0: (0x262, 0x26C, 0xCB), 2: (0xE29, 0xE33, 0xC3)}   # mode: the walker's entry, its last instruction, that one's opcode
CALL, AFTER = 0x2D94, 0x2D99                       # `call ax`; pop si / pop di, three bytes after the return


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('mode', type=int, choices=sorted(WALK)); ap.add_argument('--out', default='build/walker/')
    a = ap.parse_args(); out = a.out.rstrip('/') + '/'; os.makedirs(out, exist_ok=True)
    say = lambda m: print('walker: ' + m, flush=True)
    vm = [int(l.split('\t')[1][3:], 16) for l in open(os.path.join(ROOT, 'symbols.tsv')) if l.split('\t')[0][1:] == N.VIDEO_MODE][0]
    fails = [0]

    def start(s, log, password=None):
        """To the hold at the walker's entry; a RuntimeError (never held there: A slowed emulator
        outran the fixed waits) makes play_pretty.started try again in a new session"""
        fails[0] += 1                                # a control's hook: BUMPY_START_FAIL=N fails the first N starts at once
        if fails[0] <= int(os.environ.get('BUMPY_START_FAIL', '0')): raise RuntimeError('asked to fail (BUMPY_START_FAIL)')
        s.steps('w:10000')
        base = s.find(P.M[1:-1]) - 4 - frames.DS0_IMAGE; seg = base + SEG; brk = base + 0xAB90 + 0x34B
        s.step('b:%X' % brk); s.steps('k:F3', 'w:1500'); s.step('p:' + ds(vm) + ':%02X00' % a.mode); s.step('u:%X' % brk)
        s.steps('w:5000', 'k:F5', 'w:15000')
        off, end, op = WALK[a.mode]; last = seg + off; st = P.stack_area(s)
        if s.dump('en', '%X' % last, 1)[0] != 0xC4 or s.dump('op', '%X' % (seg + end), 1)[0] != op or s.dump('cl', '%X' % (seg + CALL), 2) != b'\xff\xd0':
            raise RuntimeError('the code is not where it was expected')
        say('mode %d (the mode byte reads %d); no break set: stopped at %s' % (a.mode, s.dump('vm', ds(vm), 1)[0], sorted(s.stopped_at(*st)) or 'nothing'))
        L = '%X' % last; s.step('b:' + L); s.steps('k:Space')
        for _ in range(40):
            s.step('w:300'); got = s.stopped_at(*st)
            if got: break
        if got.get(L) != 'still': raise RuntimeError('never held at the walker\'s entry (%r)' % (got,))
        return seg, off, end, op, last, st, L

    st_ = P.started(os.path.join(ROOT, 'build/LINK/out/BUMPY.EXE'), out, say, start=start)
    with st_ as s:
        seg, off, end, op, last, st, L = st_.at
        d = s.dump('stk', '%X' % st[0], st[1])
        at = [i for i in range(len(d) - 3) if struct.unpack_from('<H', d, i + 2)[0] * 16 + struct.unpack_from('<H', d, i)[0] == last]
        # the pushed pair lies right under the stack pointer here (seen: IP, CS, then the live stack); the near
        # return address is looked for rather than assumed
        sp = [k for k in (at[-1] + 4, at[-1] + 6) if struct.unpack_from('<H', d, k)[0] == CALL + 2]
        if not sp: say('the near return address %04X is not above the pushed pair' % (CALL + 2)); return 1
        sp = sp[0]; ret, above = struct.unpack_from('<HH', d, sp)
        say('held at the walker\'s entry 0CEC:%04X, proved by its pair on a stack that does not change; it ends in %s (opcode %02X at 0CEC:%04X); at the stack pointer: %04X, then %04X (the driver segment is %04X)'
            % (off, 'retf' if op == 0xCB else 'retn', op, end, ret, above, seg >> 4))
        far = above * 16 + ret; A = '%X' % (seg + AFTER); F = '%X' % far
        s.step('b:' + A)
        if op == 0xCB and far != seg + ret: s.step('b:' + F)
        s.step('u:' + L); s.steps('w:1500'); got = s.stopped_at(*st)
        rb = [list(s.stop_log)]
        if not got: s.steps('w:3000'); got = s.stopped_at(*st); rb.append(list(s.stop_log))
        # What each readback saw, per break: pairs found, waits of 150 ms until the pair was back
        say('readback: ' + ' | '.join(', '.join('%s: %d pair%s, %d tr%s, %s' % (ad, n, '' if n == 1 else 's', w, 'y' if w == 1 else 'ies', r) for ad, n, w, r in l) for l in rb))
        s.step('s:after')
        if A in got: say('then held at 0CEC:%04X, after the call: the walker came back' % AFTER); say('MODE %d: returns to the caller' % a.mode)
        elif F in got: say('then held at %04X:%04X (%s), the far address the retf took from the stack; not at 0CEC:%04X' % (above, ret, got[F], AFTER)); say('MODE %d: leaves the code' % a.mode)
        else: say('then held at neither break'); return 1
    return 0


if __name__ == '__main__': sys.exit(main())
