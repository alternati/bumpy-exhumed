/* target: T0BF9 */
/* opts: -mc -G -O -N -Z */
#include "bumpy.h"
#include "anim.h"
#include "blit.h"
#include "disk.h"
#include "dosmem.h"
#include "game.h"
#include "input.h"
#include "music.h"
#include "start.h"
#include "sys.h"
/* (was asmsyms.h) */
/* asmsyms.h: declarations. */

struct s_obj;

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_32C;
struct s_A0D8;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_xyz;

/* T0203.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt g_00F4[96];
extern struct s_pt cellxy[96];
extern struct s_pt g_03F4[96];
extern struct s_obj blitdesc;

/* T0BF9.C */
void sub_12A78(void);
void sub_12776(void);
void sub_11473(void);
void sub_14E7F(void);
void sub_10F7A(void);
void sub_13E74(void);
void sub_1207D(void);
void sub_11F7F(void);
void sub_1467D(void);
void sub_1457A(void);
void sub_12470(void);
extern unsigned char k2;  /* DS:855C, name chosen */
extern unsigned char k6;  /* DS:855D, name chosen */
extern unsigned char kb;  /* DS:855E, name chosen */
extern int cntn0;  /* DS:A0CA, name chosen */
extern int cntn1;  /* DS:A0CC, name chosen */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (sub_12810) */
extern struct s_hs g_08F0[7];
extern struct fileent gamefiles[19];

/* T5C87.C */
void sub_16372(void);
void sub_1647E(void);

/* DATA25AE.C */
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (g_689C == 4): a drum note (sub_16E30) */
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char wasel_01[32];
extern unsigned char wasel_02[32];
extern unsigned char wasel_08[32];
extern unsigned char wasel_09[32];
extern unsigned char wasel_27[32];
extern unsigned char wasel_28[32];
extern unsigned char wasel_34[32];
extern unsigned char wasel_35[32];
extern unsigned char tilemove[48];
extern unsigned char tilemove_l[48];
extern unsigned char tilemove_r[48];
extern unsigned char ceilpath[48];
extern unsigned char g_377E[64];

void sub_105E7(unsigned char);

void sub_180BC(void *);

#define OBJ(p) ((struct s_obj *)(p))
void sub_108D1(unsigned *);
void sub_107F0(char *, int, int);
void sub_1063B(void);
void sub_10604(void);

void sub_10816(unsigned long, unsigned char, int, int);
void sub_19410(int);
void sub_193D8(void *);
void sub_10B88(int, int, int);

void sub_193B8(void *);

void sub_16DE3(void);
/* _BSS, DS:791A-A1B3, in address order (names chosen with bssnames.py). */
unsigned char x90;                      /* DS:791A, name chosen */
char skipb0[1];                         /* DS:791B, name chosen */
int pos0;                               /* DS:791C, name chosen */
int pos1;                               /* DS:791E, name chosen */
unsigned char monodds;                      /* DS:7920: the monster keeps its direction while the frame's random byte >= this (s_A0D8.monturn); key fitted with bssorder.py --fit */
unsigned char md1;                      /* DS:7921, name chosen */
unsigned char md2;                      /* DS:7922, name chosen */
unsigned char md3;                      /* DS:7923, name chosen */
unsigned char md4;                      /* DS:7924, name chosen */
char pd0[1];                            /* DS:7925, name chosen */
void *iobuf;                             /* DS:7926, name chosen */
unsigned char fl0;                      /* DS:792A, name chosen */
char fill40[1];                         /* DS:792B, name chosen */
unsigned char fl1;                      /* DS:792C, name chosen */
char pdc0[1];                           /* DS:792D, name chosen */
unsigned char blk0[44];                 /* DS:792E, name chosen */
unsigned char blk1[44];                 /* DS:795A, name chosen */
unsigned char blk2[44];                 /* DS:7986, name chosen */
unsigned char world_id;                     /* DS:79B2, name chosen */
unsigned char st0;                      /* DS:79B3: a random byte (sub_193B1), drawn every frame; keys 192-211 keep its place, no readable name found (bssorder.py --fit) */
unsigned char st1;                      /* DS:79B4, name chosen */
unsigned char st2;                      /* DS:79B5, name chosen */
unsigned char st3;                      /* DS:79B6, name chosen */
unsigned char st4;                      /* DS:79B7, name chosen */
unsigned char st5;                      /* DS:79B8, name chosen */
unsigned char st6;                      /* DS:79B9, name chosen */
int mon_xpos;                                 /* DS:79BA: the monster's x on screen (cell x + 7, then its path steps); fitted with bssorder.py --fit */
int mon_ypos;                                 /* DS:79BC: the monster's y (cell y + 7); fitted with bssorder.py --fit */
unsigned char table70[3][0x180];        /* DS:79BE, name chosen */
unsigned char table71[4][256];          /* DS:7E3E, name chosen */
char xx0[4];                            /* DS:823E, name chosen */
unsigned char k1;                       /* DS:8242, name chosen */
unsigned char phase;                       /* DS:8243: flips every frame; the monster moves on every other frame (likely); fitted with bssorder.py --fit */
unsigned char cmd;                   /* DS:8244: the player's input bits (sub_175A2) (likely); fitted with bssorder.py --fit */
char pad0[1];                           /* DS:8245, name chosen */
unsigned char *ref0;                    /* DS:8246, name chosen */
int w1;                                 /* DS:824A, name chosen */
unsigned char x1;                       /* DS:824C, name chosen */
unsigned char x5;                       /* DS:824D, name chosen */
unsigned char taba0[768];               /* DS:824E, name chosen */
unsigned char choiceno;                     /* DS:854E, name chosen */
unsigned char sel1;                     /* DS:854F, name chosen */
unsigned char sel2;                     /* DS:8550, name chosen */
unsigned char sel3;                     /* DS:8551, name chosen */
unsigned char sel4;                     /* DS:8552, name chosen */
char gapz[1];                           /* DS:8553, name chosen */
int *link0;                             /* DS:8554, name chosen */
int d2;                                 /* DS:8558, name chosen */
int d6;                                 /* DS:855A, name chosen */
unsigned char k2;                       /* DS:855C, name chosen */
unsigned char k6;                       /* DS:855D, name chosen */
unsigned char kb;                       /* DS:855E, name chosen */
char gapt0[1];                          /* DS:855F, name chosen */
int monster_spr_idx;                              /* DS:8560, name chosen */
unsigned char bf0;                      /* DS:8562: the monster's current path script (s_A0D8.path to start); keys 591-594 only, no readable name fits (bssorder.py --fit) */
unsigned char bf1;                      /* DS:8563, name chosen */
unsigned char bf2;                      /* DS:8564, name chosen */
unsigned char bf3;                      /* DS:8565, name chosen */
unsigned char bf4;                      /* DS:8566, name chosen */
char rest0[5];                          /* DS:8567, name chosen */
unsigned char bf5;                      /* DS:856C, name chosen */
unsigned char balldead;                     /* DS:856D, name chosen */
unsigned char bfb0;                     /* DS:856E, name chosen */
unsigned char bfb1;                     /* DS:856F, name chosen */
unsigned char bfb2;                     /* DS:8570, name chosen */
unsigned char monster_cell_ix;                     /* DS:8571: the monster's cell (0xFF: none; s_A0D8.moncell - 1); key 626 exactly; name fitted with bssorder.py --check */
unsigned char exitsquare;                     /* DS:8572, name chosen */
char gapz0[1];                          /* DS:8573, name chosen */
struct s_hs *recptr;                     /* DS:8574, name chosen */
unsigned char dn0;                      /* DS:8578, name chosen */
unsigned char dn1;                      /* DS:8579, name chosen */
int t2;                                 /* DS:857A, name chosen */
int t6;                                 /* DS:857C, name chosen */
unsigned char *linku0;                  /* DS:857E, name chosen */
unsigned char tablel0[768];             /* DS:8582, name chosen */
int tb;                                 /* DS:8882, name chosen */
struct s_xyz *linku1;                   /* DS:8884: sprite view of blk0: text glyphs (0x175 + char) and single sprites; the name is held by Turbo C's _BSS order: it must keep key 660 exactly (a tie of six) and no readable name has it (bssorder.py --fit) */
unsigned char tablel1[768];             /* DS:8888, name chosen */
unsigned char tablel2[768];             /* DS:8B88, name chosen */
int tf;                                 /* DS:8E88, name chosen */
unsigned char dn2;                      /* DS:8E8A, name chosen */
unsigned char dn3;                      /* DS:8E8B, name chosen */
unsigned char dn4;                      /* DS:8E8C, name chosen */
unsigned char tablel3[1024];            /* DS:8E8D, name chosen */
unsigned char gameend;                      /* DS:928D, name chosen */
int v2;                                 /* DS:928E, name chosen */
int v6;                                 /* DS:9290, name chosen */
int vb;                                 /* DS:9292, name chosen */
unsigned char area0[1024];              /* DS:9294, name chosen */
unsigned char area1[1280];              /* DS:9694, name chosen */
int w2;                                 /* DS:9B94, name chosen */
struct s_pal *gvi0;                     /* DS:9B96, name chosen */
int w6;                                 /* DS:9B9A, name chosen */
int wb;                                 /* DS:9B9C, name chosen */
struct s_xyz *pathspr;                   /* DS:9B9E: sprite view of blk1: the monster, moved by the path scripts (s_path); key 692, name fitted with bssorder.py --fit */
int cntc0;                              /* DS:9BA2, name chosen */
int cntc1;                              /* DS:9BA4, name chosen */
unsigned char *pbuf0;                   /* DS:9BA6, name chosen */
unsigned char *pbuf1;                   /* DS:9BAA, name chosen */
unsigned char bflip;                     /* DS:9BAE: the ball path's flip (negates dx); fitted with bssorder.py --fit */
unsigned char arr0[384];                /* DS:9BAF, name chosen */
unsigned char mflip;                     /* DS:9D2F: the monster path's flip (negates dx); fitted with bssorder.py --fit */
unsigned char gvr0;                     /* DS:9D30, name chosen */
char pd10[1];                           /* DS:9D31, name chosen */
int cnt0;                               /* DS:9D32, name chosen */
int cnt1;                               /* DS:9D34, name chosen */
int cnt2;                               /* DS:9D36, name chosen */
int cnt3;                               /* DS:9D38, name chosen */
unsigned char tablez0[384];             /* DS:9D3A, name chosen */
unsigned char tablez1[256];             /* DS:9EBA, name chosen */
unsigned char tablez2[256];             /* DS:9FBA, name chosen */
int *pp30;                              /* DS:A0BA, name chosen */
unsigned char *pp31;                    /* DS:A0BE, name chosen */
unsigned char *pp32;                    /* DS:A0C2, name chosen */
void *gvu0;                             /* DS:A0C6, name chosen */
int cntn0;                              /* DS:A0CA, name chosen */
int cntn1;                              /* DS:A0CC, name chosen */
unsigned char dying_cnt;                     /* DS:A0CE: 1 when the ball dies, +1 per run of death script 0x2E; at 3 a life is lost (likely); fitted with bssorder.py --fit */
unsigned char num_items;                     /* DS:A0CF, name chosen */
struct s_xyz *hud_icons;                     /* DS:A0D0: sprite view of blk2: a row of x90 icons at the top; key 792, name fitted with bssorder.py --fit */
long lvv0;                              /* DS:A0D4, name chosen */
struct s_A0D8 *pp60;                    /* DS:A0D8, name chosen */
unsigned char bfx0;                     /* DS:A0DC, name chosen */
char pd70[1];                           /* DS:A0DD, name chosen */
int h3;                                 /* DS:A0DE: the monster's first sprite (monsprbase[monkind - 1]); keys 808-809 only, no readable name fits (bssorder.py --fit) */
unsigned char bfy0;                     /* DS:A0E0, name chosen */
unsigned char bfy1;                     /* DS:A0E1, name chosen */
unsigned char bfy2;                     /* DS:A0E2, name chosen */
char pd80[1];                           /* DS:A0E3, name chosen */
unsigned char arrr0[194];               /* DS:A0E4, name chosen */
unsigned char bfz0;                     /* DS:A1A6, name chosen */
unsigned char bfz1;                     /* DS:A1A7, name chosen */
unsigned char bfz2;                     /* DS:A1A8, name chosen */
unsigned char bfz3;                     /* DS:A1A9, name chosen */
unsigned char monster_caught_flag;                     /* DS:A1AA, name chosen */
char pd90[1];                           /* DS:A1AB, name chosen */
int *ball_path;                             /* DS:A1AC: the ball's movement script, 3 bytes a step; fitted with bssorder.py --fit */
unsigned char k3;                       /* DS:A1B0, name chosen */
unsigned char k7;                       /* DS:A1B1, name chosen */
unsigned char right_shut;                       /* DS:A1B2, name chosen */
char hole0[1];                          /* DS:A1B3, name chosen */

