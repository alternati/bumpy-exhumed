/* start.h: start-up, the title, the level files (T0203). */
#ifndef START_H
#define START_H

struct s_32C;
struct s_A0D8;
struct s_obj;

/* T0203.C: (was asmsyms */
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
int sub_10698(void);
void sub_10A90(unsigned char a, int b, int c, int d);
extern struct s_obj *g_0574;
extern unsigned g_0578[16];

#endif
