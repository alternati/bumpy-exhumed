# GFXBLTPP, the blit screen page -> screen page (sys/bltpp.c): every routine of the part, run
# in fuzz_targets.py's namespace (T, base_regs, SCRATCH, STACK, DGROUP, GFX, _GFXSEG, VIDEO_MODE,
# _SCREEN_PAGES, _BLT_VARS, struct, os, ALLFLAGS ...).
#
# The far entry _blit_page_to_page_far (0AB9:126E) with DX:AX = a request block (BLTREQ.INC) at
# SCRATCH:F000h. Both sides are screen pages through _screen_pages (DGROUP:5415h, the assembly's own
# bytes): page 0 at E000:0000 and page 1 at E400:0000 in the scratch segment (now and then with a
# small offset, which _blt_set_ptrs adds for a source page and leaves out for a destination page),
# so a page is plain memory on both sides. That is the limit of this proof: the copy's write mode 1
# (each byte read loads the four latches, each write stores them) is a plain byte read and write
# here, the masked op's read mode 1 (colour compare) a plain word read, and the four planes' reads
# and writes land on the same bytes in order. What is proved is the register sequence (every port
# write, in order, value for value: ports=True: the map mask, the mode register's read and write
# modes, the read map select), every read and write of the pages in order, the registers, the
# flags and the stack below SP; the screens themselves are proved by the sessions.
# _video_mode 1 and 2 (_blt_pp_planar), 0, 3, 4, 5 (the bare retn bytes). Draw ops 0-7 and 10-12 (7
# and 10-12 past the op table: the mode table's retn entries; 8 and 9 would re-enter _blt_pp_planar
# with ES:DI on the page), with the flag bits 100h, 200h, 400h; widths 0..20 words and past 255
# bytes, heights 0, 1..25 character rows, 31, 32 (256 lines: none); source and destination in the
# same page, overlapping either way, or in the other page; pages 0, 1, 2 and 7FFFh (refused), 8000h
# (passes the signed test: _screen_pages[8000h * 4] wraps to page 0), for the source and the
# destination.
# Not run: ops 3, 4 and 5 with a width of 0 (_blt_w = 0): pp_logic_plane's jcxz leaves before its
# `pop ds` and returns to the pushed plane word (0100h for plane 0) as an address: the original
# then runs GFXRECT's bytes from the middle; the C jumps there as the original does (bltpp.c).
# The code block is compared (fuzzhost-bumpy.c's CODE_GFX region), with the patch byte at
# 11B8h, and the stack below SP, HUGEPTR's pushes included (its C makes them).

_BLTPP_FAR = 0x126E
_BLTPP_PLANAR = 0x1060
_BLTPP_OPS = {'copy': 0x1087, 'masked': 0x10B8, 'special': 0x1156, 'and': 0x1157, 'or': 0x115F,
              'xor': 0x1167, 'none': 0x11D5}
_BLTPP_PAGE1 = SCRATCH + 0x400
_BLTPP_REQ = 0xF000
_BLTPP_REGS = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
# BLTPP_NOFLAGS=1 leaves the flags out: the translation (step 1) kept no flags for the `shl si,1` /
# `shl bx,1` that end the bare retn modes, ops 1, 2 and those past the table, a masked op of width 0
_BLTPP_FLAGS = () if os.environ.get('BLTPP_NOFLAGS') else ALLFLAGS


def _bltpp_size(rng):
    w = rng.choice((0, 1, 1, 2, 20, rng.randrange(1, 21), rng.randrange(1, 21), rng.randrange(1, 21),
                    rng.choice((127, 128, 129, 0x80 + rng.randrange(0, 4)))))
    h = rng.choice((0, 1, 1, 25, rng.randrange(1, 26), rng.randrange(1, 26), 32, 31))
    if w >= 127: h = rng.choice((0, 1, 2))
    return w, h


def _bltpp_pages(rng):
    """_screen_pages: page 0 at E000:0000, page 1 at E400:0000; now and then an offset (0-3Fh, the
    segment lowered to match or not)"""
    p = [0, SCRATCH, 0, _BLTPP_PAGE1]
    if rng.random() < 0.3:
        i = rng.choice((0, 2))
        p[i] = rng.randrange(0, 0x40)
        if rng.random() < 0.5 and p[i + 1] > SCRATCH: p[i + 1] -= p[i] >> 4
    return [(DGROUP * 16 + _SCREEN_PAGES, struct.pack('<HHHH', *p))]


