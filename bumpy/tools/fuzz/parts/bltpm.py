# GFXBLTPM (src/port/sys/bltpm.c): the page-to-memory blitter, segment 0AB9h 0DB0h-1057h.
# Run in fuzz_targets.py's namespace (T, base_regs, setw, SCRATCH, STACK, DGROUP, GFX, LOAD, _GFXSEG,
# VIDEO_MODE, _SCREEN_PAGES, ALLFLAGS, struct ...).
#
# The screen pages are scratch memory: _screen_pages (DGROUP:5415h, DGROUP's own bytes) points pages
# 0 and 1 into the scratch segment (random offsets), so both sides read the "page" as plain memory:
# the four planes' reads, which on the hardware come through the read map select (and op 6's mask
# through read mode 1's colour compare), read the same bytes here. What the graphics controller
# makes of them on a real EGA/VGA (planes, latches, the colour compare) is left to the sessions; the
# port writes to it (3CEh/3CFh, the eight register words of _vga_regs_load) are compared write for
# write (ports=True). No IN is executed. Op 6 writes 12 port bytes a word: its cases keep under the
# fuzz host's log of 1,048,576 writes (one row of 65536 words, not two).
#
# Memory: the whole scratch segment random bytes (the page, the image, the request at SCRATCH:0100h).
# Every address a case can reach stays in E000:0000 to F000:EFFFh (_bltpm_walk_ok runs the walk: the
# page rows 40 bytes apart, the image's planes BP apart, normalised between planes by op 0 only), the
# stack segment's part random too; a walk may wrap its 64 KB from any segment up to EF00h, with no word
# at offset FFFFh (before, E000:0000-FFFFh and segment E000h only for a wrap).
# _video_mode: farmodeN as in bltmm.py; modes 0, 3, 4, 5 go to a bare retn. A page number above 1
# (signed: jg) does nothing; page -1 reads _screen_pages[-1] (DGROUP:5411h), set to a scratch page
# too. The near targets get DS = DGROUP and the request (the planar routine) or the pointers, the plane
# size and the _blt_* variables as _blt_pm_planar leaves them.
#
# Compared: every register, the flags (CF ZF SF OF DF), the port writes, the scratch and stack
# segments, the stack below SP (no pushf in this module; HUGEPTR's words too, when its
# C began to push them), DGROUP's own bytes (the _blt_* variables, the kinds).
# The code block 0AB9h, where ops 3, 4, 5 write the opcode byte of the patched `and es:[di],ax`
# (0F19h), is compared only when the fuzz host has CODE_GFX as a region (as of an earlier pass it has not:
# 0AB9h's addresses fall in its _TEXT region, so they are ignored); each case starts with the opcode
# byte as an earlier blit may have left it (21h, 09h or 31h).
#
# Not fuzzed: video modes past 5 and op indexes 8, 9 (_blt_pm_planar again, with the destination as
# the request) and 13 up (the table runs into _blt_pm_vga_regs: offsets 0000h, 0001h ... in GFXRECT).
# Ops 7, 10, 11, 12 (bare retn bytes through the mode table) are, and op words with bit 15 set.
_bltpm_fz = __import__('fuzzasm')
_bltpm_glue = __import__('portcfg').fuzz(_bltpm_fz.CFG).host_glue
_bltpm_gfx_cmp = 'CODE_GFX' in open(_bltpm_glue).read() if _bltpm_glue else False
_bltpm_ign = [] if _bltpm_gfx_cmp else list(_GFXSEG)

_BLTPM_REQ = 0x0100
_BLTPM_PATCH = 0x0F19          # the patched instruction's opcode byte (pm_logic_patch + 1)
_BLTPM_VARS = 0x541F           # _blt_src_kind, _blt_dst_kind
_BLTPM_PAGE_M1 = 0x5411        # _screen_pages[-1]
_BLTPM_REGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
_BLTPM_ROW = 40                # PAGE_ROW_BYTES


def _bltpm_scratch(rng):
    return (SCRATCH * 16, rng.randbytes(0x10000))


