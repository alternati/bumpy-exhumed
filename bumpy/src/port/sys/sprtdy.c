/* sprtdy.c: the Tandy driver of SPRITES.ASM (segment 0CECh, CODE_SPRITES, offsets 25E6h-2CE7h) as
   readable C, M7: the translation's code for this range (asm2c's src/port/x86/sprites.c,
   which keeps the rest of the module) is no longer reached; sys/glue.c's rows send each routine
   here (find_glue is asked before the translation).

   Video mode 3 (Tandy 320x200, 16 colours, 4 bits a pixel, 160 bytes a row). NOT LIVE in this
   release: GFXMODE's _mode_avail offers only modes 1 and 2, so no session reaches this code; its
   proof is tools/fuzz/fuzz_targets.py's "SPRITES Tandy" block, every routine against
   the original's bytes in Unicorn. The far entries (_sprite_bank_fixup_far, _blit_desc_draw_far,
   _rect_show_far, _sprite_list_draw_far, _clip_rect_set_far; not this file's) call the handlers of
   their per-mode tables near: entry 3 of each is a routine here.

   The Tandy page is interleaved: rows 0, 4, 8.. in the first bank of video memory, rows 1, 5, 9.. in
   the second, TDY_BANK_STEP (2000h) bytes on, and so on for four banks.

   Everything a caller can see is as the original leaves it: the registers, the flags (each exit's
   last flag-setting instruction, and the carry that survives to an exit through instructions that
   keep it), every memory write in order, the cs: variables (blt_*), the patched jump, and the
   emulated stack: every push, and the return address of each internal call (pushed and popped on
   the emulated stack as the CPU did, though the call is a C call). No port I/O.

   Self-modifying code: _tdy_blit writes the row handler for the blit's width (tblt_handlers[width])
   into the immediate of the `mov ax,0 / jmp ax` at tblt_handler_patch (2BE3h): the word at 2BE4h of
   CODE_SPRITES, the same value at the same moment as the original. The jump reads that word back
   from CODE_SPRITES (tblt_patched_jump) and runs the routine it names; an offset that is none of the
   row routines stops the port (asm_halt_at) instead of guessing. The fuzz host compares the code
   block after every case, so a wrong or missing patch differs.

   Left out as unreachable (nothing jumps or falls into them; the far entries' tables name only the
   routines below): the alternate cull entry tdy_dead_cull* (292Fh-2974h, which would fall into
   tdy_spr_clip), the blit-mode-1 source offset tdy_dead_m1* (2A8Ah-2AB5h, after an unconditional
   jump) and the `jmp tblt_done` after tblt_done's retn (2BE1h).

   Latent bugs of the original, kept (none can show: the mode cannot be chosen):
   - tdy_rect_show and tdy_spr_clip use the ADDRESS of _draw_base_off (DGROUP:56E2h) as the page,
     not its contents: rect_show copies from DGROUP, the sprites are drawn into DGROUP;
   - tdy_rect_show steps its source 80 bytes per y but 160 bytes per row;
   - tdy_clip_rect_set takes its arguments as left, right, top, bottom (they are left, top, right,
     bottom) and writes _clip_x2_or_w/_clip_y2_or_h, which the Tandy clip does not read;
   - tdy_spr_draw ignores tdy_spr_clip's verdict (it draws a rejected sprite all the same);
   - tdy_draw_desc reads the object's image pointer through DS, not ES;
   - the source offset and stride use the low byte of width / 2 (8-bit mul, `mov dh,ch`), and the
     destination row the low byte of the row (8-bit mul by 160). */
#include <stdint.h>
#include <stdio.h>
#include "x86/asmrt.h"

#define SPR_SEG       0x0CEC
#define DGROUP_SEG    ((uint16_t)(0x103B + PORT_LOAD_SEG))
#define TDY_VIDEO_SEG 0xB800      /* SEG_COLOR_VIDEO */

/* this part's routines (offsets in 0CECh) */
#define OFF_TDY_RECT_SHOW       0x25E6
#define OFF_TDY_IMAGE_FIXUP     0x266A
#define OFF_TDY_BANK_FIXUP      0x27F2
#define OFF_TDY_CLIP_RECT_SET   0x283D
#define OFF_TDY_LIST_DRAW       0x286B
#define OFF_TDY_SPR_LIST_SET    0x2876
#define OFF_TDY_SPR_LIST_DRAW   0x288A
#define OFF_TDY_SPR_CLIP        0x2975
#define OFF_TDY_SPR_DRAW        0x2A59
#define OFF_TDY_BLIT            0x2AF0
#define OFF_TBLT_JMP_ENTRY      0x2B5C   /* tblt_setup's `jmp ax` to the row entry */
#define OFF_TBLT_ROW            0x2B5E   /* one row of bytes */
#define OFF_TBLT_ROW_NEXT       0x2BAE   /* the next row, or the end */
#define OFF_TBLT_ROW_START      0x2BBF   /* a row's set-up */
#define OFF_TBLT_HANDLER_PATCH  0x2BE3   /* mov ax,0 (patched) / jmp ax */
#define OFF_TBLT_PATCHED_JMP    0x2BE6   /* its jmp ax */

