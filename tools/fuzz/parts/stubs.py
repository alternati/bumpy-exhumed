# ---- the stubs no session and no target reached ----
# Near stubs that pass their C arguments on to a far entry, and far stubs around JOYKEY's near
# routines, each run on the generator of the routine it calls (already a target): the C arguments
# are put on the stack the stub is entered with (the far entry's [bp+4..] become the near stub's
# [sp..]; a DX:AX pointer becomes the two words the stub reads). Compared: the registers, the flags
# where the callee's target compares them, memory, the stack below SP (each return address pushed),
# the port I/O. An earlier pass left them out on random arguments (fuzz_targets.py); with the
# callee's generator they run to their end on both sides.
_STB_SP = 0xFE00


def _stb_bp_near(gen):
    """the far entry's generator put its arguments at [bp+4] = STACK:FE04h: enter the near stub with
    SP there (the return address goes to FE02h, the stub's push bp to FE00h, its BP = FE00h)"""
    def g(rng, k):
        r, mem = gen(rng, k)
        r['esp'] = _STB_SP + 4
        return r, mem
    g.__doc__ = gen.__doc__
    return g


def _stb_dxax_near(gen):
    """the far entry's generator set DX:AX: the near stub reads them as its two stack words"""
    def g(rng, k):
        r, mem = gen(rng, k)
        r['esp'] = _STB_SP
        return r, mem + [(STACK * 16 + _STB_SP, struct.pack('<HH', r['eax'] & 0xFFFF, r['edx'] & 0xFFFF))]
    g.__doc__ = gen.__doc__
    return g


TARGETS += [
    # BLITSTUB -> SPRITES's far entries (fuzz_targets.py, _SPR_FAR), one target a video mode
    T('blitstub_blit_desc_draw_m%d' % _m, 0x0000, 0x93E2, 'near', _stb_dxax_near(_moded(g_spr_blit_desc, _m)),
      port='nearmode%d' % _m, regs=_SREGS, flags=(), stack=True, ports=True,
      what='_blit_desc_draw: the stub (DX:AX from the stack) and _blit_desc_draw_far, video mode %d' % _m)
    for _m in (1, 2)
] + [
    T('blitstub_sprite_list_draw_m%d' % _m, 0x0000, 0x93FC, 'near', _stb_bp_near(_moded(g_spr_list_draw, _m)),
      port='nearmode%d' % _m, regs=_SREGS, flags=(), stack=True, ports=True,
      what='_sprite_list_draw: the stub and _sprite_list_draw_far, video mode %d' % _m)
    for _m in (1, 2)
] + [
    T('blitstub_rect_show_m%d' % _m, 0x0000, 0x93F2, 'near', _stb_bp_near(_moded(g_spr_no_args, _m)),
      port='nearmode%d' % _m, regs=_SREGS, flags=(), stack=True, ports=True,
      what='_rect_show: the stub and _rect_show_far, video mode %d' % _m)
    for _m in (1, 2, 5)
] + [
    T('blitstub_sprite_list_prep', 0x0000, 0x941A, 'near', _stb_bp_near(g_spr_list_prep), regs=_SREGS, flags=(),
      stack=True, what='_sprite_list_prep: the stub and _sprite_list_prep_far'),
    # GFXSTUBS and FARSTUBS -> GFXMODE, GFXTEXT
    T('gfxstubs_rect_queue_add', 0x0000, 0x7BEA, 'near', _stb_dxax_near(g_gm_far), port='nearmode1', regs=_GM,
      stack=True, what='_rect_queue_add: the stub and _rect_queue_add_far (EGA)'),
    T('farstubs_text_str_w', 0x0000, 0x9854, 'near', _stb_dxax_near(g_text_str), regs=_TREGS, flags=(), ports=True,
      stack=True, what='_text_str_w: the stub and _text_str_w_far'),
    # GFXSTUBS and FARSTUBS -> JOYKEY: far entries, a near call, retf
    T('gfxstubs_key_test_retf', 0x0000, 0x7BFA, 'far', g_key_test, regs=_JREGS, stack=True,
      what='_key_test_retf: _key_test (AX = keytab[AL & 7Fh]), retf'),
    T('gfxstubs_kbd_flush_retf', 0x0000, 0x7BFE, 'far', lambda rng, k: (base_regs(rng), []), regs=_JREGS, stack=True,
      what='_kbd_flush_retf: _kbd_flush, retf'),
    T('farstubs_key_test_far', 0x0000, 0x97AA, 'far', g_key_test, regs=_JREGS, stack=True,
      what='_key_test_far: _key_test, retf'),
    T('farstubs_kbd_flush_far', 0x0000, 0x97AE, 'far', lambda rng, k: (base_regs(rng), []), regs=_JREGS, stack=True,
      what='_kbd_flush_far: _kbd_flush, retf'),
] + [
    # MUSIC's second blit wrapper -> GFXBLTMP's far entry
    T('music_blit_mp_wrap_m%d' % _m, 0x0000, 0x80BC, 'near', _stb_dxax_near(_bltmp_far(_m)), port='nearmode%d' % _m,
      regs=_BLTMP_REGS, flags=_BLTMP_FLAGS, ports=True, stack=True,
      what='blit_mem_to_page (the wrapper): _blit_mem_to_page_far on the stack argument, video mode %d' % _m)
    for _m in (1, 2)
]


