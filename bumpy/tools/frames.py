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
    addrs = find(dump, names.COPY_PROTECT)   # dump = DS:4 onward (rungame d:@...+0); {'tab2': 0xB1AA, ...}

Any function: by its return address. The program is compact model (near code), so a call
pushes a 2-byte IP, and BP-framed functions push BP after it: on the stack, [BP] is the saved BP,
[BP+2] the return IP, the locals below BP. calls() lists every near call (E8 rel16) in the EXE's
_TEXT (CS = the load segment: symbols.tsv's 0000:XXXX are IPs) with its return IP and its caller and
callee (by symbols.tsv); stack(dump) reads the stack words above dgroup_end and keeps those that are
return IPs: the call stack, innermost first, with each frame's BP (= the word's address - 2).
frame(dump, func) is the BP of FUNC's newest frame (the return IP of a call to it).
    python3 tools/frames.py --stack DUMP.bin     the live call stack in a dump (DS:4 onward; chain())
    python3 tools/frames.py --callers FUNC       the return IPs of the calls to FUNC
    python3 tools/frames.py --watch FUNC... (--fifo PATH | --dump FILE) [--count N] [--every MS] [--key N:STEP] [--break]
                                                 --break stops the game in FUNC's epilogue (a jmp $
                                                 patched over it) for each poll, so its locals are live
                                                 FUNC's locals by name in its live frame (when it
                                                 is on the stack) and the globals FUNC names, from a dump
                                                 or a live session (play_pretty --fifo PATH); a line each
                                                 time they change
    python3 tools/frames.py --locals FUNC...     FUNC's locals and their BP offsets, from a
                                                 copy of the C units compiled with -v (Turbo C's debug
                                                 records, COMENT E5/E6) into build/debug-v (Exhume's
                                                 tclocals.py)
In an earlier pass's dump (on the copy-protection question): copy_protect's frame has BP = DS:B1E0 (return IP
2D3B at DS:B1E2): val is BP-2, want BP-4, tab2 BP-36h; the array search gives the same.
"""
import os, re, sys, glob
CODE_C = ('STARTUP', 'GAME', 'BALLMOVE', 'MONSTER', 'GFXSETUP', 'HISCORE', 'STEPS', 'PATHSTEP', 'BOARDFX', 'SFX', 'DISKIO')     # The C files that hold code (were T*.C)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import names                 # Symbol names, carried by make rename ([rename] also)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DGROUP_END = 0xA202          # exhume.toml [layout] dgroup_end
SIZES = {'char': 1, 'int': 2, 'short': 2, 'long': 4,
         'int16': 2, 'uint16': 2, 'int32': 4, 'uint32': 4}   # portable.h's widths


def function_body(func):
    for p in sorted(glob.glob(os.path.join(ROOT, 'src', '**', '*.C'), recursive=True)):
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
    for m in re.finditer(r'^\s*((?:unsigned\s+|signed\s+)?(char|int|short|long|u?int16|u?int32))\s+(\w+)\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}\s*;',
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


MAP = None                  # use_map(PATH): a modding build's own TLINK map, not symbols.tsv


def use_map(path, exe):
    """Take the functions' IPs and DS:0's image offset from the TLINK map PATH (link.py --mod's
    BUMPY.MAP) and read epilogues from EXE: holds then work for mods that change code size"""
    global MAP, EXE, DS0_IMAGE
    MAP, EXE = path, exe
    for l in open(path, encoding='latin1'):
        f = l.split()
        if len(f) > 3 and f[3] == '_DATA' and f[0].endswith('H'): DS0_IMAGE = int(f[0][:-1], 16); break


def map_bss(path, module='globals.c'):
    """(start, end) DS offsets of MODULE's _BSS in a TLINK map (the traces' range). The
    game's variables are GLOBALS.C's; the default still named the file of an earlier pass (t0bf9.c)."""
    for l in open(path, encoding='latin1'):
        f = l.split()
        if len(f) > 5 and f[3] == 'S=_BSS' and f[5] == 'M=' + module:
            a = int(f[0].split(':')[1], 16); return a, a + int(f[1], 16)
    return None


def ds_symbols(path=None):
    """{name: DS offset} of the DGROUP variables: symbols.tsv's DS:XXXX, or a TLINK map's publics
    (103B:XXXX, the DGROUP segment)"""
    out = {}
    if path:
        for l in open(path, encoding='latin1'):
            f = l.split()
            # TLINK writes `idle` only for a public no other module refers to; since the cuts of
            # an earlier pass most publics are referred to from another module and have no such word
            if len(f) in (2, 3) and (len(f) == 2 or f[1] == 'idle') and f[-1].startswith('_') and not f[0].startswith('0000:') and ':' in f[0]:
                out[f[-1][1:]] = int(f[0].split(':')[1], 16)
        return out
    for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1 and f[1].startswith('DS:'): out[f[0].lstrip('_')] = int(f[1][3:], 16)
    return out


def functions():
    """{IP: name} of the _TEXT functions in symbols.tsv (0000:XXXX); or in use_map's map"""
    out = {}
    if MAP:
        for l in open(MAP, encoding='latin1'):
            f = l.split()
            if len(f) in (2, 3) and f[0].startswith('0000:') and (len(f) == 2 or f[1] == 'idle') and f[-1].startswith('_'):
                out[int(f[0][5:], 16)] = f[-1][1:]
        return out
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
            if run[-1][1] == '?' or run[-1][2] == names.MAIN: break
        if run[-1][2] == names.MAIN and len(run) > len(best): best = run
    return best