/* the return addresses of the internal calls (IP after each) */
#define RET_BANK_IMAGE_FIXUP    0x2837
#define RET_LIST_DRAW_SET       0x2875
#define RET_LIST_SET_DRAW       0x2889
#define RET_WALK_SPR_DRAW       0x2920
#define RET_DRAW_CLIP           0x2A5C
#define RET_DRAW_BLIT           0x2AED

/* tables in the code block */
#define CS_TDY_NIBBLE_MASKS     0x2BE8   /* 256 bytes: the destination mask for a source byte */
#define CS_TBLT_STEP_MODE       0x3335   /* per blit mode, 6 bytes: handler list, row entry, step */
#define TBLT_STEP_MODE_SIZE     6
#define CS_TBLT_HANDLERS        0x333B   /* 96 row handlers, by width in bytes */
#define TBLT_HANDLERS_COUNT     96
#define CS_TBLT_EDGE_MASK       0x33FB   /* by shift / 4: FFh (no shift), 0Fh (4 bits) */

/* cs: variables */
#define CS_BLT_DST_ROW_STEP     0x320F   /* destination stride - width */
#define CS_BLT_SRC_ROW_STEP     0x3211   /* source stride - width */
#define CS_BLT_ROWS_LEFT        0x3213
#define CS_BLT_CLIP_BITS        0x3215   /* bit 1: the row starts with the bits of the byte before */
#define CS_BLT_X_SHIFT          0x3216   /* 0 or 4: the pixel's nibble */

/* DGROUP variables */
#define DG_DRAW_BASE_OFF   0x56E2
#define DG_SPR_SRC_OFF     0x56E6
#define DG_SPR_DST_OFF     0x56E8
#define DG_SPRITE_LIST     0x6809
#define DG_SPRITE_LIST_SEG 0x680B
#define DG_CLIP_LEFT       0x680D
#define DG_CLIP_X2_OR_W    0x680F
#define DG_CLIP_TOP        0x6811
#define DG_CLIP_Y2_OR_H    0x6813
#define DG_CLIP_W_OR_X2    0x6815   /* the clip's right edge, in bytes (exclusive) */
#define DG_CLIP_H_OR_Y2    0x6817   /* its bottom row (exclusive) */
#define DG_SPR_DST_COL     0x6819
#define DG_SPR_DST_ROW     0x681B
#define DG_SPR_SKIP_ROWS   0x681D
#define DG_SPR_SKIP_COLS   0x681F
#define DG_SPR_COL         0x6821
#define DG_SPR_ROW         0x6823
#define DG_BLIT_DESC       0x6825   /* the descriptor (BLITD) the sprites are blitted with */
#define DG_BLIT_SRC_SEG    0x6827
#define DG_BLIT_DST_OFF    0x682D
#define DG_BLIT_DST_SEG    0x682F
#define DG_BLIT_SRC_STRIDE 0x6831
#define DG_BLIT_DST_STRIDE 0x6833
#define DG_BLIT_WIDTH      0x6835
#define DG_BLIT_ROWS       0x6837
#define DG_BLIT_MODE       0x683A
#define DG_BLIT_SHIFT      0x683B
#define DG_BLIT_CLIP_FLAGS 0x683C

/* the blit descriptor (BLITD.INC) */
#define BLITD_SRC          0x00
#define BLITD_DST          0x08
#define BLITD_SRC_STRIDE   0x0C
#define BLITD_DST_STRIDE   0x0E
#define BLITD_WIDTH        0x10
#define BLITD_ROWS         0x12
#define BLITD_MODE         0x15
#define BLITD_SHIFT        0x16
#define BLITD_CLIP_FLAGS   0x17

/* a sprite object (SPROBJ) */
#define SPR_X        0x00
#define SPR_Y        0x02
#define SPR_FLAGS    0x0A
#define SPR_IMAGE    0x0C
#define SPR_WIDTH    0x10
#define SPR_HEIGHT   0x12
#define SPR_ORIGIN_X 0x14
#define SPR_ORIGIN_Y 0x16
#define SPRF_DRAW    0x80

/* a Tandy bank image's header: big-endian words before the image */
#define TIMG_ROWS    0x24     /* rows */
#define TIMG_BYTES   0x22     /* bytes a row: / 4, the 8-byte groups */
#define TIMG_FORMAT  0x16     /* 3: four planes, converted */
#define TIMG_PLANAR  3
#define TIMG_GROUP   8        /* four plane words */

#define TDY_ROW_BYTES      0xA0
#define TDY_BANK_STEP      0x2000
#define TDY_BANKS          4
#define BANK_ENTRY_SKIP    0xFFFF
#define BANK_IMAGE_OFF     0x800
#define SPR_ROWS_LIMIT     100
#define CLIPF_RIGHT        1      /* _blit_clip_flags: cut at the right */
#define CLIPF_LEFT         2      /* cut at the left: the row takes the bits of the byte before */

static uint16_t swap16(uint16_t v) { return (uint16_t)(v << 8 | v >> 8); }

/* the near return of an internal routine: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

/* ---- tdy_rect_show (25E6h) ---------------------------------------------------------------------- */

