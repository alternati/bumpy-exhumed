/* sys.h: declarations. */
#ifndef SYS_H
#define SYS_H

struct s_obj;

/* SNDMENU.ASM */
extern uint16 sound_dev;

/* FARSTUBS.ASM */
void font_set(void *);
void sound_menu(void);
void text_colors_set(int, int);
void text_goto(int, int);
void text_page_set(int);
void text_print(char *);
void text_reset(void);
void text_window_set(int, int, int, int);
void vsync_wait(void);

/* GFXSTUBS.ASM */
void gfx_mode_set(void);
void page_flip(int);
void palette_apply(int);
void palette_store(void *, int);
void palette_table_set(char *);
void rect_fill(struct s_obj *);
void screen_pages_init(char);
void unpack_chunks(void *, int32, int32);
void video_menu(void);

/* PTRSTUBS.ASM */
void rnd_seed(int);
int rnd_word(void);

/* TIMER.ASM */
extern int tick_channels[24];
void timer_chan_stop(int);
void timer_install(void);
void timer_remove(void);

#endif
