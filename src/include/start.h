/* start.h: start-up, the title, the level files (T0203). */
#ifndef START_H
#define START_H

struct s_32C;
struct s_A0D8;
struct s_obj;

/* T0203.C */
extern struct s_32C *curlvl10;
extern struct s_32C *boardsr0;
extern void *decbuf60;
extern struct s_A0D8 *bumtab80;
extern void *fleche0;
extern void *pave0;
extern int lvlno80;
extern char unused10[0x154];
extern char gapk0[0x2A];
extern char gapk1[0xD2];
extern struct s_A0D8 *cur_bum;
extern void *bumbufv0;
int disk_err_retry(void);
void bgcell_draw(unsigned char a, int b, int c, int d);
extern struct s_obj *g_0574;
extern unsigned g_0578[16];
void flip_table_init(void), clip_rect_set(int, int, int, int), draw_page_set(int);
/* Disk-check callback for disk_err_install: always ready. */
void disk_swap_prompt(void);
void pal_set(unsigned *pal);
void text_at(char *s, int x, int y);
/* Copy the level's palette words into g_0578, swapping their bytes. */
void pal_from_level(void);
/* Allocate the game buffers; returns 0xFF if any allocation fails. */
unsigned char buffers_alloc(void);
void frames_wait(unsigned char n);
void pal_level_apply(void);
void blit_page_to_mem(void *), blit_mem_to_page(void *);
void text_at_cell(char *s, unsigned char x, unsigned char y);
void num_text_draw(unsigned long n, unsigned char digits, int x, int y);
void bgcell_clear(int x, int y, int d);

#endif