# GFXRECT's near entries, which the port's C reaches only through its own bodies (_rect_fill_far's
# mode handler, the op handlers' row loops), entered through their glue rows here:
# _rect_fill_planar with the request as _rect_fill_far leaves it (a whole page's size, source kind
# none, destination kind page; ES:DI = the request, DS = DGROUP), in modes 1 and 2; _fill_plane_store
# and _fill_plane_and on a rectangle of the scratch (ES:DI, AX the pattern, _blt_w 1-40 bytes,
# _blt_h 0-24 rows, _blt_dst_stride 40-80: a width of one byte runs the `and` loop 65536 words,
# within ES). The op entries patch the code segment: not compared, nor DGROUP (as rect_fill_far).
def _stb_rect_planar(mode):
    def g(rng, k):
        r, mem = g_rect_fill(rng, k)
        req = bytearray(mem[0][1])
        struct.pack_into('<HH', req, 0x18, 0x14, 0x19)
        r['es'] = SCRATCH; r['edi'] = (r['edi'] & ~0xFFFF) | 0x0100; r['ds'] = DGROUP
        return r, [(mem[0][0], bytes(req))] + mem[1:-1] + [(DGROUP * 16 + _BLT_VARS, b'\x02\x01'),
                                                          (DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode))]
    return g


def _stb_fill_rows(rng, k):
    r = base_regs(rng)
    r['es'] = SCRATCH; setw(r, 'di', rng.randrange(0x2000, 0x6000))
    w = rng.choice((1, 2, 3, rng.randrange(1, 41)))
    blt = struct.pack('<HHHH', rng.randrange(40, 81), 0, w, rng.choice((0, 1, rng.randrange(0, 25))))
    return r, [(DGROUP * 16 + 0x5429, blt[:2]), (DGROUP * 16 + 0x5431, blt[4:]),
               (SCRATCH * 16 + 0x2000, bytes(rng.getrandbits(8) for _ in range(0x8000)))]


def _stb_pal_vga(mode):
    def g(rng, k):
        r, mem = g_pal_near(rng, k)
        return r, mem + [(DGROUP * 16 + VIDEO_MODE, struct.pack('<H', mode))]
    return g


_STB_GR = ('eax', 'ebx', 'ecx', 'edx', 'esp', 'ds', 'es', 'esi', 'edi', 'ebp')
TARGETS += [
    T('gfxrect_fill_planar_m%d' % _m, GFX, 0x0000, 'near', _stb_rect_planar(_m), port='nearmode%d' % _m, regs=_STB_GR,
      flags=(), ports=True, ignore=_DG + _GFXSEG,
      what='_rect_fill_planar, video mode %d: the page bytes, the registers, the sequencer and graphics writes' % _m)
    for _m in (1, 2)
] + [
    T('gfxrect_fill_plane_store', GFX, 0x0047, 'near', _stb_fill_rows, regs=_STB_GR, stack=True,
      what='_fill_plane_store: AX stored over the rows, DI kept, the flags of the last row test'),
    T('gfxrect_fill_plane_and', GFX, 0x00E4, 'near', _stb_fill_rows, regs=_STB_GR, stack=True,
      what='_fill_plane_and: the rows and-ed with AX, DI kept, the flags of the last row test'),
] + [
    # GFXMODE's _palette_store_vga: its _video_mode read is DGROUP's own byte (2: VGA; 5: 256 colours, 48 bytes on)
    T('gfxmode_palette_store_vga_m%d' % _m, GFX, 0x0620, 'near', _stb_pal_vga(_m), port='nearmode%d' % _m, regs=_GM, stack=True,
      what='_palette_store_vga, video mode %d: the 48 bytes copied into record BX, DS, ES, SI, DI' % _m)
    for _m in (2, 5)
]


# JOYKEY's _key_wait_down(scan): loops on _key_test until the key is down. The key table as
# g_key_down makes it, with the key waited for down (any nonzero byte), so the loop ends: one turn.
def _stb_key_wait(rng, k):
    scan = rng.getrandbits(16)
    r, mem = _near_args(rng, scan)
    return r, mem + _jk_state(rng)[0] + [(DGROUP * 16 + _JK_KEYTAB + (scan & 0x7F), bytes((rng.randrange(1, 256),)))]


TARGETS += [
    T('joykey_key_wait_down', 0x0000, 0x7AD5, 'near', _stb_key_wait, regs=_JREGS, stack=True,
      what='_key_wait_down(scan): the frame, _key_test until the key is down (it is), the flags of the last test'),
]
