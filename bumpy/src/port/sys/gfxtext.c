/* gfxtext.c: GFXTEXT.ASM (segment 0AB9h, CODE_GFX, offsets 12B0h-16E2h) as readable C, M7: the
   translation (asm2c's src/port/x86/gfxtext.c) replaced by hand-written C, reached through
   sys/glue.c.

   The game's text: a proportional font drawn into a screen page. The far entries (reached from
   FARSTUBS's C-callable wrappers) set the font, the pen, the clip window, the page, the line
   height and the colours, measure characters and strings, and draw a character or a string.
   A character is built in _text_glyph_buf (16 rows of 8 bytes: for each 8-pixel column one byte
   per plane) by _text_char_planar and handed to SPRITES' _blit_desc_draw_far in a descriptor.
   _text_color_fns and _text_char_fns (DGROUP) hold handler offsets per _video_mode: modes 1, 2
   and 5 the planar routines, modes 0, 3 and 4 a bare retn.

   Font, as the code reads it: +0 first character, +1 last character, +2 the glyph's baseline
   offset (subtracted from the pen's y), +3 height, +4 spacing added to every width, +6 a table
   of big-endian word offsets (from the font's start) to the glyphs; a glyph is width, row count,
   first row, then the bitmap, (width+7)/8 bytes per row.

   Everything a caller or the screen can see is as the original leaves it: the registers, the
   flags the translation kept (each routine's last flag-setting instruction), every memory write
   in order, and the emulated stack: each push, and the return addresses of the internal calls
   (a near call pushes IP; a `push cs` / `call near ptr` to a far routine pushes CS and IP).
   Calls out (GFXMODE's _text_char_end_nop, SPRITES' _blit_desc_draw_far) go through the runtime
   with the translation's return addresses. No self-modifying code, no port I/O. */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG       0x0AB9
#define GFX_CS        ((uint16_t)(GFX_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG    ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* this module's routines (offsets in 0AB9h) */
#define OFF_TEXT_CHAR_W_FAR       0x12B0
#define OFF_TEXT_WIDEST_CHAR_FAR  0x12D5
#define OFF_TEXT_COLORS_SET_FAR   0x1311
#define OFF_FONT_SET_FAR          0x132B
#define OFF_TEXT_X_GET_FAR        0x1355
#define OFF_TEXT_Y_GET_FAR        0x1368
#define OFF_TEXT_RESET_FAR        0x137B
#define OFF_TEXT_PUTC_FAR         0x13BC
#define OFF_TEXT_PRINT_FAR        0x13EC
#define OFF_TEXT_PAGE_SET_FAR     0x1409
#define OFF_TEXT_WINDOW_SET_FAR   0x1422
#define OFF_TEXT_GOTO_FAR         0x1441
#define OFF_TEXT_LINE_H_SET_FAR   0x1458
#define OFF_TEXT_STR_W_FAR        0x146B
#define OFF_TEXT_GLYPH_BLIT       0x148E
#define OFF_FONT_GLYPH_PTR        0x14D3
#define OFF_TEXT_COLOR_CGA        0x14EE   /* retn */
#define OFF_TEXT_COLORS_PLANAR    0x14EF
#define OFF_TEXT_COLOR_TO_PLANES  0x14FF
#define OFF_TEXT_COLOR_MCGA       0x152E   /* retn */
#define OFF_TEXT_COLOR_TANDY      0x152F   /* retn */
#define OFF_TEXT_CLIP_TEST        0x1530
#define OFF_TEXT_GLYPH_BUF_CLEAR  0x155F
#define OFF_TEXT_GLYPH_SETUP      0x158E
#define OFF_TEXT_GLYPH_EDGE_MASK  0x15BD
#define OFF_TEXT_CHAR_CGA         0x1606   /* retn */
#define OFF_TEXT_CHAR_PLANAR      0x1607
#define OFF_TEXT_CHAR_MCGA        0x16E1   /* retn */
#define OFF_TEXT_CHAR_TANDY       0x16E2   /* retn */

