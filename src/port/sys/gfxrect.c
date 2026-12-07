/* gfxrect.c: GFXRECT.ASM (segment 0AB9h, offsets 0000h-01B1h) as readable C, M7: the
   translation (asm2c's src/port/x86/gfxrect.c, now gone) replaced by hand-written C; the module is
   out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   Filled rectangles on the EGA/VGA planar screen. _rect_fill_far (the C's entry, through GFXSTUBS)
   marks the request as a fill of a whole screen page and calls the handler for _video_mode; for
   EGA and VGA that is _rect_fill_planar, which loads the VGA registers, converts the rectangle
   (GFXMODE's _blt_setup and _blt_set_ptrs) and runs the draw op's handler. Each handler fills the
   four planes in turn, selecting the plane with the sequencer's map mask and filling the
   rectangle with the plane's 16-bit pattern word (GFXMODE's _fill_plane_pattern).

   Everything a caller or the screen can see is as the original leaves it: the registers (BP ends
   as the page stride, DX/CX as the row loop leaves them, SI as the handlers leave it), the flags
   the translation kept (the last cmp of each loop), every word written to video memory (a word at
   a time through the runtime's VGA model, as the CPU wrote them), every port write, and the
   emulated stack (each push, including the return addresses of the internal calls). Calls into
   GFXMODE go through the runtime (asm_call), as they did in the translation.

   Self-modifying code: ops 3, 4 and 5 store the opcode byte (09h or, 21h and, 31h xor) of the
   `and es:[di],ax` at 0165h into the code block at 0166h; the row loop of those ops reads that byte
   at run time from CODE_GFX and does the operation it names (src/port/asm2c_spec.py's _LOGIC). */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* GFXMODE's routines (segment 0AB9h, near) */
#define GFXMODE_VGA_REGS_LOAD     0x064D   /* _vga_regs_load: DS:SI = index/value words */
#define GFXMODE_BLT_SETUP         0x0427   /* _blt_setup: ES:DI = request, CX = x unit */
#define GFXMODE_BLT_SET_PTRS      0x052D   /* _blt_set_ptrs: ES:DI = destination */
#define GFXMODE_FILL_PATTERN      0x05CF   /* _fill_plane_pattern: AX = this plane's pattern word */

/* this module's offsets in 0AB9h (the jump tables hold them) */
#define OFF_RECT_FILL_PLANAR      0x0000
#define OFF_OP_COPY               0x002B   /* op 0: store */
#define OFF_FILL_PLANE_STORE      0x0047
#define OFF_OP_MASKED             0x0072   /* op 6: and not, then or */
#define OFF_OP_SPECIAL            0x00C6   /* op 2: clear the pattern's bits */
#define OFF_FILL_PLANE_AND        0x00E4
#define OFF_OP_AND                0x0115   /* op 4 */
#define OFF_OP_OR                 0x011D   /* op 3 */
#define OFF_OP_XOR                0x0125   /* op 5 */
#define OFF_FILL_LOGIC_PATCH      0x0165   /* the patched `and es:[di],ax` (26h 21h 05h) */
#define OFF_OP_NONE               0x0178   /* op 1: a retn */
#define OFF_MODE_CGA              0x01AE   /* video modes 0, 3, 4: a retn each */
#define OFF_MODE_TANDY            0x01AF
#define OFF_MODE_MCGA             0x01B0

/* the opcode bytes stored into the patched instruction */
#define OPC_OR   0x09
#define OPC_AND  0x21
#define OPC_XOR  0x31

/* DGROUP variables */
#define DG_RECT_FILL_OP_JT    0x4DCC   /* _rect_fill_op_jt: 7 handler offsets, by draw op */
#define DG_RECT_FILL_MODE_JT  0x4DDA   /* _rect_fill_mode_jt: 6 handler offsets, by video mode */
#define DG_RECT_FILL_VGA_REGS 0x4DE6   /* _rect_fill_vga_regs: for _vga_regs_load */
#define DG_VIDEO_MODE         0x541D   /* _video_mode */
#define DG_BLT_SRC_KIND       0x541F   /* _blt_src_kind (byte written) */
#define DG_BLT_DST_KIND       0x5420   /* _blt_dst_kind (byte written) */
#define DG_BLT_DST_STRIDE     0x5429   /* _blt_dst_stride: bytes per page row */
#define DG_BLT_W              0x5431   /* _blt_w: rectangle width in bytes */
#define DG_BLT_H              0x5433   /* _blt_h: rectangle height in rows */

/* the request block (BLTREQ.INC) */
#define BLTREQ_DST_W   0x18
#define BLTREQ_DST_H   0x1A
#define BLTREQ_OP      0x1C

