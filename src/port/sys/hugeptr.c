/* hugeptr.c: HUGEPTR.ASM (segment 0CDAh) as readable C, M7: the first routines moved
   from the translation (asm2c's src/port/x86/hugeptr.c, now gone) to hand-written C; the module is
   out of src/port/asm2c_spec.py's MODULES, and this file's glue table is its one implementation.
   Huge-pointer arithmetic for the C and the assembly: a far pointer comes in ES:DI and goes out normalised in DX:AX (offset 0..15); a byte count comes in BX:AX.

   Each routine is called from translated code (UNPACK, the blitters, GFXMODE, PTRSTUBS) by a far
   call, so each ends as the original's retf does. Registers as the original leaves them, which the
   fuzzing compares (tools/fuzz/fuzz_targets.py: AX, BX, CX, DX, SI, DI, BP, SP, DS, ES):
     norm: BX = ES; CX kept;
     add:  BX = the normalised segment, CX = the count's low word;
     sub:  BX = the result's segment, CX = the count's low word.
   SI, DI, BP, DS and ES are the caller's (the original saves and restores them).
   The stack below SP and the flags are left as the original leaves them too (UNPACK's
   C, whose fuzz compares the stack, calls these; a routine that returns right after a call here, as
   UNPACK's bitmask handler does after its `loop`, leaves these flags to its caller). The original
   pushes DI, SI, BP, DS, ES; add and sub then load DS = BP = DGROUP and push AX, BX, CS and the
   return IP of their near call of _farptr_norm_far, which pushes the five again (BP and DS now
   DGROUP). The flags are those of the last flag-setting instruction: norm's `add ax,bx`; add's
   `cmp ax,0Fh`, or `and ax,0Fh` and `inc dx` when a sixteenth byte carries; sub's `sub bx,ax`. */
#include <stdint.h>
#include "x86/asmrt.h"

#define PARA_OFFSET_MASK 0x0F      /* the offset of a normalised far pointer: 0..15 */
#define PARA_SIZE        0x10      /* bytes in a paragraph */
#define HUGEPTR_CS       ((uint16_t)(0x0CDA + PORT_LOAD_SEG))
#define DGROUP_SEG       ((uint16_t)(0x103B + PORT_LOAD_SEG))
#define RET_ADD_NORM     0x0010    /* the IP after add's `call near ptr _farptr_norm_far` */
#define RET_SUB_NORM     0x0055    /* and sub's */

/* seg:off as segment + off/16 and off & 15 */
static void normalise(uint16_t seg, uint16_t off, uint16_t *nseg, uint16_t *noff)
{
    *nseg = (uint16_t)(seg + (off >> 4));
    *noff = (uint16_t)(off & PARA_OFFSET_MASK);
}

/* a 32-bit byte count, BX:AX, in whole paragraphs (the low 16 bits, as the original's shifts
   keep them) */
static uint16_t count_paras(uint16_t hi, uint16_t lo)
{
    return (uint16_t)((((uint32_t)hi << 16) | lo) >> 4);
}

static uint32_t far_return(void)
{
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* the five words each routine saves at its entry, as it pushes them */
static void push_saved(uint16_t bp, uint16_t ds)
{
    push16(DI); push16(SI); push16(bp); push16(ds); push16(asm_es);
}

/* add's and sub's frame: the saved words, AX, BX, CS, the inner call's return IP, and norm's saved
   words (BP and DS are DGROUP by then); all popped again before the routine returns */
static void push_frame(uint16_t retip)
{
    push_saved(BP, asm_ds);
    push16(AX); push16(BX); push16(HUGEPTR_CS); push16(retip);
    push_saved(DGROUP_SEG, DGROUP_SEG);
    SP = (uint16_t)(SP + 28);
}

/* _farptr_norm_far (0CDAh:0089h): DX:AX = ES:DI normalised */
uint32_t hugeptr_norm(void)
{
    push_saved(BP, asm_ds);
    SP = (uint16_t)(SP + 10);
    DX = add16((uint16_t)(DI >> 4), asm_es, 0);
    AX = (uint16_t)(DI & PARA_OFFSET_MASK);
    BX = asm_es;
    return far_return();
}

/* _farptr_add_far (0CDAh:0000h): DX:AX = ES:DI + BX:AX, normalised */
uint32_t hugeptr_add(void)
{
    uint16_t seg, off, lo = AX, paras = count_paras(BX, AX);
    push_frame(RET_ADD_NORM);
    normalise(asm_es, DI, &seg, &off);
    off = (uint16_t)(off + (lo & PARA_OFFSET_MASK));     /* 0..30 */
    DX = (uint16_t)(seg + paras);
    sub16(off, PARA_OFFSET_MASK, 0);                     /* `cmp ax,0Fh; jle` */
    if (off > PARA_OFFSET_MASK) {                        /* a sixteenth byte carries into the segment */
        off = logic16((uint16_t)(off & PARA_OFFSET_MASK));
        DX = inc16(DX);
    }
    AX = off; BX = seg; CX = lo;
    return far_return();
}

/* _farptr_sub_far (0CDAh:0045h): DX:AX = ES:DI - BX:AX, normalised */
uint32_t hugeptr_sub(void)
{
    uint16_t seg, off, lo = AX, paras = count_paras(BX, AX);
    push_frame(RET_SUB_NORM);
    normalise(asm_es, DI, &seg, &off);
    if (off < (lo & PARA_OFFSET_MASK)) {                 /* borrow a paragraph */
        off = (uint16_t)(off + PARA_SIZE);
        paras = (uint16_t)(paras + 1);
    }
    off = (uint16_t)(off - (lo & PARA_OFFSET_MASK));
    DX = sub16(seg, paras, 0); AX = off; BX = DX; CX = lo;
    return far_return();
}
