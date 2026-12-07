"""BUMPY's spec for Exhume's tools/asm2c.py ([asm2c] spec; docs/PORT.md, M4): the assembly modules
the port translates, in segment order. An earlier pass starts with the computation modules."""

MODULES = [
    ('src/sys/HUGEPTR.ASM', 'src/port/x86/hugeptr.c', 'HUGEPTR'),
]
MODTAB = 'src/port/x86/modtab.c'
# target prefix: (EXE paragraph of the segment, C name of its code block or None)
CODESEGS = {'HUGEPTR': (0x0CDA, None)}
OVERRIDES = {}
HANDWRITTEN = {}
