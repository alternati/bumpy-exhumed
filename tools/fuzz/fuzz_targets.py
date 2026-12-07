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
import glob, os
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