/* Copies the rectangle (x0, x1, y0, y1 at the caller's [bp+4..0Ah]) to the screen at B800h, four
   rows a turn, one into each bank. Width: x / 2 bytes rounded out to words; rows from y0 rounded
   down to 4. dx = 0 turns runs 65536. DS:SI the page (see the head: DGROUP's address of
   _draw_base_off), ES:DI the screen; the string moves go by DF as the CPU's. */
static void tdy_rect_show(void)
{
    uint16_t x0 = rw(pSS, BP + 4), x1 = rw(pSS, BP + 6), y0 = rw(pSS, BP + 8), y1 = rw(pSS, BP + 0xA);
    int bank;

    DI = (uint16_t)((x0 >> 1) & 0xFFFE);                         /* the first byte column, even */
    CX = (uint16_t)((uint16_t)((uint16_t)((((x1 >> 1) + 1) & 0xFFFE) - DI) + 1) >> 1);   /* words a row */
    BX = (uint16_t)(y0 & 0xFFFC);
    DX = (uint16_t)((uint16_t)(y1 - BX) >> 2);                   /* turns of four rows */
    SET_ES(TDY_VIDEO_SEG);
    AL = 0x28;
    mul8(BL);                                                   /* AX = y0 / 4 * 160 (8-bit) */
    BX = CX;
    SI = (uint16_t)(DG_DRAW_BASE_OFF + DI);
    DI = (uint16_t)(DI + AX);
    AX = (uint16_t)(AX + AX);
    SI = (uint16_t)(SI + AX);
    AX = (uint16_t)(BX + BX);                                   /* bytes a row */
    BP = TDY_ROW_BYTES;
    do {
        for (bank = 0; bank < TDY_BANKS; bank++) {
            for (CX = BX; CX; CX--) {                           /* rep movsw */
                ww(pES, DI, rw(pDS, SI));
                SI = (uint16_t)(SI + STEP(2));
                DI = (uint16_t)(DI + STEP(2));
            }
            SI = (uint16_t)(SI - AX);
            DI = (uint16_t)(DI - AX);
            if (bank < TDY_BANKS - 1) {
                DI = (uint16_t)(DI + TDY_BANK_STEP);            /* the next bank */
            } else {
                DI = (uint16_t)(DI - (TDY_BANKS - 1) * TDY_BANK_STEP);   /* back to the first, a row on */
                DI = (uint16_t)(DI + BP);
            }
            SI = add16(SI, BP, 0);
        }
        DX = dec16(DX);
    } while (!ZF);
}

uint32_t sprtdy_rect_show(void)
{
    tdy_rect_show();
    near_ret();
    return ASM_RET;
}

/* ---- tdy_image_fixup (266Ah), tdy_bank_fixup (27F2h) -------------------------------------------- */

/* One 8-byte group of a planar image, in place at DS:SI: its four plane words (big-endian) are
   taken into AX, BX, CX, DX, and the pixels are gathered 4 bits a pixel into four words: for each
   of 16 steps, one bit from DX, CX, BX, AX in turn is rotated through the carry into DI. The
   rotations are RCLs and go through the carry in a chain, as the original's: each `rcl di,1` passes
   DI's top bit on to the next plane register's low bit. A bit fed into a plane register needs 16
   more rotations to come out, so the stored words hold the planes' bits only; the carry (its first
   value from the code before) shows only in the flags the routine returns with, and is kept
   exactly (a planted plain `add si,8` was caught by the flags alone). Each finished word is stored
   byte-swapped and stays in DI. CX, DX, DI pushed and popped around it. */
static void tfix_group(void)
{
    int w, px;

    push16(CX);
    push16(DX);
    push16(DI);
    AX = swap16(rw(pDS, SI));
    BX = swap16(rw(pDS, SI + 2));
    CX = swap16(rw(pDS, SI + 4));
    DX = swap16(rw(pDS, SI + 6));
    for (w = 0; w < 4; w++) {
        for (px = 0; px < 4; px++) {
            DX = rcl16(DX, 1); DI = rcl16(DI, 1);
            CX = rcl16(CX, 1); DI = rcl16(DI, 1);
            BX = rcl16(BX, 1); DI = rcl16(DI, 1);
            AX = rcl16(AX, 1); DI = rcl16(DI, 1);
        }
        DI = swap16(DI);                    /* xchg di,ax / xchg al,ah / mov [si+2w],ax / xchg di,ax */
        ww(pDS, SI + 2 * w, DI);
    }
    DI = pop16();
    DX = pop16();
    CX = pop16();
}

/* ES:DI = a bank entry, now a far pointer to an image. If its header says rows > 0, bytes / 4 > 0
   and format 3, converts each row's groups (tfix_group). Every register and DS are kept. */
