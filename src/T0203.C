/* target: T0203 */
/* opts: -mc -G -O -N -Z */
#include "bumpy.h"
#include <stdlib.h>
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

struct fileent levelfiles[10] = {
    { "D1.PAV", 'b', 0, 0x7806L },
    { "D1.DEC", 'b', 0, 0x2F96L },
    { "SPRITE  .BIN", 'a', 0, 0xBB8L },
    { "GRILLE  .VEC", 'a', 0, 0x7D63L },
    { "DDFNT2  .CAR", 'a', 0, 0x7C3L },
    { "BUMPYOBJ.VEC", 'a', 0, 0x7D63L },
    { "BUMPYSPR.BIN", 'a', 0, 0x80E8L },
    { "GRILLOBJ.VEC", 'a', 0, 0x7D63L },
    { "D1.BUM", 'b', 0, 0xB60L },
    { "FLECHE.BIN", 'a', 0, 0x898L }
};

/* three tables of 96 (x, y) points: T0BF9 reads cellxy and g_03F4 by name (the first link) */
struct s_pt g_00F4[96] = {
    0x0000, 0x0018, 0x0028, 0x0018, 0x0050, 0x0018, 0x0078, 0x0018,
    0x00A0, 0x0018, 0x00C8, 0x0018, 0x00F0, 0x0018, 0x0118, 0x0018,
    0x0000, 0x0038, 0x0028, 0x0038, 0x0050, 0x0038, 0x0078, 0x0038,
    0x00A0, 0x0038, 0x00C8, 0x0038, 0x00F0, 0x0038, 0x0118, 0x0038,
    0x0000, 0x0058, 0x0028, 0x0058, 0x0050, 0x0058, 0x0078, 0x0058,
    0x00A0, 0x0058, 0x00C8, 0x0058, 0x00F0, 0x0058, 0x0118, 0x0058,
    0x0000, 0x0078, 0x0028, 0x0078, 0x0050, 0x0078, 0x0078, 0x0078,
    0x00A0, 0x0078, 0x00C8, 0x0078, 0x00F0, 0x0078, 0x0118, 0x0078,
    0x0000, 0x0098, 0x0028, 0x0098, 0x0050, 0x0098, 0x0078, 0x0098,
    0x00A0, 0x0098, 0x00C8, 0x0098, 0x00F0, 0x0098, 0x0118, 0x0098,
    0x0000, 0x00B8, 0x0028, 0x00B8, 0x0050, 0x00B8, 0x0078, 0x00B8,
    0x00A0, 0x00B8, 0x00C8, 0x00B8, 0x00F0, 0x00B8, 0x0118, 0x00B8,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_pt cellxy[96] = {
    0x0008, 0x0008, 0x0030, 0x0008, 0x0058, 0x0008, 0x0080, 0x0008,
    0x00A8, 0x0008, 0x00D0, 0x0008, 0x00F8, 0x0008, 0x0120, 0x0008,
    0x0008, 0x0028, 0x0030, 0x0028, 0x0058, 0x0028, 0x0080, 0x0028,
    0x00A8, 0x0028, 0x00D0, 0x0028, 0x00F8, 0x0028, 0x0120, 0x0028,
    0x0008, 0x0048, 0x0030, 0x0048, 0x0058, 0x0048, 0x0080, 0x0048,
    0x00A8, 0x0048, 0x00D0, 0x0048, 0x00F8, 0x0048, 0x0120, 0x0048,
    0x0008, 0x0068, 0x0030, 0x0068, 0x0058, 0x0068, 0x0080, 0x0068,
    0x00A8, 0x0068, 0x00D0, 0x0068, 0x00F8, 0x0068, 0x0120, 0x0068,
    0x0008, 0x0088, 0x0030, 0x0088, 0x0058, 0x0088, 0x0080, 0x0088,
    0x00A8, 0x0088, 0x00D0, 0x0088, 0x00F8, 0x0088, 0x0120, 0x0088,
    0x0008, 0x00A8, 0x0030, 0x00A8, 0x0058, 0x00A8, 0x0080, 0x00A8,
    0x00A8, 0x00A8, 0x00D0, 0x00A8, 0x00F8, 0x00A8, 0x0120, 0x00A8,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_pt g_03F4[96] = {
    0x0020, 0x0000, 0x0048, 0x0000, 0x0070, 0x0000, 0x0098, 0x0000,
    0x00C0, 0x0000, 0x00E8, 0x0000, 0x0110, 0x0000, 0x0138, 0x0000,
    0x0020, 0x0020, 0x0048, 0x0020, 0x0070, 0x0020, 0x0098, 0x0020,
    0x00C0, 0x0020, 0x00E8, 0x0020, 0x0110, 0x0020, 0x0138, 0x0020,
    0x0020, 0x0040, 0x0048, 0x0040, 0x0070, 0x0040, 0x0098, 0x0040,
    0x00C0, 0x0040, 0x00E8, 0x0040, 0x0110, 0x0040, 0x0138, 0x0040,
    0x0020, 0x0060, 0x0048, 0x0060, 0x0070, 0x0060, 0x0098, 0x0060,
    0x00C0, 0x0060, 0x00E8, 0x0060, 0x0110, 0x0060, 0x0138, 0x0060,
    0x0020, 0x0080, 0x0048, 0x0080, 0x0070, 0x0080, 0x0098, 0x0080,
    0x00C0, 0x0080, 0x00E8, 0x0080, 0x0110, 0x0080, 0x0138, 0x0080,
    0x0020, 0x00A0, 0x0048, 0x00A0, 0x0070, 0x00A0, 0x0098, 0x00A0,
    0x00C0, 0x00A0, 0x00E8, 0x00A0, 0x0110, 0x00A0, 0x0138, 0x00A0,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_obj *g_0574 = &blitdesc;
unsigned g_0578[16] = {
    0x0000, 0x0300, 0x0006, 0x0420, 0x0444, 0x0066, 0x0606, 0x0440, 0x0660, 0x0404, 0x0044, 0x0222, 0x0040, 0x0004, 0x0050, 0x0777
};

/* _BSS, DS:6BBA-75ED, in address order.  No original names are known (no
   sibling build), so every name here is chosen: Turbo C emits _BSS in order of
   a key of the name (profiles/borland-tc101/bssorder.py), and the letter
   before each trailing digit is picked to make that order the address order.
   The gap/spare/unused arrays are spans no code in this file touches; their
   sizes come from the gaps between referenced labels. */
unsigned char flg0;                     /* DS:6BBA, name chosen */
unsigned char flga0;                    /* DS:6BBB, name chosen */
int countr0;                            /* DS:6BBC, name chosen */
int counts0;                            /* DS:6BBE, name chosen */
int countt0;                            /* DS:6BC0, name chosen */
int countu0;                            /* DS:6BC2, name chosen */
unsigned char rowcnt0;                  /* DS:6BC4, name chosen */
unsigned char flag0;                    /* DS:6BC5, name chosen */
unsigned char flag1;                    /* DS:6BC6, name chosen */
unsigned char ncolsv0;                  /* DS:6BC7, name chosen */
unsigned char flag2;                    /* DS:6BC8, name chosen */
unsigned char flgh0;                    /* DS:6BC9, name chosen */
struct s_32C *curlvl10;              /* DS:6BCA, name chosen */
int county0;                            /* DS:6BCE, name chosen */
int value70;                            /* DS:6BD0, name chosen */
struct s_32C *boardsr0;              /* DS:6BD2, name chosen */
int ctr0;                               /* DS:6BD6, name chosen */
int value80;                            /* DS:6BD8, name chosen */
int value90;                            /* DS:6BDA, name chosen */
int value91;                            /* DS:6BDC, name chosen */
unsigned char flagc0;                   /* DS:6BDE, name chosen */
unsigned char flagd0;                   /* DS:6BDF, name chosen */
int ctrm0;                              /* DS:6BE0, name chosen */
int ctrn0;                              /* DS:6BE2, name chosen */
char *cmdarg60;                     /* DS:6BE4, name chosen */
void *decbuf60;                     /* DS:6BE8, name chosen */
unsigned char state0;                   /* DS:6BEC, name chosen */
char spare0[5];                         /* DS:6BED, name chosen */
struct s_A0D8 *bumtab80;               /* DS:6BF2, name chosen */
unsigned char flagh0;                   /* DS:6BF6, name chosen */
int ctrq0;                              /* DS:6BF8, name chosen */
char sparea0[44];                       /* DS:6BFA, name chosen */
unsigned char flagk0;                   /* DS:6C26, name chosen */
char spareb0[5];                        /* DS:6C27, name chosen */
void *fleche0;                      /* DS:6C2C, name chosen */
void *blitbuf0;                     /* DS:6C30, name chosen */
unsigned char flagv0;                   /* DS:6C34, name chosen */
char gapa0[9];                          /* DS:6C35, name chosen */
int numa0;                              /* DS:6C3E, name chosen */
int numb0;                              /* DS:6C40, name chosen */
struct s_pal pals;                    /* DS:6C42, name chosen */
char gapf0[0x301];                      /* DS:6CA5, name chosen */
void *pave0;                        /* DS:6FA6, name chosen */
unsigned char stateu0;                  /* DS:6FAA, name chosen */
char gap0;                              /* DS:6FAB, name chosen */
char glyphsp0[0x364];                   /* DS:6FAC, name chosen */
int lvlno80;                            /* DS:7310, name chosen */
unsigned char statex0;                  /* DS:7312, name chosen */
char sparex0;                           /* DS:7313, name chosen */
unsigned char statex1;                  /* DS:7314, name chosen */
int limit;                              /* DS:7316, name chosen */
char unused00[3];                       /* DS:7318, name chosen */
unsigned char flagaz0;                  /* DS:731B, name chosen */
char gapj0[0x34];                       /* DS:731C, name chosen */
struct s_obj blitdesc;                    /* DS:7350, name chosen */
char unused10[0x154];                   /* DS:7376, name chosen */
char gapk0[0x2A];                       /* DS:74CA, name chosen */
char gapk1[0xD2];                       /* DS:74F4, name chosen */
unsigned char statez0;                  /* DS:75C6, name chosen */
int value0;                             /* DS:75C8, name chosen */
char gapo0[4];                          /* DS:75CA, name chosen */
unsigned char stateav0;                 /* DS:75CE, name chosen */
unsigned char levdone;                  /* DS:75CF, name chosen */
struct s_A0D8 *cur_bum;                /* DS:75D0, name chosen */
char areaa0[6];                         /* DS:75D4, name chosen */
void *fntmem;                       /* DS:75DA, name chosen */
void *bumbufv0;                     /* DS:75DE, name chosen */
unsigned char bflag0;                   /* DS:75E2, name chosen */
char unused0[7];                        /* DS:75E3, name chosen */
unsigned char flag00;                   /* DS:75EA, name chosen */
unsigned char col_r;                    /* DS:75EB, name chosen */
unsigned char col_g;                    /* DS:75EC, name chosen */
unsigned char col_b;                    /* DS:75ED, name chosen */
unsigned char unusedea[0x32C];               /* DS:75EE-7919: nothing references it, but the space is there (the first link); owner T0203 by convention, could equally be the start of T0BF9; name chosen to sort last (bssnames.py) */

void sub_17120();
void sub_1535E(void), sub_16DE3(void), sub_10C18(void);
void sub_17BA7(void), sub_17A77(void), sub_17DB9(void);
void sub_17CDE(void), sub_1798A(void), sub_17532(void), sub_1927C(void);
void sub_17BD7(void), sub_197A4(void), sub_197F1(void);
void sub_19424(void), sub_19406(int, int, int, int), sub_19410(int);
/* Disk-check callback for sub_172EF: always ready. */
 void sub_106A9(void);
void sub_108D1(unsigned *);
void sub_107F0(char *, int, int);
/* Copy the level's palette words into g_0578, swapping their bytes. */
void sub_1063B(void);
/* Allocate the game buffers; returns 0xFF if any allocation fails. */
unsigned char sub_10416(void);
/* One-time start-up: graphics, input, file table, then zero the game state
   and point curlvl10/cur_bum at the first level. */
void sub_10282(void), sub_10A07(void), sub_10258(void), sub_10569(void), sub_103EA(void);

/* main: allocate, initialise, load fonts, run the game, free and exit. */
void main(char argc, char * *argv)
{
    if (argc == 1 && !sub_10416()) {
        cmdarg60 = argv[1];
        sub_10282();
        sub_17BA7();
        sub_10A07();
        sub_10258();
        sub_10569();
        sub_17A77();
        sub_17DB9();
        sub_17120(3);
        exit(0);
    }
}

/* Game loop: run sub_10C18 until both gvr0 and balldead are clear. */
void sub_10258(void)
{
    world_id = 1;
    sub_1535E();
    sub_16DE3();
    do {
        sub_10C18();
    } while (gvr0 != 0 || balldead != 0);
}

void sub_10282(void)
{
    sub_172EF(sub_10698, sub_106A9);
    sub_17BAD(glyphsp0);
    sub_17CDE();
    sub_1798A();
    sub_17532();
    sub_1927C();
    sub_17563(0, g_4CD0);
    sub_17BD7();
    sub_197A4();
    sub_17BBD(2);
    sub_197F1();
    sub_19821(0, 0, 319, 199);
    sub_19814(1);
    sub_197C5(14, 1);
    sub_17307(levelfiles);
    statex1 = flgh0 = statex0 = lvlno80 = state0 = 0;
    stateav0 = col_r = col_g = col_b = flg0 = flagaz0 = 0;
    value0 = numa0 = numb0 = countt0 = countu0 = flag2 = flagv0 = 0;
    flag0 = 1;
    rowcnt0 = 20;
    bflag0 = stateu0 = 0;
    flag1 = flagd0 = statez0 = levdone = 0;
    countr0 = counts0 = ctrq0 = 0;
    county0 = ctr0 = 0;
    value70 = value91 = 0;
    value80 = value90 = 0;
    flagk0 = flagh0 = 1;
    ctrm0 = ctrn0 = 0;
    limit = 108;
    flagc0 = flga0 = 0;
    ncolsv0 = 9;
    flag00 = 0;
    curlvl10 = &boardsr0[lvlno80];
    cur_bum = &bumtab80[lvlno80];
    sub_103EA();
}

/* Set the full-screen clip window. */
void sub_103EA(void)
{
    sub_19424();
    sub_19406(0, 0, 319, 199);
    sub_19410(1);
}

unsigned char sub_10416(void)
{
    unsigned char err = 0;

    fntmem = sub_1808E(1987L, 1);
    fleche0 = sub_1808E(2200L, 1);
    if ((pave0 = sub_1808E(30726L, 1)) == 0)
        err = 0xFF;
    if (!err)
        if ((gvu0 = sub_1808E(0x15C70L, 1)) == 0)
            err = 0xFF;
    if (!err) {
        if ((decbuf60 = sub_1808E(12182L, 1)) == 0)
            err = 0xFF;
        else
            boardsr0 = (struct s_32C *)((char *)decbuf60 + 2);
    }
    if (!err)
        if ((blitbuf0 = sub_1808E(1280L, 1)) == 0)
            err = 0xFF;
    if (!err)
        if ((iobuf = sub_1808E(32099L, 1)) == 0)
            err = 0xFF;
    if (!err) {
        if ((bumbufv0 = sub_1808E(2912L, 1)) == 0)
            err = 0xFF;
        else
            bumtab80 = (struct s_A0D8 *)((char *)bumbufv0 + 2);
    }
    return err;
}

/* Free the buffers sub_10416 allocated. */
void sub_10569(void)
{
    sub_1809E(bumbufv0);
    sub_1809E(iobuf);
    sub_1809E(blitbuf0);
    sub_1809E(decbuf60);
    sub_1809E(gvu0);
    sub_1809E(pave0);
    sub_1809E(fleche0);
    sub_1809E(fntmem);
}

/* Call sub_19864 n times. */
void sub_105E7(unsigned char n)
{
    while (n--)
        sub_19864();
}

/* Load the current level's 16-colour palette once, then apply g_0578. */
void sub_10604(void)
{
    if (!levdone && curlvl10->w[14] != 0)
        sub_1063B();
    else
        levdone = 1;
    sub_108D1(g_0578);
}

void sub_193B8(void *), sub_180BC(void *);
void sub_19837(int, int), sub_19804(char *);
void sub_107AD(char *, unsigned char, unsigned char);

void sub_1063B(void)
{
    unsigned char i;
    unsigned v, lo, hi;

    for (i = 0; i < 16; i++) {
        v = curlvl10->w[i];
        lo = (v & 0xFF) << 8;
        hi = (v & 0xFF00) >> 8;
        g_0578[i] = lo | hi;
    }
}

int sub_10698(void)
{
    return 1;
}

/* Disk-swap prompt: save 20 lines to blitbuf0, show the message, wait for
   a key, restore the lines and wait for the key to be released. */
void sub_106A9(void)
{
    sub_19814(0);
    g_0574->spage = 0;
    g_0574->sx = 0;
    g_0574->sy = 20;
    g_0574->dst = blitbuf0;
    g_0574->x = 0;
    g_0574->y = 0;
    g_0574->dstw = 20;
    g_0574->dsth = 1;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 20;
    g_0574->ch = 1;
    sub_193B8(g_0574);
    sub_107AD("INSERT THE OTHER DISK AND PRESS A KEY !", 3, 20);
    cmd = 0;
    while (!cmd)
        sub_11DDE();
    g_0574->img = blitbuf0;
    g_0574->sx = 0;
    g_0574->sy = 0;
    g_0574->w = 20;
    g_0574->h = 1;
    g_0574->dpage = 0;
    g_0574->x = 0;
    g_0574->y = 20;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 20;
    g_0574->ch = 1;
    sub_180BC(g_0574);
    while (cmd != 0) {
        cmd = 0;
        sub_11DDE();
    }
}

/* Draw s at text cell (x, y), 8x8 cells. */
void sub_107AD(char *s, unsigned char x, unsigned char y)
{
    int px, py;

    px = x * 8;
    py = y * 8 + 7;
    sub_19837(px, py);
    sub_19804(s);
}

/* Draw s at pixel (x, y). */
void sub_107F0(char *s, int x, int y)
{
    sub_19837(x, y);
    sub_19804(s);
}

/* Draw n right-aligned in `digits` columns at (x, y); at most 7 digits. */
void sub_10816(unsigned long n, unsigned char digits, int x, int y)
{
    char c;
    char buf[9];
    unsigned char i;

    if (digits <= 7) {
        for (i = 0; i <= digits; buf[i++] = ' ')
            ;
        buf[digits] = 0;
        while (digits-- > 0) {
            c = n;
            c -= (n /= 10) * 10;
            buf[digits] = c + '0';
        }
        sub_107F0(buf, x, y);
    } else {
        sub_107F0("OVER FLOW !", x, y);
    }
}

/* Set the palette from 16 0x0RGB words (r, g, b nibbles). */
void sub_108D1(unsigned *pal)
{
    struct s_pal *p = &pals;
    unsigned char j, i, r, g, b;

    if (g_541D == 1) {
        gvi0 = &pals;
        for (i = 0; i < 16; i++)
            gvi0->map[i] = g_070E[i];
    } else {
        for (j = 0; j < 16; j++) {
            r = pal[j] >> 8;
            g = (pal[j] - (col_r << 8)) >> 4;
            b = pal[j] - ((col_r << 8) + (col_g << 4));
            p->rgb[j][0] = r << 3;
            p->rgb[j][1] = g << 3;
            p->rgb[j][2] = b << 3;
        }
    }
    sub_17B93(&pals, 0);
    sub_17BCA(0);
    sub_19864();
}

void sub_197D5(void *), sub_193D8(void *);

/* Load DDFNT2.CAR and FLECHE.BIN (file table entries 4 and 9). */
void sub_10A07(void)
{
    int h;

    h = sub_1736F(4, 4);
    sub_1745E(h, fntmem, levelfiles[4].size, 0);
    sub_17319(h);
    sub_197D5(fntmem);
    h = sub_1736F(9, 4);
    sub_1745E(h, fleche0, levelfiles[9].size, 0);
    sub_17319(h);
    sub_193D8(fleche0);
}

/* Draw the tile(s) of level cell (b, c) from the D1.PAV tile sheet. */
void sub_10A90(unsigned char a, int b, int c, int d)
{
    unsigned char end, k;
    int row, col;

    g_0574->img = (char *)pave0 + 6;
    g_0574->w = 20;
    g_0574->h = 24;
    g_0574->dpage = d;
    g_0574->mode = BLT_MASK;
    g_0574->cw = 1;
    if (c == 24)
        g_0574->ch = 1;
    else
        g_0574->ch = 2;
    if (a > 240) {
        k = 1;
        end = 251 - a;
    } else {
        k = 0;
        end = 1;
    }
    for (; k < end; k++) {
        a = curlvl10->m[b][c >> 1][k] - 1;
        row = a / 20 * 2;
        col = a - row * 10;
        g_0574->sx = col;
        g_0574->sy = row;
        g_0574->x = b;
        g_0574->y = c;
        sub_180BC(g_0574);
    }
}

/* Blit through g_0574 at (x, y), f0E = d (sub_17B4A). */
void sub_10B88(int x, int y, int d)
{
    g_0574->dpage = d;
    g_0574->x = x;
    g_0574->y = y;
    g_0574->mode = BLT_COPY;
    g_0574->cw = 1;
    if (y == 24)
        g_0574->ch = 1;
    else
        g_0574->ch = 2;
    g_0574->c0 = 0;
    g_0574->c1 = 0;
    g_0574->c2 = 0;
    g_0574->c3 = 0;
    sub_17B4A(g_0574);
}
