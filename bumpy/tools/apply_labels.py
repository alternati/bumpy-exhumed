#!/usr/bin/env python3
"""Rename the numbered labels of one assembly source from a list (OLD<TAB>new[<TAB>reason]).
Refuses a new name that is already a word of the file (with or without the underscore) or is given twice,
and an old label the file does not define. Labels only: `make check` proves the bytes afterwards.
    python3 tools/apply_labels.py src/sys/GFXSTUBS.ASM map/labels-run76-GFXSTUBS.tsv"""
import re, sys
src, lst = sys.argv[1:3]
s = open(src).read(); words = set(re.findall(r'\w+', s)); n = 0; seen = set(); bad = []
pairs = [l.rstrip('\n').split('\t')[:2] for l in open(lst) if l.strip() and not l.startswith('#')]
for a, b in pairs:
    if not re.fullmatch(r'[a-z][a-z0-9_]*', b): bad.append(f'{b}: not a lower-case name')
    if b in words or '_' + b in words or b in seen: bad.append(f'{b}: taken')
    if not re.search(r'^%s\b' % re.escape(a), s, re.M): bad.append(f'{a}: not defined in {src}')
    seen.add(b)
if bad: sys.exit('apply_labels: nothing changed:\n  ' + '\n  '.join(bad))
for a, b in pairs:
    s, c = re.subn(r'\b%s\b' % re.escape(a), b, s); n += c
open(src, 'w').write(s)
left = len(re.findall(r'^L[0-9A-F]{4}\b', s, re.M))
print(f'{src}: {len(pairs)} labels, {n} places; {left} numbered labels left')
