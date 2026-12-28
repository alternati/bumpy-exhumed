r"""The four blitters of segment 0AB9h against video memory: DOS's card against the port's
(tests/bltvga.sh).

    python3 tools/bltvga.py --config exhume.toml [--seed N] [--per N] [--dos] [--write-ref]
                            [--ref PATH] [--swap SOURCE=PATCHED ...] [--show N] [--exe PATH] [-v]

The routine fuzz (Exhume's tools/fuzzasm.py, tools/fuzz/parts/blt*.py) runs the blitters' original
bytes in Unicorn, which has no VGA: there the screen pages are scratch memory, and what the card
itself does with the port writes (the map mask, the read map, write mode 1's latch copy, read
mode 1's colour compare, the latches loaded by reads, the bit mask) is never checked. This is
that check. The same generated cases run

  - in DOS (DOSBox-X, headless, through Exhume's tools/dosrun.mjs; its default machine, an S3 VGA):
    tools/bltvga/bltvga.c and bltcall.asm, built with Turbo C++ 1.01 and TASM 2.0 (the matched
    build's toolchain, exhume.toml's [toolchain]) under emu2, load BUMPY.EXE's load module (the
    EXE the tree builds; the gate proves it the original) and call its far entries
    _blit_mem_to_mem_far (0AB9:0A73), _blit_mem_to_page_far (0D77), _blit_page_to_mem_far (1028),
    _blit_page_to_page_far (126E) on the real (emulated) card in mode 0Dh;
  - in the port: tools/bltvga/porthost.c, compiled with the port's flags and linked with the port's
    objects in place of sys/main.c (as fuzzasm.py builds its fuzzhost; with the fuzz host's BUMPY
    glue for the EXE's code blocks and DGROUP), calls the same entries through the x86 machine
    (sys/blt*.c by the glue), the pages being the VGA window and so vga.c's card;

and both write, per case, the CPU registers the entry leaves (AX BX CX DX SI DI BP, the flags CF
ZF SF DF OF), the card's registers (the sequencer's and graphics controller's indexes, the map
mask, the memory mode, GC 0-8), the latches (as a write in write mode 1 shows them), the request
block, the _blt_* variables (DGROUP:541Dh-5434h), the patched code bytes, and a CRC-32 of each
4 KB of each plane and of the 64 KB memory buffer. A case is a blitter, a video mode, a request
(op, flags, sizes, coordinates, pages, the memory image's place and size), the _screen_pages, the
card's state before the call (registers, indexes, the latches loaded from an address) and the
seeds that fill the four planes and the buffer (tools/bltvga/*.c generate the bytes themselves).

The DOS run is slow and needs DOSBox-X: its results for a fixed seed are recorded in
tests/bltvga/ref-seed<N>.bin.xz (only synthetic data: the generated cases' results, and the whole
planes and buffer of a few flagged cases), and the default run needs only the port: the cases are
generated again from the seed (the reference names their SHA-1), the port side runs, and its
results are compared with the reference's. --dos runs the DOS side now (and with --write-ref
records it as the reference). --swap SOURCE=PATCHED links the host with PATCHED compiled in
place of the port source SOURCE (a planted bug, the tree untouched). Exit 1 when a case differs.
"""
import os, sys, json, lzma, random, struct, hashlib, shutil, argparse, subprocess, time, zlib

here = os.path.dirname(os.path.abspath(__file__))
EXHUME = os.path.abspath(os.environ.get('EXHUME') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'exhume'))
sys.path.insert(0, os.path.join(EXHUME, 'tools'))
import portcfg                                    # noqa: E402
CFG, ARGV = portcfg.cli()
import portbuild, portcheck, sources            # noqa: E402

root = CFG.root
BLITTERS = ('mm', 'mp', 'pm', 'pp')
CASE_SIZE, RES_SIZE, OUT_HDR = 72, 428, 16
VERSION = 1
TOOLDIR = os.path.join(here, 'bltvga')
OUTDIR = os.path.join(CFG.build, 'bltvga')