#define PAGE_WIDTH_WORDS  0x14     /* a whole page: 20 words (320 pixels) */
#define PAGE_HEIGHT_ROWS  0x19     /* by 25 character rows */
#define BLT_KIND_PAGE     1
#define BLT_KIND_NONE     2

/* VGA */
#define PORT_SEQ_INDEX    0x3C4
#define SEQ_MAP_MASK      0x02
#define PLANE_FIRST       0x0101   /* BH = map mask bit 1, BL = plane count 1 */
#define PLANE_LAST_BIT    8

/* the draw done on each word of a row */
enum row_op { ROW_STORE, ROW_AND, ROW_MASKED, ROW_LOGIC };

static uint32_t call_gfxmode(uint16_t off, uint16_t retip)
{
    return asm_call(ASM_JMP(GFX_SEG, off), retip);
}

/* the near return of an internal routine: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

/* Fills the rectangle at ES:DI on the selected plane with AX by `op`: _blt_h rows (DL, the low
   byte) of _blt_w / 2 words (CX), each row _blt_dst_stride (BP) below the last. DI is kept;
   DH = the width's low byte, BP = the stride; the loop ends when DL equals CH (the width's high
   byte on the first test, 0 after). A row of fewer than two bytes (CX 0 after the halving) runs
   65536 words in the loops (`loop`), none in the store (`rep stosw`). For ROW_MASKED, SI is
   set to NOT AX first (op 6's inline loop). */
static void fill_rows(enum row_op op)
{
    const uint8_t *dg = asm_segbase(DGROUP_SEG);
    uint8_t opcode = CODE_GFX[OFF_FILL_LOGIC_PATCH + 1];

    push16(DI);
    push16(asm_ds);                  /* push ds; mov bp,DGROUP; mov ds,bp ... pop ds */
    BP = rw(dg, DG_BLT_DST_STRIDE);
    DX = rw(dg, DG_BLT_H);
    CX = rw(dg, DG_BLT_W);
    DH = CL;
    SET_DS(pop16());
    if (op == ROW_MASKED)
        SI = (uint16_t)~AX;

    for (;;) {
        sub8(DL, CH, 0);
        if (ZF)
            break;
        DL = (uint8_t)(DL - 1);
        CX = (uint16_t)(CX >> 1);
        if (op == ROW_STORE) {
            for (; CX; CX--) {
                ww(pES, DI, AX);
                DI = (uint16_t)(DI + STEP(2));
            }
        } else {
            do {
                uint16_t v = rw(pES, DI);
                switch (op) {
                case ROW_AND:
                    v = (uint16_t)(v & AX);
                    break;
                case ROW_MASKED:          /* and es:[di],si; or es:[di],ax: two writes */
                    ww(pES, DI, (uint16_t)(v & SI));
                    v = (uint16_t)(rw(pES, DI) | AX);
                    break;
                default:                  /* the patched instruction */
                    v = opcode == OPC_AND ? logic16((uint16_t)(v & AX))
                      : opcode == OPC_OR ? logic16((uint16_t)(v | AX))
                      : logic16((uint16_t)(v ^ AX));
                    break;
                }
                ww(pES, DI, v);
                DI = (uint16_t)(DI + 2);
            } while (--CX);
        }
        CL = DH;
        DI = (uint16_t)(DI - CX);      /* back to the row's start */
        DI = (uint16_t)(DI + BP);      /* and down a row */
    }
    DI = pop16();
}

/* the row loops called as routines (_fill_plane_store 0047h, _fill_plane_and 00E4h,
   fill_logic_rows 0147h): entered at the return address, end with retn */
static void fill_rows_routine(enum row_op op)
{
    fill_rows(op);
    near_ret();
}

/* The plane loop of every op: for map mask bits 1, 2, 4, 8 (BH; BL counts 1..4), select the
   plane, get its pattern word (returning to `pattern_ret`), then draw it. Ops 0, 2 and 3-5 call
   their row loop (a near call returning to `rows_ret`); op 6 runs it inline. */
static uint32_t plane_loop(enum row_op op, uint16_t pattern_ret, uint16_t rows_ret, int invert)
{
    uint32_t c;
    BX = PLANE_FIRST;
    for (;;) {
        DX = PORT_SEQ_INDEX;
        AH = BH;
        AL = SEQ_MAP_MASK;
        asm_out16(DX, AX);
        if ((c = call_gfxmode(GFXMODE_FILL_PATTERN, pattern_ret)) != 0)
            return c;
        if (invert)
            AX = (uint16_t)~AX;
        if (op == ROW_MASKED) {
            fill_rows(op);
        } else {
            push16(rows_ret);
            fill_rows_routine(op);
        }
        BL = (uint8_t)(BL + 1);
        BH = (uint8_t)(BH << 1);
        sub8(BH, PLANE_LAST_BIT, 0);
        if (!ZF && SF == OF)           /* jg: all four planes done */
            break;
    }
    near_ret();
    return 0;
}