# The fuzz host's scratch and stack segments are one block, as linear memory is, so a
# walk may run on from the scratch segment into the stack segment, and wrap its 64 KB from any segment
# in E000h-EF00h; it stays below F000:F000h (_BLTPM_TOP), clear of the case's own stack (SP F000:FE00h)
_BLTPM_TOP = STACK * 16 + 0xF000


def _bltpm_stackseg(rng):
    """the stack segment's bytes below _BLTPM_TOP, random, which a walk past E000:FFFFh reads"""
    return (STACK * 16, rng.randbytes(0xF000))


def _bltpm_patch_byte(rng):
    """the patched opcode byte as an earlier blit left it (21h as linked)"""
    return ((GFX + LOAD) * 16 + _BLTPM_PATCH, bytes((rng.choice((0x21, 0x09, 0x31)),)))


def _bltpm_norm(seg, off):
    return (seg + (off >> 4)) & 0xFFFF, off & 15


def _bltpm_walk_ok(seg, off, plane, stride, w, h, norm, loop):
    """the addresses one side's walk reaches: four planes (each `plane` on, normalised again if
    `norm`; plane 0 for the page, read again for each plane), _blt_h & 0FFh rows, a first row of
    _blt_w / 2 words, the later ones of (_blt_w & 0FFh) / 2 (0 words: none for `rep movsw`, 65536
    for `loop`), each row's start moving by its bytes - (_blt_w & 0FFh) + stride. True if all lie
    in E000:0000 to F000:EFFFh (_BLTPM_TOP) with no word at a segment's FFFFh."""
    rows = h & 0xFF
    if loop and w == 0:
        return True                                  # jcxz: nothing
    dh = w & 0xFF
    for p in range(4):
        if p:
            off = (off + plane) & 0xFFFF
            if norm:
                seg, off = _bltpm_norm(seg, off)
        s = off
        cx = w
        for r in range(rows):
            n = (cx >> 1) * 2
            if n == 0 and loop: n = 0x20000
            if n:
                if s + n > 0x10000:                  # wraps in its segment: all 64 KB of it in reach
                    if s & 1 or not (SCRATCH <= seg and seg * 16 + 0x10000 <= _BLTPM_TOP):
                        return False
                elif not (SCRATCH <= seg and seg * 16 + s + n <= _BLTPM_TOP):
                    return False
            s = (s + n - dh + stride) & 0xFFFF
            cx = dh
    return True


def _bltpm_handler_ok(op, ds, si, es, di, bp, dst, w, h):
    """op 0 (the destination normalised between planes), 3-6: both walks in the scratch segment;
    None: an op not fuzzed"""
    if op is None:
        return False
    if op == 6 and w and h & 0xFF:
        # 12 port write bytes a word: the fuzz host logs 1,048,576 (a row of 65536 words is 786,432)
        first, later = (w >> 1) or 0x10000, ((w & 0xFF) >> 1) or 0x10000
        if (first + ((h & 0xFF) - 1) * later) * 12 > 1000000:
            return False
    if op in (0, 3, 4, 5, 6):
        loop = op != 0
        return (_bltpm_walk_ok(ds, si, 0, _BLTPM_ROW, w, h, False, loop) and
                _bltpm_walk_ok(es, di, bp, dst, w, h, op == 0, loop))
    return True


def _bltpm_eff_op(op):
    """the handler index _blt_pm_planar takes from the op word as _blt_setup leaves it (flags 200h
    and 400h cleared, flag 100h: `and 0FEh`), bit 15 shifted out; None for 8, 9 and 13 up"""
    if op & 0x200: op &= ~0x200
    if op & 0x400: op &= ~0x400
    if op & 0x100: op &= 0xFE
    op &= 0x7FFF
    return None if op in (8, 9) or op > 12 else op


def _bltpm_pages(rng):
    """_screen_pages[0], [1] and [-1]: far pointers into the scratch segment"""
    p = [(rng.choice((0, 0, rng.randrange(0, 0x100), rng.randrange(0, 0x10000))),
          rng.choice((SCRATCH, SCRATCH + rng.randrange(0, 0x800)))) for _ in range(3)]
    return p


