"""Writes src/port/x86/asmdata.c (docs/PORT.md): the assembly modules' DGROUP variables as
named C objects. Before an earlier pass they had none: the port's DGROUP window (src/port/x86/dgwin.c) sent
each of their offsets to port_dgroup_image, the EXE's DGROUP bytes, and two of them (video_mode,
sound_dev) were zeroed link stubs filled from the EXE at start-up.

Each module's data is read from its .ASM file (the `.data` or `_DATA segment` part): every label,
with its directive (db, dw, dd), its items (numbers, strings, `N dup (v)`, `rept`, `offset name`, a
far pointer `dd name`) and its comment. The offsets come from the directives; each module's start,
size and public offsets are checked against the exact link's map (build/LINK/out/BUMPY.MAP), and
every literal item against the exact EXE's bytes (build/LINK/out/BUMPY.EXE): a parse that is off
by one byte stops here. An item that names a symbol (a jump table's `offset label`, a far pointer)
takes its value from the EXE and keeps the name as a comment; a segment word the EXE relocates is
written `0xSSSSu + PORT_LOAD_SEG`, as DOS's loader leaves it.

The objects:
  - a public keeps its name without the underscore (video_mode, sound_dev are the game C's);
    the others keep their .ASM name and are static;
  - its type follows the directive: db uint8_t, dw uint16_t, dd uint32_t (a far pointer: segment in
    the high word); a label's items and the unlabelled lines after it with the same directive make
    one object (an array when more than one item); `X` and `X_hi` (one db each) make a uint16_t X;
    `X`, `X_1`, `X_2`, ... (one item each) make an array X;
  - unlabelled data with another directive is `<module>_data_<offset>`;
  - asm_dg_map[] lists each with its DGROUP offset and size, for dgwin.c's window.
tools/dgmap.py leaves these modules' publics to this file.

    python3 tools/asmdata.py [--check]
"""
import os, re, sys
here = os.path.dirname(os.path.abspath(__file__)); root = os.path.dirname(here)
sys.path.insert(0, here)
import names    # the symbol names a tool reads, from tools/names.py ([rename] also), not literals
MAP = os.path.join(root, 'build', 'LINK', 'out', 'BUMPY.MAP')
EXE = os.path.join(root, 'build', 'LINK', 'out', 'BUMPY.EXE')
OUT = os.path.join(root, 'src', 'port', 'x86', 'asmdata.c')
DGROUP_PARA = 0x103B

# The assembly modules whose DGROUP data this file owns, and their sources. Not here: c0.ASM (the
# Borland start-up's own, which the runtime's borland.c reads from the image), ANIMSLOT.ASM and
# RANDOM.ASM (hand-written C with host pointers and their own initial values: tools/dgmap.py's
# PORT_C).
MODULES = {
    'JOYKEY.ASM': 'src/input/JOYKEY.ASM', 'GFXRECT.ASM': 'src/gfx/GFXRECT.ASM',
    'UNPACK.ASM': 'src/sys/UNPACK.ASM', 'GFXMODE.ASM': 'src/gfx/GFXMODE.ASM',
    'TIMER.ASM': 'src/sys/TIMER.ASM', 'GFXBLTMM.ASM': 'src/gfx/GFXBLTMM.ASM',
    'GFXBLTMP.ASM': 'src/gfx/GFXBLTMP.ASM', 'MUSIC.ASM': 'src/sound/MUSIC.ASM',
    'MOUSE.ASM': 'src/input/MOUSE.ASM', 'GFXBLTPM.ASM': 'src/gfx/GFXBLTPM.ASM',
    'GFXBLTPP.ASM': 'src/gfx/GFXBLTPP.ASM', 'SPRITES.ASM': 'src/gfx/SPRITES.ASM',
    'SPEAKER.ASM': 'src/sound/SPEAKER.ASM', 'SNDMENU.ASM': 'src/sound/SNDMENU.ASM',
    'GFXTEXT.ASM': 'src/gfx/GFXTEXT.ASM', 'VSYNC.ASM': 'src/gfx/VSYNC.ASM',
}
# The type the game's C declares, where it is not the directive's (rpgame.h: int16 video_mode)
CTYPE = {names.VIDEO_MODE: 'int16_t'}
WIDTH = {'db': 1, 'dw': 2, 'dd': 4}
CT = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
SEGNAMES = {0x0000: '_TEXT', 0x0AB9: 'segment 0AB9h (GFX)', 0x0C28: 'segment 0C28h (UNPACK)',
            0x0CEC: 'segment 0CECh (SPRITES)', DGROUP_PARA: 'DGROUP'}


