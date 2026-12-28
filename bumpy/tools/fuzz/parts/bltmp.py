# GFXBLTMP, the blit memory -> screen page (sys/bltmp.c): every routine of the part, run in
# fuzz_targets.py's namespace (T, base_regs, SCRATCH, STACK, DGROUP, GFX, _GFXSEG, _DG, VIDEO_MODE,
# _SCREEN_PAGES, _BLT_VARS, struct ...).
#
# The far entry _blit_mem_to_page_far (0AB9:0D77) with DX:AX = a request block (BLTREQ.INC) at
# SCRATCH:0100h: the source image a far pointer into the scratch segment (8000h.., four planes one
# after the other, random bytes), the destination a screen page. _screen_pages (DGROUP:5415h, the
# assembly's own bytes) points pages 0 and 1 at E400:0000 and E600:0000 (the scratch segment's 4000h
# and 6000h), so a page is plain memory on both sides: the four planes' writes land on the same bytes
# in order, and a read "to load the latches" is a plain read. The screens themselves (the latches,
# the bit mask, the map mask) are proved by the sessions; here the register sequence is: every port
# write, in order, value for value (ports=True), with the page bytes, the registers, the flags where
# the original's last flag-setting instruction is the module's, and the stack below SP.
# _video_mode: 1 and 2 (_blt_mp_planar), 0, 3, 4, 5 (the bare retn bytes), as the call kinds
# farmodeN (fuzzhost-bumpy.c) on the port side and DGROUP:541Dh on the DOS side.
# Draw ops 0-6, 7 and 10-12 (past the op table: the mode table's retn entries; 8 and 9 would re-enter
# _blt_mp_planar with ES:DI on the page and 13.. the VGA register words as code offsets: not run);
# the op's flag bits 100h (the source skip word), 200h and 400h (x one byte on); widths 0, 1 (one
# word), up to the page, and past 255 bytes (the row test against the width's high byte, the masked
# loop's 8-bit word count); heights 0, 1..25 character rows, 32 (256 lines: the 8-bit row count
# wraps); the page 0, 1, 2 (refused), -1 (passes the signed test: _screen_pages[-1], DGROUP:5411h,
# set by the case), 7FFFh, 8000h.
# The near routines are fuzzed alone as well (bltmp_op_*: DS:SI, ES:DI, BP and the _blt_* variables
# random), and _blt_mp_planar near with ES:DI = the request.
#
# The code block is compared (fuzzhost-bumpy.c's CODE_GFX region): the patch bytes
# mp_mask_patch 0B81h and mp_rop_patch+1 0C63h, where the original writes them.
# DGROUP is compared (the _blt_* variables GFXMODE writes, _blt_src_kind and _blt_dst_kind).
# The stack below SP is compared, HUGEPTR's pushes included (its C makes them).

_BLTMP_FAR = 0x0D77
_BLTMP_PLANAR = 0x0AA0
_BLTMP_OPS = {'copy': 0x0AD0, 'masked': 0x0B33, 'masked_inv': 0x0B3C, 'and': 0x0BFD, 'or': 0x0C05,
              'xor': 0x0C0D, 'none': 0x0C7F}
_BLTMP_PAGE0 = SCRATCH            # page 0 = E000:0000: a DI that wraps stays in the scratch segment
_BLTMP_PAGE1 = SCRATCH + 0x400
_BLTMP_SRC = 0x8000
_BLTMP_REQ = 0xF000
_BLTMP_REGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')


def _bltmp_fill(rng):
    """random bytes over the pages and the source (scratch 0000h..EFFFh)"""
    return [(SCRATCH * 16, rng.randbytes(0xF000))]


def _bltmp_size(rng):
    w = rng.choice((0, 1, 1, 2, 20, rng.randrange(1, 21), rng.randrange(1, 21), rng.randrange(1, 21),
                    rng.choice((127, 128, 129, 0x80 + rng.randrange(0, 4)))))
    h = rng.choice((0, 1, 1, 25, rng.randrange(1, 26), rng.randrange(1, 26), 32, 31))
    if w >= 127: h = rng.choice((0, 1, 2))
    return w, h