# ---- the cases ---------------------------------------------------------------------------------

PAGE_SEGS = (0xA000, 0xA200)          # GFXMODE's _screen_pages for EGA and VGA (page 1: 2000h on)
OPNAMES = {0: 'copy', 1: 'none', 2: 'masked_inv', 3: 'or', 4: 'and', 5: 'xor', 6: 'masked'}


def opname(blt, op):
    """the handler an op reaches: op 2 is the masked op with `not ax` in the memory-to-page blitter
    only, a bare retn in the other three, as op 1 and the ops past the table are"""
    if op in (0, 3, 4, 5, 6) or (op == 2 and blt == 1): return OPNAMES[op]
    return 'retn'


def _req(**f):
    """a request block (BLTREQ.INC), 26h bytes, then the skip word (+26h); pointers' offsets only"""
    return struct.pack('<HHHHHHHHHHHHHHHHH4BH', f['spage'], f['soff'], 0, f['sx'], f['sy'], f['sw'], f['sh'],
                       f['dpage'], f['doff'], 0, f['dx'], f['dy'], f['dw'], f['dh'], f['op'], f['w'], f['h'],
                       *f['colors'], f['skip'])


def _effective_op(op):
    """the op _blt_setup leaves: flag 100h clears bit 0 and the high byte (`and 0FEh`), 200h and
    400h clear themselves"""
    if op & 0x100: return op & 0xFE
    return op & ~0x600 & 0xFFFF


