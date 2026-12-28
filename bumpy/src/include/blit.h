/* blit.h: the blitter and bit-plane routines (seg 0AB9h, SPRITES) and their C wrappers
   (BLITSTUB). */
#ifndef BLIT_H
#define BLIT_H

/* GFXMODE.ASM */
extern int16 video_mode;

/* BLITSTUB.ASM */
void blit_page_to_mem(void *);
void blit_page_to_page(void *);
void clip_rect_set(int, int, int, int);
void draw_page_set(int);
void flip_table_init(void);
void sprite_bank_fixup(void *);
void sprite_draw(void *);

#endif
