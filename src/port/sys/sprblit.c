/* sprblit.c: SPRITES.ASM's EGA/VGA blitter _ega_blit (segment 0CECh, CODE_SPRITES, offsets
   10E1h-25E5h) as readable C, M7: the translation of this range (asm2c's
   src/port/x86/sprites.c, which keeps the rest of the module) is no longer reached; sys/glue.c's
   row for 0CECh:10E1h comes first.

   _ega_blit draws a blit descriptor (BLITD.INC; DS:SI points at it) into an EGA/VGA page: every
   sprite (_ega_spr_draw) and every glyph of the text (GFXTEXT, through _blit_desc_draw_far) of
   video modes 1 and 2. The source is a run of 8-pixel columns:
     blit mode 0: four bytes a column, one per plane; the columns are shifted right by 0-7 pixels
       (blt_x_shift), so each destination byte joins the bits that stay in this column with the
       bits carried out of the column before. The bit mask register gets the OR of the four plane
       bytes (colour 0 is transparent); one read of the destination loads the latches, then each
       plane byte is written with the map mask on its plane. Unless the row is cut at the right
       (clip bit 0) the last carry goes into one more byte; if the row is cut at the left (clip
       bit 1) the carry into the first byte is made from the column before the first one drawn.
     blit mode 1: two bytes a column, written to planes 2 and 3 (0 to planes 0 and 1); no shift.
   It is called near (it is declared 'label far') and ends in retn.

   Everything a caller or the screen can see is as the original leaves it: the registers (AX =
   FF08h and DX = 3CEh after the last port write; BX, CX the last carry, or the last source word
   and the source step in mode 1; BP, SI past the last row; DI the edge mask; ES the source's
   segment; DS put back), the flags (OF, SF, ZF of the last `dec blt_rows_left`, CF of the last
   instruction that set it: 0 after mode 0's column code, the carry of `add bp,2` or of the row's
   `add si` in mode 1, of `add cx,cx` when the first row has no column), every port write and
   every read and write of the destination, one for one and in the original's order (in the port
   the destination is the emulated card: a read loads the latches, a write goes through the map
   and bit masks), the cs: variables, and the stack bytes below SP (each push the original makes:
   DX and AX around the register set-up, CX, AX and DX in a mode 0 column, DX in a mode 1 one).

   Self-modifying code, kept as the original does it. Before the first row the set-up writes the
   row handler's offset, list[width] from the mode's eblt_step_modes entry (all read from code
   memory), into the immediate of the `mov ax,0` at eblt_handler_patch (25E2h), and copies the
   plane order (ega_plane_seq, or ega_plane_seq_alt when spr_mode_byte has bit 40h) into
   eblt_mapmask_first..4 (11D5h-11D9h): same values, same places, same moment. Each row then reads
   the handler back from CODE_SPRITES at 25E2h, as the patched `mov ax` did, and maps the offset
   to the column code it names and the number of columns it leaves (handler_columns below; the
   unrolled eblt_col_40..eblt_col_1 are 5Fh bytes each, eblt_m1_col_27..eblt_m1_col_1 2Bh). The
   column code reads its map masks from eblt_mapmask_* in CODE_SPRITES too. The fuzz host compares
   the code block (tools/fuzz/fuzz_targets.py, "SPRITES EGA blit"): a patch written wrong, or a
   map mask, differs there; a wrong read-back differs on the screen bytes.

   Past a table's end. The width indexes the handler list with no check, so a mode 0 width of
   41..68 takes eblt_m1_col_handlers[width - 41] (the mode 1 column code, with mode 0's row entry
   and step), and a mode 1 width of FFD7h..FFFFh (-41..-1) takes eblt_col_handlers[width + 41]
   (the mode 0 column code, entered with mode 1's row entry: no carry set up, BX and CX as the
   set-up left them). The original runs those, and so does this C, since it maps the offset, not
   the width (fuzz targets sprites_ega_blit_mix and _mix1). Any other offset (a mode 0 width over
   68, a mode 1 width over 27: the edge masks and what follows, 0FFFFh, 7F7Fh..., or any word of
   code memory a stranger width reaches) is a jump into the middle of code in the original; here
   it stops the port (port_halt) with the offset. A mode byte other than 0 or 1 reads its entry
   from the tables after eblt_step_modes (or past the code, from 101 on); a step word other than
   2 or 4 goes to spr_mode_abort (0C24h, through the runtime) as in the original, and a row entry
   that is neither eblt_row_start nor eblt_m1_row_start stops the port. The game uses modes 0
   (sprites) and 1, widths of at most 40 and shifts 0-7 (x & 7). A shift byte over 7 reads its
   edge mask past eblt_edge_masks as the original does (from code memory). */
