/* bltpp.c: GFXBLTPP.ASM (segment 0AB9h, CODE_GFX, offsets 1060h-12A7h) as readable C, M7:
   the blit screen page -> screen page. The translation (asm2c's src/port/x86/gfxbltpp.c) is no
   longer reached: sys/glue.c's rows (sys/bltpp.glue) come first.

   _blit_page_to_page_far (126Eh, the C's entry through BLITSTUB) takes DX:AX = a request block
   (BLTREQ.INC), refuses a source or destination page above 1 (signed tests: a negative page
   passes), marks both as pages and calls the handler of _video_mode (_blt_pp_mode_jt):
   _blt_pp_planar for EGA and VGA, a bare retn for the others. _blt_pp_planar loads the VGA
   registers (mode register 01h: write mode 1, the latch copy; bit mask FFh), converts the request
   (GFXMODE's _blt_setup with an x unit of 2 bytes, _blt_set_ptrs) and runs the draw op's handler
   (_blt_pp_op_jt) with DS:SI = the source and ES:DI = the destination, both in video memory:
     op 0 _blt_pp_copy    map mask 0Fh and write mode 1: each byte read loads the four latches and
                          the write stores them, so one pass of movsb copies the four planes;
     op 1, op 2           a retn each;
     op 3/4/5 _blt_pp_or/and/xor  per plane (read map select and map mask together), dst op= src;
     op 6 _blt_pp_masked  per word: read mode 1 (colour compare against 0) reads BP = 1 where the
                          source pixel is colour 0, then in read and write mode 0, for planes 0..3,
                          dst = (dst and BP) or src: colour 0 is transparent.
   Both pages step 40 bytes a row.

   Everything a caller or the screen can see is as the original leaves it: every register (BX the
   doubled op or the masked op's row count and width, CX/DX as the last loop leaves them, BP the
   masked op's last colour-0 mask, SI/DI past the last row; the far entry puts back SI, DI, BP,
   DS, ES), the flags of the last flag-setting instruction (the `cmp` ending each loop; the `shl
   si,1` of the far entry or the `shl bx,1` of _blt_pp_planar where nothing follows it: ops 1, 2
   and past the table, the bare retn modes, a masked op of width 0; the translation kept no flags
   for those shl), every read and write of the pages in order (in the port the pages are the
   emulated card: the latches, the read modes, the map mask), every port write in order, and the
   emulated stack (each push, the return address of each internal call). Calls into GFXMODE go
   through the runtime at their addresses, with the original's return addresses.

   Self-modifying code, kept as the original does it: _blt_pp_and/_or/_xor write the opcode byte
   21h/09h/31h at pp_logic_patch+1 (11B8h) before the plane loop; the row loop reads it back from
   CODE_GFX for every word, where the original executes the instruction, and does the operation it
   names; any other value (which nothing in the original writes) stops the port (port_halt). Proof:
   tools/fuzz/parts/bltpp.py, through the page bytes of each logic op (the handlers alone and
   through the far entry; the patched instruction's result on every word). The fuzz host has no
   region for CODE_GFX (the DOS side's bytes of 0AB9h fall in its "_TEXT" region, which is CODE_TEXT
   in the port), so the code block itself is not compared: a patch written to a wrong place that
   the loop also read back from there would not be seen.

   Past a table's end: a draw op 7..12 reads its handler from _blt_pp_mode_jt, which follows the
   op table (7: 11D6h, 8 and 9: _blt_pp_planar again, 10-12: 11DCh-11DEh); call_handler runs the
   offsets of this module it knows and sends any other through the runtime, as the original's
   `call ax` jumps there. The game uses ops 0 and 6 (BLITSTUB) and modes 1 and 2.

   Quirks kept as the original:
     - pp_logic_plane's jcxz (11A9h) for a width of 0 leaves before its `pop ds`: the exit pops DS
       into DI, DI into SI, SI into AX and returns to the pushed AX (the plane number and its bit:
       0100h for plane 0) as an address in 0AB9h, with DS still DGROUP and pp_logic_plane's return
       address left on the stack. The C does the same pops and jumps there (to GFXRECT's bytes in
       the original; through the runtime here, which has no entry there and stops the port);
     - the logic ops' plane loop does not step SI (each plane is read through the read map from
       the same address) and runs in write mode 1 (from _blt_pp_vga_regs; nothing on this path
       sets write mode 0): on the card the latches are stored, not the computed word;
     - the copy and logic row loops end when the 8-bit row count (DL) reaches 0, so a height of 256
       lines is none; after the first row CX is the width's low byte (DH, the row step back too):
       a width of 256 bytes or more runs its full width on the first row and only its low byte on
       the later ones (the copy that many bytes, the logic and masked ops half as many words);
     - the logic and masked ops' `loop` with CX 0 after the halving (a width of 1 byte, or a low
       byte of 0 or 1 after the first row) runs 65536 words (11C0h, 1145h).
   Dead code left out: the latch copy with 80-byte rows at 11DFh-120Eh and the skipping byte copy
   at 120Fh-126Ah (no table entry, no call), the retn bytes 11D7h-11DBh and 126Bh-126Dh (no table
   entry). */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* GFXMODE's routines (segment 0AB9h, near) */
