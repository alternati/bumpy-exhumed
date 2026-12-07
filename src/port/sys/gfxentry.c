/* gfxentry.c: replaces GFXSTUBS.ASM's and FARSTUBS.ASM's near wrappers for the graphics modules
   (docs/PORT.md, M4): each loads the registers as its wrapper did and runs the translated
   far routine (src/port/x86, tools/asm2c.py) at its offset in segment 0AB9h or 0C28h. A pointer
   argument goes over as the segment:offset the assembly takes (bumpy_far). */
#include "x86/asmrt.h"

#define GFX 0x0AB9
#define UPK 0x0C28

static void far_args(const void *p, uint16_t *seg, uint16_t *off) { bumpy_far(p, seg, off); }

void rect_fill(void *r) { uint16_t s, o; far_args(r, &s, &o); DX = s; AX = o; asm_run_far(GFX, 0x0179); }
void palette_store(void *p, int n) { uint16_t s, o; far_args(p, &s, &o); DX = s; AX = o; BX = (uint16_t)n; asm_run_far(GFX, 0x01E1); }
void gfx_mode_set(void) { asm_run_far(GFX, 0x01FF); }
void palette_table_set(char *t) { uint16_t s, o; far_args(t, &s, &o); DX = s; AX = o; asm_run_far(GFX, 0x021B); }
void screen_pages_init(char n) { CL = (uint8_t)n; asm_run_far(GFX, 0x0232); }
void palette_apply(int n) { BX = (uint16_t)n; asm_run_far(GFX, 0x02B1); }
void page_flip(int n) { BX = (uint16_t)n; asm_run_far(GFX, 0x0351); }
void video_menu(void) { asm_run_far(GFX, 0x02CE); }
