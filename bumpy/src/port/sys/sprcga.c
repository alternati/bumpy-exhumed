/* sprcga.c: the CGA code of SPRITES.ASM (segment 0CECh, CODE_SPRITES, offsets 0000h-0C23h) as
   readable C, M7: these routines' addresses are taken over from the translation
   (src/port/x86/sprites.c, which keeps the rest of the module) through sys/glue.c's rows.

   Video mode 0 (CGA, 320x200 in 4 colours, 2 bits a pixel, 4 pixels a byte): the far entries of
   SPRITES dispatch to these handlers through their tables by _video_mode: cga_bank_fixup,
   cga_blit, _cga_rect_show, cga_list_draw, cga_clip_rect_set. NOT LIVE in this release: only
   modes 1 and 2 can be chosen (GFXMODE's _mode_avail), so no session reaches this code; the fuzz
   targets of tools/fuzz/fuzz_targets.py (block "SPRITES CGA") are its proof, against the
   original's bytes.

   Everything a caller can see is as the original leaves it: the registers, the flags of each
   routine's last flag-setting instruction, every memory write (DGROUP, the bank, the page, B800h)
   in order, the cs: variables in the code block, and the emulated stack: each push, and the
   return address of every internal call (they are C calls here, each pushing the return address
   the original's `call` pushes, popped by the callee's near_ret). Nothing here calls out of this
   part, and nothing does port I/O.

   The original's bugs, kept (all latent, the mode cannot be chosen):
   - _cga_rect_show and the list walker take the page as the address of _draw_base_off (DGROUP
     56E2h), not the far pointer it holds: the rectangle is copied from DGROUP, and sprites are
     drawn into DGROUP.
   - cga_list_draw ends in retf though _sprite_list_draw_far calls it near (execution leaves for
     the pushed ES:2D96h).
   - _cga_spr_draw reads the object's image pointer, and then a word 8 bytes into the image,
     through DS (no es: override). It also ignores _cga_spr_clip's answer: a rejected sprite is
     blitted all the same.
   - _cga_spr_clip's width test (cmp width,0FFFFh / je / js) rejects 7FFFh-FFFFh, not 0: a width
     of 0 passes.

   Self-modifying code (cga_blit): before each blit cga_blit writes four jump targets into its
   own code, the immediate word of each `mov ax,0 / jmp ax`:
     cblt_and_entry_patch (051Dh) and cblt_or_entry_patch (08B5h): the odd-byte step
       (cblt_and_odd_byte / cblt_or_odd_byte) for an odd row width, else the word chain's own
       patched jump (cblt_and_words_patch / cblt_or_words_patch);
     cblt_and_words_patch (053Eh) and cblt_or_words_patch (08D6h): the entry of the unrolled word
       chain for the row's count of words, from the tables cblt_and_by_words / cblt_or_by_words
       (read from the code block, indexed by width & ~1, a byte offset into a word table): the
       copy cblt_*_wN of N words left, or the row's end (cblt_*_row_next) for none.
   The C writes the same words at the same places at the same moment (CODE_SPRITES), and each row
   reads them back from the code and maps them to what they mean (blit_row_entry, blit_words):
   the odd byte or not, the count of words. A word that is none of the known targets stops the
   port (port_halt), which the original's tables cannot give for widths 0..55; a wider row reads
   past the AND table (into the OR table) and is not modelled. The fuzz host compares the code
   block after each case, so a patch written wrong, or at the wrong place, differs. */
#include <stdint.h>
#include "x86/asmrt.h"

/* SPRITES's code block: cs: variables and tables (offsets in 0CECh) */
#define CS_BLT_DST_ROW_STEP   0x320F   /* destination stride - width, added to SI after a row */
#define CS_BLT_SRC_ROW_STEP   0x3211   /* source stride - width, added to BP after a row */
#define CS_BLT_ROWS_LEFT      0x3213   /* rows - 1, counted down with dec / js */
#define CS_BLT_CLIP_BITS      0x3215   /* the descriptor's clip flags */
#define CS_CBLT_AND_BY_WORDS  0x3217   /* 28 code offsets: the AND chain's entry by count of words */
#define CS_CBLT_OR_BY_WORDS   0x324F   /* 28 code offsets: the OR chain's */
#define CS_CBLT_EDGE_MASKS    0x3287   /* FFFFh, 3FFFh, 0FFFh, 03FFh: by shift (a byte offset) */

