# GFXBLTMM (src/port/sys/bltmm.c): the memory-to-memory blitter, segment 0AB9h 07F0h-0A9Eh.
# Run in fuzz_targets.py's namespace (T, base_regs, setw, SCRATCH, STACK, DGROUP, GFX, LOAD, _GFXSEG,
# VIDEO_MODE, _SCREEN_PAGES, struct ...).
#
# Memory: the whole scratch segment random bytes (the images, the request block at SCRATCH:0100h), and
# the stack segment's below F000:F000h. An image is four planes one after the other, each stride x
# rows bytes. Every address a case can reach is kept in E000:0000 to F000:EFFFh (_bltmm_walk_ok runs
# the blit's address walk); before, inside E000:0000-FFFFh only, and a walk that wraps its
# 64 KB segment (the planes of ops 3-6, which are not normalised, a row past FFFFh) with segment E000h
# only, as the fuzz host's two segments were two arrays (an earlier pass made them one block). No word is
# read or written at a segment's offset FFFFh (an odd pointer that wraps faults on the CPU).
# _video_mode: the far entry runs as farmodeN (the port's C object) with N in DGROUP:541Dh on the DOS
# side too; modes 0, 3, 4, 5 go to a bare retn. The near targets get DS = DGROUP and the request (the
# planar routine) or the pointers, plane sizes and _blt_* variables as _blt_mm_planar leaves them.
#
# Compared: every register, the flags (CF ZF SF OF DF), the scratch and stack segments, the stack below
# SP (no pushf in this module; HUGEPTR's words too, when its C began to push them), DGROUP's own bytes (the _blt_* variables _blt_setup writes, the kinds) and the code
# block 0AB9h, where ops 3, 4, 5 write the opcode byte of the patched `and es:[di],ax` (0973h) and op 6
# the cs: word mm_msk_dst_stride (0A9Ch); each case starts with the opcode byte as an earlier blit may
# have left it (21h, 09h or 31h). The code block is compared only when the fuzz host has it as a region
# (CODE_GFX in the host glue's fuzz_regions): fuzzhost-bumpy.c as of an earlier pass's start has not (0AB9h's
# addresses fall in its _TEXT region, CODE_TEXT), so there it is ignored (_bltmm_gfx_cmp).
#
# Not fuzzed: video modes past 5 and ops 8, 9, 13 up (the tables read past their end: ops 8 and 9 reach
# _blt_mm_planar again with the destination as the request block; op 13 up and mode 6 up read the next
# module's table, GFXBLTMP's handlers). Ops 7, 10, 11, 12 (bare retn bytes through the mode table) are,
# and op words with bit 15 set (the table index shifted out: op 8003h is op 3).
_bltmm_fz = __import__('fuzzasm')
_bltmm_glue = __import__('portcfg').fuzz(_bltmm_fz.CFG).host_glue
_bltmm_gfx_cmp = 'CODE_GFX' in open(_bltmm_glue).read() if _bltmm_glue else False
_bltmm_ign = [] if _bltmm_gfx_cmp else list(_GFXSEG)

_BLTMM_REQ = 0x0100
_BLTMM_PATCH = 0x0973          # the patched instruction's opcode byte (mm_logic_patch + 1)
_BLTMM_MSK_STRIDE = 0x0A9C     # cs: mm_msk_dst_stride
_BLTMM_VARS = 0x541F           # _blt_src_kind .. _blt_h
_BLTMM_PAGE_SEGS = (SCRATCH, SCRATCH + 0x0400)   # _screen_pages for the planar target (offsets 0)
_BLTMM_REGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
_BLTMM_FLAGS = ALLFLAGS


def _bltmm_scratch(rng):
    return (SCRATCH * 16, rng.randbytes(0x10000))


# The fuzz host's scratch and stack segments are one block, as linear memory is, so a
# walk may run on from the scratch segment into the stack segment, and wrap its 64 KB from any segment
# in E000h-EF00h; it stays below F000:F000h (_BLTMM_TOP), clear of the case's own stack (SP F000:FE00h)
_BLTMM_TOP = STACK * 16 + 0xF000