#define GFXMODE_VGA_REGS_LOAD     0x064D   /* _vga_regs_load: DS:SI = index/value words */
#define GFXMODE_BLT_SETUP         0x0427   /* _blt_setup: ES:DI = request, CX = x unit */
#define GFXMODE_BLT_SET_PTRS      0x052D   /* _blt_set_ptrs: DS:SI = source, ES:DI = destination */

/* this module's offsets in 0AB9h (the jump tables hold them) */
#define OFF_PLANAR                0x1060   /* _blt_pp_planar: modes 1 and 2 */
#define OFF_OP_COPY               0x1087   /* op 0 */
#define OFF_OP_MASKED             0x10B8   /* op 6 */
#define OFF_OP_SPECIAL            0x1156   /* op 2: a retn */
#define OFF_OP_AND                0x1157   /* op 4 */
#define OFF_OP_OR                 0x115F   /* op 3 */
#define OFF_OP_XOR                0x1167   /* op 5 */
#define OFF_LOGIC_PATCH_OPC       0x11B8   /* pp_logic_patch+1: the opcode of `and es:[di],ax` */
#define OFF_OP_NONE               0x11D5   /* op 1: a retn */
#define OFF_MODE_CGA              0x11D6   /* video mode 0: a retn */
#define OFF_MODE_TANDY            0x11DC   /* video mode 3 */
#define OFF_MODE_MCGA             0x11DD   /* video mode 4 */
#define OFF_MODE_VGA256           0x11DE   /* video mode 5 */

/* return addresses of the internal and outside calls */
#define RET_PLANAR_REGS           0x1066
#define RET_PLANAR_SETUP          0x106C
#define RET_PLANAR_PTRS           0x1076
#define RET_PLANAR_OP             0x1086
#define RET_LOGIC_PLANE           0x118C
#define RET_FAR_MODE              0x12A1

/* the patched opcode's values */
#define OPC_OR       0x09
#define OPC_AND      0x21
#define OPC_XOR      0x31

/* DGROUP variables */
#define DG_PP_OP_JT         0x56B4   /* _blt_pp_op_jt: 7 handler offsets, by draw op */
#define DG_PP_MODE_JT       0x56C2   /* _blt_pp_mode_jt: 6 handler offsets, by video mode */
#define DG_PP_VGA_REGS      0x56CE   /* _blt_pp_vga_regs: for _vga_regs_load */
#define DG_VIDEO_MODE       0x541D   /* _video_mode */
#define DG_BLT_SRC_KIND     0x541F   /* _blt_src_kind (byte written) */
#define DG_BLT_DST_KIND     0x5420   /* _blt_dst_kind (byte written) */
#define DG_BLT_W            0x5431   /* _blt_w: width in bytes */
#define DG_BLT_H            0x5433   /* _blt_h: height in lines */

/* the request block (BLTREQ.INC) */
#define BLTREQ_SRC_PAGE     0x00
#define BLTREQ_DST_PAGE     0x0E
#define BLTREQ_OP           0x1C

#define BLT_KIND_PAGE       1
#define X_UNIT_BYTES        2        /* _blt_setup's x unit: 2 bytes (16 pixels) */
#define PAGE_ROW_BYTES      0x28     /* a page row: 320 pixels in 40 bytes per plane */
#define MAX_PAGE            1