/* the return addresses of the calls (IP after each) */
#define RET_WIDEST_CHAR_W     0x12F7
#define RET_CHAR_W_GLYPH_PTR  0x12C7
#define RET_COLORS_SET_FN     0x1325
#define RET_RESET_GOTO        0x138F
#define RET_RESET_WINDOW      0x139F
#define RET_RESET_PAGE        0x13A6
#define RET_RESET_LINE_H      0x13AC
#define RET_RESET_COLORS      0x13B6
#define RET_PUTC_CHAR_FN      0x13E6
#define RET_PRINT_PUTC        0x1400
#define RET_STR_W_CHAR_W      0x1481
#define RET_GLYPH_BLIT_DRAW   0x14D2
#define RET_PLANAR_FG         0x14F5
#define RET_PLANAR_BG         0x14FD
#define RET_SETUP_CLEAR       0x1591
#define RET_SETUP_GLYPH_PTR   0x1594
#define RET_CHAR_SETUP        0x160A
#define RET_CHAR_EDGE_MASK    0x1616
#define RET_CHAR_CLIP_TEST    0x16AB
#define RET_CHAR_GLYPH_BLIT   0x16DD
#define RET_CHAR_END_NOP      0x16E0

/* out of the module */
#define GFXMODE_CHAR_END_NOP  0x065F   /* _text_char_end_nop: a retn (near, 0AB9h) */
#define SPRITES_SEG           0x0CEC
#define SPRITES_BLIT_DESC_DRAW 0x2D15  /* _blit_desc_draw_far: DX:AX = descriptor */

/* DGROUP variables */
#define DG_SCREEN_PAGES       0x5415   /* _screen_pages: per page a far pointer (offset word) */
#define DG_SCREEN_PAGES_SEG   0x5417   /* ... and its segment word */
#define DG_VIDEO_MODE         0x541D
#define DG_TEXT_FONT          0x68A2   /* far pointer: offset, then segment */
#define DG_TEXT_FONT_SEG      0x68A4
#define DG_TEXT_FG_PLANES     0x68A6   /* 4 bytes: FFh per plane the foreground has */
#define DG_TEXT_BG_PLANES     0x68AE   /* the same for the background */
#define DG_TEXT_GLYPH_BUF     0x68B6   /* 128 bytes */
#define DG_TEXT_WIN_X0        0x6936
#define DG_TEXT_WIN_Y0        0x6938
#define DG_TEXT_WIN_X1        0x693A
#define DG_TEXT_WIN_Y1        0x693C
#define DG_TEXT_LINE_H        0x693E
#define DG_TEXT_PAGE          0x6940
#define DG_TEXT_X             0x6942
#define DG_TEXT_Y             0x6944
#define DG_TEXT_COLOR_FNS     0x6946   /* 6 handler offsets, by video mode */
#define DG_TEXT_CHAR_FNS      0x6952   /* 6 handler offsets, by video mode */
#define DG_PAGE_BLIT_REQ      0x695E   /* the blit descriptor */

/* the blit descriptor (BLITD.INC) */
#define BLITD_SRC             0x00
#define BLITD_DST             0x08
#define BLITD_SRC_STRIDE      0x0C
#define BLITD_DST_STRIDE      0x0E
#define BLITD_WIDTH           0x10
#define BLITD_ROWS            0x12
#define BLITD_SHIFT           0x16

/* the font header and a glyph */
#define FONT_FIRST_CHAR       0
#define FONT_LAST_CHAR        1
#define FONT_BASELINE         2
#define FONT_HEIGHT           3
#define FONT_SPACING          4
#define FONT_GLYPH_TABLE      6
#define GLYPH_WIDTH           0
#define GLYPH_ROWS            1
#define GLYPH_FIRST_ROW       2
#define GLYPH_HEADER_SIZE     3

#define LINE_H_EXTRA          2       /* _text_line_h = font height + 2 */
#define GLYPH_BUF_SIZE        0x80
#define GLYPH_BUF_ROW         8       /* bytes per buffer row */
#define PLANES                4
#define PAGE_ROW_BYTES        0x28    /* 40 bytes per page row */
#define GLYPH_BUF_STRIDE      2
#define TEXT_PEN_DEFAULT      0x0A
#define TEXT_WIN_X_MAX        0x13F
#define TEXT_WIN_Y_MAX        0xC7
#define TEXT_LINE_H_DEFAULT   8
#define TEXT_FG_DEFAULT       0x0F