/* _DATA, DS:063A-1359, in address order. */
unsigned char g_063A[16] = {
    0x00, 0x00, 0x00, 0x04, 0x06, 0x0C, 0x0C, 0x0B, 0x09, 0x04, 0x06, 0x0C,
    0x0E, 0x0E, 0x0F, 0x0F
};
unsigned char g_064A[16] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x0A, 0x04, 0x06, 0x06,
    0x0C, 0x0E, 0x0F, 0x0F
};
unsigned char g_065A[140] = {
    0x00, 0x00, 0x01, 0x09, 0x0B, 0x05, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x09,
    0x0B, 0x05, 0x07, 0x00, 0x00, 0x00, 0x06, 0x0E, 0x07, 0x08, 0x04, 0x06,
    0x0B, 0x02, 0x0A, 0x01, 0x09, 0x07, 0x0B, 0x00, 0x00, 0x00, 0x04, 0x0B,
    0x07, 0x08, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x01, 0x09, 0x07, 0x07, 0x00,
    0x00, 0x00, 0x06, 0x0E, 0x0B, 0x01, 0x0C, 0x06, 0x0C, 0x02, 0x0A, 0x09,
    0x0B, 0x09, 0x07, 0x00, 0x00, 0x08, 0x04, 0x07, 0x09, 0x01, 0x04, 0x06,
    0x0C, 0x02, 0x0A, 0x01, 0x09, 0x09, 0x07, 0x00, 0x00, 0x01, 0x09, 0x08,
    0x07, 0x09, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x09, 0x0B, 0x0B, 0x07, 0x00,
    0x00, 0x08, 0x09, 0x07, 0x01, 0x09, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x08,
    0x01, 0x0B, 0x07, 0x00, 0x00, 0x04, 0x06, 0x0C, 0x0C, 0x01, 0x04, 0x06,
    0x0C, 0x02, 0x0A, 0x09, 0x09, 0x09, 0x07, 0x00, 0x00, 0x07, 0x09, 0x09,
    0x0D, 0x00, 0x04, 0x06, 0x09, 0x02, 0x0A, 0x07
};
unsigned char *g_06E6[10] = {
    (unsigned char *)0x00070509L,
    g_065A + 0x00,
    g_065A + 0x10,
    g_065A + 0x20,
    g_065A + 0x30,
    g_065A + 0x40,
    g_065A + 0x50,
    g_065A + 0x60,
    g_065A + 0x70,
    g_065A + 0x80
};
unsigned char g_070E[16] = {
    0x00, 0x01, 0x09, 0x0E, 0x0A, 0x05, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x09,
    0x0B, 0x05, 0x07, 0x00
};
unsigned char g_071E[16] = {
    0x00, 0x01, 0x08, 0x08, 0x07, 0x0B, 0x0B, 0x09, 0x01, 0x09, 0x04, 0x04,
    0x06, 0x0C, 0x0C, 0x01
};
unsigned char g_072E[16] = {
    0x00, 0x00, 0x00, 0x04, 0x06, 0x0C, 0x0C, 0x0B, 0x09, 0x04, 0x06, 0x0C,
    0x0E, 0x0E, 0x0F, 0x0F
};
int g_073E[16] = {
    0x0000, 0x0200, 0x0300, 0x5007, 0x4200, 0x0203, 0x0004, 0x2005,
    0x3006, 0x2100, 0x3200, 0x2700, 0x3702, 0x1304, 0x4304, 0x0100
};
unsigned char *g_075E[3] = { tablel2, taba0, tablel0 };
struct s_tilefx tilefx[48] = {
    { 3, 0 }, { 6, 64 }, { 6, 65 }, { 6, 66 }, { 0, 0 }, { 43, 67 }, { 43, 68 }, { 6, 69 },
    { 6, 70 }, { 6, 71 }, { 6, 72 }, { 7, 0 }, { 6, 73 }, { 6, 74 }, { 10, 36 }, { 6, 39 },
    { 3, 51 }, { 6, 76 }, { 44, 0 }, { 6, 77 }, { 43, 87 }, { 43, 88 }, { 6, 78 }, { 6, 79 },
    { 6, 80 }, { 3, 63 }, { 6, 81 }, { 6, 82 }, { 6, 83 }, { 6, 84 }, { 44, 85 }, { 6, 86 },
    { 6, 0 }, { 6, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }
};
void (*g_07CA[65])(void) = {
    sub_128F9, sub_128F9, sub_128F9, sub_123B6, sub_128F9,
    sub_12423, sub_128F9, sub_128F9, sub_128F9, sub_128F9,
    sub_12470, sub_1248E, sub_124D7, sub_1250A, sub_125AD,
    sub_123B6, sub_122B0, sub_128F9, sub_128F9, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_128F9, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_14344, sub_14437,
    sub_14437, sub_14437, sub_14437, sub_11E5E, sub_11E90,
    sub_11EC2, sub_11F3E, sub_12138, sub_121E7, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_128F9, sub_122B0,
    sub_122C1, sub_122D2, sub_12810, sub_11E3D, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_128F9, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_128F9, sub_128F9,
    sub_128F9, sub_128F9, sub_128F9, sub_128F9, 0
};
int g_084C = 0x0000;
int g_084E = 0x0000;
int g_0850 = 0x0000;
int g_0852 = 0x0000;
int g_0854 = 0x0000;
int g_0856 = 0x0000;
int g_0858 = 0x0000;
int g_085A = 0x0000;
void (*g_085C[10])(void) = { sub_17111, sub_15025, sub_1503F, sub_15059, sub_1506F, sub_17111, sub_17111, sub_17111, sub_17111, sub_17111 };
void (*g_0870[11])(void) = { sub_17111, sub_14DBF, sub_14E44, sub_14EC9, sub_14F4E, sub_14DBF, sub_14DBF, sub_14DBF, sub_14DBF, sub_14DBF, sub_17111 };
unsigned char g_0886[50] = {
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00
};
struct s_obj *blt_savel3 = (struct s_obj *)(unused10 + 0x4);
struct s_obj *blt_rest71 = (struct s_obj *)(unused10 + 0x2E);
struct s_obj *blt_rest70 = (struct s_obj *)(unused10 + 0x58);
struct s_obj *blt_restl3 = (struct s_obj *)(unused10 + 0x82);
struct s_obj *g_08C8 = (struct s_obj *)(unused10 + 0xAC);
struct s_obj *g_08CC = (struct s_obj *)(unused10 + 0xD6);
struct s_obj *blt_save71 = (struct s_obj *)(unused10 + 0x100);
struct s_obj *g_08D4 = (struct s_obj *)(unused10 + 0x12A);
struct s_obj *g_08D8 = (struct s_obj *)(gapk0);
struct s_obj *g_08DC = (struct s_obj *)(gapk1);
struct s_obj *blt_save70 = (struct s_obj *)(gapk1 + 0x2A);
struct s_obj *g_08E4 = (struct s_obj *)(gapk1 + 0x54);
struct s_obj *blt_restarea = (struct s_obj *)(gapk1 + 0x7E);
struct s_obj *blt_savearea = (struct s_obj *)(gapk1 + 0xA8);
struct s_hs g_08F0[7] = {
    { "BIG JIM.", 5000000L },
    { "SUPER JO", 3000000L },
    { "STEVE...", 1000000L },
    { "WILIAM..", 200000L },
    { "JOHNNY..", 30000L },
    { "FRANK...", 4000L },
    { "MIKE....", 500L }
};
struct fileent gamefiles[19] = {
    { "BUMSPJEU.BIN", 0x61, 0, 90000L },
    { "MASKBUMP.VEC", 0x61, 0, 32099L },
    { "BUMPRESE.VEC", 0x61, 0, 32099L },
    { "SCORE.VEC", 0x61, 0, 32099L },
    { "BUMPY.BNK", 0x62, 0, 6748L },
    { "BUMPY.MID", 0x62, 0, 35141L },
    { " ", 0x7A, 0, 0L },
    { " ", 0x7A, 0, 0L },
    { "MONDE1.VEC", 0x61, 0, 32099L },
    { "MONDE2.VEC", 0x61, 0, 32099L },
    { "MONDE3.VEC", 0x61, 0, 32099L },
    { "MONDE4.VEC", 0x61, 0, 32099L },
    { "MONDE5.VEC", 0x61, 0, 32099L },
    { "MONDE6.VEC", 0x61, 0, 32099L },
    { "MONDE7.VEC", 0x61, 0, 32099L },
    { "MONDE8.VEC", 0x61, 0, 32099L },
    { "MONDE9.VEC", 0x61, 0, 32099L },
    { "DESSFIN.VEC", 0x62, 0, 32099L },
    { "TITRE.VEC", 0x62, 0, 32099L }
};
unsigned char g_09E6[154] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00, 0x00, 0x09, 0x60, 0x01,
    0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x50,
    0x00, 0x00, 0x00, 0x07, 0x30, 0x03, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x30, 0x00,
    0x00, 0x07, 0x50, 0x00, 0x04, 0x30, 0x00, 0x00, 0x06, 0x50, 0x00, 0x00,
    0x00, 0x05, 0x30, 0x0C, 0x30, 0x00, 0x00, 0x09, 0x50, 0x00, 0x02, 0x60,
    0x00, 0x00, 0x08, 0x50, 0x00, 0x00, 0x00, 0x06, 0x30, 0x00, 0x00, 0x00,
    0x00, 0x0B, 0x50, 0x00, 0x00, 0x00, 0x0F, 0x30, 0x0A, 0x50, 0x00, 0x00,
    0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x50, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x0C, 0x50, 0x0E, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D,
    0x50, 0x0F, 0x50, 0x00, 0x0B, 0x30, 0x00, 0x00, 0x0E, 0x50, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0A80[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0ABC[154] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x05, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x30,
    0x09, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x30, 0x0A, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x04, 0x30, 0x0C, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x30,
    0x0D, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x30, 0x0E, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x07, 0x30, 0x0F, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x50, 0x00, 0x09, 0x30,
    0x00, 0x00, 0x0C, 0x50, 0x0E, 0x50, 0x00, 0x0A, 0x30, 0x00, 0x00, 0x0D,
    0x50, 0x0F, 0x50, 0x00, 0x0B, 0x30, 0x00, 0x00, 0x0E, 0x50, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0B56[60] = {
    0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00,
    0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0B92[154] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x05, 0x30, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x50, 0x03, 0x50, 0x00, 0x00, 0x00, 0x06, 0x30, 0x02, 0x50, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x07, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x30,
    0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x0A, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x04, 0x30, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x05, 0x30, 0x0C, 0x30, 0x00, 0x00, 0x09, 0x50, 0x00, 0x00, 0x00,
    0x0D, 0x30, 0x08, 0x50, 0x0A, 0x50, 0x00, 0x06, 0x30, 0x0E, 0x30, 0x09,
    0x50, 0x0B, 0x50, 0x00, 0x07, 0x30, 0x0F, 0x30, 0x0A, 0x50, 0x00, 0x00,
    0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x30,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0A, 0x30, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0C2C[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0C68[126] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x60, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x30, 0x06, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x07, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x00, 0x00, 0x00,
    0x00, 0x07, 0x50, 0x00, 0x04, 0x30, 0x0B, 0x30, 0x06, 0x50, 0x00, 0x00,
    0x00, 0x05, 0x30, 0x0C, 0x30, 0x00, 0x00, 0x09, 0x50, 0x00, 0x02, 0x60,
    0x00, 0x00, 0x08, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0B, 0x50, 0x00, 0x07, 0x30, 0x00, 0x00, 0x0A, 0x50, 0x0C, 0x50,
    0x00, 0x08, 0x30, 0x00, 0x00, 0x0B, 0x50, 0x00, 0x00, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0CE6[48] = {
    0x20, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00,
    0x70, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00
};
unsigned char g_0D16[126] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00, 0x00, 0x05, 0x30, 0x01,
    0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x50,
    0x00, 0x00, 0x00, 0x08, 0x30, 0x03, 0x50, 0x00, 0x00, 0x00, 0x02, 0x30,
    0x09, 0x30, 0x00, 0x00, 0x06, 0x50, 0x00, 0x00, 0x00, 0x0A, 0x30, 0x05,
    0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x50,
    0x00, 0x04, 0x30, 0x0B, 0x30, 0x07, 0x50, 0x09, 0x50, 0x00, 0x05, 0x30,
    0x00, 0x00, 0x08, 0x50, 0x00, 0x00, 0x00, 0x06, 0x30, 0x0C, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x0A, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0D94[48] = {
    0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00,
    0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00,
    0x10, 0x01, 0x80, 0x00, 0x70, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0DC4[154] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x05, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x30, 0x00,
    0x00, 0x03, 0x50, 0x00, 0x00, 0x00, 0x07, 0x30, 0x02, 0x50, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x30,
    0x0C, 0x60, 0x00, 0x00, 0x06, 0x50, 0x00, 0x02, 0x30, 0x00, 0x00, 0x05,
    0x50, 0x00, 0x00, 0x00, 0x03, 0x30, 0x0A, 0x30, 0x00, 0x00, 0x08, 0x50,
    0x00, 0x04, 0x30, 0x0B, 0x30, 0x07, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0A, 0x50, 0x00, 0x07, 0x30, 0x0E, 0x30, 0x09,
    0x50, 0x00, 0x00, 0x00, 0x08, 0x30, 0x0F, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x05, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x0E, 0x50, 0x00, 0x0A, 0x30, 0x00, 0x00, 0x0D,
    0x50, 0x00, 0x00, 0x00, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0E5E[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00,
    0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0E9A[126] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00, 0x00, 0x06, 0x30, 0x01,
    0x50, 0x03, 0x50, 0x00, 0x00, 0x00, 0x09, 0x60, 0x02, 0x50, 0x04, 0x50,
    0x00, 0x00, 0x00, 0x07, 0x30, 0x03, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x30, 0x0B, 0x60, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x04, 0x30, 0x0C, 0x60, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x05, 0x30, 0x0A, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x60,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x00,
    0x00, 0x0B, 0x50, 0x00, 0x06, 0x60, 0x00, 0x00, 0x0A, 0x50, 0x0C, 0xA0,
    0x00, 0x07, 0x60, 0x00, 0x00, 0x0B, 0xA0, 0x00, 0x00, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0F18[48] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char g_0F48[154] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x08, 0x60, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00, 0x00, 0x05, 0x30, 0x01,
    0x50, 0x03, 0x50, 0x00, 0x00, 0x00, 0x06, 0x30, 0x02, 0x50, 0x04, 0x60,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x60, 0x00, 0x00, 0x00, 0x02, 0x30,
    0x09, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x30, 0x0A, 0x30, 0x00,
    0x00, 0x07, 0x60, 0x00, 0x00, 0x00, 0x0B, 0x30, 0x06, 0x60, 0x00, 0x00,
    0x00, 0x01, 0x60, 0x00, 0x00, 0x00, 0x00, 0x09, 0x50, 0x00, 0x05, 0x30,
    0x0D, 0x30, 0x08, 0x50, 0x0A, 0x50, 0x00, 0x06, 0x30, 0x0E, 0x30, 0x09,
    0x50, 0x0B, 0x60, 0x00, 0x07, 0x30, 0x0F, 0x30, 0x0A, 0x60, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0D, 0x50, 0x00, 0x09, 0x30,
    0x00, 0x00, 0x0C, 0x50, 0x0E, 0x50, 0x00, 0x0A, 0x30, 0x00, 0x00, 0x0D,
    0x50, 0x00, 0x00, 0x00, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_0FE2[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x20, 0x01, 0x20, 0x00, 0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x20, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x20, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x20, 0x01, 0xB0, 0x00
};
unsigned char g_101E[126] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x07, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x05, 0x30, 0x00,
    0x00, 0x03, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x50, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x08, 0x30, 0x00, 0x00, 0x05, 0x50, 0x00, 0x02, 0x30,
    0x00, 0x00, 0x04, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x30, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x60, 0x0A, 0x30, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x04, 0x30, 0x0B, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x30,
    0x0C, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x30, 0x00, 0x00, 0x00,
    0x00, 0x0B, 0x50, 0x00, 0x08, 0x30, 0x00, 0x00, 0x0A, 0x50, 0x0C, 0xA0,
    0x00, 0x09, 0x30, 0x00, 0x00, 0x0B, 0xA0, 0x00, 0x00, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char g_109C[44] = {
    0x20, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00,
    0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00
};
unsigned char *g_10C8[9] = {
    (unsigned char *)0x00B00110L,
    g_09E6, g_0ABC, g_0B92, g_0C68, g_0D16, g_0DC4, g_0E9A, g_0F48
};
int *g_10EC[10] = {
    (int *)g_101E,
    (int *)g_0A80,
    (int *)g_0B56,
    (int *)g_0C2C,
    (int *)g_0CE6,
    (int *)g_0D94,
    (int *)g_0E5E,
    (int *)g_0F18,
    (int *)g_0FE2,
    (int *)g_109C
};
int g_1114[67] = {
    0x0001, 0x0000, 0x0000, 0x0002, 0x0000, 0x0000, 0x0003, 0x0000,
    0x0000, 0x0004, 0x0000, 0x0000, 0x0005, 0x0000, 0x0000, 0x0006,
    0x0000, 0x0000, 0x0007, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0001, 0x0000, 0xFFFD, 0x0002, 0x0000, 0xFFFE, 0x0003, 0x0000,
    0xFFFE, 0x0004, 0x0000, 0xFFFF, 0x0005, 0x0000, 0x0000, 0x0006,
    0x0000, 0x0001, 0x0007, 0x0000, 0x0001, 0x0000, 0x0000, 0x0001,
    0x0013, 0x0000, 0x0001, 0x0016, 0x0000, 0x0003, 0x0019, 0x0000,
    0x0003, 0x001C, 0x0000, 0x0003, 0x001F, 0x0000, 0x0003, 0x0064,
    0x0000, 0x0000, 0x0123
};
unsigned char g_119A = 0x00;
char g_119B = 0x00;
int g_119C = 0x1E61;
/* @@DATA_END */

void sub_10BF9(void)
{
    sub_132B0();
    sub_12A78();
    sub_131DE();
    balldead = gvr0 = 0;
}

void sub_10C18(void)
{
    unsigned char c;

    sub_133C5();
    sub_12EF8();
restart:    /* goto kept: the original jumps back here from inside the loop below; no structured form tried matched */
    gameend = 0;
    x90 = 5;
    lvv0 = st2 = 0;
    while ((c = sub_135A5()) != 0) {
        if (c == 1)
            sub_15681();
        else
            sub_10F7A();
    }
    sub_12D14();
    while (!gameend) {
        sub_13852();
        if (gameend == 0xFF) {
            sub_111EB();
            goto restart;
        }
        lvlno80 = choiceno - 1;
        sub_13467();
        sub_10BF9();
        sub_14BC6(bf0);
        sub_15181(1, 0);
        sub_11CB2();
        sub_11CEA();
        sub_10604();
        sub_17BDD(1);
        sub_105E7(1);
        sub_1328F();
        sub_11473();
        sub_14B4E();
        sub_1138C();
        sub_113B2();
        sub_11BD7();
        sub_11C41();
        sub_1138C();
        sub_113B2();
        sub_119A1();
        sub_119E4();
        sub_11473();
        sub_14B4E();
        while (gameend == 0 && balldead == 0 && gvr0 == 0) {
            st0 = sub_193B1();
            sub_1138C();
            sub_113B2();
            sub_113DF();
            sub_14C14();
            sub_11473();
            sub_14B4E();
            sub_114E4();
            sub_115A1();
            sub_119A1();
            sub_119E4();
            sub_11A20();
            sub_1165E();
            sub_117C7();
            sub_15085();
            sub_150C0();
            sub_11A67();
            sub_11B2B();
            sub_11BD7();
            sub_11C41();
            sub_11CB2();
            sub_11CEA();
            sub_17BDD(1);
            sub_11349();
            sub_1629C();
            sub_11D26();
            sub_14C99();
            sub_150FB();
            sub_1233A();
            if (sub_17AB4(0x19))
                sub_149D7();
        }
        if (gameend == 0xFF) {
            sub_111EB();
            sub_15681();
        } else if (sub_13E8A()) {
            world_id++;
            if (world_id == 0x0A)
                sub_13ED4();
            else {
                sub_10D9D();
                sub_12D14();
            }
        }
    }
}

void sub_10D9D(void)
{
    char *msg[1] = { "YOUR PASSWORD" };
    char *p;
    unsigned char col, row, ch, j, i;
    register int fd;

    sub_17307(gamefiles);
    sub_19410(0);
    linku0 = iobuf;
    fd = sub_1736F(3, 4);
    sub_1745E(fd, linku0, 0x63L, 0);
    sub_17319(fd);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)linku0;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_071E[i];
    }
    sub_13467();
    sub_17B93(linku0, 0);
    sub_17BCA(0);
    sub_19864();
    col = 4;
    row = 5;
    p = msg[0];
    linku1->y = row << 4;
    for (j = 0; j < 0x0D; j++) {
        ch = p[j];
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        if (ch != ' ')
            sub_1942A(blk0);
        col++;
    }
    col = 7;
    row = 7;
    p = passwords[world_id - 2];   /* the table starts two entries later than this index counts */
    linku1->y = row << 4;
    for (j = 0; j < 6; j++) {
        ch = p[j];
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        sub_1942A(blk0);
        col++;
    }
    while (!(sub_175A2(0) & 0x10))
        ;
    sub_19410(1);
    sub_17307(levelfiles);
}

void sub_10F7A(void)
{
    char *m1[1] = { "ENTER YOUR PASSWORD" };
    char *m2[1] = { " PASSWORD OK  " };
    char *m3[1] = { "PASSWORD ERROR" };
    char *p;
    unsigned char col, row, ch, j, r, i;
    register int fd;

    sub_17307(gamefiles);
    sub_19410(0);
    linku0 = iobuf;
    fd = sub_1736F(3, 4);
    sub_1745E(fd, linku0, 0x63L, 0);
    sub_17319(fd);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)linku0;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_071E[i];
    }
    sub_13467();
    sub_17B93(linku0, 0);
    sub_17BCA(0);
    sub_19864();
    col = 0;
    row = 1;
    p = m1[0];
    linku1->y = row << 4;
    for (j = 0; j < 0x13; j++) {
        ch = p[j];
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        if (ch != ' ')
            sub_1942A(blk0);
        col++;
    }
    col = 7;
    row = 0x0A;
    linku1->y = row << 4;
    for (j = 0; j < 6; j++) {
        ch = 'A';
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        sub_1942A(blk0);
        col++;
    }
    if ((r = sub_15C87(0x0A, 7)) != 0) {
        p = m2[0];
        world_id = r;
    } else {
        p = m3[0];
        world_id = 1;
    }
    col = 3;
    row = 6;
    linku1->y = row << 4;
    for (j = 0; j < 0x0E; j++) {
        ch = p[j];
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        if (ch != ' ')
            sub_1942A(blk0);
        col++;
    }
    for (j = 0; j < 3; j++)
        sub_13E74();
    sub_19410(1);
}

void sub_111EB(void)
{
    char *msg[1] = { "GAME OVER" };
    char *p;
    unsigned char col, row, ch, j, i;
    register int fd;

    sub_17307(gamefiles);
    sub_19410(0);
    linku0 = iobuf;
    fd = sub_1736F(3, 4);
    sub_1745E(fd, linku0, 0x63L, 0);
    sub_17319(fd);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)linku0;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_071E[i];
    }
    sub_13467();
    sub_17B93(linku0, 0);
    sub_17BCA(0);
    sub_19864();
    col = row = 6;
    p = msg[0];
    linku1->y = row << 4;
    for (j = 0; j < 9; j++) {
        ch = p[j];
        linku1->spr = ch + 0x175;
        linku1->x = col << 4;
        if (ch != ' ')
            sub_1942A(blk0);
        col++;
    }
    for (j = 0; j < 2; j++)
        sub_13E74();
    sub_19410(1);
}