def gen_case(rng, blt, full=False):
    """one case for blitter blt (0 mm, 1 mp, 2 pm, 3 pp): (record bytes, a description). Every
    address the blit can reach is kept inside video memory (A000:0000-FFFFh, no offset wrap) and
    inside the 64 KB buffer: beyond them DOS and the port have different memory, which is not what
    this control is about. Excluded as the fuzz excludes them (the routine fuzz runs them): the logic
    ops of the page-to-page blitter with a width of 0 (pp_logic_plane's jcxz fault), widths of 256
    bytes or more (the 65536-word loops), ops 8, 9 and past 12 (re-entering _blt_*_planar, the
    register tables as code), negative page numbers (_screen_pages[-1])."""
    src_page = blt in (2, 3)
    dst_page = blt in (1, 3)
    for _ in range(100000):
        vmode = rng.choice((1, 2)) if rng.random() < 0.96 else rng.choice((0, 3, 4, 5))
        kind = 2 if full else rng.choice((0, 0, 0, 1, 1, 2))
        base_ops = {0: (0, 3, 4, 5, 6), 1: (0, 2, 3, 4, 5, 6), 2: (0, 3, 4, 5, 6), 3: (0, 3, 4, 5, 6)}[blt]
        weights = {0: 3, 2: 2, 3: 2, 4: 2, 5: 2, 6: 3}
        op = rng.choices(base_ops, [weights[o] for o in base_ops])[0] if rng.random() < 0.95 else rng.choice((1, 2, 7, 10, 11, 12))
        if full: op = 6 if blt != 0 else 0
        skip = 0
        if rng.random() < 0.15:
            op |= 0x100
            skip = rng.choice((0, 1, 3, 7, rng.randrange(0, 16), rng.randrange(0, 0x40), 0x100))
        if rng.random() < 0.2: op |= 0x200
        if rng.random() < 0.2: op |= 0x400
        eff = _effective_op(op)
        if eff in (8, 9) or eff > 12: continue
        # widths in words (0, 1, up to the page's 20, past it, 127: 254 bytes, the widest that keeps the
        # row loops' counts in their low bytes), heights in 8-line rows (0 and 32 = 256 lines: none)
        w = rng.choice((0, 1, 2, rng.randrange(1, 21), rng.randrange(1, 21), rng.randrange(1, 21),
                        rng.randrange(1, 21), 20, rng.randrange(1, 41), rng.randrange(1, 64), 127))
        h = rng.choice((0, 1, 1, rng.randrange(1, 26), rng.randrange(1, 26), rng.randrange(1, 26),
                        rng.randrange(1, 26), rng.randrange(1, 26), 25, 31, 32))
        if full: w, h = rng.randrange(4, 21), rng.randrange(4, 26)
        if blt == 3 and eff in (3, 4, 5) and w == 0: w = 1
        wb, lines = w * 2, h * 8
        rows = lines & 0xFF
        # the source and destination: a page (20 x 25, stride 40) or a memory image in the buffer
        pages = [0, PAGE_SEGS[0], 0, PAGE_SEGS[1]]
        if rng.random() < 0.2:
            i = rng.choice((0, 2))
            pages[i] = rng.randrange(0, 0x40)
            # the segment lowered to match now and then, never below A000h: the port's paragraph map
            # has the window at A000h-AFFFh only (a page at 9FFF:0014h is video memory in DOS and an
            # unmapped segment in the port, which no game state gives: GFXMODE stores A000h, A200h)
            if rng.random() < 0.5 and pages[i + 1] - (pages[i] >> 4) >= 0xA000: pages[i + 1] -= pages[i] >> 4
        refused = rng.random() < 0.03
        f = dict(spage=0, soff=0, sx=0, sy=0, sw=0, sh=0, dpage=0, doff=0, dx=0, dy=0, dw=0, dh=0,
                 op=op, w=w, h=h, colors=[rng.getrandbits(8) for _ in range(4)], skip=skip)
        ok, desc = True, []
        for side in ('s', 'd'):
            is_page = src_page if side == 's' else dst_page
            xb = 1 if (op & (0x200 if side == 's' else 0x400)) else 0
            ylines_extra = skip if (side == 's' and op & 0x100) else 0
            if is_page:
                pg = rng.choice((0, 1))
                if refused and (side == 'd' or blt == 2): pg = rng.choice((2, 0x7FFF))
                x = rng.randrange(0, 21) if rng.random() < 0.9 else rng.randrange(0, 24)
                y = rng.randrange(0, 26) if rng.random() < 0.9 else rng.randrange(0, 29)
                if side == 'd' and blt == 3 and rng.random() < 0.4:   # overlapping the source
                    pg = f['spage'] if f['spage'] in (0, 1) else pg
                    x = max(0, f['sx'] + rng.randrange(-2, 3)); y = max(0, f['sy'] + rng.randrange(-2, 3))
                f[side + 'page'], f[side + 'x'], f[side + 'y'] = pg, x, y
                if pg in (0, 1):
                    off, seg = pages[pg * 2], pages[pg * 2 + 1]
                    if side == 's':   # _blt_set_ptrs normalises a source page's pointer
                        lin0 = seg * 16 + off
                        seg, off = lin0 >> 4, lin0 & 15
                    start = off + (y * 8 + ylines_extra) * 40 + x * 2 + xb
                    end = start + max(rows - 1, 0) * 40 + wb + 2
                    if end >= 0x10000 or seg * 16 + end > 0xB0000: ok = False
                    desc.append(f'{side}page {pg} ({x},{y})')
                else:
                    desc.append(f'{side}page {pg:#x} (refused)')
            else:
                iw = rng.choice((rng.randrange(1, 41), max(w, 1), max(w, 1) + rng.randrange(0, 4), 20))
                ih = rng.choice((rng.randrange(1, 26), max(h, 1), rng.randrange(1, 9)))
                stride, plane = iw * 2, iw * 2 * ih * 8
                if plane > 0x3FFF: ok = False; break
                x = rng.randrange(0, max(1, iw - w) + 1)
                y = rng.randrange(0, max(1, ih - h) + 1)
                if rng.random() < 0.1: x, y = rng.randrange(0, iw + 2), rng.randrange(0, ih + 2)
                start_rel = (y * 8 + ylines_extra) * stride + x * 2 + xb
                reach = start_rel + 3 * plane + max(rows - 1, 0) * stride + wb + 2
                if reach >= 0x10000: ok = False; break
                off = rng.choice((0, rng.randrange(0, 0x10000 - reach), rng.randrange(0, 0x10000 - reach),
                                  (0x10000 - reach - 1) & ~0xF, rng.randrange(0, 16)))
                if off + reach >= 0x10000: ok = False; break
                f[side + 'off'], f[side + 'x'], f[side + 'y'], f[side + 'w'], f[side + 'h'] = off, x, y, iw, ih
                desc.append(f'{side}img {iw}x{ih}@{off:04x} ({x},{y})')
        if not ok: continue
        latch_off = rng.getrandbits(16)
        pre = [rng.randrange(0, 5), rng.randrange(0, 9), rng.randrange(0, 16), rng.randrange(0, 16),
               rng.randrange(0, 16), rng.randrange(0, 16), rng.randrange(0, 0x20), rng.randrange(0, 4),
               rng.choice((0, 1, 2, 8, 9, 10)), rng.randrange(0, 16), rng.getrandbits(8)]
        rec = struct.pack('<BBBBHHH', blt, vmode, kind, 1 if full else 0, rng.getrandbits(16) | 1,
                          rng.getrandbits(16) | 1, latch_off)
        rec += bytes(pre[:2]) + bytes(pre[2:]) + b'\0' + struct.pack('<4H', *pages) + _req(**f) + b'\0\0'
        assert len(rec) == CASE_SIZE, len(rec)
        d = (f'{BLITTERS[blt]} mode {vmode} op {op:#x} ({opname(blt, eff)}) w {w} h {h} '
             + ' '.join(desc) + (f' skip {skip}' if op & 0x100 else '') + f' fill {kind}'
             + (f' pages {pages[0]:x}:{pages[1]:04x}/{pages[2]:x}:{pages[3]:04x}' if pages != [0, 0xA000, 0, 0xA200] else ''))
        if vmode not in (1, 2): d = d.replace(f'({opname(blt, eff)})', f'({opname(blt, eff)}; mode {vmode}: retn)')
        return rec, dict(blt=blt, op=opname(blt, eff) if vmode in (1, 2) else f'mode {vmode}', desc=d)
    raise SystemExit('bltvga.py: no case found')


