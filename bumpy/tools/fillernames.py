"""Honest names of the SAME _BSS key for variables that have no meaning to recover.

    python3 tools/fillernames.py MEANINGS.tsv [...] > RENAMES.tsv

MEANINGS.tsv lines are `old<TAB>meaning<TAB>evidence<TAB>sure|probable|unused` (map/meanings-run58-*.tsv);
only the `unused` lines are taken. A variable whose meaning starts with "write-only" (set once, never
read) gets a name on the word unread, set_once, wr_only ...; one that is never referenced a name on
unused, pad, spare, filler ... The new name has exactly the old name's Turbo C _BSS key (bssorder.key), so
the variable keeps its place whatever its neighbours are (equal keys keep first-sight order, which a
rename does not change). Forms tried, shortest first: WORD + suffix, then one key letter + `_` + WORD +
suffix; suffix is nothing, a number, or `_` and a number, a letter or a letter and a digit. The letters and numbers carry no
meaning: they only make the key. Output: a make rename list (5 fields).
"""
import os, sys, string, itertools
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join((os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume')), 'profiles', 'borland-tc101'))
import bssorder
UNREAD = ['unread', 'set_once', 'wr_only', 'never_read', 'set_only', 'write_only', 'not_read', 'no_reader']
UNUSED = ['unused', 'pad', 'spare', 'filler', 'unref', 'no_use', 'never_used', 'fill', 'padding']
NUMS = [str(i) for i in range(100)]
SUFFIX = ([''] + NUMS + ['_' + n for n in NUMS] + ['_' + c for c in string.ascii_lowercase]
          + ['_' + c + d for c in string.ascii_lowercase for d in string.digits])


def names(words):
    for pre in [''] + [c + '_' for c in string.ascii_lowercase]:
        for w in words:
            for s in SUFFIX:
                yield pre + w + s


def main(argv):
    taken = {l.split('\t')[0].lstrip('_') for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1') if '\t' in l}
    import re, glob                                 # any identifier of the sources is taken too (a field, a local)
    for q in glob.glob(os.path.join(ROOT, 'src', '**', '*.[CcHh]'), recursive=True) + glob.glob(os.path.join(ROOT, 'src', '**', '*.ASM'), recursive=True):
        taken |= set(re.findall(r'[A-Za-z_]\w*', open(q, encoding='latin1').read()))
    rc = 0
    for path in argv:
        for l in open(path):
            f = l.rstrip('\n').split('\t')
            if len(f) < 4 or f[3] != 'unused': continue
            old = f[0]; words = UNREAD if f[1].startswith('write-only') else UNUSED
            fits = [n for n in names(words) if bssorder.key(n) == bssorder.key(old) and n not in taken]
            if not fits: print(f'# no name for {old} (key {bssorder.key(old)})', file=sys.stderr); rc = 1; continue
            new = min(fits, key=lambda n: (len(n), n[1] == '_', n)); taken.add(new)
            print(f'{old}\t{new}\t{f[1]}\t{f[2]}\tsure')
    return rc


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