def num(t):
    t = t.strip()
    if re.fullmatch(r'[0-9][0-9A-Fa-f]*[hH]', t): return int(t[:-1], 16)
    if re.fullmatch(r'[0-9]+', t): return int(t)
    return None


def split_items(s):
    """the comma-separated items of a data line, strings and dup (...) kept whole"""
    out, cur, q, depth = [], '', None, 0
    for ch in s:
        if q:
            cur += ch
            if ch == q: q = None
        elif ch in '\'"': q = ch; cur += ch
        elif ch == '(': depth += 1; cur += ch
        elif ch == ')': depth -= 1; cur += ch
        elif ch == ',' and depth == 0: out.append(cur.strip()); cur = ''
        else: cur += ch
    if cur.strip(): out.append(cur.strip())
    return out


def expand(item, w):
    """an item as a list of (width, literal value or None, symbol text)"""
    m = re.fullmatch(r'(\w+)\s+dup\s*\((.*)\)', item, re.I)
    if m:
        n = num(m.group(1)); inner = split_items(m.group(2))
        return [x for _ in range(n) for it in inner for x in expand(it, w)]
    if item[0] in '\'"':
        assert w == 1, item
        return [(1, ord(c), None) for c in item[1:-1]]
    if item == '?': return [(w, 0, None)]
    v = num(item)
    if v is not None: return [(w, v, None)]
    return [(w, None, item)]


def strip_comment(l):
    q = None
    for i, ch in enumerate(l):
        if q:
            if ch == q: q = None
        elif ch in '\'"': q = ch
        elif ch == ';': return l[:i], l[i + 1:].strip()
    return l, ''


def parse(path):
    """the module's data lines: (label or None, directive, items, comment); publics"""
    lines = open(os.path.join(root, path), encoding='latin1').read().replace('\r', '').split('\n')
    data, publics, ind, rept, pending = [], set(), False, None, None
    for raw in lines:
        s, com = strip_comment(raw); s = s.strip()
        if re.match(r'\.data\b', s, re.I) or re.match(r'_DATA\s+segment\b', s, re.I): ind = True; continue
        if not ind: continue
        if re.match(r'\.code\b|\.fardata|\.stack|end\b', s, re.I) or re.match(r'\w+\s+(segment|ends)\b', s, re.I):
            ind = False; continue
        if not s: continue
        m = re.match(r'public\s+(.*)', s, re.I)
        if m: publics.update(x.strip() for x in m.group(1).split(',')); continue
        if re.match(r'extrn\b|\w+\s+equ\b', s, re.I): continue
        m = re.match(r'rept\s+(\w+)$', s, re.I)
        if m: rept = (num(m.group(1)), []); continue
        if re.match(r'endm$', s, re.I):
            rows = [r for _ in range(rept[0]) for r in rept[1]]
            if pending and rows and not rows[0][0]: rows[0] = (pending[0],) + rows[0][1:3] + (rows[0][3] or pending[1],)
            pending = None; rept = None
            data.extend(rows); continue
        m = re.match(r'(\w+)\s+label\s+\w+$', s, re.I)
        if m: pending = (m.group(1), com); continue
        m = re.match(r'(?:(\w+)\s+)?(db|dw|dd)\s+(.*)$', s, re.I)
        assert m, f'{path}: cannot read {s!r}'
        lab, d = m.group(1), m.group(2).lower()
        if pending and not lab and not rept: lab, com = pending[0], com or pending[1]
        if not rept: pending = None
        items = [x for it in split_items(m.group(3)) for x in expand(it, WIDTH[d])]
        row = (lab, d, items, com)
        (rept[1] if rept else data).append(row)
    return data, publics


def read_map():
    m = open(MAP, encoding='latin1').read().replace('\r', '')
    segs = {}
    for x in re.finditer(r'^ 103B:([0-9A-F]{4}) ([0-9A-F]{4}) C=\w+\s+S=\S+\s+G=DGROUP\s+M=(\S+)', m, re.M):
        lo, n = int(x.group(1), 16), int(x.group(2), 16)
        if n: segs[x.group(3).upper()] = (lo, n)
    pubs = {}
    part = m[m.index('Publics by Value'):]
    for x in re.finditer(r'^ 103B:([0-9A-F]{4})\s+(?:idle\s+|Abs\s+)?(_\w+)\s*$', part, re.M):
        pubs[x.group(2)] = int(x.group(1), 16)
    return segs, pubs