def gen_cases(seed, per):
    """per cases of each blitter, interleaved, then four flagged cases (whole planes recorded)"""
    rng = random.Random(seed)
    recs, meta = [], []
    for i in range(per * 4):
        r, m = gen_case(rng, i % 4)
        recs.append(r); meta.append(m)
    for b in (1, 2, 3, 0):
        r, m = gen_case(rng, b, full=True)
        recs.append(r); meta.append(m)
    data = b'BVGA' + struct.pack('<HH', VERSION, len(recs)) + b''.join(recs)
    return data, meta


# ---- the two sides -----------------------------------------------------------------------------

def exe_path(a):
    if a.exe: return a.exe
    linked = os.path.join(CFG.build, 'LINK', 'out', 'BUMPY.EXE')
    return linked if os.path.exists(linked) else CFG.exe_path


def node_env(dos):
    e = dict(os.environ)
    e['EXHUME_DOS'] = dos
    return e


def build_dos():
    """BLTVGA.EXE: TASM, TCC (large model), TLINK under emu2, in build/bltvga/dos"""
    out = os.path.join(OUTDIR, 'dos')
    exe = os.path.join(out, 'BLTVGA.EXE')
    srcs = [os.path.join(TOOLDIR, 'bltvga.c'), os.path.join(TOOLDIR, 'bltcall.asm')]
    if os.path.exists(exe) and os.path.getmtime(exe) >= max(map(os.path.getmtime, srcs)): return exe
    tc = os.path.expanduser(os.environ.get('EXHUME_TC', os.path.join(EXHUME, 'toolchain/borland-tc101/TC')))
    tasm = os.path.expanduser(os.environ.get('EXHUME_TASM', os.path.join(EXHUME, 'toolchain/borland-tc101/TASM')))
    if os.path.exists(out): shutil.rmtree(out)
    r = subprocess.run(['node', os.path.join(EXHUME, 'tools', 'dosrun.mjs'), out, '--stage', tc, '--stage',
                        os.path.join(tasm, 'TASM.EXE')] + sum((['-f', s] for s in srcs), []) +
                       ['-c', 'TASM /ml BLTCALL.ASM', '-c', 'TCC -ml -c -w- -IC:\\ BLTVGA.C',
                        '-c', 'TLINK C0L BLTVGA BLTCALL,BLTVGA,,CL', '-o', 'BLTVGA.EXE', '-t', '120'],
                       capture_output=True, text=True, env=node_env('emu2'))
    log = open(os.path.join(out, 'RUN.LOG'), errors='replace').read() if os.path.exists(os.path.join(out, 'RUN.LOG')) else ''
    if r.returncode or not os.path.exists(exe) or 'Error' in log.replace('Error messages:    None', ''):
        if os.path.exists(exe): os.remove(exe)
        sys.exit('bltvga.py: the DOS driver does not build:\n' + r.stdout[-2000:] + log[-3000:])
    return exe