void sub_11349(void)
{
    unsigned char b, n;

    n = 1;
    if ((b = (sel1 & 1) ? 0x80 : 0) != 0)
        n++;
    sel1 = (sel1 >> 1) | b;
    sub_105E7(n);
}

void sub_1138C(void)
{
    tb = t2;
    tf = t6;
    t2 = cnt2;
    t6 = cnt3;
}

void sub_113B2(void)
{
    if (monster_cell_ix != 0xFF) {
        v2 = d2;
        w2 = d6;
        d2 = cntn0;
        d6 = cntn1;
    }
}

void sub_113DF(void)
{
    if (!k1 && x5 && fl1 != 5 && fl1 != 0x0B && fl1 != 0x1C) {
        w1 = ball_path[0];
        bflip ? (v6 = v6 + -ball_path[1]) : (v6 += ball_path[1]);
        vb += ball_path[2];
        ball_path += 3;
        !--x5 ? (fl0 = 0) : fl0++;
    }
}

void sub_11473(void)
{
    register int x, y;

    x = linku1->hx;
    y = linku1->hy;
    cnt2 = ((v6 - x) >> 4) - 1;
    cnt3 = (vb - y) >> 3;
    if (cnt2 < 0)
        cnt2 = 0;
    else if (cnt2 > 0x12)
        cnt2 = 0x12;
    if (cnt3 < 0)
        cnt3 = 0;
    else if (cnt3 > 0x16)
        cnt3 = 0x16;
}

