"""Compare two traces of exact steps: play_pretty --hold --steps N --exact --trace FILE writes
one line a main-loop pass: `pass<TAB>held<TAB>T0BF9's _BSS (DS:791A-A1B3) in hex`. Two builds stepped the
same way (same keys at the same passes) should give the same trace; this prints the first passes that
differ and the variables (symbols.tsv names) whose bytes differ.

    python3 tools/tracediff.py A.tsv B.tsv [--all]        exit 0: identical; 1: they differ
    python3 tools/tracediff.py --show A.tsv NAME...        NAME's value at every pass (1 byte, or the
                                                           bytes up to the next variable, at most 2)
    python3 tools/tracediff.py --golden A.tsv > G.tsv      an earlier pass: a golden file, `pass<TAB>held<TAB>SHA-1
                                                           of the _BSS bytes`: no game state in it (_BSS
                                                           holds level data: area0), so it can be committed;
                                                           A or B may be one (the passes, not the names)
"""
import os, sys, bisect, hashlib
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE = 0x791A


def variables():
    v = {}
    for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1 and f[1].startswith('DS:'):
            a = int(f[1][3:], 16)
            if BASE <= a < 0xA1B4: v[a] = f[0].lstrip('_')
    return v


def load(p):
    return [(int(f[0]), int(f[1]), bytes.fromhex(f[2])) for f in (l.rstrip('\n').split('\t') for l in open(p))
            if len(f) == 3 and not f[0].startswith('#')]


def sha(b): return hashlib.sha1(b).digest()


def golden(t): return len(t) > 0 and len(t[0][2]) == 20      # A golden file's lines hold SHA-1s


def name_at(v, starts, a):
    k = bisect.bisect_right(starts, a) - 1
    return f'{v[starts[k]]}+{a - starts[k]}' if k >= 0 and a != starts[k] else v.get(a, '?%04X' % a)


def main(argv):
    v = variables(); starts = sorted(v)
    if argv[:1] == ['--show']:
        t = load(argv[1]); byname = {n: a for a, n in v.items()}
        for p, h, b in t:
            vals = []
            for n in argv[2:]:
                a = byname[n]; k = starts.index(a); z = min(2, (starts[k + 1] if k + 1 < len(starts) else a + 1) - a)
                vals.append('%s=%0*X' % (n, 2 * z, int.from_bytes(b[a - BASE:a - BASE + z], 'little')))
            print(p, ' '.join(vals))
        return 0
    if argv[:1] == ['--golden']:
        print('# Pass, held, SHA-1 of T0BF9\'s _BSS (DS:791A-A1B3) at the hold (tools/tracediff.py)')
        for p, h, b in load(argv[1]): print(f'{p}\t{h}\t{sha(b).hex()}')
        return 0
    A, B = load(argv[0]), load(argv[1]); every = '--all' in argv; diff = 0
    if golden(A) or golden(B):                                # Compare digests
        A = [(p, h, b if golden(A) else sha(b)) for p, h, b in A]; B = [(p, h, b if golden(B) else sha(b)) for p, h, b in B]
    if len(A) != len(B): print(f'{len(A)} passes vs {len(B)}')
    for (p, ha, a), (q, hb, b) in zip(A, B):
        if ha != hb: print(f'pass {p}: held {ha} vs {hb}')
        d = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        if not d and ha == hb: continue
        diff += 1
        if len(a) == 20 and d:
            if every or diff <= 5: print(f'pass {p}: the _BSS digests differ (full traces name the variables)')
            continue
        diff -= 1
        if not d: diff += 1; continue
        diff += 1
        if not every and diff > 5: continue
        names = sorted({name_at(v, starts, BASE + i).split('+')[0] for i in d})
        print(f'pass {p}: {len(d)} bytes differ: ' + ' '.join(names[:12]) + (' ...' if len(names) > 12 else ''))
        if not every and diff == 5: print('... (--all for every pass)')
    print('identical' if not diff and len(A) == len(B) else f'{diff} passes differ')
    return 0 if not diff and len(A) == len(B) else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