def run_dos(cases, exe, tag='dosrun', timeout=3600):
    """the cases in DOSBox-X: (results, whole dumps)"""
    drv = build_dos()
    out = os.path.join(OUTDIR, tag)
    if os.path.exists(out): shutil.rmtree(out)
    os.makedirs(out)
    cf = os.path.join(out, 'CASES.BIN')
    open(cf, 'wb').write(cases)
    t = time.time()
    r = subprocess.run(['node', os.path.join(EXHUME, 'tools', 'dosrun.mjs'), out, '-f', drv, '-f', exe + '=BUMPY.EXE',
                        '-f', cf, '-c', 'BLTVGA BUMPY.EXE CASES.BIN OUT.BIN FULL.BIN', '-o', 'OUT.BIN', '-O', 'FULL.BIN',
                        '-t', str(timeout), '--retries', '1'], capture_output=True, text=True, env=node_env('dosbox-x'))
    res = os.path.join(out, 'OUT.BIN')
    if r.returncode or not os.path.exists(res):
        sys.exit('bltvga.py: the DOS run failed:\n' + r.stdout[-2000:] + r.stderr[-2000:])
    full = os.path.join(out, 'FULL.BIN')
    print(f'DOS (DOSBox-X): {(len(cases) - 8) // CASE_SIZE} cases in {time.time() - t:.0f} s')
    return open(res, 'rb').read(), open(full, 'rb').read() if os.path.exists(full) else b''


def compile_swap(cc, orig, patched, tag):
    """PATCHED compiled with the flags the port build gives ORIG: its object for the host's link"""
    obj = os.path.join(OUTDIR, 'swap', tag + '.o')
    os.makedirs(os.path.dirname(obj), exist_ok=True)
    opt = portbuild.OPT if any(orig.startswith(d) for d in portbuild.OPTIMISED) else []
    r = subprocess.run([cc] + opt + portbuild.PORT_FLAGS + portcheck.layout_flags(cc) + ['-c', '-o', obj, patched],
                       capture_output=True, text=True, cwd=root)
    if r.returncode: sys.exit(f'bltvga.py: {patched} does not compile:\n' + r.stderr[-3000:])
    return obj