def read_exe():
    d = open(EXE, 'rb').read()
    hdr = (d[8] | d[9] << 8) * 16
    img = d[hdr:]
    n, at = d[6] | d[7] << 8, d[0x18] | d[0x19] << 8
    rel = set()
    for i in range(n):
        o, s = d[at + i * 4] | d[at + i * 4 + 1] << 8, d[at + i * 4 + 2] | d[at + i * 4 + 3] << 8
        lin = s * 16 + o - DGROUP_PARA * 16
        if 0 <= lin < 0x10000: rel.add(lin)
    dg = img[DGROUP_PARA * 16: DGROUP_PARA * 16 + 0x10000]
    return dg, rel


def objects(mod, path, segs, pubs, dg, rel):
    """the module's C objects: dicts name, off, w, vals [(value, reloc, symbol)], static, comment"""
    lo, size = segs[mod]
    data, publics = parse(path)
    objs, off, errs = [], lo, []
    for lab, d, items, com in data:
        w = WIDTH[d]
        vals = []
        for k, (iw, v, sym) in enumerate(items):
            at = off + sum(x[0] for x in items[:k])
            word = lambda a: dg[a - 0] | dg[a + 1] << 8
            exe = int.from_bytes(dg[at:at + iw], 'little')
            r = [a for a in range(at, at + iw, 2) if a in rel]
            if v is not None and v != exe and not r:
                errs.append(f'{mod} {lab or "?"}+{at - off}: the source says {v:#x}, the EXE {exe:#x}')
            vals.append((exe, [a - at for a in r], sym))
        n = len(items) * w
        prev = objs[-1] if objs else None
        if lab is None and prev and prev['w'] == w and prev['off'] + len(prev['vals']) * prev['w'] == off:
            prev['vals'] += vals
        elif lab and prev and prev['w'] == 1 and w == 1 and len(prev['vals']) == 1 and len(vals) == 1 \
                and lab == prev['asm'] + '_hi':
            v0, v1 = prev['vals'][0], vals[0]
            prev['w'] = 2; prev['vals'] = [(v0[0] | v1[0] << 8, [], None)]
            prev['comment'] = (prev['comment'] + ' ' if prev['comment'] else '') + '(with ' + lab + ', the high byte)'
        elif lab and prev and re.fullmatch(re.escape(re.sub(r'_\d+$', '', prev['asm'])) + r'_(\d+)', lab) \
                and int(lab.rsplit('_', 1)[1]) == len(prev['vals']) and prev['w'] == w and len(vals) == 1:
            prev['vals'] += vals
            prev['merged'] = prev.get('merged', []) + [lab]
        else:
            pub = lab in publics if lab else False
            name = (lab[1:] if lab.startswith('_') else lab) if lab else f'{mod[:-4].lower()}_data_{off:04X}'
            objs.append(dict(name=name, asm=lab or '', off=off, w=w, vals=vals, static=not pub, comment=com, mod=mod))
        off += n
    if off - lo != size: errs.append(f'{mod}: the .ASM lays out {off - lo:#x} bytes, the map {size:#x}')
    for o in objs:
        if not o['static'] and pubs.get(o['asm']) != o['off']:
            errs.append(f'{mod} {o["asm"]}: at {o["off"]:#06x} here, {pubs.get(o["asm"], 0):#06x} in the map')
    for p in publics:
        if p in pubs and lo <= pubs[p] < lo + size and not any(o['off'] <= pubs[p] < o['off'] + o['w'] * len(o['vals']) for o in objs):
            errs.append(f'{mod}: public {p} is not an object')
    return objs, errs


def cval(v, w, rel, sym):
    if w == 4:
        lo, hi = v & 0xFFFF, v >> 16
        seg = f'(uint32_t)(0x{hi:04X}u + PORT_LOAD_SEG)' if 2 in rel else f'0x{hi:04X}u'
        return f'{seg} << 16 | 0x{lo:04X}u' + (f' /* {sym}: {SEGNAMES.get(hi, "")}:{lo:04X}h */' if sym else '')
    if rel: return f'0x{v:04X}u + PORT_LOAD_SEG' + (f' /* {sym} */' if sym else '')
    t = f'0x{v:0{w * 2}X}'
    return t + (f' /* {sym} */' if sym else '')