/* cga_blit's code: the patched jumps and what they are patched with */
#define CBLT_AND_ENTRY_PATCH  0x051D   /* mov ax,0 / jmp ax: the immediate at +1 */
#define CBLT_AND_ODD_BYTE     0x0522
#define CBLT_AND_WORDS_PATCH  0x053E
#define CBLT_AND_W27          0x0543   /* cblt_and_w27; cblt_and_wN = W27 + (27 - N) * 1Eh */
#define CBLT_AND_ROW_NEXT     0x0879
#define CBLT_OR_ENTRY_PATCH   0x08B5
#define CBLT_OR_ODD_BYTE      0x08BA
#define CBLT_OR_WORDS_PATCH   0x08D6
#define CBLT_OR_W27           0x08DB
#define CBLT_OR_ROW_NEXT      0x0C0F
#define CBLT_WORD_STEP_BYTES  0x1E     /* the bytes of one unrolled word step */
#define CBLT_MAX_WORDS        27

/* the return addresses of the internal calls (IP after each call) */
#define RET_LIST_DRAW_SET     0x026C   /* cga_list_draw -> _cga_spr_list_set */
#define RET_LIST_SET_DRAW     0x0280   /* _cga_spr_list_set -> _cga_spr_list_draw */
#define RET_WALK_DRAW         0x0307   /* the walker -> _cga_spr_draw */
#define RET_DRAW_CLIP         0x0429   /* _cga_spr_draw -> _cga_spr_clip */
#define RET_DRAW_BLIT         0x048B   /* _cga_spr_draw -> cga_blit */

/* DGROUP (symbols.tsv) */
#define DG_DRAW_BASE_OFF      0x56E2
#define DG_SPR_SRC_OFF        0x56E6
#define DG_SPR_DST_OFF        0x56E8
#define DG_CGA_MASK_SEG_ADD   0x56EC
#define DG_SPRITE_LIST        0x6809   /* far pointer */
#define DG_CLIP_LEFT          0x680D
#define DG_CLIP_X2_OR_W       0x680F
#define DG_CLIP_TOP           0x6811
#define DG_CLIP_Y2_OR_H       0x6813
#define DG_CLIP_W_OR_X2       0x6815
#define DG_CLIP_H_OR_Y2       0x6817
#define DG_SPR_DST_COL        0x6819
#define DG_SPR_DST_ROW        0x681B
#define DG_SPR_SKIP_ROWS      0x681D
#define DG_SPR_SKIP_COLS      0x681F
#define DG_SPR_COL            0x6821
#define DG_SPR_ROW            0x6823
#define DG_BLIT_DESC          0x6825   /* a BLITD: _blit_desc, _blit_src_seg, ... */
#define DG_BLIT_SRC_SEG       0x6827
#define DG_BLIT_MASK_OFF      0x6829
#define DG_BLIT_MASK_SEG      0x682B
#define DG_BLIT_DST_OFF       0x682D
#define DG_BLIT_DST_SEG       0x682F
#define DG_BLIT_SRC_STRIDE    0x6831
#define DG_BLIT_DST_STRIDE    0x6833
#define DG_BLIT_WIDTH         0x6835
#define DG_BLIT_ROWS          0x6837
#define DG_BLIT_SHIFT         0x683B
#define DG_BLIT_CLIP_FLAGS    0x683C

/* the blit descriptor (BLITD.INC) */
#define BLITD_SRC             0x00
#define BLITD_MASK            0x04
#define BLITD_DST             0x08
#define BLITD_SRC_STRIDE      0x0C
#define BLITD_DST_STRIDE      0x0E
#define BLITD_WIDTH           0x10
#define BLITD_ROWS            0x12
#define BLITD_SHIFT           0x16
#define BLITD_CLIP_FLAGS      0x17
#define CLIPF_RIGHT_EDGE      0x01     /* set: no right edge byte (cga_spr_clip always sets it) */
#define CLIPF_LEFT_CUT        0x02     /* set: the mask/image byte before the row is shifted in */

/* a sprite object (SPROBJ) */
#define SPR_X                 0x00
#define SPR_Y                 0x02
#define SPR_FLAGS             0x0A
#define SPR_IMAGE             0x0C
#define SPR_WIDTH             0x10
#define SPR_HEIGHT            0x12
#define SPR_ORIGIN_X          0x14
#define SPR_ORIGIN_Y          0x16
#define SPRF_DRAW             0x80
#define IMG_MASK_BIAS         0x08     /* the word 8 bytes into the image: subtracted from its segment */

/* stack arguments (at the caller's BP) */
#define A_RECT_X0             4
#define A_RECT_X1             6
#define A_RECT_Y0             8
#define A_RECT_Y1             0x0A
#define A_CLIP_LEFT           4
#define A_CLIP_2ND            6        /* the right edge here (EGA takes it for the top) */
#define A_CLIP_3RD            8        /* the top here */
#define A_CLIP_BOTTOM         0x0A
#define A_LIST                4

