/* anim.h: board animations and sound effects (T5C87), and the data tables (DATA25AE,
   DATA37BE, DATA4C40). */
#ifndef ANIM_H
#define ANIM_H

struct s_anim;
struct s_animslot;
struct s_path;

/* T5C87.C: (was asmsyms */
void sub_16611(void);
void sub_167E2(void);
void sub_16813(void);
void sub_1686A(unsigned char *p);
void sub_168FE(void);
void sub_1693A(void);
void sub_169AA(unsigned char a);
void sub_16A89(unsigned char a);
void sub_16BF4(unsigned char i);
void sub_16C14(void);
void sub_16D26(void);
void sub_16E11(unsigned char a);
void sub_16E30(unsigned char a);
void sub_1695E(unsigned char a);
void sub_16987(unsigned char a);
void sub_16BB5(unsigned char i);
void sub_16D94(unsigned char a);
extern struct s_path *monpaths[10];
extern char * g_135C[8];
void sub_15FDB(unsigned char a, unsigned char b, int c, unsigned char d);
unsigned char sub_15C87(unsigned char row, unsigned char col);
void sub_1629C(void);
void sub_1603D(unsigned long n, unsigned char digits, int x, int y);
void sub_16130(void);
extern int g_1394[30];
extern int g_140C[12];
extern int g_1B70[22];
extern struct s_path * ballpaths[5];
void sub_16C95(void);
void sub_163BE(void);
void sub_16BD4(unsigned char i);
void sub_165FB(void);
void sub_16183(void);
extern int g_1460[12];
extern int g_14EA[33];
extern int g_1664[37];
extern int g_1CA4[11];
extern int g_1CBA[11];
void sub_16D6A(unsigned char *p);
void sub_1654E(void);
void sub_17111(void);
void sub_16305(void);
void sub_16326(void);
void sub_1640C(void);
void sub_1645D(void);
void sub_164C1(void);
void sub_164E2(void);
void sub_164FF(void);
void sub_1651C(void);
void sub_16535(void);
void sub_16587(void);
void sub_165D2(void);
void sub_165E5(void);
void sub_16627(void);
void sub_16648(void);
void sub_16699(void);
void sub_166D8(void);
void sub_16717(void);
void sub_1673A(void);
void sub_16748(void);
void sub_16789(void);
void sub_167CA(void);
void sub_167FB(void);
void sub_16832(void);
void sub_1684B(void);
void sub_16890(void);
void sub_168BB(void);
void sub_168E6(void);
void sub_16922(void);
void sub_16DB1(void);
void sub_16DCA(void);
extern int monsprbase[17];  /* DS:2548, defined in T5C87 */

/* DATA25AE.C */
extern unsigned char g_25AE[48];
extern unsigned char g_25DE[48];
extern unsigned char g_260E[48];
extern unsigned char g_263E[48];
extern unsigned char g_266E[48];
extern unsigned char g_269E[48];
extern unsigned char g_26CE[48];
extern unsigned char g_26FE[48];
extern unsigned char g_272E[32];
extern unsigned char g_274E[32];
extern unsigned char g_276E[32];
extern unsigned char g_278E[32];
extern unsigned char g_2810;
extern struct s_anim *tileanims[97];
extern struct s_anim *wallanims[25];

/* DATA37BE.C: (was game */
/* DATA37BE.C */
extern unsigned char g_3C7A[48];
extern unsigned char g_3CAA[48];
extern unsigned char g_3CDA[48];
extern unsigned char g_3D0A[48];
extern unsigned char g_3D3A[48];
extern int *animframes[199];
extern unsigned char g_4086[32];
extern int *g_40A6[108];
extern unsigned char g_4256[32];
extern unsigned char g_4276[32];
extern unsigned char g_4296[32];
extern unsigned char g_42D6[32];
extern unsigned char g_42F6[32];
extern unsigned char g_4316[32];
extern unsigned char g_4336[32];
extern unsigned char g_4356[32];
extern unsigned char g_4376[32];
extern unsigned char g_4396[42];
extern void (*g_43C0[64][17])(void);
extern unsigned char g_42B6[32];

/* DATA4C40.ASM */
/* DATA4C40.ASM */
extern unsigned char g_4C40;
extern unsigned char g_4C4C;
extern unsigned char g_4C58;
extern struct s_animslot *g_4C70[];
extern unsigned char g_4C80;
extern unsigned char g_4C8C;
extern unsigned char g_4C98;
extern unsigned char g_4CA4;
extern unsigned char *g_4CBC[];
extern char g_4CD0[];

#endif
