"""BUMPY's spec for Exhume's tools/asm2c.py ([asm2c] spec; docs/PORT.md, M4): the assembly modules
the port translates, in segment order. An earlier pass starts with the computation modules."""

MODULES = [
    ('src/gfx/GFXRECT.ASM', 'src/port/x86/gfxrect.c', 'GFXRECT'),
    ('src/gfx/GFXMODE.ASM', 'src/port/x86/gfxmode.c', 'GFXMODE'),
    ('src/gfx/GFXTEXT.ASM', 'src/port/x86/gfxtext.c', 'GFXTEXT'),
    ('src/sys/UNPACK.ASM', 'src/port/x86/unpack.c', 'UNPACK'),
    ('src/sys/HUGEPTR.ASM', 'src/port/x86/hugeptr.c', 'HUGEPTR'),
]
MODTAB = 'src/port/x86/modtab.c'
# target prefix: (EXE paragraph of the segment, C name of its code block or None)
CODESEGS = {'GFXRECT': (0x0AB9, 'CODE_GFX'), 'GFXMODE': (0x0AB9, 'CODE_GFX'), 'GFXTEXT': (0x0AB9, 'CODE_GFX'), 'UNPACK': (0x0C28, 'CODE_UNPACK'), 'HUGEPTR': (0x0CDA, None)}
# DGROUP is a 64 KB window of the emulated machine in the port (src/port/x86/dgroup.c): the
# assembly reaches it at its own offsets, and each offset that is a C object of the game goes to
# that object (docs/PORT.md, M4). So DGROUP needs no override.
DGROUP = 'window'
# C for single instructions, (module, address) -> (C, why)
OVERRIDES = {
    ('GFXRECT', 0x0165): ('{ uint8_t op_ = CODE_GFX[0x0166]; uint16_t v_ = rw(pES, DI);\n'
                          '  v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));\n'
                          '  ww(pES, DI, v_); }',
                          'and/or/xor es:[di],ax: rect_fill_logic writes the opcode byte (21h, 09h, 31h) at +1'),
}
PATCH_OVERRIDDEN = {(0x0AB9, 0x0165), (0x0AB9, 0x0166)}
HANDWRITTEN = {}
