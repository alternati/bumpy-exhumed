/* bltpm.c: GFXBLTPM.ASM (segment 0AB9h, CODE_GFX, offsets 0DB0h-1057h) as readable C, the
   page-to-memory blitter, reached through sys/bltpm.glue (the translation, src/port/x86/gfxbltpm.c,
   stays in the tree until the module is taken out of src/port/asm2c_spec.py).

   _blit_page_to_mem_far (the C's entry, through BLITSTUB) does nothing for a page number above 1;
   else it marks the source as a screen page and the destination as a memory image and calls the
   handler for _video_mode (_blt_pm_mode_jt in DGROUP): for EGA and VGA that is _blt_pm_planar,
   which loads the graphics controller (_blt_pm_vga_regs through GFXMODE's _vga_regs_load),
   converts the request (_blt_setup, _blt_set_ptrs), works out the bytes of one destination plane
   (stride x height) and calls the draw op's handler (_blt_pm_op_jt in DGROUP): 0 copy, 3 or, 4 and,
   5 xor, 6 masked (colour 0 transparent), 1 and 2 a bare retn. The page is read plane by plane
   through the graphics controller's read map select (index 4), 40 bytes a row; the image is four
   planes one after the other. Op 6 reads each page word once more in read mode 1 (colour compare
   with colour 0, all planes cared for): BX = 1 where the pixel is colour 0, the mask.

   Everything a caller or the screen can see is as the original leaves it: every register (BX ends
   as _blt_dst_stride after the plane loops, CX and DX as the loops leave them, AX as the last
   plane or word leaves it), the flags (each path ends with a `cmp`, or with the `shl bx,1` before
   a table call when the handler is a bare retn or op 6's jcxz is taken, or with the far entry's
   `cmp bp,1` for a page above 1: kept), every memory read and write in order (word by word: the
   page words through the runtime's VGA model when DS is video memory), every port write in order
   (asm_out8 for the read map select's index and data bytes, asm_out16 for op 6's words), and the
   emulated stack: each push, the return address of each internal near call and of the far calls
   to HUGEPTR's _farptr_norm_far (CS 0AB9h). The two jump tables are read from DGROUP each time; a
   handler offset that is not this file's goes through the runtime (asm_call).

   Self-modifying code: _blt_pm_and, _blt_pm_or and _blt_pm_xor store the opcode byte (21h and, 09h
   or, 31h xor) of the `and es:[di],ax` at 0F18h into the code block (CODE_GFX) at 0F19h; the word
   loop of ops 3-5 reads the byte back from CODE_GFX for every word, as the CPU executes it, and
   does what it names (a byte the three entries cannot store stops the port: port_halt). Proof: the
   fuzz targets bltpm_and/or/xor (each started with the byte as an earlier blit left it),
   bltpm_far_m1/m2 and bltpm_planar compare the destination image byte for byte, so a wrong opcode
   byte differs; the fuzz host has no CODE_GFX region yet, so the code block itself is not compared.

   Quirks of the original kept as they are (each commented where it is):
   - the page number test is signed (`cmp bp,1; jg`): a negative page passes and _blt_set_ptrs
     reads _screen_pages[page] below the table;
   - the far entry does not clear DF (only op 0's `rep movsw` needs it, and _blt_pm_copy clears it);
   - the row loops count the rows in DL, the low byte of _blt_h; after the first row the width is
     DH, the low byte of _blt_w (CH is 0 after the row);
   - a width under two bytes halves to 0 words: `rep movsw` copies none, the `loop`s of ops 3-6 run
     65536 words;
   - ops 3-6 step the destination planes by BP with no normalisation; op 0 normalises it;
   - _blt_pm_copy_plane never tests CX for 0; ops 3-6 test the whole _blt_w (jcxz).
   Dead code left out: 0F3Fh-0FA9h (a copy packing two source bytes into one) and 0FAAh-1024h (a
   byte-wise masked blit of nibble pixels): nothing reaches them; 0F37h-0F3Bh are retn bytes only the
   unreferenced _blt_pm_nop_jt points at, 1025h-1027h unreferenced retn bytes. */