#include <stdio.h>
#include <stdint.h>
#include "x86/asmrt.h"

#define SPR_SEG  0x0CEC

/* the blit descriptor (BLITD.INC) */
#define BLITD_SRC         0x00   /* far pointer to the source */
#define BLITD_DST         0x08   /* far pointer to the destination */
#define BLITD_SRC_STRIDE  0x0C   /* source columns per row */
#define BLITD_DST_STRIDE  0x0E   /* destination bytes per row */
#define BLITD_WIDTH       0x10   /* columns drawn per row */
#define BLITD_ROWS        0x12
#define BLITD_MODE        0x15   /* blit mode: the index into eblt_step_modes */
#define BLITD_SHIFT       0x16   /* pixels the columns are shifted right */
#define BLITD_CLIP_FLAGS  0x17

/* blt_clip_bits */
#define CLIP_RIGHT_CUT    0x01   /* the row is cut at the right: no byte for the last carry */
#define CLIP_LEFT_CUT     0x02   /* cut at the left: the first carry from the column before */

/* SPRITES's cs: variables and tables (offsets in CODE_SPRITES) */
#define CS_MAPMASK_FIRST    0x11D5   /* word: sequencer index 2 (map mask), the first plane's mask */
#define CS_MAPMASK_2        0x11D7   /* the map masks of the second, third and fourth plane bytes */
#define CS_MAPMASK_3        0x11D8
#define CS_MAPMASK_4        0x11D9
#define CS_PLANE_SEQ        0x11DA   /* ega_plane_seq: 0102h, 2, 4, 8 */
#define CS_PLANE_SEQ_ALT    0x11E2   /* ega_plane_seq_alt: 0102h, 2, 8, 4 */
#define CS_HANDLER_PATCH    0x25E1   /* eblt_handler_patch: mov ax,<handler> / jmp ax */
#define CS_HANDLER_IMM      (CS_HANDLER_PATCH + 1)
#define CS_SPR_MODE_BYTE    0x320E
#define CS_DST_ROW_STEP     0x320F   /* blt_dst_row_step: destination stride - width */
#define CS_SRC_ROW_STEP     0x3211   /* blt_src_row_step: (source stride - width) * step */
#define CS_ROWS_LEFT        0x3213   /* blt_rows_left */
#define CS_CLIP_BITS        0x3215   /* blt_clip_bits */
#define CS_X_SHIFT          0x3216   /* blt_x_shift */
#define CS_STEP_MODES       0x328F   /* eblt_step_modes: (handler list, row entry, step) by mode */
#define CS_EDGE_MASKS       0x3325   /* eblt_edge_masks: the bits that stay, by shift */
#define SPRF_PLANE_ORDER    0x40     /* spr_mode_byte: planes c and d swapped */

/* code offsets: the column code, the row code, the row entries */
#define EBLT_COL_40         0x11EA   /* eblt_col_40 .. eblt_col_1 (2063h), 5Fh bytes each */
#define EBLT_COL_SIZE       0x5F
#define EBLT_COLS_MAX       40
#define EBLT_ROW_NEXT       0x20FA   /* list[0]: no column */
#define EBLT_ROW_START      0x210B   /* mode 0's row entry */
#define EBLT_M1_COL_27      0x2142   /* eblt_m1_col_27 .. eblt_m1_col_1 (25A0h), 2Bh bytes each */
#define EBLT_M1_COL_SIZE    0x2B
#define EBLT_M1_COLS_MAX    27
#define EBLT_M1_ROW_NEXT    0x25CB
#define EBLT_M1_ROW_START   0x25DC   /* mode 1's row entry: straight to the patched jump */
#define SPR_MODE_ABORT      0x0C24   /* spr_mode_abort: text mode, a character, int 20h */
#define BAD_STEP_CODE       1        /* AH for spr_mode_abort */

/* EGA/VGA ports and registers */
#define PORT_SEQ_INDEX      0x3C4
#define PORT_GC_INDEX       0x3CE
#define SEQ_IX_MAP_MASK     0x02
#define GC_IX_DATA_ROTATE   0x03
#define GC_IX_MODE          0x05
#define GC_IX_BIT_MASK      0x08
#define GC_BITMASK_ALL      0xFF08   /* index 8, all bits */
#define MAPMASK_ALL_PLANES  0x0F
#define SEQ_MAPMASK_PLANE2  0x0402   /* index 2, plane 2 */
#define MAPMASK_PLANE3      0x08
#define MAPMASK_PLANES_0_1  0x03