def frame(dump, func, base=4, exe=EXE, stopped=False):
    """the BP of FUNC's innermost frame on the live call stack, or None. STOPPED (the game is held
    in FUNC by a breakpoint): the innermost return IP of a call to FUNC, without chain(), which breaks at
    calls through pointers (the ball's path handlers: call [bx] pushes no E8 return IP)"""
    for a, caller, callee in (stack(dump, base, exe) if stopped else chain(dump, base, exe)):
        if callee == func: return a - 2
    return None


# The -v locals reader is Exhume's (profiles/borland-tc101/tclocals.py)
sys.path.insert(0, os.path.join((os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume')), 'profiles', 'borland-tc101'))
from tclocals import obj_locals


def unit_start(stem):
    """The offset in _TEXT where the C file STEM starts, from map/units.tsv (the files' names said it
    until they were renamed: T0BF9 started at 0BF9h)"""
    for l in open(os.path.join(ROOT, 'map', 'units.tsv')):
        f = l.split('\t')
        if f[0] == stem and len(f) > 3: return int(f[3], 16)
    raise KeyError(stem)


def debug_objects(stems=None):
    """the C units compiled with -v into build/debug-v (tclocals.debug_objects); {stem: OBJ}"""
    import tclocals
    return tclocals.debug_objects(os.path.join(ROOT, 'exhume.toml'),
                                  [p for s in stems for p in glob.glob(os.path.join(ROOT, 'src', '**', s + '.C'), recursive=True)] if stems
                                  else sorted(p for s in CODE_C for p in glob.glob(os.path.join(ROOT, 'src', '**', s + '.C'), recursive=True)))


def locals_of(func, objs=None):
    """FUNC's locals: [(name, 'bp', offset) ...]; the scopes inside it (blocks) are merged"""
    import bisect
    fn = functions(); ip = {v: k for k, v in fn.items()}.get(func)
    if ip is None: return None
    starts = sorted(fn); k = bisect.bisect_right(starts, ip); end = starts[k] if k < len(starts) else 0x10000
    objs = objs or debug_objects()
    got = []
    for st, obj in objs.items():
        if not os.path.exists(obj): continue
        for s, ls in obj_locals(obj, unit_start(st)).items():
            if ip <= s < end: got += ls
    return got


def local(dump, func, name, base=4, exe=EXE, objs=None):
    """the DS address of FUNC's local NAME in its live frame (frame() + the -v offset), or None"""
    bp = frame(dump, func, base, exe)
    for n, kind, v in (locals_of(func, objs) or []):
        if n == name and kind == 'bp' and bp is not None: return bp + v
    return None


M = '@Turbo C++ - Copyright 1990+'        # C0's string at DS:4: rungame's d: marker for DS:4


def fifo_dumps(fifo, pre, gap=50):
    """two dumps GAP ms apart after the steps PRE: (first, number of bytes below dgroup_end that differ)"""
    r = fifo_step(fifo, pre + f'; d:w:{M}0:FFF0; w:{gap}; d:v:{M}0:FFF0')
    h = {l.split(' ', 2)[1]: bytes.fromhex(l.split(' ', 2)[2]) for l in r if l.startswith('hex ')}
    a, b = h['w'], h['v']
    return a, sum(x != y for x, y in zip(a[:DGROUP_END - 4], b[:DGROUP_END - 4]))


def fifo_dump(fifo, name='w', pre=''):
    """DS:4 onward from a session that rungame_session.py --fifo (or play_pretty --fifo) serves at FIFO,
    after the steps PRE (the game runs only during steps: a poll without w: sees the same state)"""
    import time
    out = fifo + '.out'; n = os.path.getsize(out)
    with open(fifo, 'w') as f: f.write((pre + '; ' if pre else '') + f'd:{name}:{M}0:FFF0\n')
    for _ in range(600):
        t = open(out, encoding='latin1').read()[n:]
        if t.endswith('ok\n'):
            for l in t.splitlines():
                if l.startswith(f'hex {name} '): return bytes.fromhex(l.split(' ', 2)[2])
            raise RuntimeError('no dump in the reply')
        time.sleep(0.1)
    raise RuntimeError('no reply from ' + fifo)


def globals_of(func):
    """[(name, DS address, size)] of the file-scope variables FUNC's body names (symbols.tsv DS:XXXX;
    the size from the declaration: char 1, long 4, else 2)"""
    path, body = function_body(func)
    if body is None: return []
    ds = {}
    for l in open(os.path.join(ROOT, 'symbols.tsv'), encoding='latin1'):
        f = l.rstrip('\n').split('\t')
        if len(f) > 1 and f[1].startswith('DS:') and f[0].startswith('_'): ds[f[0][1:]] = int(f[1][3:], 16)
    src = '\n'.join(open(p, encoding='latin1').read() for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.C'), recursive=True))
    out = []
    for w in dict.fromkeys(re.findall(r'\b[A-Za-z_]\w*\b', body)):
        if w not in ds: continue
        m = re.search(r'^(?:extern\s+)?(?:unsigned\s+|signed\s+)?(char|int|short|long|u?int16|u?int32)\b[^;(]*\b%s\b\s*[;,=]' % re.escape(w), src, re.M)
        out.append((w, ds[w], SIZES.get(m.group(1), 2) if m else 1))
    return out


DS0_IMAGE = 0x103B0         # DS:0's offset in the load image (C0's string, DS:4, is at 103B4h)


def hold_point(func, exe=None):
    """(IP, KIND) of the place to hold FUNC near its exit with a two-byte break, or None.
    KIND 'frame': its last `mov sp,bp` (8B E5); 'pop-ret': its last `pop bp; ret` (5D C3).
    A function without a frame (the assembly modules): its code is decoded from its start (Exhume's
    decoder, iced_x86) and its last near ret is taken. A break on the ret itself would overwrite the byte after
    it (b: refuses it), so:
      'pair'    the one-byte instruction before the ret, when nothing jumps to the ret: the break covers
                exactly that instruction and the ret (SP is one pop short of the return address if it is a pop);
      'before'  the instruction before the ret when it has two bytes or more: the game is held before it runs
                (for `call far X; ret` thunks that is before the call, the frame of the caller still as it
                was), and an exit that jumps straight to the ret is not caught;
      'before2' as 'before', one instruction earlier, when the one before the ret is a single byte and
                something jumps to the ret.
    None: no near ret, a ret that is the function's first instruction, or no such instruction.
    'far-pair', 'far-before': FUNC ends in `call far X; ret` (a thunk): the hold point is at the exit of
    the far routine X (its first retf, as above), after the work; IP is then a linear image address (segment
    * 16 + offset, above FFFFh), which code_phys and Break turn into a physical address like any IP. Every
    caller of X is held there, not only FUNC. If X's exit cannot be read, 'before' (the call itself) stays.
    A function with several rets: this is the last one's hold point; hold_points gives them all."""
    import bisect
    fn = functions(); ip = {v: k for k, v in fn.items()}.get(func)
    if ip is None: return None
    starts = sorted(fn); k = bisect.bisect_right(starts, ip); end = starts[k] if k < len(starts) else 0x10000
    t = open(exe or EXE, 'rb').read()[HEADER + ip:HEADER + end]
    i = t.rfind(b'\x8b\xe5')
    if i >= 0: return ip + i, 'frame'
    i = t.rfind(b'\x5d\xc3')
    if i >= 0: return ip + i, 'pop-ret'
    return (_asm_holds(t, ip, open(exe or EXE, 'rb').read()[HEADER:]) or [None])[-1]


def _iced():
    try: import iced_x86
    except ImportError:               # the play tools run under the system python; the decoder is in Exhume's venv
        import glob
        sys.path += glob.glob(os.path.join((os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume')), '.venv', 'lib', 'python*', 'site-packages'))
        import iced_x86
    return iced_x86


def _far_hold(image, seg, off):
    """The hold point at the exit of the far routine at SEG:OFF (image values): decoded from its entry
    to its first retf; (linear image address, 'pair' | 'before') or None"""
    X = _iced(); lin = seg * 16 + off; dec = X.Decoder(16, image[lin:lin + 0x4000], ip=off); ins = []; targets = set()
    while dec.can_decode:
        x = dec.decode()
        if x.is_invalid or x.ip < off: return None
        ins.append(x)
        # Jumps only; a near call comes back (an earlier pass counted call targets too and gave up on five
        # routines whose subroutines lie after their retf)
        if x.op_count and x.op0_kind == X.OpKind.NEAR_BRANCH16 and x.mnemonic != X.Mnemonic.CALL: targets.add(x.near_branch16)
        if x.mnemonic == X.Mnemonic.RETF and x.len == 1: break
    else: return None
    if len(ins) < 2 or max(targets, default=0) > ins[-1].ip: return None      # code beyond the first retf is jumped to
    ret, prev = ins[-1], ins[-2]
    if prev.len == 1: return (seg * 16 + prev.ip, 'pair') if ret.ip not in targets else None
    return seg * 16 + prev.ip, 'before'


def _asm_holds(t, ip, image=None):
    """the hold points of the frameless function whose bytes are T (at IP), one per near ret, in address order"""
    X = _iced(); Decoder, Mnemonic, OpKind = X.Decoder, X.Mnemonic, X.OpKind
    dec = Decoder(16, t, ip=ip); ins = []; targets = set()
    while dec.can_decode:
        x = dec.decode()
        if x.is_invalid: break
        ins.append(x)
        if x.op_count and x.op0_kind == OpKind.NEAR_BRANCH16: targets.add(x.near_branch16)
    out = []
    for n, ret in enumerate(ins):
        if not (ret.mnemonic == Mnemonic.RET and ret.len == 1) or n == 0: continue
        prev = ins[n - 1]; h = None
        if prev.mnemonic == Mnemonic.RET: continue                                   # `ret; ret`: the first one
        if prev.len == 1:
            if prev.mnemonic in (Mnemonic.RETF, Mnemonic.IRET): continue
            if ret.ip not in targets: h = (prev.ip, 'pair')
            elif n >= 2 and ins[n - 2].len >= 2: h = (ins[n - 2].ip, 'before2')
        else:
            h = (prev.ip, 'before')
            if image is not None and prev.mnemonic == Mnemonic.CALL and prev.op0_kind == OpKind.FAR_BRANCH16:
                # A thunk, `call far X; ret`: hold at the far routine's exit, after its work
                f = _far_hold(image, prev.far_branch_selector, prev.far_branch16)
                if f: h = (f[0], 'far-' + f[1])
        if h and h not in out: out.append(h)
    return out


def hold_points(func, exe=None):
    """Every hold point of FUNC, [(IP, KIND)...]: one for a function with a frame (hold_point); for a
    function without one, one per near ret, so every exit is caught (but for an exit that jumps straight to
    a ret whose hold point is 'before'). Set a break on each; Session.stopped_at tells which one holds."""
    import bisect
    h = hold_point(func, exe)
    if not h or h[1] in ('frame', 'pop-ret'): return [h] if h else []
    fn = functions(); ip = {v: k for k, v in fn.items()}[func]
    starts = sorted(fn); k = bisect.bisect_right(starts, ip); end = starts[k] if k < len(starts) else 0x10000
    image = open(exe or EXE, 'rb').read()[HEADER:]
    return _asm_holds(image[ip:end], ip, image)


def exit_ip(func, exe=None):
    """the IP of FUNC's hold point near its exit (hold_point): its last `mov sp,bp` (8B E5), else its last
    `pop bp; ret` (5D C3); for a function without a frame, a two-byte place before its last ret
    (an earlier pass's fallback, the bare ret itself, is what b: refuses)"""
    h = hold_point(func, exe)
    return h[0] if h else None


def fifo_step(fifo, line):
    """send LINE to a --fifo session and return the lines of its reply"""
    import time
    out = fifo + '.out'; n = os.path.getsize(out)
    with open(fifo, 'w') as f: f.write(line + '\n')
    for _ in range(1200):
        t = open(out, encoding='latin1').read()[n:]
        if t.endswith('ok\n'): return t.splitlines()
        time.sleep(0.05)
    raise RuntimeError('no reply from ' + fifo)


STILL = 32                   # Held, two dumps 50 ms apart differ in 18-20 bytes; running, 50 to 1300


class Break:
    """a breakpoint in a --fifo session: `jmp $` (EB FE) written over FUNC's epilogue, so the game spins
    inside FUNC with its frame intact (BP set, the locals at their last values) until the bytes are put
    back. The code's physical address is DS:4's (found by C0's string) - 4 - DS0_IMAGE."""
    def __init__(self, fifo, func, exe=EXE):
        self.fifo = fifo; self.ip = exit_ip(func, exe)
        if self.ip is None: raise RuntimeError(f'no epilogue found for {func}')
        self.orig = open(exe, 'rb').read()[HEADER + self.ip:HEADER + self.ip + 2]
        r = [l for l in fifo_step(fifo, 'm:' + M[1:-1]) if l.startswith('memory ')]
        ds4 = int(r[0].split(': ')[1].split()[0], 16)
        self.phys = ds4 - 4 - DS0_IMAGE + self.ip
        self.cs = (ds4 - 4 - DS0_IMAGE) >> 4      # the load segment (CS), checked beside the pushed IP
    # Exhume's rungame_session b:/u: steps (they save and restore the bytes themselves)
    def arm(self): return 'b:%X' % self.phys
    def disarm(self): return 'u:%X' % self.phys


def watch(dump, func, objs=None, base=4, stopped=False):
    """'name=value ...' of FUNC's locals in its live frame (if it is on the stack) and the globals it names"""
    import struct
    rd = lambda a, n: int.from_bytes(dump[a - base:a - base + n], 'little')
    parts = []
    bp = frame(dump, func, base, stopped=stopped)
    if bp is not None:
        ls = locals_of(func, objs) or []
        offs = sorted({v for _, k, v in ls if k == 'bp'} | {0})
        for n, kind, v in ls:
            # The size is the gap to the next local above it (or to BP), at most 4 bytes
            if kind == 'bp':
                z = min(4, offs[offs.index(v) + 1] - v)
                parts.append(f'{n}={rd(bp + v, z):0{2 * z}X}')
    else: parts.append('(not on the stack)')
    for n, a, size in globals_of(func):
        parts.append(f'{n}={rd(a, size):0{2 * size}X}')
    return ' '.join(parts)


def main(argv):
    if argv[:1] == ['--watch']:
        import argparse, time
        ap = argparse.ArgumentParser(prog='frames.py --watch')
        ap.add_argument('func', nargs='+'); ap.add_argument('--fifo'); ap.add_argument('--dump')
        ap.add_argument('--count', type=int, default=1); ap.add_argument('--every', type=int, default=100,
                        help='ms of game time between polls (a w: step)')
        ap.add_argument('--key', action='append', default=[], help='N:STEP, a step sent before poll N (h:ArrowUp:300)')
        ap.add_argument('--break', dest='brk', action='store_true',
                        help='stop the game in the (first) FUNC\'s epilogue for each poll')
        a = ap.parse_args(argv[1:])
        objs = debug_objects(); last = {}
        brk = Break(a.fifo, a.func[0]) if a.brk else None
        for i in range(a.count):
            keys = '; '.join(k.split(':', 1)[1] for k in a.key if int(k.split(':', 1)[0]) == i)
            pre = [x for x in (keys, f'w:{a.every}' if i or brk else '') if x]
            if brk: pre.insert(0, brk.arm())
            if brk:
                # Held in FUNC, DGROUP does not change between two dumps (the game runs
                # only in the steps, the timer ISR's bytes aside); otherwise FUNC was not reached
                d, moved = fifo_dumps(a.fifo, '; '.join(pre)); fifo_step(a.fifo, brk.disarm())
                # Held at the jmp $, the timer interrupt pushes the loop's IP (and CS, flags) just
                # below FUNC's locals; an idle game (a screen waiting for a key) also leaves DGROUP still
                bp = frame(d, a.func[0], stopped=True); seen = None
                if bp is not None:
                    # The interrupt's IP word, with CS (the code's segment) above it; from 60h below
                    # BP up to just below the return IP: held at a frameless function's ret, SP is at the
                    # return IP (BP + 2 here), so the pushed IP is at BP - 4
                    w = lambda x: int.from_bytes(d[x - 4:x - 2], 'little')
                    for x in range(bp - 0x60, bp + 2, 2):
                        if w(x) == brk.ip and w(x + 2) == brk.cs: seen = x
                if seen is not None: fifo_step(a.fifo, 'p:%s%X:0000' % (M, seen - 4))  # no stale mark next time
                if moved >= STILL or seen is None:     # not reached: say so once, show no stale frame
                    if last.get('') != 'run': print(f'{i:4d} (not held in {a.func[0]}: not reached)', flush=True)
                    last[''] = 'run'; continue
                last[''] = 'stop'
                print(f'{i:4d} stopped in {a.func[0]} at {brk.ip:04X} ({moved} bytes of DGROUP moved; its IP pushed at DS:{seen:04X})', flush=True)
            else: d = open(a.dump, 'rb').read() if a.dump else fifo_dump(a.fifo, pre='; '.join(pre))
            for f in a.func:
                w = watch(d, f, objs, stopped=bool(brk) and f == a.func[0])
                if brk or last.get(f) != w: print(f'{i:4d} {f}: {w}', flush=True); last[f] = w
        return 0
    if argv[:1] == ['--locals']:
        objs = debug_objects()
        for f in argv[1:]:
            for name, kind, v in locals_of(f, objs) or []:
                print(f'{f}: {name}: ' + (f'BP{v:+d}' if kind == 'bp' else f'register {v}'))
        return 0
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
    for p in glob.glob(os.path.join(ROOT, 'src', '**', '*.C'), recursive=True):
        funcs |= set(re.findall(r'^[A-Za-z_][\w \*]*\b(\w+)\s*\([^;{]*\)\s*\{', open(p, encoding='latin1').read(), re.M))
    for f in sorted(funcs):
        a = arrays(f)
        if a: print(f, ' '.join(f'{n}[{len(b)} bytes]' for n, b in a))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
