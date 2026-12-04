/* blit.h: the blitter and bit-plane routines (seg 0AB9h, S0CEC) and their C wrappers
   (A93B8). */
#ifndef BLIT_H
#define BLIT_H

/* S0AB9B.ASM */
/* S0AB9B.ASM */
extern int g_541D;

/* A93B8.ASM */
/* A93B8.ASM */
void sub_193C8(void *);
void sub_1942A(void *);
void sub_1946E(void);
void sub_19488(int, int, int, int, int, int, int, int);
void sub_19502(int, int, int, int, int, int);

#endif