void sub_114E4(void)
{
    int *q;
    struct s_animslot *p;
    register unsigned char i;

    bf5 = 0;
    for (i = 0; i < 3; i++) {
        p = g_4C70[bf5];
        if (p->state) {
            pp31 = p->script;
            dn0 = *pp31;
            p->script++;
            p->frame = dn0;
            if (dn0 == 0xFF)
                p->state = 0;
            else if (dn0) {
                q = animframes[dn0];
                p->dy = q[0];
                p->spr = q[1];
            }
        }
        bf5++;
    }
}

void sub_115A1(void)
{
    int *q;
    struct s_animslot *p;
    register unsigned char i;

    bf4 = 0;
    for (i = 0; i < 4; i++) {
        p = (struct s_animslot *)g_4CBC[bf4];
        if (p->state) {
            pp32 = p->script;
            dn1 = *pp32;
            p->script++;
            p->frame = dn1;
            if (dn1 == 0xFF)
                p->state = 0;
            else if (dn1) {
                q = wallframes[dn1];
                p->dy = q[0];
                p->spr = q[1];
            }
        }
        bf4++;
    }
}

void sub_1165E(void)
{
    unsigned char c, i, k;
    int ox, oy;
    struct s_animslot *p;
    register int x, y;

    i = 0;
    do {
        p = g_4C70[i];
        c = p->state;
        if (c != 0 && c != 0xFF) {
            k = p->cell;
            x = tilexy[k].x;
            y = tilexy[k].y;
            g_08D4->mode = BLT_COPY;
            if (k & 1)
                g_08D4->mode = g_08D4->mode | BLT_SXHALF | BLT_DXHALF;
            g_08D4->sx = g_08D4->x = x;
            g_08D4->sy = g_08D4->y = y;
            sub_180BC(g_08D4);
            ox = g_00F4[k].x;
            oy = g_00F4[k].y;
            linku1->x = ox;
            linku1->y = oy + p->dy;
            linku1->spr = p->spr;
            if (!(p->spr & 0x200))
                sub_1942A(blk0);
            blt_save70->sx = x;
            blt_save70->sy = y;
            blt_save70->dst = table70[i];
            blt_save70->mode = BLT_COPY;
            if (k & 1)
                blt_save70->mode = blt_save70->mode | BLT_SXHALF;
            sub_193B8(blt_save70);
        }
        i++;
    } while (c != 0xFF);
}

void sub_117C7(void)
{
    unsigned char c, i, k;
    int ox, oy;
    struct s_animslot *p;
    register int x, y;

    i = 0;
    do {
        p = (struct s_animslot *)g_4CBC[i];
        c = p->state;
        if (c != 0 && c != 0xFF) {
            k = p->cell;
            x = wallxy[k].x;
            y = wallxy[k].y;
            g_08C8->sx = x;
            g_08C8->sy = y;
            sub_180AC(g_08C8);
            g_08CC->w = 1;
            g_08CC->x = g_08CC->y = 0;
            g_08CC->mode = BLT_AND;
            if (k & 1) {
                g_08CC->img = tablez2;
                sub_180AC(g_08CC);
                g_08CC->img = tablez1;
            } else {
                g_08CC->img = tablez1;
                sub_180AC(g_08CC);
                g_08CC->img = tablez2;
            }
            g_08CC->x = x;
            g_08CC->y = y;
            sub_180BC(g_08CC);
            g_08CC->img = tablel1;
            g_08CC->w = 3;
            g_08CC->mode = BLT_OR;
            sub_180BC(g_08CC);
            ox = g_03F4[k].x;
            oy = g_03F4[k].y;
            linku1->x = ox;
            linku1->y = oy + p->dy;
            if (!(p->spr & 0x200)) {
                linku1->spr = p->spr + 0xF1;
                sub_1942A(blk0);
            }
            blt_save71->sx = x;
            blt_save71->sy = y;
            blt_save71->dst = table71[i];
            sub_193B8(blt_save71);
        }
        i++;
    } while (c != 0xFF);
}

void sub_119A1(void)
{
    if (monster_cell_ix != 0xFF) {
        blt_restarea->x = v2;
        blt_restarea->y = w2;
        blt_restarea->cw = cnt1;
        blt_restarea->ch = cnt0;
        sub_180BC(blt_restarea);
    }
}

void sub_119E4(void)
{
    blt_restl3->x = tb;
    blt_restl3->y = tf;
    blt_restl3->cw = cntc1;
    blt_restl3->ch = wb;
    sub_180BC(blt_restl3);
}

void sub_11A20(void)
{
    if (bfz2) {
        bfz2--;
        g_08E4->sx = w6;
        g_08E4->sy = cntc0;
        g_08E4->x = w6;
        g_08E4->y = cntc0;
        sub_180BC(g_08E4);
    }
}

void sub_11A67(void)
{
    unsigned char c, i, k;
    unsigned char *p;

    i = 0;
    do {
        p = (unsigned char *)g_4C70[i];
        c = p[0];
        if (c != 0 && c != 0xFF) {
            k = p[1];
            blt_rest70->img = table70[i];
            blt_rest70->x = tilexy[k].x;
            blt_rest70->y = tilexy[k].y;
            blt_rest70->mode = BLT_COPY;
            if (k & 1)
                blt_rest70->mode = blt_rest70->mode | BLT_DXHALF;
            sub_180BC(blt_rest70);
        }
        i++;
    } while (c != 0xFF);
}

void sub_11B2B(void)
{
    unsigned char c, i, k;
    unsigned char *p;

    i = 0;
    do {
        p = g_4CBC[i];
        c = p[0];
        if (c != 0 && c != 0xFF) {
            k = p[1];
            blt_rest71->img = table71[i];
            blt_rest71->x = wallxy[k].x;
            blt_rest71->y = wallxy[k].y;
            sub_180BC(blt_rest71);
        }
        i++;
    } while (c != 0xFF);
}

void sub_11BD7(void)
{
    cntc1 = 4;
    if (t2 > 0x10)
        cntc1 = 0x14 - t2;
    wb = 4;
    if (t6 > 0x15)
        wb = 0x19 - t6;
    blt_savel3->sx = t2;
    blt_savel3->sy = t6;
    blt_savel3->cw = cntc1;
    blt_savel3->ch = wb;
    sub_193B8(blt_savel3);
}

void sub_11C41(void)
{
    if (monster_cell_ix != 0xFF) {
        cnt1 = 4;
        if (d2 > 0x10)
            cnt1 = 0x14 - d2;
        cnt0 = 4;
        if (d6 > 0x15)
            cnt0 = 0x19 - d6;
        blt_savearea->sx = d2;
        blt_savearea->sy = d6;
        blt_savearea->cw = cnt1;
        blt_savearea->ch = cnt0;
        sub_193B8(blt_savearea);
    }
}

void sub_11CB2(void)
{
    if (w1 != 100) {
        linku1->spr = w1;
        linku1->x = v6;
        linku1->y = vb;
        sub_1942A(blk0);
    }
}

void sub_11CEA(void)
{
    if (monster_cell_ix != 0xFF) {
        pathspr->spr = h3 + monster_spr_idx;
        pathspr->x = mon_xpos;
        pathspr->y = mon_ypos;
        sub_1942A(blk1);
    }
}

void sub_11D26(void)
{
    if (sub_17AB4(0x3B))
        sel1 = 0;
    else if (sub_17AB4(0x3C))
        sel1 = 0x88;
    else if (sub_17AB4(0x3D))
        sel1 = 0xAA;
    else if (sub_17AB4(0x3E))
        sel1 = 0xEE;
    else if (sub_17AB4(0x3F))
        sel1 = 0xFF;
    else if (sub_17AB4(1))
        sub_122FC();
    else if (sub_17AB4(0x44)) {
        gameend = 1;
        balldead = gvr0 = 0;
    }
    if (monster_caught_flag)
        sub_1228D();
    else {
        sub_1236F();
        sub_11DDE();
        if (x5)
            sub_1238E();
        else
            sub_11E02();
    }
}

void sub_11DDE(void)
{
    char c;

    if ((c = sub_175A2(0)) != 0)
        cmd = c;
}

void sub_11E02(void)
{
    md3 = 0;
    sel4 = fl1;
    if (dying_cnt || !bfz1)
        (*g_07CA[fl1])();
    else
        sub_127DE();
}

void sub_11E3D(void)
{
    bfz3 = gvr0 = 1;
    sub_13A88();
    *pbuf1 = 1;
}

void sub_11E5E(void)
{
    if (sel3 == 8) {
        sub_16E11(g_689C != 4 ? 0x0F : 0x2B);
        sub_121E7();
    } else
        fl1 = 0x24;
}

void sub_11E90(void)
{
    if (sel3 == 8) {
        sub_16E11(g_689C != 4 ? 0x0F : 0x2B);
        sub_12138();
    } else
        fl1 = 0x23;
}

void sub_11EC2(void)
{
    unsigned char a, b;
    int *p;

    a = 0x0B;
    b = 5;
    p = g_1CA4;
    sub_1495C(a, b, p);
    if (cmd & 2)
        sub_11F03();
}

void sub_11F03(void)
{
    fl1 = 1;
    ball_path = g_140C;
    x5 = 4;
    fl0 = bflip = 9;
    bfb2 = bfb0;
    sub_16A89(0x16);
    sub_1238E();
}

void sub_11F3E(void)
{
    unsigned char a, b;
    int *p;

    a = 0x0B;
    b = 5;
    p = g_1CBA;
    sub_1495C(a, b, p);
    if (cmd & 2)
        sub_11F7F();
}

void sub_11F7F(void)
{
    fl1 = 2;
    ball_path = g_1460;
    x5 = 4;
    fl0 = 9;
    bflip = 0;
    bfb2 = bfb0 - 1;
    sub_16A89(0x16);
    sub_1238E();
}

void sub_11FBE(void)
{
    sel3 = 0;
    sub_16E11(g_689C != 4 ? 2 : 0x26);
    if (!kb) {
        sel3 = 0x1F;
        sub_14263(0x38);
    } else {
        sub_16BD4(bfb2 = bfb0 - 1);
        if (wallpath_1a1[sel3] == 0x38)
            sub_14263(0x38);
        else {
            sub_16BB5(bfb0 - 1);
            if (md1 == 0x0B)
                sub_14263(0x3A);
            else if (kb == 1) {
                sel3 = 0x1F;
                sub_14263(0x34);
            } else {
                sub_16BD4(bfb2 = bfb0 - 2);
                if (wallpath_1a2[sel3] == 0x34)
                    sub_14263(0x34);
                else {
                    sub_16BB5(bfb0 - 2);
                    sub_14263(md1 == 0x0B ? 0x36 : 0x1A);
                }
            }
        }
    }
    sub_1238E();
}

void sub_1207D(void)
{
    sel3 = 0;
    sub_16E11(g_689C != 4 ? 2 : 0x26);
    if (kb == 7) {
        sel3 = 0x1F;
        sub_14263(0x39);
    } else {
        sub_16BD4(bfb2 = bfb0);
        if (wallpath_1b1[sel3] == 0x39)
            sub_14263(0x39);
        else {
            sub_16BB5(bfb0 + 1);
            if (md1 == 0x0B)
                sub_14263(0x3B);
            else if (kb == 6) {
                sel3 = 0x1F;
                sub_14263(0x35);
            } else {
                sub_16BD4(bfb2 = bfb0 + 1);
                if (wallpath_1b2[sel3] == 0x35)
                    sub_14263(0x35);
                else {
                    sub_16BB5(bfb0 + 2);
                    sub_14263(md1 == 0x0B ? 0x37 : 0x1B);
                }
            }
        }
    }
    sub_1238E();
}

void sub_12138(void)
{
    unsigned char c;

    sel3 = 0;
    if (cmd & 0x12) {
        sub_16E11(g_689C != 4 ? 0x15 : 0x2A);
        sub_14263(0x32);
    } else if (!kb) {
        sel3 = 0x1F;
        sub_14263(0x27);
    } else {
        sub_16BD4(bfb2 = bfb0 - 1);
        c = wallpath_25[sel3];
        if (c != 0x25)
            sub_14263(c);
        else
            sub_121BB();
    }
    sub_1238E();
}

void sub_121BB(void)
{
    sub_16BB5(bfb0 - 1);
    sub_14263(md1 == 0x0B ? 0x29 : 0x25);
}

void sub_121E7(void)
{
    unsigned char c;

    if (cmd & 0x12) {
        sub_16E11(g_689C != 4 ? 0x15 : 0x2A);
        sub_14263(0x33);
    } else if (kb == 7) {
        sel3 = 0x1F;
        sub_14263(0x28);
    } else {
        sub_16BD4(bfb2 = bfb0);
        c = wallpath_26[sel3];
        if (c != 0x26)
            sub_14263(c);
        else
            sub_12261();
    }
    sub_1238E();
}

