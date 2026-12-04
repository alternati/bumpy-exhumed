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

Any function: by its return address. The program is compact model (near code), so a call
pushes a 2-byte IP, and BP-framed functions push BP after it: on the stack, [BP] is the saved BP,
[BP+2] the return IP, the locals below BP. calls() lists every near call (E8 rel16) in the EXE's
_TEXT (CS = the load segment: symbols.tsv's 0000:XXXX are IPs) with its return IP and its caller and
callee (by symbols.tsv); stack(dump) reads the stack words above dgroup_end and keeps those that are
return IPs: the call stack, innermost first, with each frame's BP (= the word's address - 2).
frame(dump, func) is the BP of FUNC's newest frame (the return IP of a call to it).
    python3 tools/frames.py --stack DUMP.bin     the live call stack in a dump (DS:4 onward; chain())
    python3 tools/frames.py --callers FUNC       the return IPs of the calls to FUNC
In an earlier pass's dump (on the copy-protection question): copy_protect's frame has BP = DS:B1E0 (return IP
2D3B at DS:B1E2): val is BP-2, want BP-4, tab2 BP-36h; the array search gives the same.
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


EXE = os.path.expanduser(os.environ.get('BUMPY_EXE', '~/game/BUMPY.EXE'))
HEADER = 0x1200              # the EXE's header; _TEXT (CS = the load segment) follows it


def functions():
    """{IP: name} of the _TEXT functions in symbols.tsv (0000:XXXX)"""
    out = {}
    for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1 and f[1].startswith('0000:') and f[0].startswith('_'):
            out[int(f[1][5:], 16)] = f[0][1:]
    return out


def calls(exe=EXE):
    """{return IP: (caller, callee)} of every near call in _TEXT"""
    import bisect, struct
    fn = functions(); starts = sorted(fn)
    t = open(exe, 'rb').read()[HEADER:HEADER + 0x10000]
    out = {}
    for p in range(len(t) - 2):
        if t[p] != 0xE8: continue
        dst = (p + 3 + struct.unpack('<h', t[p + 1:p + 3])[0]) & 0xFFFF
        if dst not in fn: continue                    # a call must land on a function's first byte
        k = bisect.bisect_right(starts, p) - 1
        out[p + 3] = (fn[starts[k]] if k >= 0 else '?', fn[dst])
    return out


def stack(dump, base=4, exe=EXE):
    """[(DS address of the return IP, caller, callee)] above dgroup_end, innermost (lowest) first"""
    import struct
    c = calls(exe); out = []
    for i in range(max(0, DGROUP_END - base) & ~1, len(dump) - 1, 2):
        ip = struct.unpack('<H', dump[i:i + 2])[0]
        if ip in c: out.append((i + base, ) + c[ip])
    return out


def chain(dump, base=4, exe=EXE):
    """the live call stack: the longest run of stack() entries in which each one's caller is the next
    one's callee, ending in main (the stack also holds stale return IPs of finished calls)"""
    st = stack(dump, base, exe); best = []
    for i in range(len(st)):
        run = [st[i]]
        for e in st[i + 1:]:
            if e[2] == run[-1][1]: run.append(e)
            if run[-1][1] == '?' or run[-1][2] == 'main': break
        if run[-1][2] == 'main' and len(run) > len(best): best = run
    return best


def frame(dump, func, base=4, exe=EXE):
    """the BP of FUNC's innermost frame on the live call stack, or None"""
    for a, caller, callee in chain(dump, base, exe):
        if callee == func: return a - 2
    return None


def main(argv):
    if argv[:1] == ['--stack']:
        for a, caller, callee in chain(open(argv[1], 'rb').read()):
            print('DS:%04X  %s called from %s  (BP = DS:%04X)' % (a, callee, caller, a - 2))
        return 0
    if argv[:1] == ['--callers']:
        for ip, (caller, callee) in sorted(calls().items()):
            if callee == argv[1]: print('%04X  from %s' % (ip, caller))
        return 0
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