#include <stdint.h>
#include "x86/asmrt.h"

#define GFX_SEG             0x0AB9
#define GFX_CS              ((uint16_t)(GFX_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* GFXMODE (near, segment 0AB9h) and HUGEPTR (far) */
#define GFXMODE_VGA_REGS_LOAD   0x064D   /* _vga_regs_load: DS:SI = seven GC words, one sequencer word */
#define GFXMODE_BLT_SETUP       0x0427   /* _blt_setup: ES:DI = request, CX = x unit */
#define GFXMODE_BLT_SET_PTRS    0x052D   /* _blt_set_ptrs: DS:SI = source, ES:DI = destination */
#define HUGEPTR_SEG             0x0CDA
#define HUGEPTR_FARPTR_NORM     0x0089   /* _farptr_norm_far: ES:DI in, DX:AX out */

/* this module's offsets in 0AB9h (the jump tables hold them) */
#define OFF_PLANAR              0x0DB0   /* _blt_pm_planar */
#define OFF_COPY                0x0DE0   /* _blt_pm_copy: op 0 */
#define OFF_COPY_PLANE          0x0E09   /* _blt_pm_copy_plane */
#define OFF_MASKED              0x0E3C   /* _blt_pm_masked: op 6 */
#define OFF_OP_SPECIAL          0x0EC3   /* op 2: a retn */
#define OFF_AND                 0x0EC4   /* _blt_pm_and: op 4 */
#define OFF_OR                  0x0ECC   /* _blt_pm_or: op 3 */
#define OFF_XOR                 0x0ED4   /* _blt_pm_xor: op 5 */
#define OFF_LOGIC_PATCH         0x0F18   /* pm_logic_patch: `and es:[di],ax` (26h 21h 05h) */
#define OFF_OP_NONE             0x0F35   /* op 1: a retn */
#define OFF_MODE_CGA            0x0F36   /* video modes 0, 3, 4, 5: a retn each */
#define OFF_MODE_TANDY          0x0F3C
#define OFF_MODE_MCGA           0x0F3D
#define OFF_MODE_VGA256         0x0F3E

/* return addresses of the internal calls */
#define RET_PLANAR_VGA_REGS     0x0DB6
#define RET_PLANAR_SETUP        0x0DBC
#define RET_PLANAR_SET_PTRS     0x0DCF
#define RET_PLANAR_HANDLER      0x0DDF
#define RET_COPY_PLANE          0x0DF0
#define RET_COPY_NORM           0x0E00
#define RET_LOGIC_PLANE         0x0EE9
#define RET_FAR_HANDLER         0x1052

/* the opcode bytes stored into the patched instruction */
#define OPC_OR   0x09
#define OPC_AND  0x21
#define OPC_XOR  0x31

/* DGROUP variables */
#define DG_VIDEO_MODE       0x541D   /* _video_mode */
#define DG_BLT_SRC_KIND     0x541F   /* _blt_src_kind (byte written) */
#define DG_BLT_DST_KIND     0x5420   /* _blt_dst_kind (byte written) */
#define DG_BLT_DST_H        0x5425   /* _blt_dst_h: destination image height, lines */
#define DG_BLT_DST_STRIDE   0x5429   /* _blt_dst_stride: bytes per destination row */
#define DG_BLT_W            0x5431   /* _blt_w: rectangle width, bytes */
#define DG_BLT_H            0x5433   /* _blt_h: rectangle height, lines */
#define DG_BLT_PM_OP_JT     0x568A   /* _blt_pm_op_jt: 7 handler offsets, by draw op */
#define DG_BLT_PM_MODE_JT   0x5698   /* _blt_pm_mode_jt: 6 handler offsets, by video mode */
#define DG_BLT_PM_VGA_REGS  0x56A4   /* _blt_pm_vga_regs: 7 GC index/value words, 1 sequencer word */