enum col_kind { COLS_PLANAR, COLS_M1 };   /* mode 0's column code, mode 1's */

static uint8_t cs_rb(uint16_t off) { return rb(CODE_SPRITES, off); }
static uint16_t cs_rw(uint16_t off) { return rw(CODE_SPRITES, off); }

static __attribute__((noreturn)) void halt_offset(const char *what, uint16_t off)
{
    static char msg[160];
    snprintf(msg, sizeof msg, "_ega_blit (sys/sprblit.c): %s %04Xh is no entry of SPRITES's tables "
             "(the original jumps there)", what, off);
    port_halt(msg);
}

/* The patched handler's offset to the column code and the count of columns it leaves in the
   row: eblt_col_handlers and eblt_m1_col_handlers, list[0] the row's end (no column). */
static int handler_columns(uint16_t off, enum col_kind *kind)
{
    if (off == EBLT_ROW_NEXT) { *kind = COLS_PLANAR; return 0; }
    if (off == EBLT_M1_ROW_NEXT) { *kind = COLS_M1; return 0; }
    if (off >= EBLT_COL_40 && off <= EBLT_COL_40 + (EBLT_COLS_MAX - 1) * EBLT_COL_SIZE
        && (off - EBLT_COL_40) % EBLT_COL_SIZE == 0) {
        *kind = COLS_PLANAR;
        return EBLT_COLS_MAX - (off - EBLT_COL_40) / EBLT_COL_SIZE;
    }
    if (off >= EBLT_M1_COL_27 && off <= EBLT_M1_COL_27 + (EBLT_M1_COLS_MAX - 1) * EBLT_M1_COL_SIZE
        && (off - EBLT_M1_COL_27) % EBLT_M1_COL_SIZE == 0) {
        *kind = COLS_M1;
        return EBLT_M1_COLS_MAX - (off - EBLT_M1_COL_27) / EBLT_M1_COL_SIZE;
    }
    halt_offset("the row handler", off);
}

/* An index and its value to a register pair, DX and AX kept on the stack around it; the two
   short jumps between the writes (an I/O delay) do nothing here. */
static void reg_set(uint16_t port, uint8_t index, uint8_t value)
{
    push16(DX);
    push16(AX);
    DX = port;
    AL = index;
    asm_out8(DX, AL);
    DX = (uint16_t)(DX + 1);
    AL = value;
    asm_out8(DX, AL);
    AX = pop16();
    DX = pop16();
}

/* The bits a rotation moved out of this column (outside the edge mask DI), with the bytes of
   each word swapped back: the carry BX (planes a, b) and CX (c, d) for the next byte. */
static void carry_out(void)
{
    uint8_t t;
    DI = (uint16_t)~DI;
    t = BL; BL = BH; BH = t;
    t = CL; CL = CH; CH = t;
    BX = (uint16_t)(BX & DI);
    CX = logic16((uint16_t)(CX & DI));
    DI = (uint16_t)~DI;
}

/* One destination byte of mode 0 from the plane bytes BL, BH, CL, CH: the bit mask is their
   OR, the read of [SI] loads the latches, then each plane byte is written with its map mask. */
static void planes_write(void)
{
    AX = (uint16_t)(BX | CX);
    AH = logic8((uint8_t)(AH | AL));
    DX = PORT_GC_INDEX;
    AL = GC_IX_BIT_MASK;
    asm_out16(DX, AX);
    DX = PORT_SEQ_INDEX;
    AX = cs_rw(CS_MAPMASK_FIRST);
    asm_out16(DX, AX);
    AL = AH;
    DX = (uint16_t)(DX + 1);
    AH = rb(pDS, SI);
    wb(pDS, SI, BL);
    AL = cs_rb(CS_MAPMASK_2);
    asm_out8(DX, AL);
    wb(pDS, SI, BH);
    AL = cs_rb(CS_MAPMASK_3);
    asm_out8(DX, AL);
    wb(pDS, SI, CL);
    AL = cs_rb(CS_MAPMASK_4);
    asm_out8(DX, AL);
    wb(pDS, SI, CH);
}