def _bltmp_req(rng, op=None, page=None):
    """a request: the source image (sw x sh at SCRATCH:8000h.., stride sw * 2 bytes, sh * 8 lines,
    four planes) and a destination in a page; op the draw op (with its flag bits now and then)"""
    w, h = _bltmp_size(rng)
    sw = rng.choice((max(w, 1), max(w, 1) + rng.randrange(0, 4), 20, rng.randrange(1, 21)))
    sh = rng.choice((max(h, 1), max(h, 1) + rng.randrange(0, 3), rng.randrange(1, 9)))
    if sw * 2 * sh * 8 * 4 > 0x6000:                   # keep the four planes (and a row or two past them) in the scratch segment
        sh = max(1, 0x6000 // (sw * 2 * 8 * 4))
    sx = rng.randrange(0, max(1, sw - w) + 1) if rng.random() < 0.9 else rng.randrange(0, 8)
    sy = rng.randrange(0, max(1, sh - h) + 1) if rng.random() < 0.9 else rng.randrange(0, 4)
    dx = rng.randrange(0, max(1, 20 - w) + 1) if rng.random() < 0.9 else rng.randrange(0, 24)
    dy = rng.randrange(0, max(1, 25 - h) + 1) if rng.random() < 0.9 else rng.randrange(0, 28)
    if op is None:
        op = rng.choice((0, 1, 2, 3, 4, 5, 6, 0, 2, 3, 4, 5, 6, 7, 10, 11, 12))
    if rng.random() < 0.25:
        op |= rng.choice((0x100, 0x200, 0x400, 0x600, 0x700))
    eff = op & (0xFE if op & 0x100 else 0xFF)           # the op _blt_setup leaves (flag 100h clears bit 0)
    if eff in (3, 4, 5) and w >= 128:
        w = 127      # past 255 bytes the logic ops' later rows run `loop` 65536 times: out of the scratch segment
    if w >= 127: h = rng.choice((1, 2))
    skip = rng.randrange(0, 3)
    if page is None:
        page = rng.choice((0, 1, 0, 1, 0, 1, 2, 0x7FFF, 0x8000))
    soff = _BLTMP_SRC + rng.choice((0, 0, 0x10, rng.randrange(0, 0x100)))
    sseg = SCRATCH
    if rng.random() < 0.2:                              # the same pointer not normalised
        sseg = SCRATCH + (_BLTMP_SRC >> 4) - rng.randrange(0, 0x10)
        soff = _BLTMP_SRC + SCRATCH * 16 - sseg * 16 + (soff - _BLTMP_SRC)
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', rng.getrandbits(16), soff, sseg, sx, sy, sw, sh,
                      page, rng.getrandbits(16), rng.getrandbits(16), dx, dy, rng.getrandbits(16),
                      rng.getrandbits(16), op, w, h, *(rng.getrandbits(8) for _ in range(4)), skip)
    return req