def _bltmm_stackseg(rng):
    """the stack segment's bytes below _BLTMM_TOP, random, which a walk past E000:FFFFh reads"""
    return (STACK * 16, rng.randbytes(0xF000))


def _bltmm_patch_byte(rng):
    """the patched opcode byte as an earlier blit left it (21h as linked)"""
    return ((GFX + LOAD) * 16 + _BLTMM_PATCH, bytes((rng.choice((0x21, 0x09, 0x31)),)))


def _bltmm_walk_ok(seg, off, plane, stride, w, h, norm, loop):
    """the addresses one image's walk reaches, as the handlers step: four planes (each `plane` on,
    normalised again if `norm`: op 0), _blt_h & 0FFh rows, a first row of _blt_w / 2 words, the later
    ones of (_blt_w & 0FFh) / 2 (0 words: none for `rep movsw`, 65536 for `loop`), each row's start
    moving by its bytes - (_blt_w & 0FFh) + stride. True if all lie in E000:0000 to F000:EFFFh (_BLTMM_TOP) with no word
    at a segment's FFFFh."""
    rows = h & 0xFF
    if loop and w == 0:
        return True                                  # jcxz: nothing
    dh = w & 0xFF
    for p in range(4):
        if p:
            off = (off + plane) & 0xFFFF
            if norm:
                seg, off = (seg + (off >> 4)) & 0xFFFF, off & 15
        s = off
        cx = w
        for r in range(rows):
            n = (cx >> 1) * 2
            if n == 0 and loop: n = 0x20000
            if n:
                if s + n > 0x10000:                  # wraps in its segment: all 64 KB of it in reach
                    if s & 1 or not (SCRATCH <= seg and seg * 16 + 0x10000 <= _BLTMM_TOP):
                        return False
                elif not (SCRATCH <= seg and seg * 16 + s + n <= _BLTMM_TOP):
                    return False
            s = (s + n - dh + stride) & 0xFFFF
            cx = dh
    return True


def _bltmm_handler_ok(op, ds, si, es, di, bp, bx, sst, dst, w, h):
    """op 0 (normalised planes), 6 (masked) or 3-5: both walks in the scratch segment; None: an op
    not fuzzed"""
    if op is None:
        return False
    if op == 0:
        return (_bltmm_walk_ok(ds, si, bp, sst, w, h, True, False) and
                _bltmm_walk_ok(es, di, bx, dst, w, h, True, False))
    if op in (3, 4, 5, 6):
        return (_bltmm_walk_ok(ds, si, bp, sst, w, h, False, True) and
                _bltmm_walk_ok(es, di, bx, dst, w, h, False, True))
    return True


def _bltmm_eff_op(op):
    """the handler index _blt_mm_planar takes from the op word as _blt_setup leaves it (flag 200h and
    400h cleared, flag 100h: `and 0FEh`, the high byte and bit 0), bit 15 shifted out by `shl bx,1`;
    None for the indexes not fuzzed (8, 9: _blt_mm_planar again; 13 up: past the mode table)"""
    if op & 0x200: op &= ~0x200
    if op & 0x400: op &= ~0x400
    if op & 0x100: op &= 0xFE
    op &= 0x7FFF
    return None if op in (8, 9) or op > 12 else op


def _bltmm_norm(seg, off):
    return (seg + (off >> 4)) & 0xFFFF, off & 15