static void tdy_image_fixup(void)
{
    push16(asm_ds);
    push16(DI);
    push16(SI);
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    {
        uint16_t off = rw(pES, DI), seg = rw(pES, DI + 2);   /* lds di,es:[di] */
        DI = off;
        SET_DS(seg);
    }
    CX = logic16(swap16(rw(pDS, DI - TIMG_ROWS)));             /* rows */
    if (!SF && !ZF) {
        SI = DI;
        for (;;) {
            AX = (uint16_t)(swap16(rw(pDS, DI - TIMG_BYTES)) >> 2);
            DX = logic16(AX);                                   /* groups a row */
            if (SF || ZF)
                break;
            AX = swap16(rw(pDS, DI - TIMG_FORMAT));
            sub16(AX, TIMG_PLANAR, 0);
            if (!ZF)
                break;
            do {
                tfix_group();
                SI = add16(SI, TIMG_GROUP, 0);
                DX = dec16(DX);
            } while (!ZF);
            if (--CX == 0)                                      /* loop: no flags */
                break;
        }
    }
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
    SI = pop16();
    DI = pop16();
    SET_DS(pop16());
}

uint32_t sprtdy_image_fixup(void)
{
    tdy_image_fixup();
    near_ret();
    return ASM_RET;
}

/* The bank at the caller's [bp+4] (a far pointer): 4-byte entries, each a big-endian 32-bit offset
   from the bank's segment. A first word of FFFFh skips the entry, a zero entry ends the bank; else
   the entry becomes the far pointer (segment = bank + offset / 16, offset = offset % 16 + 800h) and
   its image is converted. The high word's swap and `ror 4` make it the segment's high part. */
static void tdy_bank_fixup(void)
{
    {
        uint16_t off = rw(pSS, BP + 4), seg = rw(pSS, BP + 6);   /* les di,[bp+a_ptr] */
        DI = off;
        SET_ES(seg);
    }
    for (;; DI = (uint16_t)(DI + 4)) {
        AX = asm_es;
        BX = rw(pES, DI);
        sub16(BX, BANK_ENTRY_SKIP, 0);
        if (ZF)
            continue;
        BX = ror16(swap16(BX), 4);              /* the high word: segment bits 12-15 and 0-11 */
        AX = (uint16_t)(AX + BX);
        CX = BX;
        BX = rw(pES, DI + 2);
        CX = logic16((uint16_t)(CX | BX));
        if (ZF)
            break;                              /* the end of the bank */
        BX = swap16(BX);                        /* the low word */
        CX = (uint16_t)((BX & 0xF) + BANK_IMAGE_OFF);
        BX = (uint16_t)((BX & 0xFFF0) >> 4);
        AX = (uint16_t)(AX + BX);
        ww(pES, DI + 2, AX);
        ww(pES, DI, CX);
        push16(RET_BANK_IMAGE_FIXUP);
        tdy_image_fixup();
        near_ret();
    }
}

uint32_t sprtdy_bank_fixup(void)
{
    tdy_bank_fixup();
    near_ret();
    return ASM_RET;
}

/* ---- tdy_clip_rect_set (283Dh) ------------------------------------------------------------------ */

/* The clip from the caller's [bp+4..0Ah], read as left, right, top, bottom (see the head): left
   and width in bytes (x / 2, even), top and height in rows. */
static void tdy_clip_rect_set(void)
{
    CX = (uint16_t)(((rw(pSS, BP + 6) >> 1) + 1) & 0xFFFE);
    DI = (uint16_t)((rw(pSS, BP + 4) >> 1) & 0xFFFE);
    CX = (uint16_t)(CX - DI);
    ww(pDS, DG_CLIP_LEFT, DI);
    ww(pDS, DG_CLIP_X2_OR_W, CX);
    DI = rw(pSS, BP + 8);
    ww(pDS, DG_CLIP_TOP, DI);
    CX = sub16(rw(pSS, BP + 0xA), DI, 0);
    ww(pDS, DG_CLIP_Y2_OR_H, CX);
}

uint32_t sprtdy_clip_rect_set(void)
{
    tdy_clip_rect_set();
    near_ret();
    return ASM_RET;
}

/* ---- _tdy_blit (2AF0h) and its row code ---------------------------------------------------------- */

/* The registers of the row code: ES:BP the source, DS:SI the destination, DH the bytes left in the
   row, DL the edge mask (the bits of a rotated byte that stay in it), DI the mask table (an offset
   in the code block: tdy_nibble_masks), CL the shift, BL the bits carried into the next byte. A
   destination byte keeps the pixels whose nibble in the source byte is 0 (the table) and takes the
   source byte's pixels. */

/* tblt_row (2B5Eh): one row of DH bytes (DH 0: 256). With no shift (CL 0) a plain copy; else each
   byte is rotated by the shift, its part under DL joins the bits carried over, the rest is carried
   on. DX is kept. Ends with the clip bit 0 test, which does nothing (both ways lead to the next row). */
