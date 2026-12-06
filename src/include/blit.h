/* blit.h: the blitter and bit-plane routines (seg 0AB9h, SPRITES) and their C wrappers
   (SPEAKER). */
#ifndef BLIT_H
#define BLIT_H

/* GFXMODE.ASM */
extern int video_mode;

/* SPEAKER.ASM */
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
