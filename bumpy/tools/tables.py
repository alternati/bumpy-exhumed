"""Write one target table per code unit of map/units.tsv.

    python3 tools/tables.py            (from the project root; reads exhume.toml's paths)

_TEXT units (paragraph 0000) take their rows from map/functions.tsv (tools/mapsmall.py) and the
IDA listing's address-named procs (sub_1XXXX) inside the unit; far segments take theirs from the
listing's procs in that segment, plus a row at offset 0 when the listing has none there (seg
0AB9h starts with an instruction IDA split, so its bogus proc at +1 is dropped). Every row is
named sub_<linear address>, the listing's convention. Sizes run to the next row; the last to the
unit's end. map/extra_rows.tsv adds functions both missed (load-relative linear address, then
the reason); map/drop_rows.tsv removes rows that are not functions (the tail of another
function that the listing or mapsmall split off), with the same columns; map/row_names.tsv
renames rows (load-relative linear address, name, evidence: `main`). Library units get no table; data-only units get an empty one (size 0). Every table carries the unit's offset
in its segment as `org` (_TEXT units, and the modules after the first in a far segment built from
several, such as seg 0AB9h's seven).
"""
import os, re, sys
EXE = os.path.expanduser(os.environ.get('BUMPY_EXE', '~/game/BUMPY.EXE'))
ASM = os.path.expanduser(os.environ.get('BUMPY_ASM', '~/game/BUMPY.asm'))
HDR = 0x1200
LINEAR = 0x10000            # the listing's load base: sub_1XXXX is linear 0x1XXXX

def listing_procs():
    out = []
    for line in open(ASM, encoding='latin1'):
        m = re.match(r'(sub_1[0-9A-F]{4})\s+proc\s', line)
        if m: out.append(int(m.group(1)[4:], 16) - LINEAR)
    return sorted(set(out))   # load-relative linear addresses

def main():
    units = [l.rstrip('\n').split('\t') for l in open('map/units.tsv') if not l.startswith('#')]
    funcs = [int(l.split('\t')[0], 16) for l in open('map/functions.tsv') if not l.startswith('#')]
    procs = listing_procs()
    # functions neither the listing nor mapsmall found (unreached code), by hand, with evidence
    if os.path.exists('map/extra_rows.tsv'):
        procs += [int(l.split('\t')[0], 16) for l in open('map/extra_rows.tsv') if not l.startswith('#') and l.strip()]
    # rows that are not functions (a tail split off another function), by hand, with evidence
    drop = set()
    if os.path.exists('map/drop_rows.tsv'):
        drop = {int(l.split('\t')[0], 16) for l in open('map/drop_rows.tsv') if not l.startswith('#') and l.strip()}
    # rows renamed from the listing's placeholder (load-relative linear address, name, evidence)
    names = {}
    if os.path.exists('map/row_names.tsv'):
        for l in open('map/row_names.tsv'):
            if l.strip() and not l.startswith('#'):
                f = l.rstrip('\n').split('\t'); names[int(f[0], 16)] = f[1]
    os.makedirs('targets', exist_ok=True)
    for name, kind, para, start, end, evidence in units:
        if kind == 'data' and name in ('GLOBALS', 'GAMEDAT1', 'GAMEDAT2', 'ANIMSLOT'):
            # a data-only C file: an empty table, so that match.py accepts an object without code
            with open(f'targets/{name}.tsv', 'w') as f:
                f.write(f'# segment {name} base 0x0 size 0x0 org 0x0\n')
                f.write(f'# data-only unit (map/units.tsv): {evidence}\n')
            print(f'{name:8} data (no code; verify checks its _DATA)'); continue
        if kind not in ('c', 'asm'): continue
        para, start, end = int(para, 16), int(start, 16), int(end, 16)
        lin0 = para * 16
        rows = {a for a in procs if lin0 + start <= a < lin0 + end}
        if para == 0: rows |= {a for a in funcs if start <= a < end}
        rows -= drop
        rows = sorted(r - lin0 for r in rows)
        if not rows or rows[0] != start:
            rows = [start] + [r for r in rows if r != start + 1]
        with open(f'targets/{name}.tsv', 'w') as f:
            # a unit's offset in its segment: _TEXT units and the modules after the first in a
            # far segment built from several (seg 0AB9h: GFXRECT, GFXMODE..GFXTEXT)
            org = start
            f.write(f'# segment {name} base 0x{HDR + lin0 + start:X} size 0x{end - start:X} org 0x{org:X}\n')
            f.write(f'# {kind} unit at {para:04X}:{start:04X}-{end - 1:04X} (map/units.tsv); names are listing-style placeholders\n')
            for i, r in enumerate(rows):
                nxt = rows[i + 1] if i + 1 < len(rows) else end
                n = f'sub_{LINEAR + lin0 + r:05X}'
                f.write(f'{names.get(lin0 + r, n)}\t{n}\t0x{r - org:X}\t0x{nxt - r:X}\n')
        print(f'{name:8} {kind:4} {para:04X}:{start:04X}-{end - 1:04X} {end - start:6d} bytes {len(rows):4d} rows')

if __name__ == '__main__':
    main()
