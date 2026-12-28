#include <stdio.h>
#include <stdlib.h>
/* gfxentry.c: the game's C calls into GFXSTUBS.ASM's and FARSTUBS.ASM's near wrappers (docs/PORT.md,
   M4). The wrappers are translated by asm2c (x86/gfxstubs.c, x86/farstubs.c) with the far
   routines they call, so each call here does what the C's call did: the arguments on the emulated
   stack, right to left (a far pointer as its segment, then its offset), a near call into segment
   0, and the caller's pop. One implementation: the translation; this file only crosses over. */
#include "x86/asmrt.h"

static void w(uint16_t v) { push16(v); }
static void p(const void *q) { uint16_t s, o; bumpy_far(q, &s, &o); push16(s); push16(o); }
static void call(uint16_t off, int words) { bumpy_c_call(off); SP = (uint16_t)(SP + 2 * words); }

/* GFXSTUBS.ASM */
void rect_fill(void *r) { p(r); call(0x7B4A, 2); }
void unpack_chunks(void *buf, int32_t n, int32_t cap)
{
    w((uint16_t)(cap >> 16)); w((uint16_t)cap); w((uint16_t)(n >> 16)); w((uint16_t)n); p(buf);
    call(0x7B5A, 6);
}
void palette_store(void *q, int n) { w((uint16_t)n); p(q); call(0x7B93, 3); }
void gfx_mode_set(void) { call(0x7BA7, 0); }
void palette_table_set(char *t) { p(t); call(0x7BAD, 2); }
void screen_pages_init(char n) { w((uint16_t)(int16_t)n); call(0x7BBD, 1); }
void palette_apply(int n) { w((uint16_t)n); call(0x7BCA, 1); }
void video_menu(void) { call(0x7BD7, 0); }
void page_flip(int n) { w((uint16_t)n); call(0x7BDD, 1); }

/* FARSTUBS.ASM */
void sound_menu(void) { call(0x97A4, 0); }
void text_colors_set(int a, int b) { w((uint16_t)b); w((uint16_t)a); call(0x97C5, 2); }
void font_set(void *f) { p(f); call(0x97D5, 2); }
void text_reset(void) { call(0x97F1, 0); }
void text_print(char *s) { p(s); call(0x9804, 2); }
void text_page_set(int n) { w((uint16_t)n); call(0x9814, 1); }
void text_window_set(int a, int b, int c, int d) { w((uint16_t)d); w((uint16_t)c); w((uint16_t)b); w((uint16_t)a); call(0x9821, 4); }
void text_goto(int x, int y) { w((uint16_t)y); w((uint16_t)x); call(0x9837, 2); }
void timer_frame(void);   /* sys/timer.c: the ticks of one frame (M5) */
void vsync_wait(void) { timer_frame(); call(0x9864, 0); }

/* BLITSTUB.ASM (0000:93B8): the page blits and SPRITES's entries */
void blit_page_to_mem(void *d) { p(d); call(0x93B8, 2); }
void blit_page_to_page(void *d) { p(d); call(0x93C8, 2); }
void sprite_bank_fixup(void *b) { p(b); call(0x93D8, 2); }
void blit_desc_draw(void *d) { p(d); call(0x93E2, 2); }
void rect_show(int a, int b, int c, int d) { w((uint16_t)d); w((uint16_t)c); w((uint16_t)b); w((uint16_t)a); call(0x93F2, 4); }
void sprite_list_draw(void *l) { p(l); call(0x93FC, 2); }
void clip_rect_set(int a, int b, int c, int d) { w((uint16_t)d); w((uint16_t)c); w((uint16_t)b); w((uint16_t)a); call(0x9406, 4); }
void draw_page_set(int n) { w((uint16_t)n); call(0x9410, 1); }
void sprite_list_prep(void *l) { p(l); call(0x941A, 2); }
void flip_table_init(void) { call(0x9424, 0); }
void sprite_draw(void *s)
{
    static int dbg = -1;
    if (dbg < 0) dbg = getenv("BUMPY_SPRDBG") != NULL;
    if (dbg) { int i; fprintf(stderr, "bumpy: sprite_draw"); for (i = 0; i < 44; i++) fprintf(stderr, " %02X", ((unsigned char *)s)[i]); fprintf(stderr, "\n"); }
    p(s); call(0x942A, 2);
    if (dbg) { int i; fprintf(stderr, "bumpy:        after"); for (i = 0; i < 44; i++) fprintf(stderr, " %02X", ((unsigned char *)s)[i]); fprintf(stderr, "\n"); }
}

/* The two blit wrappers at the head of MUSIC.ASM (0000:80AC, 80BC), a module not translated until
   M5: done here as the wrappers do it, DX:AX = the request, a far call of the blitter's entry
   (GFXBLTMM +283h, GFXBLTMP +2D7h of segment 0AB9h). */
static void far_req(const void *req, uint16_t off)
{
    uint16_t s, o;
    bumpy_far(req, &s, &o);
    SET_DS((uint16_t)(PORT_DGROUP_PARA + PORT_LOAD_SEG));
    DX = s; AX = o;
    asm_run_far(0x0AB9, off);
}
void blit_mem_to_mem(void *req) { far_req(req, 0x07F0 + 0x283); }
void blit_mem_to_page(void *req) { far_req(req, 0x0AA0 + 0x2D7); }
