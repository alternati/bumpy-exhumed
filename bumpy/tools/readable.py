#!/usr/bin/env python3
"""readable.py: numbers for the readability-pass report. Counts only; changes nothing.
C: per file, functions and how many have a comment right above; numeric literals inside function bodies
(strings and comments left out), split into 0/1/2 and powers used as plain counts (not counted), other
decimals, and hex; uses of the headers' #define and enum names. Assembly: procs with a comment above (public lines, argument equates and blank lines skipped) or on
the line, EQU and '=' names, STRUCs; tools/literals.py has the bare-number counts."""
import glob, os, re
hdr = ''.join(open(f).read() for f in glob.glob('src/include/*.h'))
names = set(re.findall(r'#define (\w+)', hdr))
for m in re.finditer(r'enum \w+ \{(.*?)\}', hdr, re.S):
    names.update(re.findall(r'\b([A-Z][A-Z0-9_]+)\b', m.group(1)))
tot = dict(fn=0, fnc=0, hexl=0, dec=0, uses=0)
print('%-10s %5s %9s %6s %6s %6s' % ('C file', 'funcs', 'commented', 'hex', 'dec>2', 'names'))
for f in sorted(glob.glob('src/*/*.C')):
    L = open(f).read().split('\n')
    fn = fnc = 0
    for i, l in enumerate(L):
        if re.match(r'[a-z][\w \*]*\b\w+\([^;]*\)\s*$', l) and i + 1 < len(L) and L[i + 1].startswith('{'):
            fn += 1
            j = i - 1
            while j >= 0 and not L[j].strip(): j -= 1
            if L[j].rstrip().endswith('*/'): fnc += 1
    s = re.sub(r'/\*.*?\*/', ' ', '\n'.join(L), flags=re.S)
    s = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', ' ', s)
    body = ''.join(m.group(0) for m in re.finditer(r'^\{$.*?^\}$', s, re.S | re.M))
    hexl = len(re.findall(r'\b0x[0-9A-Fa-f]+\b', body))
    dec = len([x for x in re.findall(r'(?<![\w.])\d+\b', body) if int(x) > 2])
    uses = len([x for x in re.findall(r'\b[A-Z][A-Z0-9_]{2,}\b', body) if x in names])
    print('%-10s %5d %9d %6d %6d %6d' % (os.path.basename(f)[:-2], fn, fnc, hexl, dec, uses))
    for k, v in (('fn', fn), ('fnc', fnc), ('hexl', hexl), ('dec', dec), ('uses', uses)): tot[k] += v
print('%-10s %5d %9d %6d %6d %6d   (header names: %d)' % ('total', tot['fn'], tot['fnc'], tot['hexl'], tot['dec'], tot['uses'], len(names)))
pt = pc = eq = st = lab = labc = 0
for f in sorted(glob.glob('src/*/*.ASM')):
    L = open(f, encoding='latin-1').read().split('\n')
    for i, l in enumerate(L):
        if re.match(r'\w+\s+proc\b', l, re.I):
            pt += 1
            j = i - 1
            while j >= 0 and re.match(r'\s*public\b|\w+\s*=|\s*(even|align\b.*)?$', L[j], re.I): j -= 1
            if ';' in l or (j >= 0 and L[j].lstrip().startswith(';')): pc += 1
        if re.match(r'\w+\s+(equ\b|=)', l, re.I): eq += 1
        if re.match(r'\w+\s+struc\b', l, re.I): st += 1
        if re.match(r'[A-Za-z_@]\w*:', l):
            lab += 1
            if ';' in l or (i and L[i - 1].lstrip().startswith(';')): labc += 1
    
print('assembly: %d procs, %d with a comment; %d labels, %d with a comment; %d EQU or = names; %d STRUCs' % (pt, pc, lab, labc, eq, st))
al = sum(len(open(f, encoding='latin-1').read().split('\n')) for f in glob.glob('src/*/*.ASM'))
ac = sum(1 for f in glob.glob('src/*/*.ASM') for l in open(f, encoding='latin-1') if ';' in l)
print('assembly: %d lines, %d with a comment' % (al, ac))
