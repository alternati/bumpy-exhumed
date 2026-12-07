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