#define BLTREQ_SRC_PAGE     0x00     /* the request's source page number */
#define BLTREQ_OP           0x1C     /* the request's draw op word */
#define BLT_KIND_MEM        0
#define BLT_KIND_PAGE       1
#define LAST_PAGE           1
#define X_UNIT_BYTES        2        /* _blt_setup's x scale: 2 bytes (16 pixels) */
#define LAST_PLANE          3
#define PAGE_ROW_BYTES      0x28     /* a page row: 320 pixels, 40 bytes a plane */

/* VGA graphics controller */
#define PORT_GC_INDEX       0x3CE
#define PORT_GC_DATA        0x3CF
#define GC_READ_MAP         0x04     /* read map select: the plane the reads come from */
#define GC_MODE             0x05     /* mode: 0 read mode 0, 8 read mode 1 (colour compare) */
#define GC_MODE_READ_COMPARE ((0x08 << 8) | GC_MODE)
#define GC_MODE_READ_PLANE   ((0x00 << 8) | GC_MODE)

static const uint8_t *dgroup(void) { return asm_segbase(DGROUP_SEG); }

/* the near return of a routine of this file: pop the return address */
static void near_ret(void) { SP = (uint16_t)(SP + 2); }

static uint32_t call_gfxmode(uint16_t off, uint16_t retip)
{
    return asm_call(ASM_JMP(GFX_SEG, off), retip);
}

/* The row loop's set-up of the three plane routines: DS = DGROUP for the reads (the caller's DS
   pushed and popped; the segment goes through BX in the copy, AX in the others: set by the
   caller), BX = the destination stride, DX = _blt_h, CX = _blt_w, then DH = the width's
   low byte (DL keeps the row count, the height's low byte). */
static void load_row_vars(void)
{
    const uint8_t *dg = dgroup();
    push16(asm_ds);
    SET_DS(DGROUP_SEG);
    BX = rw(dg, DG_BLT_DST_STRIDE);
    DX = rw(dg, DG_BLT_H);
    CX = rw(dg, DG_BLT_W);
    DH = CL;
    SET_DS(pop16());
}

/* `cmp dl,0; je` and `dec dl`: 0 when the rows are done */
static int next_row_left(void)
{
    sub8(DL, 0, 0);
    if (ZF)
        return 0;
    DL = (uint8_t)(DL - 1);
    return 1;
}

/* A row's end: back to the row's start (CX = DH, the width's low byte: kept as the original, CH
   is 0 here), then the next page row and one destination stride down. */
static void next_row(void)
{
    CL = DH;
    SI = (uint16_t)(SI - CX);
    DI = (uint16_t)(DI - CX);
    SI = (uint16_t)(SI + PAGE_ROW_BYTES);
    DI = (uint16_t)(DI + BX);
}

/* The read map select's index written once (`out dx,al`), AL = plane 0. */
static void read_map_index(void)
{
    DX = PORT_GC_INDEX;
    AL = GC_READ_MAP;
    asm_out8(DX, AL);
    AL = 0;
}

/* The plane AL to the read map select's data port. */
static void read_map_plane(void)
{
    DX = PORT_GC_DATA;
    asm_out8(DX, AL);
}

/* ---- op 0: the copy ------------------------------------------------------------------------ */

/* _blt_pm_copy_plane's work, entered at its return address: _blt_h rows of _blt_w / 2 words from
   the page at DS:SI to ES:DI (rep movsw, in the direction DF gives), 40 bytes a page row. SI, DI
   kept; BX = _blt_dst_stride, CX = DH, DX with DL 0. */
static void copy_plane_body(void)
{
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
        next_row();
    }
    DI = pop16();
    SI = pop16();
    near_ret();
}

/* _blt_pm_copy's work: for planes AL = 0..3 the read map select, then _blt_pm_copy_plane; after
   each but the last the destination moves on one plane (DI += BP) and is normalised again. */
