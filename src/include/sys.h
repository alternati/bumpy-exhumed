/* sys.h: declarations. */
#ifndef SYS_H
#define SYS_H

struct s_obj;

/* A7B4A.ASM */
void page_flip(int);
void palette_apply(int);
void palette_store(void *, int);
void palette_table_set(char *);
void rect_fill(struct s_obj *);
void screen_pages_init(char);
void timer_chan_stop(int);
void unpack_chunks(void *, long, long);

/* A97A4.ASM */
void text_colors_set(int, int);
void text_page_set(int);
void text_window_set(int, int, int, int);
void vsync_wait(void);

/* S102C.ASM */
extern int g_689C;

#endif