/* Runs the handler at 0AB9h:`off` as a near call returning to `retip` (the op and mode jump
   tables). Offsets that are not this module's handlers go through the runtime, as the
   translation's `call` did. */
static uint32_t gfxrect_planar_body(void);

static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    switch (off) {
    case OFF_RECT_FILL_PLANAR:
        push16(retip);
        return gfxrect_planar_body();
    case OFF_OP_COPY:
        push16(retip);
        return plane_loop(ROW_STORE, 0x0039, 0x003C, 0);
    case OFF_OP_MASKED:
        push16(retip);
        return plane_loop(ROW_MASKED, 0x0080, 0, 0);
    case OFF_OP_SPECIAL:
        push16(retip);
        return plane_loop(ROW_AND, 0x00D4, 0x00D9, 1);
    case OFF_OP_AND:
    case OFF_OP_OR:
    case OFF_OP_XOR:
        push16(retip);
        wb(CODE_GFX, OFF_FILL_LOGIC_PATCH + 1,
           off == OFF_OP_AND ? OPC_AND : off == OFF_OP_OR ? OPC_OR : OPC_XOR);
        return plane_loop(ROW_LOGIC, 0x0139, 0x013C, 0);
    case OFF_OP_NONE:
    case OFF_MODE_CGA:
    case OFF_MODE_TANDY:
    case OFF_MODE_MCGA:
        push16(retip);
        near_ret();
        return 0;
    default:
        return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _rect_fill_planar's work, entered at its return address; ends with its retn. In: ES:DI = the
   request block, DS = DGROUP. */
static uint32_t gfxrect_planar_body(void)
{
    uint32_t c;
    uint16_t handler;

    SI = DG_RECT_FILL_VGA_REGS;
    if ((c = call_gfxmode(GFXMODE_VGA_REGS_LOAD, 0x0006)) != 0) return c;
    CX = 2;                                     /* x unit: 2 bytes (16 pixels) */
    if ((c = call_gfxmode(GFXMODE_BLT_SETUP, 0x000C)) != 0) return c;
    BX = rw(pES, DI + BLTREQ_OP);              /* the draw op */
    push16(BX);
    BX = DI;
    push16(asm_es);
    if ((c = call_gfxmode(GFXMODE_BLT_SET_PTRS, 0x0017)) != 0) return c;
    SET_DS(pop16());                            /* DS:SI = the request block */
    SI = BX;
    BX = pop16();
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = (uint16_t)(BX << 1);
    AX = rw(pDS, BX + DG_RECT_FILL_OP_JT);     /* the op's handler */
    handler = AX;
    SET_DS(pop16());
    if ((c = call_handler(handler, 0x002A)) != 0) return c;
    near_ret();
    return 0;
}

/* _rect_fill_planar (0000h): the fill for video modes 1 and 2 (near) */
uint32_t gfxrect_fill_planar(void)
{
    uint32_t c = gfxrect_planar_body();
    return c ? c : ASM_RET;
}

/* _fill_plane_store (0047h): store AX over the rectangle at ES:DI (near) */
uint32_t gfxrect_fill_plane_store(void)
{
    fill_rows_routine(ROW_STORE);
    return ASM_RET;
}

/* _fill_plane_and (00E4h): and the rectangle at ES:DI with AX (near) */
uint32_t gfxrect_fill_plane_and(void)
{
    fill_rows_routine(ROW_AND);
    return ASM_RET;
}

/* _rect_fill_far (0179h): far entry. DX:AX = the request block. Sets its destination size to a
   whole page, the source kind to none and the destination kind to a page, and calls the handler
   for _video_mode. DI, SI, BP, DS and ES kept. */
uint32_t gfxrect_fill_far(void)
{
    uint32_t c;
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    DF = 0;
    BX = DGROUP_SEG;
    SET_DS(BX);
    SET_ES(DX);
    DI = AX;
    ww(pES, DI + BLTREQ_DST_W, PAGE_WIDTH_WORDS);
    ww(pES, DI + BLTREQ_DST_H, PAGE_HEIGHT_ROWS);
    wb(pDS, DG_BLT_SRC_KIND, BLT_KIND_NONE);
    wb(pDS, DG_BLT_DST_KIND, BLT_KIND_PAGE);
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = (uint16_t)(BX << 1);
    if ((c = call_handler(rw(pDS, BX + DG_RECT_FILL_MODE_JT), 0x01A8)) != 0) return c;
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
