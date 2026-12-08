/* bltmp.c: GFXBLTMP.ASM (segment 0AB9h, CODE_GFX, offsets 0AA0h-0DA7h) as readable C, M7:
   the blit memory -> screen page. The translation (asm2c's src/port/x86/gfxbltmp.c) is no longer
   reached: sys/glue.c's rows (sys/bltmp.glue) come first.

   _blit_mem_to_page_far (0D77h, the C's entry through BLITSTUB and MUSIC's player) takes DX:AX = a
   request block (BLTREQ.INC), refuses a destination page above 1 (a signed test: a negative page
   passes), marks the source as memory and the destination as a page, and calls the handler of
   _video_mode (_blt_mp_mode_jt): _blt_mp_planar for EGA and VGA, a bare retn for the others.
   _blt_mp_planar loads the VGA registers (write mode 0, bit mask FFh), converts the request
   (GFXMODE's _blt_setup with an x unit of 2 bytes, _blt_set_ptrs), sets BP = the bytes of one
   source plane (_blt_src_stride * _blt_src_h) and runs the draw op's handler (_blt_mp_op_jt) with
   DS:SI = the source (plane 0, normalised), ES:DI = the destination in the page:
     op 0 _blt_mp_copy        each plane under its map mask bit, rows of words;
     op 1                     a retn;
     op 2 _blt_mp_masked_inv  the masked loop with `not ax`: only the source's colour-0 pixels;
     op 3/4/5 _blt_mp_or/and/xor  per plane (read map select and map mask together), dst op= src;
     op 6 _blt_mp_masked      the masked loop with nops: colour 0 transparent.
   The masked loop: for each source word, AX = the four planes or'ed (1 = a pixel not colour 0),
   then per byte the mask goes to the bit mask register, a read of the page byte loads the
   latches, and planes 3, 2, 1, 0 are written with the map mask on each in turn.

   Everything a caller or the screen can see is as the original leaves it: every register (BP the
   plane size, BX the stride or the doubled op, CX/DX as the last loop leaves them, SI/DI past the
   last row in the masked ops; the far entry puts back SI, DI, BP, DS, ES), the flags of the last
   flag-setting instruction (the `cmp` ending each plane loop, `dec cl`/`cmp dl,ch` of the masked
   loop, and the `shl bx,1` of the far entry or of _blt_mp_planar where nothing follows it: op 1,
   the ops past the table, the bare retn of modes 0, 3, 4, 5, a masked op of width 0; the
   translation kept no flags for those shl), every read and write of the page in order (in the
   port the page is the emulated card: a read loads the latches, a write goes through the map and
   bit masks), every port write in order, and the emulated stack (each push, the return address of
   each internal call). The flags of the instructions a later one overwrites before anything tests
   them (the add/sub of the row steps, `xor ch,ch`, `inc si`, `shl al,1`) are not computed. Calls
   into GFXMODE (_vga_regs_load, _blt_setup, _blt_set_ptrs) and HUGEPTR (_farptr_norm_far) go
   through the runtime at their addresses, with the original's return addresses.

   Self-modifying code, kept as the original does it:
     _blt_mp_masked writes 9090h (nop nop) and _blt_mp_masked_inv 0D0F7h (not ax) at mp_mask_patch
       (0B81h); the masked loop reads the word back from CODE_GFX for every source word, where the
       original executes it, and inverts AX when it is `not ax`;
     _blt_mp_and/_or/_xor write the opcode byte 21h/09h/31h at mp_rop_patch+1 (0C63h); the row loop
       reads it back from CODE_GFX for every word and does the operation it names.
   Any other value there (which nothing in the original writes) stops the port (port_halt). The
   patch bytes are written at the same moment as the original writes them, before the loop. Proof:
   tools/fuzz/parts/bltmp.py, through the page bytes of every op (each op handler alone and through
   the far entry, the patched instruction's result on every word). The fuzz host has no region for
   CODE_GFX (the DOS side's bytes of 0AB9h fall in its "_TEXT" region, which is CODE_TEXT in the
   port), so the code block itself is not compared: a patch written to a wrong place that the loop
   also read back from there would not be seen.

   Past a table's end: a draw op 7..12 reads its handler from _blt_mp_mode_jt, which follows the
   op table (7: 0C80h, 8 and 9: _blt_mp_planar again, 10-12: 0C86h-0C88h); 13.. the VGA register
   words. call_handler runs the offsets of this module it knows and sends any other through the
   runtime, as the original's `call ax` jumps there. A _video_mode past 5 likewise. The game uses
   ops 0, 3, 4, 5 and 6 and modes 1 and 2.

   Quirks kept as the original:
     - the row loops end when the 8-bit row count (DL, _blt_h's low byte) equals CH: on the first
       test that is _blt_w's high byte, later 0 (the loop leaves CH 0): a height of 256 lines is
       none, and a width of 256 bytes or more runs DL down through 0 (0B17h, 0B66h, 0C58h);
     - the copy and the logic ops step back by _blt_w's low byte after a row of _blt_w / 2 words: an
       odd width moves the next row one byte on (0B23h, 0C6Fh); a width under 2 bytes copies
       nothing (rep movsw with CX 0) but runs the logic ops' `loop` 65536 times (0C6Bh);
     - the masked loop counts words in CL only (CH holds the second byte's mask): _blt_w / 2 a
       multiple of 256 runs 256 words a row (0BE7h);
     - the masked loop's movsb follows DF as the caller left it (nothing clears it; 0BB4h, 0BE6h);
     - the copy normalises the source pointer between planes (HUGEPTR); the masked and logic ops
       step SI by BP within the segment (0AE5h, 0B74h, 0C3Ah).
   Dead code left out: the two nibble-expanding copies at 0C89h-0D00h and 0D01h-0D73h (no table
   entry, no call), the retn bytes 0C81h-0C85h and 0D74h-0D76h (no table entry). */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define GFX_CS              ((uint16_t)(0x0AB9 + PORT_LOAD_SEG))
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* GFXMODE's routines (segment 0AB9h, near) and HUGEPTR's (far) */
#define GFXMODE_VGA_REGS_LOAD     0x064D   /* _vga_regs_load: DS:SI = index/value words */
#define GFXMODE_BLT_SETUP         0x0427   /* _blt_setup: ES:DI = request, CX = x unit */
#define GFXMODE_BLT_SET_PTRS      0x052D   /* _blt_set_ptrs: DS:SI = source, ES:DI = destination */
#define HUGEPTR_SEG               0x0CDA
#define HUGEPTR_NORM              0x0089   /* _farptr_norm_far: DX:AX = ES:DI normalised */