def _bltpp_req(rng, op=None, page=None):
    w, h = _bltpp_size(rng)
    sx = rng.randrange(0, max(1, 20 - w) + 1) if rng.random() < 0.9 else rng.randrange(0, 24)
    sy = rng.randrange(0, max(1, 25 - h) + 1) if rng.random() < 0.9 else rng.randrange(0, 28)
    if rng.random() < 0.4:                              # overlapping: the destination a little off
        dx = max(0, sx + rng.randrange(-2, 3)); dy = max(0, sy + rng.randrange(-2, 3))
    else:
        dx = rng.randrange(0, max(1, 20 - w) + 1) if rng.random() < 0.9 else rng.randrange(0, 24)
        dy = rng.randrange(0, max(1, 25 - h) + 1) if rng.random() < 0.9 else rng.randrange(0, 28)
    if op is None:
        op = rng.choice((0, 1, 2, 3, 4, 5, 6, 0, 3, 4, 5, 6, 0, 6, 7, 10, 11, 12))
    if rng.random() < 0.25:
        op |= rng.choice((0x100, 0x200, 0x400, 0x600, 0x700))
    eff = op & (0xFE if op & 0x100 else 0xFF)           # the op _blt_setup leaves (flag 100h clears bit 0)
    if w == 0 and eff in (3, 4, 5):
        w = 1                                           # the width-0 fault of the logic ops: not run
    if eff in (3, 4, 5, 6) and w >= 128:
        w = 127      # past 255 bytes the later rows run `loop` 65536 times (out of the segment; the masked op's port writes past the host's log)
    if page is None:
        sp = rng.choice((0, 1, 0, 1, 0, 1, 2, 0x7FFF, 0x8000))
        dp = sp if rng.random() < 0.5 else rng.choice((0, 1, 0, 1, 2, 0x7FFF, 0x8000))
    else:
        sp, dp = page
    return struct.pack('<HHHHHHHHHHHHHHHHH4BH', sp, rng.getrandbits(16), rng.getrandbits(16), sx, sy,
                       rng.getrandbits(16), rng.getrandbits(16), dp, rng.getrandbits(16), rng.getrandbits(16),
                       dx, dy, rng.getrandbits(16), rng.getrandbits(16), op, w, h,
                       *(rng.getrandbits(8) for _ in range(4)), rng.randrange(0, 3))


def _bltpp_fill(rng):
    return [(SCRATCH * 16, rng.randbytes(0xF000))]


def _bltpp_far(mode, op=None):
    def g(rng, k):
        r = base_regs(rng)
        r['edx'] = (r['edx'] & ~0xFFFF) | SCRATCH
        r['eax'] = (r['eax'] & ~0xFFFF) | _BLTPP_REQ
        if rng.random() < 0.5: r['ds'] = DGROUP
        if rng.random() < 0.2: r['flags'] |= 0x400      # DF: the copy's cld clears it
        return r, _bltpp_fill(rng) + [(SCRATCH * 16 + _BLTPP_REQ, _bltpp_req(rng, op))] + _bltpp_pages(rng) + \
            [(DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode))]
    return g


def _bltpp_planar(rng, k):
    """_blt_pp_planar near: ES:DI = the request, DS = DGROUP, both kinds a page"""
    r, mem = _bltpp_far(1)(rng, k)
    req = _bltpp_req(rng, None, (rng.choice((0, 1, 0x8000)), rng.choice((0, 1, 0x8000))))
    r['ds'] = DGROUP; r['es'] = SCRATCH
    r['edi'] = (r['edi'] & ~0xFFFF) | _BLTPP_REQ
    return r, mem + [(SCRATCH * 16 + _BLTPP_REQ, req), (DGROUP * 16 + _BLT_VARS, b'\x01\x01')]


