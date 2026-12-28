/* bltmm.c: GFXBLTMM.ASM (segment 0AB9h, CODE_GFX, offsets 07F0h-0A9Dh) as readable C, the
   memory-to-memory blitter, reached through sys/bltmm.glue (the translation, src/port/x86/gfxbltmm.c,
   stays in the tree until the module is taken out of src/port/asm2c_spec.py).

   _blit_mem_to_mem_far (the C's entry) marks both sides of the request as memory images and calls
   the handler for _video_mode (_blt_mm_mode_jt in DGROUP): for EGA and VGA that is _blt_mm_planar,
   which converts the request (GFXMODE's _blt_setup and _blt_set_ptrs), works out the bytes of one
   plane of each image (stride x height) and calls the draw op's handler (_blt_mm_op_jt in DGROUP):
   0 copy, 3 or, 4 and, 5 xor, 6 masked (colour 0 transparent), 1 and 2 a bare retn. An image is
   four planes one after the other; no video register is touched.

   Everything a caller can see is as the original leaves it: every register (BX, CX, DX and AX as
   the handlers leave them, SI/DI/BP as the near routines leave them), the flags (each path ends
   with a `cmp` of a loop, or with the `shl bx,1` before a table call when the handler is a bare
   retn or the masked op's jcxz is taken: kept with shl16), every memory write in order (word by
   word, as the CPU's `rep movsw` and read-modify-writes), and the emulated stack: each push, and
   the return address of each internal near call (the IP after the call) and far call to HUGEPTR's
   _farptr_norm_far (CS 0AB9h). The two jump tables are read from DGROUP each time; a handler
   offset that is not this file's goes through the runtime (asm_call), as the original's `call`.

   The code block (CODE_GFX) is written where the original writes its code segment:
   - the patched instruction: _blt_mm_and, _blt_mm_or and _blt_mm_xor store the opcode byte (21h
     and, 09h or, 31h xor) of the `and es:[di],ax` at 0972h into 0973h; the word loop of ops 3-5
     reads the byte back from CODE_GFX for every word, as the CPU executes it, and does what it
     names (a byte the three entries cannot store stops the port: port_halt);
   - mm_msk_dst_stride (0A9Ch), the cs: word in which _blt_mm_masked keeps the destination stride
     (DS is the source segment in its loop): written at the start, read back at each row's end.
   Proof: the fuzz targets bltmm_and/or/xor (each with the byte as an earlier blit left it) and
   bltmm_masked, bltmm_far_m1/m2, bltmm_planar compare the destination image byte for byte, so a
   wrong opcode byte or stride differs; the fuzz host has no CODE_GFX region yet, so the code block
   itself is not compared (a right byte written at a wrong place would not show).

   Quirks of the original kept as they are (each commented where it is):
   - the row loops count the rows in DL, the low byte of _blt_h (a height of 256 lines is none);
   - after the first row the width is DH, the low byte of _blt_w (CH is 0 after the row's string
     op or loop): a width past 255 bytes runs its full first row and short later rows;
   - a width under two bytes halves to 0 words: `rep movsw` copies none, the `loop`s of ops 3-6 run
     65536 words;
   - ops 3-6 step the planes by the plane size with no normalisation (the planes must lie in one
     64 KB segment), the copy normalises both pointers between planes;
   - _blt_mm_copy_plane and mm_logic_plane never test CX for 0 (the copy) and test the whole _blt_w
     (jcxz, ops 3-6) but the row count only in DL.
   Dead code left out: 099Ah-0A07h (a second copy of op 0 with the row loop inline) and 0A08h-0A6Fh
   (a byte-wise masked blit of nibble pixels): nothing reaches them; 0992h-0996h and 0A70h-0A72h are
   unreferenced retn bytes. */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define GFX_CS              ((uint16_t)(GFX_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* GFXMODE (near, segment 0AB9h) and HUGEPTR (far) */
#define GFXMODE_BLT_SETUP       0x0427   /* _blt_setup: ES:DI = request, CX = x unit */
#define GFXMODE_BLT_SET_PTRS    0x052D   /* _blt_set_ptrs: DS:SI = source, ES:DI = destination */
#define HUGEPTR_SEG             0x0CDA
#define HUGEPTR_FARPTR_NORM     0x0089   /* _farptr_norm_far: ES:DI in, DX:AX out */

/* this module's offsets in 0AB9h (the jump tables hold them) */
#define OFF_PLANAR              0x07F0   /* _blt_mm_planar */
#define OFF_COPY                0x0823   /* _blt_mm_copy: op 0 */
#define OFF_COPY_PLANE          0x0858   /* _blt_mm_copy_plane */
#define OFF_MASKED              0x0892   /* _blt_mm_masked: op 6 */
#define OFF_OP_SPECIAL          0x091E   /* op 2: a retn */
#define OFF_AND                 0x091F   /* _blt_mm_and: op 4 */
#define OFF_OR                  0x0927   /* _blt_mm_or: op 3 */
#define OFF_XOR                 0x092F   /* _blt_mm_xor: op 5 */
#define OFF_LOGIC_PATCH         0x0972   /* mm_logic_patch: `and es:[di],ax` (26h 21h 05h) */
#define OFF_OP_NONE             0x0990   /* op 1: a retn */
#define OFF_MODE_CGA            0x0991   /* video modes 0, 3, 4, 5: a retn each */
#define OFF_MODE_TANDY          0x0997
#define OFF_MODE_MCGA           0x0998
#define OFF_MODE_VGA256         0x0999
#define CS_MSK_DST_STRIDE       0x0A9C   /* mm_msk_dst_stride: a word in the code segment */

/* return addresses of the internal calls */
#define RET_PLANAR_SETUP        0x07F6
#define RET_PLANAR_SET_PTRS     0x080F
#define RET_PLANAR_HANDLER      0x0822
#define RET_COPY_PLANE          0x0829
#define RET_COPY_NORM_SRC       0x0844
#define RET_COPY_NORM_DST       0x084F
#define RET_LOGIC_PLANE         0x093A
#define RET_FAR_HANDLER         0x0A96

/* the opcode bytes stored into the patched instruction */
#define OPC_OR   0x09
#define OPC_AND  0x21
#define OPC_XOR  0x31

/* DGROUP variables */
#define DG_VIDEO_MODE       0x541D   /* _video_mode */
#define DG_BLT_SRC_KIND     0x541F   /* _blt_src_kind (byte written) */
#define DG_BLT_DST_KIND     0x5420   /* _blt_dst_kind (byte written) */
#define DG_BLT_DST_H        0x5425   /* _blt_dst_h: destination image height, lines */
#define DG_BLT_SRC_H        0x5427   /* _blt_src_h: source image height, lines */
#define DG_BLT_DST_STRIDE   0x5429   /* _blt_dst_stride: bytes per destination row */
#define DG_BLT_SRC_STRIDE   0x542B   /* _blt_src_stride: bytes per source row */
#define DG_BLT_W            0x5431   /* _blt_w: rectangle width, bytes */
#define DG_BLT_H            0x5433   /* _blt_h: rectangle height, lines */
#define DG_BLT_MM_OP_JT     0x5536   /* _blt_mm_op_jt: 7 handler offsets, by draw op */
#define DG_BLT_MM_MODE_JT   0x5544   /* _blt_mm_mode_jt: 6 handler offsets, by video mode */

#define BLTREQ_OP           0x1C     /* the request's draw op word */
#define BLT_KIND_MEM        0
#define X_UNIT_BYTES        2        /* _blt_setup's x scale: 2 bytes (16 pixels) */
#define LAST_PLANE          3

static const uint8_t *dgroup(void) { return asm_segbase(DGROUP_SEG); }

/* the near return of a routine of this file: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

static uint32_t call_gfxmode(uint16_t off, uint16_t retip)
{
    return asm_call(ASM_JMP(GFX_SEG, off), retip);
}

static uint32_t call_farptr_norm(uint16_t retip)
{
    return asm_callf(ASM_JMP(HUGEPTR_SEG, HUGEPTR_FARPTR_NORM), GFX_CS, retip);
}

/* The row loop's set-up shared by the three plane routines: with DS = DGROUP for the reads (the
   caller's DS pushed and popped), BX = the source stride, BP = the destination stride, DX = _blt_h,
   CX = _blt_w, then DH = the width's low byte (DL keeps the row count, the height's low byte). */
static void load_row_vars(void)
{
    const uint8_t *dg = dgroup();
    push16(asm_ds);
    BX = DGROUP_SEG;                 /* mov bx,DGROUP; mov ds,bx */
    SET_DS(BX);
    BX = rw(dg, DG_BLT_SRC_STRIDE);
    BP = rw(dg, DG_BLT_DST_STRIDE);
    DX = rw(dg, DG_BLT_H);
    CX = rw(dg, DG_BLT_W);
    DH = CL;
    SET_DS(pop16());
}

/* A row's end in every loop: back to the row's start (CX = DH, the width's low byte: kept as the
   original, CH is 0 here), then one stride down each side. */
static void next_row(uint16_t src_stride, uint16_t dst_stride)
{
    CL = DH;
    SI = (uint16_t)(SI - CX);
    DI = (uint16_t)(DI - CX);
    SI = (uint16_t)(SI + src_stride);
    DI = (uint16_t)(DI + dst_stride);
}

/* The row test of every loop: `cmp dl,0; je` and `dec dl`. 0 when the rows are done. */
static int next_row_left(void)
{
    sub8(DL, 0, 0);
    if (ZF)
        return 0;
    DL = (uint8_t)(DL - 1);
    return 1;
}

/* ---- op 0: the copy ------------------------------------------------------------------------ */

/* _blt_mm_copy_plane's work, entered at its return address: _blt_h rows of _blt_w / 2 words from
   DS:SI to ES:DI (rep movsw, in the direction DF gives), the strides _blt_src_stride and
   _blt_dst_stride. BX, BP, SI, DI kept; CX ends as DH, DX with DL 0. */
static void copy_plane_body(void)
{
    push16(BX);
    push16(BP);
    push16(SI);
    push16(DI);
    load_row_vars();
    /* kept as the original: no test of CX; a width under 2 bytes copies no word */
    while (next_row_left()) {
        for (CX = (uint16_t)(CX >> 1); CX; CX--) {     /* rep movsw */
            ww(pES, DI, rw(pDS, SI));
            SI = (uint16_t)(SI + STEP(2));
            DI = (uint16_t)(DI + STEP(2));
        }
        next_row(BX, BP);
    }
    DI = pop16();
    SI = pop16();
    BP = pop16();
    BX = pop16();
    near_ret();
}

/* _blt_mm_copy's work: the four planes (AH = 0..3), each by _blt_mm_copy_plane; after each but
   the last both pointers move on one plane (SI += BP, DI += BX) and are normalised again. */
static uint32_t copy_body(void)
{
    uint32_t c;
    DF = 0;
    AX = 0;
    for (;;) {
        push16(RET_COPY_PLANE);
        copy_plane_body();
        AH = (uint8_t)(AH + 1);
        sub8(AH, LAST_PLANE, 0);
        if (!ZF && SF == OF)           /* jg: four planes done */
            break;
        SI = (uint16_t)(SI + BP);
        DI = (uint16_t)(DI + BX);
        push16(AX);
        push16(BX);
        push16(DX);
        push16(DI);
        push16(asm_es);
        AX = asm_ds;                   /* the source pointer: ES:DI = DS:SI */
        SET_ES(AX);
        DI = SI;
        if ((c = call_farptr_norm(RET_COPY_NORM_SRC)) != 0) return c;
        SET_DS(DX);
        SI = AX;
        SET_ES(pop16());               /* then the destination's */
        DI = pop16();
        if ((c = call_farptr_norm(RET_COPY_NORM_DST)) != 0) return c;
        SET_ES(DX);
        DI = AX;
        DX = pop16();
        BX = pop16();
        AX = pop16();
    }
    near_ret();
    return 0;
}

/* ---- op 6: masked -------------------------------------------------------------------------- */

/* _blt_mm_masked's work. For each word: DX = not (the word of the four source planes or'ed), 1
   where the pixel is colour 0; then planes 3 down to 0: dst = (dst and DX) or src. The pointers
   walk up to plane 3 by BP (source) and BX (destination) and back, with no normalisation. The
   destination stride is kept in the code block (mm_msk_dst_stride), the source stride in AX,
   pushed with DX over each row's words. */
static void masked_body(void)
{
    const uint8_t *dg = dgroup();
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(dg, DG_BLT_DST_STRIDE);
    ww(CODE_GFX, CS_MSK_DST_STRIDE, AX);     /* mov cs:mm_msk_dst_stride,ax */
    AX = rw(dg, DG_BLT_SRC_STRIDE);
    DX = rw(dg, DG_BLT_H);
    CX = rw(dg, DG_BLT_W);
    DH = CL;
    SET_DS(pop16());
    if (CX == 0) {                           /* jcxz: no width, the flags as the caller left them */
        near_ret();
        return;
    }
    while (next_row_left()) {
        int plane;
        CX = (uint16_t)(CX >> 1);
        push16(AX);
        push16(DX);
        /* kept as the original: a width under 2 bytes runs 65536 words (`loop`) */
        do {
            DX = rw(pDS, SI);
            for (plane = 1; plane <= LAST_PLANE; plane++) {
                SI = (uint16_t)(SI + BP);
                DI = (uint16_t)(DI + BX);
                DX = (uint16_t)(DX | rw(pDS, SI));
            }
            DX = (uint16_t)~DX;
            for (plane = LAST_PLANE; plane >= 0; plane--) {
                AX = rw(pES, DI);
                AX = (uint16_t)(AX & DX);
                AX = (uint16_t)(AX | rw(pDS, SI));
                ww(pES, DI, AX);
                if (plane) {
                    SI = (uint16_t)(SI - BP);
                    DI = (uint16_t)(DI - BX);
                }
            }
            SI = (uint16_t)(SI + 2);
            DI = (uint16_t)(DI + 2);
        } while (--CX);
        DX = pop16();
        AX = pop16();
        next_row(AX, rw(CODE_GFX, CS_MSK_DST_STRIDE));   /* add di,cs:mm_msk_dst_stride */
    }
    near_ret();
}

/* ---- ops 3, 4, 5: and, or, xor through the patched instruction ------------------------------ */

/* The patched `es: and/or/xor [di],ax` at mm_logic_patch: its opcode byte read from the code
   block, as the CPU executes it. */
static void logic_word(void)
{
    uint8_t opcode = rb(CODE_GFX, OFF_LOGIC_PATCH + 1);
    uint16_t v = rw(pES, DI);
    switch (opcode) {
    case OPC_AND: v = logic16((uint16_t)(v & AX)); break;
    case OPC_OR:  v = logic16((uint16_t)(v | AX)); break;
    case OPC_XOR: v = logic16((uint16_t)(v ^ AX)); break;
    default:
        port_halt("GFXBLTMM (sys/bltmm.c): mm_logic_patch holds an opcode _blt_mm_and/or/xor cannot store");
    }
    ww(pES, DI, v);
}

/* mm_logic_plane's work, entered at its return address: the rows of one plane, dst = dst <op>
   src word by word. AX, BX, BP, SI, DI kept; CX and DX as the loop leaves them. */
static void logic_plane_body(void)
{
    push16(AX);
    push16(BX);
    push16(BP);
    push16(SI);
    push16(DI);
    load_row_vars();
    if (CX != 0) {                           /* jcxz */
        while (next_row_left()) {
            CX = (uint16_t)(CX >> 1);
            /* kept as the original: a width under 2 bytes runs 65536 words (`loop`) */
            do {
                AX = rw(pDS, SI);
                logic_word();
                SI = (uint16_t)(SI + 2);
                DI = (uint16_t)(DI + 2);
            } while (--CX);
            next_row(BX, BP);
        }
    }
    DI = pop16();
    SI = pop16();
    BP = pop16();
    BX = pop16();
    AX = pop16();
    near_ret();
}

/* _blt_mm_and, _blt_mm_or, _blt_mm_xor: the opcode stored, then mm_logic_start: the four planes
   (AH = 0..3), the pointers one plane on (SI += BP, DI += BX) after each but the last. */
static void logic_body(uint8_t opcode)
{
    wb(CODE_GFX, OFF_LOGIC_PATCH + 1, opcode);     /* mov byte ptr cs:mm_logic_patch+1,... */
    AX = 0;
    for (;;) {
        push16(RET_LOGIC_PLANE);
        logic_plane_body();
        AH = (uint8_t)(AH + 1);
        sub8(AH, LAST_PLANE, 0);
        if (!ZF && SF == OF)                 /* jg: four planes done */
            break;
        SI = (uint16_t)(SI + BP);
        DI = (uint16_t)(DI + BX);
    }
    near_ret();
}

/* ---- the dispatch -------------------------------------------------------------------------- */

static uint32_t planar_body(void);

/* Runs the handler at 0AB9h:`off` as a near call returning to `retip` (the op and mode tables'
   entries). An offset that is not this file's (an op or mode past the tables' ends) goes through
   the runtime, as the original's call. */
static uint32_t call_handler(uint16_t off, uint16_t retip)
{
    switch (off) {
    case OFF_PLANAR:
        push16(retip);
        return planar_body();
    case OFF_COPY:
        push16(retip);
        return copy_body();
    case OFF_MASKED:
        push16(retip);
        masked_body();
        return 0;
    case OFF_AND:
    case OFF_OR:
    case OFF_XOR:
        push16(retip);
        logic_body(off == OFF_AND ? OPC_AND : off == OFF_OR ? OPC_OR : OPC_XOR);
        return 0;
    case OFF_OP_SPECIAL:
    case OFF_OP_NONE:
    case OFF_MODE_CGA:
    case OFF_MODE_TANDY:
    case OFF_MODE_MCGA:
    case OFF_MODE_VGA256:
        push16(retip);                       /* a bare retn */
        near_ret();
        return 0;
    default:
        return asm_call(ASM_JMP(GFX_SEG, off), retip);
    }
}

/* _blt_mm_planar's work, entered at its return address. In: ES:DI = the request, DS = DGROUP.
   The request converted (x unit 2 bytes), BP = bytes per source plane, BX = bytes per destination
   plane (stride x height, the low words of the products), then the op's handler with DS:SI = the
   source and ES:DI = the destination. */
static uint32_t planar_body(void)
{
    uint32_t c;
    CX = X_UNIT_BYTES;
    if ((c = call_gfxmode(GFXMODE_BLT_SETUP, RET_PLANAR_SETUP)) != 0) return c;
    AX = rw(pDS, DG_BLT_SRC_STRIDE);
    mul16(rw(pDS, DG_BLT_SRC_H));
    BP = AX;
    AX = rw(pDS, DG_BLT_DST_STRIDE);
    mul16(rw(pDS, DG_BLT_DST_H));
    BX = AX;
    AX = rw(pES, DI + BLTREQ_OP);            /* the draw op, as _blt_setup left it */
    if ((c = call_gfxmode(GFXMODE_BLT_SET_PTRS, RET_PLANAR_SET_PTRS)) != 0) return c;
    push16(BX);
    push16(asm_ds);
    BX = AX;
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = shl16(BX, 1);                       /* kept as the original: bit 15 of the op is lost */
    AX = rw(pDS, BX + DG_BLT_MM_OP_JT);      /* past op 6 the table runs on into the mode table */
    SET_DS(pop16());
    BX = pop16();
    if ((c = call_handler(AX, RET_PLANAR_HANDLER)) != 0) return c;
    near_ret();
    return 0;
}

/* ---- the entry points (sys/bltmm.glue) ----------------------------------------------------- */

/* _blt_mm_planar (07F0h): video modes 1 and 2 (near) */
uint32_t bltmm_blt_mm_planar(void)
{
    uint32_t c = planar_body();
    return c ? c : ASM_RET;
}

/* _blt_mm_copy (0823h): op 0 (near) */
uint32_t bltmm_blt_mm_copy(void)
{
    uint32_t c = copy_body();
    return c ? c : ASM_RET;
}

/* _blt_mm_copy_plane (0858h): one plane of op 0 (near) */
uint32_t bltmm_blt_mm_copy_plane(void)
{
    copy_plane_body();
    return ASM_RET;
}

/* _blt_mm_masked (0892h): op 6 (near) */
uint32_t bltmm_blt_mm_masked(void)
{
    masked_body();
    return ASM_RET;
}

/* _blt_mm_and (091Fh), _blt_mm_or (0927h), _blt_mm_xor (092Fh): ops 4, 3, 5 (near) */
uint32_t bltmm_blt_mm_and(void)
{
    logic_body(OPC_AND);
    return ASM_RET;
}

uint32_t bltmm_blt_mm_or(void)
{
    logic_body(OPC_OR);
    return ASM_RET;
}

uint32_t bltmm_blt_mm_xor(void)
{
    logic_body(OPC_XOR);
    return ASM_RET;
}

/* the bare retn bytes the tables point at: op 1 (0990h), op 2 (091Eh), modes 0, 3, 4, 5 (0991h,
   0997h-0999h) */
uint32_t bltmm_retn(void)
{
    near_ret();
    return ASM_RET;
}

/* _blit_mem_to_mem_far (0A73h): far entry. DX:AX = the request block. Both kinds memory, then the
   handler for _video_mode. DI, SI, BP, DS and ES kept; DF cleared. */
uint32_t bltmm_blit_mem_to_mem_far(void)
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
    wb(pDS, DG_BLT_SRC_KIND, BLT_KIND_MEM);
    wb(pDS, DG_BLT_DST_KIND, BLT_KIND_MEM);
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = shl16(BX, 1);
    if ((c = call_handler(rw(pDS, BX + DG_BLT_MM_MODE_JT), RET_FAR_HANDLER)) != 0) return c;
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