/* eblt_col_N: one column of mode 0. The source column ES:BP (AX = planes a, b; DX = c, d) is
   rotated right by the shift; the bits the edge mask DI keeps join the carry, the byte is
   written, and the bits rotated out become the next carry. */
static void column_planar(void)
{
    AX = rw(pES, BP);
    DX = rw(pES, BP + 2);
    BP = (uint16_t)(BP + 4);
    push16(CX);
    CL = cs_rb(CS_X_SHIFT);
    AX = ror16(AX, CL);
    DX = ror16(DX, CL);
    CX = pop16();
    push16(AX);
    push16(DX);
    BX = (uint16_t)(BX | (AX & DI));
    CX = (uint16_t)(CX | (DX & DI));
    planes_write();
    SI = (uint16_t)(SI + 1);
    CX = pop16();
    BX = pop16();
    carry_out();
}

/* eblt_m1_col_N: one column of mode 1, the two bytes at ES:BP to planes 2 and 3, 0 to planes 0
   and 1, the bit mask their OR. DX is kept on the stack. */
static void column_m1(void)
{
    AX = rw(pES, BP);
    BX = AX;
    AH = logic8((uint8_t)(AH | AL));
    BP = add16(BP, 2, 0);          /* its carry is the one the routine can return with */
    push16(DX);
    DX = PORT_GC_INDEX;
    AL = GC_IX_BIT_MASK;
    asm_out16(DX, AX);
    DX = PORT_SEQ_INDEX;
    AX = SEQ_MAPMASK_PLANE2;
    asm_out16(DX, AX);
    DX = (uint16_t)(DX + 1);
    AH = rb(pDS, SI);
    wb(pDS, SI, BL);
    AL = MAPMASK_PLANE3;
    asm_out8(DX, AL);
    wb(pDS, SI, BH);
    AL = MAPMASK_PLANES_0_1;
    asm_out8(DX, AL);
    wb(pDS, SI, 0);
    SI = inc16(SI);
    DX = pop16();
}

/* eblt_row_start: mode 0's row entry. No carry, or, when the row is cut at the left, the carry
   out of the source column before the first one drawn (ES:BP-4). */
static void row_start(void)
{
    BX = 0;
    CX = logic16(0);
    AL = (uint8_t)(cs_rb(CS_CLIP_BITS) & CLIP_LEFT_CUT);
    if (AL) {
        BX = rw(pES, BP - 4);
        AX = rw(pES, BP - 2);
        CL = cs_rb(CS_X_SHIFT);
        BX = ror16(BX, CL);
        AX = ror16(AX, CL);
        CX = AX;
        carry_out();
    }
}

