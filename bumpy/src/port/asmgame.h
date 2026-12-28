/* asmgame.h: BUMPY's bindings for Exhume's runtime/port/x86/asmrt.h (docs/PORT.md, M4).
   The code blocks of the translated modules (their segments' bytes from the user's EXE, so the
   code-segment data and the patched opcodes are where the code reads them), and DGROUP as a
   window (x86/dgwin.c): the assembly reaches near data at DS: offsets, which go to the game's C
   objects at those offsets (x86/dgmap.c, from the exact link's map) or to the rest of DGROUP. */
#ifndef ASMGAME_H
#define ASMGAME_H
#include <stdint.h>

extern uint8_t CODE_TEXT[0x10000];      /* segment 0: the C's _TEXT, with JOYKEY's code-segment data */
extern uint8_t SEG0[0x10000];           /* Linear segment 0, the interrupt vectors (x86/dgwin.c) */
extern uint8_t CODE_GFX[0x10000];       /* segment 0AB9h: GFXRECT, GFXMODE, the blitters, GFXTEXT */
extern uint8_t CODE_UNPACK[0x10000];    /* segment 0C28h: UNPACK */
extern uint8_t CODE_SPRITES[0x10000];   /* segment 0CECh: SPRITES */
uint8_t *bumpy_code_base(uint16_t seg);
#define ASM_CODE_BASE(seg) bumpy_code_base(seg)
#define ASM_DGROUP_WINDOW 1
#define ASM_TRACE_ENV "BUMPY_ASMTRACE"

/* x86/dgwin.c */
int bumpy_asm_init(const char *exe);    /* the code blocks and DGROUP's bytes from the EXE */
void bumpy_c_call(uint16_t off);        /* a near call into segment 0 with DS = DGROUP */
void bumpy_far(const void *p, uint16_t *seg, uint16_t *off);   /* a host pointer as seg:off */

#endif