def cobj(o):
    w, vals = o['w'], o['vals']
    ty = CTYPE.get(o['name'], CT[w])
    st = 'static ' if o['static'] else ''
    arr = f'[{len(vals)}]' if len(vals) > 1 else ''
    head = f'/* {o["mod"][:-4]} +{o["off"] - o["mod_lo"]:X}h, DGROUP:{o["off"]:04X}h' + (f': {o["comment"]}' if o['comment'] else '') + \
        (f' (with {o["merged"][0]} to {o["merged"][-1]})' if len(o.get('merged', [])) > 1 else f' (with {o["merged"][0]})' if o.get('merged') else '') + ' */'
    if w == 1 and len(vals) > 1 and all(32 <= v[0] < 127 and chr(v[0]) not in '"\\' for v in vals):
        s = ''.join(chr(v[0]) for v in vals)
        return [head, f'{st}{ty} {o["name"]}{arr} = "{s}";']
    if all(v[0] == 0 and not v[1] and not v[2] for v in vals):
        return [head, f'{st}{ty} {o["name"]}{arr};']
    cs = [cval(v, w, rel, sym) for v, rel, sym in vals]
    if not arr: return [head, f'{st}{ty} {o["name"]} = {cs[0]};']
    if any('/*' in c for c in cs) or w == 4:
        body = [f'    {c},' for c in cs]
    else:
        per = 16 if w == 1 else 8
        body = ['    ' + ', '.join(cs[i:i + per]) + ',' for i in range(0, len(cs), per)]
    return [head, f'{st}{ty} {o["name"]}{arr} = {{'] + body + ['};']


def main(a):
    segs, pubs = read_map()
    dg, rel = read_exe()
    allobjs, errs = [], []
    for mod, path in MODULES.items():
        objs, e = objects(mod, path, segs, pubs, dg, rel)
        for o in objs: o['mod_lo'] = segs[mod][0]
        allobjs += objs; errs += e
    names = [o['name'] for o in allobjs]
    errs += [f'{n}: two objects' for n in sorted(set(n for n in names if names.count(n) > 1))]
    if errs: sys.exit('asmdata.py:\n  ' + '\n  '.join(errs))
    allobjs.sort(key=lambda o: o['off'])
    t = ['/* asmdata.c: replaces DGROUP\'s bytes of the assembly modules (docs/PORT.md): their',
         '   variables as named C objects, with the initial values of their .ASM files. Written by',
         '   tools/asmdata.py from the .ASM sources, checked against the exact link\'s map and EXE; do',
         '   not edit by hand. The modules\' code reaches them at DS: offsets through the DGROUP window',
         '   (x86/dgwin.c), which sends each offset of asm_dg_map[] to its object. A public keeps its',
         '   name without the underscore; the rest keep their .ASM names and are static. A far pointer',
         '   is a uint32_t, its segment in the high word; a segment DOS relocates at load is written',
         '   + PORT_LOAD_SEG. */',
         '#include <stdint.h>', '#include "port.h"', '#include "dgwin.h"', '']
    mod = None
    for o in allobjs:
        if o['mod'] != mod:
            mod = o['mod']; lo, n = segs[mod]
            t += ['', f'/* ---- {mod} ({MODULES[mod]}): DGROUP:{lo:04X}h, {n} bytes ---- */']
        t += cobj(o)
    t += ['', 'const struct dg_entry asm_dg_map[] = {']
    t += [f'    {{ 0x{o["off"]:04X}, {o["w"] * len(o["vals"])}, 0, (unsigned char *)&{o["name"]} }},' for o in allobjs]
    t += ['};', f'const int asm_dg_nmap = {len(allobjs)};', '']
    text = '\n'.join(t)
    if '--check' in a:
        ok = os.path.exists(OUT) and open(OUT).read() == text
        print('asmdata.c ' + ('up to date' if ok else 'out of date')); return 0 if ok else 1
    open(OUT, 'w').write(text)
    print(f'asmdata.c: {len(allobjs)} objects, {sum(o["w"] * len(o["vals"]) for o in allobjs)} bytes, '
          f'{sum(not o["static"] for o in allobjs)} public, {len(MODULES)} modules')
    return 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