def _bltpp_near(op):
    """an op handler alone: DS:SI and ES:DI in the pages (overlapping or not), _blt_w and _blt_h as
    _blt_setup leaves them or odd (an odd width; the masked op's `loop` with CX 0 after the halving
    runs 65536 words: only with an even width there, and the logic ops' jcxz fault is not run)"""
    def g(rng, k):
        r = base_regs(rng)
        if rng.random() < 0.2: r['flags'] |= 0x400
        w, h = _bltpp_size(rng)
        bw = (w * 2) if rng.random() < 0.85 else rng.choice((1, 3, 5, 39, 41, 0x101, 0x1FF))
        bh = (h * 8) & 0xFFFF if rng.random() < 0.85 else rng.choice((1, 3, 7, 255, 0x100, 0x101, 0x1FF))
        if bw >= 0x100 or bw < 2: bh = rng.choice((0, 1, 2, 0x100, 0x101, 0x200, 0x201))
        if op == 'masked' and bw & 1: bw &= ~1
        if op == 'masked' and bw >= 0x100: bw = 0xFE
        if op in ('and', 'or', 'xor') and bw == 0: bw = 2
        wraps = op in ('and', 'or', 'xor') and (bw < 2 or bw >= 0x100)   # rows of 65536 words: in E000h
        if wraps and op in ('and', 'or', 'xor'):
            # a row of 65536 words runs SI and DI round the segment: even, so neither is at FFFFh for a
            # word (DOS's word there spills into the next segment, the port's does not): an even width
            # past 255 bytes (the stride is 40), or a width of 1 byte on one row only
            if bw >= 0x100: bw &= ~1
            else: bh = rng.choice((1, 0x101))
        r['ds'] = SCRATCH if wraps else rng.choice((SCRATCH, _BLTPP_PAGE1))
        r['es'] = SCRATCH if wraps else rng.choice((SCRATCH, _BLTPP_PAGE1))
        si = rng.choice((0, 1, rng.randrange(0, 0x1F40), rng.randrange(0, 0x1F40)))
        di = max(0, si + rng.randrange(-0x50, 0x51)) if rng.random() < 0.4 else rng.randrange(0, 0x1F40)
        if wraps: si &= ~1; di &= ~1    # no word at FFFFh (DOS's spills into the next segment, the port's does not)
        r['esi'] = (r['esi'] & ~0xFFFF) | si
        r['edi'] = (r['edi'] & ~0xFFFF) | (di & 0xFFFF)
        v = bytearray(rng.getrandbits(8) for _ in range(0x16))
        struct.pack_into('<H', v, 0x5431 - _BLT_VARS, bw & 0xFFFF)
        struct.pack_into('<H', v, 0x5433 - _BLT_VARS, bh & 0xFFFF)
        return r, _bltpp_fill(rng) + [(DGROUP * 16 + _BLT_VARS, bytes(v))]
    return g


def _bltpp_ignore(sp):
    """the stack below `sp`: the return address of _blt_set_ptrs's far call into HUGEPTR.
    None: sys/hugeptr.c now pushes the original's words, and they are compared"""
    return []


_BLTPP_FAR_IGN = _bltpp_ignore(0xFEDA)

TARGETS += [
    T('bltpp_far_mode%d' % _m, GFX, _BLTPP_FAR, 'far', _bltpp_far(_m), port='farmode%d' % _m, regs=_BLTPP_REGS,
      flags=_BLTPP_FLAGS, ports=True, stack=True, ignore=_BLTPP_FAR_IGN,
      what='_blit_page_to_page_far, mode %d: %s' % (_m, 'every op, size, page, overlap; the page bytes, the port writes'
                                                    if _m in (1, 2) else 'the bare retn (or a page refused)'))
    for _m in (1, 2, 0, 3, 4, 5)
] + [
    T('bltpp_far_op%d' % _o, GFX, _BLTPP_FAR, 'far', _bltpp_far(1, op=_o), port='farmode1', regs=_BLTPP_REGS,
      flags=_BLTPP_FLAGS, ports=True, stack=True, ignore=_BLTPP_FAR_IGN,
      what='_blit_page_to_page_far, EGA, draw op %d only' % _o)
    for _o in (0, 3, 4, 5, 6)
] + [
    T('bltpp_planar', GFX, _BLTPP_PLANAR, 'near', _bltpp_planar, regs=_BLTPP_REGS, flags=_BLTPP_FLAGS,
      ports=True, stack=True, ignore=_bltpp_ignore(0xFEE8),
      what='_blt_pp_planar near: ES:DI = the request, both kinds a page'),
] + [
    T('bltpp_op_%s' % _n, GFX, _o, 'near', _bltpp_near(_n), regs=_BLTPP_REGS, flags=_BLTPP_FLAGS, ports=True,
      stack=True, what='the op handler %s alone: DS:SI, ES:DI, _blt_w, _blt_h' % _n)
    for _n, _o in _BLTPP_OPS.items()
]
