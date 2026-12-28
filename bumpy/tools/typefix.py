#!/usr/bin/env python3
"""After an EQU offset became a STRUC field, TASM 2.0 refuses an operand whose size is not the
field's ("Operand types do not match"). This assembles FILE (match.py), and on each such line writes the
size the instruction really uses before the memory operand: `byte ptr` when the other operand is an 8-bit
register, `word ptr` when it is a 16-bit one. It repeats until the file assembles; any other error stops it.
The bytes do not change (the gate proves it): the override only says what the code did already.
    python3 tools/typefix.py src/gfx/GFXMODE.ASM"""
import os, re, subprocess, sys
EX = (os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'))
R8 = 'al ah bl bh cl ch dl dh'.split(); R16 = 'ax bx cx dx si di bp sp es ds cs ss'.split()
def errors(src):
    r = subprocess.run([EX + '/.venv/bin/python', EX + '/tools/match.py', src], capture_output=True, text=True,
                       env=dict(os.environ, EXHUME_CONFIG=os.path.abspath('exhume.toml')))
    out = r.stdout + r.stderr; stem = os.path.basename(src).upper()
    return sorted(set((int(m.group(1)), m.group(2)) for m in re.finditer(r'\*\*Error\*\* %s\((\d+)\) ([^\n;]*)' % re.escape(stem), out))), out
def fix(src):
    total = 0
    for rnd in range(6):
        errs, out = errors(src)
        if not errs: print(f'{src}: assembles; {total} size overrides written'); return 0
        L = open(src, encoding='latin1').read().split('\n'); n = 0
        for ln, msg in errs:
            if 'Operand types do not match' not in msg: print(f'{src}:{ln}: {msg.strip()}: not mine'); return 1
            code, sep, rest = L[ln - 1].partition(';')
            m = re.match(r'(\s+\w+\s+)(.*)', code); ops = [o.strip() for o in m.group(2).split(',')]
            mem = [i for i, o in enumerate(ops) if '[' in o]; reg = [o for o in ops if o in R8 + R16]
            if len(mem) != 1 or len(reg) != 1 or 'ptr' in ops[mem[0]]: print(f'{src}:{ln}: cannot decide: {code.strip()}'); return 1
            ops[mem[0]] = ('byte ptr ' if reg[0] in R8 else 'word ptr ') + ops[mem[0]]
            L[ln - 1] = m.group(1) + ','.join(ops) + ('\t' if sep and not code.endswith(('\t', ' ')) else '') + (code[len(code.rstrip()):] if sep else '') + sep + rest; n += 1
        open(src, 'w', encoding='latin1').write('\n'.join(L)); total += n
    print(f'{src}: still failing after 6 rounds'); return 1
if __name__ == '__main__':
    sys.exit(max(fix(s) for s in sys.argv[1:]))
