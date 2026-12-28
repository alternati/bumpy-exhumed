/* gfxmode.c: GFXMODE.ASM (segment 0AB9h, offsets 01C0h-06E0h) as readable C, M7: the translation
   (asm2c's src/port/x86/gfxmode.c, now gone) replaced by hand-written C; the module is out of
   src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   The video mode routines and the shared helpers of the graphics driver. The far entries (called
   from GFXSTUBS' near wrappers) set the mode, the screen pages, the palettes, flip the shown page,
   keep the queue of rectangles and run the start-up video menu (F2 EGA, F3 VGA). The near helpers
   serve the fill and blit modules: _blt_setup (request block -> _blt_* variables), _blt_set_ptrs
   (source and destination pointers), _fill_plane_pattern, _vga_regs_load. Per-mode work goes
   through the jump tables in DGROUP indexed by _video_mode; the handlers they name are run here
   (a table call pushes the original's return address), and an offset that is none of them goes
   through the runtime, as the translation's call or jump did.

   Everything a caller, the screen or the card can see is as the original leaves it: the
   registers, the flags of the last instruction that set them (the helpers the translation kept:
   sub16, shr16, add16, logic8 ...), every memory write in order, every port access and BIOS/DOS
   interrupt, and the emulated stack (each push, including the return addresses of internal
   calls). GFXMODE writes nothing into its code (no self-modifying code). */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define GFX_CS              ((uint16_t)(GFX_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* routines of other modules */
#define FAR_DOSMEM_ALLOC    ASM_JMP(0x0CD5, 0x0000)   /* _dosmem_alloc_far */
#define FAR_FARPTR_NORM     ASM_JMP(0x0CDA, 0x0089)   /* _farptr_norm_far: DX:AX = ES:DI normalised */
#define FAR_KEY_TEST        ASM_JMP(0x0000, 0x7BFA)   /* _key_test_retf: AL = scan code, ZF clear if down */

/* this module's offsets (entries, and the handlers the jump tables hold) */
#define OFF_MODE_SET_CGA      0x020E
#define OFF_MODESET_DONE      0x0215
#define OFF_PAGE_INIT_CGA     0x0268
#define OFF_PAGE_INIT_TANDY   0x0293
#define OFF_PAGE_FLIP_CGA     0x0379
#define OFF_PGFLIP_DONE       0x037E
#define OFF_RECT_XSHIFT_CGA   0x03D6
#define OFF_RQADD_SCALE_SET   0x03DB
#define OFF_PALETTE_ENTRY_OFS 0x05B6
#define OFF_PALOFS_MODE5_NOP  0x05CE
#define OFF_PALETTE_STORE_EGA 0x0606
#define OFF_PALETTE_STORE_VGA 0x0620
#define OFF_PALETTE_APPLY_EGA 0x0662
#define OFF_PALETTE_APPLY_VGA 0x0677
#define OFF_PAGE_FLIP_CRTC    0x06C1

/* return addresses of the internal calls (the byte after each call) */
#define RET_PAL_STORE_JT      0x01F8
#define RET_PAGE_INIT_NOP     0x0285
#define RET_DOSMEM_ALLOC      0x029F
#define RET_PAL_SHOW_JT       0x02C8
#define RET_KEY_TEST_F2       0x031D
#define RET_KEY_TEST_F3       0x0326
#define RET_PAGE_FLIP_CRTC    0x037C
#define RET_NORM_SRC          0x0570
#define RET_NORM_DST          0x05AC
#define RET_ENTRY_OFS_STORE_EGA 0x0612
#define RET_ENTRY_OFS_STORE_VGA 0x062C
#define RET_ENTRY_OFS_APPLY_EGA 0x066A
#define RET_ENTRY_OFS_APPLY_VGA 0x067F

/* DGROUP variables */
#define DG_MENU_TITLE_STR    0x529C
#define DG_MENU_MODE_STRS    0x52B4
#define DG_G_530E            0x530E   /* set to 40h by the menu, never read */
#define DG_G_530F            0x530F   /* [bx+_g_530F], bx = 1: _rect_queue_cnt */
#define DG_RECT_QUEUE_CNT    0x5310
#define DG_PALETTE_TABLE     0x5311   /* far pointer (offset, then segment) */
#define DG_PALETTE_TABLE_SEG 0x5313
#define DG_RECT_QUEUE        0x5315
#define DG_SCREEN_PAGES      0x5415
#define DG_VIDEO_MODE        0x541D
#define DG_BLT_SRC_KIND      0x541F
#define DG_BLT_DST_KIND      0x5420
#define DG_BLT_DST_X         0x5421
#define DG_BLT_SRC_X         0x5423
#define DG_BLT_DST_H         0x5425
#define DG_BLT_SRC_H         0x5427
#define DG_BLT_DST_STRIDE    0x5429
#define DG_BLT_SRC_STRIDE    0x542B
#define DG_BLT_DST_Y         0x542D
#define DG_BLT_SRC_Y         0x542F
#define DG_BLT_W             0x5431
#define DG_BLT_H             0x5433
#define DG_PAL_STORE_JT      0x5435
#define DG_PAL_SHOW_JT       0x5441
#define DG_MODE_SET_JT       0x545D
#define DG_PAGE_INIT_JT      0x5469
#define DG_PAGE_FLIP_JT      0x5475
#define DG_RECT_XSHIFT_JT    0x5481
#define DG_MODE_AVAIL        0x548B

/* the request block (BLTREQ.INC) */
#define BLTREQ_SRC_PAGE   0x00
#define BLTREQ_SRC_PTR    0x02
#define BLTREQ_SRC_X      0x06
#define BLTREQ_SRC_Y      0x08
#define BLTREQ_SRC_W      0x0A
#define BLTREQ_SRC_H      0x0C
#define BLTREQ_DST_PAGE   0x0E
#define BLTREQ_DST_PTR    0x10
#define BLTREQ_DST_X      0x14
#define BLTREQ_DST_Y      0x16
#define BLTREQ_DST_W      0x18
#define BLTREQ_DST_H      0x1A
#define BLTREQ_OP         0x1C
#define BLTREQ_W          0x1E
#define BLTREQ_H          0x20
#define BLTREQ_COLOR0     0x22
#define BLTREQ_SRC_SKIP   0x26

#define BLTOP_SRC_SKIP      0x0100
#define BLTOP_SRC_X_BYTE    0x0200
#define BLTOP_DST_X_BYTE    0x0400
#define BLTOP_SRC_SKIP_CLR  0x00FE   /* the original's and mask: clears the high byte and bit 0 */

#define BLT_KIND_PAGE       1
#define BLT_KIND_NONE       2
#define PAGE_WIDTH_WORDS    0x14
#define PAGE_HEIGHT_ROWS    0x19
#define LINES_PER_ROW       8
#define RQ_PAGE_SCALE       0x100    /* the queue's per-page part: (page - 1) * 256 */

/* palette records (99 bytes each) */
#define PALREC_EGA_REGS     0x23
#define PALREC_VGA_RGB      0x33
#define PAL_EGA_WORDS       8
#define PAL_VGA_WORDS       0x18
#define PAL_VGA256_SKIP     48

/* video modes, BIOS and DOS */
#define VMODE_EGA           1
#define VMODE_VGA           2
#define VMODE_VGA256        5
#define MENU_MODE_COUNT     6
#define MENU_LINE_SIZE      0x0F
#define MENU_TITLE_POS      0x0101   /* row 1, column 1 */
#define MENU_LINES_POS      0x0A21   /* row 10, column 33 */
#define MENU_G_530E_VALUE   0x40
#define SCAN_F2             0x3C
#define SCAN_F3             0x3D
#define INT_VIDEO           0x10
#define INT_DOS             0x21
#define VID_MODE_TEXT80     0x0002
#define VID_MODE_EGA320     0x000D
#define VID_SET_CURSOR      0x02
#define VID_SET_ALL_PALETTE 0x1002
#define DOS_PRINT_STRING    0x09
#define SEG_VIDEO           0xA000
#define SEG_VIDEO_PAGE1     0xA200
#define SEG_VIDEO_PAGE1_256 0xA400

/* VGA ports */
#define PORT_SEQ_INDEX       0x3C4
#define PORT_DAC_WRITE_INDEX 0x3C8
#define PORT_GC_INDEX        0x3CE
#define PORT_CRTC_INDEX      0x3D4
#define CRTC_START_HIGH      0x0C
#define CRTC_PAGE_BIT        0x20
#define GC_REG_WORDS         7
#define DAC_COLOURS_HALF     8
#define DAC_SECOND_INDEX     0x10

uint32_t gfxmode_gfx_nop_far(void);
uint32_t gfxmode_rect_queue_clear_far(void);
uint32_t gfxmode_palette_store_far(void);
uint32_t gfxmode_gfx_mode_set_far(void);
uint32_t gfxmode_palette_table_set_far(void);
uint32_t gfxmode_screen_pages_init_far(void);
uint32_t gfxmode_palette_apply_far(void);
uint32_t gfxmode_video_menu_far(void);
uint32_t gfxmode_page_flip_far(void);
uint32_t gfxmode_rect_queue_add_far(void);
uint32_t gfxmode_blt_setup(void);
uint32_t gfxmode_blt_set_ptrs(void);
uint32_t gfxmode_palette_entry_ofs(void);
uint32_t gfxmode_fill_plane_pattern(void);
uint32_t gfxmode_palette_store_ega(void);
uint32_t gfxmode_palette_store_vga(void);
uint32_t gfxmode_vga_regs_load(void);
uint32_t gfxmode_palette_apply_ega(void);
uint32_t gfxmode_palette_apply_vga(void);
uint32_t gfxmode_page_flip_crtc(void);
uint32_t gfxmode_retn(void);

/* the near return of a routine: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

/* the far entries' frame: push di, si, bp, ds, es ... pop them, retf */
static void save_regs(void)
{
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
}

static uint32_t restore_retf(void)
{
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* the bare retn bytes of the module, which the tables (and GFXTEXT, _text_char_end_nop) name */
static int is_bare_retn(uint16_t off)
{
    switch (off) {
    case 0x05CD: case 0x05CE: case 0x0604: case 0x0605: case 0x064B: case 0x064C:
    case 0x065E: case 0x065F: case 0x0660: case 0x0661: case 0x06BD: case 0x06BE:
    case 0x06BF: case 0x06C0: case 0x06DE: case 0x06DF: case 0x06E0:
        return 1;
    default:
        return 0;
    }
}

/* AX times the power of two in *reg (CX or BX), the original's loop: push reg; shr reg,1 until 0,
   one shl ax per halving; pop reg. The flags are those of the last shr. */
static void scale_by(uint16_t *reg)
{
    push16(*reg);
    for (;;) {
        *reg = shr16(*reg, 1);
        if (ZF)
            break;
        AX = (uint16_t)(AX << 1);
    }
    *reg = pop16();
}

static void palette_entry_ofs_body(void);
static void palette_store_ega_body(void);
static void palette_store_vga_body(void);
static void palette_apply_ega_body(void);
static void palette_apply_vga_body(void);
static void page_flip_crtc_body(void);

/* `call word ptr [table]`: the handler at 0AB9h:`off` as a near call returning to `retip` */
static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    if (is_bare_retn(off)) {
        push16(retip);
        near_ret();
        return 0;
    }
    switch (off) {
    case OFF_PALETTE_STORE_EGA: push16(retip); palette_store_ega_body(); return 0;
    case OFF_PALETTE_STORE_VGA: push16(retip); palette_store_vga_body(); return 0;
    case OFF_PALETTE_APPLY_EGA: push16(retip); palette_apply_ega_body(); return 0;
    case OFF_PALETTE_APPLY_VGA: push16(retip); palette_apply_vga_body(); return 0;
    default: return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _gfx_nop_far (01C0h): a far ret and nothing else */
uint32_t gfxmode_gfx_nop_far(void)
{
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _rect_queue_clear_far (01C1h): BX = page (only 1 is accepted): empties that page's queue */
uint32_t gfxmode_rect_queue_clear_far(void)
{
    save_regs();
    sub16(BX, 0, 0);
    if (ZF)
        return restore_retf();
    sub16(BX, 1, 0);
    if (!ZF && SF == OF)                         /* jg: above page 1 */
        return restore_retf();
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = dec16(BX);
    wb(pDS, BX + DG_RECT_QUEUE_CNT, 0);
    return restore_retf();
}

/* _palette_store_far (01E1h): DX:AX = source record, BX = slot; the store for _video_mode
   through _pal_store_jt */
uint32_t gfxmode_palette_store_far(void)
{
    uint32_t c;
    save_regs();
    BP = DGROUP_SEG;
    SET_DS(BP);
    SET_ES(BP);
    BP = rw(pDS, DG_VIDEO_MODE);
    BP = (uint16_t)(BP << 1);
    if ((c = call_handler(rw(pDS, BP + DG_PAL_STORE_JT), RET_PAL_STORE_JT)) != 0) return c;
    return restore_retf();
}

/* _gfx_mode_set_far (01FFh): modes 0, 1, 2: BIOS mode 0Dh (320x200, 16 colours); 3, 4, 5:
   nothing. _video_mode is read through the caller's DS. */
uint32_t gfxmode_gfx_mode_set_far(void)
{
    uint16_t target;
    save_regs();
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = shl16(BX, 1);
    target = rw(pDS, BX + DG_MODE_SET_JT);
    switch (target) {
    case OFF_MODE_SET_CGA:
        AX = VID_MODE_EGA320;
        asm_int(INT_VIDEO);
        /* fall through */
    case OFF_MODESET_DONE:
        return restore_retf();
    default:
        return ASM_JMP(GFX_SEG, target);
    }
}

/* _palette_table_set_far (021Bh): DX:AX = far pointer to the palette records */
uint32_t gfxmode_palette_table_set_far(void)
{
    save_regs();
    BX = DGROUP_SEG;
    SET_DS(BX);
    ww(pDS, DG_PALETTE_TABLE_SEG, DX);
    ww(pDS, DG_PALETTE_TABLE, AX);
    return restore_retf();
}

/* _screen_pages_init_far (0232h): CL = number of pages (1 or 2; the test is a signed jg).
   Empties the rectangle queue, then sets _screen_pages for _video_mode: modes 0, 1, 2, 5 point
   at video memory (page 1 at A200h, A400h in mode 5); modes 3, 4 allocate CL - 1 pages. */
uint32_t gfxmode_screen_pages_init_far(void)
{
    uint32_t c;
    uint16_t target;
    save_regs();
    sub8(CL, 0, 0);
    if (ZF)
        return restore_retf();
    sub8(CL, 2, 0);
    if (!ZF && SF == OF)
        return restore_retf();
    AX = DGROUP_SEG;
    SET_DS(AX);
    SET_ES(AX);
    push16(CX);
    DI = DG_RECT_QUEUE_CNT;
    CX = 1;
    DF = 0;
    AL = 0;
    while (CX) {                                 /* rep stosb: _rect_queue_cnt = 0 */
        wb(pES, DI, AL);
        DI = (uint16_t)(DI + STEP(1));
        CX--;
    }
    CX = pop16();
    SI = DG_SCREEN_PAGES;
    CH = 0;
    CL = (uint8_t)(CL - 1);
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = shl16(BX, 1);
    target = rw(pDS, BX + DG_PAGE_INIT_JT);
    switch (target) {
    case OFF_PAGE_INIT_CGA:
        ww(pDS, SI + 2, SEG_VIDEO);
        ww(pDS, SI, 0);
        sub16(rw(pDS, DG_VIDEO_MODE), VMODE_VGA256, 0);
        if (!ZF) {
            ww(pDS, SI + 6, SEG_VIDEO_PAGE1);
            ww(pDS, SI + 4, 0);
        } else {
            ww(pDS, SI + 6, SEG_VIDEO_PAGE1_256);
            ww(pDS, SI + 4, 0);
            push16(RET_PAGE_INIT_NOP);           /* call palofs_mode5_nop: a retn */
            near_ret();
        }
        return restore_retf();
    case OFF_PAGE_INIT_TANDY:
        sub8(CL, 1, 0);
        if (SF != OF)                            /* jl */
            return restore_retf();
        do {
            push16(AX);
            push16(DX);
            if ((c = asm_callf(FAR_DOSMEM_ALLOC, GFX_CS, RET_DOSMEM_ALLOC)) != 0) return c;
            ww(pDS, SI + 2, DX);
            ww(pDS, SI, AX);
            SI = add16(SI, 4, 0);
            DX = pop16();
            AX = pop16();
        } while (--CX);
        return restore_retf();
    default:
        return ASM_JMP(GFX_SEG, target);
    }
}

/* _palette_apply_far (02B1h): BX = slot; sends that palette to the card through _pal_show_jt */
uint32_t gfxmode_palette_apply_far(void)
{
    uint32_t c;
    save_regs();
    AX = DGROUP_SEG;
    SET_DS(AX);
    SET_ES(AX);
    BP = rw(pDS, DG_VIDEO_MODE);
    BP = (uint16_t)(BP << 1);
    if ((c = call_handler(rw(pDS, BP + DG_PAL_SHOW_JT), RET_PAL_SHOW_JT)) != 0) return c;
    return restore_retf();
}

/* _video_menu_far (02CEh): the start-up menu. Text mode 2, the title at row 1, column 1, from
   row 10, column 33 the line of each mode whose _mode_avail byte is 1; then waits for F2
   (_video_mode = 1, EGA) or F3 (2, VGA). The dead call to _kbd_flush_retf is left out. */
uint32_t gfxmode_video_menu_far(void)
{
    uint32_t c;
    save_regs();
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = VID_MODE_TEXT80;
    asm_int(INT_VIDEO);
    SI = DG_MENU_TITLE_STR;
    BH = 0;
    DX = MENU_TITLE_POS;
    AH = VID_SET_CURSOR;
    asm_int(INT_VIDEO);
    AH = DOS_PRINT_STRING;
    DX = SI;
    asm_int(INT_DOS);
    SI = DG_MENU_MODE_STRS;
    DI = DG_MODE_AVAIL;
    BH = 0;
    CX = MENU_MODE_COUNT;
    DX = MENU_LINES_POS;
    do {
        sub8(rb(pDS, DI), 1, 0);
        if (ZF) {
            AH = VID_SET_CURSOR;
            asm_int(INT_VIDEO);
            push16(DX);
            AH = DOS_PRINT_STRING;
            DX = SI;
            asm_int(INT_DOS);
            DX = pop16();
            DH = (uint8_t)(DH + 1);
        }
        SI = (uint16_t)(SI + MENU_LINE_SIZE);
        DI = (uint16_t)(DI + 1);
    } while (--CX);
    for (;;) {
        AL = SCAN_F2;
        if ((c = asm_callf(FAR_KEY_TEST, GFX_CS, RET_KEY_TEST_F2)) != 0) return c;
        if (!ZF) {
            ww(pDS, DG_VIDEO_MODE, VMODE_EGA);
            break;
        }
        AL = SCAN_F3;
        if ((c = asm_callf(FAR_KEY_TEST, GFX_CS, RET_KEY_TEST_F3)) != 0) return c;
        if (!ZF) {
            ww(pDS, DG_VIDEO_MODE, VMODE_VGA);
            break;
        }
    }
    ww(pDS, DG_G_530E, MENU_G_530E_VALUE);
    return restore_retf();
}

/* _page_flip_far (0351h): BX = page (only 1). Takes the page's rectangle count into CX and
   zeroes it; modes 0, 1, 2, 5 then swap the shown and the drawn page (_page_flip_crtc). */
uint32_t gfxmode_page_flip_far(void)
{
    uint16_t target;
    uint8_t t;
    save_regs();
    sub16(BX, 0, 0);
    if (ZF)
        return restore_retf();
    sub16(BX, 1, 0);
    if (!ZF && SF == OF)
        return restore_retf();
    AX = DGROUP_SEG;
    SET_DS(AX);
    CX = 0;
    t = rb(pDS, BX + DG_G_530F);                 /* xchg cl,[bx+_g_530F]: _rect_queue_cnt */
    wb(pDS, BX + DG_G_530F, CL);
    CL = t;
    SI = DG_SCREEN_PAGES;
    BP = rw(pDS, DG_VIDEO_MODE);
    BP = shl16(BP, 1);
    target = rw(pDS, BP + DG_PAGE_FLIP_JT);
    switch (target) {
    case OFF_PAGE_FLIP_CGA:
        push16(RET_PAGE_FLIP_CRTC);
        page_flip_crtc_body();
        /* fall through */
    case OFF_PGFLIP_DONE:
        return restore_retf();
    default:
        return ASM_JMP(GFX_SEG, target);
    }
}

/* _rect_queue_add_far (0384h): DX:AX -> page (only 1), x, y, w, h. Appends x and w times the
   mode's scale (2 for modes 0-2), y and h times 8, as 8 bytes, to the page's queue. */
uint32_t gfxmode_rect_queue_add_far(void)
{
    uint16_t target;
    save_regs();
    BX = DGROUP_SEG;
    SET_DS(BX);
    SET_ES(DX);
    DI = AX;
    SI = DG_RECT_QUEUE;
    BX = rw(pES, DI);
    sub16(BX, 0, 0);
    if (ZF)
        return restore_retf();
    sub16(BX, 1, 0);
    if (!ZF && SF == OF)
        return restore_retf();
    BX = (uint16_t)(BX - 1);
    AX = BX;
    DX = RQ_PAGE_SCALE;
    scale_by(&DX);                               /* the page's part of the queue */
    SI = (uint16_t)(SI + AX);
    AX = 0;
    AL = rb(pDS, BX + DG_RECT_QUEUE_CNT);
    AX = (uint16_t)(AX << 3);                    /* 8 bytes per entry */
    SI = (uint16_t)(SI + AX);
    wb(pDS, BX + DG_RECT_QUEUE_CNT, (uint8_t)(rb(pDS, BX + DG_RECT_QUEUE_CNT) + 1));
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = shl16(BX, 1);
    target = rw(pDS, BX + DG_RECT_XSHIFT_JT);
    switch (target) {
    case OFF_RECT_XSHIFT_CGA:
        BX = 2;
        /* fall through */
    case OFF_RQADD_SCALE_SET:                    /* BX = the x scale (left as mode * 2 for 3, 4) */
        AX = rw(pES, DI + 2);
        scale_by(&BX);
        ww(pDS, SI, AX);                         /* x */
        AX = rw(pES, DI + 6);
        scale_by(&BX);
        ww(pDS, SI + 4, AX);                     /* w */
        BX = LINES_PER_ROW;
        AX = rw(pES, DI + 4);
        scale_by(&BX);
        ww(pDS, SI + 2, AX);                     /* y */
        AX = rw(pES, DI + 8);
        scale_by(&BX);
        ww(pDS, SI + 6, AX);                     /* h */
        return restore_retf();
    default:
        return ASM_JMP(GFX_SEG, target);
    }
}

/* The page width or height when the kind is a screen page, else the request's field */
static uint16_t page_or_field(uint16_t kind_var, uint16_t page_value, uint16_t field)
{
    AX = page_value;
    sub8(rb(pDS, kind_var), BLT_KIND_PAGE, 0);
    if (!ZF)
        AX = rw(pES, DI + field);
    return AX;
}

/* _blt_setup (0427h, near): converts the request block at ES:DI into the _blt_* variables.
   CX = the x scale (2: 16-pixel words to bytes); y and heights times 8. The op's flag bits 200h,
   400h and 100h are applied and cleared. DS = DGROUP. */
uint32_t gfxmode_blt_setup(void)
{
    AX = rw(pES, DI + BLTREQ_SRC_X);
    scale_by(&CX);
    logic16((uint16_t)(rw(pES, DI + BLTREQ_OP) & BLTOP_SRC_X_BYTE));
    if (!ZF) {
        AX = (uint16_t)(AX + 1);
        ww(pES, DI + BLTREQ_OP, (uint16_t)(rw(pES, DI + BLTREQ_OP) & ~BLTOP_SRC_X_BYTE));
    }
    ww(pDS, DG_BLT_SRC_X, AX);
    page_or_field(DG_BLT_SRC_KIND, PAGE_WIDTH_WORDS, BLTREQ_SRC_W);
    scale_by(&CX);
    ww(pDS, DG_BLT_SRC_STRIDE, AX);

    AX = rw(pES, DI + BLTREQ_DST_X);
    scale_by(&CX);
    logic16((uint16_t)(rw(pES, DI + BLTREQ_OP) & BLTOP_DST_X_BYTE));
    if (!ZF) {
        AX = (uint16_t)(AX + 1);
        ww(pES, DI + BLTREQ_OP, (uint16_t)(rw(pES, DI + BLTREQ_OP) & ~BLTOP_DST_X_BYTE));
    }
    ww(pDS, DG_BLT_DST_X, AX);
    page_or_field(DG_BLT_DST_KIND, PAGE_WIDTH_WORDS, BLTREQ_DST_W);
    scale_by(&CX);
    ww(pDS, DG_BLT_DST_STRIDE, AX);

    AX = rw(pES, DI + BLTREQ_W);
    scale_by(&CX);
    ww(pDS, DG_BLT_W, AX);

    CX = LINES_PER_ROW;
    AX = rw(pES, DI + BLTREQ_SRC_Y);
    scale_by(&CX);
    logic16((uint16_t)(rw(pES, DI + BLTREQ_OP) & BLTOP_SRC_SKIP));
    if (!ZF) {
        AX = (uint16_t)(AX + rw(pES, DI + BLTREQ_SRC_SKIP));
        ww(pES, DI + BLTREQ_OP, (uint16_t)(rw(pES, DI + BLTREQ_OP) & BLTOP_SRC_SKIP_CLR));
    }
    ww(pDS, DG_BLT_SRC_Y, AX);
    page_or_field(DG_BLT_SRC_KIND, PAGE_HEIGHT_ROWS, BLTREQ_SRC_H);
    scale_by(&CX);
    ww(pDS, DG_BLT_SRC_H, AX);

    AX = rw(pES, DI + BLTREQ_DST_Y);
    scale_by(&CX);
    ww(pDS, DG_BLT_DST_Y, AX);
    page_or_field(DG_BLT_DST_KIND, PAGE_HEIGHT_ROWS, BLTREQ_DST_H);
    scale_by(&CX);
    ww(pDS, DG_BLT_DST_H, AX);

    AX = rw(pES, DI + BLTREQ_H);
    scale_by(&CX);
    ww(pDS, DG_BLT_H, AX);
    near_ret();
    return ASM_RET;
}

/* Loads a far pointer from seg:off: `lds/les ax,...`; returns the segment */
static uint16_t load_far(const uint8_t *base, uint16_t off)
{
    uint16_t o = rw(base, off), s = rw(base, (uint16_t)(off + 2));
    AX = o;
    return s;
}

/* _blt_set_ptrs (052Dh, near): ES:DI = request block, DS = DGROUP. Out: DS:SI = the first source
   byte (page or memory, normalised; left alone for kind 2), ES:DI = the first destination byte
   (a page: its segment, offset y * stride + x; memory: normalised). AX-DX, BP kept. */
uint32_t gfxmode_blt_set_ptrs(void)
{
    uint32_t c;
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    push16(BP);
    BX = DI;
    sub8(rb(pDS, DG_BLT_SRC_KIND), BLT_KIND_NONE, 0);
    if (!ZF) {
        AX = rw(pDS, DG_BLT_SRC_Y);
        mul16(rw(pDS, DG_BLT_SRC_STRIDE));
        AX = (uint16_t)(AX + rw(pDS, DG_BLT_SRC_X));
        SI = AX;
        sub8(rb(pDS, DG_BLT_SRC_KIND), BLT_KIND_PAGE, 0);
        if (ZF) {
            BP = rw(pES, BX + BLTREQ_SRC_PAGE);
            BP = (uint16_t)(BP << 2);
            SET_DS(load_far(pDS, (uint16_t)(BP + DG_SCREEN_PAGES)));
        } else {
            SET_DS(load_far(pES, (uint16_t)(BX + BLTREQ_SRC_PTR)));
        }
        SI = (uint16_t)(SI + AX);
        push16(asm_es);
        AX = asm_ds;
        SET_ES(AX);
        DI = SI;
        push16(BX);
        if ((c = asm_callf(FAR_FARPTR_NORM, GFX_CS, RET_NORM_SRC)) != 0) return c;
        BX = pop16();
        SET_DS(DX);
        SI = AX;
        SET_ES(pop16());
    }
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pDS, DG_BLT_DST_Y);
    mul16(rw(pDS, DG_BLT_DST_STRIDE));
    AX = (uint16_t)(AX + rw(pDS, DG_BLT_DST_X));
    DI = AX;
    sub8(rb(pDS, DG_BLT_DST_KIND), BLT_KIND_PAGE, 0);
    if (ZF) {
        BP = rw(pES, BX + BLTREQ_DST_PAGE);
        BP = (uint16_t)(BP << 1);
        BP = shl16(BP, 1);
        SET_ES(load_far(pDS, (uint16_t)(BP + DG_SCREEN_PAGES)));
        SET_DS(pop16());
    } else {
        SET_ES(load_far(pES, (uint16_t)(BX + BLTREQ_DST_PTR)));
        SET_DS(pop16());
        DI = (uint16_t)(DI + AX);
        if ((c = asm_callf(FAR_FARPTR_NORM, GFX_CS, RET_NORM_DST)) != 0) return c;
        SET_ES(DX);
        DI = AX;
    }
    BP = pop16();
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
    near_ret();
    return ASM_RET;
}

/* _palette_entry_ofs (05B6h, near): AX = BX * 99, the offset of palette record BX
   ((BX*4 + BX*32) + BX*64 - BX); DX destroyed. */
static void palette_entry_ofs_body(void)
{
    DX = (uint16_t)(BX << 2);
    AX = (uint16_t)(DX << 3);
    DX = (uint16_t)(DX + AX);
    AX = (uint16_t)(AX << 1);
    AX = (uint16_t)(AX + DX);
    AX = sub16(AX, BX, 0);
    near_ret();
}

uint32_t gfxmode_palette_entry_ofs(void)
{
    palette_entry_ofs_body();
    return ASM_RET;
}

/* _fill_plane_pattern (05CFh, near): DS:SI = request block, BH = plane bit. AX = the plane's
   fill word: bit n of a nibble set if colour byte n has the plane bit, the nibble repeated four
   times. DL destroyed. */
uint32_t gfxmode_fill_plane_pattern(void)
{
    int n;
    AX = 0;
    for (n = 0; n < 4; n++) {
        DL = rb(pDS, SI + BLTREQ_COLOR0 + n);
        logic8((uint8_t)(BH & DL));
        if (!ZF)
            AL = n == 0 ? 1 : (uint8_t)(AL | (1 << n));
    }
    DL = (uint8_t)(AL << 4);
    AL = logic8((uint8_t)(AL | DL));
    AH = AL;
    near_ret();
    return ASM_RET;
}

/* rep movsw of CX words, DS:SI to ES:DI */
static void rep_movsw(void)
{
    while (CX) {
        ww(pES, DI, rw(pDS, SI));
        SI = (uint16_t)(SI + STEP(2));
        DI = (uint16_t)(DI + STEP(2));
        CX--;
    }
}

/* _palette_store_ega (0606h, mode 1, near): copies the 16 EGA palette register bytes of the
   record DX:AX into record BX of the palette table */
static void palette_store_ega_body(void)
{
    uint16_t src = AX;
    DI = rw(pDS, DG_PALETTE_TABLE);              /* les di,[di] */
    SET_ES(rw(pDS, DG_PALETTE_TABLE + 2));
    SI = src;
    SET_DS(DX);
    push16(RET_ENTRY_OFS_STORE_EGA);
    palette_entry_ofs_body();
    DI = (uint16_t)(DI + AX);
    DI = (uint16_t)(DI + PALREC_EGA_REGS);
    SI = add16(SI, PALREC_EGA_REGS, 0);
    CX = PAL_EGA_WORDS;
    rep_movsw();
    near_ret();
}

uint32_t gfxmode_palette_store_ega(void)
{
    palette_store_ega_body();
    return ASM_RET;
}

/* _palette_store_vga (0620h, modes 2 and 5, near): copies the 16 colours (R, G, B) of the record
   DX:AX into record BX of the palette table; in mode 5 the destination is 48 bytes further */
static void palette_store_vga_body(void)
{
    uint16_t src = AX;
    DI = rw(pDS, DG_PALETTE_TABLE);
    SET_ES(rw(pDS, DG_PALETTE_TABLE + 2));
    SI = src;
    SET_DS(DX);
    push16(RET_ENTRY_OFS_STORE_VGA);
    palette_entry_ofs_body();
    DI = (uint16_t)(DI + AX);
    DI = (uint16_t)(DI + PALREC_VGA_RGB);
    SI = (uint16_t)(SI + PALREC_VGA_RGB);
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    sub16(rw(pDS, DG_VIDEO_MODE), VMODE_VGA256, 0);
    if (ZF)
        DI = add16(DI, PAL_VGA256_SKIP, 0);
    SET_DS(pop16());
    CX = PAL_VGA_WORDS;
    rep_movsw();
    near_ret();
}

uint32_t gfxmode_palette_store_vga(void)
{
    palette_store_vga_body();
    return ASM_RET;
}

/* _vga_regs_load (064Dh, near): DS:SI -> eight words: seven index/value pairs to the graphics
   controller, the eighth to the sequencer */
uint32_t gfxmode_vga_regs_load(void)
{
    DX = PORT_GC_INDEX;
    CX = GC_REG_WORDS;
    do {
        AX = rw(pDS, SI);                        /* lodsw */
        SI = (uint16_t)(SI + STEP(2));
        asm_out16(DX, AX);
    } while (--CX);
    DX = PORT_SEQ_INDEX;
    AX = rw(pDS, SI);
    asm_out16(DX, AX);
    near_ret();
    return ASM_RET;
}

/* _palette_apply_ega (0662h, mode 1, near): int 10h AX = 1002h with the 17 bytes at +35 of
   record BX (ES:DX) */
static void palette_apply_ega_body(void)
{
    SI = rw(pDS, DG_PALETTE_TABLE);              /* les si,[si] */
    SET_ES(rw(pDS, DG_PALETTE_TABLE + 2));
    push16(RET_ENTRY_OFS_APPLY_EGA);
    palette_entry_ofs_body();
    SI = (uint16_t)(SI + AX);
    SI = (uint16_t)(SI + PALREC_EGA_REGS);
    DX = SI;
    AX = VID_SET_ALL_PALETTE;
    asm_int(INT_VIDEO);
    near_ret();
}

uint32_t gfxmode_palette_apply_ega(void)
{
    palette_apply_ega_body();
    return ASM_RET;
}

/* eight colours, three bytes each, from ES:SI to the DAC data port (DX) */
static void dac_write8(int last)
{
    CX = DAC_COLOURS_HALF;
    do {
        AL = rb(pES, SI);
        asm_out8(DX, AL);
        AL = rb(pES, SI + 1);
        asm_out8(DX, AL);
        AL = rb(pES, SI + 2);
        asm_out8(DX, AL);
        SI = last ? add16(SI, 3, 0) : (uint16_t)(SI + 3);
    } while (--CX);
}

/* _palette_apply_vga (0677h, mode 2, near): the 16 colours at +51 of record BX to the DAC:
   eight to registers 0-7, eight to 10h-17h */
static void palette_apply_vga_body(void)
{
    SI = rw(pDS, DG_PALETTE_TABLE);
    SET_ES(rw(pDS, DG_PALETTE_TABLE + 2));
    push16(RET_ENTRY_OFS_APPLY_VGA);
    palette_entry_ofs_body();
    SI = (uint16_t)(SI + AX);
    SI = (uint16_t)(SI + PALREC_VGA_RGB);
    DX = PORT_DAC_WRITE_INDEX;
    AL = 0;
    asm_out8(DX, AL);
    DX = (uint16_t)(DX + 1);
    dac_write8(0);
    DX = (uint16_t)(DX - 1);
    AL = DAC_SECOND_INDEX;
    asm_out8(DX, AL);
    DX = (uint16_t)(DX + 1);
    dac_write8(1);
    near_ret();
}

uint32_t gfxmode_palette_apply_vga(void)
{
    palette_apply_vga_body();
    return ASM_RET;
}

/* _page_flip_crtc (06C1h, near): BX = page, DS:SI = _screen_pages. Toggles bit 5 of CRTC
   register 0Ch (the display starts at 0000h or 2000h), then swaps the segments of
   _screen_pages[0] and [BX]. */
static void page_flip_crtc_body(void)
{
    uint16_t t;
    DX = PORT_CRTC_INDEX;                        /* cli */
    AL = CRTC_START_HIGH;
    asm_out8(DX, AL);
    DX = (uint16_t)(DX + 1);
    AL = asm_in8(DX);
    AH = CRTC_PAGE_BIT;
    AL = (uint8_t)(AL ^ AH);
    asm_out8(DX, AL);                            /* sti */
    BX = (uint16_t)(BX << 1);
    BX = shl16(BX, 1);
    AX = rw(pDS, SI + 2);
    t = rw(pDS, BX + SI + 2);                    /* xchg ax,[bx+si+2] */
    ww(pDS, BX + SI + 2, AX);
    AX = t;
    ww(pDS, SI + 2, AX);
    near_ret();
}

uint32_t gfxmode_page_flip_crtc(void)
{
    page_flip_crtc_body();
    return ASM_RET;
}

/* the bare retn bytes (palofs_mode5_nop, _text_char_end_nop and the tables' no-op handlers) */
uint32_t gfxmode_retn(void)
{
    near_ret();
    return ASM_RET;
}