def _bltpm_request(rng, k, kinds=(1, 0)):
    """a request block whose blit stays in the scratch segment, and the pages: (request, pages).
    x in 2-byte units, y and heights in 8-line rows; flag 200h/400h the source/destination x one
    byte on, 100h the skip word added to the source y"""
    for _ in range(10000):
        pages = _bltpm_pages(rng)
        op = rng.choice((0, 0, 1, 2, 3, 4, 5, 6, 6, 3, 4, 5, rng.choice((7, 10, 11, 12)), k % 7))
        if rng.random() < 0.05: op |= 0x8000
        edge = rng.random() < 0.3
        dim = lambda: ((rng.choice((1, 2, 24, 32, 64, rng.randrange(1, 65))), rng.choice((1, 4, 32, 33, rng.randrange(1, 40))))
                       if edge else (rng.randrange(1, 9), rng.randrange(1, 5)))
        (sw, sh), (dw, dh) = (20, 25), dim()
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
        page = rng.choice((0, 1, 0, 1, 0xFFFF))
        soff = rng.choice((0x1000, 0, rng.randrange(0, 0x4000), rng.randrange(0xFF00, 0x10000)))
        doff = rng.choice((0x6000, 0, rng.randrange(0, 0x8000), rng.randrange(0xFF00, 0x10000)))
        # what _blt_setup and _blt_set_ptrs make of it
        sst = 40 if kinds[0] == 1 else sw * 2 & 0xFFFF
        dst = 40 if kinds[1] == 1 else dw * 2 & 0xFFFF
        dplane_h = 200 if kinds[1] == 1 else dh * 8 & 0xFFFF
        bw = w * 2 & 0xFFFF; bh = h * 8 & 0xFFFF
        sxb = (sx * 2 + (1 if flags & 0x200 else 0)) & 0xFFFF
        dxb = (dx * 2 + (1 if flags & 0x400 else 0)) & 0xFFFF
        syl = (sy * 8 + (skip if flags & 0x100 else 0)) & 0xFFFF
        bp = dst * dplane_h & 0xFFFF
        si = (syl * sst + sxb) & 0xFFFF
        di = (dy * 8 * dst + dxb) & 0xFFFF
        if kinds[0] == 1:
            poff, pseg = pages[2 if page == 0xFFFF else page]
            ds, si = _bltpm_norm(pseg, (si + poff) & 0xFFFF)
        else:
            ds, si = _bltpm_norm(SCRATCH, (si + soff) & 0xFFFF)
        dpage = rng.randrange(0, 2)
        if kinds[1] == 1:
            poff, es = pages[dpage]
            di = (di + poff) & 0xFFFF       # a page destination: the page's segment, not normalised
        else:
            es, di = _bltpm_norm(SCRATCH, (di + doff) & 0xFFFF)
        if _bltpm_handler_ok(_bltpm_eff_op(op | flags), ds, si, es, di, bp, dst, bw, bh):
            break
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', page, soff, SCRATCH, sx, sy, sw, sh,
                      dpage, doff, SCRATCH, dx, dy, dw, dh, op | flags, w, h,
                      *rng.randbytes(4), skip)
    return req, pages


def _bltpm_pages_mem(pages):
    (o0, s0), (o1, s1), (om, sm) = pages
    return [(DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', o0, s0, o1, s1)),
            (DGROUP * 16 + _BLTPM_PAGE_M1, struct.pack('<HH', om, sm))]


def _bltpm_far_gen(mode):
    def g(rng, k):
        r = base_regs(rng)
        setw(r, 'dx', SCRATCH); setw(r, 'ax', _BLTPM_REQ)
        req, pages = _bltpm_request(rng, k)
        if rng.random() < 0.08:                      # a page above 1: nothing
            req = struct.pack('<H', rng.choice((2, 3, 0x7FFF, rng.randrange(2, 0x8000)))) + req[2:]
        return r, [_bltpm_scratch(rng), _bltpm_stackseg(rng), (SCRATCH * 16 + _BLTPM_REQ, req),
                   (DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode)), _bltpm_patch_byte(rng)] + _bltpm_pages_mem(pages)
    return g


