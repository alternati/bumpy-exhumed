/* glue.c: the glue table (the runtime's x86/asmrt.c, asm_glues): every place where translated
   code, or the C through bumpy_c_call, reaches a routine that is hand-written C (M7,
   readable C). One entry per entry point of a module taken out
   of src/port/asm2c_spec.py's MODULES. */
#include <stdint.h>
#include "x86/asmrt.h"

uint32_t hugeptr_add(void), hugeptr_sub(void), hugeptr_norm(void);   /* sys/hugeptr.c */

#define HUGEPTR_SEG 0x0CDA
const struct asm_glue asm_glues[] = {
    { HUGEPTR_SEG, 0x0000, hugeptr_add,  "_farptr_add_far" },
    { HUGEPTR_SEG, 0x0045, hugeptr_sub,  "_farptr_sub_far" },
    { HUGEPTR_SEG, 0x0089, hugeptr_norm, "_farptr_norm_far" },
    { 0, 0, 0, 0 }
};
const int asm_nglues = (int)(sizeof asm_glues / sizeof asm_glues[0]) - 1;