/* this module's offsets in 0AB9h (the jump tables hold them) */
#define OFF_PLANAR                0x0AA0   /* _blt_mp_planar: modes 1 and 2 */
#define OFF_OP_COPY               0x0AD0   /* op 0 */
#define OFF_OP_MASKED             0x0B33   /* op 6 */
#define OFF_OP_MASKED_INV         0x0B3C   /* op 2 */
#define OFF_MASK_PATCH            0x0B81   /* mp_mask_patch: nop nop / not ax */
#define OFF_OP_AND                0x0BFD   /* op 4 */
#define OFF_OP_OR                 0x0C05   /* op 3 */
#define OFF_OP_XOR                0x0C0D   /* op 5 */
#define OFF_ROP_PATCH_OPC         0x0C63   /* mp_rop_patch+1: the opcode of `and es:[di],ax` */
#define OFF_OP_NONE               0x0C7F   /* op 1: a retn */
#define OFF_MODE_CGA              0x0C80   /* video mode 0: a retn */
#define OFF_MODE_TANDY            0x0C86   /* video mode 3 */
#define OFF_MODE_MCGA             0x0C87   /* video mode 4 */
#define OFF_MODE_VGA256           0x0C88   /* video mode 5 */

/* return addresses of the internal and outside calls */
#define RET_PLANAR_REGS           0x0AA6
#define RET_PLANAR_SETUP          0x0AAC
#define RET_PLANAR_PTRS           0x0ABF
#define RET_PLANAR_OP             0x0ACF
#define RET_COPY_NORM             0x0AF6
#define RET_ROP_ROWS              0x0C32
#define RET_FAR_MODE              0x0DA2

