"""BUMPY's targets for Exhume's tools/fuzzasm.py ([fuzz] targets; docs/PORT.md, M4): the
translated HUGEPTR (src/port/x86/hugeptr.c) against the original's bytes in Unicorn. The three
routines take ES:DI and BX:AX and return a normalised DX:AX; DS is pointed at DGROUP and back."""
from fuzzasm import T, base_regs, word, EDGE16, ALLFLAGS

HUGEPTR = 0x0CDA
REGIONS = []            # the scratch and stack segments only (fuzzhost-bumpy.c)


def g_ptr(rng, k):
    """ES:DI any far pointer, BX:AX a 32-bit count: edge words first, then random ones."""
    r = base_regs(rng)
    n = len(EDGE16)
    r['es'] = word(rng, k % (n * 2) if k < n * 4 else 99)
    r['edi'] = (r['edi'] & ~0xFFFF) | word(rng, (k // 2) % (n * 2) if k < n * 4 else 99)
    r['eax'] = (r['eax'] & ~0xFFFF) | word(rng, (k // 3) % (n * 2) if k < n * 4 else 99)
    r['ebx'] = (r['ebx'] & ~0xFFFF) | word(rng, (k // 5) % (n * 2) if k < n * 4 else 99)
    return r, []


OUT = ('eax', 'edx', 'ebx', 'ecx', 'esi', 'edi', 'ebp', 'esp', 'ds', 'es')
TARGETS = [
    T('farptr_add', HUGEPTR, 0x0000, 'far', g_ptr, regs=OUT, flags=(), what='DX:AX = ES:DI + BX:AX, normalised'),
    T('farptr_sub', HUGEPTR, 0x0045, 'far', g_ptr, regs=OUT, flags=(), what='DX:AX = ES:DI - BX:AX, normalised'),
    T('farptr_norm', HUGEPTR, 0x0089, 'far', g_ptr, regs=OUT, flags=(), what='DX:AX = ES:DI normalised'),
]


# ---- UNPACK: unpack_chunks_far on the user's own packed files -------------------------
# DI:SI the buffer (the scratch segment, offset 4, as dosmem_alloc's blocks start), BX:AX the bytes
# read, DX:CX the buffer's capacity; DS = DGROUP, as the C calls it. The files are the user's
# ($BUMPY_DATA or ~/game/data: every .VEC picture); none is in the repository. Even cases take a file
# as it is, odd ones with a few random bytes changed (a bad header must fail the same way, and bad
# packed data must go wrong the same way). DGROUP holds UNPACK's own work variables, which the
# port keeps outside fuzzhost's regions: not compared.
import glob, os, struct
from fuzzasm import LOAD, SCRATCH, STACK
UNPACK = 0x0C28
DGROUP = 0x103B + LOAD
_DATA = os.path.expanduser(os.environ.get('BUMPY_DATA', '~/game/data'))
_PACKED = sorted(glob.glob(os.path.join(_DATA, '*.VEC')))
REGIONS = [(SCRATCH * 16, SCRATCH * 16 + 0x10000), (STACK * 16, STACK * 16 + 0x10000),
           (DGROUP * 16, DGROUP * 16 + 0x10000)]
_DG = [(DGROUP * 16, DGROUP * 16 + 0x10000)]


def g_unpack(rng, k):
    r = base_regs(rng)
    d = bytearray(open(_PACKED[(k // 2) % len(_PACKED)], 'rb').read()) if _PACKED else bytearray(64)
    if k & 1:
        for _ in range(rng.randrange(1, 4)):
            d[rng.randrange(len(d) if rng.random() < 0.5 else 12)] = rng.getrandbits(8)
    cap = 0x7D63
    r['ds'] = DGROUP
    r['edi'] = SCRATCH; r['esi'] = 4
    r['ebx'] = 0; r['eax'] = len(d)
    r['edx'] = 0; r['ecx'] = cap
    return r, [(SCRATCH * 16 + 4, bytes(d))]


TARGETS += [
    T('unpack_chunks', UNPACK, 0x0000, 'far', g_unpack, regs=('esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(),
      what='the packed pictures, as they are and with bytes changed: the unpacked buffer, byte for byte',
      ignore=_DG, heavy=True),
]


# ---- the memory-to-memory blitter: _blit_mem_to_mem_far (GFXBLTMM, 0AB9:0A73) ----------
# DX:AX = the request block (BLTREQ.INC) in the scratch segment; the source image at SCRATCH:1000h
# and the destination at SCRATCH:8000h, four planes each, random bytes; _video_mode = 1 (EGA) on
# both sides (the DOS side as memory at DGROUP:541Dh, the port through the call kind "farmode1" of
# fuzzhost-bumpy.c). Ops 0 (copy), 3 (or), 4 (and), 5 (xor) and 6 (masked), with and without flag
# 100h (the source skip word after the record). The blitter patches its own and/or/xor, so its
# code segment is not compared, nor DGROUP (the _blt_* variables).
GFX = 0x0AB9
_GFXSEG = [((GFX + LOAD) * 16, (GFX + LOAD) * 16 + 0x10000)]
REGIONS += _GFXSEG
VIDEO_MODE = 0x541D


def g_blit_mm(rng, k):
    r = base_regs(rng)
    op = rng.choice((0, 0, 3, 4, 5, 6))
    skip = rng.randrange(0, 3) if rng.random() < 0.25 else None
    sw, sh = 16 * rng.randrange(1, 5), rng.randrange(1, 17)
    dw, dh = 16 * rng.randrange(1, 5), rng.randrange(1, 17)
    w = 16 * rng.randrange(1, min(sw, dw) // 16 + 1)
    h = rng.randrange(1, min(sh, dh) + 1)
    sx = 16 * rng.randrange(0, (sw - w) // 16 + 1); sy = rng.randrange(0, sh - h + 1)
    dx = 16 * rng.randrange(0, (dw - w) // 16 + 1); dy = rng.randrange(0, dh - h + 1)
    if skip is not None: sy = 0; skip = min(skip, sh - h)
    req = struct.pack('<HHHHHHHHHHHHHHHHH4BH', 0, 0x1000, SCRATCH, sx, sy, sw, sh,
                      0, 0x8000, SCRATCH, dx, dy, dw, dh, op | (0x100 if skip is not None else 0), w, h,
                      *(rng.getrandbits(8) for _ in range(4)), skip or 0)
    r['edx'] = SCRATCH; r['eax'] = 0x0100
    return r, [(SCRATCH * 16 + 0x0100, req),
               (SCRATCH * 16 + 0x1000, bytes(rng.getrandbits(8) for _ in range(0x1000))),
               (SCRATCH * 16 + 0x8000, bytes(rng.getrandbits(8) for _ in range(0x1000))),
               (DGROUP * 16 + VIDEO_MODE, b'\x01\x00')]


TARGETS += [
    T('blit_mem_to_mem', GFX, 0x07F0 + 0x283, 'far', g_blit_mm, port='farmode1',
      regs=('esp', 'ds', 'es', 'esi', 'edi', 'ebp'), flags=(),
      what='the memory-to-memory blit, ops 0, 3, 4, 5, 6: the destination image, byte for byte',
      ignore=_DG + _GFXSEG),
]