void sub_12261(void)
{
    sub_16BB5(bfb0 + 1);
    sub_14263(md1 == 0x0B ? 0x2A : 0x26);
}

void sub_1228D(void)
{
    dying_cnt = 1;
    monster_caught_flag = fl0 = 0;
    sub_14263(0x2E);
}

void sub_122B0(void)
{
    sub_122FC();
}

void sub_122C1(void)
{
    sub_122FC();
}

void sub_122D2(void)
{
    if (++dying_cnt == 3)
        sub_122FC();
    else {
        sub_14263(0x2E);
        sub_1238E();
    }
}

char sub_122FC(void)
{
    register int i;

    dying_cnt = 0;
    for (i = 1000; i; i--)
        sub_1236F();
    balldead = 1;
    if (!x90)
        return gameend = 0xFF;
    else {
        x90--;
        return x90;
    }
}

void sub_1233A(void)
{
    if (k7) {
        if (sel2 != 9)
            sel2++;
        else {
            sel2 = 0;
            bfb1 = exitsquare;
            sub_169AA(0x5A);
        }
    }
}

void sub_1236F(void)
{
    md4 = pp60->tile[bfb0];
}

void sub_1238E(void)
{
    (*pathsteps[fl1][fl0])();
}

void sub_123B6(void)
{
    if (cmd & 4)
        sub_12634();
    else if (cmd & 8)
        sub_126A1();
    else if (bfb0 >= 8 && pp60->tile[bfb0 - 8] == 0x0E)
        sub_127DE();
    else if (cmd & 2) {
        sub_14747();
        if (g_689C != 4)
            sub_16E11(0x14);
        else
            sub_16E11(0x2A);
    } else
        sub_127DE();
}

void sub_12423(void)
{
    unsigned char a, b;
    int *p;

    a = 0x21;
    b = 4;
    p = g_14EA;
    sub_1495C(a, b, p);
    if (cmd & 4)
        sub_12634();
    else if (cmd & 8)
        sub_126A1();
}

void sub_12470(void)
{
    x1 = 8;
    sub_14263(0x0B);
    sub_1238E();
}

void sub_1248E(void)
{
    unsigned char a, b;
    int *p;

    a = 0x25;
    b = 6;
    p = g_1664;
    sub_1495C(a, b, p);
    if (cmd & 2) {
        sub_14263(0x0C);
        sub_1238E();
    }
}

void sub_124D7(void)
{
    if (md4 || pp60->tile[bfb0 + 8] == 0x0B)
        sub_1250A();
    else
        sub_128E0();
}

void sub_1250A(void)
{
    if (cmd & 4)
        sub_12634();
    else if (cmd & 8)
        sub_126A1();
    else if (cmd & 2)
        sub_1253F();
    else
        sub_127DE();
}

void sub_1253F(void)
{
    if (md4 == 0x0F)
        sub_14802();
    else if (md4 == 0x12)
        sub_122B0();
    else if (md4 == 0x1F)
        sub_122B0();
    sub_165FB();
    sub_16E11(g_689C != 4 ? 0x14 : 9);
    x1++;
    if (x1 == 9) {
        bfb1 = bfb0 - 8;
        sub_169AA(0x24);
        x1 = 0;
    }
    sub_14263(0x0D);
    sub_1238E();
}

void sub_125AD(void)
{
    unsigned char i, done;

    done = 0;
    i = bfb0;
    while (!done) {
        if (++i == 0x30)
            i = 0;
        if (pp60->tile[i] == 0x0F) {
            bfb0 = bfb1 = i;
            sub_14906();
            vb = vb + 0x0D;
            sub_169AA(0x27);
            sub_16E11(g_689C != 4 ? 3 : 0x28);
            sub_14263(0x0F);
            sub_1238E();
            done = 1;
        }
    }
}

void sub_12634(void)
{
    unsigned char c;

    sel3 = 0;
    sub_163BE();
    if (!kb) {
        sel3 = 0x1F;
        sub_14263(0x12);
    } else {
        sub_16BD4(bfb2 = bfb0 - 1);
        if ((c = wallpath_01[sel3]) != 1)
            sub_14263(c);
        else {
            sub_16BB5(bfb2);
            sub_14263(md1 == 0x0B ? 0x16 : 1);
        }
    }
    sub_1238E();
}

void sub_126A1(void)
{
    unsigned char c;

    sel3 = 0;
    sub_163BE();
    if (kb == 7) {
        sel3 = 0x1F;
        sub_14263(0x13);
    } else {
        sub_16BD4(bfb2 = bfb0);
        if ((c = wallpath_02[sel3]) != 2)
            sub_14263(c);
        else {
            sub_16BB5(bfb0 + 1);
            sub_14263(md1 == 0x0B ? 0x17 : 2);
        }
    }
    sub_1238E();
}

void sub_1270C(void)
{
    unsigned char c;

    sel3 = 0;
    if (!kb) {
        sel3 = 0x1F;
        sub_14263(0x14);
    } else {
        sub_16BD4(bfb2 = bfb0 - 1);
        if ((c = wallpath_08[sel3]) != 8)
            sub_14263(c);
        else {
            sub_16BB5(bfb2);
            sub_14263(md1 == 0x0B ? 0x18 : 8);
        }
    }
    sub_1238E();
}

void sub_12776(void)
{
    unsigned char c;

    sel3 = 0;
    if (kb == 7) {
        sel3 = 0x1F;
        sub_14263(0x15);
    } else {
        sub_16BD4(bfb2 = bfb0);
        if ((c = wallpath_09[sel3]) != 9)
            sub_14263(c);
        else {
            sub_16BB5(bfb0 + 1);
            sub_14263(md1 == 0x0B ? 0x19 : 9);
        }
    }
    sub_1238E();
}

void sub_127DE(void)
{
    bfz1 = md3 = 0;
    st6 = 0x0B;
    if (md4 == 0x11)
        sub_14263(0x2F);
    else
        sub_12810();
    sub_1238E();
}

void sub_12810(void)
{
    unsigned char t, a, b, c;

    if (sel4 != 3 && sel4 != 0x0D && sel4 != 0x10) {
        c = g_689C != 4 ? upsnd_spk[md2] : upsnd_midi[md2];
        if (c)
            sub_16E11(c);
    }
    if (bfb0 < 8)
        sub_14263(6);
    else {
        st6 = t = pp60->tile[bfb1 = bfb0 - 8];
        a = tilefx[t].bounce;
        b = tilefx[t].anim;
        sub_14263(a);
        if (fl1 == 0x0A)
            sub_16E11(g_689C != 4 ? 0x14 : 9);
        if (b)
            sub_169AA(b);
    }
}

void sub_128E0(void)
{
    sub_14263(4);
    sub_1238E();
}

void sub_128F9(void)
{
    x1 = 8;
    if (st1 || md4 == 0) {
        st1 = 0;
        if (bfb0 < 0x28)
            sub_128E0();
        else
            sub_142D9();
    } else {
        if (md4 == 0x20)
            sub_16E11(g_689C != 4 ? 3 : 0x28);
        if (md4 == 0x16)
            sub_14305();
        else if (md4 == 3)
            sub_1463D();
        else
            sub_12965();
    }
}

void sub_12965(void)
{
    if (cmd & 4)
        sub_1467D();
    else if (cmd & 8)
        sub_1469C();
    else if (md4 == 0x0A)
        sub_147CB();
    else if (md4 == 0x0F)
        sub_14802();
    else
        sub_129A6();
}

void sub_129A6(void)
{
    if (bfb0 < 8)
        sub_1465E();
    else if (pp60->tile[bfb1 = bfb0 - 8] != 0x0E)
        sub_1465E();
    else if (cmd & 2)
        sub_1253F();
    else {
        sub_16E11(g_689C != 4 ? 0x14 : 9);
        sub_169AA(0x24);
        sub_14263(0x0A);
    }
}

void sub_12A0A(void)
{
    unsigned char c;
    register int y, x;

    for (y = 0; y < 0x1A; y = y + 2)
        for (x = 0; x < 0x14; x++) {
            sub_10B88(x, y, 1);
            if ((c = curlvl10->m[x][y >> 1][0]) != 0)
                sub_10A90(c, x, y, 1);
        }
}
#pragma option -a  /* from here to the end: sub_135A5's switch-table pad and the word-aligned local initialisers of sub_14015 need it; sub_12A0A must stay outside */

void sub_12A78(void)
{
    unsigned char x, y, idx;
    int *q1;
    int *q2;
    struct s_animslot *p1;
    struct s_animslot *p2;
    register int v;

    g_4C40 = 0;
    g_4C4C = 0;
    g_4C58 = 0;
    g_4C80 = 0;
    g_4C8C = 0;
    g_4C98 = 0;
    g_4CA4 = 0;
    p1 = g_4C70[0];
    p2 = (struct s_animslot *)g_4CBC[0];
    dn3 = p1->state = 1;
    dn4 = p2->state = 1;
    dn0 = p1->frame = 1;
    dn1 = p2->frame = 1;
    bfb0 = pp60->startcell;
    if (bfb0)
        bfb0--;
    exitsquare = pp60->exitcell;
    if (exitsquare)
        exitsquare--;
    num_items = pp60->nitems;
    monster_cell_ix = cur_bum->moncell - 1;
    monodds = cur_bum->monturn;
    bf0 = cur_bum->path;
    h3 = monsprbase[cur_bum->monkind - 1];   /* the table counts from 1 */
    sub_1483C();
    for (y = 0; y < 6; y++)
        for (x = 0; x < 8; x++) {
            idx = (y << 3) + x;
            if ((v = pp60->tile[(y << 3) + x]) != 0) {
                v = tileframe0[v];
                q1 = animframes[v];
                p1->cell = idx;
                p1->dy = q1[0];
                p1->spr = q1[1];
                sub_1165E();
                sub_11A67();
            }
            if ((v = *(pp60->wall + (y << 3) + x)) != 0 && x != 7) {
                v = wallframe0[v];
                q2 = wallframes[v];
                p2->cell = idx;
                p2->dy = q2[0];
                p2->spr = q2[1];
                sub_117C7();
                sub_11B2B();
            }
            if ((v = *(pp60->item + (y << 3) + x)) != 0) {
                linku1->x = ((int *)cellxy)[(x << 1) + (y << 3 << 1)];
                linku1->y = ((int *)cellxy)[(x << 1) + (y << 3 << 1) + 1];
                linku1->spr = v + 0x179;
                sub_1942A(blk0);
            }
        }
    p1->state = p1->frame = 0;
    p2->state = p2->frame = 0;
}

void sub_12D14(void)
{
    long n;
    unsigned char i;
    register int fd;

    i = 1;
    if (world_id > 1 && !g_119A)
        sub_14015();
    if (g_119A == 0xFF)
        world_id = 1;
    ref0 = g_10C8[world_id];
    link0 = g_10EC[world_id];
    choiceno = 1;
    pos0 = pos1 = 0x1F;
    if (world_id == 2 || world_id == 5)
        pos0 = 0x6F;
    while (ref0[i * 9] != 0xFF) {
        ref0[i * 9] = 0;
        i++;
    }
    sub_17307(levelfiles);
    levelfiles[0].name[1] = world_id + '0';
    levelfiles[1].name[1] = world_id + '0';
    levelfiles[8].name[1] = world_id + '0';
    fd = sub_1736F(0, 4);
    n = sub_1745E(fd, pave0, levelfiles[0].size, 0);
    sub_17319(fd);
    sub_17B5A(pave0, n, levelfiles[0].size);
    fd = sub_1736F(1, 4);
    n = sub_1745E(fd, decbuf60, levelfiles[1].size, 0);
    sub_17319(fd);
    sub_17B5A(decbuf60, n, levelfiles[1].size);
    fd = sub_1736F(8, 4);
    n = sub_1745E(fd, bumbufv0, levelfiles[8].size, 0);
    sub_17319(fd);
    sub_17B5A(bumbufv0, n, levelfiles[8].size);
}

void sub_12EF8(void)
{
    long n;
    register int fd;

    sub_17307(gamefiles);
    sub_12FAC();
    fd = sub_1736F(0, 4);
    sub_1745E(fd, gvu0, gamefiles[0].size, 0);
    sub_17319(fd);
    sub_193D8(gvu0);
    fd = sub_1736F(1, 4);
    n = sub_1745E(fd, iobuf, gamefiles[1].size, 0);
    sub_17319(fd);
    sub_17B5A(iobuf, n, 0x7D63L);
    sub_151D8();
}

void sub_12FAC(void)
{
    long n;
    unsigned char i;
    register int fd;

    fd = sub_1736F(2, 4);
    n = sub_1745E(fd, iobuf, gamefiles[2].size, 0);
    sub_17319(fd);
    sub_17B5A(iobuf, n, 0x7D63L);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_063A[i];
    }
    sub_13467();
    g_0574->img = (unsigned char *)iobuf + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dpage = 1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_180BC(g_0574);
    sub_17B93(iobuf, 0);
    sub_17BCA(0);
    sub_17BDD(1);
    sub_19864();
    sub_130DD();
}