def build_port(swaps):
    """porthost: tools/bltvga/porthost.c with the port's flags, linked with the port's objects but
    sys/main.c ([fuzz] main), as fuzzasm.py's build_host links its fuzzhost"""
    P = portcfg.port(CFG); F = portcfg.fuzz(CFG)
    out = portcfg.variant_out(CFG, '')
    if not os.path.exists(os.path.join(out, P.exe)) and not os.path.exists(os.path.join(out, P.exe) + '.exe'):
        sys.exit('bltvga.py: build the port first (tools/portbuild.py --config exhume.toml)')
    cc = portcheck.host_cc()
    objs = [os.path.join(out, sources.stem(p) + '.o') for p in portcfg.game_sources(CFG)]
    swapped = {}
    for i, s in enumerate(swaps):
        orig, patched = s.split('=', 1)
        orig = os.path.abspath(os.path.expanduser(orig))
        swapped[orig] = compile_swap(cc, orig, os.path.abspath(patched), f'swap{i}')
    used = set()
    for p in portbuild.port_sources():
        if p.endswith(os.sep + F.main.replace('/', os.sep)): continue
        if os.path.abspath(p) in swapped:
            objs.append(swapped[os.path.abspath(p)]); used.add(os.path.abspath(p)); continue
        objs.append(portbuild.port_object(out, p))
    for o in swapped:
        if o not in used: sys.exit(f'bltvga.py: --swap: {o} is not a port source')
    _, libs, extra = portbuild.sound_deps()
    objs += [os.path.join(out, 'deps', os.path.basename(p)[:-2] + '.o') for p in extra]
    host = os.path.join(OUTDIR, 'porthost' + ('-swap' if swaps else ''))
    os.makedirs(OUTDIR, exist_ok=True)
    src = os.path.join(TOOLDIR, 'porthost.c')
    r = subprocess.run([cc] + portbuild.PORT_FLAGS + [f'-DFUZZ_GLUE="{F.host_glue}"', '-c', '-o', host + '.o', src],
                       capture_output=True, text=True, cwd=root)
    if r.returncode: sys.exit('bltvga.py: porthost.c does not compile:\n' + r.stderr[-3000:])
    r = subprocess.run([cc, '-o', host, host + '.o'] + objs + portbuild.pkg_config('--libs') + libs,
                       capture_output=True, text=True, cwd=root)
    if r.returncode: sys.exit('bltvga.py: porthost does not link:\n' + r.stderr[-3000:])
    return host


def run_port(cases, exe, swaps):
    host = build_port(swaps)
    out = os.path.join(OUTDIR, 'port')
    os.makedirs(out, exist_ok=True)
    cf, of, ff = (os.path.join(out, n) for n in ('cases.bin', 'out.bin', 'full.bin'))
    open(cf, 'wb').write(cases)
    t = time.time()
    r = subprocess.run([host, exe, cf, of, ff], capture_output=True, text=True)
    if r.returncode: sys.exit('bltvga.py: porthost failed:\n' + r.stdout[-2000:] + r.stderr[-3000:])
    stops = [l for l in r.stderr.splitlines() if 'stopped' in l]
    print(f'port: {(len(cases) - 8) // CASE_SIZE} cases in {time.time() - t:.1f} s' + (f', {len(stops)} stopped' if stops else ''))
    for l in stops[:5]: print('  ' + l)
    return open(of, 'rb').read(), open(ff, 'rb').read()


# ---- the reference -----------------------------------------------------------------------------

def ref_name(seed):
    return os.path.join(root, 'tests', 'bltvga', f'ref-seed{seed}.bin.xz')


def write_ref(path, seed, per, cases, out, full, exe):
    head = dict(version=VERSION, seed=seed, per=per, cases=(len(cases) - 8) // CASE_SIZE,
                cases_sha1=hashlib.sha1(cases).hexdigest(), exe_sha1=hashlib.sha1(open(exe, 'rb').read()).hexdigest(),
                out_bytes=len(out), full_bytes=len(full),
                what='tools/bltvga.py: the DOS side (DOSBox-X) of the generated cases: results, then whole dumps')
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as g:
        g.write(lzma.compress(json.dumps(head).encode() + b'\n' + out + full, preset=9))
    print(f'reference written: {os.path.relpath(path, root)} ({os.path.getsize(path)} bytes)')