static void tblt_row(void)
{
    push16(DX);
    if (logic8(CL) == 0) {
        do {                                                    /* tblt_byte_plain */
            BL = rb(pES, BP);
            BP = (uint16_t)(BP + 1);
            BH = 0;
            AL = (uint8_t)(rb(CODE_SPRITES, (uint16_t)(BX + DI)) & rb(pDS, SI));
            AL = logic8((uint8_t)(AL | BL));
            wb(pDS, SI, AL);
            SI = (uint16_t)(SI + 1);
            DH = dec8(DH);
        } while (!ZF);
        DX = pop16();
        return;
    }
    do {                                                        /* tblt_byte_shift */
        AL = rb(pES, BP);
        BP = (uint16_t)(BP + 1);
        CL = rb(CODE_SPRITES, CS_BLT_X_SHIFT);
        AL = ror8(AL, CL);
        AH = AL;
        AL = (uint8_t)(AL & DL);
        BL = (uint8_t)(BL | AL);
        BH = 0;
        AL = (uint8_t)(rb(pDS, SI) & rb(CODE_SPRITES, (uint16_t)(BX + DI)));
        AL = (uint8_t)(AL | BL);
        wb(pDS, SI, AL);
        SI = (uint16_t)(SI + 1);
        BL = logic8((uint8_t)(AH & (uint8_t)~DL));             /* carried to the next byte */
        DH = dec8(DH);
    } while (!ZF);
    DX = pop16();
    AL = logic8((uint8_t)(rb(CODE_SPRITES, CS_BLT_CLIP_BITS) & CLIPF_RIGHT));
}

/* tblt_row_next (2BAEh): 0 after the last row; else both pointers go on by their row steps */
static int tblt_row_next(void)
{
    ww(CODE_SPRITES, CS_BLT_ROWS_LEFT, dec16(rw(CODE_SPRITES, CS_BLT_ROWS_LEFT)));
    if (SF)
        return 0;
    BP = add16(BP, rw(CODE_SPRITES, CS_BLT_SRC_ROW_STEP), 0);
    SI = add16(SI, rw(CODE_SPRITES, CS_BLT_DST_ROW_STEP), 0);
    return 1;
}

/* tblt_row_start (2BBFh): the shift, the mask table, nothing carried; with clip flag bit 1 (cut at
   the left) the byte before the row is rotated in as the carry */
static void tblt_row_start(void)
{
    CL = rb(CODE_SPRITES, CS_BLT_X_SHIFT);
    DI = CS_TDY_NIBBLE_MASKS;
    BL = 0;
    AL = logic8((uint8_t)(rb(CODE_SPRITES, CS_BLT_CLIP_BITS) & CLIPF_LEFT));
    if (!ZF) {
        BL = ror8(rb(pES, (uint16_t)(BP - 1)), CL);
        BL = logic8((uint8_t)(BL & (uint8_t)~DL));
    }
}

/* tblt_handler_patch (2BE3h): `mov ax,<patched>` / `jmp ax`. The immediate is read back from the
   code block, where tblt_setup wrote it: the jump goes where the patch says. */
static uint16_t tblt_patched_jump(void)
{
    AX = rw(CODE_SPRITES, OFF_TBLT_HANDLER_PATCH + 1);
    return AX;
}

/* tblt_setup (2B0Ch): the row steps (stride - width on both sides), the step-mode entry for the
   blit mode (6 bytes at tblt_step_mode + mode * 6: the handler list, the row entry), the PATCH (the
   handler list's word for the width, written into the code block at tblt_handler_patch + 1), the
   pointers (ES:BP the source, DS:SI the destination), DH the width, DL the shift's edge mask.
   Returns the row entry (AX). Mode 0 is the only entry of tblt_step_mode: its list is
   tblt_handlers (96 words, widths 0-95: tblt_row_next for 0, tblt_row for the rest) and its entry
   tblt_row_start. A width of 96 or more reads past the table (96: tblt_edge_mask's 0FFFh; the
   original then jumps to that offset, into other code); a mode above 0 takes its entry from inside
   tblt_handlers (and, as the handler list, the code at the word there). These offsets are read from
   the code block as the original reads them; the jumps then halt the port on any target that is
   not a row routine (tblt_rows). */
static uint16_t tblt_setup(void)
{
    uint16_t width = rw(pDS, SI + BLITD_WIDTH), entry;

    AX = (uint16_t)(rw(pDS, SI + BLITD_DST_STRIDE) - width);
    ww(CODE_SPRITES, CS_BLT_DST_ROW_STEP, AX);
    CX = (uint16_t)(rw(pDS, SI + BLITD_SRC_STRIDE) - width);   /* the source row step */
    AL = rb(pDS, SI + BLITD_MODE);
    AH = 0;
    DH = (uint8_t)width;
    entry = (uint16_t)(CS_TBLT_STEP_MODE + AX * TBLT_STEP_MODE_SIZE);
    DI = rw(CODE_SPRITES, entry);                                  /* the handler list */
    AX = rw(CODE_SPRITES, (uint16_t)(DI + 2 * width));            /* the width's handler */
    ww(CODE_SPRITES, OFF_TBLT_HANDLER_PATCH + 1, AX);             /* THE PATCH */
    AX = rw(CODE_SPRITES, (uint16_t)(entry + 2));                  /* the row entry */
    {
        uint16_t so = rw(pDS, SI + BLITD_SRC), ss = rw(pDS, SI + BLITD_SRC + 2);
        uint16_t dof = rw(pDS, SI + BLITD_DST), dseg = rw(pDS, SI + BLITD_DST + 2);
        BP = so;
        SET_ES(ss);
        SI = dof;
        SET_DS(dseg);
    }
    BL = rb(CODE_SPRITES, CS_BLT_X_SHIFT);
    BH = 0;
    BX = sar16(sar16(BX, 1), 1);
    DL = rb(CODE_SPRITES, (uint16_t)(CS_TBLT_EDGE_MASK + BX));
    ww(CODE_SPRITES, CS_BLT_SRC_ROW_STEP, CX);
    return AX;
}