void sub_130DD(void)
{
    unsigned char done;
    register int fd;

    done = 0;
    fd = sub_1736F(4, 4);
    sub_1745E(fd, iobuf, gamefiles[4].size, 0);
    sub_17319(fd);
    fd = sub_1736F(5, 4);
    sub_1745E(fd, gvu0, gamefiles[5].size, 0);
    sub_17319(fd);
    if (g_689C != 0x8000) {
        while (!done) {
            sub_18977(gvu0, iobuf, 1);
            while (sub_18999() && !done) {
                g_119C = g_119C + 7;
                if (sub_175A2(0) & 0x10)
                    done = 1;
            }
        }
        sub_189A8();
        if (!g_689C) {
            sub_17E18(1);
            sub_1946E();
        }
    } else {
        cmd = 0;
        while (!cmd) {
            sub_11DDE();
            g_119C = g_119C + 7;
        }
    }
}

void sub_131DE(void)
{
    k1 = 0;
    fl0 = 0;
    w1 = 0;
    dying_cnt = 0;
    dn3 = dn0 = 0;
    dn4 = dn1 = 0;
    cmd = 0;
    bfz1 = 0;
    st1 = 0;
    md3 = 0;
    x1 = 0;
    bfz2 = 0;
    k7 = 0;
    sel2 = 0;
    bf1 = 0;
    k3 = 0;
    phase = 0;
    st4 = 0;
    pbuf0 = g_0886;
    *pbuf0 = 0xFF;
    sub_14906();
    sub_148A9();
    vb = vb - 12;
    fl1 = 0;
    ball_path = g_1394;
    x5 = 0x0A;
    fl0 = bflip = 4;
    bfz3 = 0;
}

void sub_1328F(void)
{
    cmd = 0;
    while (!cmd)
        sub_11DDE();
}

void sub_132B0(void)
{
    register unsigned char i;

    cur_bum = bumtab80 + lvlno80;
    curlvl10 = boardsr0 + lvlno80;
    pp60 = (struct s_A0D8 *)arrr0;
    for (i = 0; i < 0x30; i++) {
        pp60->tile[i] = cur_bum->tile[i];
        pp60->wall[i] = cur_bum->wall[i];
        pp60->item[i] = cur_bum->item[i];
    }
    pp60->startcell = cur_bum->startcell;
    pp60->exitcell = cur_bum->exitcell;
    pp60->nitems = cur_bum->nitems;
    pp60->moncell = cur_bum->moncell;
    pp60->path = cur_bum->path;
    pp60->monturn = cur_bum->monturn;
}

void sub_133C5(void)
{
    linku1 = (struct s_xyz *)blk0;
    linku1->bank = gvu0;
    linku1->b7 = 1;
    linku1->b6 = 0;
    linku1->flip = 0;
    linku1->b4 = 0;
    linku1->b3 = 0;
    pathspr = (struct s_xyz *)blk1;
    pathspr->bank = gvu0;
    pathspr->b7 = 1;
    pathspr->b6 = 0;
    pathspr->flip = 0;
    pathspr->b4 = 0;
    pathspr->b3 = 0;
    hud_icons = (struct s_xyz *)blk2;
    hud_icons->bank = gvu0;
    hud_icons->b7 = 1;
    hud_icons->b6 = 0;
    hud_icons->flip = 0;
    hud_icons->b4 = 0;
    hud_icons->b3 = 0;
}

void sub_13467(void)
{
    unsigned char i, w, h;
    int buf[50];
    register unsigned j;

    g_0574->c0 = 0;
    g_0574->c1 = 0;
    g_0574->c2 = 0;
    g_0574->c3 = 0;
    g_0574->dpage = 0;
    g_0574->mode = BLT_COPY;
    w = 0x14;
    h = 0x19;
    for (i = 0; i <= 9; i++) {
        g_0574->x = i;
        g_0574->y = i;
        g_0574->cw = w;
        g_0574->ch = 1;
        sub_17B4A(g_0574);
        sub_19864();
        g_0574->y = 0x18 - i;
        sub_17B4A(g_0574);
        sub_19864();
        w -= 2;
        g_0574->y = i;
        g_0574->cw = 1;
        g_0574->ch = h;
        sub_17B4A(g_0574);
        sub_19864();
        g_0574->x = 0x13 - i;
        sub_17B4A(g_0574);
        sub_19864();
        h -= 2;
    }
    for (j = 0; j < 50; j++)
        buf[j] = 0;
    sub_17B93(buf, 0);
    sub_17BCA(0);
    sub_19864();
}

unsigned char sub_135A5(void)
{
    long n;
    unsigned char sel = 0;
    unsigned char res = 0xFF;
    unsigned char tab[3] = { 0xFF, 0xAA, 0 };
    unsigned char i;
    register int fd;

    fd = sub_1736F(0x12, 4);
    n = sub_1745E(fd, iobuf, gamefiles[18].size, 0);
    sub_17319(fd);
    sub_17B5A(iobuf, n, 0x7D63L);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_064A[i];
    }
    sub_19410(0);
    linku1->bank = fleche0;
    cmd = sel1 = 0;
    sub_13467();
    g_0574->img = (unsigned char *)iobuf + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dpage = 1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_180BC(g_0574);
    sub_17B93(iobuf, 0);
    sub_17BCA(0);
    while (res == 0xFF) {
        g_0574->img = g_075E[st2];
        g_0574->sx = 0;
        g_0574->sy = 0;
        g_0574->w = 6;
        g_0574->h = 2;
        g_0574->x = 0x0B;
        g_0574->y = 0x12;
        g_0574->cw = 6;
        g_0574->ch = 2;
        sub_180BC(g_0574);
        sub_17BDD(1);
        sub_15181(0, 1);
        linku1->spr = 0;
        linku1->x = 0x30;
        linku1->y = (sel << 4) + 0x70;
        sub_1942A(blk0);
        sub_19864();
        sub_11DDE();
        if ((cmd & 1) && sel != 0)
            sel--;
        else if ((cmd & 2) && sel < 3)
            sel++;
        else if (cmd & 0x10) {
            switch (sel) {
            case 0:
            case 1:
            case 3:
                res = sel;
                break;
            case 2:
                st2++;
                if (st2 == 3)
                    st2 = 0;
                break;
            }
        }
        cmd = 0;
        while (sub_175A2(0))
            ;
    }
    sel1 = tab[st2];
    linku1->bank = gvu0;
    sub_19410(1);
    return res;
}

void sub_13852(void)
{
    long n;
    unsigned char done, i;
    unsigned char *pal;
    register int fd;

    done = 0;
    dn2 = sel1;
    sel1 = 0;
    cmd = 0;
    sub_17307(gamefiles);
    fd = sub_1736F(world_id + 7, 4);
    n = sub_1745E(fd, iobuf, gamefiles[world_id + 7].size, 0);
    sub_17319(fd);
    sub_17B5A(iobuf, n, 0x7D63L);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)iobuf;
        pal = g_06E6[world_id];
        for (i = 0; i < 16; i++)
            gvi0->map[i] = pal[i];
    }
    sub_13467();
    g_0574->img = (unsigned char *)iobuf + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dpage = 1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_180BC(g_0574);
    sub_10816(lvv0, 7, 1, 8);
    sub_16130();
    sub_13C4F();
    choiceno = st3;
    sub_17B93(iobuf, 0);
    v6 = pos0;
    vb = pos1;
    w1 = 0x21;
    sub_15181(1, 0);
    sub_11CB2();
    sub_17BCA(0);
    sub_17BDD(1);
    sub_19864();
    sub_11473();
    sub_1138C();
    sub_11BD7();
    sub_1138C();
    sub_13A88();
    while (!done) {
        sub_11DDE();
        if (cmd & 1)
            sub_13AB2();
        else if (cmd & 2)
            sub_13B0F();
        else if (cmd & 4)
            sub_13B6C();
        else if (cmd & 8)
            sub_13BC9();
        else if (cmd & 0x10)
            done = sub_13CF7();
        else if (sub_17AB4(1))
            done = gameend = 0xFF;
        cmd = 0;
    }
    sel1 = dn2;
}

void sub_13A88(void)
{
    pbuf1 = ref0 + choiceno * 9;
}

void sub_13AB2(void)
{
    unsigned char c;
    unsigned char *p;

    p = pbuf1;
    c = p[1];
    if (c) {
        choiceno = c;
        sub_13A88();
        for (c = p[2] >> 2; c; c--) {
            vb = vb - 4;
            sub_13C26();
        }
    }
}

void sub_13B0F(void)
{
    unsigned char c;
    unsigned char *p;

    p = pbuf1;
    c = p[3];
    if (c) {
        choiceno = c;
        sub_13A88();
        for (c = p[4] >> 2; c; c--) {
            vb = vb + 4;
            sub_13C26();
        }
    }
}

void sub_13B6C(void)
{
    unsigned char c;
    unsigned char *p;

    p = pbuf1;
    c = p[5];
    if (c) {
        choiceno = c;
        sub_13A88();
        for (c = p[6] >> 2; c; c--) {
            v6 = v6 - 4;
            sub_13C26();
        }
    }
}

void sub_13BC9(void)
{
    unsigned char c;
    unsigned char *p;

    p = pbuf1;
    c = p[7];
    if (c) {
        choiceno = c;
        sub_13A88();
        for (c = p[8] >> 2; c; c--) {
            v6 = v6 + 4;
            sub_13C26();
        }
    }
}

void sub_13C26(void)
{
    sub_1138C();
    sub_11473();
    sub_119E4();
    sub_11BD7();
    sub_11CB2();
    sub_17BDD(1);
    sub_11349();
}

void sub_13C4F(void)
{
    unsigned char done;

    done = 0;
    st3 = choiceno;
    choiceno = 1;
    do {
        sub_13A88();
        if (*pbuf1 == 0xFF)
            done = 1;
        else if (*pbuf1)
            sub_13C9D();
        choiceno++;
    } while (!done);
}

void sub_13C9D(void)
{
    linku1->spr = 0x1DA;
    linku1->x = link0[(choiceno - 1) * 2] - 1;
    linku1->y = link0[(choiceno - 1) * 2 + 1];
    sub_1942A(blk0);
}

unsigned char sub_13CF7(void)
{
    unsigned char *p;
    unsigned char r;

    r = 0;
    fl1 = 0;
    sub_13C26();
    sub_13C26();
    sub_13A88();
    p = pbuf1;
    if (!*p) {
        sub_16E11(g_689C != 4 ? 3 : 0x28);
        sel1 = 0xAA;
        pos1 = vb;
        pos0 = v6;
        ball_path = g_1114;
        x5 = 0x16;
        v6 = v6 - 15;
        vb = vb + 3;
        w1 = 0xCB;
        sub_119E4();
        sub_11CB2();
        sub_11BD7();
        v6 = v6 + 15;
        vb = vb - 3;
        w1 = 0;
        sub_1138C();
        sub_13DFD();
        sub_11CB2();
        sub_17BDD(1);
        sub_11349();
        sub_119E4();
        sub_11BD7();
        sub_11CB2();
        sub_17BDD(1);
        sub_11349();
        do {
            sub_1138C();
            sub_113DF();
            sub_11473();
            sub_119E4();
            sub_11BD7();
            sub_11CB2();
            sub_17BDD(1);
            sub_11349();
        } while (x5);
        sub_13E74();
        r = 1;
    }
    return r;
}

void sub_13DFD(void)
{
    register int x, y;

    x = linku1->hx;
    y = linku1->hy;
    cnt2 = ((v6 - x + 0x0E) >> 4) - 1;
    cnt3 = (vb - y - 10) >> 3;
    if (cnt2 < 0)
        cnt2 = 0;
    else if (cnt2 > 0x12)
        cnt2 = 0x12;
    if (cnt3 < 0)
        cnt3 = 0;
    else if (cnt3 > 0x16)
        cnt3 = 0x16;
}

void sub_13E74(void)
{
    sub_105E7(0x32);
}

unsigned char sub_13E8A(void)
{
    register unsigned char i;
    unsigned char r;

    for (r = i = 1; ref0[i * 9] != 0xFF; i++)
        r &= ref0[i * 9];
    return r;
}

void sub_13ED4(void)
{
    long n;
    unsigned char i;
    register int fd;

    sub_15681();
    fd = sub_1736F(0x11, 4);
    n = sub_1745E(fd, iobuf, gamefiles[17].size, 0);
    sub_17319(fd);
    sub_17B5A(iobuf, n, 0x7D63L);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_072E[i];
    }
    sub_13467();
    g_0574->img = (unsigned char *)iobuf + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dpage = 1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_180BC(g_0574);
    sub_17B93(iobuf, 0);
    sub_17BCA(0);
    sub_17BDD(1);
    sub_19864();
    cmd = 0;
    sub_1328F();
    gameend = world_id = 1;
}