def read_ref(path):
    data = lzma.decompress(open(path, 'rb').read())
    nl = data.index(b'\n')
    head = json.loads(data[:nl])
    body = data[nl + 1:]
    return head, body[:head['out_bytes']], body[head['out_bytes']:head['out_bytes'] + head['full_bytes']]


# ---- the comparison ----------------------------------------------------------------------------

FIELDS = ([('AX', 2, 2), ('BX', 4, 2), ('CX', 6, 2), ('DX', 8, 2), ('SI', 10, 2), ('DI', 12, 2), ('BP', 14, 2),
           ('flags', 16, 2), ('seq index', 18, 1), ('GC index', 19, 1), ('map mask', 20, 1), ('memory mode', 21, 1)] +
          [(f'GC {i}', 22 + i, 1) for i in range(9)] +
          [(f'latch {p}', 32 + p, 1) for p in range(4)] +
          [('request', 36, 0x28), ('DGROUP 541D-5434', 76, 0x18)] +
          [(f'code {o:04X}', 100 + i, 1) for i, o in enumerate((0x0973, 0x0B81, 0x0B82, 0x0C63, 0x0F19, 0x11B8, 0x0A9C, 0x0A9D))] +
          [(f'plane {p} {k * 0x1000:04X}-{k * 0x1000 + 0xFFF:04X}', 108 + (p * 16 + k) * 4, 4) for p in range(4) for k in range(16)] +
          [(f'buffer {k * 0x1000:04X}-{k * 0x1000 + 0xFFF:04X}', 364 + k * 4, 4) for k in range(16)])


def same_segment(x, y, segs):
    """a register that holds a segment or the request's offset (DGROUP's, GFX's, the buffer's, the
    request's: DX:AX as the entry took it): the DOS side has the EXE, the buffer and the request where
    DOS gives it memory, the port at 0800h, E000h and F000:0100h; equal as their distance from the
    same base"""
    return any((x - d) & 0xFFFF == (y - p) & 0xFFFF for d, p in zip(*segs))


def diff_fields(a, b, segs):
    if set(b[2:]) == {0xFF}: return ['the port stopped']
    out = []
    for name, off, n in FIELDS:
        x, y = a[off:off + n], b[off:off + n]
        if x != y and n == 2 and off < 16 and same_segment(int.from_bytes(x, 'little'), int.from_bytes(y, 'little'), segs):
            continue
        if x != y:
            if n <= 2: out.append(f'{name}: DOS {int.from_bytes(x, "little"):#x} port {int.from_bytes(y, "little"):#x}')
            elif n == 4 and name.startswith(('plane', 'buffer')): out.append(f'{name} differs')
            else: out.append(f'{name}: DOS {x.hex()} port {y.hex()}')
    return out


def full_detail(dfull, pfull, didx, pidx):
    """the first differing bytes of each plane and the buffer, from whole dumps"""
    lines = []
    for part in range(5):
        a = dfull[(didx * 5 + part) * 0x10000:(didx * 5 + part + 1) * 0x10000]
        b = pfull[(pidx * 5 + part) * 0x10000:(pidx * 5 + part + 1) * 0x10000]
        diffs = [i for i in range(min(len(a), len(b))) if a[i] != b[i]]
        if diffs:
            i = diffs[0]
            lines.append(f'{"plane %d" % part if part < 4 else "buffer"}: {len(diffs)} bytes differ, first at '
                         f'{i:04X}: DOS {a[i:i + 8].hex()} port {b[i:i + 8].hex()}')
    return lines