uint32_t gfxtext_char_w_far(void);
uint32_t gfxtext_widest_char_far(void);
uint32_t gfxtext_colors_set_far(void);
uint32_t gfxtext_font_set_far(void);
uint32_t gfxtext_x_get_far(void);
uint32_t gfxtext_y_get_far(void);
uint32_t gfxtext_reset_far(void);
uint32_t gfxtext_putc_far(void);
uint32_t gfxtext_print_far(void);
uint32_t gfxtext_page_set_far(void);
uint32_t gfxtext_window_set_far(void);
uint32_t gfxtext_goto_far(void);
uint32_t gfxtext_line_h_set_far(void);
uint32_t gfxtext_str_w_far(void);
uint32_t gfxtext_glyph_blit(void);
uint32_t gfxtext_font_glyph_ptr(void);
uint32_t gfxtext_retn(void);
uint32_t gfxtext_colors_planar(void);
uint32_t gfxtext_color_to_planes(void);
uint32_t gfxtext_clip_test(void);
uint32_t gfxtext_glyph_buf_clear(void);
uint32_t gfxtext_glyph_setup(void);
uint32_t gfxtext_glyph_edge_mask(void);
uint32_t gfxtext_char_planar(void);

/* the near and far returns: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }
static void far_ret(void) { SP = (uint16_t)(SP + 4); }

/* the far entries' frame: push di, si, bp, ds, es ... pop es, ds, bp, si, di */
static void regs_save(void)
{
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
}

static void regs_restore(void)
{
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
}

/* the internal routines' frame: every general register and DS, ES */
static void all_save(void)
{
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    push16(BP);
    push16(DI);
    push16(SI);
    push16(asm_ds);
    push16(asm_es);
}

static void all_restore(void)
{
    SET_ES(pop16());
    SET_DS(pop16());
    SI = pop16();
    DI = pop16();
    BP = pop16();
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
}

/* DS = DGROUP (through BX, as most entries do); ES:DI = the font (_text_font's far pointer) */
static void font_load(void)
{
    DI = DG_TEXT_FONT;
    BX = rw(pDS, DI + 2);
    SET_ES(BX);
    DI = rw(pDS, DI);
}

/* a near call to one of this module's routines: push the return address, run it (it pops it) */
static uint32_t call_near(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(retip);
    c = fn();
    return c == ASM_RET ? 0 : c;
}

/* `push cs` / `call near ptr` to one of this module's far routines */
static uint32_t call_far(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(GFX_CS);
    push16(retip);
    c = fn();
    return c == ASM_RETF ? 0 : c;
}

/* the handler at 0AB9h:`off` of a per-mode table, called near; offsets that are not this
   module's handlers go through the runtime, as the translation's indirect call did */
