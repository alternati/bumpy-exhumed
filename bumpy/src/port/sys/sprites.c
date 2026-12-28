/* sprites.c: SPRITES.ASM (segment 0CECh, CODE_SPRITES) as readable C, its far entries,
   the sprite-list preparation (images resolved, packed images unpacked), the flip table, and the
   EGA/VGA handlers (bank and image fixup, clip set, list walk, clip, draw), offsets 0C24h-10E0h
   and 2CE8h-320Dh. The rest of the module is hand-written C too: sys/sprcga.c (the CGA handlers,
   0000h-0C23h), sys/sprblit.c (_ega_blit, 10E1h-25E5h), sys/sprtdy.c (the Tandy handlers,
   25E6h-2CE7h); this file reaches them through the runtime at their original addresses (glue).

   The far entries (reached from BLITSTUB's C-callable wrappers and GFXTEXT) that dispatch by
   _video_mode read the handler's offset from a table in the code block (bank_fixup_jt ..
   clip_rect_set_jt: modes 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 spr_mode_abort, 5 a bare retn) and call
   it near, as the original does: the table is read from CODE_SPRITES each time, so a table
   written in memory would be followed. Only modes 1 and 2 can be chosen in this release.

   Everything a caller or the screen can see is as the original leaves it: the registers, the flags
   of each routine's last flag-setting instruction, every memory write in order (the sprite
   objects, the work buffer, the DGROUP variables, the cs: variables spr_video_mode_save and
   blt_x_shift in the code block), and the emulated stack: each push, and the return addresses of
   the internal calls (a near call pushes IP; `push cs` / `call far` pushes CS and IP). This part
   patches no code (the blitters do: sys/sprcga.c, sys/sprblit.c, sys/sprtdy.c).

   Quirks of the original kept as they are:
   - _blit_desc_draw_far sets DS to the descriptor's segment (DX) before it reads _video_mode, so
     the mode comes from DX:541Dh (the game's descriptors are in DGROUP, where that is the mode).
   - _sprite_bank_fixup_far and _ega_spr_image_fixup read _video_mode through the caller's DS.
   - _sprite_list_prep_far reads _spr_work_ptr through ES = the sprite object's segment (the game's
     objects are in DGROUP), and reads a null image's header all the same (at 0000:FFF4h).
   - Its unpack without flip (unpack_noflip_group) tests the bits of CX (the group count shifted),
     not the control byte in CL: no image byte is read; the flipped unpack is right.
   - A packed image of 0 groups, or a flipped one of width under 4 or height 0, loops 65536 times,
     as the original's 16-bit counters do. */
#include <stdint.h>
#include "x86/asmrt.h"

#define SPR_SEG     0x0CEC
#define SPR_CS      ((uint16_t)(SPR_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* this part's routines (offsets in 0CECh) */
#define OFF_SPR_MODE_ABORT        0x0C24
#define OFF_EGA_RECT_SHOW_RET     0x0C33   /* retn */
#define OFF_EGA_BANK_FIXUP        0x0C34
#define OFF_EGA_SPR_IMAGE_FIXUP   0x0C77
#define OFF_EGA_CLIP_RECT_SET     0x0DEF
#define OFF_EGA_LIST_DRAW         0x0E29
#define OFF_EGA_SPR_LIST_SET      0x0E34
#define OFF_EGA_SPR_LIST_DRAW     0x0E48
#define OFF_EGA_SPR_CLIP          0x0F50
#define OFF_EGA_SPR_DRAW          0x103D
#define OFF_EGA_BLIT              0x10E1   /* sys/sprblit.c */
#define OFF_BANK_FIXUP_M5_RET     0x2CE8   /* the video mode 5 handlers: a retn each */
#define OFF_BLIT_DESC_M5_RET      0x2CE9
#define OFF_RECT_SHOW_M5_RET      0x2CEA
#define OFF_LIST_DRAW_M5_RET      0x2CEB
#define OFF_CLIP_SET_M5_RET       0x2CEC
#define OFF_SPRITE_LIST_PREP_FAR  0x2DED
#define OFF_SPRITE_LIST_DRAW_FAR  0x2D6D

/* the per-mode handler tables in the code block (six offsets each) */
#define CS_BANK_FIXUP_JT          0x2D09
#define CS_BLIT_DESC_JT           0x2D37
#define CS_RECT_SHOW_JT           0x2D61
#define CS_LIST_DRAW_JT           0x2D9C
#define CS_CLIP_RECT_SET_JT       0x2DC6

/* cs: variables */
#define CS_SPR_VIDEO_MODE_SAVE    0x0DED   /* word: _video_mode, saved by _ega_spr_image_fixup */
#define CS_SPR_MODE_BYTE          0x320E   /* byte: the object's flags, from _sprite_draw_far */
#define CS_BLT_X_SHIFT            0x3216   /* byte: x & 7, for the blit */

/* the return addresses of the calls (IP after each) */
#define RET_BANK_FIXUP_FN         0x2D03
#define RET_BLIT_DESC_FN          0x2D31
#define RET_RECT_SHOW_FN          0x2D5B
#define RET_LIST_DRAW_FN          0x2D96
#define RET_CLIP_RECT_SET_FN      0x2DC0
#define RET_DRAW_PREP             0x31EE
#define RET_DRAW_LIST_DRAW        0x3205
#define RET_BANK_IMAGE_FIXUP      0x0C71
#define RET_LIST_DRAW_LIST_SET    0x0E33
#define RET_LIST_SET_LIST_DRAW    0x0E47
#define RET_WALK_SPR_DRAW         0x0EF2
#define RET_DRAW_SPR_CLIP         0x1040
#define RET_DRAW_EGA_BLIT         0x10DE