/* EGA/VGA ports and registers (an index in AL, its value in AH for the word writes) */
#define PORT_SEQ_INDEX      0x3C4
#define PORT_SEQ_DATA       0x3C5
#define PORT_GC_INDEX       0x3CE
#define PORT_GC_DATA        0x3CF
#define SEQ_MAP_MASK        0x02
#define GC_READ_MAP         0x04
#define SEQ_MAPMASK_ALL     0x0F02   /* map mask: all four planes */
#define GC_MODE_READ1       0x0805   /* mode: read mode 1 (colour compare), write mode 0 */
#define GC_MODE_READ0       0x0005   /* mode: read mode 0, write mode 0 */
#define PLANE0_BIT          0x01
#define LAST_PLANE          3

uint32_t bltpp_blt_pp_planar(void);
uint32_t bltpp_blt_pp_copy(void);
uint32_t bltpp_blt_pp_masked(void);
uint32_t bltpp_blt_pp_and(void);
uint32_t bltpp_blt_pp_or(void);
uint32_t bltpp_blt_pp_xor(void);
uint32_t bltpp_retn(void);

/* a near call to one of this file's routines: push the return address, run it (it pops it) */
static uint32_t call_near(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(retip);
    c = fn();
    return c == ASM_RET ? 0 : c;
}

/* jg after a cmp */
static int greater(void) { return !ZF && SF == OF; }

/* the end of a row: back by the width's low byte, on by a page row on both sides */
static void next_row(uint8_t width_lo)
{
    CL = width_lo;
    SI = (uint16_t)(SI - CX);
    DI = (uint16_t)(DI - CX);
    SI = (uint16_t)(SI + PAGE_ROW_BYTES);
    DI = (uint16_t)(DI + PAGE_ROW_BYTES);
}

/* _blt_pp_copy (1087h): op 0. All four planes at once through the latches (write mode 1): _blt_h
   rows (DL) of _blt_w bytes (DH the width's low byte). */