/* The row loop, entered at `target` (tblt_setup's jump): row start, the patched jump to the row's
   handler (tblt_row, or tblt_row_next for a width of 0), the next row, until the rows run out. */
static void tblt_rows(uint16_t target, uint16_t site)
{
    char why[96];

    for (;;) {
        switch (target) {
        case OFF_TBLT_ROW_START:
            tblt_row_start();
            target = tblt_patched_jump();
            site = OFF_TBLT_PATCHED_JMP;
            break;
        case OFF_TBLT_ROW:
            tblt_row();
            target = OFF_TBLT_ROW_NEXT;
            break;
        case OFF_TBLT_ROW_NEXT:
            if (!tblt_row_next())
                return;
            target = OFF_TBLT_ROW_START;
            break;
        default:
            snprintf(why, sizeof why, "_tdy_blit: jump to 0CEC:%04X, not a row routine (width or mode out of its table)",
                     target);
            asm_halt_at(SPR_SEG, site, why);
        }
    }
}

/* _tdy_blit: DS:SI = a blit descriptor (BLITD). Its rows (0 or fewer: none), each `width` source
   bytes drawn over the destination with colour 0 transparent, shifted by 0 or 4 bits. DS kept. */
static void tdy_blit(void)
{
    push16(asm_ds);
    AL = rb(pDS, SI + BLITD_CLIP_FLAGS);
    wb(CODE_SPRITES, CS_BLT_CLIP_BITS, AL);
    AL = rb(pDS, SI + BLITD_SHIFT);
    wb(CODE_SPRITES, CS_BLT_X_SHIFT, AL);
    AX = dec16(rw(pDS, SI + BLITD_ROWS));
    ww(CODE_SPRITES, CS_BLT_ROWS_LEFT, AX);
    if (!SF)
        tblt_rows(tblt_setup(), OFF_TBLT_JMP_ENTRY);
    SET_DS(pop16());
}

uint32_t sprtdy_blit(void)
{
    tdy_blit();
    near_ret();
    return ASM_RET;
}

/* ---- tdy_spr_clip (2975h), tdy_spr_draw (2A59h) -------------------------------------------------- */

/* The clip of the object at ES:DI, drawn at _spr_col (bytes), _spr_row, width / 2 bytes by height
   rows, against _clip_left, _clip_top, _clip_w_or_x2 and _clip_h_or_y2 (right and bottom,
   exclusive). Sets the skipped columns and rows, the clip flags, _blit_width, _blit_rows and
   _spr_dst_off. AX = 0 (rejected: a width or row count of 0 or less, or 100 rows or more), else
   not 0. */
static void tdy_spr_clip(void)
{
    uint16_t width2 = (uint16_t)(rw(pES, DI + SPR_WIDTH) >> 1);

    wb(pDS, DG_BLIT_CLIP_FLAGS, 0);
    ww(pDS, DG_SPR_DST_COL, 0);
    /* left: the columns left of the clip are skipped, or the sprite starts _spr_dst_col bytes in */
    AX = sub16(rw(pDS, DG_CLIP_LEFT), rw(pDS, DG_SPR_COL), 0);
    if (SF) {
        AX = (uint16_t)-AX;
        ww(pDS, DG_SPR_DST_COL, AX);
        AX = 0;
    }
    ww(pDS, DG_SPR_SKIP_COLS, AX);
    if (AX != 0)
        wb(pDS, DG_BLIT_CLIP_FLAGS, (uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | CLIPF_LEFT));
    /* right: does the sprite, width / 2 + 1 bytes, end before the clip's right edge? */
    AX = sub16(rw(pDS, DG_CLIP_W_OR_X2), rw(pDS, DG_SPR_COL), 0);
    if (!SF) {
        BX = (uint16_t)(width2 + 1);
        AX = sub16(AX, BX, 0);
    }
    if (!SF) {
        AX = sub16(width2, rw(pDS, DG_SPR_SKIP_COLS), 0);
        if (SF)
            AX = 0;
        ww(pDS, DG_BLIT_WIDTH, AX);
    } else {                                    /* cut at the right */
        AX = (uint16_t)(rw(pDS, DG_CLIP_W_OR_X2) - rw(pDS, DG_SPR_SKIP_COLS) - rw(pDS, DG_SPR_COL));
        wb(pDS, DG_BLIT_CLIP_FLAGS, (uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | CLIPF_RIGHT));
    }
    ww(pDS, DG_BLIT_WIDTH, AX);
    /* top: the rows above the clip are skipped, or the sprite starts _spr_dst_row rows down */
    ww(pDS, DG_SPR_DST_ROW, 0);
    AX = sub16(rw(pDS, DG_CLIP_TOP), rw(pDS, DG_SPR_ROW), 0);
    if (SF) {
        AX = (uint16_t)-AX;
        ww(pDS, DG_SPR_DST_ROW, AX);
        AX = 0;
    }
    ww(pDS, DG_SPR_SKIP_ROWS, AX);
    /* bottom: does the sprite end above the clip's bottom edge? */
    AX = sub16(rw(pDS, DG_CLIP_H_OR_Y2), rw(pDS, DG_SPR_ROW), 0);
    if (!SF)
        AX = sub16(AX, rw(pES, DI + SPR_HEIGHT), 0);
    if (!SF)
        AX = (uint16_t)(rw(pES, DI + SPR_HEIGHT) - rw(pDS, DG_SPR_SKIP_ROWS));
    else                                        /* cut at the bottom */
        AX = (uint16_t)(rw(pDS, DG_CLIP_H_OR_Y2) - rw(pDS, DG_SPR_SKIP_ROWS) - rw(pDS, DG_SPR_ROW));
    ww(pDS, DG_BLIT_ROWS, AX);
    /* the destination: _draw_base_off's address + row * 160 (8-bit mul) + column */
    AX = (uint16_t)(rw(pDS, DG_SPR_DST_ROW) + rw(pDS, DG_CLIP_TOP));
    if (AX != 0) {
        BL = TDY_ROW_BYTES;
        mul8(BL);
    }
    AX = (uint16_t)(AX + DG_DRAW_BASE_OFF + rw(pDS, DG_SPR_DST_COL) + rw(pDS, DG_CLIP_LEFT));
    ww(pDS, DG_SPR_DST_OFF, AX);
    if ((int16_t)rw(pDS, DG_BLIT_WIDTH) > 0) {
        AX = rw(pDS, DG_BLIT_ROWS);
        if ((int16_t)AX > 0 && (int16_t)AX < SPR_ROWS_LIMIT) {
            AX = logic16((uint16_t)(AX | 1));
            return;
        }
    }
    AX = logic16(0);                            /* tdy_clip_reject */
}

