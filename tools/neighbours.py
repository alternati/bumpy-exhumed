#!/usr/bin/env python3
"""neighbours.py [--write | --check]: the "Neighbours:" line of every source's header.

For each source of src/ it finds the public names the file defines (C: functions and variables defined at
column 0 that are not static or extern; assembly: the names of its `public` lines, without the C
underscore) and the names of other files that its code mentions (comments and the extern, extrn and
public declarations left out). The line says which
files it uses and which files use it, with the number of distinct names each way:

    Neighbours: uses GLOBALS (41), GAME (12); used by STEPS (3).

--write puts the line after the file's "Boundary:" comment (replacing an older one); --check fails when a
file's line is missing or no longer true; with no option the lines are printed. The line is a comment:
make check proves it changes no byte. Limits: a name is counted wherever its identifier appears, so a local
variable spelled like another file's public would count (none found); calls through a table
count where the table is written, not where it is used."""
import glob, os, re, sys

def strip_c(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
    return re.sub(r'"(\\.|[^"\\])*"', '""', s)

def strip_asm(s):
    return '\n'.join(re.sub(r"'[^']*'", "''", l).split(';')[0] for l in s.split('\n'))

KEY = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'else', 'do'}

def hook_macros():
    """hookgame.h's macros: NAME -> the names its body uses. A source that polls through
    KEY_DOWN uses key_down, though the name is no longer in its text."""
    p = os.path.join('src', 'include', 'hookgame.h')
    if not os.path.exists(p): return {}
    return {m.group(1): set(re.findall(r'[A-Za-z_]\w*', m.group(2)))
            for m in re.finditer(r'^#define\s+(\w+)\([^)]*\)\s+(.*)$', strip_c(open(p, encoding='latin-1').read()), re.M)}

def scan(files):
    defs, toks = {}, {}
    hooks = hook_macros()
    for f in files:
        u = os.path.basename(f).split('.')[0]
        raw = open(f, encoding='latin-1').read()
        if f.endswith('.C'):
            s = strip_c(raw); d = set()
            for l in s.split('\n'):
                if not l or l[0] in ' \t#{}' or re.match(r'(extern|static|typedef)\b', l):
                    continue
                m = re.match(r'[\w \*]*\(\*\s*(\w+)', l) or re.match(r'[\w \*]*?\b(\w+)\s*(\(|\[|=|;|,)', l)
                if m and m.group(1) not in KEY and not re.match(r'(struct|union|enum)\s+\w+\s*(\{|;)', l):
                    d.add(m.group(1))
                    if not l.rstrip().endswith(')'):   # a data line may define several: a, b, c;
                        for x in re.findall(r',\s*\*?(\w+)\s*(?=[\[,;=])', l.split('=')[0]):
                            d.add(x)
            t = set(re.findall(r'[A-Za-z_]\w*', re.sub(r'^extern\b[^;]*;', '', s, flags=re.M)))
            for h in [h for h in hooks if h in t]: t |= hooks[h]
        else:
            s = strip_asm(raw); d = set()
            for m in re.finditer(r'^\s*public\s+(.*)$', s, re.M | re.I):
                d.update(x.strip().lstrip('_') for x in m.group(1).split(',') if x.strip())
            body = re.sub(r'^\s*(extrn|public)\b.*$', '', s, flags=re.M | re.I)
            t = set(x.lstrip('_') for x in re.findall(r'[A-Za-z_@$?][\w@$?]*', body) if x.startswith('_'))
        defs[u], toks[u] = d, t
    return defs, toks

def lines(files):
    defs, toks = scan(files)
    owner = {}
    for u, d in defs.items():
        for n in d:
            owner.setdefault(n, set()).add(u)
    uses = {u: {} for u in defs}
    for u, t in toks.items():
        for n in t:
            o = owner.get(n)
            if o and len(o) == 1 and u not in o and n not in defs[u]:
                v = next(iter(o)); uses[u][v] = uses[u].get(v, 0) + 1
    out = {}
    for u in defs:
        a = sorted(uses[u].items(), key=lambda x: (-x[1], x[0]))
        b = sorted(((v, uses[v][u]) for v in defs if u in uses[v]), key=lambda x: (-x[1], x[0]))
        fmt = lambda L: ', '.join('%s (%d)' % x for x in L) if L else 'nothing'
        out[u] = 'Neighbours: uses %s; used by %s.' % (fmt(a), fmt(b))
    return out

def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else ''
    files = sorted(glob.glob('src/*/*.C') + glob.glob('src/*/*.ASM'))
    out = lines(files); bad = 0
    for f in files:
        u = os.path.basename(f).split('.')[0]
        c = f.endswith('.C')
        want = ('/* %s */' if c else '; %s') % out[u]
        L = open(f, encoding='latin-1').read().split('\n')
        have = [i for i, l in enumerate(L) if re.match(r'(/\* |; )Neighbours: ', l)]
        if mode == '--check':
            if len(have) != 1 or L[have[0]] != want:
                bad += 1; print('FAIL %s: header says %r, the sources say %r' % (f, L[have[0]] if have else None, want))
        elif mode == '--write':
            for i in reversed(have):
                del L[i]
            b = [i for i, l in enumerate(L) if 'Boundary:' in l]
            if not b:
                sys.exit('%s: no Boundary: line' % f)
            i = b[0]
            if c:
                while '*/' not in L[i]:
                    i += 1
            else:
                while i + 1 < len(L) and L[i + 1].startswith(';   '):
                    i += 1
            L.insert(i + 1, want)
            open(f, 'w', encoding='latin-1').write('\n'.join(L))
        else:
            print('%-9s %s' % (u, out[u]))
    if mode == '--check':
        print('ok    neighbours: %d headers agree with the sources' % len(files) if not bad else 'FAIL neighbours: %d of %d' % (bad, len(files)))
        sys.exit(1 if bad else 0)

main()