def g_bltpm_planar(rng, k):
    """_blt_pm_planar entered as the far entry calls it: ES:DI = the request, DS = DGROUP; the kinds
    1, 0 (page to memory) as the far entry sets them, or either side 0 or 1"""
    r = base_regs(rng)
    kinds = (1, 0) if rng.random() < 0.6 else (rng.randrange(0, 2), rng.randrange(0, 2))
    req, pages = _bltpm_request(rng, k, kinds)
    r['ds'] = DGROUP; r['es'] = SCRATCH; setw(r, 'di', _BLTPM_REQ)
    return r, [_bltpm_scratch(rng), _bltpm_stackseg(rng), (SCRATCH * 16 + _BLTPM_REQ, req), (DGROUP * 16 + _BLTPM_VARS, bytes(kinds)),
               _bltpm_patch_byte(rng)] + _bltpm_pages_mem(pages)


def _bltpm_handler_gen(op):
    """an op handler entered as _blt_pm_planar calls it: DS:SI = the page, ES:DI = the destination,
    BP the plane size, BX at random, _blt_dst_stride, _blt_w and _blt_h at random (edge values: a
    width whose low byte is 0 or 1, past 255; heights past 255 rows), DF set or clear; op None:
    _blt_pm_copy_plane, one plane"""
    def g(rng, k):
        r = base_regs(rng)
        ev = lambda v: v & 0xFFFE
        for _ in range(10000):
            seg = lambda: SCRATCH if rng.random() < 0.6 else SCRATCH + rng.randrange(0, 0x800)
            ds, es = seg(), seg()
            si = ev(rng.choice((0, 0x1000, 0xFFFE, 0xFFF0, rng.randrange(0, 0x4000), rng.getrandbits(16))))
            di = ev(rng.choice((0, 0x8000, 0xFFFE, 0xFFF0, rng.randrange(0, 0x4000), rng.getrandbits(16))))
            if rng.random() < 0.1: si |= 1; di |= rng.getrandbits(1)
            bp = ev(rng.choice((0, 2, 0x100, 0x800, rng.randrange(0, 0x3000), 0x5800, 0xFFFE, rng.getrandbits(16))))
            dst = rng.choice((2, 40, 0, rng.randrange(0, 0x40) * 2, rng.randrange(0, 0x100) * 2, 0xFFFE,
                              rng.getrandbits(16), rng.randrange(0, 0x40)))
            w = rng.choice((0, 1, 2, 3, 0x100, 0x101, 0x102, 0x1FE, rng.randrange(0, 0x28) * 2,
                            rng.randrange(0, 0x80), rng.getrandbits(16) & 0xFFFE, rng.getrandbits(16)))
            h = rng.choice((0, 1, 8, 0x100, 0x108, rng.randrange(0, 0x40), rng.randrange(0, 0xC9), rng.getrandbits(16)))
            if w > 0x80 and h & 0xFF > 3:
                h = rng.choice((0, 1, 2, 3, 0x100, 0x101))      # long rows: few of them
            if op is None:                                      # one plane
                ok = (_bltpm_walk_ok(ds, si, 0, _BLTPM_ROW, w, h, False, False) and
                      _bltpm_walk_ok(es, di, 0, dst, w, h, False, False))
            else:
                ok = _bltpm_handler_ok(op, ds, si, es, di, bp, dst, w, h)
            if ok:
                break
        r['ds'], r['es'] = ds, es
        setw(r, 'si', si); setw(r, 'di', di); setw(r, 'bp', bp)
        if rng.random() < 0.3:
            r['flags'] |= 0x400                         # DF set: the copy clears it (copy_plane alone: rep movsw down)
        if op is None and r['flags'] & 0x400:
            # rep movsw downwards: the walk goes the other way; keep it to the segment E000h, every
            # offset even (pointers, stride, width: no word at FFFFh)
            r['ds'] = r['es'] = SCRATCH
            r['esi'] &= ~1; r['edi'] &= ~1; dst &= ~1; w &= ~1
        return r, [_bltpm_scratch(rng), _bltpm_stackseg(rng), (DGROUP * 16 + 0x5429, struct.pack('<H', dst)),
                   (DGROUP * 16 + 0x5431, struct.pack('<HH', w, h)), _bltpm_patch_byte(rng)]
    return g