def compare(dout, pout, meta, show, dfull=b'', pfull=b''):
    n = len(meta)
    stats, bad = {}, []
    segs = (struct.unpack_from('<4H', dout, 4), struct.unpack_from('<4H', pout, 4))
    for i in range(n):
        a = dout[OUT_HDR + i * RES_SIZE:OUT_HDR + (i + 1) * RES_SIZE]
        b = pout[OUT_HDR + i * RES_SIZE:OUT_HDR + (i + 1) * RES_SIZE]
        m = meta[i]
        key = (BLITTERS[m['blt']], 'retn (mode)' if m['op'].startswith('mode') else m['op'])
        s = stats.setdefault(key, [0, 0])
        s[0] += 1
        d = diff_fields(a, b, segs) if a[2:] != b[2:] else []
        if d:
            s[1] += 1
            bad.append((i, d))
    print('blitter  op           cases  differ')
    for blt in BLITTERS:
        tot = [0, 0]
        for (b_, op), (c, d) in sorted(stats.items()):
            if b_ != blt: continue
            print(f'  {blt}     {op:<12} {c:5}  {d:6}')
            tot[0] += c; tot[1] += d
        print(f'  {blt}     {"(all)":<12} {tot[0]:5}  {tot[1]:6}')
    print(f'all: {n} cases, {len(bad)} differ')
    fidx = {i: k for k, i in enumerate(range(n - 4, n))}
    for i, d in bad[:show]:
        print(f'case {i}: {meta[i]["desc"]}')
        for l in d[:12]: print('    ' + l)
        if len(d) > 12: print(f'    ... {len(d) - 12} more fields')
        if i in fidx and dfull and pfull:
            for l in full_detail(dfull, pfull, fidx[i], fidx[i]): print('    ' + l)
    return len(bad)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--seed', type=int, default=1)
    ap.add_argument('--per', type=int, default=200, help='cases per blitter (default 200)')
    ap.add_argument('--dos', action='store_true', help='run the DOS side now (DOSBox-X) instead of the reference')
    ap.add_argument('--write-ref', action='store_true', help='with --dos: record the DOS results as the reference')
    ap.add_argument('--ref', help='the reference file (default tests/bltvga/ref-seed<N>.bin.xz)')
    ap.add_argument('--swap', action='append', default=[], metavar='SOURCE=PATCHED',
                    help='link the host with PATCHED compiled in place of the port source SOURCE')
    ap.add_argument('--show', type=int, default=6, help='differing cases shown in detail')
    ap.add_argument('--exe', help='BUMPY.EXE (default build/LINK/out/BUMPY.EXE, else [binary] exe)')
    ap.add_argument('--dos-only', action='store_true', help='with --dos: no port side')
    ap.add_argument('--list', action='store_true', help='print the cases and stop')
    a = ap.parse_args(ARGV)
    exe = exe_path(a)
    cases, meta = gen_cases(a.seed, a.per)
    if a.list:
        for i, m in enumerate(meta): print(i, m['desc'])
        return 0
    print(f'seed {a.seed}: {len(meta)} cases ({a.per} per blitter and 4 recorded whole); EXE {exe} '
          f'(sha1 {hashlib.sha1(open(exe, "rb").read()).hexdigest()[:12]})')
    ref = a.ref or ref_name(a.seed)
    if a.dos:
        dout, dfull = run_dos(cases, exe)
        if a.write_ref: write_ref(ref, a.seed, a.per, cases, dout, dfull, exe)
        if a.dos_only: return 0
    else:
        if not os.path.exists(ref):
            sys.exit(f'bltvga.py: no reference {os.path.relpath(ref, root)}: run with --dos --write-ref (DOSBox-X)')
        head, dout, dfull = read_ref(ref)
        if head['cases_sha1'] != hashlib.sha1(cases).hexdigest():
            sys.exit(f'bltvga.py: {os.path.relpath(ref, root)} was recorded from other cases (seed {head["seed"]}, '
                     f'{head["per"]} per blitter, version {head["version"]}): pass --per {head["per"]}, or record it again with --dos --write-ref')
        print(f'reference: {os.path.relpath(ref, root)} (DOSBox-X, {head["cases"]} cases)')
    pout, pfull = run_port(cases, exe, a.swap)
    return 1 if compare(dout, pout, meta, a.show, dfull, pfull) else 0


if __name__ == '__main__':
    sys.exit(main())