/* One object (ES:DI): clipped (the verdict is not looked at: see the head), then the blit
   descriptor at _blit_desc filled (source = the image + skipped rows * width / 2 + skipped
   columns, destination in DGROUP, strides width / 2 and 160, mode 0) and blitted. ES, DI kept. */
static void tdy_spr_draw(void)
{
    push16(RET_DRAW_CLIP);
    tdy_spr_clip();
    near_ret();
    AX = rw(pDS, DG_SPR_SKIP_ROWS);
    if (AX != 0) {
        BL = (uint8_t)(rb(pES, DI + SPR_WIDTH) >> 1);
        mul8(BL);                               /* 8-bit: AL * (width / 2, its low byte) */
    }
    AX = (uint16_t)(AX + rw(pDS, DG_SPR_SKIP_COLS));
    ww(pDS, DG_SPR_SRC_OFF, AX);
    AX = rw(pDS, DG_BLIT_WIDTH);
    DX = (uint16_t)(rw(pES, DI + SPR_WIDTH) >> 1);
    CL = (uint8_t)(TDY_ROW_BYTES - AL);
    CH = 0;
    DH = CH;                                    /* the source stride: width / 2's low byte */
    wb(pDS, DG_BLIT_MODE, 0);
    /* tdy_draw_desc */
    push16(asm_es);
    push16(DI);
    AL = rb(CODE_SPRITES, CS_BLT_X_SHIFT);
    wb(pDS, DG_BLIT_SHIFT, AL);
    {
        uint16_t off = rw(pDS, DI + SPR_IMAGE), seg = rw(pDS, DI + SPR_IMAGE + 2);  /* les bp,[di+SPR_IMAGE]: DS */
        BP = off;
        SET_ES(seg);
    }
    BP = (uint16_t)(BP + rw(pDS, DG_SPR_SRC_OFF));
    ww(pDS, DG_BLIT_DESC, BP);
    AX = asm_es;
    ww(pDS, DG_BLIT_SRC_SEG, AX);
    SI = rw(pDS, DG_SPR_DST_OFF);
    ww(pDS, DG_BLIT_DST_OFF, SI);
    AX = DGROUP_SEG;
    ww(pDS, DG_BLIT_DST_SEG, AX);
    ww(pDS, DG_BLIT_DST_STRIDE, TDY_ROW_BYTES);
    ww(pDS, DG_BLIT_SRC_STRIDE, DX);
    SI = DG_BLIT_DESC;
    push16(RET_DRAW_BLIT);
    tdy_blit();
    near_ret();
    DI = pop16();
    SET_ES(pop16());
}

uint32_t sprtdy_spr_clip(void)
{
    tdy_spr_clip();
    near_ret();
    return ASM_RET;
}

uint32_t sprtdy_spr_draw(void)
{
    tdy_spr_draw();
    near_ret();
    return ASM_RET;
}

/* ---- tdy_list_draw (286Bh), tdy_spr_list_set (2876h), tdy_spr_list_draw (288Ah) ------------------ */

