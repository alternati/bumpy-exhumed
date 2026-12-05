/* blit.h: the blitter and bit-plane routines (seg 0AB9h, S0CEC) and their C wrappers
   (A93B8). */
#ifndef BLIT_H
#define BLIT_H

/* S0AB9B.ASM */
extern int video_mode;

/* A93B8.ASM */
void blit_page_to_mem(void *);
void blit_page_to_page(void *);
void clip_rect_set(int, int, int, int);
void draw_page_set(int);
void flip_table_init(void);
void snd_noise_sweep(int, int, int, int, int, int);
void snd_silence(void);
void snd_tone_sweep(int, int, int, int, int, int, int, int);
void sprite_bank_fixup(void *);
void sprite_draw(void *);

#endif
