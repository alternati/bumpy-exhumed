#!/usr/bin/env python3
"""Look for tables of code offsets written as numbers in the assembly sources (report only).
For each source: a copy with a public probe label before every instruction is assembled, and
the object's PUBDEF records give every instruction's offset, and
map/units.tsv the module's start in its segment. A `dw` line is reported when it has at least two numeric
words, every nonzero word is the offset of an instruction of the module, and at least two different words
are 10h or more (small numbers are instruction offsets by chance). A report is a candidate, not a proof:
read the code that indexes the table.
    python3 tools/jtscan.py [src/gfx/SPRITES.ASM ...]"""
import glob, os, re, shutil, subprocess, sys
EX = (os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume')); sys.path.insert(0, EX + '/tools'); import omf
T = 'build/jtscan'
units = {f[0]: int(f[3], 16) for f in (l.rstrip('\n').split('\t') for l in open('map/units.tsv')) if len(f) > 3 and f[1] == 'asm'}
total = 0
for src in (sys.argv[1:] or sorted(glob.glob('src/*/*.ASM'))):
    stem = os.path.basename(src)[:-4]; rel = os.path.relpath(src, 'src') if os.path.abspath(src).startswith(os.path.abspath('src') + os.sep) else os.path.basename(src)
    if stem not in units: continue
    L = open(src, encoding='latin1').read().split('\n')
    c0 = next((i for i, l in enumerate(L) if re.match(r'\w+_TEXT\s+segment\b', l) or re.match(r'\s+\.code\b', l)), None)
    if c0 is None: print(f'{src}: no code segment found: skipped'); continue
    ends = [i for i, l in enumerate(L) if re.match(r'\w+_TEXT\s+ends\b', l) or re.match(r'\s+end\b', l)]; c1 = max(ends)
    if any('@@' in l.split(';')[0] for l in L): print(f'{src}: has @@ local labels (a probe label would end their scope): skipped'); continue
    allp = [i for i in range(c0 + 1, c1) if re.match(r'\t+[a-z]+\b', L[i]) and not re.match(r'\t+(public|extrn|assume|db|dw|dd|org|even|align|include|jumps|locals|end)\b', L[i], re.I)]
    P = {}; failed = False
    for k in range(0, len(allp), 1200):                      # TASM runs out of room with thousands of publics: in parts
        probes = allp[k:k + 1200]
        C = L[:c0 + 1] + ['\t\tpublic\tjtp_%d' % i for i in probes] + L[c0 + 1:]; sh = len(C) - len(L)
        for i in reversed(probes): C[i + sh:i + sh] = ['jtp_%d:' % i]
        shutil.rmtree(T, ignore_errors=True); os.makedirs(os.path.dirname(f'{T}/src/{rel}'))
        open(f'{T}/src/{rel}', 'w', encoding='latin1').write('\n'.join(C))
        for inc in glob.glob('src/include/*.INC'): os.makedirs(f'{T}/src/include', exist_ok=True); shutil.copy(inc, f'{T}/src/include/')
        cfg = open('exhume.toml').read()
        cfg = re.sub(r'(?m)^src = .*', f'src = "{T}/src"', cfg); cfg = re.sub(r'(?m)^build = .*', f'build = "{T}/build"', cfg)
        cfg = re.sub(r'(?m)^root = .*', f'root = "{os.getcwd()}"', cfg); open(f'{T}/exhume.toml', 'w').write(cfg)
        subprocess.run([EX + '/.venv/bin/python', EX + '/tools/match.py', f'{T}/src/{rel}'], capture_output=True, text=True, env=dict(os.environ, EXHUME_CONFIG=f'{T}/exhume.toml'))
        obj = f'{T}/build/{stem}/{stem}.OBJ'
        if not os.path.exists(obj): failed = True; break
        P.update(omf.publics(open(obj, 'rb').read()))
    if failed: print(f'{src}: the probe copy did not assemble: skipped'); continue
    probes = allp; base = units[stem]
    offs = {base + P['jtp_%d' % i][1] for i in probes if 'jtp_%d' % i in P}; n = 0
    for i, l in enumerate(L):
        m = re.match(r'(\w+)?\s+dw\s+(.*)', l.split(';')[0])
        if not m: continue
        ws = [w.strip() for w in m.group(2).split(',')]
        if len(ws) < 2 or not all(re.fullmatch(r'[0-9][0-9A-Fa-f]*h|[0-9]+', w) for w in ws): continue
        v = [int(w[:-1], 16) if w.lower().endswith('h') else int(w) for w in ws]
        if all(x == 0 or x in offs for x in v) and len({x for x in v if x >= 0x10}) >= 2:
            print(f'{src}:{i + 1}: {l.strip()[:110]}'); n += 1
    print(f'{src}: {len(offs)} instructions, {n} candidate lines'); total += n
print(f'jtscan: {total} candidate lines')