void sub_14015(void)
{
    unsigned char i, val, done, want;
    unsigned char tries = 0;
    int tab1[16] = { 0, 0, 70, 79, 81, 147, 159, 168, 180, 179, 190, 196, 202, 203, 218, 225 };
    unsigned char tab2[16] = { 0, 0, 4, 6, 7, 5, 15, 16, 24, 19, 28, 26, 25, 27, 17, 18 };
    register int fd, k;

    sub_19410(0);
    sub_19814(0);
    sub_17307(levelfiles);
    sub_193A4(g_119C);
    fd = sub_1736F(1, 4);
    sub_1745E(fd, decbuf60, 0x63L, 0);
    sub_17319(fd);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)decbuf60;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_065A[i];
    }
    for (i = 0; i < 16; i++)
        curlvl10->w[i] = g_073E[i];
    sub_1063B();
    tries = 0;
    while (tries < 3) {
        while ((k = sub_193B1() & 0x0F) < 2)
            ;
        want = tab2[k];
        val = done = 0;
        g_119A = 1;
        sub_13467();
        sub_108D1(g_0578);
        linku1->spr = tab1[k];
        linku1->x = 0x90;
        linku1->y = 0x64;
        sub_1942A(blk0);
        sub_107F0("Enter the platform number", 0x54, 0x87);
        sub_10816(val, 2, 0x98, 0x96);
        while (!done) {
            cmd = 0;
            sub_11DDE();
            if (cmd & 0x10)
                done = 1;
            else if ((cmd & 4) && val != 0) {
                val--;
                sub_107F0("    ", 0x98, 0x96);
            } else if ((cmd & 8) && val < 0x63) {
                val++;
                sub_107F0("    ", 0x98, 0x96);
            }
            sub_10816(val, 2, 0x98, 0x96);
            sub_105E7(4);
        }
        if (val != want) {
            sub_107F0("ERROR", 0x8C, 0xA8);
            g_119A = 0xFF;
            tries++;
        } else
            tries = 0xFF;
    }
    sub_19814(1);
    sub_19410(1);
}

void sub_14263(unsigned char a)
{
    struct s_path *q;

    cmd = 0;
    if (!k1) {
        fl1 = a;
        if (fl1 != 5 && fl1 != 0x0B && fl1 != 0x1C) {
            bfx0 = 0;
            q = ballpaths[fl1];
            x5 = q->n;
            bflip = q->flip;
            ball_path = q->steps;
        }
    }
}

void sub_142D9(void)
{
    sub_16E11(g_689C != 4 ? 3 : 0x0D);
    sub_14263(0x2D);
    sub_1238E();
}

void sub_14305(void)
{
    fl1 = 0x1C;
    sub_14361();
}

void sub_1431B(void)
{
    if (cmd & 4)
        sub_12634();
    else if (cmd & 8)
        sub_126A1();
    else
        sub_14361();
}

void sub_14344(void)
{
    if (cmd & 0x10)
        sub_1431B();
    else
        sub_14398();
}

void sub_14361(void)
{
    unsigned char a, b;
    int *p;

    a = 0x15;
    b = 4;
    p = g_1B70;
    sub_1495C(a, b, p);
}

void sub_14398(void)
{
    if (cmd & 1)
        sub_14454();
    else
        sub_143B5();
}

void sub_143B5(void)
{
    if (cmd & 2)
        sub_1448A();
    else
        sub_143D2();
}

void sub_143D2(void)
{
    if (cmd & 4)
        sub_144C0();
    else
        sub_143EF();
}

void sub_143EF(void)
{
    if (cmd & 8)
        sub_14532();
    else
        sub_1440C();
}

void sub_1440C(void)
{
    bfb1 = bfb0;
    sub_1236F();
    if (md4 == 0x16)
        sub_14305();
    else
        sub_16D94(0x2F);
}

void sub_14437(void)
{
    if (cmd & 0x10)
        sub_1440C();
    else
        sub_14398();
}

void sub_14454(void)
{
    if (bfb0 < 8)
        sub_143B5();
    else if (sub_145CF(bfb0 - 8))
        sub_143B5();
    else
        sub_145A0(0x1D);
}

void sub_1448A(void)
{
    if (bfb0 >= 0x28)
        sub_143D2();
    else if (sub_145CF(bfb0 + 8))
        sub_143D2();
    else
        sub_145A0(0x1E);
}

void sub_144C0(void)
{
    if (!kb)
        sub_143EF();
    else if (sub_145CF(bfb0 - 1))
        sub_1450C();
    else if (sub_14605(bfb0 - 1))
        sub_1450C();
    else
        sub_145A0(0x1F);
}

void sub_1450C(void)
{
    if (md4 != 0x16) {
        bfb1 = bfb0;
        sub_16D94(0x2F);
    }
    sub_12634();
}

void sub_14532(void)
{
    if (kb == 7)
        sub_1440C();
    else if (sub_145CF(bfb0 + 1))
        sub_1457A();
    else if (sub_14605(bfb0))
        sub_1457A();
    else
        sub_145A0(0x20);
}

void sub_1457A(void)
{
    if (md4 != 0x16) {
        bfb1 = bfb0;
        sub_16D94(0x2F);
    }
    sub_126A1();
}

void sub_145A0(unsigned char a)
{
    sub_14263(a);
    if (md4) {
        bfb1 = bfb0;
        sub_16D94(0x30);
    }
    sub_1238E();
}

char sub_145CF(unsigned char i)
{
    char r;

    r = 0;
    if (pp60->tile[i] != 0 && pp60->tile[i] != 0x19)
        r = 1;
    return r;
}

char sub_14605(unsigned char i)
{
    char r;

    r = 0;
    if (pp60->wall[i] != 0 && pp60->wall[i] != 0x13)
        r = 1;
    return r;
}

void sub_1463D(void)
{
    k1++;
    if (k1 == 3) {
        k1 = 0;
        sub_12965();
    }
}

void sub_1465E(void)
{
    sub_146BB(tilemove[md4]);
}

void sub_1467D(void)
{
    sub_146BB(tilemove_l[md4]);
}

void sub_1469C(void)
{
    sub_146BB(tilemove_r[md4]);
}

void sub_146BB(unsigned char a)
{
    switch (a) {
    case 0:
        sub_14747();
        break;
    case 1:
        sub_12634();
        break;
    case 2:
        sub_126A1();
        break;
    case 3:
        sub_127DE();
        break;
    case 8:
        sub_1270C();
        break;
    case 9:
        sub_12776();
        break;
    case 0x1A:
        sub_11FBE();
        break;
    case 0x1B:
        sub_1207D();
        break;
    default:
        sub_1472D(a);
    }
}

void sub_1472D(unsigned char a)
{
    sub_14263(a);
    sub_1238E();
}

void sub_14747(void)
{
    unsigned char t, r;

    if (bfb0 < 8)
        r = 0;
    else {
        t = pp60->tile[bfb0 - 8];
        r = ceilpath[t];
    }
    if (!r) {
        if (st0 > 0xEB)
            r = 0x3C;
        else if (st0 > 0xD7)
            r = 0x3D;
        else if (st0 > 0xC3)
            r = 0x3E;
        else if (st0 > 0xAF)
            r = 0x3F;
    }
    sub_1472D(r);
}

void sub_147CB(void)
{
    if (cmd & 4)
        sub_12634();
    else if (cmd & 8)
        sub_126A1();
    else
        sub_146BB(g_377E[fl1]);
}

void sub_14802(void)
{
    sub_16E11(g_689C != 4 ? 3 : 0x28);
    bfb1 = bfb0;
    sub_169AA(0x27);
    sub_14263(0x0E);
    sub_1238E();
}

void sub_1483C(void)
{
    sub_12A0A();
    g_0574->spage = 1;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->dst = iobuf;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->dstw = 0x14;
    g_0574->dsth = 0x19;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_193B8(g_0574);
}

void sub_148A9(void)
{
    if (monster_cell_ix != 0xFF) {
        bf2 = monster_cell_ix - ((bf3 = monster_cell_ix >> 3) << 3);
        mon_xpos = cellxy[monster_cell_ix].x + 7;
        mon_ypos = cellxy[monster_cell_ix].y + 7;
    }
}

void sub_14906(void)
{
    kb = bfb0 - ((k2 = bfb0 >> 3) << 3);
    v6 = cellxy[bfb0].x + 7;
    vb = cellxy[bfb0].y + 0x0F;
}

void sub_1495C(unsigned char a, unsigned char b, int *p)
{
    k6++;
    if (k6 == b)
        sub_14995(a, p);
    else if (k6 > b)
        k6 = 0;
}

void sub_14995(unsigned char a, int *p)
{
    k6 = 0;
    bfx0 + 1 < a ? bfx0++ : (bfx0 = 0);
    w1 = p[bfx0];
}

void sub_149D7(void)
{
    unsigned char i;

    g_0574->spage = 0;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->dst = area1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->dstw = 0x14;
    g_0574->dsth = 1;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 1;
    sub_193B8(g_0574);
    sub_19814(0);
    sub_19410(0);
    sub_10816(lvv0, 7, 0, 7);
    sub_16130();
    sub_19410(1);
    sub_19814(1);
    while (sub_17AB4(0x19))
        ;
    while (!sub_17AB4(0x19) && !sub_175A2(0)) {
        if (sub_17AB4(0x1D) && sub_17AB4(0x21))
            for (i = 1; ref0[i * 9] != 0xFF; i++)
                ref0[i * 9] = 1;
    }
    while (sub_17AB4(0x19) || sub_175A2(0))
        ;
    g_0574->img = area1;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 1;
    g_0574->dpage = 0;
    g_0574->x = 0;
    g_0574->y = 0;
    sub_180BC(g_0574);
}

void sub_14B4E(void)
{
    register int x, y;

    if (monster_cell_ix != 0xFF) {
        x = pathspr->hx;
        y = pathspr->hy;
        cntn0 = ((mon_xpos - x) >> 4) - 1;
        cntn1 = (mon_ypos - y) >> 3;
        if (cntn0 < 0)
            cntn0 = 0;
        else if (cntn0 > 0x12)
            cntn0 = 0x12;
        if (cntn1 < 0)
            cntn1 = 0;
        else if (cntn1 > 0x16)
            cntn1 = 0x16;
    }
}

void sub_14BC6(unsigned char a)
{
    struct s_path *q;

    q = monpaths[bf0 = a];
    k3 = q->n;
    mflip = q->flip;
    pp30 = q->steps;
}

void sub_14C14(void)
{
    phase ^= 1;
    if (phase && monster_cell_ix != 0xFF) {
        monster_spr_idx = pp30[0];
        mflip ? (mon_xpos = mon_xpos + -pp30[1]) : (mon_xpos += pp30[1]);
        mon_ypos += pp30[2];
        pp30 += 3;
        !--k3 ? (bf1 = 0) : bf1++;
    }
}

void sub_14C99(void)
{
    if (phase && monster_cell_ix != 0xFF) {
        if (k3)
            sub_15003();
        else {
            bfy0 = bfy1 = bfy2 = right_shut = 1;
            if (monster_cell_ix >= 8 && !pp60->tile[monster_cell_ix - 8])
                bfy0 = 0;
            if (monster_cell_ix < 0x28 && !pp60->tile[monster_cell_ix])
                bfy1 = 0;
            if (bf2 && !*(pp60->tile + monster_cell_ix + 0x2F)) {
                bfy2 = 0;
                if (pp60->tile[monster_cell_ix - 1] == 0x0B)
                    bfy2 = 1;
            }
            if (bf2 != 7 && !pp60->wall[monster_cell_ix]) {
                right_shut = 0;
                if (pp60->tile[monster_cell_ix + 1] == 0x0B)
                    right_shut = 1;
            }
            if (bfy0 + bfy1 + bfy2 + right_shut == 4)
                sub_14FD3();
            else
                (*g_0870[bf0])();
        }
    }
}

void sub_14DBF(void)
{
    if (!bfy0)
        sub_14DFA();
    else if (!right_shut)
        sub_14F89();
    else if (!bfy2)
        sub_14F04();
    else
        sub_14E7F();
}

void sub_14DFA(void)
{
    st0 >= monodds ? sub_14BC6(1) :
    (st0 & 1) ? (bfy2 ? sub_14BC6(1) : (sub_14BC6(3), (void)0)) :
    sub_14BC6(right_shut ? 1 : 4);
}

void sub_14E44(void)
{
    if (!bfy1)
        sub_14E7F();
    else if (!bfy2)
        sub_14F04();
    else if (!right_shut)
        sub_14F89();
    else
        sub_14DFA();
}