#define SEG_COLOR_VIDEO       0xB800
#define CGA_BANK_ODD          0x1000   /* odd rows: 1000h words... bytes on in video memory */
#define CGA_ROW_BYTES         0x50
#define CGA_SHOW_ROW_PAIR     0x28     /* a row pair is 40 bytes into each bank: y * 40 */
#define BANK_PARA_BASE        0x0800   /* added to a bank entry's offset nibble */

#define dgw(off)              rw(pDS, (off))
#define dgww(off, v)          ww(pDS, (off), (uint16_t)(v))

/* the near return of a routine: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

static uint16_t swap_bytes(uint16_t v) { return (uint16_t)(v << 8 | v >> 8); }

/* ---- _cga_rect_show (0000h) ------------------------------------------------------------------
   Copies the rectangle x0..x1, y0..y1 ([bp+4..0Ah], the caller's frame) of the page to video
   memory at B800h, two rows a turn (even rows at the bank's offset, odd rows 1000h further on),
   in words: the left edge rounded down to an even byte (x / 4), the right one up. The page is
   DGROUP at offset _draw_base_off (the address, not the pointer: the original's bug). y1 - y0
   rounded is the count of row pairs; 0 would run 65536 pairs (dec / jne). Ends with BP = 80. */
uint32_t sprcga_rect_show(void)
{
    uint16_t row_bytes;

    CX = (uint16_t)(((rw(pSS, BP + A_RECT_X1) >> 2) + 1) & 0xFFFE);   /* right edge, bytes */
    DI = (uint16_t)((rw(pSS, BP + A_RECT_X0) >> 2) & 0xFFFE);          /* left edge */
    CX = (uint16_t)((uint16_t)(CX - DI + 1) >> 1);                     /* words a row */
    BX = (uint16_t)(rw(pSS, BP + A_RECT_Y0) & 0xFFFE);                 /* the first row pair */
    DX = (uint16_t)((uint16_t)(rw(pSS, BP + A_RECT_Y1) - BX) >> 1);    /* row pairs */
    AX = SEG_COLOR_VIDEO;
    SET_ES(AX);
    AL = CGA_SHOW_ROW_PAIR;
    mul8(BL);                                    /* AX = y * 40: the pair's offset in a bank */
    BX = CX;
    SI = (uint16_t)(DG_DRAW_BASE_OFF + DI);
    DI = (uint16_t)(DI + AX);
    AX = (uint16_t)(AX + AX);
    SI = (uint16_t)(SI + AX);                    /* the page: y * 80 */
    AX = (uint16_t)(BX + BX);
    row_bytes = AX;
    BP = CGA_ROW_BYTES;
    do {
        int bank;
        for (bank = 0; bank < 2; bank++) {       /* the even row, then the odd one */
            for (CX = BX; CX; CX--) {            /* rep movsw */
                ww(pES, DI, rw(pDS, SI));
                SI = (uint16_t)(SI + STEP(2));
                DI = (uint16_t)(DI + STEP(2));
            }
            SI = (uint16_t)(SI - row_bytes);
            DI = (uint16_t)(DI - row_bytes);
            if (bank == 0) {
                DI = (uint16_t)(DI + CGA_BANK_ODD);
                SI = (uint16_t)(SI + BP);
            } else {
                DI = (uint16_t)(DI - CGA_BANK_ODD);
                DI = (uint16_t)(DI + BP);
                SI = add16(SI, BP, 0);           /* its CF is what the caller sees */
            }
        }
        DX = dec16(DX);
    } while (!ZF);
    near_ret();
    return ASM_RET;
}

/* ---- cga_bank_fixup (006Ah) ------------------------------------------------------------------
   ES:DI = a sprite bank: 4-byte entries, each a big-endian 32-bit offset from ES, ended by a zero
   entry. Each becomes a far pointer: segment ES + offset / 16 (the high word rotated by 4, plus
   the low word / 16), offset 800h + the low nibble. Ends at the zero entry (DI on it), with the
   flags of `or cx,bx` (ZF set). */
uint32_t sprcga_bank_fixup(void)
{
    for (;;) {
        AX = asm_es;
        BX = swap_bytes(rw(pES, DI));                    /* the high word */
        BX = (uint16_t)(BX >> 4 | BX << 12);             /* ror bx,1 four times */
        AX = (uint16_t)(AX + BX);
        CX = BX;
        BX = rw(pES, DI + 2);                            /* the low word, still swapped */
        CX = logic16((uint16_t)(CX | BX));
        if (ZF)
            break;
        BX = swap_bytes(BX);
        CX = (uint16_t)((BX & 0x000F) + BANK_PARA_BASE);
        BX = (uint16_t)((BX & 0xFFF0) >> 4);
        AX = (uint16_t)(AX + BX);
        ww(pES, DI + 2, AX);
        ww(pES, DI, CX);
        DI = (uint16_t)(DI + 4);
    }
    near_ret();
    return ASM_RET;
}