uint32_t bltpp_blt_pp_copy(void)
{
    DF = 0;
    DX = PORT_SEQ_INDEX;
    AX = SEQ_MAPMASK_ALL;
    asm_out16(DX, AX);
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    DX = rw(pDS, DG_BLT_H);
    CX = rw(pDS, DG_BLT_W);
    DH = CL;
    SET_DS(pop16());
    for (;;) {
        sub8(DL, 0, 0);                            /* cmp dl,0: no rows left */
        if (ZF)
            break;
        DL = (uint8_t)(DL - 1);
        while (CX) {                               /* rep movsb: a read loads the latches, the write stores them */
            wb(pES, DI, rb(pDS, SI));
            SI = (uint16_t)(SI + STEP(1));
            DI = (uint16_t)(DI + STEP(1));
            CX--;
        }
        next_row(DH);
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* dst = (dst and BP) or src on the plane the registers select (read map and map mask) */
static void masked_plane(void)
{
    AX = rw(pES, DI);
    AX = (uint16_t)(AX & BP);
    AX = (uint16_t)(AX | rw(pDS, SI));
    ww(pES, DI, AX);
}

/* _blt_pp_masked (10B8h): op 6, colour 0 transparent. BL = rows left, BH = the width's low byte. */
uint32_t bltpp_blt_pp_masked(void)
{
    DX = PORT_GC_INDEX;
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = rw(pDS, DG_BLT_H);
    CX = rw(pDS, DG_BLT_W);
    BH = CL;
    SET_DS(pop16());
    if (CX) {                                      /* jcxz: a width of 0 does nothing */
        DX = PORT_GC_INDEX;
        for (;;) {
            sub8(BL, 0, 0);                        /* cmp bl,0: no rows left */
            if (ZF)
                break;
            BL = (uint8_t)(BL - 1);
            CX = (uint16_t)(CX >> 1);
            do {                                   /* loop: a CX of 0 runs 65536 words */
                AX = GC_MODE_READ1;
                asm_out16(DX, AX);
                AX = rw(pDS, SI);                  /* colour compare: 1 where the pixel is colour 0 */
                BP = AX;
                AX = GC_MODE_READ0;
                asm_out16(DX, AX);
                AX = 0 << 8 | GC_READ_MAP;         /* read map: plane 0 */
                asm_out16(DX, AX);
                DX = PORT_SEQ_INDEX;
                AX = 0x01 << 8 | SEQ_MAP_MASK;     /* map mask: plane 0 */
                asm_out16(DX, AX);
                masked_plane();
                AX = 0x02 << 8 | SEQ_MAP_MASK;     /* map mask: plane 1 */
                asm_out16(DX, AX);
                DX = PORT_GC_INDEX;
                AX = 1 << 8 | GC_READ_MAP;         /* read map: plane 1 */
                asm_out16(DX, AX);
                masked_plane();
                AX = 2 << 8 | GC_READ_MAP;         /* read map: plane 2 */
                asm_out16(DX, AX);
                DX = PORT_SEQ_INDEX;
                AX = 0x04 << 8 | SEQ_MAP_MASK;     /* map mask: plane 2 */
                asm_out16(DX, AX);
                masked_plane();
                AX = 0x08 << 8 | SEQ_MAP_MASK;     /* map mask: plane 3 */
                asm_out16(DX, AX);
                DX = PORT_GC_INDEX;
                AX = 3 << 8 | GC_READ_MAP;         /* read map: plane 3 */
                asm_out16(DX, AX);
                masked_plane();
                SI = (uint16_t)(SI + 2);
                DI = (uint16_t)(DI + 2);
            } while (--CX);
            next_row(BH);
        }
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* pp_logic_plane (1196h): the rows of one plane of ops 3, 4, 5; AX, SI and DI kept. Ends with its
   retn, or for a width of 0 with the original's fault: the jump to the address its unbalanced
   pops return to. */
static uint32_t logic_plane(void)
{
    push16(AX);
    push16(SI);
    push16(DI);
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    DX = rw(pDS, DG_BLT_H);
    CX = rw(pDS, DG_BLT_W);
    DH = CL;
    if (!CX) {
        /* kept as the original: jcxz before `pop ds`: DS stays DGROUP, the pops are one off (DI =
           the pushed DS, SI = DI, AX = SI) and the retn takes the pushed AX as its address */
        DI = pop16();
        SI = pop16();
        AX = pop16();
        return ASM_JMP(GFX_SEG, pop16());
    }
    SET_DS(pop16());
    for (;;) {
        sub8(DL, 0, 0);                            /* cmp dl,0: no rows left */
        if (ZF)
            break;
        DL = (uint8_t)(DL - 1);
        CX = (uint16_t)(CX >> 1);
        do {                                       /* loop: a CX of 0 runs 65536 words */
            uint16_t v;
            AX = rw(pDS, SI);
            v = rw(pES, DI);
            switch (CODE_GFX[OFF_LOGIC_PATCH_OPC]) {    /* the patched `and es:[di],ax` */
            case OPC_AND: v = logic16((uint16_t)(v & AX)); break;
            case OPC_OR:  v = logic16((uint16_t)(v | AX)); break;
            case OPC_XOR: v = logic16((uint16_t)(v ^ AX)); break;
            default: port_halt("GFXBLTPP: pp_logic_patch holds no and/or/xor opcode");
            }
            ww(pES, DI, v);
            SI = (uint16_t)(SI + 2);
            DI = (uint16_t)(DI + 2);
        } while (--CX);
        next_row(DH);
    }
    DI = pop16();
    SI = pop16();
    AX = pop16();
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* pp_logic_start (116Dh): ops 3, 4, 5 after the entry wrote the opcode. For planes 0..3: AL to the
   read map select, AH (its bit) to the map mask, then the plane's rows (SI is not stepped: each
   plane is read through the read map from the same address). */
static uint32_t logic_common(void)
{
    uint32_t c;
    DX = PORT_GC_INDEX;
    AL = GC_READ_MAP;
    asm_out8(DX, AL);
    DX = PORT_SEQ_INDEX;
    AL = SEQ_MAP_MASK;
    asm_out8(DX, AL);
    AL = 0;
    AH = PLANE0_BIT;
    for (;;) {
        DX = PORT_GC_DATA;
        asm_out8(DX, AL);                          /* read map select = the plane */
        DX = PORT_SEQ_DATA;
        asm_out8(DX, AH);                          /* map mask = its bit (xchg al,ah; out; xchg) */
        if ((c = call_near(logic_plane, RET_LOGIC_PLANE)) != 0)
            return c;
        AL = (uint8_t)(AL + 1);
        AH = (uint8_t)(AH << 1);
        sub8(AL, LAST_PLANE, 0);
        if (greater())                             /* four planes done */
            break;
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _blt_pp_and (1157h), _blt_pp_or (115Fh), _blt_pp_xor (1167h): ops 4, 3, 5: the opcode byte,
   then the common code */
uint32_t bltpp_blt_pp_and(void)
{
    wb(CODE_GFX, OFF_LOGIC_PATCH_OPC, OPC_AND);
    return logic_common();
}

uint32_t bltpp_blt_pp_or(void)
{
    wb(CODE_GFX, OFF_LOGIC_PATCH_OPC, OPC_OR);
    return logic_common();
}

uint32_t bltpp_blt_pp_xor(void)
{
    wb(CODE_GFX, OFF_LOGIC_PATCH_OPC, OPC_XOR);
    return logic_common();
}

/* blt_pp_op_special (1156h), blt_pp_op_none (11D5h), blt_pp_mode_cga (11D6h), _tandy (11DCh),
   _mcga (11DDh), _vga256 (11DEh): a bare retn each */
uint32_t bltpp_retn(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* Runs the handler at 0AB9h:`off` as a near call returning to `retip` (the op and mode tables).
   An offset that is not one of this module's handlers goes through the runtime, as the
   original's call jumps there. */
static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    switch (off) {
    case OFF_PLANAR:      return call_near(bltpp_blt_pp_planar, retip);
    case OFF_OP_COPY:     return call_near(bltpp_blt_pp_copy, retip);
    case OFF_OP_MASKED:   return call_near(bltpp_blt_pp_masked, retip);
    case OFF_OP_AND:      return call_near(bltpp_blt_pp_and, retip);
    case OFF_OP_OR:       return call_near(bltpp_blt_pp_or, retip);
    case OFF_OP_XOR:      return call_near(bltpp_blt_pp_xor, retip);
    case OFF_OP_SPECIAL:
    case OFF_OP_NONE:
    case OFF_MODE_CGA:
    case OFF_MODE_TANDY:
    case OFF_MODE_MCGA:
    case OFF_MODE_VGA256: return call_near(bltpp_retn, retip);
    default:              return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _blt_pp_planar (1060h): video modes 1 and 2. In: ES:DI = the request block, DS = DGROUP. */
uint32_t bltpp_blt_pp_planar(void)
{
    uint32_t c;
    uint16_t handler;

    SI = DG_PP_VGA_REGS;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_VGA_REGS_LOAD), RET_PLANAR_REGS)) != 0) return c;
    CX = X_UNIT_BYTES;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_BLT_SETUP), RET_PLANAR_SETUP)) != 0) return c;
    BX = rw(pES, DI + BLTREQ_OP);                  /* the draw op */
    push16(BX);
    BX = DI;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_BLT_SET_PTRS), RET_PLANAR_PTRS)) != 0) return c;
    BX = pop16();
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = shl16(BX, 1);
    AX = rw(pDS, BX + DG_PP_OP_JT);                /* the op's handler (past the table: see the header) */
    handler = AX;
    SET_DS(pop16());
    if ((c = call_handler(handler, RET_PLANAR_OP)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _blit_page_to_page_far (126Eh): far entry. DX:AX = the request block. A source or destination
   page above 1 (signed) does nothing; else both kinds are a page and the handler of _video_mode
   runs. DI, SI, BP, DS and ES kept. */
uint32_t bltpp_blit_page_to_page_far(void)
{
    uint32_t c;
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    BX = DGROUP_SEG;
    SET_DS(BX);
    SET_ES(DX);
    DI = AX;
    BX = rw(pES, DI + BLTREQ_SRC_PAGE);
    sub16(BX, MAX_PAGE, 0);
    if (!greater()) {                              /* a source page above 1 is refused (signed) */
        BP = rw(pES, DI + BLTREQ_DST_PAGE);
        sub16(BP, MAX_PAGE, 0);
        if (!greater()) {                          /* a destination page above 1 too */
            wb(pDS, DG_BLT_SRC_KIND, BLT_KIND_PAGE);
            wb(pDS, DG_BLT_DST_KIND, BLT_KIND_PAGE);
            SI = rw(pDS, DG_VIDEO_MODE);
            SI = shl16(SI, 1);
            if ((c = call_handler(rw(pDS, SI + DG_PP_MODE_JT), RET_FAR_MODE)) != 0) return c;
        }
    }
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
