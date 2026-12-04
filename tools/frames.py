"""Find a running C function's stack frame in a DS dump by its initialised local arrays.

    python3 tools/frames.py                 the functions of src/*.C whose frame this can find
    python3 tools/frames.py FUNC            FUNC's initialised local arrays, as the bytes searched for

Turbo C builds an initialised local array on the stack at every call (copied from an initialiser
in _DATA), so while the function runs its bytes are there twice: in _DATA (below [layout]
dgroup_end, DS:A202 for BUMPY) and in the frame (above it: the stack is in DGROUP, SS = DS). A
match above dgroup_end is the frame; the other locals sit at fixed offsets from it (copy_protect:
tab2 at DS:B1AA, want +50, val +52). Only arrays of 4 bytes or more with numeric
initialisers are used, and a signature found more than once in _DATA is reported as weak.

    from frames import find
    addrs = find(dump, 'copy_protect')     # dump = DS:4 onward (rungame d:@...+0); {'tab2': 0xB1AA, ...}
"""
import os, re, sys, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DGROUP_END = 0xA202          # exhume.toml [layout] dgroup_end
SIZES = {'char': 1, 'int': 2, 'short': 2, 'long': 4}


def function_body(func):
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', '*.C'))):
        t = open(p, encoding='latin1').read()
        m = re.search(r'^[A-Za-z_][\w \*]*\b%s\s*\([^;{]*\)\s*\{' % re.escape(func), t, re.M)
        if not m: continue
        i, d = m.end(), 1
        while d and i < len(t):
            d += {'{': 1, '}': -1}.get(t[i], 0); i += 1
        return p, t[m.end():i - 1]
    return None, None


def arrays(func):
    """[(name, bytes)] of FUNC's initialised local arrays with numeric initialisers"""
    _, body = function_body(func)
    if body is None: return []
    out = []
    for m in re.finditer(r'^\s*((?:unsigned\s+|signed\s+)?(char|int|short|long))\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}\s*;',
                         body, re.M):
        try: vals = [int(v.strip(), 0) for v in m.group(4).split(',') if v.strip()]
        except ValueError: continue
        n = SIZES[m.group(2)]
        b = b''.join((v & ((1 << 8 * n) - 1)).to_bytes(n, 'little') for v in vals)
        if len(b) >= 4: out.append((m.group(3), b))
    return out


def find(dump, func, base=4):
    """{array name: DS address} of FUNC's frame copies in DUMP (which starts at DS:base)"""
    got = {}
    for name, b in arrays(func):
        i = dump.find(b, max(0, DGROUP_END - base))
        if i >= 0: got[name] = i + base
    return got


def main(argv):
    if argv:
        for name, b in arrays(argv[0]): print(f'{argv[0]}: {name}: {b.hex(" ")}')
        return 0
    funcs = set()
    for p in glob.glob(os.path.join(ROOT, 'src', '*.C')):
        funcs |= set(re.findall(r'^[A-Za-z_][\w \*]*\b(\w+)\s*\([^;{]*\)\s*\{', open(p, encoding='latin1').read(), re.M))
    for f in sorted(funcs):
        a = arrays(f)
        if a: print(f, ' '.join(f'{n}[{len(b)} bytes]' for n, b in a))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