/* ---- cga_clip_rect_set (0228h) ---------------------------------------------------------------
   The clip window from the caller's [bp+4..0Ah], read as left, right, top, bottom (as Tandy's;
   EGA reads left, top, right, bottom): left and right in bytes (x / 4; even, the right edge
   rounded up), stored as edges and as width and height. Flags: those of the last sub. */
uint32_t sprcga_clip_rect_set(void)
{
    CX = (uint16_t)(((rw(pSS, BP + A_CLIP_2ND) >> 2) + 1) & 0xFFFE);
    DI = (uint16_t)((rw(pSS, BP + A_CLIP_LEFT) >> 2) & 0xFFFE);
    dgww(DG_CLIP_W_OR_X2, CX);
    CX = (uint16_t)(CX - DI);
    dgww(DG_CLIP_LEFT, DI);
    dgww(DG_CLIP_X2_OR_W, CX);
    DI = rw(pSS, BP + A_CLIP_3RD);
    dgww(DG_CLIP_TOP, DI);
    CX = rw(pSS, BP + A_CLIP_BOTTOM);
    dgww(DG_CLIP_H_OR_Y2, CX);
    CX = sub16(CX, DI, 0);
    dgww(DG_CLIP_Y2_OR_H, CX);
    near_ret();
    return ASM_RET;
}

/* ---- the sprite list ------------------------------------------------------------------------ */
static void spr_draw_body(void);

/* _cga_spr_clip (034Ch), entered with its return address pushed. ES:DI = the object, SI = the
   page's offset, _spr_col / _spr_row its top left (bytes, rows). Sets _spr_skip_cols/_rows (the
   object's columns and rows outside the window's left and top), _spr_dst_col/_row (where it
   starts inside them), _blit_width, _blit_rows, _blit_clip_flags (bit 1: cut at the left; bit 0
   always) and _spr_dst_off = SI + (dst row + top) * 80 (8-bit row) + dst col + left. AX = 0
   (ZF set) to reject (a width of 7FFFh-FFFFh, a row count 0 or negative), else AX | 1. */
static void spr_clip_body(void)
{
    const uint16_t width = rw(pES, DI + SPR_WIDTH), height = rw(pES, DI + SPR_HEIGHT);

    wb(pDS, DG_BLIT_CLIP_FLAGS, 0);
    dgww(DG_SPR_DST_COL, 0);
    AX = (uint16_t)(dgw(DG_CLIP_LEFT) - dgw(DG_SPR_COL));
    if ((int16_t)AX < 0) {                       /* starts inside the window */
        AX = (uint16_t)-AX;
        dgww(DG_SPR_DST_COL, AX);
        AX = 0;
    }
    dgww(DG_SPR_SKIP_COLS, AX);
    if (AX)
        wb(pDS, DG_BLIT_CLIP_FLAGS, (uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | CLIPF_LEFT_CUT));

    AX = (uint16_t)(dgw(DG_CLIP_W_OR_X2) - dgw(DG_SPR_COL));
    wb(pDS, DG_BLIT_CLIP_FLAGS, (uint8_t)(rb(pDS, DG_BLIT_CLIP_FLAGS) | CLIPF_RIGHT_EDGE));
    if ((int16_t)AX >= 0 && (int16_t)(AX = (uint16_t)(AX - width)) >= 0)
        AX = (uint16_t)(width - dgw(DG_SPR_SKIP_COLS));                        /* ends inside */
    else
        AX = (uint16_t)(dgw(DG_CLIP_W_OR_X2) - dgw(DG_SPR_SKIP_COLS) - dgw(DG_SPR_COL));   /* cut */
    dgww(DG_BLIT_WIDTH, AX);

    dgww(DG_SPR_DST_ROW, 0);
    AX = (uint16_t)(dgw(DG_CLIP_TOP) - dgw(DG_SPR_ROW));
    if ((int16_t)AX < 0) {
        AX = (uint16_t)-AX;
        dgww(DG_SPR_DST_ROW, AX);
        AX = 0;
    }
    dgww(DG_SPR_SKIP_ROWS, AX);
    AX = (uint16_t)(dgw(DG_CLIP_H_OR_Y2) - dgw(DG_SPR_ROW));
    if ((int16_t)AX >= 0 && (int16_t)(AX = (uint16_t)(AX - height)) >= 0)
        AX = (uint16_t)(height - dgw(DG_SPR_SKIP_ROWS));
    else
        AX = (uint16_t)(dgw(DG_CLIP_H_OR_Y2) - dgw(DG_SPR_SKIP_ROWS) - dgw(DG_SPR_ROW));
    dgww(DG_BLIT_ROWS, AX);

    AX = (uint16_t)(dgw(DG_SPR_DST_ROW) + dgw(DG_CLIP_TOP));
    if (AX) {
        BL = CGA_ROW_BYTES;
        mul8(BL);                                /* AL * 80 */
    }
    AX = (uint16_t)(AX + SI + dgw(DG_SPR_DST_COL) + dgw(DG_CLIP_LEFT));
    dgww(DG_SPR_DST_OFF, AX);

    sub16(dgw(DG_BLIT_WIDTH), 0xFFFF, 0);       /* cmp _blit_width,0FFFFh / je / js */
    if (!ZF && !SF) {
        logic16(dgw(DG_BLIT_ROWS));              /* test _blit_rows,0FFFFh / je / js */
        if (!ZF && !SF) {
            AX = logic16((uint16_t)(AX | 1));
            near_ret();
            return;
        }
    }
    AX = logic16(0);                             /* xor ax,ax: rejected */
    near_ret();
}