def g_bltpm_retn(rng, k):
    r = base_regs(rng)
    return r, [_bltpm_patch_byte(rng)]


def _bltpm_stack(lo, hi):
    """the stack bytes [FF00h - lo, FF00h - hi) (SP as the case starts, before the harness's call):
    where HUGEPTR's _farptr_norm_far pushes its registers. None: sys/hugeptr.c now pushes
    them as the original does, and they are compared"""
    return []


_BLTPM_ALL = dict(regs=_BLTPM_REGS, flags=ALLFLAGS, stack=True, ports=True, ignore=_bltpm_ign)
# HUGEPTR's pushes: _blt_set_ptrs normalises both pointers, _blt_pm_copy the destination after each
# plane; the windows below SP where those calls' ten bytes lie (as entered: the far entry, near
# _blt_pm_planar, near _blt_pm_copy)
_BLTPM_FAR = dict(_BLTPM_ALL, ignore=_bltpm_ign + _bltpm_stack(0x30, 0x1C))
_BLTPM_PLANAR = dict(_BLTPM_ALL, ignore=_bltpm_ign + _bltpm_stack(0x22, 0x0E))
_BLTPM_COPY = dict(_BLTPM_ALL, ignore=_bltpm_ign + _bltpm_stack(0x16, 0x0C))

TARGETS += [
    T('bltpm_far_m%d' % m, GFX, 0x1028, 'far', _bltpm_far_gen(m), port='farmode%d' % m, **_BLTPM_FAR,
      what='_blit_page_to_mem_far, mode %d: pages 0, 1, -1 and above 1, ops 0-7, 10-12 (and with bit 15), '
           'the skip and x-byte flags, edge sizes and pointers' % m) for m in (1, 2)
] + [T('bltpm_far_m%d' % m, GFX, 0x1028, 'far', _bltpm_far_gen(m), port='farmode%d' % m, **_BLTPM_ALL,
       what='_blit_page_to_mem_far, mode %d: the bare retn' % m) for m in (0, 3, 4, 5)] + [
    T('bltpm_planar', GFX, 0x0DB0, 'near', g_bltpm_planar, **_BLTPM_PLANAR,
      what='_blt_pm_planar: the VGA registers, the request converted, the plane size, the op handler (kinds 0 and 1)'),
    T('bltpm_copy', GFX, 0x0DE0, 'near', _bltpm_handler_gen(0), **_BLTPM_COPY,
      what='_blt_pm_copy (op 0): the read map select, four planes, the destination normalised between them'),
    T('bltpm_copy_plane', GFX, 0x0E09, 'near', _bltpm_handler_gen(None), **_BLTPM_ALL,
      what='_blt_pm_copy_plane: the rows of one plane, rows past 255, widths past 255, DF set'),
    T('bltpm_masked', GFX, 0x0E3C, 'near', _bltpm_handler_gen(6), **_BLTPM_ALL,
      what='_blt_pm_masked (op 6): the read mode and read map writes, the mask, the planes'),
    T('bltpm_and', GFX, 0x0EC4, 'near', _bltpm_handler_gen(4), **_BLTPM_ALL,
      what='_blt_pm_and (op 4): the patch 21h, the plane and row loops'),
    T('bltpm_or', GFX, 0x0ECC, 'near', _bltpm_handler_gen(3), **_BLTPM_ALL,
      what='_blt_pm_or (op 3): the patch 09h'),
    T('bltpm_xor', GFX, 0x0ED4, 'near', _bltpm_handler_gen(5), **_BLTPM_ALL,
      what='_blt_pm_xor (op 5): the patch 31h'),
] + [T('bltpm_retn_%04x' % o, GFX, o, 'near', g_bltpm_retn, **_BLTPM_ALL,
       what='a bare retn a table points at') for o in (0x0EC3, 0x0F35, 0x0F36, 0x0F3C, 0x0F3D, 0x0F3E)]