/* DGROUP: GFXMODE's */
#define DG_SCREEN_PAGES           0x5415   /* four far pointers to the pages */
#define DG_VIDEO_MODE             0x541D
/* DGROUP: SPRITES' own (its _DATA) */
#define DG_DRAW_PAGE_PTR          0x56DE   /* far pointer to the current entry of _screen_pages */
#define DG_DRAW_PAGE_PTR_SEG      0x56E0
#define DG_DRAW_BASE_OFF          0x56E2   /* the current page, loaded by _sprite_list_draw_far */
#define DG_DRAW_BASE_SEG          0x56E4
#define DG_SPR_SRC_OFF            0x56E6
#define DG_SPR_DST_OFF            0x56E8
#define DG_SPR_WORK_PTR           0x56EE   /* near pointer into _spr_work_buf */
#define DG_SPR_WORK_BUF           0x56F0   /* 4 KB: unpacked images */
#define DG_FLIP_TABLE             0x66F0   /* 256 bytes: each byte mirrored */
#define DG_SPR_ONE_LIST           0x67F0   /* far pointer: _sprite_draw_far's one-object list */
#define DG_SPR_ONE_LIST_SEG       0x67F2
#define DG_SPRITE_LIST            0x6809   /* far pointer: the list being walked */
#define DG_SPRITE_LIST_SEG        0x680B
#define DG_CLIP_LEFT              0x680D   /* the clip window: columns in bytes, rows */
#define DG_CLIP_X2_OR_W           0x680F
#define DG_CLIP_TOP               0x6811
#define DG_CLIP_Y2_OR_H           0x6813
#define DG_CLIP_W_OR_X2           0x6815
#define DG_CLIP_H_OR_Y2           0x6817
#define DG_SPR_DST_COL            0x6819
#define DG_SPR_DST_ROW            0x681B
#define DG_SPR_SKIP_ROWS          0x681D
#define DG_SPR_SKIP_COLS          0x681F
#define DG_SPR_COL                0x6821
#define DG_SPR_ROW                0x6823
#define DG_BLIT_DESC              0x6825   /* the blit descriptor (BLITD.INC): source far pointer */
#define DG_BLIT_SRC_SEG           0x6827
#define DG_BLIT_DST_OFF           0x682D
#define DG_BLIT_DST_SEG           0x682F
#define DG_BLIT_SRC_STRIDE        0x6831
#define DG_BLIT_DST_STRIDE        0x6833
#define DG_BLIT_WIDTH             0x6835
#define DG_BLIT_ROWS              0x6837
#define DG_BLIT_MODE              0x683A
#define DG_BLIT_SHIFT             0x683B
#define DG_BLIT_CLIP_FLAGS        0x683C

/* a sprite object (SPROBJ) */
#define SPR_X          0x00
#define SPR_Y          0x02
#define SPR_IMG_NO     0x04
#define SPR_IMG_TABLE  0x06   /* far pointer to a table of far pointers to images */
#define SPR_FLAGS      0x0A
#define SPR_IMG_FLAGS  0x0B
#define SPR_IMAGE      0x0C   /* far pointer to the image */
#define SPR_IMAGE_SEG  0x0E
#define SPR_WIDTH      0x10   /* in half-columns (4 pixels) */
#define SPR_HEIGHT     0x12
#define SPR_ORIGIN_X   0x14
#define SPR_ORIGIN_Y   0x16
#define SPR_REC_COUNT  0x18
#define SPR_RECS       0x1A   /* up to three three-word records */
#define SPRF_SNAP      0x01   /* the left edge snapped to the nearest 8 pixels */
#define SPRF_FLIP      0x20
#define SPRF_DRAW      0x80
#define SPR_ROWS_LIMIT 100

/* the image header: six words below the image pointer */
#define IMGH_REC_COUNT   (-0x0C)
#define IMGH_FLAGS       (-0x0A)
#define IMGH_ORIGIN_Y    (-0x08)
#define IMGH_ORIGIN_X    (-0x06)
#define IMGH_WIDTH       (-0x04)
#define IMGH_HEIGHT      (-0x02)
#define IMG_HEADER_SIZE  0x0C
#define IMGF_PACKED      0x40
#define IMGF_FORMAT_MASK 0xC0

#define EGA_ROW_BYTES    40
#define BLIT_FLAG_CUT_RIGHT 1
#define BLIT_FLAG_CUT_LEFT  2

#define INT_VIDEO           0x10
#define INT_DOS             0x21
#define INT_DOS_TERMINATE   0x20
#define VID_SET_TEXT_MODE3  0x0003
#define DOS_PRINT_CHAR      0x02

uint32_t sprites_spr_mode_abort(void);
uint32_t sprites_retn(void);
uint32_t sprites_ega_bank_fixup(void);
uint32_t sprites_ega_spr_image_fixup(void);
uint32_t sprites_ega_clip_rect_set(void);
uint32_t sprites_ega_list_draw(void);
uint32_t sprites_ega_spr_list_set(void);
uint32_t sprites_ega_spr_list_draw(void);
uint32_t sprites_ega_spr_clip(void);
uint32_t sprites_ega_spr_draw(void);
uint32_t sprites_sprite_list_prep_far(void);
uint32_t sprites_sprite_list_draw_far(void);

#define CODE ((uint8_t *)CODE_SPRITES)

static uint16_t swap16(uint16_t v) { return (uint16_t)(v << 8 | v >> 8); }

/* a near call to one of this file's routines: push the return address, run it (it pops it) */
static uint32_t call_near(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(retip);
    c = fn();
    return c == ASM_RET ? 0 : c;
}

/* `push cs` / `call far ptr` to one of this file's far routines */
static uint32_t call_far(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(SPR_CS);
    push16(retip);
    c = fn();
    return c == ASM_RETF ? 0 : c;
}

/* the handler at 0CECh:`off` of a per-mode table, called near: this file's handlers here, the
   others (CGA, Tandy, _ega_blit: their own files) through the runtime, at their addresses */
static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    switch (off) {
    case OFF_EGA_BANK_FIXUP:    return call_near(sprites_ega_bank_fixup, retip);
    case OFF_EGA_CLIP_RECT_SET: return call_near(sprites_ega_clip_rect_set, retip);
    case OFF_EGA_LIST_DRAW:     return call_near(sprites_ega_list_draw, retip);
    case OFF_SPR_MODE_ABORT:    return call_near(sprites_spr_mode_abort, retip);
    case OFF_EGA_RECT_SHOW_RET:
    case OFF_BANK_FIXUP_M5_RET:
    case OFF_BLIT_DESC_M5_RET:
    case OFF_RECT_SHOW_M5_RET:
    case OFF_LIST_DRAW_M5_RET:
    case OFF_CLIP_SET_M5_RET:   return call_near(sprites_retn, retip);
    default:                    return asm_call(ASM_JMP(SPR_SEG, off), retip);
    }
}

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

/* `mov di,_video_mode; add di,di; mov ax,cs:[bx+di]` with BX = the table: the mode's handler,
   _video_mode read through DS as it is */
static void handler_load(uint16_t table)
{
    BX = table;
    DI = rw(pDS, DG_VIDEO_MODE);
    DI = add16(DI, DI, 0);
    AX = rw(CODE, (uint16_t)(BX + DI));
}

/* ---- the far entries --------------------------------------------------------------------- */

/* _sprite_bank_fixup_far (2CEDh): ES:DI = the far pointer at the caller's [bp+4], then the mode's
   bank fixup. DS is the caller's. */