/* The walker: the list at _sprite_list, far pointers to objects ended by a null one. An object is
   drawn if it has SPRF_DRAW, a width / 2 and a height not 0, and overlaps the clip: its left edge
   (x - origin x) gives the shift (its low bit: a pixel's nibble, 0 or 4, to cs:blt_x_shift) and the
   byte column (/ 2, signed), its top (y - origin y) the row. The tests are signed, the sums of edge
   and size taken in 16 bits (a negative sum is off the screen). The list's segment and the entry's
   offset are pushed around each object; BX and DI around the draw. */
static void tdy_spr_list_draw(void)
{
    {
        uint16_t off = rw(pDS, DG_SPRITE_LIST), seg = rw(pDS, DG_SPRITE_LIST_SEG);
        BX = off;
        SET_ES(seg);
    }
    for (;;) {
        push16(asm_es);                                 /* tdy_walk_obj */
        {
            uint16_t off = rw(pES, BX), seg = rw(pES, BX + 2);
            DI = off;
            SET_ES(seg);
        }
        AX = logic16((uint16_t)(asm_es | DI));
        if (ZF)
            break;                                      /* a null pointer: the list's end */
        push16(BX);
        do {                                            /* tdy_walk_test: break = skip the object */
            if (!(rb(pES, DI + SPR_FLAGS) & SPRF_DRAW))
                break;
            AX = (uint16_t)(rw(pES, DI + SPR_X) - rw(pES, DI + SPR_ORIGIN_X));
            BX = AX;
            BL = (uint8_t)((BL & 1) * 4);
            wb(CODE_SPRITES, CS_BLT_X_SHIFT, BL);
            AX = (uint16_t)((int16_t)AX >> 1);
            ww(pDS, DG_SPR_COL, AX);
            AX = (uint16_t)(rw(pES, DI + SPR_Y) - rw(pES, DI + SPR_ORIGIN_Y));
            ww(pDS, DG_SPR_ROW, AX);
            AX = (uint16_t)(rw(pES, DI + SPR_WIDTH) >> 1);
            if (AX == 0)
                break;
            AX = rw(pES, DI + SPR_HEIGHT);
            if (AX == 0)
                break;
            DX = rw(pDS, DG_CLIP_H_OR_Y2);              /* below the clip's bottom? */
            AX = rw(pDS, DG_SPR_ROW);
            if ((int16_t)DX <= (int16_t)AX)
                break;
            DX = rw(pDS, DG_CLIP_W_OR_X2);              /* right of its right edge? */
            AX = rw(pDS, DG_SPR_COL);
            if ((int16_t)DX <= (int16_t)AX)
                break;
            DX = AX;                                    /* the right end left of the clip? */
            AX = (uint16_t)(rw(pES, DI + SPR_WIDTH) >> 1);
            DX = (uint16_t)(DX + AX);
            if (DX & 0x8000)
                break;
            AX = rw(pDS, DG_CLIP_LEFT);
            if ((int16_t)DX <= (int16_t)AX)
                break;
            AX = rw(pDS, DG_SPR_ROW);                   /* the bottom above the clip's top? */
            DX = AX;
            AX = rw(pES, DI + SPR_HEIGHT);
            DX = (uint16_t)(DX + AX);
            if (DX & 0x8000)
                break;
            AX = rw(pDS, DG_CLIP_TOP);
            if ((int16_t)DX <= (int16_t)AX)
                break;
            push16(BX);
            push16(DI);
            push16(RET_WALK_SPR_DRAW);
            tdy_spr_draw();
            near_ret();
            DI = pop16();
            BX = pop16();
        } while (0);
        BX = pop16();                                   /* tdy_walk_next */
        SET_ES(pop16());
        BX = (uint16_t)(BX + 4);
    }
    SET_ES(pop16());                                    /* tdy_walk_done */
}

/* ES:BX = the list: stored in _sprite_list and, unless null, drawn (SI = ES) */
static void tdy_spr_list_set(void)
{
    ww(pDS, DG_SPRITE_LIST, BX);
    SI = asm_es;
    ww(pDS, DG_SPRITE_LIST_SEG, SI);
    AX = logic16((uint16_t)(BX | SI));
    if (!ZF) {
        push16(RET_LIST_SET_DRAW);
        tdy_spr_list_draw();
        near_ret();
    }
}

/* the list at the caller's [bp+4]: an offset of 0 draws nothing */
static void tdy_list_draw(void)
{
    {
        uint16_t off = rw(pSS, BP + 4), seg = rw(pSS, BP + 6);   /* les bx,[bp+a_list] */
        BX = off;
        SET_ES(seg);
    }
    BX = logic16(BX);
    if (!ZF) {
        push16(RET_LIST_DRAW_SET);
        tdy_spr_list_set();
        near_ret();
    }
}

uint32_t sprtdy_list_draw(void)
{
    tdy_list_draw();
    near_ret();
    return ASM_RET;
}

uint32_t sprtdy_spr_list_set(void)
{
    tdy_spr_list_set();
    near_ret();
    return ASM_RET;
}

uint32_t sprtdy_spr_list_draw(void)
{
    tdy_spr_list_draw();
    near_ret();
    return ASM_RET;
}