/* The walker's test of one object (cga_walk_test): ES:DI = the object, SI = the page. Skips it
   without SPRF_DRAW; else _blit_shift = 2 * ((x - origin x) & 3) (2 bits a pixel), _spr_col =
   (x - origin x) / 4, _spr_row = y - origin y; culls it unless it overlaps the window (signed
   compares: row < bottom, col < right, col + width > left and not negative, row + height > top
   and not negative); then draws it, with BX and DI kept on the stack. */
static void walk_object(void)
{
    AL = rb(pES, DI + SPR_FLAGS);
    if (!(AL & SPRF_DRAW))
        return;
    AX = (uint16_t)(rw(pES, DI + SPR_X) - rw(pES, DI + SPR_ORIGIN_X));
    BX = (uint16_t)((AX & 3) * 2);
    wb(pDS, DG_BLIT_SHIFT, BL);
    AX = (uint16_t)((int16_t)AX >> 2);           /* sar ax,1 twice */
    dgww(DG_SPR_COL, AX);
    AX = (uint16_t)(rw(pES, DI + SPR_Y) - rw(pES, DI + SPR_ORIGIN_Y));
    dgww(DG_SPR_ROW, AX);

    DX = dgw(DG_CLIP_H_OR_Y2);
    AX = dgw(DG_SPR_ROW);
    if ((int16_t)DX <= (int16_t)AX) return;      /* below the window */
    DX = dgw(DG_CLIP_W_OR_X2);
    AX = dgw(DG_SPR_COL);
    if ((int16_t)DX <= (int16_t)AX) return;      /* right of it */
    DX = AX;
    AX = rw(pES, DI + SPR_WIDTH);
    DX = (uint16_t)(DX + AX);
    if ((int16_t)DX < 0) return;
    AX = dgw(DG_CLIP_LEFT);
    if ((int16_t)DX <= (int16_t)AX) return;      /* left of it */
    AX = dgw(DG_SPR_ROW);
    DX = AX;
    AX = rw(pES, DI + SPR_HEIGHT);
    DX = (uint16_t)(DX + AX);
    if ((int16_t)DX < 0) return;
    AX = dgw(DG_CLIP_TOP);
    if ((int16_t)DX <= (int16_t)AX) return;      /* above it */

    push16(BX);
    push16(DI);
    push16(RET_WALK_DRAW);
    spr_draw_body();
    DI = pop16();
    BX = pop16();
}

/* _cga_spr_list_draw (0281h), entered with its return address pushed: walks the list of far
   pointers at _sprite_list (ended by a null one), each entry's segment kept on the stack and its
   offset pushed while the object is handled. Ends with the flags of `or ax,di` (ZF set). */
static void spr_list_draw_body(void)
{
    BX = dgw(DG_SPRITE_LIST);
    SET_ES(dgw(DG_SPRITE_LIST + 2));
    for (;;) {
        push16(asm_es);
        DI = rw(pES, BX);
        SET_ES(rw(pES, BX + 2));
        AX = logic16((uint16_t)(asm_es | DI));
        if (ZF)
            break;
        push16(BX);
        SI = DG_DRAW_BASE_OFF;                   /* the page: the variable's address (the bug) */
        walk_object();
        BX = pop16();
        SET_ES(pop16());
        BX = (uint16_t)(BX + 4);
    }
    SET_ES(pop16());
    near_ret();
}

/* _cga_spr_list_set (026Dh), entered with its return address pushed: ES:BX = the list, stored in
   _sprite_list and walked unless null. SI = ES. */