/* the patched code's values */
#define OPC_OR       0x09
#define OPC_AND      0x21
#define OPC_XOR      0x31
#define OPC_NOP_NOP  0x9090
#define OPC_NOT_AX   0xD0F7

/* DGROUP variables */
#define DG_MP_OP_JT         0x5550   /* _blt_mp_op_jt: 7 handler offsets, by draw op */
#define DG_MP_MODE_JT       0x555E   /* _blt_mp_mode_jt: 6 handler offsets, by video mode */
#define DG_MP_VGA_REGS      0x556A   /* _blt_mp_vga_regs: for _vga_regs_load */
#define DG_VIDEO_MODE       0x541D   /* _video_mode */
#define DG_BLT_SRC_KIND     0x541F   /* _blt_src_kind (byte written) */
#define DG_BLT_DST_KIND     0x5420   /* _blt_dst_kind (byte written) */
#define DG_BLT_SRC_H        0x5427   /* _blt_src_h: source lines */
#define DG_BLT_SRC_STRIDE   0x542B   /* _blt_src_stride: source bytes per line */
#define DG_BLT_W            0x5431   /* _blt_w: width in bytes */
#define DG_BLT_H            0x5433   /* _blt_h: height in lines */

/* the request block (BLTREQ.INC) */
#define BLTREQ_DST_PAGE     0x0E
#define BLTREQ_OP           0x1C

#define BLT_KIND_MEM        0
#define BLT_KIND_PAGE       1
#define X_UNIT_BYTES        2        /* _blt_setup's x unit: 2 bytes (16 pixels) */
#define PAGE_ROW_BYTES      0x28     /* a page row: 320 pixels in 40 bytes per plane */
#define MAX_PAGE            1

/* EGA/VGA ports and registers */
#define PORT_SEQ_INDEX      0x3C4
#define PORT_SEQ_DATA       0x3C5
#define PORT_GC_INDEX       0x3CE
#define PORT_GC_DATA        0x3CF
#define SEQ_MAP_MASK        0x02
#define GC_READ_MAP         0x04
#define GC_BIT_MASK         0x08
#define SEQ_MAP_MASK_NONE   0x0002   /* out dx,ax: index 2 (map mask), value 0: no plane */
#define PLANE0_BIT          0x01
#define PLANE3_BIT          0x08
#define LAST_PLANE          3

uint32_t bltmp_blt_mp_planar(void);
uint32_t bltmp_blt_mp_copy(void);
uint32_t bltmp_blt_mp_masked(void);
uint32_t bltmp_blt_mp_masked_inv(void);
uint32_t bltmp_blt_mp_and(void);
uint32_t bltmp_blt_mp_or(void);
uint32_t bltmp_blt_mp_xor(void);
uint32_t bltmp_retn(void);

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

/* push ds; mov <reg>,DGROUP; mov ds,<reg>; BX = _blt_src_stride, DX = _blt_h, CX = _blt_w,
   DH = CL; pop ds: the row set-up of the three ops (`seg_reg` is the register the original loads
   DGROUP through: BX in the copy and masked ops, AX in the logic ops; it keeps DGROUP after) */
static void load_sizes(uint16_t *seg_reg)
{
    push16(asm_ds);
    *seg_reg = DGROUP_SEG;
    SET_DS(DGROUP_SEG);
    BX = rw(pDS, DG_BLT_SRC_STRIDE);
    DX = rw(pDS, DG_BLT_H);
    CX = rw(pDS, DG_BLT_W);
    DH = CL;                                       /* DH = the width's low byte */
    SET_DS(pop16());
}

/* the end of a row: back by the width's low byte (CX = DH), on by a source and a page row */
static void next_row(void)
{
    CL = DH;
    SI = (uint16_t)(SI - CX);
    DI = (uint16_t)(DI - CX);
    SI = (uint16_t)(SI + BX);
    DI = (uint16_t)(DI + PAGE_ROW_BYTES);
}

