"""Writes src/port/x86/dgmap.c (docs/PORT.md, M4): the DGROUP offsets of the game's
variables that the port has as C objects, for the DGROUP window (src/port/x86/dgwin.c). The
offsets, and which module owns each variable, come from the exact link's map
(build/LINK/out/BUMPY.MAP); which names the port defines, and their sizes, from the linked port
(nm -S over build/port's objects, so a port that does not link yet still gives them). A variable an assembly module owns is filled from the EXE's
DGROUP bytes at start-up (its C object is a stub or hand-written C); the C's own keep their
initialisers.

    python3 tools/dgmap.py [--check]
"""
import os, re, sys, subprocess
here = os.path.dirname(os.path.abspath(__file__)); root = os.path.dirname(here)
MAP = os.path.join(root, 'build', 'LINK', 'out', 'BUMPY.MAP')
OUT = os.path.join(root, 'src', 'port', 'x86', 'dgmap.c')


# Assembly modules the port replaces with hand-written C, which has its own initial values:
# they must not start with the EXE's bytes (ANIMSLOT's two tables are far pointers there and host
# pointers in sys/animslot.c: 16 DOS bytes over them made board_draw write through a wild pointer).
PORT_C = {'ANIMSLOT.ASM', 'RANDOM.ASM'}
# The other assembly modules' variables are C objects of x86/asmdata.c (tools/asmdata.py),
# which has its own table (asm_dg_map); their publics are left out of this one.
sys.path.insert(0, here)
from asmdata import MODULES as ASMDATA


def main(a):
    m = open(MAP, encoding='latin1').read().replace('\r', '')
    segs = []                   # (lo, hi, module) of each module's part of DGROUP
    for x in re.finditer(r'^ 103B:([0-9A-F]{4}) ([0-9A-F]{4}) C=\w+\s+S=\S+\s+G=DGROUP\s+M=(\S+)', m, re.M):
        lo, n = int(x.group(1), 16), int(x.group(2), 16)
        if n: segs.append((lo, lo + n, x.group(3)))
    pubs = {}
    part = m[m.index('Publics by Value'):]
    for x in re.finditer(r'^ 103B:([0-9A-F]{4})\s+(?:idle\s+|Abs\s+)?(_\w+)\s*$', part, re.M):
        pubs.setdefault(int(x.group(1), 16), x.group(2)[1:])
    offs = sorted(pubs)
    import glob
    objs = sorted(glob.glob(os.path.join(root, 'build', 'port', '**', '*.o'), recursive=True))
    if not objs: sys.exit('dgmap.py: no objects in build/port: run tools/portbuild.py first')
    nm = subprocess.run(['nm', '-S', '--defined-only'] + objs, capture_output=True, text=True, check=True).stdout
    have = {}
    for l in nm.splitlines():
        p = l.split()
        if len(p) == 4 and p[2] in 'bBdDrR': have[p[3]] = int(p[1], 16)
    rows, short = [], []
    for i, o in enumerate(offs):
        n = pubs[o]
        if n not in have: continue
        own = next((s for s in segs if s[0] <= o < s[1]), None)
        if not own or own[2].upper() in ASMDATA: continue
        end = min(offs[i + 1] if i + 1 < len(offs) else 0x10000, own[1])
        span = end - o
        size = min(span, have[n])
        if have[n] < span: short.append(f'{n} ({have[n]} of {span})')
        rows.append((o, size, n, own[2].upper().endswith('.ASM') and own[2].upper() not in PORT_C))
    t = ['/* dgmap.c: replaces nothing. DGROUP\'s variables that the port has as C objects, by offset',
         '   (src/port/x86/dgwin.c). Written by tools/dgmap.py from the exact link\'s map and the linked',
         '   port; do not edit by hand. asm: an assembly module owns it, so it starts with the EXE\'s',
         '   bytes. */', '#include "dgwin.h"', '']
    t += [f'extern unsigned char {n}[];' for _, _, n, _ in rows]
    t += ['', 'const struct dg_entry dg_map[] = {']
    t += [f'    {{ 0x{o:04X}, {s}, {int(asm)}, {n} }},' for o, s, n, asm in rows]
    t += ['};', f'const int dg_nmap = {len(rows)};', '']
    t += ['/* where each assembly module\'s own DGROUP data starts (its unnamed variables are at fixed', '   distances from it, as its .ASM file lays them out) */']
    for lo, hi, mod in segs:
        if mod.upper().endswith('.ASM'): t.append(f'const uint16_t dg_mod_{mod[:-4].upper()} = 0x{lo:04X};')
    t.append('')
    text = '\n'.join(t)
    if '--check' in a:
        ok = os.path.exists(OUT) and open(OUT).read() == text
        print('dgmap.c ' + ('up to date' if ok else 'out of date')); return 0 if ok else 1
    open(OUT, 'w').write(text)
    print(f'dgmap.c: {len(rows)} variables ({sum(r[3] for r in rows)} owned by assembly)')
    if short: print('smaller in the port than in DGROUP (the rest reads from the EXE\'s bytes):', ', '.join(short))
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