def _bltmm_request(rng, k, kinds=(0, 0)):
    """a request block whose blit stays in the scratch segment (as _blt_setup and _blt_set_ptrs
    convert it: x in 2-byte units, y and heights in 8-line rows, flag 200h/400h the source/destination
    x one byte on, 100h the skip word added to the source y)"""
    for _ in range(10000):
        op = rng.choice((0, 0, 1, 2, 3, 4, 5, 6, 6, 3, 4, 5, rng.choice((7, 10, 11, 12)), k % 7))
        if rng.random() < 0.05: op |= 0x8000          # the table index shifted out: the same handler
        edge = rng.random() < 0.3
        dim = lambda: ((rng.choice((1, 2, 24, 32, 64, rng.randrange(1, 65))), rng.choice((1, 4, 32, 33, rng.randrange(1, 40))))
                       if edge else (rng.randrange(1, 9), rng.randrange(1, 5)))
        (sw, sh), (dw, dh) = dim(), dim()
        w = rng.randrange(0, min(sw, dw) + 1) if rng.random() < 0.85 else rng.choice(
            (0, 0x80, 0x81, 0x7FFF, 0x8000, 0xFFFF, rng.getrandbits(16)))
        h = rng.randrange(0, min(sh, dh) + 1) if rng.random() < 0.85 else rng.choice(
            (0, 32, 33, 64, rng.getrandbits(16)))
        sx = rng.randrange(0, sw - min(w, sw) + 1); sy = rng.randrange(0, sh - min(h, sh) + 1)
        dx = rng.randrange(0, dw - min(w, dw) + 1); dy = rng.randrange(0, dh - min(h, dh) + 1)
        flags, skip = 0, 0
        if rng.random() < 0.3:
            flags |= 0x100; skip = rng.choice((0, 1, 7, rng.randrange(0, 8), rng.getrandbits(16)))
        if rng.random() < 0.2: flags |= 0x200
        if rng.random() < 0.2: flags |= 0x400
        # the pointers: low in the scratch segment, at its very start (a walk that wraps), or an
        # offset near FFFFh (the addition in _blt_set_ptrs wraps in the segment, then it is normalised)
        soff = rng.choice((0x1000, 0, rng.randrange(0, 0x4000), rng.randrange(0xFF00, 0x10000)))
        doff = rng.choice((0x6000, 0, rng.randrange(0, 0x8000), rng.randrange(0xFF00, 0x10000)))
        # what _blt_setup makes of it
        sst = sw * 2 & 0xFFFF; dst = dw * 2 & 0xFFFF
        bw = w * 2 & 0xFFFF; bh = h * 8 & 0xFFFF
        sxb = (sx * 2 + (1 if flags & 0x200 else 0)) & 0xFFFF
        dxb = (dx * 2 + (1 if flags & 0x400 else 0)) & 0xFFFF
        syl = (sy * 8 + (skip if flags & 0x100 else 0)) & 0xFFFF
        if kinds[0] == 1:
            sst, splane_h = 40, 200
        else:
            splane_h = sh * 8 & 0xFFFF
        if kinds[1] == 1:
            dst, dplane_h = 40, 200
        else:
            dplane_h = dh * 8 & 0xFFFF
        bp = sst * splane_h & 0xFFFF; bx = dst * dplane_h & 0xFFFF
        page_s, page_d = rng.randrange(0, 2), rng.randrange(0, 2)
        si = (syl * sst + sxb) & 0xFFFF
        di = (dy * 8 * dst + dxb) & 0xFFFF
        if kinds[0] == 1:
            ds, si = _bltmm_norm(_BLTMM_PAGE_SEGS[page_s], si)
        else:
            ds, si = _bltmm_norm(SCRATCH, (si + soff) & 0xFFFF)
        if kinds[1] == 1:
            es = _BLTMM_PAGE_SEGS[page_d]
        else:
            es, di = _bltmm_norm(SCRATCH, (di + doff) & 0xFFFF)
        if _bltmm_handler_ok(_bltmm_eff_op(op | flags), ds, si, es, di, bp, bx, sst, dst, bw, bh):
            break
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', page_s, soff, SCRATCH, sx, sy, sw, sh,
                      page_d, doff, SCRATCH, dx, dy, dw, dh, op | flags, w, h,
                      *rng.randbytes(4), skip)
    return req


def _bltmm_far_gen(mode):
    def g(rng, k):
        r = base_regs(rng)
        setw(r, 'dx', SCRATCH); setw(r, 'ax', _BLTMM_REQ)
        return r, [_bltmm_scratch(rng), _bltmm_stackseg(rng), (SCRATCH * 16 + _BLTMM_REQ, _bltmm_request(rng, k)),
                   (DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode)), _bltmm_patch_byte(rng)]
    return g


