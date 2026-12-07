"""BUMPY's spec for Exhume's tools/asm2c.py ([asm2c] spec; docs/PORT.md, M4): the assembly modules
the port translates, in segment order. An earlier pass starts with the computation modules."""

MODULES = [
    ('src/gfx/VSYNC.ASM', 'src/port/x86/vsync.c', 'VSYNC'),
    ('src/gfx/BLITSTUB.ASM', 'src/port/x86/blitstub.c', 'BLITSTUB'),
    ('src/gfx/GFXBLTMM.ASM', 'src/port/x86/gfxbltmm.c', 'GFXBLTMM'),
    ('src/gfx/GFXBLTMP.ASM', 'src/port/x86/gfxbltmp.c', 'GFXBLTMP'),
    ('src/gfx/GFXBLTPM.ASM', 'src/port/x86/gfxbltpm.c', 'GFXBLTPM'),
    ('src/gfx/GFXBLTPP.ASM', 'src/port/x86/gfxbltpp.c', 'GFXBLTPP'),
    ('src/gfx/SPRITES.ASM', 'src/port/x86/sprites.c', 'SPRITES'),
    ('src/sys/FARSTUBS.ASM', 'src/port/x86/farstubs.c', 'FARSTUBS'),
    ('src/sound/SNDMENU.ASM', 'src/port/x86/sndmenu.c', 'SNDMENU'),
    ('src/sys/GFXSTUBS.ASM', 'src/port/x86/gfxstubs.c', 'GFXSTUBS'),
    ('src/input/JOYKEY.ASM', 'src/port/x86/joykey.c', 'JOYKEY'),
    ('src/gfx/GFXRECT.ASM', 'src/port/x86/gfxrect.c', 'GFXRECT'),
    ('src/gfx/GFXMODE.ASM', 'src/port/x86/gfxmode.c', 'GFXMODE'),
    ('src/gfx/GFXTEXT.ASM', 'src/port/x86/gfxtext.c', 'GFXTEXT'),
    ('src/sys/UNPACK.ASM', 'src/port/x86/unpack.c', 'UNPACK'),
    # HUGEPTR is hand-written C, src/port/sys/hugeptr.c (its glue table)
    # The timer driver and the speaker effects, both in _TEXT
    ('src/sys/TIMER.ASM', 'src/port/x86/timer.c', 'TIMER'),
    ('src/sound/SPEAKER.ASM', 'src/port/x86/speaker.c', 'SPEAKER'),
    ('src/sound/MUSIC.ASM', 'src/port/x86/music.c', 'MUSIC'),
]
MODTAB = 'src/port/x86/modtab.c'
# target prefix: (EXE paragraph of the segment, C name of its code block or None)
CODESEGS = {'MUSIC': (0x0000, 'CODE_TEXT'), 'TIMER': (0x0000, 'CODE_TEXT'), 'SPEAKER': (0x0000, 'CODE_TEXT'), 'VSYNC': (0x1036, None), 'BLITSTUB': (0x0000, 'CODE_TEXT'), 'GFXBLTMM': (0x0AB9, 'CODE_GFX'), 'GFXBLTMP': (0x0AB9, 'CODE_GFX'), 'GFXBLTPM': (0x0AB9, 'CODE_GFX'), 'GFXBLTPP': (0x0AB9, 'CODE_GFX'), 'SPRITES': (0x0CEC, 'CODE_SPRITES'), 'FARSTUBS': (0x0000, 'CODE_TEXT'), 'SNDMENU': (0x102C, None), 'GFXSTUBS': (0x0000, 'CODE_TEXT'), 'JOYKEY': (0x0000, 'CODE_TEXT'), 'GFXRECT': (0x0AB9, 'CODE_GFX'), 'GFXMODE': (0x0AB9, 'CODE_GFX'), 'GFXTEXT': (0x0AB9, 'CODE_GFX'), 'UNPACK': (0x0C28, 'CODE_UNPACK'), 'HUGEPTR': (0x0CDA, None)}
# DGROUP is a 64 KB window of the emulated machine in the port (src/port/x86/dgroup.c): the
# assembly reaches it at its own offsets, and each offset that is a C object of the game goes to
# that object (docs/PORT.md, M4). So DGROUP needs no override.
DGROUP = 'window'
# C for single instructions, (module, address) -> (C, why)
def _logic(block, at):
    """`and es:[di],ax` whose opcode byte (at + 1, after the ES prefix) the blit entries patch to
    and (21h), or (09h) or xor (31h): the operation the code block holds now."""
    return ('{ uint8_t op_ = %s[0x%04X]; uint16_t v_ = rw(pES, DI);\n'
            '  v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));\n'
            '  ww(pES, DI, v_); }' % (block, at + 1),
            'and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1')

_LOGIC = [('GFXRECT', 0x0165), ('GFXBLTMM', 0x0972), ('GFXBLTMP', 0x0C62), ('GFXBLTPM', 0x0F18), ('GFXBLTPP', 0x11B7)]
OVERRIDES = {(m, at): _logic('CODE_GFX', at) for m, at in _LOGIC}
# GFXBLTMP's mp_mask_patch: two nops (op 6) or not ax (F7 D0, op 2), written as a word
OVERRIDES[('GFXBLTMP', 0x0B81)] = ('if (rw(CODE_GFX, 0x0B81) == 0xD0F7) AX = (uint16_t)~AX;',
                                   'mp_mask_patch: nop nop, or not ax when the word is F7 D0')
OVERRIDES[('GFXBLTMP', 0x0B82)] = (';', 'the second nop of mp_mask_patch (part of not ax when patched)')
PATCH_OVERRIDDEN = {(0x0AB9, at) for _, at in _LOGIC} | {(0x0AB9, at + 1) for _, at in _LOGIC} | {(0x0AB9, 0x0B81), (0x0AB9, 0x0B82)}
HANDWRITTEN = {
    # the int 9 handler's install and remove: the platform's key events fill the table instead
    'JOYKEY': [(0x798A, 0x7AB4, 'sys/input.c: kb_install, kb_remove (and the handler, port_key)')],
}