static uint32_t copy_body(void)
{
    uint32_t c;
    DF = 0;
    read_map_index();
    for (;;) {
        read_map_plane();
        push16(RET_COPY_PLANE);
        copy_plane_body();
        AL = (uint8_t)(AL + 1);
        sub8(AL, LAST_PLANE, 0);
        if (!ZF && SF == OF)                 /* jg: four planes done */
            break;
        DI = (uint16_t)(DI + BP);
        push16(AX);
        push16(BX);
        push16(DX);
        if ((c = asm_callf(ASM_JMP(HUGEPTR_SEG, HUGEPTR_FARPTR_NORM), GFX_CS, RET_COPY_NORM)) != 0)
            return c;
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

/* _blt_pm_masked's work. For each word: in read mode 1 the page word is the colour-0 mask (BX);
   then in read mode 0, for planes 0..3 (read map select, DI += BP between them, no
   normalisation), dst = (dst and BX) or the page word. BX (the stride) and DX pushed over each
   row's words, DI over each word's planes. */
static void masked_body(void)
{
    AX = DGROUP_SEG;                         /* mov ax,DGROUP; mov ds,ax: AX left so on jcxz */
    load_row_vars();
    if (CX == 0) {                           /* jcxz: no width, the flags as the caller left them */
        near_ret();
        return;
    }
    while (next_row_left()) {
        CX = (uint16_t)(CX >> 1);
        push16(BX);
        push16(DX);
        DX = PORT_GC_INDEX;
        /* kept as the original: a width under 2 bytes runs 65536 words (`loop`) */
        do {
            int plane;
            push16(DI);
            AX = GC_MODE_READ_COMPARE;
            asm_out16(DX, AX);
            BX = rw(pDS, SI);                /* the mask: 1 where the page pixel is colour 0 */
            AX = GC_MODE_READ_PLANE;
            asm_out16(DX, AX);
            for (plane = 0; plane <= LAST_PLANE; plane++) {
                AX = (uint16_t)(plane << 8 | GC_READ_MAP);
                asm_out16(DX, AX);
                AX = rw(pES, DI);
                AX = (uint16_t)(AX & BX);
                AX = (uint16_t)(AX | rw(pDS, SI));
                ww(pES, DI, AX);
                if (plane < LAST_PLANE)
                    DI = (uint16_t)(DI + BP);
            }
            DI = pop16();
            SI = (uint16_t)(SI + 2);
            DI = (uint16_t)(DI + 2);
        } while (--CX);
        DX = pop16();
        BX = pop16();
        next_row();
    }
    near_ret();
}

/* ---- ops 3, 4, 5: and, or, xor through the patched instruction ------------------------------ */

/* The patched `es: and/or/xor [di],ax` at pm_logic_patch: its opcode byte read from the code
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
        port_halt("GFXBLTPM (sys/bltpm.c): pm_logic_patch holds an opcode _blt_pm_and/or/xor cannot store");
    }
    ww(pES, DI, v);
}

/* pm_logic_plane's work, entered at its return address: the rows of one plane, dst = dst <op>
   page word. AX, SI, DI kept; BX = _blt_dst_stride, CX and DX as the loop leaves them. */
static void logic_plane_body(void)
{
    push16(AX);
    push16(SI);
    push16(DI);
    AX = DGROUP_SEG;                         /* mov ax,DGROUP; mov ds,ax (AX popped back after) */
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
            next_row();
        }
    }
    DI = pop16();
    SI = pop16();
    AX = pop16();
    near_ret();
}

/* _blt_pm_and, _blt_pm_or, _blt_pm_xor: the opcode stored, then pm_logic_start: for planes
   AL = 0..3 the read map select and the plane's rows, DI += BP after each but the last. */
