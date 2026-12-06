/* start.h: start-up, the title, the level files (STARTUP). */
#ifndef START_H
#define START_H

struct s_decor;
struct s_level;
struct s_obj;

/* STARTUP.C: STARTUP */
extern struct s_decor *curlvl10;
extern struct s_decor *boardsr0;
extern void *decbuf60;
extern struct s_level *bumtab80;
extern void *far_arrow_spr_buf;
extern void *ptr_tiles;
extern int the_stage;
extern char unused10[0x154];
extern char g_blt_a_desc[0x2A];
extern char g_blt_b_desc[0xD2];
extern struct s_level *cur_bum;
extern void *bumbufv0;
int disk_err_retry(void);
void bgcell_draw(unsigned char tile, int x, int y, int page);
extern struct s_obj *blt_work;
extern unsigned game_pal[16];
void disk_swap_prompt(void);
void pal_set(unsigned *pal);
void text_at(char *s, int x, int y);
void pal_from_level(void);
unsigned char buffers_alloc(void);
void frames_wait(unsigned char n);
void pal_level_apply(void);
void text_at_cell(char *s, unsigned char x, unsigned char y);
void num_text_draw(unsigned long n, unsigned char digits, int x, int y);
void bgcell_clear(int x, int y, int page);
void buffers_free(void);
void font_arrow_load(void);
void game_loop(void);
void game_startup(void);

#endif
