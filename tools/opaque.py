"""Count the opaque names left in symbols.tsv, per module (to plan naming runs).

    python3 tools/opaque.py [--list MODULE] [--tsv OUT.tsv]

A symbol's module comes from the exact link's map (build/LINK/out/BUMPY.MAP, `make exact`): the segment
line (`SEG:START LEN C=... S=... G=... M=module`) that holds its address; DS:XXXX symbols are looked up
in DGROUP's lines. Opaque names are of two kinds:
  placeholder  listing-style names: sub_1XXXX, g_XXXX, s_XXXX, loc_/byte_/word_/unk_...
  short        chosen but cryptic names with no word in them: at most 7 characters, no underscore, and
               ending in a digit (st2, pd0, k7, gvi0, fill40), or one of CRYPTIC below
  filler       honest names of unreferenced fillers: pad1, spare1, unused1, fill41: not opaque
Everything else counts as named (a name with a word in it; the C library's names too).
--list MODULE prints that module's opaque names; --tsv writes the table (names only, no game data).
"""
import os, re, sys, bisect
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAP = os.path.join(ROOT, 'build', 'LINK', 'out', 'BUMPY.MAP')
PLACEHOLDER = re.compile(r'(sub|loc|byte|word|dword|unk|off|seg|nullsub)_[0-9A-Fa-f]+$|[gs]_[0-9A-F]{4}$')
# A variable nothing references, named as what it is (tools/fillernames.py's short forms): not opaque
FILLER = re.compile(r'(unused|spare|pad|padding|fill|filler)_?\d*$')
SHORT = re.compile(r'[a-z]{1,6}\d+[a-z]?\d*$')
# Short names without a digit that say nothing: one per line in map/opaque-cryptic.txt (a tool must
# not quote a symbol's name: controls/rename.sh). Not in [rename] also: a renamed one is no longer cryptic.
CRYPTIC = set(open(os.path.join(ROOT, 'map', 'opaque-cryptic.txt')).read().split())


def kind(name):
    if PLACEHOLDER.match(name): return 'placeholder'
    if FILLER.match(name): return 'filler'
    if (len(name) <= 7 and '_' not in name and SHORT.match(name)) or name in CRYPTIC: return 'short'
    return 'named'


def segments():
    """[(segment, start, end, module, class)] from the map's detailed segment lines"""
    out = []
    for l in open(MAP, encoding='latin1'):
        f = l.split()
        if len(f) >= 6 and ':' in f[0] and f[2].startswith('C=') and f[5].startswith('M='):
            seg, off = f[0].split(':'); n = int(f[1], 16)
            out.append((seg, int(off, 16), int(off, 16) + n, f[5][2:], f[2][2:], 'G=DGROUP' in l))
    return out


def modules():
    """{symbol: (module, 'code'|'data')} for symbols.tsv, and the DGROUP segment value"""
    segs = segments(); dgroup = next(s[0] for s in segs if s[5])
    out = {}
    for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) < 2 or ':' not in f[1] or l.startswith('#'): continue
        seg, off = f[1].split(':'); off = int(off, 16); data = seg == 'DS'
        seg = dgroup if data else seg
        hit = [s for s in segs if s[0] == seg and s[1] <= off < s[2] and s[5] == data]
        if not hit:          # a symbol at a segment's end, or in a zero-length one: the nearest start below
            cand = [s for s in segs if s[0] == seg and s[1] <= off and s[5] == data]
            hit = cand[-1:] if cand else []
        out[f[0].lstrip('_')] = (hit[0][3] if hit else '?', 'data' if data else 'code', f[2] if len(f) > 2 else '')
    return out


def main(argv):
    m = modules(); tab = {}
    for name, (mod, what, src) in m.items():
        k = 'named' if src == 'library' else kind(name)
        if k == 'filler': k = 'named'
        tab.setdefault(mod, {}).setdefault((what, k), []).append(name)
    if '--list' in argv:
        mod = argv[argv.index('--list') + 1]
        for (what, k), names in sorted(tab.get(mod, {}).items()):
            if k != 'named': print(f'{what} {k} ({len(names)}): ' + ' '.join(sorted(names)))
        return 0
    cols = [('code', 'named'), ('code', 'placeholder'), ('code', 'short'), ('data', 'named'), ('data', 'placeholder'), ('data', 'short')]
    rows = []
    for mod, d in tab.items():
        c = [len(d.get(x, [])) for x in cols]
        rows.append((c[1] + c[2] + c[4] + c[5], mod, c))
    rows.sort(key=lambda r: (-r[0], r[1]))
    head = 'module\topaque\tcode named\tcode placeholder\tcode short\tdata named\tdata placeholder\tdata short'
    lines = [head] + [f'{mod}\t{o}\t' + '\t'.join(map(str, c)) for o, mod, c in rows]
    tot = [sum(r[2][i] for r in rows) for i in range(6)]
    lines.append(f'TOTAL\t{sum(r[0] for r in rows)}\t' + '\t'.join(map(str, tot)))
    if '--tsv' in argv: open(argv[argv.index('--tsv') + 1], 'w').write('\n'.join(lines) + '\n')
    print('\n'.join(lines))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