static void logic_body(uint8_t opcode)
{
    wb(CODE_GFX, OFF_LOGIC_PATCH + 1, opcode);     /* mov byte ptr cs:pm_logic_patch+1,... */
    read_map_index();
    for (;;) {
        read_map_plane();
        push16(RET_LOGIC_PLANE);
        logic_plane_body();
        AL = (uint8_t)(AL + 1);
        sub8(AL, LAST_PLANE, 0);
        if (!ZF && SF == OF)                 /* jg: four planes done */
            break;
        DI = (uint16_t)(DI + BP);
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

/* _blt_pm_planar's work, entered at its return address. In: ES:DI = the request, DS = DGROUP.
   The graphics controller loaded, the request converted (x unit 2 bytes), BP = bytes per
   destination plane (the low word of stride x height), then the op's handler with DS:SI = the
   first page byte and ES:DI = the destination. */
static uint32_t planar_body(void)
{
    uint32_t c;
    SI = DG_BLT_PM_VGA_REGS;
    if ((c = call_gfxmode(GFXMODE_VGA_REGS_LOAD, RET_PLANAR_VGA_REGS)) != 0) return c;
    CX = X_UNIT_BYTES;
    if ((c = call_gfxmode(GFXMODE_BLT_SETUP, RET_PLANAR_SETUP)) != 0) return c;
    AX = rw(pDS, DG_BLT_DST_STRIDE);
    mul16(rw(pDS, DG_BLT_DST_H));
    BP = AX;
    BX = rw(pES, DI + BLTREQ_OP);            /* the draw op, as _blt_setup left it */
    push16(BX);
    BX = DI;
    if ((c = call_gfxmode(GFXMODE_BLT_SET_PTRS, RET_PLANAR_SET_PTRS)) != 0) return c;
    BX = pop16();
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = shl16(BX, 1);                       /* kept as the original: bit 15 of the op is lost */
    AX = rw(pDS, BX + DG_BLT_PM_OP_JT);      /* past op 6 the table runs on into the mode table */
    SET_DS(pop16());
    if ((c = call_handler(AX, RET_PLANAR_HANDLER)) != 0) return c;
    near_ret();
    return 0;
}

/* ---- the entry points (sys/bltpm.glue) ----------------------------------------------------- */

/* _blt_pm_planar (0DB0h): video modes 1 and 2 (near) */
uint32_t bltpm_blt_pm_planar(void)
{
    uint32_t c = planar_body();
    return c ? c : ASM_RET;
}

/* _blt_pm_copy (0DE0h): op 0 (near) */
uint32_t bltpm_blt_pm_copy(void)
{
    uint32_t c = copy_body();
    return c ? c : ASM_RET;
}

/* _blt_pm_copy_plane (0E09h): one plane of op 0 (near) */
uint32_t bltpm_blt_pm_copy_plane(void)
{
    copy_plane_body();
    return ASM_RET;
}

/* _blt_pm_masked (0E3Ch): op 6 (near) */
uint32_t bltpm_blt_pm_masked(void)
{
    masked_body();
    return ASM_RET;
}

/* _blt_pm_and (0EC4h), _blt_pm_or (0ECCh), _blt_pm_xor (0ED4h): ops 4, 3, 5 (near) */
uint32_t bltpm_blt_pm_and(void)
{
    logic_body(OPC_AND);
    return ASM_RET;
}

uint32_t bltpm_blt_pm_or(void)
{
    logic_body(OPC_OR);
    return ASM_RET;
}

uint32_t bltpm_blt_pm_xor(void)
{
    logic_body(OPC_XOR);
    return ASM_RET;
}

/* the bare retn bytes the tables point at: op 2 (0EC3h), op 1 (0F35h), modes 0, 3, 4, 5 (0F36h,
   0F3Ch-0F3Eh) */
uint32_t bltpm_retn(void)
{
    near_ret();
    return ASM_RET;
}

/* _blit_page_to_mem_far (1028h): far entry. DX:AX = the request block. Nothing for a source page
   above 1; else the kinds page and memory, then the handler for _video_mode. DI, SI, BP, DS and ES
   kept. */
uint32_t bltpm_blit_page_to_mem_far(void)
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
    BP = rw(pES, DI + BLTREQ_SRC_PAGE);
    sub16(BP, LAST_PAGE, 0);
    /* kept as the original: a signed test (jg), a negative page number is blitted */
    if (ZF || SF != OF) {
        wb(pDS, DG_BLT_SRC_KIND, BLT_KIND_PAGE);
        wb(pDS, DG_BLT_DST_KIND, BLT_KIND_MEM);
        BX = rw(pDS, DG_VIDEO_MODE);
        BX = shl16(BX, 1);
        if ((c = call_handler(rw(pDS, BX + DG_BLT_PM_MODE_JT), RET_FAR_HANDLER)) != 0) return c;
    }
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
