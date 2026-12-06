#!/usr/bin/env python3
"""Name the stack arguments of assembly routines. One row per argument:
    FILE<TAB>PROC<TAB>OFFSET<TAB>NAME[<TAB>what it is]
OFFSET is the number in `[bp+OFFSET]` as written in PROC (4, 0Ah); NAME (lower case, a_...) replaces it there:
`[bp+a_rate]`. NAME may be `a_x+2` for the second word of a far pointer or long a_x (a_x must have a row).
The names are numeric `=` equates written just before the proc line, so two routines may both have an a_n
(TASM takes the latest `=`, and each routine's block comes before its code). Refused: a proc the file does
not have, an offset the proc does not use, a name that is a word of the file and not an argument name of
this tool. `[bp+N]` places of a listed proc without a row are reported and left. `make check` proves the bytes.
    python3 tools/apply_args.py LIST.tsv [--dry]"""
import re, sys, collections
def main(argv):
    rows = collections.OrderedDict()
    for l in open(argv[0], encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) < 4 or l.startswith('#'): continue
        rows.setdefault((f[0], f[1]), []).append((f[2], f[3], f[4] if len(f) > 4 else ''))
    files = collections.OrderedDict()
    for (src, proc) in rows: files.setdefault(src, []).append(proc)
    named = left = refused = 0
    for src, procs in files.items():
        L = open(src, encoding='latin1').read().split('\n'); text = '\n'.join(L)
        mine = set(re.findall(r'^(a_\w+)\s+=', text, re.M)); words = set(re.findall(r'\w+', text)); ins = []
        for proc in procs:
            try:
                a = next(i for i, l in enumerate(L) if re.match(r'%s\s+proc\b' % re.escape(proc), l))
                b = next(i for i in range(a, len(L)) if re.match(r'%s\s+endp\b' % re.escape(proc), L[i]))
            except StopIteration: print(f'{src}: REFUSED {proc}: no such proc'); refused += len(rows[(src, proc)]); continue
            if a and re.match(r'a_\w+\s+=', L[a - 1]): print(f'{src}: REFUSED {proc}: it has argument names already'); refused += len(rows[(src, proc)]); continue
            m = {}; blk = []; ok = True
            for off, name, what in rows[(src, proc)]:
                base = name.split('+')[0]
                if not re.fullmatch(r'a_[a-z0-9_]+(\+\d)?', name) or (base in words and base not in mine):
                    print(f'{src}: REFUSED {proc} {off} -> {name}: not a usable name'); refused += 1; ok = False; continue
                m[off.lower()] = name
                if '+' not in name: blk.append(f'{name}\t=\t{off}' + (f'\t; {what}' if what else '')); mine.add(name)
                elif base not in [x.split('\t')[0] for x in blk]: print(f'{src}: REFUSED {proc} {name}: {base} has no row'); refused += 1; ok = False
            used = set()
            for i in range(a, b):
                code, sep, rest = L[i].partition(';')
                def sub(mm):
                    nonlocal named, left
                    k = mm.group(1).lower()
                    if k in m: used.add(k); named += 1; return '[bp+%s]' % m[k]
                    left += 1; print(f'{src}:{i + 1}: {proc}: [bp+{mm.group(1)}] has no row: left'); return mm.group(0)
                L[i] = re.sub(r'\[bp\+([0-9][0-9A-Fa-f]*h?)\]', sub, code) + sep + rest
            for k in set(m) - used: print(f'{src}: REFUSED {proc}: [bp+{k}] is not used there'); refused += 1
            ins.append((a, [f'; stack arguments of {proc}'] + blk))
        for a, blk in sorted(ins, reverse=True): L[a:a] = blk
        if '--dry' not in argv: open(src, 'w', encoding='latin1').write('\n'.join(L))
    print(f'apply_args: {named} places named, {left} left without a row, {refused} refused' + (' (dry run)' if '--dry' in argv else ''))
if __name__ == '__main__': main(sys.argv[1:])