def _bltmp_pages():
    return [(DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', 0, _BLTMP_PAGE0, 0, _BLTMP_PAGE1))]


def _bltmp_df(rng, r):
    """DF set in one case of five (nothing in the module clears it but the copy's cld: the masked
    ops' movsb runs backwards then); a DI or SI that runs backwards wraps in its segment, so those
    cases draw into page 0 (E000:0000), where the wrap stays in the scratch segment"""
    df = rng.random() < 0.2
    if df: r['flags'] |= 0x400
    return df


def _bltmp_far(mode, op=None, page=None):
    def g(rng, k):
        r = base_regs(rng)
        r['edx'] = (r['edx'] & ~0xFFFF) | SCRATCH
        r['eax'] = (r['eax'] & ~0xFFFF) | _BLTMP_REQ
        if rng.random() < 0.5: r['ds'] = DGROUP
        pg = page
        if _bltmp_df(rng, r): pg = rng.choice((0, 0x8000) if page is not None else (0, 0x8000, 2))
        req = _bltmp_req(rng, op, pg)
        return r, _bltmp_fill(rng) + [(SCRATCH * 16 + _BLTMP_REQ, req)] + _bltmp_pages() + \
            [(DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode))]
    return g


def _bltmp_planar(rng, k):
    """_blt_mp_planar near: ES:DI = the request, DS = DGROUP, _blt_src_kind 0 and _blt_dst_kind 1"""
    r, mem = _bltmp_far(1, page=rng.choice((0, 1, 0x8000)))(rng, k)
    r['ds'] = DGROUP; r['es'] = SCRATCH
    r['edi'] = (r['edi'] & ~0xFFFF) | _BLTMP_REQ
    return r, mem + [(DGROUP * 16 + _BLT_VARS, b'\x00\x01')]


def _bltmp_near(op):
    """an op handler alone: DS:SI the source (DS = the scratch segment, planes BP bytes apart),
    ES:DI the page, the _blt_* variables (stride, width, height) as _blt_setup leaves them, or odd
    ones; BP any word for the ops that step SI within its segment, under 1C00h for the copy (it
    normalises DS:SI+BP, and the rows after must stay in the scratch segment)"""
    def g(rng, k):
        r = base_regs(rng)
        df = _bltmp_df(rng, r)
        w, h = _bltmp_size(rng)
        bw = (w * 2) if rng.random() < 0.85 else rng.choice((1, 3, 5, 39, 41, 0x101, 0x1FF))
        bh = (h * 8) & 0xFFFF if rng.random() < 0.85 else rng.choice((1, 3, 7, 255, 0x100, 0x101, 0x1FF))
        if bw >= 0x100 or bw < 2: bh = rng.choice((0, 1, 2, 0x100, 0x101, 0x200, 0x201))   # few rows: the high byte
        stride = rng.choice((bw, bw + 2, 40, rng.randrange(0, 64)))
        sh = rng.choice((bh, bh + 8, rng.randrange(1, 64)))
        bp = (stride * sh) & 0xFFFF if rng.random() < 0.8 else rng.choice((0, 1, 0x10, rng.getrandbits(16)))
        if bp > 0x1C00 and (op == 'copy' or rng.random() < 0.9): bp = rng.randrange(0, 0x1C00)
        r['ds'] = SCRATCH
        r['esi'] = (r['esi'] & ~0xFFFF) | (0x2000 + rng.randrange(0, 0x40))
        wraps = op != 'copy' and (bw < 2 or bw >= 0x100)   # rows of 65536 words, or of 256 words a row
        if wraps and bw >= 0x100 and not bh & 0xFF: bh += 1   # not 256 rows of them
        if wraps and op in ('and', 'or', 'xor'):
            # a row of 65536 words runs SI and DI round the segment: even, so neither is at FFFFh for a
            # word (DOS's word there spills into the next segment, the port's does not): an even width
            # past 255 bytes and an even stride, or a width of 1 byte on one row only
            if bw >= 0x100: bw &= ~1; stride &= ~1
            else: bh = rng.choice((1, 0x101))
        r['es'] = _BLTMP_PAGE0 if df or wraps else rng.choice((_BLTMP_PAGE0, _BLTMP_PAGE1))
        r['edi'] = (r['edi'] & ~0xFFFF) | rng.choice((0, 1, rng.randrange(0, 0x1F40), rng.randrange(0, 0x1F40)))
        if wraps or bp > 0x1C00:
            # SI or DI may run round the segment: the scratch segment, and even, so no word is read or
            # written at FFFFh (DOS's word there spills into the next segment, the port's does not)
            bp &= ~1; r['esi'] &= ~1; r['edi'] &= ~1
        r['ebp'] = (r['ebp'] & ~0xFFFF) | bp
        v = bytearray(rng.getrandbits(8) for _ in range(0x16))
        struct.pack_into('<H', v, 0x542B - _BLT_VARS, stride & 0xFFFF)
        struct.pack_into('<H', v, 0x5431 - _BLT_VARS, bw & 0xFFFF)
        struct.pack_into('<H', v, 0x5433 - _BLT_VARS, bh & 0xFFFF)
        return r, _bltmp_fill(rng) + [(DGROUP * 16 + _BLT_VARS, bytes(v))]
    return g


def _bltmp_ignore(sp):
    """the stack below `sp`, the return address of the shallowest far call into HUGEPTR, where the
    original's _farptr_norm_far pushes. None: sys/hugeptr.c now pushes them as the
    original does, and they are compared"""
    return []


# BLTMP_NOFLAGS=1 leaves the flags out: the translation (step 1) kept no flags for the `shl bx,1`
# that ends op 1, the ops past the table, the bare retn modes and a masked op of width 0
_BLTMP_FLAGS = () if os.environ.get('BLTMP_NOFLAGS') else ALLFLAGS
_BLTMP_FAR_IGN = _bltmp_ignore(0xFEE2)
_BLTMP_NEAR_IGN = _bltmp_ignore(0xFEF2)

TARGETS += [
    T('bltmp_far_mode1', GFX, _BLTMP_FAR, 'far', _bltmp_far(1), port='farmode1', regs=_BLTMP_REGS, flags=_BLTMP_FLAGS,
      ports=True, stack=True, ignore=_BLTMP_FAR_IGN,
      what='_blit_mem_to_page_far, EGA: every op (0-7, 10-12, flag bits), size and page; the page bytes, the port writes'),
    T('bltmp_far_mode2', GFX, _BLTMP_FAR, 'far', _bltmp_far(2), port='farmode2', regs=_BLTMP_REGS, flags=_BLTMP_FLAGS,
      ports=True, stack=True, ignore=_BLTMP_FAR_IGN,
      what='_blit_mem_to_page_far, VGA: the same'),
] + [
    T('bltmp_far_mode%d' % _m, GFX, _BLTMP_FAR, 'far', _bltmp_far(_m), port='farmode%d' % _m, regs=_BLTMP_REGS, flags=_BLTMP_FLAGS,
      ports=True, stack=True, ignore=_BLTMP_FAR_IGN,
      what='_blit_mem_to_page_far, mode %d: the bare retn (or a page refused)' % _m)
    for _m in (0, 3, 4, 5)
] + [
    T('bltmp_far_op%s' % _n, GFX, _BLTMP_FAR, 'far', _bltmp_far(1, op=_o), port='farmode1',
      regs=_BLTMP_REGS, flags=_BLTMP_FLAGS, ports=True, stack=True, ignore=_BLTMP_FAR_IGN,
      what='_blit_mem_to_page_far, EGA, draw op %s only' % _n)
    for _n, _o in (('0', 0), ('2', 2), ('3', 3), ('4', 4), ('5', 5), ('6', 6))
] + [
    T('bltmp_planar', GFX, _BLTMP_PLANAR, 'near', _bltmp_planar, regs=_BLTMP_REGS, flags=_BLTMP_FLAGS, ports=True,
      stack=True, ignore=_bltmp_ignore(0xFEF0),
      what='_blt_mp_planar near: ES:DI = the request, the kinds set'),
] + [
    T('bltmp_op_%s' % _n, GFX, _o, 'near', _bltmp_near(_n), regs=_BLTMP_REGS, flags=_BLTMP_FLAGS, ports=True, stack=True,
      ignore=_BLTMP_NEAR_IGN, what='the op handler %s alone: DS:SI, ES:DI, BP and the _blt_* variables' % _n)
    for _n, _o in _BLTMP_OPS.items()
]