/* the row test of every loop: cmp dl,ch; je (DL the rows left, CH the width's high byte at first,
   then 0) */
static int rows_done(void)
{
    sub8(DL, CH, 0);
    return ZF;
}

/* mp_copy_rows (0B00h): the rows of one plane of op 0; SI and DI kept */
static void copy_rows(void)
{
    push16(SI);
    push16(DI);
    load_sizes(&BX);
    while (!rows_done()) {
        DL = (uint8_t)(DL - 1);
        CX = (uint16_t)(CX >> 1);
        while (CX) {                               /* rep movsw (DF clear: the cld at the entry) */
            ww(pES, DI, rw(pDS, SI));
            SI = (uint16_t)(SI + STEP(2));
            DI = (uint16_t)(DI + STEP(2));
            CX--;
        }
        next_row();
    }
    DI = pop16();
    SI = pop16();
}

/* _blt_mp_copy (0AD0h): op 0. For map mask bits 1, 2, 4, 8 (AL): select the plane and copy its
   rows; between planes the source moves on BP bytes and is normalised (HUGEPTR). */
uint32_t bltmp_blt_mp_copy(void)
{
    uint32_t c;
    DF = 0;
    DX = PORT_SEQ_INDEX;
    AL = SEQ_MAP_MASK;
    asm_out8(DX, AL);
    AL = PLANE0_BIT;
    for (;;) {
        DX = PORT_SEQ_DATA;
        asm_out8(DX, AL);                          /* write the plane in AL only */
        copy_rows();
        AL = (uint8_t)(AL << 1);
        sub8(AL, PLANE3_BIT, 0);
        if (greater())                             /* AL = 10h: four planes done */
            break;
        SI = (uint16_t)(SI + BP);                  /* the next source plane, normalised */
        push16(AX);
        push16(BX);
        push16(DI);
        push16(asm_es);
        AX = asm_ds;
        SET_ES(AX);
        DI = SI;
        if ((c = asm_callf(ASM_JMP(HUGEPTR_SEG, HUGEPTR_NORM), GFX_CS, RET_COPY_NORM)) != 0)
            return c;
        SET_DS(DX);
        SI = AX;
        SET_ES(pop16());
        DI = pop16();
        BX = pop16();
        AX = pop16();
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* One destination byte of the masked loop: AH = its mask (to the bit mask register), a read of
   the page byte loads the latches, then planes 3, 2, 1, 0 (SI at the source's plane 3, back BP a
   plane) are written under their map mask; the last by movsb. */
static void masked_byte(void)
{
    DX = PORT_GC_INDEX;
    AL = GC_BIT_MASK;
    asm_out16(DX, AX);
    AL = rb(pES, DI);                              /* the read that loads the latches */
    DX = PORT_SEQ_DATA;
    AL = PLANE3_BIT;
    asm_out8(DX, AL);
    AH = rb(pDS, SI);                              /* plane 3 */
    wb(pES, DI, AH);
    AL = (uint8_t)(AL >> 1);
    asm_out8(DX, AL);
    SI = (uint16_t)(SI - BP);
    AH = rb(pDS, SI);                              /* plane 2 */
    wb(pES, DI, AH);
    AL = (uint8_t)(AL >> 1);
    asm_out8(DX, AL);
    SI = (uint16_t)(SI - BP);
    AH = rb(pDS, SI);                              /* plane 1 */
    wb(pES, DI, AH);
    AL = (uint8_t)(AL >> 1);
    asm_out8(DX, AL);
    SI = (uint16_t)(SI - BP);
    wb(pES, DI, rb(pDS, SI));                      /* plane 0: movsb (kept as the original: DF as */
    SI = (uint16_t)(SI + STEP(1));                 /* the caller left it) */
    DI = (uint16_t)(DI + STEP(1));
}

/* mp_mask_common (0B43h): the loop of ops 2 and 6, after the entry wrote the patch word; ends
   with its retn */
static uint32_t masked_common(void)
{
    DX = PORT_SEQ_INDEX;
    AX = SEQ_MAP_MASK_NONE;                        /* map mask 0 for now */
    asm_out16(DX, AX);
    load_sizes(&BX);
    if (CX) {                                      /* jcxz: a width of 0 does nothing */
        while (!rows_done()) {
            DL = (uint8_t)(DL - 1);
            CX = (uint16_t)(CX >> 1);
            push16(DX);
            do {                                   /* the words of a row, counted in CL only */
                uint16_t patch;
                AX = rw(pDS, SI);                  /* the four planes or'ed: 1 = not colour 0 */
                SI = (uint16_t)(SI + BP);
                AX = (uint16_t)(AX | rw(pDS, SI));
                SI = (uint16_t)(SI + BP);
                AX = (uint16_t)(AX | rw(pDS, SI));
                SI = (uint16_t)(SI + BP);
                AX = (uint16_t)(AX | rw(pDS, SI));
                push16(SI);
                patch = rw(CODE_GFX, OFF_MASK_PATCH);   /* the patched instruction */
                if (patch == OPC_NOT_AX)
                    AX = (uint16_t)~AX;
                else if (patch != OPC_NOP_NOP)
                    port_halt("GFXBLTMP: mp_mask_patch holds neither nop nop nor not ax");
                CH = AH;                           /* the second byte's mask */
                AH = AL;
                masked_byte();
                AH = CH;
                SI = pop16();
                SI = (uint16_t)(SI + 1);
                masked_byte();
                CL = dec8(CL);
            } while (!ZF);
            DX = pop16();
            CH = 0;                                /* xor ch,ch (its flags: the cmp follows) */
            next_row();
        }
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _blt_mp_masked (0B33h): op 6: patch nop nop, then the masked loop */
uint32_t bltmp_blt_mp_masked(void)
{
    ww(CODE_GFX, OFF_MASK_PATCH, OPC_NOP_NOP);
    return masked_common();
}

/* _blt_mp_masked_inv (0B3Ch): op 2: patch not ax, then the masked loop */
uint32_t bltmp_blt_mp_masked_inv(void)
{
    ww(CODE_GFX, OFF_MASK_PATCH, OPC_NOT_AX);
    return masked_common();
}

/* mp_rop_rows (0C3Eh): the rows of one plane of ops 3, 4, 5; AX, SI and DI kept */
static uint32_t rop_rows(void)
{
    push16(AX);
    push16(SI);
    push16(DI);
    load_sizes(&AX);
    if (CX) {                                      /* jcxz */
        while (!rows_done()) {
            DL = (uint8_t)(DL - 1);
            CX = (uint16_t)(CX >> 1);
            do {                                   /* loop: a CX of 0 runs 65536 words */
                uint16_t v;
                AX = rw(pDS, SI);
                v = rw(pES, DI);
                switch (CODE_GFX[OFF_ROP_PATCH_OPC]) {   /* the patched `and es:[di],ax` */
                case OPC_AND: v = logic16((uint16_t)(v & AX)); break;
                case OPC_OR:  v = logic16((uint16_t)(v | AX)); break;
                case OPC_XOR: v = logic16((uint16_t)(v ^ AX)); break;
                default: port_halt("GFXBLTMP: mp_rop_patch holds no and/or/xor opcode");
                }
                ww(pES, DI, v);
                SI = (uint16_t)(SI + 2);
                DI = (uint16_t)(DI + 2);
            } while (--CX);
            next_row();
        }
    }
    DI = pop16();
    SI = pop16();
    AX = pop16();
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* mp_rop_common (0C13h): ops 3, 4, 5 after the entry wrote the opcode. For planes 0..3: AL to the
   read map select, AH (its bit) to the map mask, then the rows; the source moves on BP. */
static uint32_t rop_common(void)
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
        if ((c = call_near(rop_rows, RET_ROP_ROWS)) != 0)
            return c;
        AL = (uint8_t)(AL + 1);
        AH = (uint8_t)(AH << 1);
        sub8(AL, LAST_PLANE, 0);
        if (greater())                             /* four planes done */
            break;
        SI = (uint16_t)(SI + BP);
    }
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _blt_mp_and (0BFDh), _blt_mp_or (0C05h), _blt_mp_xor (0C0Dh): ops 4, 3, 5: the opcode byte,
   then the common code */
uint32_t bltmp_blt_mp_and(void)
{
    wb(CODE_GFX, OFF_ROP_PATCH_OPC, OPC_AND);
    return rop_common();
}

uint32_t bltmp_blt_mp_or(void)
{
    wb(CODE_GFX, OFF_ROP_PATCH_OPC, OPC_OR);
    return rop_common();
}

uint32_t bltmp_blt_mp_xor(void)
{
    wb(CODE_GFX, OFF_ROP_PATCH_OPC, OPC_XOR);
    return rop_common();
}

/* blt_mp_op_none (0C7Fh), blt_mp_mode_cga (0C80h), _tandy (0C86h), _mcga (0C87h), _vga256
   (0C88h): a bare retn each */
uint32_t bltmp_retn(void)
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
    case OFF_PLANAR:        return call_near(bltmp_blt_mp_planar, retip);
    case OFF_OP_COPY:       return call_near(bltmp_blt_mp_copy, retip);
    case OFF_OP_MASKED:     return call_near(bltmp_blt_mp_masked, retip);
    case OFF_OP_MASKED_INV: return call_near(bltmp_blt_mp_masked_inv, retip);
    case OFF_OP_AND:        return call_near(bltmp_blt_mp_and, retip);
    case OFF_OP_OR:         return call_near(bltmp_blt_mp_or, retip);
    case OFF_OP_XOR:        return call_near(bltmp_blt_mp_xor, retip);
    case OFF_OP_NONE:
    case OFF_MODE_CGA:
    case OFF_MODE_TANDY:
    case OFF_MODE_MCGA:
    case OFF_MODE_VGA256:   return call_near(bltmp_retn, retip);
    default:                return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _blt_mp_planar (0AA0h): video modes 1 and 2. In: ES:DI = the request block, DS = DGROUP. */
uint32_t bltmp_blt_mp_planar(void)
{
    uint32_t c;
    uint16_t handler;

    SI = DG_MP_VGA_REGS;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_VGA_REGS_LOAD), RET_PLANAR_REGS)) != 0) return c;
    CX = X_UNIT_BYTES;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_BLT_SETUP), RET_PLANAR_SETUP)) != 0) return c;
    AX = rw(pDS, DG_BLT_SRC_STRIDE);
    mul16(rw(pDS, DG_BLT_SRC_H));
    BP = AX;                                       /* the bytes of one source plane */
    BX = rw(pES, DI + BLTREQ_OP);                  /* the draw op */
    push16(BX);
    BX = DI;
    if ((c = asm_call(ASM_JMP(GFX_SEG, GFXMODE_BLT_SET_PTRS), RET_PLANAR_PTRS)) != 0) return c;
    BX = pop16();
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = shl16(BX, 1);
    AX = rw(pDS, BX + DG_MP_OP_JT);                /* the op's handler (past the table: see the header) */
    handler = AX;
    SET_DS(pop16());
    if ((c = call_handler(handler, RET_PLANAR_OP)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _blit_mem_to_page_far (0D77h): far entry. DX:AX = the request block. A destination page above 1
   (signed) does nothing; else the source is memory, the destination a page, and the handler of
   _video_mode runs. DI, SI, BP, DS and ES kept. */
uint32_t bltmp_blit_mem_to_page_far(void)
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
    BP = rw(pES, DI + BLTREQ_DST_PAGE);
    sub16(BP, MAX_PAGE, 0);
    if (!greater()) {                              /* a page above 1 is refused (signed) */
        wb(pDS, DG_BLT_SRC_KIND, BLT_KIND_MEM);
        wb(pDS, DG_BLT_DST_KIND, BLT_KIND_PAGE);
        BX = rw(pDS, DG_VIDEO_MODE);
        BX = shl16(BX, 1);
        if ((c = call_handler(rw(pDS, BX + DG_MP_MODE_JT), RET_FAR_MODE)) != 0) return c;
    }
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