void sub_14E7F(void)
{
    st0 >= monodds ? sub_14BC6(2) :
    (st0 & 1) ? (bfy2 ? sub_14BC6(2) : (sub_14BC6(3), (void)0)) :
    sub_14BC6(right_shut ? 2 : 4);
}

void sub_14EC9(void)
{
    if (!bfy2)
        sub_14F04();
    else if (!bfy0)
        sub_14DFA();
    else if (!bfy1)
        sub_14E7F();
    else
        sub_14F89();
}

void sub_14F04(void)
{
    st0 >= monodds ? sub_14BC6(3) :
    (st0 & 1) ? (bfy0 ? sub_14BC6(3) : (sub_14BC6(1), (void)0)) :
    sub_14BC6(bfy1 ? 3 : 2);
}

void sub_14F4E(void)
{
    if (!right_shut)
        sub_14F89();
    else if (!bfy1)
        sub_14E7F();
    else if (!bfy0)
        sub_14DFA();
    else
        sub_14F04();
}

void sub_14F89(void)
{
    st0 >= monodds ? sub_14BC6(4) :
    (st0 & 1) ? (bfy0 ? sub_14BC6(4) : (sub_14BC6(1), (void)0)) :
    sub_14BC6(bfy1 ? 4 : 2);
}

void sub_14FD3(void)
{
    unsigned char c, t;

    t = st0 & 3;
    c = ((st0 = sub_193B1()) & 1) + t + 5;
    sub_14BC6(c);
}

void sub_15003(void)
{
    if (bf1 == 5)
        (*g_085C[bf0])();
}

void sub_15025(void)
{
    monster_cell_ix -= 8;
    bf3--;
}

void sub_1503F(void)
{
    monster_cell_ix += 8;
    bf3++;
}

void sub_15059(void)
{
    monster_cell_ix--;
    bf2--;
}

void sub_1506F(void)
{
    monster_cell_ix++;
    bf2++;
}

void sub_15085(void)
{
    if (!dying_cnt) {
        g_084C = v6 - 5;
        g_084E = v6 + 6;
        g_0850 = vb - 5;
        g_0852 = vb + 5;
    }
}

void sub_150C0(void)
{
    if (!dying_cnt) {
        g_0854 = mon_xpos - 5;
        g_0856 = mon_xpos + 6;
        g_0858 = mon_ypos - 5;
        g_085A = mon_ypos + 5;
    }
}

void sub_150FB(void)
{
    if (monster_cell_ix != 0xFF && !dying_cnt && !balldead && fl1 != 0x30) {
        if (g_0854 > g_084E)
            monster_caught_flag = 0;
        else if (g_084C > g_0856)
            monster_caught_flag = 0;
        else if (g_0858 > g_0852)
            monster_caught_flag = 0;
        else if (g_0850 > g_085A)
            monster_caught_flag = 0;
        else {
            monster_caught_flag = 1;
            sub_16E11(g_689C != 4 ? 3 : 0x0D);
        }
    }
}

void sub_15181(int a, int b)
{
    g_0574->spage = a;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->dpage = b;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_193C8(g_0574);
}

void sub_151D8(void)
{
    g_0574->img = (unsigned char *)iobuf + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dst = tablez0;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->dstw = 3;
    g_0574->dsth = 2;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 3;
    g_0574->ch = 2;
    sub_180AC(g_0574);
    g_0574->sx = 4;
    g_0574->dst = arr0;
    sub_180AC(g_0574);
    g_0574->sx = 0;
    g_0574->sy = 8;
    g_0574->dst = tablez1;
    g_0574->dstw = 1;
    g_0574->dsth = 4;
    g_0574->cw = 1;
    g_0574->ch = 4;
    sub_180AC(g_0574);
    g_0574->sy = 3;
    g_0574->dst = tablez2;
    sub_180AC(g_0574);
    g_0574->sx = 0;
    g_0574->sy = 0x0D;
    g_0574->dst = tablel2;
    g_0574->dstw = 6;
    g_0574->dsth = 2;
    g_0574->cw = 6;
    g_0574->ch = 2;
    sub_180AC(g_0574);
    g_0574->sy = 0x11;
    g_0574->dst = taba0;
    sub_180AC(g_0574);
    g_0574->sy = 0x15;
    g_0574->dst = tablel0;
    sub_180AC(g_0574);
}

void sub_1535E(void)
{
    g_0574->c0 = 0;
    g_0574->c1 = 0;
    g_0574->c2 = 0;
    g_0574->c3 = 0;
    OBJ(blt_savel3)->spage = 1;
    OBJ(blt_savel3)->dst = tablel3;
    OBJ(blt_savel3)->x = 0;
    OBJ(blt_savel3)->y = 0;
    OBJ(blt_savel3)->dstw = 4;
    OBJ(blt_savel3)->dsth = 4;
    OBJ(blt_savel3)->mode = BLT_COPY;
    OBJ(blt_savearea)->spage = 1;
    OBJ(blt_savearea)->dst = area0;
    OBJ(blt_savearea)->x = 0;
    OBJ(blt_savearea)->y = 0;
    OBJ(blt_savearea)->dstw = 4;
    OBJ(blt_savearea)->dsth = 4;
    OBJ(blt_savearea)->mode = BLT_COPY;
    OBJ(blt_rest71)->sx = 0;
    OBJ(blt_rest71)->sy = 0;
    OBJ(blt_rest71)->w = 1;
    OBJ(blt_rest71)->h = 4;
    OBJ(blt_rest71)->dpage = 1;
    OBJ(blt_rest71)->mode = BLT_COPY;
    OBJ(blt_rest71)->cw = 1;
    OBJ(blt_rest71)->ch = 4;
    OBJ(blt_rest70)->sx = 0;
    OBJ(blt_rest70)->sy = 0;
    OBJ(blt_rest70)->w = 3;
    OBJ(blt_rest70)->h = 2;
    OBJ(blt_rest70)->dpage = 1;
    OBJ(blt_rest70)->mode = BLT_COPY;
    OBJ(blt_rest70)->cw = 2;
    OBJ(blt_rest70)->ch = 2;
    OBJ(blt_restl3)->img = tablel3;
    OBJ(blt_restl3)->sx = 0;
    OBJ(blt_restl3)->sy = 0;
    OBJ(blt_restl3)->w = 4;
    OBJ(blt_restl3)->h = 4;
    OBJ(blt_restl3)->dpage = 1;
    OBJ(blt_restl3)->mode = BLT_COPY;
    OBJ(blt_restarea)->img = area0;
    OBJ(blt_restarea)->sx = 0;
    OBJ(blt_restarea)->sy = 0;
    OBJ(blt_restarea)->w = 4;
    OBJ(blt_restarea)->h = 4;
    OBJ(blt_restarea)->dpage = 1;
    OBJ(blt_restarea)->mode = BLT_COPY;
    g_08C8->img = iobuf;
    g_08C8->w = 0x14;
    g_08C8->h = 0x19;
    g_08C8->dst = tablel1;
    g_08C8->x = 0;
    g_08C8->y = 0;
    g_08C8->dstw = 3;
    g_08C8->dsth = 4;
    g_08C8->mode = BLT_COPY;
    g_08C8->cw = 1;
    g_08C8->ch = 4;
    g_08CC->sx = 0;
    g_08CC->sy = 0;
    g_08CC->h = 4;
    g_08CC->dst = tablel1;
    g_08CC->dpage = 1;
    g_08CC->dstw = 3;
    g_08CC->dsth = 4;
    g_08CC->cw = 1;
    g_08CC->ch = 4;
    blt_save71->spage = 1;
    blt_save71->x = 0;
    blt_save71->y = 0;
    blt_save71->dstw = 1;
    blt_save71->dsth = 4;
    blt_save71->mode = BLT_COPY;
    blt_save71->cw = 1;
    blt_save71->ch = 4;
    g_08D4->img = iobuf;
    g_08D4->w = 0x14;
    g_08D4->h = 0x19;
    g_08D4->dpage = 1;
    g_08D4->cw = 2;
    g_08D4->ch = 2;
    g_08D8->img = iobuf;
    g_08D8->w = 0x14;
    g_08D8->h = 0x19;
    g_08D8->dst = tablel1;
    g_08D8->x = 0;
    g_08D8->y = 0;
    g_08D8->dstw = 3;
    g_08D8->dsth = 4;
    g_08D8->mode = BLT_COPY;
    g_08D8->cw = 3;
    g_08D8->ch = 2;
    g_08DC->sx = 0;
    g_08DC->sy = 0;
    g_08DC->w = 3;
    g_08DC->dpage = 1;
    g_08DC->dst = tablel1;
    g_08DC->dstw = 3;
    g_08DC->dsth = 4;
    g_08DC->cw = 3;
    g_08DC->ch = 2;
    blt_save70->spage = 1;
    blt_save70->x = 0;
    blt_save70->y = 0;
    blt_save70->dstw = 3;
    blt_save70->dsth = 2;
    blt_save70->cw = 3;
    blt_save70->ch = 2;
    OBJ(g_08E4)->img = iobuf;
    OBJ(g_08E4)->w = 0x14;
    OBJ(g_08E4)->h = 0x19;
    OBJ(g_08E4)->dpage = 1;
    OBJ(g_08E4)->mode = BLT_COPY;
    OBJ(g_08E4)->ch = 2;
}

void sub_15681(void)
{
    long n;
    unsigned char i;
    register int fd;

    sub_17307(gamefiles);
    linku0 = iobuf;
    fd = sub_1736F(3, 4);
    n = sub_1745E(fd, linku0, gamefiles[3].size, 0);
    sub_17319(fd);
    sub_17B5A(linku0, n, 0x7D63L);
    if (g_541D == 1) {
        gvi0 = (struct s_pal *)linku0;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_071E[i];
    }
    sub_13467();
    g_0574->img = linku0 + 0x63;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 0x14;
    g_0574->h = 0x19;
    g_0574->dpage = 1;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 0x14;
    g_0574->ch = 0x19;
    sub_180BC(g_0574);
    sub_17B93(linku0, 0);
    sub_17BCA(0);
    sub_17BDD(1);
    sub_19864();
    g_0574->dpage = 0;
    g_0574->cw = 1;
    g_0574->ch = 2;
    sub_157E1();
}

void sub_157E1(void)
{
    unsigned char i, pos;
    char *save;
    unsigned char j, ch, found, k;

    sub_19410(0);
    found = 0;
    for (i = 0; i < 7; i++) {
        recptr = &g_08F0[i];
        if (recptr->score < lvv0 && !found) {
            found = 1;
            pos = i;
            save = g_08F0[6].name;
            for (k = 6; k > i; k--) {
                g_08F0[k].name = g_08F0[k - 1].name;
                g_08F0[k].score = g_08F0[k - 1].score;
            }
            recptr->name = save;
            for (k = 0; k < 8; k++)
                recptr->name[k] = 'A';
            recptr->score = lvv0;
        }
        linku1->y = (i << 4) + 0x41;
        for (j = 0; j < 8; j++) {
            if ((ch = recptr->name[j]) == '.')
                ch = (found && pos == i) ? 0x5B : 0x20;
            linku1->spr = ch + 0x175;
            linku1->x = j << 4;
            if (ch != ' ')
                sub_1942A(blk0);
        }
        sub_1603D(recptr->score, 7, 0xB0, (i << 4) + 0x41);
    }
    if (found)
        sub_159D3(pos);
    else
        sub_1328F();
    sub_19410(1);
}

void sub_159D3(unsigned char row)
{
    unsigned char key, pos, blink;
    int ch;

    pos = 0;
    recptr = &g_08F0[row];
    ch = 0x1B6;
    recptr->name[pos] = 'A';
    g_0574->x = pos;
    g_0574->y = (row << 1) + 8;
    sub_15FDB((row << 4) + 0x41, pos, ch, 1);
    while (((key = sub_175A2(0)) & 0x10) != 0x10) {
        if ((key & 1) && ch > 0x1AC) {
            ch--;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sub_15FDB((row << 4) + 0x41, pos, ch, 1);
        } else if ((key & 2) && ch < 0x1D0) {
            ch++;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sub_15FDB((row << 4) + 0x41, pos, ch, 1);
        } else if ((key & 4) && pos != 0) {
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            pos--;
            ch = (unsigned char)recptr->name[pos];
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sub_1942A(blk0);
            sub_15FDB((row << 4) + 0x41, pos, ch, 0);
        } else if ((key & 8) && pos < 7) {
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            pos++;
            ch = (unsigned char)recptr->name[pos];
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sub_1942A(blk0);
            sub_15FDB((row << 4) + 0x41, pos, ch, 0);
        } else {
            blink++;
            if (blink & 8)
                sub_17B4A(g_0574);
            else
                sub_1942A(blk0);
            sub_105E7(1);
        }
    }
    sub_1942A(blk0);
}