/* eblt_done: the bit mask back to all bits; DS back; retn */
static uint32_t blit_done(void)
{
    DX = PORT_GC_INDEX;
    AX = GC_BITMASK_ALL;
    asm_out16(DX, AX);
    SET_DS(pop16());
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _ega_blit (10E1h, near): DS:SI = the blit descriptor */
uint32_t sprblit_ega_blit(void)
{
    uint16_t entry, step, rows_left;

    push16(asm_ds);
    AL = rb(pDS, SI + BLITD_CLIP_FLAGS);
    wb(CODE_SPRITES, CS_CLIP_BITS, AL);
    AL = rb(pDS, SI + BLITD_SHIFT);
    wb(CODE_SPRITES, CS_X_SHIFT, AL);
    AX = dec16(rw(pDS, SI + BLITD_ROWS));
    ww(CODE_SPRITES, CS_ROWS_LEFT, AX);
    if (SF)                                 /* no row */
        return blit_done();

    /* eblt_setup: the row steps (the source's in columns for now), then write mode 0, no
       rotation, all planes */
    BX = rw(pDS, SI + BLITD_WIDTH);
    AX = (uint16_t)(rw(pDS, SI + BLITD_DST_STRIDE) - BX);
    ww(CODE_SPRITES, CS_DST_ROW_STEP, AX);
    CX = (uint16_t)(rw(pDS, SI + BLITD_SRC_STRIDE) - BX);
    AL = rb(pDS, SI + BLITD_MODE);
    reg_set(PORT_GC_INDEX, GC_IX_MODE, 0);
    reg_set(PORT_GC_INDEX, GC_IX_DATA_ROTATE, 0);
    reg_set(PORT_SEQ_INDEX, SEQ_IX_MAP_MASK, MAPMASK_ALL_PLANES);

    /* eblt_step_modes[mode]: patch list[width] into eblt_handler_patch; AX = the row entry,
       DX = the step (bytes a column) */
    BX = (uint16_t)(BX + BX);
    AH = 0;
    BP = (uint16_t)(CS_STEP_MODES + AX * 6);
    DX = cs_rw((uint16_t)(BP + 4));
    DI = cs_rw(BP);
    AX = cs_rw((uint16_t)(BX + DI));
    ww(CODE_SPRITES, CS_HANDLER_IMM, AX);               /* the self-patch */
    AX = cs_rw((uint16_t)(BP + 2));
    push16(AX);
    push16(BX);

    /* the plane order into eblt_mapmask_first..4 */
    AL = logic8((uint8_t)(cs_rb(CS_SPR_MODE_BYTE) & SPRF_PLANE_ORDER));
    BX = AL ? CS_PLANE_SEQ_ALT : CS_PLANE_SEQ;
    AX = cs_rw(BX);
    ww(CODE_SPRITES, CS_MAPMASK_FIRST, AX);
    AL = cs_rb((uint16_t)(BX + 2));
    wb(CODE_SPRITES, CS_MAPMASK_2, AL);
    AL = cs_rb((uint16_t)(BX + 4));
    wb(CODE_SPRITES, CS_MAPMASK_3, AL);
    AL = cs_rb((uint16_t)(BX + 6));
    wb(CODE_SPRITES, CS_MAPMASK_4, AL);
    BX = pop16();
    AX = pop16();

    /* ES:BP = the source, DS:SI = the destination, DI = the edge mask for the shift */
    {
        uint16_t src = rw(pDS, SI + BLITD_SRC), src_seg = rw(pDS, SI + BLITD_SRC + 2);
        BP = src;
        SET_ES(src_seg);
    }
    {
        uint16_t dst = rw(pDS, SI + BLITD_DST), dst_seg = rw(pDS, SI + BLITD_DST + 2);
        SI = dst;
        SET_DS(dst_seg);
    }
    BX = (uint16_t)(cs_rb(CS_X_SHIFT) * 2);
    DI = cs_rw((uint16_t)(CS_EDGE_MASKS + BX));

    /* the source's row step in bytes: the tables hold steps 4 and 2 only; any other goes to
       spr_mode_abort with AH = 1 (the flags of the last cmp: dx,1 for a step of 1, dx,3 else) */
    step = DX;
    if (step == 4) {
        CX = (uint16_t)(CX + CX);
    } else if (step != 2) {
        sub16(DX, step == 1 ? 1 : 3, 0);
        AH = BAD_STEP_CODE;
        return ASM_JMP(SPR_SEG, SPR_MODE_ABORT);
    }
    CX = add16(CX, CX, 0);
    ww(CODE_SPRITES, CS_SRC_ROW_STEP, CX);

    /* jmp ax: the row entry. Mode 0's sets up the row's carry; mode 1's goes straight to the
       patched jump. After a row, the column code's own row end (eblt_row_next or
       eblt_m1_row_next) leads to its own entry. */
    entry = AX;
    if (entry != EBLT_ROW_START && entry != EBLT_M1_ROW_START)
        halt_offset("the row entry", entry);
    for (;;) {
        enum col_kind kind;
        int cols;

        if (entry == EBLT_ROW_START)
            row_start();

        /* eblt_handler_patch: mov ax,<patched>; jmp ax */
        AX = cs_rw(CS_HANDLER_IMM);
        cols = handler_columns(AX, &kind);
        if (kind == COLS_PLANAR) {
            if (cols > 0) {
                while (cols-- > 0)
                    column_planar();
                AL = logic8((uint8_t)(cs_rb(CS_CLIP_BITS) & CLIP_RIGHT_CUT));
                if (!AL)
                    planes_write();     /* the last carry, into one more byte (SI stays) */
            }
        } else {
            while (cols-- > 0)
                column_m1();
        }

        /* the row's end: rows left, then both pointers on by their row steps */
        rows_left = dec16(cs_rw(CS_ROWS_LEFT));
        ww(CODE_SPRITES, CS_ROWS_LEFT, rows_left);
        if (SF)
            return blit_done();
        BP = add16(BP, cs_rw(CS_SRC_ROW_STEP), 0);
        SI = add16(SI, cs_rw(CS_DST_ROW_STEP), 0);
        entry = kind == COLS_PLANAR ? EBLT_ROW_START : EBLT_M1_ROW_START;
    }
}
