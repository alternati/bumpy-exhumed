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
   SI, DI, BP, DS and ES are the caller's (the original saves and restores them). Flags are not
   compared: no caller tests them after the call. */
#include <stdint.h>
#include "x86/asmrt.h"

#define PARA_OFFSET_MASK 0x0F      /* the offset of a normalised far pointer: 0..15 */
#define PARA_SIZE        0x10      /* bytes in a paragraph */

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

/* _farptr_norm_far (0CDAh:0089h): DX:AX = ES:DI normalised */
uint32_t hugeptr_norm(void)
{
    uint16_t seg, off;
    normalise(asm_es, DI, &seg, &off);
    DX = seg; AX = off; BX = asm_es;
    return far_return();
}

/* _farptr_add_far (0CDAh:0000h): DX:AX = ES:DI + BX:AX, normalised */
uint32_t hugeptr_add(void)
{
    uint16_t seg, off, lo = AX, paras = count_paras(BX, AX);
    normalise(asm_es, DI, &seg, &off);
    off = (uint16_t)(off + (lo & PARA_OFFSET_MASK));     /* 0..30 */
    DX = (uint16_t)(seg + paras);
    if (off > PARA_OFFSET_MASK) {                        /* a sixteenth byte carries into the segment */
        off &= PARA_OFFSET_MASK;
        DX = (uint16_t)(DX + 1);
    }
    AX = off; BX = seg; CX = lo;
    return far_return();
}

/* _farptr_sub_far (0CDAh:0045h): DX:AX = ES:DI - BX:AX, normalised */
uint32_t hugeptr_sub(void)
{
    uint16_t seg, off, lo = AX, paras = count_paras(BX, AX);
    normalise(asm_es, DI, &seg, &off);
    if (off < (lo & PARA_OFFSET_MASK)) {                 /* borrow a paragraph */
        off = (uint16_t)(off + PARA_SIZE);
        paras = (uint16_t)(paras + 1);
    }
    off = (uint16_t)(off - (lo & PARA_OFFSET_MASK));
    DX = (uint16_t)(seg - paras); AX = off; BX = DX; CX = lo;
    return far_return();
}

/* The glue table (asmrt.c's asm_glues): where translated code calls hand-written C. */
#define HUGEPTR_SEG 0x0CDA
const struct asm_glue asm_glues[] = {
    { HUGEPTR_SEG, 0x0000, hugeptr_add,  "_farptr_add_far" },
    { HUGEPTR_SEG, 0x0045, hugeptr_sub,  "_farptr_sub_far" },
    { HUGEPTR_SEG, 0x0089, hugeptr_norm, "_farptr_norm_far" },
    { 0, 0, 0, 0 }
};
const int asm_nglues = 3;