static void spr_list_set_body(void)
{
    dgww(DG_SPRITE_LIST, BX);
    SI = asm_es;
    dgww(DG_SPRITE_LIST + 2, SI);
    AX = logic16((uint16_t)(BX | SI));
    if (!ZF) {
        push16(RET_LIST_SET_DRAW);
        spr_list_draw_body();
    }
    near_ret();
}

uint32_t sprcga_spr_list_set(void)
{
    spr_list_set_body();
    return ASM_RET;
}

uint32_t sprcga_spr_list_draw(void)
{
    spr_list_draw_body();
    return ASM_RET;
}

uint32_t sprcga_spr_clip(void)
{
    spr_clip_body();
    return ASM_RET;
}

/* cga_list_draw (0262h): the list's far pointer at the caller's [bp+4]; a null offset draws
   nothing. Ends in retf (the original's bug: _sprite_list_draw_far calls it near). */
uint32_t sprcga_list_draw(void)
{
    BX = rw(pSS, BP + A_LIST);
    SET_ES(rw(pSS, BP + A_LIST + 2));
    BX = logic16(BX);
    if (!ZF) {
        push16(RET_LIST_DRAW_SET);
        spr_list_set_body();
    }
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- cga_blit (048Eh) --------------------------------------------------------------------- */
enum blit_pass { PASS_AND, PASS_OR };   /* the mask ANDed in (ones shifted in), the image ORed in */

/* the code offsets each pass is patched with */
static const struct {
    uint16_t entry_patch, odd_byte, words_patch, w27, row_next, by_words;
} pass_code[2] = {
    { CBLT_AND_ENTRY_PATCH, CBLT_AND_ODD_BYTE, CBLT_AND_WORDS_PATCH, CBLT_AND_W27, CBLT_AND_ROW_NEXT,
      CS_CBLT_AND_BY_WORDS },
    { CBLT_OR_ENTRY_PATCH, CBLT_OR_ODD_BYTE, CBLT_OR_WORDS_PATCH, CBLT_OR_W27, CBLT_OR_ROW_NEXT,
      CS_CBLT_OR_BY_WORDS },
};

/* the patched row entry (`mov ax,<patched> / jmp ax`: AX = the target), read back from the
   code: 1 if it is the odd-byte step, 0 if the word chain's own jump */
static int blit_row_entry(enum blit_pass pass)
{
    uint16_t target = AX = rw(CODE_SPRITES, pass_code[pass].entry_patch + 1);
    if (target == pass_code[pass].odd_byte)
        return 1;
    if (target != pass_code[pass].words_patch)
        port_halt("sprcga: cga_blit's row entry is patched with an unknown target");
    return 0;
}

/* the patched word-chain entry (`mov ax,<patched> / jmp ax`: AX = the target), read back from
   the code: the count of words it runs */
static unsigned blit_words(enum blit_pass pass)
{
    uint16_t target = AX = rw(CODE_SPRITES, pass_code[pass].words_patch + 1), from = pass_code[pass].w27;
    if (target == pass_code[pass].row_next)
        return 0;
    if (target >= from && (target - from) % CBLT_WORD_STEP_BYTES == 0
        && (target - from) / CBLT_WORD_STEP_BYTES < CBLT_MAX_WORDS)
        return CBLT_MAX_WORDS - (unsigned)(target - from) / CBLT_WORD_STEP_BYTES;
    port_halt("sprcga: cga_blit's word chain is patched with an unknown target (a row wider than 55 bytes?)");
}

/* the bits shifted out of a byte or word go on to the next in DX (BX masked by the edge's other
   bits); DI is the edge mask of the shift */
static void carry_out(void)
{
    DI = (uint16_t)~DI;
    BX = logic16((uint16_t)(BX & DI));
    DX = BX;
    DI = (uint16_t)~DI;
}

/* cblt_*_odd_byte: one byte (AND: the mask with ones shifted in; OR: the image with zeros) */
static void blit_odd_byte(enum blit_pass pass)
{
    AH = rb(pES, BP);
    AL = pass == PASS_AND ? 0xFF : 0x00;
    AX = ror16(AX, CL);
    BX = AX;
    AX = (uint16_t)((AX & DI) | DX);
    if (pass == PASS_AND)
        wb(pDS, SI, (uint8_t)(rb(pDS, SI) & AH));
    else
        wb(pDS, SI, (uint8_t)(rb(pDS, SI) | AH));
    SI = (uint16_t)(SI + 1);
    BP = (uint16_t)(BP + 1);
    BX = swap_bytes(BX);
    carry_out();
}

/* cblt_*_wN: one word (big-endian on the screen: bytes swapped, rotated, swapped back) */
static void blit_word(enum blit_pass pass)
{
    AX = swap_bytes(rw(pES, BP));
    AX = ror16(AX, CL);
    BX = AX;
    AX = swap_bytes((uint16_t)((AX & DI) | DX));
    if (pass == PASS_AND)
        ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
    else
        ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
    SI = (uint16_t)(SI + 2);
    BP = (uint16_t)(BP + 2);
    carry_out();
}

/* One pass over the rows: ES:BP = the source (mask or image), DS:SI = the destination, CL = the
   shift, DI = its edge mask. Each row: the bits carried in from the left (none, or with clip bit
   1 those of the byte before the row), the odd byte if the entry is patched so, the words of the
   chain; after a chain, unless clip bit 0, the bits carried out go into the next byte (AND: with
   the edge's other bits kept). Then the next row (blt_rows_left counted down: dec / js). CF is 0
   when the pass ends (each path ends in a logical op); ZF, SF, OF are the dec's. */
static void blit_pass(enum blit_pass pass)
{
    for (;;) {
        unsigned n, words;

        DX = pass == PASS_AND ? (uint16_t)~DI : 0;
        AL = rb(CODE_SPRITES, CS_BLT_CLIP_BITS);
        logic8((uint8_t)(AL & CLIPF_LEFT_CUT));
        if (!ZF) {
            DL = rb(pES, BP - 1);
            DH = pass == PASS_AND ? 0xFF : 0x00;
            DX = ror16(DX, CL);
            DX = logic16((uint16_t)(DX & ~DI));
        }
        if (blit_row_entry(pass))
            blit_odd_byte(pass);
        words = blit_words(pass);
        for (n = words; n; n--)
            blit_word(pass);
        if (words) {                             /* the code after cblt_*_w1 */
            AL = logic8((uint8_t)(rb(CODE_SPRITES, CS_BLT_CLIP_BITS) & CLIPF_RIGHT_EDGE));
            if (ZF) {
                if (pass == PASS_AND) {
                    DX = (uint16_t)(DX | DI);
                    wb(pDS, SI, (uint8_t)(rb(pDS, SI) & DH));
                } else {
                    wb(pDS, SI, (uint8_t)(rb(pDS, SI) | DH));
                }
            }
        }
        ww(CODE_SPRITES, CS_BLT_ROWS_LEFT, dec16(rw(CODE_SPRITES, CS_BLT_ROWS_LEFT)));
        if (SF)
            break;
        BP = (uint16_t)(BP + rw(CODE_SPRITES, CS_BLT_SRC_ROW_STEP));
        SI = (uint16_t)(SI + rw(CODE_SPRITES, CS_BLT_DST_ROW_STEP));
    }
}

/* cga_blit, entered with its return address pushed. DS:SI = a blit descriptor (BLITD). Keeps
   rows - 1, the clip flags and the two row steps (stride - width) in the code block, patches the
   four jumps (see the head of this file), then runs the AND pass (the mask, from BLITD_MASK) and
   the OR pass (the image, from BLITD_SRC) over the destination. The descriptor's DS, SI and the
   row count are pushed across the AND pass. */
static void blit_body(void)
{
    AX = (uint16_t)(rw(pDS, SI + BLITD_ROWS) - 1);
    ww(CODE_SPRITES, CS_BLT_ROWS_LEFT, AX);
    AL = rb(pDS, SI + BLITD_CLIP_FLAGS);
    wb(CODE_SPRITES, CS_BLT_CLIP_BITS, AL);
    AX = rw(pDS, SI + BLITD_WIDTH);
    BX = (uint16_t)(rw(pDS, SI + BLITD_SRC_STRIDE) - AX);
    ww(CODE_SPRITES, CS_BLT_SRC_ROW_STEP, BX);
    BX = (uint16_t)(rw(pDS, SI + BLITD_DST_STRIDE) - AX);
    ww(CODE_SPRITES, CS_BLT_DST_ROW_STEP, BX);

    /* the patches: the row entries by the width's parity, the word chains by its words */
    BX = (AX & 1) ? CBLT_AND_ODD_BYTE : CBLT_AND_WORDS_PATCH;
    ww(CODE_SPRITES, CBLT_AND_ENTRY_PATCH + 1, BX);
    BX = (AX & 1) ? CBLT_OR_ODD_BYTE : CBLT_OR_WORDS_PATCH;
    ww(CODE_SPRITES, CBLT_OR_ENTRY_PATCH + 1, BX);
    { uint16_t t = BX; BX = AX; AX = t; }        /* xchg bx,ax */
    BX = (uint16_t)(BX & 0xFFFE);                /* words * 2: a byte offset into a word table */
    AX = rw(CODE_SPRITES, CS_CBLT_AND_BY_WORDS + BX);
    ww(CODE_SPRITES, CBLT_AND_WORDS_PATCH + 1, AX);
    AX = rw(CODE_SPRITES, CS_CBLT_OR_BY_WORDS + BX);
    ww(CODE_SPRITES, CBLT_OR_WORDS_PATCH + 1, AX);

    push16(rw(CODE_SPRITES, CS_BLT_ROWS_LEFT));
    push16(asm_ds);
    push16(SI);
    BP = rw(pDS, SI + BLITD_MASK);
    SET_ES(rw(pDS, SI + BLITD_MASK + 2));
    BL = rb(pDS, SI + BLITD_SHIFT);
    CL = BL;
    BH = 0;
    DI = rw(CODE_SPRITES, CS_CBLT_EDGE_MASKS + BX);
    { uint16_t o = rw(pDS, SI + BLITD_DST), s = rw(pDS, SI + BLITD_DST + 2); SI = o; SET_DS(s); }
    blit_pass(PASS_AND);

    SI = pop16();
    SET_DS(pop16());
    ww(CODE_SPRITES, CS_BLT_ROWS_LEFT, pop16());
    CL = rb(pDS, SI + BLITD_SHIFT);
    BP = rw(pDS, SI + BLITD_SRC);
    SET_ES(rw(pDS, SI + BLITD_SRC + 2));
    { uint16_t o = rw(pDS, SI + BLITD_DST), s = rw(pDS, SI + BLITD_DST + 2); SI = o; SET_DS(s); }
    blit_pass(PASS_OR);
    near_ret();
}

uint32_t sprcga_blit(void)
{
    blit_body();
    return ASM_RET;
}

/* _cga_spr_draw (0426h), entered with its return address pushed: ES:DI = the object, SI = the
   page. Clips it (the answer is not looked at: the original's bug), fills the descriptor at
   _blit_desc (source: the image + skipped rows * width (8-bit mul) + skipped columns; the mask:
   the same offset in the image's segment - [image + 8] + _cga_mask_seg_add; the destination
   DS:_spr_dst_off; strides: the object's width and 80) and blits it. ES:DI kept on the stack
   across the blit; the image pointer and [image + 8] are read through DS (the bug). */
static void spr_draw_body(void)
{
    push16(RET_DRAW_CLIP);
    spr_clip_body();
    AX = dgw(DG_SPR_SKIP_ROWS);
    if (AX) {
        BL = rb(pES, DI + SPR_WIDTH);
        mul8(BL);
    }
    AX = (uint16_t)(AX + dgw(DG_SPR_SKIP_COLS));
    dgww(DG_SPR_SRC_OFF, AX);
    AX = dgw(DG_BLIT_ROWS);
    dgww(DG_BLIT_ROWS, AX);                      /* stored back as it is */
    AX = dgw(DG_BLIT_WIDTH);
    DX = rw(pES, DI + SPR_WIDTH);
    dgww(DG_BLIT_SRC_STRIDE, DX);
    CX = CGA_ROW_BYTES;
    dgww(DG_BLIT_DST_STRIDE, CX);
    dgww(DG_BLIT_WIDTH, AX);
    { uint16_t o = rw(pDS, DI + SPR_IMAGE), s = rw(pDS, DI + SPR_IMAGE + 2); DI = o; SET_ES(s); }
    AX = asm_es;
    dgww(DG_BLIT_SRC_SEG, AX);
    AX = (uint16_t)(AX - rw(pDS, DI + IMG_MASK_BIAS) + dgw(DG_CGA_MASK_SEG_ADD));
    dgww(DG_BLIT_MASK_SEG, AX);
    DI = (uint16_t)(DI + dgw(DG_SPR_SRC_OFF));
    dgww(DG_BLIT_DESC, DI);
    dgww(DG_BLIT_MASK_OFF, DI);
    SI = dgw(DG_SPR_DST_OFF);
    dgww(DG_BLIT_DST_OFF, SI);
    AX = asm_ds;
    dgww(DG_BLIT_DST_SEG, AX);
    SI = DG_BLIT_DESC;
    push16(asm_es);
    push16(DI);
    push16(RET_DRAW_BLIT);
    blit_body();
    DI = pop16();
    SET_ES(pop16());
    near_ret();
}

uint32_t sprcga_spr_draw(void)
{
    spr_draw_body();
    return ASM_RET;
}

/* Left out, unreachable (no entry, table or jump reaches them; SPRITES.ASM documents them as
   dead): the three image converters at 00AAh-0227h (dead_c2p_*, dead_expand_*, dead_pack_*), and
   the alternate cull entry at 0315h-034Bh (cga_dead_cull_*), which would fall into _cga_spr_clip.
   The translation still holds them; nothing jumps there. */