def g_bltmm_planar(rng, k):
    """_blt_mm_planar entered as the far entry calls it: ES:DI = the request, DS = DGROUP; the kinds
    0 (memory) as the far entry sets them, or 1 (a page: _screen_pages at the scratch segment, page
    offsets 0) for either side"""
    r = base_regs(rng)
    kinds = (0, 0) if rng.random() < 0.6 else (rng.randrange(0, 2), rng.randrange(0, 2))
    req = _bltmm_request(rng, k, kinds)
    r['ds'] = DGROUP; r['es'] = SCRATCH; setw(r, 'di', _BLTMM_REQ)
    pages = struct.pack('<HHHH', 0, _BLTMM_PAGE_SEGS[0], 0, _BLTMM_PAGE_SEGS[1])
    return r, [_bltmm_scratch(rng), _bltmm_stackseg(rng), (SCRATCH * 16 + _BLTMM_REQ, req), (DGROUP * 16 + _BLTMM_VARS, bytes(kinds)),
               (DGROUP * 16 + _SCREEN_PAGES, pages), _bltmm_patch_byte(rng)]


def _bltmm_handler_gen(op):
    """an op handler entered as _blt_mm_planar calls it: DS:SI = source, ES:DI = destination, BP and BX
    the plane sizes, the _blt_* strides, width and height at random (edge values: a width whose low
    byte is 0 or 1, past 255; heights past 255 rows), DF set or clear; op None: _blt_mm_copy_plane,
    one plane"""
    def g(rng, k):
        r = base_regs(rng)
        ev = lambda v: v & 0xFFFE
        for _ in range(10000):
            seg = lambda: SCRATCH if rng.random() < 0.6 else SCRATCH + rng.randrange(0, 0x800)
            ds, es = seg(), seg()
            si = ev(rng.choice((0, 0x1000, 0xFFFE, 0xFFF0, rng.randrange(0, 0x4000), rng.getrandbits(16))))
            di = ev(rng.choice((0, 0x8000, 0xFFFE, 0xFFF0, rng.randrange(0, 0x4000), rng.getrandbits(16))))
            if rng.random() < 0.1: si |= 1; di |= rng.getrandbits(1)
            pl = lambda: ev(rng.choice((0, 2, 0x100, 0x800, rng.randrange(0, 0x3000), 0x5800, 0xFFFE, rng.getrandbits(16))))
            bp, bx = pl(), pl()
            st = lambda: rng.choice((2, 40, 0, rng.randrange(0, 0x40) * 2, rng.randrange(0, 0x100) * 2, 0xFFFE,
                                     rng.getrandbits(16), rng.randrange(0, 0x40)))
            sst, dst = st(), st()
            w = rng.choice((0, 1, 2, 3, 0x100, 0x101, 0x102, 0x1FE, rng.randrange(0, 0x40) * 2,
                            rng.randrange(0, 0x80), rng.getrandbits(16) & 0xFFFE, rng.getrandbits(16)))
            h = rng.choice((0, 1, 8, 0x100, 0x108, rng.randrange(0, 0x40), rng.getrandbits(16)))
            if w > 0x80 and h & 0xFF > 3:
                h = rng.choice((0, 1, 2, 3, 0x100, 0x101))      # long rows: few of them
            if op is None:                                      # one plane: no plane steps
                ok = (_bltmm_walk_ok(ds, si, 0, sst, w, h, False, False) and
                      _bltmm_walk_ok(es, di, 0, dst, w, h, False, False))
            else:
                ok = _bltmm_handler_ok(op, ds, si, es, di, bp, bx, sst, dst, w, h)
            if ok:
                break
        if rng.random() < 0.3:
            r['flags'] |= 0x400                         # DF set: the copy clears it; the others use no string op
            if op is None:
                # _blt_mm_copy_plane alone: rep movsw downwards, the walk the other way: kept to the
                # segment E000h, every offset even (pointers, strides, width: no word at FFFFh)
                ds = es = SCRATCH; si &= ~1; di &= ~1; sst &= ~1; dst &= ~1; w &= ~1
        r['ds'], r['es'] = ds, es
        setw(r, 'si', si); setw(r, 'di', di); setw(r, 'bp', bp); setw(r, 'bx', bx)
        return r, [_bltmm_scratch(rng), _bltmm_stackseg(rng), (DGROUP * 16 + 0x5429, struct.pack('<HH', dst, sst)),
                   (DGROUP * 16 + 0x5431, struct.pack('<HH', w, h)), _bltmm_patch_byte(rng),
                   ((GFX + LOAD) * 16 + _BLTMM_MSK_STRIDE, rng.randbytes(2))]
    return g


