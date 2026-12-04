/* game.h: the game: the C files' functions and data. */
#ifndef GAME_H
#define GAME_H

struct s_path;
struct s_32C;
struct s_A0D8;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_xyz;

/* T0203.C: three tables of 96 (x, y) points */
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
extern struct fileent levelfiles[10];
extern struct s_pt g_00F4[96];
extern struct s_pt cellxy[96];
extern struct s_pt g_03F4[96];
extern struct s_obj *g_0574;
extern unsigned g_0578[16];
extern struct s_obj blitdesc;

/* T0BF9.C */
void sub_1238E(void);
char sub_122FC(void);
void sub_12965(void);
void sub_12A78(void);
void sub_131DE(void);
void sub_132B0(void);
void sub_13A88(void);
void sub_14263(unsigned char a);
void sub_1431B(void);
void sub_14361(void);
void sub_14398(void);
void sub_143B5(void);
void sub_143D2(void);
void sub_143EF(void);
void sub_1440C(void);
void sub_14454(void);
void sub_1448A(void);
void sub_144C0(void);
void sub_14532(void);
void sub_146BB(unsigned char a);
void sub_11349(void);
void sub_14906(void);
void sub_1270C(void);
void sub_12776(void);
void sub_1250A(void);
void sub_127DE(void);
void sub_128E0(void);
void sub_11473(void);
void sub_11BD7(void);
void sub_12138(void);
void sub_121E7(void);
void sub_1253F(void);
void sub_12634(void);
void sub_126A1(void);
void sub_12810(void);
void sub_1495C(unsigned char a, unsigned char b, int *p);
void sub_14995(unsigned char a, int *p);
void sub_14BC6(unsigned char a);
void sub_14DFA(void);
void sub_14E7F(void);
void sub_14F04(void);
void sub_14F89(void);
char sub_145CF(unsigned char i);
char sub_14605(unsigned char i);
void sub_145A0(unsigned char a);
void sub_1236F(void);
void sub_14305(void);
void sub_119E4(void);
void sub_11CB2(void);
void sub_1138C(void);
extern struct s_obj *blt_restarea;
extern struct s_obj *g_08E4;
extern struct s_obj *g_08D8;
extern struct s_obj *g_08DC;
void sub_1483C(void);
extern unsigned char g_064A[16];
extern unsigned char *g_075E[3];
extern unsigned char *g_06E6[10];
void sub_13C4F(void);
void sub_13AB2(void);
void sub_13B0F(void);
void sub_13B6C(void);
void sub_13BC9(void);
unsigned char sub_13CF7(void);
extern unsigned char g_065A[140];
extern int g_073E[16];
extern unsigned char g_119A;
extern unsigned char *g_10C8[9];
extern int *g_10EC[10];
void sub_14015(void);
void sub_133C5(void);
void sub_12EF8(void);
unsigned char sub_135A5(void);
void sub_10F7A(void);
void sub_13852(void);
void sub_111EB(void);
void sub_10BF9(void);
void sub_15181(int a, int b);
void sub_113B2(void);
void sub_11C41(void);
void sub_119A1(void);
void sub_14B4E(void);
void sub_113DF(void);
void sub_14C14(void);
void sub_114E4(void);
void sub_115A1(void);
void sub_11A20(void);
void sub_1165E(void);
void sub_117C7(void);
void sub_15085(void);
void sub_150C0(void);
void sub_11A67(void);
void sub_11B2B(void);
void sub_11CEA(void);
void sub_11D26(void);
void sub_14C99(void);
void sub_150FB(void);
void sub_1233A(void);
void sub_149D7(void);
unsigned char sub_13E8A(void);
void sub_13ED4(void);
void sub_10D9D(void);
void sub_12D14(void);
void sub_159D3(unsigned char row);
void sub_15681(void);
void sub_1328F(void);
extern void (*g_0870[11])(void);
void sub_14FD3(void);
void sub_15003(void);
extern struct s_obj *g_08D4;
extern struct s_obj *blt_save70;
void sub_13467(void);
extern struct s_obj *g_08C8;
extern struct s_obj *g_08CC;
extern struct s_obj *blt_save71;
extern unsigned char g_063A[16];
void sub_130DD(void);
extern unsigned char g_071E[16];
void sub_157E1(void);
extern int g_1114[67];
void sub_13DFD(void);
void sub_13E74(void);
extern int g_119C;
extern struct s_obj *blt_rest70;
void sub_12FAC(void);
void sub_151D8(void);
void sub_11E02(void);
void sub_1228D(void);
void sub_11DDE(void);
void sub_148A9(void);
void sub_11FBE(void);
void sub_1207D(void);
extern struct s_obj *blt_rest71;
extern struct s_obj *blt_restl3;
extern void (*g_07CA[65])(void);
void sub_121BB(void);
void sub_12261(void);
void sub_1472D(unsigned char a);
extern struct s_obj *blt_savel3;
extern struct s_obj *blt_savearea;
extern unsigned char g_0886[50];
void sub_14747(void);
void sub_12A0A(void);
void sub_142D9(void);
void sub_1463D(void);
void sub_1465E(void);
void sub_13C26(void);
void sub_11F03(void);
void sub_11F7F(void);
void sub_1467D(void);
void sub_1469C(void);
void sub_147CB(void);
void sub_14802(void);
void sub_129A6(void);
void sub_13C9D(void);
void sub_1450C(void);
void sub_1457A(void);
extern void (*g_085C[10])(void);
void sub_11E3D(void);
void sub_11E5E(void);
void sub_11E90(void);
void sub_11EC2(void);
void sub_11F3E(void);
void sub_122B0(void);
void sub_122C1(void);
void sub_122D2(void);
void sub_123B6(void);
void sub_12423(void);
void sub_12470(void);
void sub_1248E(void);
void sub_124D7(void);
void sub_125AD(void);
void sub_128F9(void);
void sub_14344(void);
void sub_14437(void);
void sub_14DBF(void);
void sub_14E44(void);
void sub_14EC9(void);
void sub_14F4E(void);
void sub_15025(void);
void sub_1503F(void);
void sub_15059(void);
void sub_1506F(void);
extern unsigned char x90;  /* DS:791A, name chosen */
extern char skipb0[1];  /* DS:791B, name chosen */
extern int pos0;  /* DS:791C, name chosen */
extern int pos1;  /* DS:791E, name chosen */
extern unsigned char monodds;  /* DS:7920: the monster keeps its direction while the frame's random byte >= this (s_A0D8.monturn); key fitted with bssorder.py --fit */
extern unsigned char md1;  /* DS:7921, name chosen */
extern unsigned char md2;  /* DS:7922, name chosen */
extern unsigned char md3;  /* DS:7923, name chosen */
extern unsigned char md4;  /* DS:7924, name chosen */
extern char pd0[1];  /* DS:7925, name chosen */
extern void *glb0;  /* DS:7926, name chosen */
extern unsigned char fl0;  /* DS:792A, name chosen */
extern char fill40[1];  /* DS:792B, name chosen */
extern unsigned char fl1;  /* DS:792C, name chosen */
extern char pdc0[1];  /* DS:792D, name chosen */
extern unsigned char blk0[44];  /* DS:792E, name chosen */
extern unsigned char blk1[44];  /* DS:795A, name chosen */
extern unsigned char blk2[44];  /* DS:7986, name chosen */
extern unsigned char glk0;  /* DS:79B2, name chosen */
extern unsigned char st0;  /* DS:79B3: a random byte (sub_193B1), drawn every frame; keys 192-211 keep its place, no readable name found (bssorder.py --fit) */
extern unsigned char st1;  /* DS:79B4, name chosen */
extern unsigned char st2;  /* DS:79B5, name chosen */
extern unsigned char st3;  /* DS:79B6, name chosen */
extern unsigned char st4;  /* DS:79B7, name chosen */
extern unsigned char st5;  /* DS:79B8, name chosen */
extern unsigned char st6;  /* DS:79B9, name chosen */
extern int mon_xpos;  /* DS:79BA: the monster's x on screen (cell x + 7, then its path steps); fitted with bssorder.py --fit */
extern int mon_ypos;  /* DS:79BC: the monster's y (cell y + 7); fitted with bssorder.py --fit */
extern unsigned char table70[3][0x180];  /* DS:79BE, name chosen */
extern unsigned char table71[4][256];  /* DS:7E3E, name chosen */
extern char xx0[4];  /* DS:823E, name chosen */
extern unsigned char k1;  /* DS:8242, name chosen */
extern unsigned char phase;  /* DS:8243: flips every frame; the monster moves on every other frame (likely); fitted with bssorder.py --fit */
extern unsigned char cmd;  /* DS:8244: the player's input bits (sub_175A2) (likely); fitted with bssorder.py --fit */
extern char pad0[1];  /* DS:8245, name chosen */
extern unsigned char *ref0;  /* DS:8246, name chosen */
extern int w1;  /* DS:824A, name chosen */
extern unsigned char x1;  /* DS:824C, name chosen */
extern unsigned char x5;  /* DS:824D, name chosen */
extern unsigned char taba0[768];  /* DS:824E, name chosen */
extern unsigned char sel0;  /* DS:854E, name chosen */
extern unsigned char sel1;  /* DS:854F, name chosen */
extern unsigned char sel2;  /* DS:8550, name chosen */
extern unsigned char sel3;  /* DS:8551, name chosen */
extern unsigned char sel4;  /* DS:8552, name chosen */
extern char gapz[1];  /* DS:8553, name chosen */
extern int *link0;  /* DS:8554, name chosen */
extern int d2;  /* DS:8558, name chosen */
extern int d6;  /* DS:855A, name chosen */
extern unsigned char k2;  /* DS:855C, name chosen */
extern unsigned char k6;  /* DS:855D, name chosen */
extern unsigned char kb;  /* DS:855E, name chosen */
extern char gapt0[1];  /* DS:855F, name chosen */
extern int numt0;  /* DS:8560, name chosen */
extern unsigned char bf0;  /* DS:8562: the monster's current path script (s_A0D8.path to start); keys 591-594 only, no readable name fits (bssorder.py --fit) */
extern unsigned char bf1;  /* DS:8563, name chosen */
extern unsigned char bf2;  /* DS:8564, name chosen */
extern unsigned char bf3;  /* DS:8565, name chosen */
extern unsigned char bf4;  /* DS:8566, name chosen */
extern char rest0[5];  /* DS:8567, name chosen */
extern unsigned char bf5;  /* DS:856C, name chosen */
extern unsigned char gva0;  /* DS:856D, name chosen */
extern unsigned char bfb0;  /* DS:856E, name chosen */
extern unsigned char bfb1;  /* DS:856F, name chosen */
extern unsigned char bfb2;  /* DS:8570, name chosen */
extern unsigned char bfb3;  /* DS:8571: the monster's cell (0xFF: none; s_A0D8.moncell - 1); key 626 exactly, no readable name fits (bssorder.py --fit) */
extern unsigned char bfb4;  /* DS:8572, name chosen */
extern struct s_hs *refy0;  /* DS:8574, name chosen */
extern unsigned char dn0;  /* DS:8578, name chosen */
extern unsigned char dn1;  /* DS:8579, name chosen */
extern int t2;  /* DS:857A, name chosen */
extern int t6;  /* DS:857C, name chosen */
extern unsigned char *linku0;  /* DS:857E, name chosen */
extern unsigned char tablel0[768];  /* DS:8582, name chosen */
extern int tb;  /* DS:8882, name chosen */
extern struct s_xyz *linku1;  /* DS:8884: sprite view of blk0: text glyphs (0x175 + char) and single sprites; the name is held by Turbo C's _BSS order: it must keep key 660 exactly (a tie of six) and no readable name has it (bssorder.py --fit) */
extern unsigned char tablel1[768];  /* DS:8888, name chosen */
extern unsigned char tablel2[768];  /* DS:8B88, name chosen */
extern int tf;  /* DS:8E88, name chosen */
extern unsigned char dn2;  /* DS:8E8A, name chosen */
extern unsigned char dn3;  /* DS:8E8B, name chosen */
extern unsigned char dn4;  /* DS:8E8C, name chosen */
extern unsigned char tablel3[1024];  /* DS:8E8D, name chosen */
extern unsigned char on0;  /* DS:928D, name chosen */
extern int v2;  /* DS:928E, name chosen */
extern int v6;  /* DS:9290, name chosen */
extern int vb;  /* DS:9292, name chosen */
extern unsigned char area0[1024];  /* DS:9294, name chosen */
extern unsigned char area1[1280];  /* DS:9694, name chosen */
extern int w2;  /* DS:9B94, name chosen */
extern struct s_pal *gvi0;  /* DS:9B96, name chosen */
extern int w6;  /* DS:9B9A, name chosen */
extern int wb;  /* DS:9B9C, name chosen */
extern struct s_xyz *pathspr;  /* DS:9B9E: sprite view of blk1: the monster, moved by the path scripts (s_path); key 692, name fitted with bssorder.py --fit */
extern int cntc0;  /* DS:9BA2, name chosen */
extern int cntc1;  /* DS:9BA4, name chosen */
extern unsigned char *pbuf0;  /* DS:9BA6, name chosen */
extern unsigned char *pbuf1;  /* DS:9BAA, name chosen */
extern unsigned char bflip;  /* DS:9BAE: the ball path's flip (negates dx); fitted with bssorder.py --fit */
extern unsigned char arr0[384];  /* DS:9BAF, name chosen */
extern unsigned char mflip;  /* DS:9D2F: the monster path's flip (negates dx); fitted with bssorder.py --fit */
extern unsigned char gvr0;  /* DS:9D30, name chosen */
extern char pd10[1];  /* DS:9D31, name chosen */
extern int cnt0;  /* DS:9D32, name chosen */
extern int cnt1;  /* DS:9D34, name chosen */
extern int cnt2;  /* DS:9D36, name chosen */
extern int cnt3;  /* DS:9D38, name chosen */
extern unsigned char tablez0[384];  /* DS:9D3A, name chosen */
extern unsigned char tablez1[256];  /* DS:9EBA, name chosen */
extern unsigned char tablez2[256];  /* DS:9FBA, name chosen */
extern int *pp30;  /* DS:A0BA, name chosen */
extern unsigned char *pp31;  /* DS:A0BE, name chosen */
extern unsigned char *pp32;  /* DS:A0C2, name chosen */
extern void *gvu0;  /* DS:A0C6, name chosen */
extern int cntn0;  /* DS:A0CA, name chosen */
extern int cntn1;  /* DS:A0CC, name chosen */
extern unsigned char dying_cnt;  /* DS:A0CE: 1 when the ball dies, +1 per run of death script 0x2E; at 3 a life is lost (likely); fitted with bssorder.py --fit */
extern unsigned char fl61;  /* DS:A0CF, name chosen */
extern struct s_xyz *hud_icons;  /* DS:A0D0: sprite view of blk2: a row of x90 icons at the top; key 792, name fitted with bssorder.py --fit */
extern long lvv0;  /* DS:A0D4, name chosen */
extern struct s_A0D8 *pp60;  /* DS:A0D8, name chosen */
extern unsigned char bfx0;  /* DS:A0DC, name chosen */
extern char pd70[1];  /* DS:A0DD, name chosen */
extern int h3;  /* DS:A0DE: the monster's first sprite (monsprbase[monkind - 1]); keys 808-809 only, no readable name fits (bssorder.py --fit) */
extern unsigned char bfy0;  /* DS:A0E0, name chosen */
extern unsigned char bfy1;  /* DS:A0E1, name chosen */
extern unsigned char bfy2;  /* DS:A0E2, name chosen */
extern char pd80[1];  /* DS:A0E3, name chosen */
extern unsigned char arrr0[194];  /* DS:A0E4, name chosen */
extern unsigned char bfz0;  /* DS:A1A6, name chosen */
extern unsigned char bfz1;  /* DS:A1A7, name chosen */
extern unsigned char bfz2;  /* DS:A1A8, name chosen */
extern unsigned char bfz3;  /* DS:A1A9, name chosen */
extern unsigned char bfz4;  /* DS:A1AA, name chosen */
extern char pd90[1];  /* DS:A1AB, name chosen */
extern int *ball_path;  /* DS:A1AC: the ball's movement script, 3 bytes a step; fitted with bssorder.py --fit */
extern unsigned char k3;  /* DS:A1B0, name chosen */
extern unsigned char k7;  /* DS:A1B1, name chosen */
extern unsigned char kc;  /* DS:A1B2, name chosen */
extern char hole0[1];  /* DS:A1B3, name chosen */
extern unsigned char g_070E[16];
extern int g_084C;
extern int g_084E;
extern int g_0850;
extern int g_0852;
extern int g_0854;
extern int g_0856;
extern int g_0858;
extern int g_085A;
extern unsigned char g_09E6[154];
extern unsigned char g_0A80[60];
extern unsigned char g_0ABC[154];
extern unsigned char g_0B56[60];
extern unsigned char g_0B92[154];
extern unsigned char g_0CE6[48];
extern unsigned char g_0D16[126];
extern unsigned char g_0D94[48];
extern unsigned char g_0DC4[154];
extern unsigned char g_0E5E[60];
extern unsigned char g_0E9A[126];
extern unsigned char g_0F18[48];
extern unsigned char g_0F48[154];
extern unsigned char g_0FE2[60];
extern unsigned char g_101E[126];
extern unsigned char g_109C[44];
extern char g_119B;
extern char gapz0[1];  /* DS:8573, name chosen */
extern unsigned char g_072E[16];
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (sub_12810) */
extern struct s_hs g_08F0[7];
extern struct fileent gamefiles[19];
extern unsigned char g_0C2C[60];
extern unsigned char g_0C68[126];

/* T5C87.C */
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
void sub_16372(void);
void sub_1640C(void);
void sub_1645D(void);
void sub_1647E(void);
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

/* T7120.C */
void sub_172EF(int (*handler)(), void (*cb)());
int sub_174D5(unsigned char drive, int mode);
int sub_1736F(int idx, int mode);
void sub_17307(struct fileent *table);
void sub_17319(int fd);
long sub_1745E(int fd, void *buf, long n, int unused);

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
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (g_689C == 4): a drum note (sub_16E30) */
extern struct s_anim *tileanims[97];
extern struct s_anim *wallanims[25];
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char g_35BE[32];
extern unsigned char g_35DE[32];
extern unsigned char g_35FE[32];
extern unsigned char g_361E[32];
extern unsigned char g_363E[32];
extern unsigned char g_365E[32];
extern unsigned char g_367E[32];
extern unsigned char g_369E[32];
extern unsigned char g_36BE[48];
extern unsigned char g_36EE[48];
extern unsigned char g_371E[48];
extern unsigned char g_374E[48];
extern unsigned char g_377E[64];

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