uint32_t sprites_sprite_bank_fixup_far(void)
{
    uint32_t c;
    regs_save();
    handler_load(CS_BANK_FIXUP_JT);
    DI = rw(pSS, (uint16_t)(BP + 4));
    SET_ES(rw(pSS, (uint16_t)(BP + 6)));
    if ((c = call_handler(AX, RET_BANK_FIXUP_FN)) != 0) return c;
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _blit_desc_draw_far (2D15h): DX:AX = a blit descriptor; the mode's blitter with DS:SI = it. DS
   is the descriptor's segment when _video_mode is read (see the head of this file). */
uint32_t sprites_blit_desc_draw_far(void)
{
    uint32_t c;
    regs_save();
    BX = DGROUP_SEG;
    SET_DS(BX);
    SET_DS(DX);
    SI = AX;
    handler_load(CS_BLIT_DESC_JT);
    if ((c = call_handler(AX, RET_BLIT_DESC_FN)) != 0) return c;
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _rect_show_far (2D43h): the arguments at the caller's [bp+4..0Ah]; the mode's rectangle copy to
   the screen (nothing in EGA/VGA) */
uint32_t sprites_rect_show_far(void)
{
    uint32_t c;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    handler_load(CS_RECT_SHOW_JT);
    if ((c = call_handler(AX, RET_RECT_SHOW_FN)) != 0) return c;
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _sprite_list_draw_far (2D6Dh): the list's far pointer at the caller's [bp+4]; the current page
   (the far pointer _draw_page_ptr points at) into _draw_base_off/_seg, then the mode's walker */
uint32_t sprites_sprite_list_draw_far(void)
{
    uint32_t c;
    uint16_t page_off, page_seg;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    push16(asm_ds);
    page_off = rw(pDS, DG_DRAW_PAGE_PTR);                 /* lds si,_draw_page_ptr */
    SET_DS(rw(pDS, DG_DRAW_PAGE_PTR_SEG));
    SI = page_off;
    page_off = rw(pDS, SI);                               /* lds si,[si] */
    page_seg = rw(pDS, (uint16_t)(SI + 2));
    SI = page_off;
    SET_DS(page_seg);
    AX = asm_ds;
    SET_DS(pop16());
    ww(pDS, DG_DRAW_BASE_OFF, SI);
    ww(pDS, DG_DRAW_BASE_SEG, AX);
    handler_load(CS_LIST_DRAW_JT);
    if ((c = call_handler(AX, RET_LIST_DRAW_FN)) != 0) return c;
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _clip_rect_set_far (2DA8h): left, top, right, bottom at the caller's [bp+4..0Ah]; the mode's
   clip set-up */
uint32_t sprites_clip_rect_set_far(void)
{
    uint32_t c;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    handler_load(CS_CLIP_RECT_SET_JT);
    if ((c = call_handler(AX, RET_CLIP_RECT_SET_FN)) != 0) return c;
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _draw_page_set_far (2DD2h): the page index at the caller's [bp+4]: _draw_page_ptr =
   &_screen_pages[page] (any index: no check) */
uint32_t sprites_draw_page_set_far(void)
{
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pSS, (uint16_t)(BP + 4));
    AX = shl16(AX, 1);
    AX = shl16(AX, 1);
    AX = add16(AX, DG_SCREEN_PAGES, 0);
    ww(pDS, DG_DRAW_PAGE_PTR, AX);
    AX = DGROUP_SEG;
    ww(pDS, DG_DRAW_PAGE_PTR_SEG, AX);
    SET_DS(pop16());
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- _sprite_list_prep_far (2DEDh) -------------------------------------------------------- */

/* stosb / movsw as the original runs them (the direction flag as it is) */
static void stosb(uint8_t v)
{
    wb(pES, DI, v);
    DI = (uint16_t)(DI + STEP(1));
}

static void movsw(void)
{
    ww(pES, DI, rw(pDS, SI));
    SI = (uint16_t)(SI + STEP(2));
    DI = (uint16_t)(DI + STEP(2));
}

/* one byte of a flipped packed group: if `bit` of the control byte (CL) is set, the next data
   byte (DS:SI) through _flip_table (in DGROUP, ES); else 0. BX ends at the table entry. */
static void flip_byte(uint8_t bit, int last)
{
    AL = 0;
    if (!(CL & bit)) return;
    AL = rb(pDS, SI);
    BX = DG_FLIP_TABLE;
    if (last) {                                           /* add bl,al / adc bh,0 */
        BL = add8(BL, AL, 0);
        BH = add8(BH, 0, CF);
    } else {
        BX = add16(BX, AX, 0);                            /* AH is 0 here */
    }
    AL = rb(pES, BX);
    SI = inc16(SI);
}

/* A packed image: its 12-byte header copied to the work buffer (_spr_work_ptr, read through the
   object's segment), the object's image pointed just past the copy, then the groups unpacked.
   In: ES:BX = the object, DS:DI = the image. The packed body: one control byte for each 8-byte
   group ((width & FFh) / 4 x (height & FFh) of them, an 8-bit multiply), then the data bytes;
   byte k of a group is present if bit 7-k of its control byte is set, else 0. */
static void unpack_packed(void)
{
    uint8_t object_flags;
    push16(SI);
    push16(DI);
    DH = rb(pES, (uint16_t)(BX + SPR_FLAGS));
    object_flags = DH;
    AX = rw(pES, DG_SPR_WORK_PTR);                        /* es: the object's segment */
    SI = DI;
    SI = sub16(SI, IMG_HEADER_SIZE, 0);
    DI = AX;
    AX = add16(AX, IMG_HEADER_SIZE, 0);
    ww(pES, (uint16_t)(BX + SPR_IMAGE), AX);
    AX = DGROUP_SEG;
    ww(pES, (uint16_t)(BX + SPR_IMAGE_SEG), AX);
    SET_ES(AX);
    for (CX = 6; CX; CX--) movsw();                       /* rep movsw: the header */
    BX = SI;                                              /* the control bytes */
    AL = rb(pDS, (uint16_t)(SI + IMGH_WIDTH));
    AL = shr8(AL, 1);
    AL = shr8(AL, 1);
    AH = rb(pDS, (uint16_t)(SI + IMGH_HEIGHT));
    mul8(AH);                                             /* the groups */
    SI = add16(SI, AX, 0);                                /* the data bytes */
    CX = AX;
    logic8((uint8_t)(object_flags & SPRF_FLIP));
    if (object_flags & SPRF_FLIP) {
        /* Flipped: BP = the width; each row is written from its last group leftwards (DI goes back
           16 after the 8 bytes of a group), each byte mirrored through _flip_table. Of a group,
           bytes 1, 3, 5, 7 are stored at once and 0, 2, 4, 6 held (CH, DL, DH, AH -> CL) and
           stored after them; in CGA order (spr_video_mode_save 0) the two words just stored are
           byte-swapped and the held pairs exchanged. */
        CX = rw(pDS, (uint16_t)(BX + IMGH_WIDTH));
        BP = CX;
        CX = shl16(CX, 1);
        DI = sub16(DI, CX, 0);
        DI = sub16(DI, 8, 0);
        CX = rw(pDS, (uint16_t)(BX + IMGH_HEIGHT));       /* rows */
        do {
            push16(CX);
            CX = BP;
            CX = shl16(CX, 1);
            CX = shl16(CX, 1);
            DI = add16(DI, CX, 0);                        /* to the row's last group */
            CX = BP;
            CX = shr16(CX, 1);
            CX = shr16(CX, 1);                            /* groups in the row */
            do {
                push16(CX);
                CL = rb(pDS, BX);
                BX = inc16(BX);
                push16(BX);
                AH = logic8(0);
                flip_byte(0x80, 0); CH = AL;
                flip_byte(0x40, 0); stosb(AL);
                flip_byte(0x20, 0); DL = AL;
                flip_byte(0x10, 0); stosb(AL);
                flip_byte(0x08, 0); DH = AL;
                flip_byte(0x04, 0); stosb(AL);
                flip_byte(0x02, 0); AH = AL;
                flip_byte(0x01, 1); stosb(AL);
                CL = AH;
                AX = rw(CODE, CS_SPR_VIDEO_MODE_SAVE);
                sub16(AX, 0, 0);
                if (AX == 0) {                            /* CGA order */
                    uint8_t t;
                    ww(pES, (uint16_t)(DI + IMGH_HEIGHT), swap16(rw(pES, (uint16_t)(DI + IMGH_HEIGHT))));
                    AX = swap16(rw(pES, (uint16_t)(DI + IMGH_WIDTH)));
                    ww(pES, (uint16_t)(DI + IMGH_WIDTH), AX);
                    t = CH; CH = DL; DL = t;
                    t = DH; DH = CL; CL = t;
                }
                stosb(CH);
                stosb(DL);
                stosb(DH);
                stosb(CL);
                DI = sub16(DI, 16, 0);
                BX = pop16();
                CX = pop16();
                CX = dec16(CX);
                CX = logic16(CX);
            } while (CX != 0);
            CX = pop16();
            CX = dec16(CX);
            CX = logic16(CX);
        } while (CX != 0);
        BP = shl16(BP, 1);                                /* past the image */
        DI = add16(DI, BP, 0);
        DI = add16(DI, 8, 0);
    } else {
        /* Not flipped (likely an original bug): the control byte goes to CL, but each
           `shl cx,1` tests the top bit of CX, the group count's high byte and then the bits
           shifted up from CL: bytes are read only where those bits are set. The bytes go out in
           the order 0, 2, 4, 6, then the held 1, 3, 5, then 7. */
        do {
            push16(CX);
            CL = rb(pDS, BX);
            BX = inc16(BX);
            AX = logic16(0);
#define NEXT_BIT() (CF = (uint8_t)(CX >> 15), CX = (uint16_t)(CX << 1), CF)
#define TAKE(r) do { if (NEXT_BIT()) { r = rb(pDS, SI); SI = inc16(SI); } } while (0)
            TAKE(AL); stosb(AL);                          /* byte 0 */
            TAKE(AH);                                     /* byte 1, held in AH */
            AL = 0; TAKE(AL); stosb(AL);                  /* byte 2 */
            CH = 0; TAKE(CH);                             /* byte 3, held in CH (cleared first) */
            AL = 0; TAKE(AL); stosb(AL);                  /* byte 4 */
            DL = 0; TAKE(DL);                             /* byte 5, held in DL */
            AL = 0; TAKE(AL); stosb(AL);                  /* byte 6 */
            AL = AH; stosb(AL);
            AL = CH; stosb(AL);
            AL = DL; stosb(AL);
            AL = 0; TAKE(AL); stosb(AL);                  /* byte 7 */
#undef TAKE
#undef NEXT_BIT
            CX = pop16();
        } while (--CX != 0);                              /* loop */
    }
    ww(pES, DG_SPR_WORK_PTR, DI);                         /* the next unpack goes after this one */
    DI = pop16();
    SI = pop16();
}

/* _sprite_list_prep_far (2DEDh): the list's far pointer at the caller's [bp+4]. _spr_work_ptr =
   _spr_work_buf; then for each object of the list (far pointers ended by a null one): SPR_IMAGE =
   entry SPR_IMG_NO of its image table (a null image clears its flags; the header is read all the
   same), its size, origin and up to three records copied from the image's header, its format
   byte kept; a packed image (format bit 40h) unpacked into the work buffer. */
uint32_t sprites_sprite_list_prep_far(void)
{
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    SI = rw(pSS, (uint16_t)(BP + 4));
    SET_ES(rw(pSS, (uint16_t)(BP + 6)));
    ww(pDS, DG_SPR_WORK_PTR, DG_SPR_WORK_BUF);
    for (;;) {
        uint16_t obj_seg, img_off, img_seg, tab_off;
        push16(asm_es);
        BX = rw(pES, SI);                                 /* les bx,es:[si]: the object */
        obj_seg = rw(pES, (uint16_t)(SI + 2));
        SET_ES(obj_seg);
        AX = asm_es;
        AX = logic16((uint16_t)(AX | BX));
        if (AX == 0) break;
        AX = rw(pES, (uint16_t)(BX + SPR_IMG_NO));
        AX = shl16(AX, 1);
        AX = shl16(AX, 1);
        DI = DGROUP_SEG;
        SET_DS(DI);
        tab_off = rw(pES, (uint16_t)(BX + SPR_IMG_TABLE));
        SET_DS(rw(pES, (uint16_t)(BX + SPR_IMG_TABLE + 2)));
        DI = tab_off;
        DI = add16(DI, AX, 0);
        img_off = rw(pDS, DI);                            /* lds di,[di]: the image */
        img_seg = rw(pDS, (uint16_t)(DI + 2));
        DI = img_off;
        SET_DS(img_seg);
        ww(pES, (uint16_t)(BX + SPR_IMAGE), DI);
        AX = asm_ds;
        ww(pES, (uint16_t)(BX + SPR_IMAGE_SEG), AX);
        AX = logic16((uint16_t)(AX | DI));
        if (AX == 0) ww(pES, (uint16_t)(BX + SPR_FLAGS), 0);   /* and SPR_IMG_FLAGS */
        AX = rw(pDS, (uint16_t)(DI + IMGH_HEIGHT));
        ww(pES, (uint16_t)(BX + SPR_HEIGHT), AX);
        AX = rw(pDS, (uint16_t)(DI + IMGH_WIDTH));
        ww(pES, (uint16_t)(BX + SPR_WIDTH), AX);
        AX = rw(pDS, (uint16_t)(DI + IMGH_ORIGIN_X));
        ww(pES, (uint16_t)(BX + SPR_ORIGIN_X), AX);
        AX = rw(pDS, (uint16_t)(DI + IMGH_ORIGIN_Y));
        ww(pES, (uint16_t)(BX + SPR_ORIGIN_Y), AX);
        AX = rw(pDS, (uint16_t)(DI + IMGH_REC_COUNT));
        ww(pES, (uint16_t)(BX + SPR_REC_COUNT), AX);
        sub16(AX, 3, 0);
        if (AX >= 3) AX = 3;                              /* at most three records */
        ww(pES, (uint16_t)(BX + SPR_REC_COUNT), AX);
        AX = logic16(AX);
        if (AX != 0) {
            /* the records lie below the header, copied word by word in descending address order */
            push16(asm_ds);
            push16(DI);
            push16(asm_es);
            push16(SI);
            push16(CX);
            CX = AX;
            SI = (uint16_t)(DI + IMGH_REC_COUNT);
            DI = (uint16_t)(BX + SPR_RECS);
            do {
                SI = (uint16_t)(SI - 2);
                movsw();
                SI = (uint16_t)(SI - 4);
                movsw();
                SI = (uint16_t)(SI - 4);
                movsw();
                SI = (uint16_t)(SI - 2);
            } while (--CX != 0);
            CX = pop16();
            SI = pop16();
            SET_ES(pop16());
            DI = pop16();
            SET_DS(pop16());
        }
        AL = rb(pDS, (uint16_t)(DI + IMGH_FLAGS));
        wb(pES, (uint16_t)(BX + SPR_IMG_FLAGS), AL);
        AL = logic8((uint8_t)(AL & IMGF_FORMAT_MASK));
        if (AL != 0) {
            logic8((uint8_t)(AL & IMGF_PACKED));
            if (AL & IMGF_PACKED) unpack_packed();        /* bit 80h alone: nothing */
        }
        SI = add16(SI, 4, 0);                             /* the next list entry */
        SET_ES(pop16());
    }
    SET_ES(pop16());                                      /* the list's ES, then the frame's */
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- _flip_table_init_far (3137h) --------------------------------------------------------- */

/* _flip_table[i] = byte i mirrored: its four 2-bit pixels in reverse order in video mode 0
   (CGA), its eight bits otherwise */
uint32_t sprites_flip_table_init_far(void)
{
    int pair, bit;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = DG_FLIP_TABLE;
    CX = 0;
    AX = rw(pDS, DG_VIDEO_MODE);
    sub16(AX, 0, 0);
    if (AX == 0) {
        do {
            DL = CL;
            for (pair = 0; pair < 4; pair++) {            /* shr dl,1 / rcr al,1 / shr dl,1 / rcl ah,1 / shl ax,1 */
                DL = shr8(DL, 1);
                AL = rcr8(AL, 1);
                DL = shr8(DL, 1);
                AH = rcl8(AH, 1);
                AX = shl16(AX, 1);
            }
            wb(pDS, BX, AH);
            BX = inc16(BX);
            CX = inc16(CX);
            sub16(CX, 0xFF, 0);
        } while ((int16_t)CX <= 0xFF);
    } else {
        do {
            AH = CL;
            for (bit = 0; bit < 8; bit++) {               /* shr ah,1 / rcl al,1 */
                AH = shr8(AH, 1);
                AL = rcl8(AL, 1);
            }
            wb(pDS, BX, AL);
            BX = inc16(BX);
            CX = inc16(CX);
            sub16(CX, 0xFF, 0);
        } while ((int16_t)CX <= 0xFF);
    }
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- _sprite_draw_far (31B7h) ------------------------------------------------------------- */

/* _sprite_draw_far(object): the object's far pointer at the caller's [bp+4] stored in
   _spr_one_list (a one-object list: the null after it is _spr_one_list's next four bytes), its
   flag byte in spr_mode_byte; then _sprite_list_prep_far and _sprite_list_draw_far on that list,
   each called with a frame built by hand (BP + 4 = the list's far pointer) */
uint32_t sprites_sprite_draw_far(void)
{
    uint32_t c;
    int pass;
    regs_save();
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pSS, (uint16_t)(BP + 4));
    ww(pDS, DG_SPR_ONE_LIST, AX);
    DX = rw(pSS, (uint16_t)(BP + 6));
    ww(pDS, DG_SPR_ONE_LIST_SEG, DX);
    SET_ES(DX);
    DI = AX;
    AL = rb(pES, (uint16_t)(DI + SPR_FLAGS));
    wb(CODE, CS_SPR_MODE_BYTE, AL);
    for (pass = 0; pass < 2; pass++) {
        BP = SP;
        AX = DGROUP_SEG;
        push16(AX);
        AX = DG_SPR_ONE_LIST;
        push16(AX);
        push16(BP);
        BP = SP;
        BP = sub16(BP, 2, 0);
        c = pass == 0 ? call_far(sprites_sprite_list_prep_far, RET_DRAW_PREP)
                      : call_far(sprites_sprite_list_draw_far, RET_DRAW_LIST_DRAW);
        if (c) return c;
        BP = pop16();
        SP = BP;
    }
    regs_restore();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- the near handlers ---------------------------------------------------------------------- */

/* spr_mode_abort (0C24h): video mode 4 in every table, and where _ega_blit goes on a step it does
   not know: text mode 3, the character in AL printed through DOS, the program ended (int 20h).
   The original's next instruction is ega_rect_show_ret's retn, which runs if int 20h returns. */
uint32_t sprites_spr_mode_abort(void)
{
    push16(AX);
    AX = VID_SET_TEXT_MODE3;
    asm_int(INT_VIDEO);
    AX = pop16();
    DL = AL;
    AH = DOS_PRINT_CHAR;
    asm_int(INT_DOS);
    asm_int(INT_DOS_TERMINATE);
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* ega_rect_show_ret (0C33h) and the video mode 5 handlers (2CE8h-2CECh): a bare retn */
uint32_t sprites_retn(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* ega_bank_fixup (0C34h): ES:DI = a sprite bank, a list of 4-byte entries, each a 32-bit
   big-endian offset from the bank's segment, ended by 0. Each becomes a far pointer in place (the
   high word x 1000h and the offset's paragraphs added to the segment, the low four bits + 800h
   the offset), and the image there is fixed up by _ega_spr_image_fixup. */
uint32_t sprites_ega_bank_fixup(void)
{
    uint32_t c;
    for (;;) {
        AX = asm_es;
        BX = swap16(rw(pES, DI));
        BX = ror16(BX, 1);
        BX = ror16(BX, 1);
        BX = ror16(BX, 1);
        BX = ror16(BX, 1);
        AX = add16(AX, BX, 0);
        CX = BX;
        BX = rw(pES, (uint16_t)(DI + 2));
        CX = logic16((uint16_t)(CX | BX));
        if (CX == 0) break;                               /* the entry with both words 0 */
        BX = swap16(BX);
        CX = BX;
        CX = logic16((uint16_t)(CX & 0x0F));
        CX = add16(CX, 0x800, 0);
        BX = logic16((uint16_t)(BX & 0xFFF0));
        BX = shr16(BX, 1);
        BX = shr16(BX, 1);
        BX = shr16(BX, 1);
        BX = shr16(BX, 1);
        AX = add16(AX, BX, 0);
        ww(pES, (uint16_t)(DI + 2), AX);
        ww(pES, DI, CX);
        if ((c = call_near(sprites_ega_spr_image_fixup, RET_BANK_IMAGE_FIXUP)) != 0) return c;
        DI = add16(DI, 4, 0);
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* one 8-byte group of an EGA/VGA image: bytes 1..6 permuted in place (1 <- 2, 2 <- 4, 4 <- 1;
   3 <- 6, 6 <- 5, 5 <- 3), bytes 0 and 7 stay (each move as the original orders it) */
static void group_permute(void)
{
    AL = rb(pDS, (uint16_t)(SI + 2));
    AH = rb(pDS, (uint16_t)(SI + 1));
    wb(pDS, (uint16_t)(SI + 1), AL);
    AL = rb(pDS, (uint16_t)(SI + 4));
    wb(pDS, (uint16_t)(SI + 4), AH);
    wb(pDS, (uint16_t)(SI + 2), AL);
    AL = rb(pDS, (uint16_t)(SI + 6));
    AH = rb(pDS, (uint16_t)(SI + 3));
    wb(pDS, (uint16_t)(SI + 3), AL);
    AL = rb(pDS, (uint16_t)(SI + 5));
    wb(pDS, (uint16_t)(SI + 5), AH);
    wb(pDS, (uint16_t)(SI + 6), AL);
}

/* the CGA variant's interleave (efix_dead_cga_group): the bits of AL and AH, alternately, shifted
   into BX from the top; then its bytes exchanged */
static uint16_t cga_interleave(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        AL = shl8(AL, 1);
        BX = rcl16(BX, 1);
        AH = shl8(AH, 1);
        BX = rcl16(BX, 1);
    }
    BX = swap16(BX);                                      /* xchg bh,bl */
    return BX;
}

/* _ega_spr_image_fixup (0C77h, near): ES:DI -> the far pointer to an image. The header's words,
   stored high byte first in the file, are byte-swapped in place; a plain image's 8-byte groups
   are then reordered for the video mode (in _video_mode, read through DS, saved in
   spr_video_mode_save): the EGA/VGA permutation, or in mode 0 (never reached: its only caller is
   ega_bank_fixup, EGA/VGA) the CGA one, bytes 1..6 permuted and two words of interleaved bits
   with zeros after them. A height of 0 or less, or a packed or special image, stops it. */
uint32_t sprites_ega_spr_image_fixup(void)
{
    uint16_t img_off, img_seg;
    push16(asm_ds);
    push16(DI);
    push16(SI);
    push16(AX);
    push16(CX);
    AX = rw(pDS, DG_VIDEO_MODE);
    ww(CODE, CS_SPR_VIDEO_MODE_SAVE, AX);
    img_off = rw(pES, DI);
    img_seg = rw(pES, (uint16_t)(DI + 2));
    DI = img_off;
    SET_DS(img_seg);
    CX = swap16(rw(pDS, (uint16_t)(DI + IMGH_HEIGHT)));
    ww(pDS, (uint16_t)(DI + IMGH_HEIGHT), CX);
    CX = logic16(CX);
    if ((int16_t)CX > 0) {
        static const int8_t header_words[] = { IMGH_WIDTH, IMGH_ORIGIN_X, IMGH_ORIGIN_Y, IMGH_REC_COUNT, IMGH_FLAGS };
        unsigned i;
        for (i = 0; i < sizeof header_words; i++) {
            AX = swap16(rw(pDS, (uint16_t)(DI + header_words[i])));
            ww(pDS, (uint16_t)(DI + header_words[i]), AX);
        }
        AL = logic8((uint8_t)(AL & IMGF_FORMAT_MASK));
        if (AL == 0) {
            int cga;
            SI = DI;
            AX = rw(CODE, CS_SPR_VIDEO_MODE_SAVE);
            sub16(AX, 0, 0);
            cga = AX == 0;
            do {                                          /* each row (CX) */
                AX = rw(pDS, (uint16_t)(DI + IMGH_WIDTH));
                AX = shr16(AX, 1);
                AX = shr16(AX, 1);
                DX = AX;
                DX = logic16(DX);
                if ((int16_t)DX <= 0) break;              /* width / 4 groups a row; none: done */
                do {
                    group_permute();
                    if (cga) {
                        AX = rw(pDS, SI);
                        ww(pDS, SI, cga_interleave());
                        AX = rw(pDS, (uint16_t)(SI + 4));
                        ww(pDS, (uint16_t)(SI + 4), cga_interleave());
                        AX = logic16(0);
                        ww(pDS, (uint16_t)(SI + 2), AX);
                        ww(pDS, (uint16_t)(SI + 6), AX);
                    }
                    SI = add16(SI, 8, 0);
                    DX = dec16(DX);
                } while (DX != 0);
            } while (--CX != 0);                          /* loop */
        }
    }
    CX = pop16();
    AX = pop16();
    SI = pop16();
    DI = pop16();
    SET_DS(pop16());
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* ega_clip_rect_set (0DEFh): left, top, right, bottom at [bp+4..0Ah]. Columns in bytes (8 pixels),
   rounded down to an even byte: _clip_left = left / 8, _clip_x2_or_w = (right + 1) / 8,
   _clip_w_or_x2 = their difference; rows as given: _clip_top, _clip_y2_or_h = bottom,
   _clip_h_or_y2 = bottom - top. */
uint32_t sprites_ega_clip_rect_set(void)
{
    AX = rw(pSS, (uint16_t)(BP + 4));
    AX = shr16(AX, 1);
    AX = shr16(AX, 1);
    AX = shr16(AX, 1);
    AX = logic16((uint16_t)(AX & 0xFFFE));
    ww(pDS, DG_CLIP_LEFT, AX);
    DX = rw(pSS, (uint16_t)(BP + 8));
    DX = inc16(DX);
    DX = shr16(DX, 1);
    DX = shr16(DX, 1);
    DX = shr16(DX, 1);
    DX = logic16((uint16_t)(DX & 0xFFFE));
    ww(pDS, DG_CLIP_X2_OR_W, DX);
    DX = sub16(DX, AX, 0);
    ww(pDS, DG_CLIP_W_OR_X2, DX);
    AX = rw(pSS, (uint16_t)(BP + 6));
    ww(pDS, DG_CLIP_TOP, AX);
    DX = rw(pSS, (uint16_t)(BP + 0x0A));
    ww(pDS, DG_CLIP_Y2_OR_H, DX);
    DX = sub16(DX, AX, 0);
    ww(pDS, DG_CLIP_H_OR_Y2, DX);
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* ega_list_draw (0E29h): the list's far pointer at [bp+4]; a null offset draws nothing */
uint32_t sprites_ega_list_draw(void)
{
    uint32_t c;
    BX = rw(pSS, (uint16_t)(BP + 4));
    SET_ES(rw(pSS, (uint16_t)(BP + 6)));
    BX = logic16(BX);
    if (BX != 0 && (c = call_near(sprites_ega_spr_list_set, RET_LIST_DRAW_LIST_SET)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _ega_spr_list_set (0E34h, near): ES:BX = the list, kept in _sprite_list; a null one draws
   nothing */
uint32_t sprites_ega_spr_list_set(void)
{
    uint32_t c;
    ww(pDS, DG_SPRITE_LIST, BX);
    SI = asm_es;
    ww(pDS, DG_SPRITE_LIST_SEG, SI);
    AX = BX;
    AX = logic16((uint16_t)(AX | SI));
    if (AX != 0 && (c = call_near(sprites_ega_spr_list_draw, RET_LIST_SET_LIST_DRAW)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _ega_spr_list_draw (0E48h, near): walks the list at _sprite_list (far pointers to sprite
   objects, ended by a null one). An object with SPRF_DRAW is placed (left edge x - origin x, or
   for a flipped one x - 4 * width + origin x; flag bit 0 snaps it to the nearest 8 pixels; the
   shift x & 7 to blt_x_shift, the byte column x / 8 to _spr_col, the top row y - origin y to
   _spr_row), culled if wholly outside the clip window (signed compares), else drawn by
   _ega_spr_draw. */
uint32_t sprites_ega_spr_list_draw(void)
{
    uint32_t c;
    uint16_t obj_off, obj_seg;
    BX = rw(pDS, DG_SPRITE_LIST);
    SET_ES(rw(pDS, DG_SPRITE_LIST_SEG));
    for (;;) {
        push16(asm_es);
        obj_off = rw(pES, BX);                            /* les di,es:[bx]: the object */
        obj_seg = rw(pES, (uint16_t)(BX + 2));
        DI = obj_off;
        SET_ES(obj_seg);
        AX = asm_es;
        AX = logic16((uint16_t)(AX | DI));
        if (AX == 0) break;
        push16(BX);
        AL = rb(pES, (uint16_t)(DI + SPR_FLAGS));
        if (logic8((uint8_t)(AL & SPRF_DRAW)) != 0) {
            AX = rw(pES, (uint16_t)(DI + SPR_X));
            if (rb(pES, (uint16_t)(DI + SPR_FLAGS)) & SPRF_FLIP) {
                BX = rw(pES, (uint16_t)(DI + SPR_WIDTH));
                BX = shl16(BX, 1);
                BX = shl16(BX, 1);
                AX = sub16(AX, BX, 0);
                AX = add16(AX, rw(pES, (uint16_t)(DI + SPR_ORIGIN_X)), 0);
            } else {
                AX = sub16(AX, rw(pES, (uint16_t)(DI + SPR_ORIGIN_X)), 0);
            }
            if (rb(pES, (uint16_t)(DI + SPR_FLAGS)) & SPRF_SNAP) {
                AX = add16(AX, 4, 0);
                AX = logic16((uint16_t)(AX & 0xFFF8));
            }
            BX = AX;
            BX = logic16((uint16_t)(BX & 7));
            wb(CODE, CS_BLT_X_SHIFT, BL);
            AX = sar16(AX, 1);
            AX = sar16(AX, 1);
            AX = sar16(AX, 1);
            ww(pDS, DG_SPR_COL, AX);
            AX = rw(pES, (uint16_t)(DI + SPR_Y));
            AX = sub16(AX, rw(pES, (uint16_t)(DI + SPR_ORIGIN_Y)), 0);
            ww(pDS, DG_SPR_ROW, AX);
            for (;;) {                                    /* the cull: break to skip the object */
                DX = rw(pDS, DG_CLIP_Y2_OR_H);
                AX = rw(pDS, DG_SPR_ROW);
                sub16(DX, AX, 0);
                if ((int16_t)DX <= (int16_t)AX) break;    /* top at or below the clip's bottom */
                DX = rw(pDS, DG_CLIP_X2_OR_W);
                AX = rw(pDS, DG_SPR_COL);
                sub16(DX, AX, 0);
                if ((int16_t)DX <= (int16_t)AX) break;    /* left at or right of the clip's right */
                DX = AX;
                AX = rw(pES, (uint16_t)(DI + SPR_WIDTH));
                AX = shr16(AX, 1);
                DX = add16(DX, AX, 0);
                if (SF) break;                            /* right edge negative */
                AX = rw(pDS, DG_CLIP_LEFT);
                sub16(DX, AX, 0);
                if ((int16_t)DX < (int16_t)AX) break;     /* right edge left of the clip */
                AX = rw(pDS, DG_SPR_ROW);
                DX = AX;
                AX = rw(pES, (uint16_t)(DI + SPR_HEIGHT));
                DX = add16(DX, AX, 0);
                if (SF) break;                            /* bottom row negative */
                AX = rw(pDS, DG_CLIP_TOP);
                sub16(DX, AX, 0);
                if ((int16_t)DX < (int16_t)AX) break;     /* bottom above the clip */
                push16(BX);
                push16(DI);
                if ((c = call_near(sprites_ega_spr_draw, RET_WALK_SPR_DRAW)) != 0) return c;
                DI = pop16();
                BX = pop16();
                break;
            }
        }
        BX = pop16();                                     /* the next list entry */
        SET_ES(pop16());
        BX = add16(BX, 4, 0);
    }
    SET_ES(pop16());
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _ega_spr_clip (0F50h, near): ES:DI = the object, _spr_col/_spr_row its top left (bytes, rows).
   _spr_skip_cols/_spr_skip_rows = what is cut off at the left/top (else _spr_dst_col/_spr_dst_row
   = how far into the clip it starts), _blit_width (bytes: width / 2, one more byte counted for
   the shifted bits when testing the right edge) and _blit_rows = what is left, _spr_dst_off = the
   page offset of its first byte, _blit_clip_flags bit 1 = cut at the left, bit 0 = at the right.
   AX = 0 rejected (an empty or negative width or row count, or 100 rows or more), else odd. */
uint32_t sprites_ega_spr_clip(void)
{
    wb(pDS, DG_BLIT_CLIP_FLAGS, 0);
    ww(pDS, DG_SPR_DST_COL, 0);
    AX = sub16(rw(pDS, DG_CLIP_LEFT), rw(pDS, DG_SPR_COL), 0);
    if (SF) {                                             /* starts inside the clip */
        AX = neg16(AX);
        ww(pDS, DG_SPR_DST_COL, AX);
        AX = logic16(0);
    }
    ww(pDS, DG_SPR_SKIP_COLS, AX);
    if (logic16(AX) != 0)
        wb(pDS, DG_BLIT_CLIP_FLAGS, logic8((uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | BLIT_FLAG_CUT_LEFT)));
    AX = sub16(rw(pDS, DG_CLIP_X2_OR_W), rw(pDS, DG_SPR_COL), 0);
    if (!SF) {
        BX = rw(pES, (uint16_t)(DI + SPR_WIDTH));
        BX = shr16(BX, 1);
        BX = inc16(BX);
        AX = sub16(AX, BX, 0);
    }
    if (!SF) {                                            /* no cut at the right */
        AX = rw(pES, (uint16_t)(DI + SPR_WIDTH));
        AX = shr16(AX, 1);
        AX = sub16(AX, rw(pDS, DG_SPR_SKIP_COLS), 0);
        if (SF) AX = logic16(0);
    } else {                                              /* cut: _clip_x2_or_w - column - skipped */
        AX = neg16(rw(pDS, DG_SPR_SKIP_COLS));
        AX = add16(AX, rw(pDS, DG_CLIP_X2_OR_W), 0);
        AX = sub16(AX, rw(pDS, DG_SPR_COL), 0);
        wb(pDS, DG_BLIT_CLIP_FLAGS, logic8((uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | BLIT_FLAG_CUT_RIGHT)));
    }
    ww(pDS, DG_BLIT_WIDTH, AX);
    ww(pDS, DG_SPR_DST_ROW, 0);
    AX = sub16(rw(pDS, DG_CLIP_TOP), rw(pDS, DG_SPR_ROW), 0);
    if (SF) {
        AX = neg16(AX);
        ww(pDS, DG_SPR_DST_ROW, AX);
        AX = logic16(0);
    }
    ww(pDS, DG_SPR_SKIP_ROWS, AX);
    AX = add16(rw(pDS, DG_CLIP_TOP), rw(pDS, DG_CLIP_H_OR_Y2), 0);
    AX = sub16(AX, rw(pDS, DG_SPR_ROW), 0);
    if (!SF) AX = sub16(AX, rw(pES, (uint16_t)(DI + SPR_HEIGHT)), 0);
    if (!SF) {                                            /* no cut at the bottom */
        AX = neg16(rw(pDS, DG_SPR_SKIP_ROWS));
        AX = add16(AX, rw(pES, (uint16_t)(DI + SPR_HEIGHT)), 0);
    } else {                                              /* cut: top + height - row - skipped */
        AX = neg16(rw(pDS, DG_SPR_SKIP_ROWS));
        AX = add16(AX, rw(pDS, DG_CLIP_TOP), 0);
        AX = add16(AX, rw(pDS, DG_CLIP_H_OR_Y2), 0);
        AX = sub16(AX, rw(pDS, DG_SPR_ROW), 0);
    }
    ww(pDS, DG_BLIT_ROWS, AX);
    AX = add16(rw(pDS, DG_SPR_DST_ROW), rw(pDS, DG_CLIP_TOP), 0);
    if (logic16(AX) != 0) {
        BL = EGA_ROW_BYTES;
        mul8(BL);                                         /* the row's offset: AL * 40 */
    }
    AX = add16(AX, rw(pDS, DG_DRAW_BASE_OFF), 0);
    AX = add16(AX, rw(pDS, DG_SPR_DST_COL), 0);
    AX = add16(AX, rw(pDS, DG_CLIP_LEFT), 0);
    ww(pDS, DG_SPR_DST_OFF, AX);
    AX = logic16(rw(pDS, DG_BLIT_WIDTH));
    if ((int16_t)AX > 0) {
        AX = logic16(rw(pDS, DG_BLIT_ROWS));
        if ((int16_t)AX > 0) {
            sub16(AX, SPR_ROWS_LIMIT, 0);
            if ((int16_t)AX < SPR_ROWS_LIMIT) {
                AX = logic16((uint16_t)(AX | 1));
                SP = (uint16_t)(SP + 2);
                return ASM_RET;
            }
        }
    }
    AX = logic16(0);                                      /* rejected */
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _ega_spr_draw (103Dh, near): ES:DI = the object. _ega_spr_clip, its answer not tested (the blit
   returns at once only for a row count of 0 or less); then the blit descriptor _blit_desc: the
   shift, the source = the image + skipped rows x 2 x width (its low byte, an 8-bit multiply) + 4
   x skipped columns (four plane bytes a column), the destination = the page + _spr_dst_off,
   strides 40 and width / 2 (its low byte), blit mode 0; and _ega_blit with DS:SI = it. */
uint32_t sprites_ega_spr_draw(void)
{
    uint32_t c;
    uint16_t img_off;
    if ((c = call_near(sprites_ega_spr_clip, RET_DRAW_SPR_CLIP)) != 0) return c;
    AX = rw(pDS, DG_SPR_SKIP_ROWS);
    if (logic16(AX) != 0) {
        BL = rb(pES, (uint16_t)(DI + SPR_WIDTH));
        BL = add8(BL, BL, 0);
        mul8(BL);
    }
    AX = add16(AX, rw(pDS, DG_SPR_SKIP_COLS), 0);
    AX = add16(AX, rw(pDS, DG_SPR_SKIP_COLS), 0);
    AX = add16(AX, rw(pDS, DG_SPR_SKIP_COLS), 0);
    AX = add16(AX, rw(pDS, DG_SPR_SKIP_COLS), 0);
    ww(pDS, DG_SPR_SRC_OFF, AX);
    AX = rw(pDS, DG_BLIT_WIDTH);
    DX = rw(pES, (uint16_t)(DI + SPR_WIDTH));
    DX = shr16(DX, 1);
    CL = EGA_ROW_BYTES;
    CL = sub8(CL, AL, 0);
    CH = logic8(0);
    DH = CH;
    wb(pDS, DG_BLIT_MODE, 0);
    push16(asm_es);
    push16(DI);
    AL = rb(CODE, CS_BLT_X_SHIFT);
    wb(pDS, DG_BLIT_SHIFT, AL);
    img_off = rw(pES, (uint16_t)(DI + SPR_IMAGE));        /* les bp,es:[di+SPR_IMAGE] */
    SET_ES(rw(pES, (uint16_t)(DI + SPR_IMAGE_SEG)));
    BP = img_off;
    BP = add16(BP, rw(pDS, DG_SPR_SRC_OFF), 0);
    ww(pDS, DG_BLIT_DESC, BP);
    AX = asm_es;
    ww(pDS, DG_BLIT_SRC_SEG, AX);
    SI = rw(pDS, DG_SPR_DST_OFF);
    ww(pDS, DG_BLIT_DST_OFF, SI);
    AX = rw(pDS, DG_DRAW_BASE_SEG);
    ww(pDS, DG_BLIT_DST_SEG, AX);
    ww(pDS, DG_BLIT_DST_STRIDE, EGA_ROW_BYTES);
    ww(pDS, DG_BLIT_SRC_STRIDE, DX);
    SI = DG_BLIT_DESC;
    if ((c = asm_call(ASM_JMP(SPR_SEG, OFF_EGA_BLIT), RET_DRAW_EGA_BLIT)) != 0) return c;
    DI = pop16();
    SET_ES(pop16());
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}
