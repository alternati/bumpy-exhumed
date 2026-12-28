#!/usr/bin/env python3
"""Turn the offset EQUs of one record in an assembly source into a STRUC, in place.
    python3 tools/equ2struc.py FILE STRUCNAME SIZE 'COMMENT' NAME[:b|w|d] ... [--new NAME:OFFSET:b|w|d:comment ...]
Each NAME must be an `equ` of FILE; its value is the field's offset and its comment is kept. The field's
type is given (b, w, d) or taken from the distance to the next field (1 db, 2 dw, 4 dd; anything else is
refused: say the type). Bytes no field covers become unnamed `db n dup (?)`, up to SIZE (hex). Refused:
a name that is not an equ, two fields that overlap, a field past SIZE. The STRUC replaces the first equ
line. TASM then checks operand sizes against the fields: run tools/typefix.py, then `make check`."""
import re, sys
def main(a):
    src, sname, size, comment = a[0], a[1], int(a[2], 16), a[3]; rest = a[4:]
    new = []
    if '--new' in rest: i = rest.index('--new'); new = rest[i + 1:]; rest = rest[:i]
    L = open(src, encoding='latin1').read().split('\n'); equ = {}
    for i, l in enumerate(L):
        m = re.match(r'(\w+)\s+equ\s+([0-9][0-9A-Fa-f]*h|[0-9]+)\s*(;\s*(.*))?$', l)
        if m: v = m.group(2); equ[m.group(1)] = (i, int(v[:-1], 16) if v.endswith('h') else int(v), m.group(4) or '')
    F = []; bad = []
    for r in rest:
        n, _, t = r.partition(':')
        if n not in equ: bad.append(f'{n}: not an equ of {src}'); continue
        F.append([equ[n][1], n, t, equ[n][2], equ[n][0]])
    for r in new:
        n, o, t, c = r.split(':', 3)
        if re.search(r'\b%s\b' % n, '\n'.join(L)): bad.append(f'{n}: a word of the file already'); continue
        F.append([int(o, 16), n, t, c, None])
    F.sort(); SZ = {'b': 1, 'w': 2, 'd': 4}; DIR = {1: 'db', 2: 'dw', 4: 'dd'}
    for k, f in enumerate(F):
        nxt = F[k + 1][0] if k + 1 < len(F) else size
        if not f[2]:
            f[2] = {1: 'b', 2: 'w', 4: 'd'}.get(nxt - f[0])
            if not f[2]: bad.append(f'{f[1]}: {nxt - f[0]} bytes to the next field: say :b, :w or :d'); continue
        if f[0] + SZ[f[2]] > nxt: bad.append(f'{f[1]}: overlaps the next field or the end')
    if bad: sys.exit('equ2struc: nothing changed:\n  ' + '\n  '.join(bad))
    S = ['; ' + comment + ' (a STRUC: the fields are plain offsets)', f'{sname}\t\tstruc']; at = 0
    for o, n, t, c, _ in F:
        if o > at: S.append(f'\t\tdb\t{o - at} dup (?)\t; +{at:02X}: not named' if o - at > 1 else f'\t\tdb\t?\t; +{at:02X}: not named')
        S.append(f'{n}\t{DIR[SZ[t]]}\t?\t; +{o:02X}: {c}'); at = o + SZ[t]
    if size > at: S.append(f'\t\tdb\t{size - at} dup (?)\t; +{at:02X}: not named' if size - at > 1 else f'\t\tdb\t?\t; +{at:02X}: not named')
    S.append(f'{sname}\t\tends')
    lines = sorted(f[4] for f in F if f[4] is not None); first = lines[0]
    out = [l for i, l in enumerate(L) if i not in lines or i == first]
    k = out.index(L[first]); out[k:k + 1] = S
    open(src, 'w', encoding='latin1').write('\n'.join(out)); print(f'{src}: STRUC {sname}: {len(F)} fields, {size:X}h bytes')
if __name__ == '__main__': main(sys.argv[1:])
