#!/usr/bin/env python3
"""Count what is still written as a bare number in the assembly sources (the rule, kept
as a tool so the counts of two runs are the same count). Per file and in total, on instruction lines only
(no db/dw/dd, no equ or = lines):
  rec   memory operands [bx|si|di(+si|di) +/- number]: a record field or a neighbour byte by number
  arg   [bp+number] without a cs:/es: override: a stack argument by number
  hex   instructions with a hexadecimal literal
    python3 tools/literals.py [REV]      (REV: count that git revision instead of the tree)"""
import re, glob, subprocess, sys
rev = sys.argv[1] if len(sys.argv) > 1 else None
files = sorted(glob.glob('src/*/*.ASM')) if not rev else sorted(f for f in subprocess.run(['git', 'ls-tree', '-r', '--name-only', rev, 'src'], capture_output=True, text=True).stdout.split('\n') if f.endswith('.ASM'))
tot = [0, 0, 0]
for f in files:
    text = open(f, encoding='latin1').read() if not rev else subprocess.run(['git', 'show', f'{rev}:{f}'], capture_output=True, text=True, encoding='latin1').stdout
    r = b = h = 0
    for l in text.split('\n'):
        c = l.split(';')[0]
        if re.search(r'\b(db|dw|dd|equ)\b', c) or re.match(r'\w+\s+=', c): continue
        r += len(re.findall(r'\[(?:bx|si|di)(?:\+(?:si|di))?[+-][0-9][0-9A-Fa-f]*h?\]', c))
        if not re.search(r'(es|cs):\[bp', c): b += len(re.findall(r'\[bp\+[0-9][0-9A-Fa-f]*h?\]', c))
        if re.search(r'(?<![\w$@])[0-9][0-9A-Fa-f]*h\b', c): h += 1
    if r or b or h: print(f'{f.split("/")[-1][:-4]:9} rec {r:3}  arg {b:3}  hex {h:3}')
    tot[0] += r; tot[1] += b; tot[2] += h
print(f'total     rec {tot[0]:3}  arg {tot[1]:3}  hex {tot[2]:3}')