def g_bltmm_retn(rng, k):
    r = base_regs(rng)
    return r, [_bltmm_patch_byte(rng)]


def _bltmm_stack(lo, hi):
    """the stack bytes [FF00h - lo, FF00h - hi) (SP as the case starts, before the harness's call):
    where HUGEPTR's _farptr_norm_far pushes its five registers, which its C leaves out (sys/hugeptr.c);
    found by tracing the original (each call's window, the part no later push of this module covers).
    None: sys/hugeptr.c now pushes them as the original does, and they are compared"""
    return []


_BLTMM_ALL = dict(regs=_BLTMM_REGS, flags=_BLTMM_FLAGS, stack=True, ignore=_bltmm_ign)
_BLTMM_FAR = dict(_BLTMM_ALL, ignore=_bltmm_ign + _bltmm_stack(0x2E, 0x1E))
_BLTMM_PLANAR = dict(_BLTMM_ALL, ignore=_bltmm_ign + _bltmm_stack(0x20, 0x10))
_BLTMM_COPY = dict(_BLTMM_ALL, ignore=_bltmm_ign + _bltmm_stack(0x1A, 0x0E))

TARGETS += [
    T('bltmm_far_m%d' % m, GFX, 0x0A73, 'far', _bltmm_far_gen(m), port='farmode%d' % m, **_BLTMM_FAR,
      what='_blit_mem_to_mem_far, mode %d: ops 0-7, 10-12 (and with bit 15), the skip and x-byte flags, '
           'edge sizes and pointers' % m) for m in (1, 2)
] + [T('bltmm_far_m%d' % m, GFX, 0x0A73, 'far', _bltmm_far_gen(m), port='farmode%d' % m, **_BLTMM_ALL,
       what='_blit_mem_to_mem_far, mode %d: the bare retn' % m) for m in (0, 3, 4, 5)] + [
    T('bltmm_planar', GFX, 0x07F0, 'near', g_bltmm_planar, **_BLTMM_PLANAR,
      what='_blt_mm_planar: the request converted, the plane sizes, the op handler (kinds 0 and 1)'),
    T('bltmm_copy', GFX, 0x0823, 'near', _bltmm_handler_gen(0), **_BLTMM_COPY,
      what='_blt_mm_copy (op 0): four planes, the pointers normalised between them'),
    T('bltmm_copy_plane', GFX, 0x0858, 'near', _bltmm_handler_gen(None), **_BLTMM_ALL,
      what='_blt_mm_copy_plane: the rows of one plane, the strides, rows past 255, widths past 255'),
    T('bltmm_masked', GFX, 0x0892, 'near', _bltmm_handler_gen(6), **_BLTMM_ALL,
      what='_blt_mm_masked (op 6): the mask of the four planes, the cs: stride'),
    T('bltmm_and', GFX, 0x091F, 'near', _bltmm_handler_gen(4), **_BLTMM_ALL,
      what='_blt_mm_and (op 4): the patch 21h, the plane and row loops'),
    T('bltmm_or', GFX, 0x0927, 'near', _bltmm_handler_gen(3), **_BLTMM_ALL,
      what='_blt_mm_or (op 3): the patch 09h'),
    T('bltmm_xor', GFX, 0x092F, 'near', _bltmm_handler_gen(5), **_BLTMM_ALL,
      what='_blt_mm_xor (op 5): the patch 31h'),
] + [T('bltmm_retn_%04x' % o, GFX, o, 'near', g_bltmm_retn, **_BLTMM_ALL,
       what='a bare retn a table points at') for o in (0x091E, 0x0990, 0x0991, 0x0997, 0x0998, 0x0999)]