static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    switch (off) {
    case OFF_TEXT_COLORS_PLANAR: return call_near(gfxtext_colors_planar, retip);
    case OFF_TEXT_CHAR_PLANAR:   return call_near(gfxtext_char_planar, retip);
    case OFF_TEXT_COLOR_CGA:
    case OFF_TEXT_COLOR_MCGA:
    case OFF_TEXT_COLOR_TANDY:
    case OFF_TEXT_CHAR_CGA:
    case OFF_TEXT_CHAR_MCGA:
    case OFF_TEXT_CHAR_TANDY:    return call_near(gfxtext_retn, retip);
    default:                     return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _text_char_w_far (12B0h): AL = character -> AX = its advance (glyph width + the font's
   spacing). No range check. Flags: the add's. */
uint32_t gfxtext_char_w_far(void)
{
    uint32_t c;
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    font_load();
    if ((c = call_near(gfxtext_font_glyph_ptr, RET_CHAR_W_GLYPH_PTR)) != 0) return c;
    AX = 0;
    AL = rb(pDS, SI + GLYPH_WIDTH);
    AL = add8(AL, rb(pES, DI + FONT_SPACING), 0);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_widest_char_far (12D5h): -> AL = the character with the largest advance, first..last
   inclusive; of equal advances the first wins. DH = the character tried, DL = the largest
   advance so far, CL = its character. */
uint32_t gfxtext_widest_char_far(void)
{
    uint32_t c;
    regs_save();
    DF = 0;
    BX = DGROUP_SEG;
    SET_DS(BX);
    font_load();
    DL = 0;
    AL = rb(pES, DI + FONT_FIRST_CHAR);
    CL = AL;
    for (;;) {
        DH = AL;
        if ((c = call_far(gfxtext_char_w_far, RET_WIDEST_CHAR_W)) != 0) return c;
        sub8(AL, DL, 0);
        if (!(CF || ZF)) {              /* wider: keep it */
            DL = AL;
            CL = DH;
        }
        AL = (uint8_t)(DH + 1);
        sub8(AL, rb(pES, DI + FONT_LAST_CHAR), 0);
        if (!(CF || ZF))
            break;
    }
    regs_restore();
    AL = CL;
    far_ret();
    return ASM_RETF;
}

/* _text_colors_set_far (1311h): AX = foreground, DX = background colour; through
   _text_color_fns[_video_mode]. */
uint32_t gfxtext_colors_set_far(void)
{
    uint32_t c;
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = (uint16_t)(BX << 1);
    if ((c = call_handler(rw(pDS, BX + DG_TEXT_COLOR_FNS), RET_COLORS_SET_FN)) != 0) return c;
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _font_set_far (132Bh): DX:AX = font -> _text_font; low byte of _text_line_h = height + 2. */
uint32_t gfxtext_font_set_far(void)
{
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    ww(pDS, DG_TEXT_FONT_SEG, DX);
    ww(pDS, DG_TEXT_FONT, AX);
    font_load();
    AL = rb(pES, DI + FONT_HEIGHT);
    AL = add8(AL, LINE_H_EXTRA, 0);
    wb(pDS, DG_TEXT_LINE_H, AL);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_x_get_far (1355h): -> AX = _text_x. */
uint32_t gfxtext_x_get_far(void)
{
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pDS, DG_TEXT_X);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_y_get_far (1368h): -> AX = _text_y. */
uint32_t gfxtext_y_get_far(void)
{
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pDS, DG_TEXT_Y);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_reset_far (137Bh): the defaults through the far entries: pen (10,10), window
   0,0-319,199, page 0, line height 8, colours 15 on 0. */
uint32_t gfxtext_reset_far(void)
{
    uint32_t c;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = TEXT_PEN_DEFAULT;
    DX = TEXT_PEN_DEFAULT;
    if ((c = call_far(gfxtext_goto_far, RET_RESET_GOTO)) != 0) return c;
    AX = 0;
    BX = 0;
    CX = TEXT_WIN_X_MAX;
    DX = TEXT_WIN_Y_MAX;
    if ((c = call_far(gfxtext_window_set_far, RET_RESET_WINDOW)) != 0) return c;
    BX = 0;
    if ((c = call_far(gfxtext_page_set_far, RET_RESET_PAGE)) != 0) return c;
    AL = TEXT_LINE_H_DEFAULT;
    if ((c = call_far(gfxtext_line_h_set_far, RET_RESET_LINE_H)) != 0) return c;
    AX = TEXT_FG_DEFAULT;
    DX = 0;
    if ((c = call_far(gfxtext_colors_set_far, RET_RESET_COLORS)) != 0) return c;
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_putc_far (13BCh): AL = character, drawn at the pen through _text_char_fns[_video_mode].
   Below the first character or at/above the last (jae: the last itself too): nothing. */
uint32_t gfxtext_putc_far(void)
{
    uint32_t c;
    regs_save();
    DF = 0;
    BX = DGROUP_SEG;
    SET_DS(BX);
    font_load();
    sub8(AL, rb(pES, DI + FONT_FIRST_CHAR), 0);
    if (!CF) {
        sub8(AL, rb(pES, DI + FONT_LAST_CHAR), 0);
        if (CF) {
            BX = rw(pDS, DG_VIDEO_MODE);
            BX = (uint16_t)(BX << 1);
            if ((c = call_handler(rw(pDS, BX + DG_TEXT_CHAR_FNS), RET_PUTC_CHAR_FN)) != 0)
                return c;
        }
    }
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_print_far (13ECh): DX:AX = zero-terminated string: _text_putc_far for each character. */
uint32_t gfxtext_print_far(void)
{
    uint32_t c;
    regs_save();
    DF = 0;
    SET_DS(DX);
    SI = AX;
    for (;;) {
        AL = rb(pDS, SI);
        sub8(AL, 0, 0);
        if (ZF)
            break;
        if ((c = call_far(gfxtext_putc_far, RET_PRINT_PUTC)) != 0) return c;
        SI = (uint16_t)(SI + 1);
    }
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_page_set_far (1409h): BX = page -> _text_page, unless above 1 (signed: a negative page
   is stored). */
uint32_t gfxtext_page_set_far(void)
{
    regs_save();
    sub16(BX, 1, 0);
    if (!(!ZF && SF == OF)) {
        AX = DGROUP_SEG;
        SET_DS(AX);
        ww(pDS, DG_TEXT_PAGE, BX);
    }
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_window_set_far (1422h): AX, BX = left, top; CX, DX = right, bottom -> the clip window. */
uint32_t gfxtext_window_set_far(void)
{
    regs_save();
    BP = DGROUP_SEG;
    SET_DS(BP);
    ww(pDS, DG_TEXT_WIN_X0, AX);
    ww(pDS, DG_TEXT_WIN_Y0, BX);
    ww(pDS, DG_TEXT_WIN_X1, CX);
    ww(pDS, DG_TEXT_WIN_Y1, DX);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_goto_far (1441h): AX = x, DX = y -> the pen (y written first). */
uint32_t gfxtext_goto_far(void)
{
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    ww(pDS, DG_TEXT_Y, DX);
    ww(pDS, DG_TEXT_X, AX);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_line_h_set_far (1458h): AL -> the low byte of _text_line_h. */
uint32_t gfxtext_line_h_set_far(void)
{
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    wb(pDS, DG_TEXT_LINE_H, AL);
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_str_w_far (146Bh): DX:AX = zero-terminated string -> AX = the sum of its advances
   (CX accumulates). */
uint32_t gfxtext_str_w_far(void)
{
    uint32_t c;
    regs_save();
    DF = 0;
    SET_DS(DX);
    SI = AX;
    CX = 0;
    for (;;) {
        AL = rb(pDS, SI);
        sub8(AL, 0, 0);
        if (ZF)
            break;
        if ((c = call_far(gfxtext_char_w_far, RET_STR_W_CHAR_W)) != 0) return c;
        CX = (uint16_t)(CX + AX);
        SI = (uint16_t)(SI + 1);
    }
    AX = CX;
    regs_restore();
    far_ret();
    return ASM_RETF;
}

/* _text_glyph_blit (148Eh, near): fills _page_blit_req and calls _blit_desc_draw_far. In: AX =
   byte offset in the page, BL, BH = source and destination strides, CL = width in bytes, CH =
   rows, DL = shift (x and 7), DS = DGROUP. BP ends as _text_page * 4, SI as the descriptor. */
uint32_t gfxtext_glyph_blit(void)
{
    uint32_t c;
    SI = DG_PAGE_BLIT_REQ;
    ww(pDS, SI + BLITD_SRC, DG_TEXT_GLYPH_BUF);
    ww(pDS, SI + BLITD_SRC + 2, asm_ds);
    BP = rw(pDS, DG_TEXT_PAGE);
    BP = (uint16_t)(BP << 2);
    AX = (uint16_t)(AX + rw(pDS, BP + DG_SCREEN_PAGES));
    ww(pDS, SI + BLITD_DST, AX);
    AX = rw(pDS, BP + DG_SCREEN_PAGES_SEG);
    ww(pDS, SI + BLITD_DST + 2, AX);
    AX = BL;
    ww(pDS, SI + BLITD_SRC_STRIDE, AX);
    AL = BH;
    ww(pDS, SI + BLITD_DST_STRIDE, AX);
    AL = CL;
    ww(pDS, SI + BLITD_WIDTH, AX);
    AL = CH;
    ww(pDS, SI + BLITD_ROWS, AX);
    wb(pDS, SI + BLITD_SHIFT, DL);
    DX = asm_ds;
    AX = SI;
    if ((c = asm_callf(ASM_JMP(SPRITES_SEG, SPRITES_BLIT_DESC_DRAW), GFX_CS, RET_GLYPH_BLIT_DRAW)) != 0)
        return c;
    near_ret();
    return ASM_RET;
}

/* _font_glyph_ptr (14D3h, near): AL = character, ES:DI = font -> DS:SI = its glyph (DS = the
   font's segment; the table's offsets are big-endian). AX, BX changed; flags: the last add's. */
uint32_t gfxtext_font_glyph_ptr(void)
{
    AL = (uint8_t)(AL - rb(pES, DI + FONT_FIRST_CHAR));
    AH = 0;
    AX = (uint16_t)(AX << 1);
    BX = asm_es;
    SET_DS(BX);
    SI = (uint16_t)(DI + FONT_GLYPH_TABLE);
    SI = (uint16_t)(SI + AX);
    AX = rw(pDS, SI);
    AX = (uint16_t)(AX << 8 | AX >> 8);
    AX = add16(AX, DI, 0);
    SI = AX;
    near_ret();
    return ASM_RET;
}

/* the handlers of modes 0, 3 and 4 (14EEh, 152Eh, 152Fh, 1606h, 16E1h, 16E2h): a retn */
uint32_t gfxtext_retn(void)
{
    near_ret();
    return ASM_RET;
}

/* _text_color_to_planes's work: DS:SI's four bytes = FFh for each set bit 0..3 of AX, else 0.
   Flags: the last test's (the je after the third byte's store tests the same flags). */
static void color_to_planes(void)
{
    ww(pDS, SI, 0);
    ww(pDS, SI + 2, 0);
    logic16((uint16_t)(AX & 1));
    if (!ZF) wb(pDS, SI, 0xFF);
    logic16((uint16_t)(AX & 2));
    if (!ZF) wb(pDS, SI + 1, 0xFF);
    logic16((uint16_t)(AX & 4));
    if (!ZF) wb(pDS, SI + 2, 0xFF);
    logic16((uint16_t)(AX & 8));
    if (!ZF) wb(pDS, SI + 3, 0xFF);
}

/* _text_color_to_planes (14FFh, near): AX = colour, DS:SI -> its four plane bytes */
uint32_t gfxtext_color_to_planes(void)
{
    color_to_planes();
    near_ret();
    return ASM_RET;
}

/* _text_colors_planar (14EFh, near; modes 1, 2, 5): AX -> _text_fg_planes, DX ->
   _text_bg_planes (AX = DX after). */
uint32_t gfxtext_colors_planar(void)
{
    uint32_t c;
    SI = DG_TEXT_FG_PLANES;
    if ((c = call_near(gfxtext_color_to_planes, RET_PLANAR_FG)) != 0) return c;
    SI = DG_TEXT_BG_PLANES;
    AX = DX;
    if ((c = call_near(gfxtext_color_to_planes, RET_PLANAR_BG)) != 0) return c;
    near_ret();
    return ASM_RET;
}

/* _text_clip_test (1530h, near): AX = x, DX = y, BH = width, BL = height, DS = DGROUP -> CF set
   if the box is not wholly inside the clip window (signed compares). AX, DX kept; the other
   flags are the last compare's (or the 8-bit add's, as the original leaves them). */
uint32_t gfxtext_clip_test(void)
{
    push16(AX);
    push16(DX);
    sub16(AX, rw(pDS, DG_TEXT_WIN_X0), 0);
    if (SF != OF) goto out;
    AL = add8(AL, BH, 0);                       /* AX = x + width - 1, the carry by hand */
    if (CF) AH = (uint8_t)(AH + 1);
    AX = (uint16_t)(AX - 1);
    sub16(AX, rw(pDS, DG_TEXT_WIN_X1), 0);
    if (!ZF && SF == OF) goto out;
    sub16(DX, rw(pDS, DG_TEXT_WIN_Y0), 0);
    if (SF != OF) goto out;
    DL = add8(DL, BL, 0);                       /* DX = y + height - 1 */
    if (CF) DH = (uint8_t)(DH + 1);
    DX = (uint16_t)(DX - 1);
    sub16(DX, rw(pDS, DG_TEXT_WIN_Y1), 0);
    if (!ZF && SF == OF) goto out;
    CF = 0;
    goto done;
out:
    CF = 1;
done:
    DX = pop16();
    AX = pop16();
    near_ret();
    return ASM_RET;
}

/* _text_glyph_buf_clear (155Fh, near): the 128 bytes of _text_glyph_buf = the background's
   four plane bytes, 32 times. All registers kept; flags: the last add's. */
uint32_t gfxtext_glyph_buf_clear(void)
{
    all_save();
    SI = DG_TEXT_BG_PLANES;
    DI = DG_TEXT_GLYPH_BUF;
    CX = GLYPH_BUF_SIZE / PLANES;
    do {
        AX = rw(pDS, SI);
        ww(pDS, DI, AX);
        AX = rw(pDS, SI + 2);
        ww(pDS, DI + 2, AX);
        DI = add16(DI, PLANES, 0);
    } while (--CX);
    all_restore();
    near_ret();
    return ASM_RET;
}

/* _text_glyph_setup (158Eh, near): AL = character, ES:DI = font. Clears the buffer, finds the
   glyph. Out: AL = font baseline (+2), BL = font height, BH = advance, CL = glyph width, DL =
   glyph rows, DH = first row, DS:SI = the bitmap, ES:DI = _text_glyph_buf (ES = DGROUP), BP =
   offset _text_fg_planes. */
uint32_t gfxtext_glyph_setup(void)
{
    uint32_t c;
    if ((c = call_near(gfxtext_glyph_buf_clear, RET_SETUP_CLEAR)) != 0) return c;
    if ((c = call_near(gfxtext_font_glyph_ptr, RET_SETUP_GLYPH_PTR)) != 0) return c;
    AL = rb(pES, DI + FONT_BASELINE);
    BL = rb(pES, DI + FONT_HEIGHT);
    BH = rb(pDS, SI + GLYPH_WIDTH);
    CL = BH;
    BH = (uint8_t)(BH + rb(pES, DI + FONT_SPACING));
    DL = rb(pDS, SI + GLYPH_ROWS);
    DH = rb(pDS, SI + GLYPH_FIRST_ROW);
    SI = add16(SI, GLYPH_HEADER_SIZE, 0);
    push16(asm_ds);
    BP = DGROUP_SEG;
    SET_DS(BP);
    SET_ES(BP);
    BP = DG_TEXT_FG_PLANES;
    DI = DG_TEXT_GLYPH_BUF;
    SET_DS(pop16());
    near_ret();
    return ASM_RET;
}

/* _text_glyph_edge_mask (15BDh, near): CL = glyph width, BH = advance, BL = rows, ES:DI =
   _text_glyph_buf. In 8-pixel column width/8, for BL rows, keeps the left (advance and 7)
   pixels of the four plane bytes; nothing if the advance is a multiple of 8. All registers
   kept. */
uint32_t gfxtext_glyph_edge_mask(void)
{
    all_save();
    CH = 0;
    CX = (uint16_t)((CX >> 3) << 2);
    DI = (uint16_t)(DI + CX);                   /* 4 plane bytes per 8-pixel column */
    CL = (uint8_t)(BH & 7);
    AL = logic8(0);
    if (CX) {
        do {                                    /* AL = the left CL bits set */
            CF = 1;
            AL = rcr8(AL, 1);
        } while (--CX);
        CX = PLANES;
        for (;;) {
            sub8(BL, 0, 0);
            if (ZF)
                break;
            BL = (uint8_t)(BL - 1);
            do {
                wb(pES, DI, (uint8_t)(rb(pES, DI) & AL));
                DI = (uint16_t)(DI + 1);
            } while (--CX);
            CX = PLANES;
            DI = (uint16_t)(DI - CX + GLYPH_BUF_ROW);
        }
    }
    all_restore();
    near_ret();
    return ASM_RET;
}

/* One bitmap byte (DS:SI) into the four plane bytes at ES:DI: where the foreground (ES:BP) has
   any plane, the glyph's bits are cleared in all planes and set in the foreground's; with no
   foreground plane at these bits they are cleared. Plane bytes 0, 1 are one word, 2, 3 the next. */
static void glyph_byte(void)
{
    AL = rb(pDS, SI);
    BL = AL;
    BH = AL;
    AX = (uint16_t)(rw(pES, BP) & BX);
    DX = AX;
    AX = (uint16_t)(rw(pES, BP + 2) & BX);
    DX = (uint16_t)(DX | AX);
    DH = (uint8_t)(DH | DL);
    DL = DH;
    DX = (uint16_t)~DX;
    sub16(DX, 0xFFFF, 0);
    if (!ZF) {
        AX = (uint16_t)(rw(pES, BP) & BX);
        ww(pES, DI, (uint16_t)(rw(pES, DI) & DX));
        ww(pES, DI, (uint16_t)(rw(pES, DI) | AX));
        AX = (uint16_t)(rw(pES, BP + 2) & BX);
        ww(pES, DI + 2, (uint16_t)(rw(pES, DI + 2) & DX));
        ww(pES, DI + 2, (uint16_t)(rw(pES, DI + 2) | AX));
    } else {
        BX = (uint16_t)~BX;
        ww(pES, DI, (uint16_t)(rw(pES, DI) & BX));
        ww(pES, DI + 2, (uint16_t)(rw(pES, DI + 2) & BX));
    }
}

/* _text_char_planar (1607h, near; modes 1, 2, 5): draws character AL at the pen: builds the
   glyph in _text_glyph_buf (background, edge mask, the bitmap rows), advances _text_x (8-bit
   add, the carry by hand), tests the box (x before the advance, y = _text_y - baseline, advance
   by font height) against the clip window and blits the buffer. A glyph of width 0: nothing,
   the pen not moved. Ends with GFXMODE's _text_char_end_nop. */
uint32_t gfxtext_char_planar(void)
{
    uint32_t c;
    if ((c = call_near(gfxtext_glyph_setup, RET_CHAR_SETUP)) != 0) return c;
    sub8(CL, 0, 0);
    if (!ZF) {
        push16(AX);                             /* the baseline, popped into DX below */
        if ((c = call_near(gfxtext_glyph_edge_mask, RET_CHAR_EDGE_MASK)) != 0) return c;
        AL = GLYPH_BUF_ROW;
        mul8(DH);                               /* to the glyph's first row */
        AH = 0;
        DI = (uint16_t)(DI + AX);
        CH = 0;
        CL = (uint8_t)(CL - 1);
        CX = (uint16_t)((CX >> 3) + 1);         /* bitmap bytes per row */
        DH = CL;
        push16(BX);
        for (;;) {
            sub8(DL, 0, 0);
            if (ZF)
                break;
            DL = (uint8_t)(DL - 1);
            push16(DI);
            push16(DX);
            do {
                glyph_byte();
                SI = (uint16_t)(SI + 1);
                DI = (uint16_t)(DI + PLANES);
            } while (--CX);
            DX = pop16();
            CL = DH;
            DI = pop16();
            DI = (uint16_t)(DI + GLYPH_BUF_ROW);
        }
        BX = pop16();
        AX = DGROUP_SEG;
        SET_DS(AX);
        DX = pop16();
        DH = 0;
        DX = (uint16_t)-DX;
        DX = (uint16_t)(DX + rw(pDS, DG_TEXT_Y));
        AX = rw(pDS, DG_TEXT_X);
        wb(pDS, DG_TEXT_X, add8(rb(pDS, DG_TEXT_X), BH, 0));
        if (CF)
            ww(pDS, DG_TEXT_X, (uint16_t)(rw(pDS, DG_TEXT_X) + 0x100));
        if ((c = call_near(gfxtext_clip_test, RET_CHAR_CLIP_TEST)) != 0) return c;
        if (!CF) {
            DX = (uint16_t)(DX << 3);
            CX = (uint16_t)((DX << 2) + DX);    /* y * 40: the row's offset in the page */
            DX = (uint16_t)(AX & 7);            /* the shift within the byte */
            AX = (uint16_t)((AX >> 3) + CX);    /* the byte offset in the page */
            BH = (uint8_t)((uint8_t)(BH - 1) >> 3);
            BH = (uint8_t)(BH + 1);
            CL = BH;                            /* width in bytes */
            CH = BL;                            /* rows: the font height */
            BL = GLYPH_BUF_STRIDE;
            BH = PAGE_ROW_BYTES;
            if ((c = call_near(gfxtext_glyph_blit, RET_CHAR_GLYPH_BLIT)) != 0) return c;
        }
    }
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_CHAR_END_NOP), RET_CHAR_END_NOP)) != 0) return c;
    near_ret();
    return ASM_RET;
}
