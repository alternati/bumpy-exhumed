/* target: GAME */
/* opts: -mc -G -O -N -Z */
/* GAME.C: the game proper, from the title to the end of a level.
   Does, in this order (the banners below mark the groups): the level loop (level_setup, game_run); the
   password and game-over screens; the frame's drawing (rectangles kept, tile and wall animations, saving
   and restoring the background under the ball and the monster); the keys; the ball's path handlers, one
   per path number, called when a path ends or while it waits; drawing the board; loading a world and
   the game's files, the title, the reset of the ball, the sprites; the main menu; the world map; the
   end screens and the copy protection question.
   Offers: all of it through game.h, and the tables DS:063A-119D it DEFINES for itself and for the
   code-only modules BALLMOVE.C, MONSTER.C, GFXSETUP.C, HISCORE.C (split from its tail),
   STEPS.C, PATHSTEP.C, BOARDFX.C and SFX.C. The variables are in GLOBALS.C.
   Needs: STARTUP.C (text, palettes, buffers), STEPS.C's path tables and step handlers, DISKIO.C, and the
   assembly drivers through their stubs.
   Why it is still long: functions password_show to copy_protect are held in one object by their data.
   The initialisers of the locals of password_show, password_enter, gameover_show, menu_run and
   copy_protect lie together at DS:119E-11E5, before the strings of all of them: one object emitted
   them; and the tables' strings (the file names) lie in that same pool, so the tables belong to this
   object too. Everything after copy_protect owns no data and was split off. */
/* Boundary: start PROVED (its own _DATA block; the local initialisers bind level_setup..copy_protect into one object); its end at ball_set_path is CHOSEN by us. */
/* Neighbours: uses GLOBALS (107), STARTUP (26), BALLMOVE (17), GAMEDAT2 (15), MONSTER (15), ANIMSLOT (9), STEPS (9), GFXSTUBS (5), MUSIC (5), BLITSTUB (4), BOARDFX (4), DISKIO (4), GAMEDAT1 (4), FARSTUBS (2), GFXSETUP (2), JOYKEY (2), PATHSTEP (2), PTRSTUBS (2), SFX (2), GFXMODE (1), HISCORE (1), SNDMENU (1), SPEAKER (1), TIMER (1); used by GFXSETUP (14), BALLMOVE (11), MONSTER (10), HISCORE (5), STARTUP (3), BOARDFX (1), STEPS (1). */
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

void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was asmsyms.h) */
/* asmsyms.h: declarations. */

struct s_obj;

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_decor;
struct s_level;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_drawspr;

#define OBJ(p) ((struct s_obj *)(p))

/* _DATA, DS:063A-1359, in address order. */
unsigned char ega_map_title[16] = {
    0x00, 0x00, 0x00, 0x04, 0x06, 0x0C, 0x0C, 0x0B, 0x09, 0x04, 0x06, 0x0C,
    0x0E, 0x0E, 0x0F, 0x0F
};
unsigned char ega_map_menu[16] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x02, 0x0A, 0x04, 0x06, 0x06,
    0x0C, 0x0E, 0x0F, 0x0F
};
unsigned char ega_map_worlds[9][16] = {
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
    0x0D, 0x00, 0x04, 0x06, 0x09, 0x02, 0x0A, 0x07, 0x09, 0x05, 0x07, 0x00
};
unsigned char *ega_map_world_tab[9] = {
    ega_map_worlds[0],
    ega_map_worlds[1],
    ega_map_worlds[2],
    ega_map_worlds[3],
    ega_map_worlds[4],
    ega_map_worlds[5],
    ega_map_worlds[6],
    ega_map_worlds[7],
    ega_map_worlds[8]
};
unsigned char ega_map_game[16] = {
    0x00, 0x01, 0x09, 0x0E, 0x0A, 0x05, 0x04, 0x06, 0x0C, 0x02, 0x0A, 0x09,
    0x0B, 0x05, 0x07, 0x00
};
unsigned char ega_map_score[16] = {
    0x00, 0x01, 0x08, 0x08, 0x07, 0x0B, 0x0B, 0x09, 0x01, 0x09, 0x04, 0x04,
    0x06, 0x0C, 0x0C, 0x01
};
unsigned char ega_map_ending[16] = {
    0x00, 0x00, 0x00, 0x04, 0x06, 0x0C, 0x0C, 0x0B, 0x09, 0x04, 0x06, 0x0C,
    0x0E, 0x0E, 0x0F, 0x0F
};
int16 protect_pal[16] = {
    0x0000, 0x0200, 0x0300, 0x5007, 0x4200, 0x0203, 0x0004, 0x2005,
    0x3006, 0x2100, 0x3200, 0x2700, 0x3702, 0x1304, 0x4304, 0x0100
};
unsigned char *menu_speed_imgs[3] = { the_bar_blk, b_speed1_img, the_cut_blk };
struct s_tilefx tilefx[48] = {      /* by tile number; bounce 43 (2Bh) and 0 have no name */
    /* 00h */ { PATH_RISE, 0 }, { PATH_RISE_BUMP, 64 }, { PATH_RISE_BUMP, 65 }, { PATH_RISE_BUMP, 66 },
    /* 04h */ { 0, 0 }, { 43, 67 }, { 43, 68 }, { PATH_RISE_BUMP, 69 },
    /* 08h */ { PATH_RISE_BUMP, 70 }, { PATH_RISE_BUMP, 71 }, { PATH_RISE_BUMP, 72 }, { PATH_RISE_BLOCK, 0 },
    /* 0Ch */ { PATH_RISE_BUMP, 73 }, { PATH_RISE_BUMP, 74 }, { PATH_HANG, 36 }, { PATH_RISE_BUMP, 39 },
    /* 10h */ { PATH_RISE, 51 }, { PATH_RISE_BUMP, 76 }, { PATH_BURST_UP, 0 }, { PATH_RISE_BUMP, 77 },
    /* 14h */ { 43, 87 }, { 43, 88 }, { PATH_RISE_BUMP, 78 }, { PATH_RISE_BUMP, 79 },
    /* 18h */ { PATH_RISE_BUMP, 80 }, { PATH_RISE, 63 }, { PATH_RISE_BUMP, 81 }, { PATH_RISE_BUMP, 82 },
    /* 1Ch */ { PATH_RISE_BUMP, 83 }, { PATH_RISE_BUMP, 84 }, { PATH_BURST_UP, 85 }, { PATH_RISE_BUMP, 86 },
    /* 20h */ { PATH_RISE_BUMP, 0 }, { PATH_RISE_BUMP, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }
};
void (*ball_after_path[65])(void) = {
    ball_land, ball_land, ball_land, ball_rise_end, ball_land,
    ball_rest_wait, ball_land, ball_land, ball_land, ball_land,
    ball_hang_end, ball_hang_wait, ball_unhang_end, ball_on_keys, ball_teleport,
    ball_rise_end, ball_burst_end, ball_land, ball_land, ball_land,
    ball_land, ball_land, ball_land, ball_land, ball_land,
    ball_land, ball_land, ball_land, ball_lift_wait, ball_lift_move_end,
    ball_lift_move_end, ball_lift_move_end, ball_lift_move_end, ball_wall_l_end, ball_wall_r_end,
    ball_stuck_r_wait, ball_stuck_l_wait, ball_fly_l_end, ball_fly_r_end, ball_land,
    ball_land, ball_land, ball_land, ball_land, ball_burst_end,
    ball_fell_off_end, ball_dying_step, ball_up_path, ball_exit_end, ball_land,
    ball_land, ball_land, ball_land, ball_land, ball_land,
    ball_land, ball_land, ball_land, ball_land, ball_land,
    ball_land, ball_land, ball_land, ball_land, 0
};
int16 ball_hit_l = 0x0000;
int16 ball_hit_r = 0x0000;
int16 ball_hit_t = 0x0000;
int16 ball_hit_b = 0x0000;
int16 mon_hit_l = 0x0000;
int16 mon_hit_r = 0x0000;
int16 mon_hit_t = 0x0000;
int16 mon_hit_b = 0x0000;
void (*mon_cell_by_path[10])(void) = { step_none, mon_cell_up, mon_cell_down, mon_cell_left, mon_cell_right, step_none, step_none, step_none, step_none, step_none };
void (*mon_after_path[11])(void) = { step_none, mon_after_up, mon_after_down, mon_after_left, mon_after_right, mon_after_up, mon_after_up, mon_after_up, mon_after_up, mon_after_up, step_none };
unsigned char wall_open_queue[50] = {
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
struct s_obj *blt_wall_bg = (struct s_obj *)(unused10 + 0xAC);
struct s_obj *blt_wall_mask = (struct s_obj *)(unused10 + 0xD6);
struct s_obj *blt_save71 = (struct s_obj *)(unused10 + 0x100);
struct s_obj *blt_tile_bg = (struct s_obj *)(unused10 + 0x12A);
struct s_obj *blt_tile_bg_tmp = (struct s_obj *)(g_blt_a_desc);
struct s_obj *blt_tile_mask = (struct s_obj *)(g_blt_b_desc);
struct s_obj *blt_save70 = (struct s_obj *)(g_blt_b_desc + 0x2A);
struct s_obj *blt_cell_bg = (struct s_obj *)(g_blt_b_desc + 0x54);
struct s_obj *blt_restarea = (struct s_obj *)(g_blt_b_desc + 0x7E);
struct s_obj *blt_savearea = (struct s_obj *)(g_blt_b_desc + 0xA8);
struct s_hs hiscores[7] = {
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
unsigned char map_nodes_w1[154] = {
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
unsigned char map_marks_w1[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w2[154] = {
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
unsigned char map_marks_w2[60] = {
    0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00,
    0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w3[154] = {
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
unsigned char map_marks_w3[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w4[126] = {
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
unsigned char map_marks_w4[48] = {
    0x20, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00,
    0x70, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00
};
unsigned char map_nodes_w5[126] = {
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
unsigned char map_marks_w5[48] = {
    0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00,
    0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00,
    0x10, 0x01, 0x80, 0x00, 0x70, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w6[154] = {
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
unsigned char map_marks_w6[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00,
    0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w7[126] = {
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
unsigned char map_marks_w7[48] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x10, 0x01, 0x20, 0x00, 0x20, 0x00, 0x50, 0x00, 0x70, 0x00, 0x50, 0x00,
    0x10, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0xC0, 0x00, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w8[154] = {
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
unsigned char map_marks_w8[60] = {
    0x20, 0x00, 0x20, 0x00, 0x70, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00,
    0x20, 0x01, 0x20, 0x00, 0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00,
    0x20, 0x01, 0x50, 0x00, 0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00,
    0xC0, 0x00, 0x80, 0x00, 0x20, 0x01, 0x80, 0x00, 0x20, 0x00, 0xB0, 0x00,
    0x70, 0x00, 0xB0, 0x00, 0xC0, 0x00, 0xB0, 0x00, 0x20, 0x01, 0xB0, 0x00
};
unsigned char map_nodes_w9[126] = {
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
unsigned char map_marks_w9[48] = {
    0x20, 0x00, 0x20, 0x00, 0xC0, 0x00, 0x20, 0x00, 0x10, 0x01, 0x20, 0x00,
    0x70, 0x00, 0x50, 0x00, 0xC0, 0x00, 0x50, 0x00, 0x10, 0x01, 0x50, 0x00,
    0x20, 0x00, 0x80, 0x00, 0x70, 0x00, 0x80, 0x00, 0x10, 0x01, 0x80, 0x00,
    0x20, 0x00, 0xB0, 0x00, 0x70, 0x00, 0xB0, 0x00, 0x10, 0x01, 0xB0, 0x00
};
unsigned char *map_nodes_tab[9] = {
    map_nodes_w1, map_nodes_w2, map_nodes_w3, map_nodes_w4, map_nodes_w5, map_nodes_w6, map_nodes_w7, map_nodes_w8,
    map_nodes_w9
};
int16 *map_marks_tab[9] = {
    (int16 *)map_marks_w1,
    (int16 *)map_marks_w2,
    (int16 *)map_marks_w3,
    (int16 *)map_marks_w4,
    (int16 *)map_marks_w5,
    (int16 *)map_marks_w6,
    (int16 *)map_marks_w7,
    (int16 *)map_marks_w8,
    (int16 *)map_marks_w9
};
int16 map_enter_path[67] = {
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
unsigned char protect_state = 0x00;
char protect_state_pad = 0x00;
int16 title_wait_seed = 0x1E61;
/* @@DATA_END */

/* ====================================================================================================
   The level loop
   ==================================================================================================== */

/* A level's start: copies it to the work board, draws the board, resets the ball and the monster, and
   clears balldead and g_finished_board. */
void level_setup(void)
{
    level_copy();
    board_draw();
    ball_reset();
    balldead = g_finished_board = 0;
    CHECKPOINT(3);      /* a level is set up and drawn */
}

/* The game: the menu, then for each level the world map, the level's frame loop and its ending (out of
   lives, or a finished world). Returns when a game ends in a level (lives, F10) or is won: main calls it again. A
   game given up on the map starts again here, at `restart`. */
void game_run(void)
{
    unsigned char c;

    /* Once per program: the sprite sheet and the game's files. */
    sprites_setup();
    files_load_game();
restart:    /* goto kept: the original jumps back here from inside the loop below; no structured form tried matched */
    /* A new game: five lives, no score, the speed option at its first value. */
    gameend = 0;
    cur_life_ball = 5;
    s_game_score_cur = cur_speed_opt_no = 0;
    /* The main menu until "play" (0): 1 shows the high scores, anything else (3) asks for a password. */
    while ((c = menu_run()) != 0) {
        if (c == 1)
            hiscore_show();
        else
            password_enter();
    }
    world_load();
    /* One turn of this loop is one level: pick it on the world map, play it, then see how it ended. */
    while (!gameend) {
        map_run();
        if (gameend == 0xFF) {
            gameover_show();
            goto restart;
        }
        /* The level picked: wipe the screen, build the board on page 1, copy it to page 0, put the ball
           and the monster on it, show it and wait for a key. */
        the_stage = choiceno - 1;
        screen_wipe();
        level_setup();
        mon_set_path(g_monpath_cur);
        page_copy(1, 0);
        ball_draw();
        mon_draw();
        pal_level_apply();
        page_flip(1);
        frames_wait(1);
        key_wait();
        /* Before the first frame: compute both rectangles and save the background under the ball and the
           monster, so that the first restore of the loop has something to put back. */
        ball_calc_rect();
        mon_calc_rect();
        ball_keep_rect();
        mon_keep_rect();
        ball_save_bg();
        mon_save_bg();
        ball_keep_rect();
        mon_keep_rect();
        mon_restore_bg();
        ball_restore_bg();
        ball_calc_rect();
        mon_calc_rect();
        /* The frame loop, until the game ends, the ball dies or the level is finished. Order of a frame:
           move (paths), animate (tiles, walls), erase the old ball and monster, redraw what changed, draw
           them again, flip, wait, then keys and the monster's next choice. */
        while (gameend == 0 && balldead == 0 && g_finished_board == 0) {
            /* One random word per frame for the monster's turns. */
            mon_roll = rnd_word();
            ball_keep_rect();
            mon_keep_rect();
            ball_path_step();
            mon_path_step();
            ball_calc_rect();
            mon_calc_rect();
            tileanim_step();
            wallanim_step();
            /* Drawing: backgrounds back, changed cells and animations, hit boxes, then the new backgrounds
               are saved and both sprites drawn. */
            mon_restore_bg();
            ball_restore_bg();
            cell_refresh();
            tileanim_render();
            wallanim_render();
            ball_hitbox();
            mon_hitbox();
            tileanim_show();
            wallanim_show();
            ball_save_bg();
            mon_save_bg();
            ball_draw();
            mon_draw();
            page_flip(1);
            speed_wait();
            /* After the flip: walls that open one by one, the keys, the monster's direction, the catch
               test, the blinking exit, and P (scan code 19h) for the pause. */
            wall_open_step();
            game_keys();
            mon_think();
            mon_check_catch();
            exit_blink_tick();
            if (KEY_DOWN(SCAN_P))
                game_pause();
        }
        /* The level is over. Out of lives: game over, then the high scores (the outer loop ends, and the
           caller starts again). A finished world: the next one, with its password, or the end screen after
           world 9. */
        if (gameend == 0xFF) {
            gameover_show();
            hiscore_show();
        } else if (world_all_done()) {
            world_id++;
            if (world_id == 0x0A)
                game_won_show();
            else {
                password_show();
                world_load();
            }
        }
    }
}

/* ====================================================================================================
   Password and game-over screens
   ==================================================================================================== */

/* On the palette of game file 3: YOUR PASSWORD and the six letters of passwords[world_id - 2] in sprite
   letters, until fire. Sets the file table back to levelfiles. */
void password_show(void)
{
    char *msg[1] = { "YOUR PASSWORD" };
    char *p;
    unsigned char col, row, ch, j, i;
    register int fd;

    file_table_set(gamefiles);
    draw_page_set(0);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    file_read(fd, the_io_ptr, (int32)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    vsync_wait();
    col = 4;
    row = 5;
    p = msg[0];
    txt_sprite->y = row << 4;
    for (j = 0; j < 0x0D; j++) {
        ch = p[j];
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        if (ch != ' ')
            sprite_draw(b_glyph);
        col++;
    }
    col = 7;
    row = 7;
    p = passwords[world_id - 2];   /* the table starts two entries later than this index counts */
    txt_sprite->y = row << 4;
    for (j = 0; j < 6; j++) {
        ch = p[j];
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        sprite_draw(b_glyph);
        col++;
    }
    while (!(JOY_TEST(0) & JOY_FIRE))
        ;
    draw_page_set(1);
    file_table_set(levelfiles);
}

/* ENTER YOUR PASSWORD: password_input, then world_id = the world it opens with PASSWORD OK, or world 1
   with PASSWORD ERROR, shown for 150 frames. */
void password_enter(void)
{
    char *m1[1] = { "ENTER YOUR PASSWORD" };
    char *m2[1] = { " PASSWORD OK  " };
    char *m3[1] = { "PASSWORD ERROR" };
    char *p;
    unsigned char col, row, ch, j, r, i;
    register int fd;

    /* The screen uses the palette of game file 3 (only its head is read). */
    file_table_set(gamefiles);
    draw_page_set(0);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    file_read(fd, the_io_ptr, (int32)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    vsync_wait();
    /* The title line, drawn in sprite letters (sprite = character + 175h, 16 pixels a column; spaces are
       skipped). */
    col = 0;
    row = 1;
    p = m1[0];
    txt_sprite->y = row << 4;
    for (j = 0; j < 0x13; j++) {
        ch = p[j];
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        if (ch != ' ')
            sprite_draw(b_glyph);
        col++;
    }
    /* Six A's as the starting password, at row 10, columns 7 to 12. */
    col = 7;
    row = 0x0A;
    txt_sprite->y = row << 4;
    for (j = 0; j < 6; j++) {
        ch = 'A';
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        sprite_draw(b_glyph);
        col++;
    }
    /* password_input edits the six letters and returns the world the password opens, or 0: the world is
       set and the verdict shown for three pauses. */
    if ((r = password_input(0x0A, 7)) != 0) {
        p = m2[0];
        world_id = r;
    } else {
        p = m3[0];
        world_id = 1;
    }
    col = 3;
    row = 6;
    txt_sprite->y = row << 4;
    for (j = 0; j < 0x0E; j++) {
        ch = p[j];
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        if (ch != ' ')
            sprite_draw(b_glyph);
        col++;
    }
    for (j = 0; j < 3; j++)
        pause_50();
    draw_page_set(1);
}

/* GAME OVER in sprite letters on the palette of game file 3, for 100 frames. */
void gameover_show(void)
{
    char *msg[1] = { "GAME OVER" };
    char *p;
    unsigned char col, row, ch, j, i;
    register int fd;

    CHECKPOINT(4);      /* game over */
    file_table_set(gamefiles);
    draw_page_set(0);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    file_read(fd, the_io_ptr, (int32)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    vsync_wait();
    col = row = 6;
    p = msg[0];
    txt_sprite->y = row << 4;
    for (j = 0; j < 9; j++) {
        ch = p[j];
        txt_sprite->spr = ch + 0x175;
        txt_sprite->x = col << 4;
        if (ch != ' ')
            sprite_draw(b_glyph);
        col++;
    }
    for (j = 0; j < 2; j++)
        pause_50();
    draw_page_set(1);
}

/* ====================================================================================================
   The frame: pacing, the rectangles to redraw, tile and wall animations, the background under the ball and the monster
   ==================================================================================================== */

/* Waits 1 or 2 frames by rotating the s_slow_bits speed pattern (F1-F5). */
void speed_wait(void)
{
    unsigned char b, n;

    n = 1;
    if ((b = (s_slow_bits & 1) ? 0x80 : 0) != 0)
        n++;
    s_slow_bits = (s_slow_bits >> 1) | b;
    frames_wait(n);
}

/* Previous ball save rect (the_x_ball0,the_y_ball0) <- current (s_bg_col_kept0,s_row_of_kept0). */
void ball_keep_rect(void)
{
    the_x_ball0 = s_bg_col_kept0;
    the_y_ball0 = s_row_of_kept0;
    s_bg_col_kept0 = s_ball_save_col_at;
    s_row_of_kept0 = s_ball_save_row_at;
}

/* Previous monster save rect <- current, if a monster. */
void mon_keep_rect(void)
{
    if (monster_cell_ix != MONSTER_NONE) {
        s_prev_col_cur = the_col_bg;
        was_row = the_row_bg;
        the_col_bg = save_col0;
        the_row_bg = cur_y_cnt;
    }
}

/* Applies one (frame,dx,dy) step of ball_path. */
void ball_path_step(void)
{
    if (!cur_land_rest_cnt && steps_val && g_path != PATH_REST && g_path != PATH_HANG_WAIT && g_path != PATH_LIFT_WAIT) {
        spr_now = ball_path[0];
        bflip ? (the_bx_cur = the_bx_cur + -ball_path[1]) : (the_bx_cur += ball_path[1]);
        the_by_cur += ball_path[2];
        ball_path += 3;
        !--steps_val ? (cur_path_step_ch = 0) : cur_path_step_ch++;
    }
}

/* Ball position -> clipped save-rect cell (s_ball_save_col_at,s_ball_save_row_at). */
void ball_calc_rect(void)
{
    register int x, y;

    x = txt_sprite->hx;
    y = txt_sprite->hy;
    s_ball_save_col_at = ((the_bx_cur - x) >> 4) - 1;
    s_ball_save_row_at = (the_by_cur - y) >> 3;
    if (s_ball_save_col_at < 0)
        s_ball_save_col_at = 0;
    else if (s_ball_save_col_at > 0x12)
        s_ball_save_col_at = 0x12;
    if (s_ball_save_row_at < 0)
        s_ball_save_row_at = 0;
    else if (s_ball_save_row_at > 0x16)
        s_ball_save_row_at = 0x16;
}

/* Each of the 3 tile animation slots that is active takes its script's next byte as its frame: FFh ends
   the animation (state 0), 0 leaves dy and the sprite as they are, another number takes them from
   animframes[]. */
void tileanim_step(void)
{
    int16 *q;
    struct s_animslot *p;
    register unsigned char i;

    the_slot0 = 0;
    for (i = 0; i < 3; i++) {
        p = tanim_slots[the_slot0];
        if (p->state) {
            b_tanim_step_cur = p->script;
            slot_next0 = *b_tanim_step_cur;
            p->script++;
            p->frame = slot_next0;
            if (slot_next0 == 0xFF)
                p->state = 0;
            else if (slot_next0) {
                q = animframes[slot_next0];
                p->dy = q[0];
                p->spr = q[1];
            }
        }
        the_slot0++;
    }
}

/* The same for the 4 wall animation slots, with wallframes[]. */
void wallanim_step(void)
{
    int16 *q;
    struct s_animslot *p;
    register unsigned char i;

    b_wall_slot_no = 0;
    for (i = 0; i < 4; i++) {
        p = (struct s_animslot *)wanim_slots[b_wall_slot_no];
        if (p->state) {
            wanim_sp = p->script;
            slot_next1 = *wanim_sp;
            p->script++;
            p->frame = slot_next1;
            if (slot_next1 == 0xFF)
                p->state = 0;
            else if (slot_next1) {
                q = wallframes[slot_next1];
                p->dy = q[0];
                p->spr = q[1];
            }
        }
        b_wall_slot_no++;
    }
}

/* For each active tile animation slot, up to the slot whose state is FFh (the list's end): copies the
   cell's background from the picture in iobuf to page 1, draws the frame's sprite over it at the cell's
   tile_spr_xy plus dy (not if the sprite number has bit 200h: an empty frame), and saves the 3 x 2 units
   from page 1 into cur_glyph_imgs_id[slot] for tileanim_show. Odd cells start half a unit in. */
void tileanim_render(void)
{
    unsigned char c, i, k;
    int ox, oy;
    struct s_animslot *p;
    register int x, y;

    i = 0;
    do {
        p = tanim_slots[i];
        c = p->state;
        if (c != 0 && c != 0xFF) {
            k = p->cell;
            x = tilexy[k].x;
            y = tilexy[k].y;
            blt_tile_bg->mode = BLT_COPY;
            if (k & 1)
                blt_tile_bg->mode = blt_tile_bg->mode | BLT_SXHALF | BLT_DXHALF;
            blt_tile_bg->sx = blt_tile_bg->x = x;
            blt_tile_bg->sy = blt_tile_bg->y = y;
            blit_mem_to_page(blt_tile_bg);
            ox = tile_spr_xy[k].x;
            oy = tile_spr_xy[k].y;
            txt_sprite->x = ox;
            txt_sprite->y = oy + p->dy;
            txt_sprite->spr = p->spr;
            if (!(p->spr & 0x200))
                sprite_draw(b_glyph);
            blt_save70->sx = x;
            blt_save70->sy = y;
            FAR_PUT(blt_save70->dst, cur_glyph_imgs_id[i]);
            blt_save70->mode = BLT_COPY;
            if (k & 1)
                blt_save70->mode = blt_save70->mode | BLT_SXHALF;
            blit_page_to_mem(blt_save70);
        }
        i++;
    } while (c != 0xFF);
}

/* The same for the wall animation slots. The background strip (1 x 4 units of the picture in iobuf) goes
   to tmp_blk and is ANDed there with one of the two masks tiles_cut took (the_img_cut_at, the_cut_part;
   which one depends on the cell being odd); page 1 is ANDed with the other mask and tmp_blk ORed onto it;
   then the frame's sprite, number + F1h in the bank, is drawn (not if bit 200h), and the strip saved into
   cur_glyph_imgs2_at[slot] for wallanim_show. */
void wallanim_render(void)
{
    unsigned char c, i, k;
    int ox, oy;
    struct s_animslot *p;
    register int x, y;

    i = 0;
    do {
        p = (struct s_animslot *)wanim_slots[i];
        c = p->state;
        if (c != 0 && c != 0xFF) {
            k = p->cell;
            x = wallxy[k].x;
            y = wallxy[k].y;
            blt_wall_bg->sx = x;
            blt_wall_bg->sy = y;
            blit_mem_to_mem(blt_wall_bg);
            blt_wall_mask->w = 1;
            blt_wall_mask->x = blt_wall_mask->y = 0;
            blt_wall_mask->mode = BLT_AND;
            if (k & 1) {
                FAR_PUT(blt_wall_mask->img, the_cut_part);
                blit_mem_to_mem(blt_wall_mask);
                FAR_PUT(blt_wall_mask->img, the_img_cut_at);
            } else {
                FAR_PUT(blt_wall_mask->img, the_img_cut_at);
                blit_mem_to_mem(blt_wall_mask);
                FAR_PUT(blt_wall_mask->img, the_cut_part);
            }
            blt_wall_mask->x = x;
            blt_wall_mask->y = y;
            blit_mem_to_page(blt_wall_mask);
            FAR_PUT(blt_wall_mask->img, tmp_blk);
            blt_wall_mask->w = 3;
            blt_wall_mask->mode = BLT_OR;
            blit_mem_to_page(blt_wall_mask);
            ox = wall_spr_xy[k].x;
            oy = wall_spr_xy[k].y;
            txt_sprite->x = ox;
            txt_sprite->y = oy + p->dy;
            if (!(p->spr & 0x200)) {
                txt_sprite->spr = p->spr + 0xF1;
                sprite_draw(b_glyph);
            }
            blt_save71->sx = x;
            blt_save71->sy = y;
            FAR_PUT(blt_save71->dst, cur_glyph_imgs2_at[i]);
            blit_page_to_mem(blt_save71);
        }
        i++;
    } while (c != 0xFF);
}

/* Restores the background under the monster (blt_restarea). */
void mon_restore_bg(void)
{
    if (monster_cell_ix != MONSTER_NONE) {
        blt_restarea->x = s_prev_col_cur;
        blt_restarea->y = was_row;
        blt_restarea->cw = rest_w_id;
        blt_restarea->ch = rest_h_id;
        blit_mem_to_page(blt_restarea);
    }
}

/* Restores the background under the ball (blt_restl3). */
void ball_restore_bg(void)
{
    blt_restl3->x = the_x_ball0;
    blt_restl3->y = the_y_ball0;
    blt_restl3->cw = cur_ball_w;
    blt_restl3->ch = wb;
    blit_mem_to_page(blt_restl3);
}

/* While redraw_p2 counts down, copies a 2-row area (g_col_of_cell_ix,cell_row) back to the screen. */
void cell_refresh(void)
{
    if (redraw_p2) {
        redraw_p2--;
        blt_cell_bg->sx = g_col_of_cell_ix;
        blt_cell_bg->sy = cell_row;
        blt_cell_bg->x = g_col_of_cell_ix;
        blt_cell_bg->y = cell_row;
        blit_mem_to_page(blt_cell_bg);
    }
}

/* Blits saved tile anim images (cur_glyph_imgs_id) to the screen. */
void tileanim_show(void)
{
    unsigned char c, i, k;
    unsigned char *p;

    i = 0;
    do {
        p = (unsigned char *)tanim_slots[i];
        c = p[0];
        if (c != 0 && c != 0xFF) {
            k = p[1];
            FAR_PUT(blt_rest70->img, cur_glyph_imgs_id[i]);
            blt_rest70->x = tilexy[k].x;
            blt_rest70->y = tilexy[k].y;
            blt_rest70->mode = BLT_COPY;
            if (k & 1)
                blt_rest70->mode = blt_rest70->mode | BLT_DXHALF;
            blit_mem_to_page(blt_rest70);
        }
        i++;
    } while (c != 0xFF);
}

/* Blits saved wall anim images (cur_glyph_imgs2_at) to the screen. */
void wallanim_show(void)
{
    unsigned char c, i, k;
    unsigned char *p;

    i = 0;
    do {
        p = wanim_slots[i];
        c = p[0];
        if (c != 0 && c != 0xFF) {
            k = p[1];
            FAR_PUT(blt_rest71->img, cur_glyph_imgs2_at[i]);
            blt_rest71->x = wallxy[k].x;
            blt_rest71->y = wallxy[k].y;
            blit_mem_to_page(blt_rest71);
        }
        i++;
    } while (c != 0xFF);
}

/* Saves page 1 under the ball (blt_savel3): 4 x 4 units at the kept rectangle, less at the right and
   bottom edges; the size is kept in cur_ball_w and wb for ball_restore_bg. */
void ball_save_bg(void)
{
    cur_ball_w = 4;
    if (s_bg_col_kept0 > 0x10)
        cur_ball_w = 0x14 - s_bg_col_kept0;
    wb = 4;
    if (s_row_of_kept0 > 0x15)
        wb = 0x19 - s_row_of_kept0;
    blt_savel3->sx = s_bg_col_kept0;
    blt_savel3->sy = s_row_of_kept0;
    blt_savel3->cw = cur_ball_w;
    blt_savel3->ch = wb;
    blit_page_to_mem(blt_savel3);
}

/* The same for the monster, if there is one (blt_savearea; rest_w_id, rest_h_id). */
void mon_save_bg(void)
{
    if (monster_cell_ix != MONSTER_NONE) {
        rest_w_id = 4;
        if (the_col_bg > 0x10)
            rest_w_id = 0x14 - the_col_bg;
        rest_h_id = 4;
        if (the_row_bg > 0x15)
            rest_h_id = 0x19 - the_row_bg;
        blt_savearea->sx = the_col_bg;
        blt_savearea->sy = the_row_bg;
        blt_savearea->cw = rest_w_id;
        blt_savearea->ch = rest_h_id;
        blit_page_to_mem(blt_savearea);
    }
}

/* Draws the ball sprite spr_now at (the_bx_cur,the_by_cur) unless 100. */
void ball_draw(void)
{
    if (spr_now != 100) {
        txt_sprite->spr = spr_now;
        txt_sprite->x = the_bx_cur;
        txt_sprite->y = the_by_cur;
        sprite_draw(b_glyph);
    }
}

/* Draws the monster sprite. */
void mon_draw(void)
{
    if (monster_cell_ix != MONSTER_NONE) {
        the_mon_spr->spr = sprite_of_mon + monster_spr_idx;
        the_mon_spr->x = mon_xpos;
        the_mon_spr->y = mon_ypos;
        sprite_draw(mon_spr);
    }
}

/* ====================================================================================================
   Keys
   ==================================================================================================== */

/* F1 to F5 set the speed pattern (0, 88h, AAh, EEh, FFh: more bits, more two-frame waits), Esc loses a
   life, F10 ends the game (gameend = 1). Then the ball: ball_caught if the monster caught it; else the
   tile under it and the input are read and the path's step handler runs, or ball_path_end when the path
   has no step left. */
void game_keys(void)
{
    if (KEY_DOWN(SCAN_F1))
        s_slow_bits = 0;
    else if (KEY_DOWN(SCAN_F2))
        s_slow_bits = 0x88;
    else if (KEY_DOWN(SCAN_F3))
        s_slow_bits = 0xAA;
    else if (KEY_DOWN(SCAN_F4))
        s_slow_bits = 0xEE;
    else if (KEY_DOWN(SCAN_F5))
        s_slow_bits = 0xFF;
    else if (KEY_DOWN(SCAN_ESC))
        life_lose();
    else if (KEY_DOWN(SCAN_F10)) {
        gameend = 1;
        balldead = g_finished_board = 0;
    }
    if (monster_caught_flag)
        ball_caught();
    else {
        ball_read_tile();
        input_poll();
        if (steps_val)
            ball_path_handler();
        else
            ball_path_end();
    }
}

/* cmd = the input bits of joy_test, when there are any (the JOY_* bits); with none, cmd keeps what it had. */
void input_poll(void)
{
    char c;

    if ((c = JOY_TEST(0)) != 0)
        cmd = c;
}

/* ====================================================================================================
   The ball: what happens when a path ends, one handler per path (table in STEPS.C); more in BALLMOVE.C
   ==================================================================================================== */

/* Dispatches ball_after_path[g_path] at the end of a ball path. */
void ball_path_end(void)
{
    enter_cur = 0;
    done_path_no = g_path;
    if (dying_cnt || !jump_fx_val)
        (*ball_after_path[g_path])();
    else
        ball_go_up();
}

/* PATH_EXIT (30h) end: level done (g_finished_board), marks the map entry done. */
void ball_exit_end(void)
{
    ball_out_b0 = g_finished_board = 1;
    map_entry_set();
    *map_spot = 1;
}

/* PATH_WALL_L end: on WALL_BOUNCE the bump sound and ball_fly_r_end (back to the right), else PATH_STUCK_L. */
void ball_wall_l_end(void)
{
    if (the_wall == WALL_BOUNCE) {
        sfx_play(sound_dev != SND_MT32 ? SFX_WALL_BUMP : SFXM_WALL_BUMP);
        ball_fly_r_end();
    } else
        g_path = PATH_STUCK_L;
}

/* PATH_WALL_R end: on WALL_BOUNCE the bump sound and ball_fly_l_end (back to the left), else PATH_STUCK_R. */
void ball_wall_r_end(void)
{
    if (the_wall == WALL_BOUNCE) {
        sfx_play(sound_dev != SND_MT32 ? SFX_WALL_BUMP : SFXM_WALL_BUMP);
        ball_fly_l_end();
    } else
        g_path = PATH_STUCK_R;
}

/* PATH_STUCK_R (23h): cycles a frame list; on down resumes a left hop. */
void ball_stuck_r_wait(void)
{
    unsigned char nframes, ticks;
    int16 *sprites;

    nframes = 0x0B;
    ticks = 5;
    sprites = stuck_r_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & JOY_DOWN)
        ball_unstick_l();
}

/* PATH_HOP_L again from step 9 with the four steps of unstick_l_path, and wall animation 16h on the ball's
   cell. */
void ball_unstick_l(void)
{
    g_path = PATH_HOP_L;
    ball_path = unstick_l_path;
    steps_val = 4;
    cur_path_step_ch = bflip = 9;
    b_wanim_square = cell_ix;
    wallanim_start(0x16);
    ball_path_handler();
}

/* PATH_STUCK_L (24h): cycles a frame list; on down resumes a right hop. */
void ball_stuck_l_wait(void)
{
    unsigned char nframes, ticks;
    int16 *sprites;

    nframes = 0x0B;
    ticks = 5;
    sprites = stuck_l_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & JOY_DOWN)
        ball_unstick_r();
}

/* PATH_HOP_R again from step 9 with the four steps of unstick_r_path, and wall animation 16h on the cell
   to the left. */
void ball_unstick_r(void)
{
    g_path = PATH_HOP_R;
    ball_path = unstick_r_path;
    steps_val = 4;
    cur_path_step_ch = 9;
    bflip = 0;
    b_wanim_square = cell_ix - 1;
    wallanim_start(0x16);
    ball_path_handler();
}

/* The long hop to the left, with its sound. Checked in order: the board's edge or a stopping wall beside
   the ball (PATH_LHOP_L_STOP1), a TILE_BLOCK in the next cell (PATH_LHOP_L_BLOCK1), the edge or a stopping
   wall one cell on (PATH_LHOP_L_STOP2), a TILE_BLOCK two cells on (PATH_LHOP_L_BLOCK2); else PATH_LHOP_L. */
void ball_longhop_left(void)
{
    the_wall = 0;
    sfx_play(sound_dev != SND_MT32 ? SFX_LONGHOP : SFXM_LONGHOP);
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(PATH_LHOP_L_STOP1);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if (wallpath_1a1[the_wall] == PATH_LHOP_L_STOP1)
            ball_set_path(PATH_LHOP_L_STOP1);
        else {
            cell_get_tile(cell_ix - 1);
            if (m_tile == TILE_BLOCK)
                ball_set_path(PATH_LHOP_L_BLOCK1);
            else if (column_of_ball == 1) {
                the_wall = 0x1F;
                ball_set_path(PATH_LHOP_L_STOP2);
            } else {
                cell_get_wall(b_wanim_square = cell_ix - 2);
                if (wallpath_1a2[the_wall] == PATH_LHOP_L_STOP2)
                    ball_set_path(PATH_LHOP_L_STOP2);
                else {
                    cell_get_tile(cell_ix - 2);
                    ball_set_path(m_tile == TILE_BLOCK ? PATH_LHOP_L_BLOCK2 : PATH_LHOP_L);
                }
            }
        }
    }
    ball_path_handler();
}

/* The long hop to the right: the mirror of ball_longhop_left (PATH_LHOP_R_*; wallpath_1b1, wallpath_1b2). */
void ball_longhop_right(void)
{
    the_wall = 0;
    sfx_play(sound_dev != SND_MT32 ? SFX_LONGHOP : SFXM_LONGHOP);
    if (column_of_ball == BOARD_LAST_COL) {
        the_wall = 0x1F;
        ball_set_path(PATH_LHOP_R_STOP1);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if (wallpath_1b1[the_wall] == PATH_LHOP_R_STOP1)
            ball_set_path(PATH_LHOP_R_STOP1);
        else {
            cell_get_tile(cell_ix + 1);
            if (m_tile == TILE_BLOCK)
                ball_set_path(PATH_LHOP_R_BLOCK1);
            else if (column_of_ball == 6) {
                the_wall = 0x1F;
                ball_set_path(PATH_LHOP_R_STOP2);
            } else {
                cell_get_wall(b_wanim_square = cell_ix + 1);
                if (wallpath_1b2[the_wall] == PATH_LHOP_R_STOP2)
                    ball_set_path(PATH_LHOP_R_STOP2);
                else {
                    cell_get_tile(cell_ix + 2);
                    ball_set_path(m_tile == TILE_BLOCK ? PATH_LHOP_R_BLOCK2 : PATH_LHOP_R);
                }
            }
        }
    }
    ball_path_handler();
}

/* PATH_FLY_L (25h) end: down or fire ends the flight (PATH_FLY_L_END, with a sound); at the left edge
   PATH_FLY_L_STOP; else what wallpath_25 gives for the wall on the left, and with no stopping wall
   ball_left_25 (the flight goes on). */
void ball_fly_l_end(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (cmd & (JOY_DOWN | JOY_FIRE)) {
        sfx_play(sound_dev != SND_MT32 ? SFX_FLY_END : SFXM_FLY_END);
        ball_set_path(PATH_FLY_L_END);
    } else if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(PATH_FLY_L_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        wpath = wallpath_25[the_wall];
        if (wpath != PATH_FLY_L)
            ball_set_path(wpath);
        else
            ball_left_25();
    }
    ball_path_handler();
}

/* After ball_fly_l_end's wall check: PATH_FLY_L_BLOCK if the cell on the left holds a TILE_BLOCK, else
   PATH_FLY_L. */
void ball_left_25(void)
{
    cell_get_tile(cell_ix - 1);
    ball_set_path(m_tile == TILE_BLOCK ? PATH_FLY_L_BLOCK : PATH_FLY_L);
}

/* PATH_FLY_R (26h) end: the mirror of ball_fly_l_end (PATH_FLY_R_END, PATH_FLY_R_STOP, wallpath_26,
   ball_right_26). Unlike it, the_wall is not cleared first. */
void ball_fly_r_end(void)
{
    unsigned char wpath;

    if (cmd & (JOY_DOWN | JOY_FIRE)) {
        sfx_play(sound_dev != SND_MT32 ? SFX_FLY_END : SFXM_FLY_END);
        ball_set_path(PATH_FLY_R_END);
    } else if (column_of_ball == BOARD_LAST_COL) {
        the_wall = 0x1F;
        ball_set_path(PATH_FLY_R_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        wpath = wallpath_26[the_wall];
        if (wpath != PATH_FLY_R)
            ball_set_path(wpath);
        else
            ball_right_26();
    }
    ball_path_handler();
}

/* After ball_fly_r_end's wall check: PATH_FLY_R_BLOCK if the cell on the right holds a TILE_BLOCK, else
   PATH_FLY_R. */
void ball_right_26(void)
{
    cell_get_tile(cell_ix + 1);
    ball_set_path(m_tile == TILE_BLOCK ? PATH_FLY_R_BLOCK : PATH_FLY_R);
}

/* Caught by the monster: dying_cnt=1, PATH_DYING (2Eh). */
void ball_caught(void)
{
    dying_cnt = 1;
    monster_caught_flag = cur_path_step_ch = 0;
    ball_set_path(PATH_DYING);
}

/* Loses a life (PATH_BURST and PATH_BURST_UP end: on tiles 12h/1Fh by tilemove, under tiles 12h/1Eh by tilefx). */
void ball_burst_end(void)
{
    life_lose();
}

/* Loses a life (PATH_FELL_OFF (2Dh) end, falling out). */
void ball_fell_off_end(void)
{
    life_lose();
}

/* PATH_DYING (2Eh) end: dying_cnt + 1; at 3 a life is lost, else the path runs again. Entered with
   dying_cnt 1, so the path runs twice. */
void ball_dying_step(void)
{
    if (++dying_cnt == 3)
        life_lose();
    else {
        ball_set_path(PATH_DYING);
        ball_path_handler();
    }
}

/* A delay loop (1000 tile reads), balldead = 1; with no life left gameend = FFh (and returns it), else one
   life less (returns the lives left). */
char life_lose(void)
{
    register int i;

    dying_cnt = 0;
    for (i = 1000; i; i--)
        ball_read_tile();
    balldead = 1;
    if (!cur_life_ball)
        return gameend = 0xFF;
    else {
        cur_life_ball--;
        return cur_life_ball;
    }
}

/* Every 10 frames while exit_open_cur animates the exit cell (anim 5Ah). */
void exit_blink_tick(void)
{
    if (exit_open_cur) {
        if (s_exit_cnt0 != 9)
            s_exit_cnt0++;
        else {
            s_exit_cnt0 = 0;
            g_tanim_cell_ix = exitsquare;
            tileanim_start(0x5A);
        }
    }
}

/* g_tileu = the tile at the ball's cell. */
void ball_read_tile(void)
{
    g_tileu = level_now->tile[cell_ix];
}

/* Runs pathsteps[g_path][cur_path_step_ch] (a step past 16 is the next path's: PATHSTEP, bumpy.h). */
void ball_path_handler(void)
{
    (*PATHSTEP(g_path, cur_path_step_ch))();
}

/* PATH_RISE and PATH_RISE_B end: left or right hops; else under a TILE_CLIMB goes up; else down bounces
   with a sound; else goes up. */
void ball_rise_end(void)
{
    if (cmd & JOY_LEFT)
        ball_hop_left();
    else if (cmd & JOY_RIGHT)
        ball_hop_right();
    else if (cell_ix >= BOARD_COLS && level_now->tile[cell_ix - BOARD_COLS] == TILE_CLIMB)
        ball_go_up();
    else if (cmd & JOY_DOWN) {
        ball_bounce();
        if (sound_dev != SND_MT32)
            sfx_play(SFX_BOUNCE);
        else
            sfx_play(SFXM_FLY_END);
    } else
        ball_go_up();
}

/* PATH_REST: cycles its frame list (rest_sprites); left or right hops. */
void ball_rest_wait(void)
{
    unsigned char nframes, ticks;
    int16 *sprites;

    nframes = 0x21;
    ticks = 4;
    sprites = rest_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & JOY_LEFT)
        ball_hop_left();
    else if (cmd & JOY_RIGHT)
        ball_hop_right();
}

/* PATH_HANG (0Ah) end: s_cnt_down=8, PATH_HANG_WAIT (0Bh). */
void ball_hang_end(void)
{
    s_cnt_down = 8;
    ball_set_path(PATH_HANG_WAIT);
    ball_path_handler();
}

/* PATH_HANG_WAIT (0Bh): frame cycle, down -> PATH_UNHANG (0Ch). */
void ball_hang_wait(void)
{
    unsigned char nframes, ticks;
    int16 *sprites;

    nframes = 0x25;
    ticks = 6;
    sprites = hang_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & JOY_DOWN) {
        ball_set_path(PATH_UNHANG);
        ball_path_handler();
    }
}

/* PATH_UNHANG (0Ch) end: keys if on a tile or TILE_BLOCK below, else fall. */
void ball_unhang_end(void)
{
    if (g_tileu || level_now->tile[cell_ix + BOARD_COLS] == TILE_BLOCK)
        ball_on_keys();
    else
        ball_fall();
}

/* Left or right hops, down is ball_stay_down, else up. */
void ball_on_keys(void)
{
    if (cmd & JOY_LEFT)
        ball_hop_left();
    else if (cmd & JOY_RIGHT)
        ball_hop_right();
    else if (cmd & JOY_DOWN)
        ball_stay_down();
    else
        ball_go_up();
}

/* The down key (ball_on_keys, ball_land_nokey): on a TILE_TELEPORT enters it, on TILE_KILL_A or TILE_KILL_B loses a life
   (ball_burst_end); in every case it then goes on: the bounce sound, PATH_STAY_DOWN again, and on every
   ninth call tile animation 24h on the tile above. */
void ball_stay_down(void)
{
    if (g_tileu == TILE_TELEPORT)
        ball_enter_teleport();
    else if (g_tileu == TILE_KILL_A)
        ball_burst_end();
    else if (g_tileu == TILE_KILL_B)
        ball_burst_end();
    step_keys_no_down();
    sfx_play(sound_dev != SND_MT32 ? SFX_BOUNCE : SFXM_BOUNCE);
    s_cnt_down++;
    if (s_cnt_down == 9) {
        g_tanim_cell_ix = cell_ix - BOARD_COLS;
        tileanim_start(0x24);
        s_cnt_down = 0;
    }
    ball_set_path(PATH_STAY_DOWN);
    ball_path_handler();
}

/* PATH_TELEPORT (0Eh) end: the ball goes to the next TILE_TELEPORT in cell order (wrapping; with one
   teleport only, to itself), 13 pixels lower, with tile animation 27h and a sound, and rises from it
   (PATH_RISE_B). */
void ball_teleport(void)
{
    unsigned char i, done;

    done = 0;
    i = cell_ix;
    while (!done) {
        if (++i == BOARD_CELLS)
            i = 0;
        if (level_now->tile[i] == TILE_TELEPORT) {
            cell_ix = g_tanim_cell_ix = i;
            ball_place();
            the_by_cur = the_by_cur + 0x0D;
            tileanim_start(0x27);
            sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_TELEPORT);
            ball_set_path(PATH_RISE_B);
            ball_path_handler();
            done = 1;
        }
    }
}

/* The hop to the left, with its sound: PATH_HOP_L_STOP at the edge, else what wallpath_01 gives for the
   wall on the left, else PATH_HOP_L_BLOCK if that cell holds a TILE_BLOCK, else PATH_HOP_L. */
void ball_hop_left(void)
{
    unsigned char wpath;

    the_wall = 0;
    ball_hop_sound();
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(PATH_HOP_L_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if ((wpath = wallpath_01[the_wall]) != PATH_HOP_L)
            ball_set_path(wpath);
        else {
            cell_get_tile(b_wanim_square);
            ball_set_path(m_tile == TILE_BLOCK ? PATH_HOP_L_BLOCK : PATH_HOP_L);
        }
    }
    ball_path_handler();
}

/* The hop to the right: the mirror of ball_hop_left (wallpath_02; the wall is the ball's own cell's). */
void ball_hop_right(void)
{
    unsigned char wpath;

    the_wall = 0;
    ball_hop_sound();
    if (column_of_ball == BOARD_LAST_COL) {
        the_wall = 0x1F;
        ball_set_path(PATH_HOP_R_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if ((wpath = wallpath_02[the_wall]) != PATH_HOP_R)
            ball_set_path(wpath);
        else {
            cell_get_tile(cell_ix + 1);
            ball_set_path(m_tile == TILE_BLOCK ? PATH_HOP_R_BLOCK : PATH_HOP_R);
        }
    }
    ball_path_handler();
}

/* The hop to the left of PATH_HOP8_L: PATH_HOP8_L_STOP at the edge, else what wallpath_08 gives for the
   wall on the left, else PATH_HOP8_L_BLOCK if that cell holds a TILE_BLOCK, else PATH_HOP8_L. */
void ball_hop_left_8(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(PATH_HOP8_L_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if ((wpath = wallpath_08[the_wall]) != PATH_HOP8_L)
            ball_set_path(wpath);
        else {
            cell_get_tile(b_wanim_square);
            ball_set_path(m_tile == TILE_BLOCK ? PATH_HOP8_L_BLOCK : PATH_HOP8_L);
        }
    }
    ball_path_handler();
}

/* The hop to the right of PATH_HOP9_R: the mirror of ball_hop_left_8 (wallpath_09). */
void ball_hop_right_9(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (column_of_ball == BOARD_LAST_COL) {
        the_wall = 0x1F;
        ball_set_path(PATH_HOP9_R_STOP);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if ((wpath = wallpath_09[the_wall]) != PATH_HOP9_R)
            ball_set_path(wpath);
        else {
            cell_get_tile(cell_ix + 1);
            ball_set_path(m_tile == TILE_BLOCK ? PATH_HOP9_R_BLOCK : PATH_HOP9_R);
        }
    }
    ball_path_handler();
}

/* PATH_UP_CRUMBLE on TILE_CRUMBLE, else ball_up_path. */
void ball_go_up(void)
{
    jump_fx_val = enter_cur = 0;
    g_above = 0x0B;
    if (g_tileu == TILE_CRUMBLE)
        ball_set_path(PATH_UP_CRUMBLE);
    else
        ball_up_path();
    ball_path_handler();
}

/* Sound, bounce path by the tile above (tilefx) and its anim. */
void ball_up_path(void)
{
    unsigned char above, bounce, tanim, snd;

    if (done_path_no != PATH_RISE && done_path_no != PATH_STAY_DOWN && done_path_no != PATH_BURST) {
        snd = sound_dev != SND_MT32 ? upsnd_spk[enter_tile0] : upsnd_midi[enter_tile0];
        if (snd)
            sfx_play(snd);
    }
    if (cell_ix < BOARD_COLS)
        ball_set_path(PATH_RISE_BUMP);
    else {
        g_above = above = level_now->tile[g_tanim_cell_ix = cell_ix - BOARD_COLS];
        bounce = tilefx[above].bounce;
        tanim = tilefx[above].anim;
        ball_set_path(bounce);
        if (g_path == PATH_HANG)
            sfx_play(sound_dev != SND_MT32 ? SFX_BOUNCE : SFXM_BOUNCE);
        if (tanim)
            tileanim_start(tanim);
    }
}

/* Sets PATH_FALL and runs its first step. */
void ball_fall(void)
{
    ball_set_path(PATH_FALL);
    ball_path_handler();
}

/* Default path end: by tile under the ball. */
void ball_land(void)
{
    s_cnt_down = 8;
    if (cur_drop_anim_no || g_tileu == TILE_NONE) {
        cur_drop_anim_no = 0;
        if (cell_ix < BOARD_LAST_ROW)
            ball_fall();
        else
            ball_fall_off();
    } else {
        if (g_tileu == TILE_EXIT)
            sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_TELEPORT);
        if (g_tileu == TILE_LIFT)
            ball_lift_start();
        else if (g_tileu == TILE_REST)
            ball_land_rest();
        else
            ball_land_keys();
    }
}

/* Left/right/TILE_CARRY/TILE_TELEPORT or no key. */
void ball_land_keys(void)
{
    if (cmd & JOY_LEFT)
        ball_tile_move_l();
    else if (cmd & JOY_RIGHT)
        ball_tile_move_r();
    else if (g_tileu == TILE_CARRY)
        ball_end_tile0a();
    else if (g_tileu == TILE_TELEPORT)
        ball_enter_teleport();
    else
        ball_land_nokey();
}

/* No left or right key: ball_tile_move, unless the tile above is a TILE_CLIMB: then down is
   ball_stay_down, and otherwise the ball hangs (PATH_HANG, sound, tile animation 24h above). */
void ball_land_nokey(void)
{
    if (cell_ix < BOARD_COLS)
        ball_tile_move();
    else if (level_now->tile[g_tanim_cell_ix = cell_ix - BOARD_COLS] != TILE_CLIMB)
        ball_tile_move();
    else if (cmd & JOY_DOWN)
        ball_stay_down();
    else {
        sfx_play(sound_dev != SND_MT32 ? SFX_BOUNCE : SFXM_BOUNCE);
        tileanim_start(0x24);
        ball_set_path(PATH_HANG);
    }
}

/* ====================================================================================================
   Drawing the board
   ==================================================================================================== */

/* Draws the level background map (curlvl10). */
void board_draw_bg(void)
{
    unsigned char c;
    register int y, x;

    for (y = 0; y < 0x1A; y = y + 2)
        for (x = 0; x < 0x14; x++) {
            bgcell_clear(x, y, 1);
            if ((c = curlvl10->bg[x][y >> 1][0]) != 0)
                bgcell_draw(c, x, y, 1);
        }
}
#pragma option -a  /* from here to the end: menu_run's switch-table pad and the word-aligned local initialisers of copy_protect need it; board_draw_bg must stay outside */

/* Sets up board state and draws tiles, walls, items. */
void board_draw(void)
{
    unsigned char x, y, idx;
    int16 *q1;
    int16 *q2;
    struct s_animslot *p1;
    struct s_animslot *p2;
    register int v;

    /* No animation is running; slot 0 of each kind is borrowed below to draw the still frames. */
    tanim_slot0 = 0;
    tanim_slot1 = 0;
    tanim_slot2 = 0;
    wanim_slot0 = 0;
    wanim_slot1 = 0;
    wanim_slot2 = 0;
    wanim_slot3 = 0;
    p1 = tanim_slots[0];
    p2 = (struct s_animslot *)wanim_slots[0];
    the_on_tile = p1->state = 1;
    the_on_wall = p2->state = 1;
    slot_next0 = p1->frame = 1;
    slot_next1 = p2->frame = 1;
    /* The level's header: start and exit cells (stored from 1), the number of items, and the monster's
       cell, turn odds, path and sprite set. */
    cell_ix = level_now->startcell;
    if (cell_ix)
        cell_ix--;
    exitsquare = level_now->exitcell;
    if (exitsquare)
        exitsquare--;
    num_items = level_now->nitems;
    monster_cell_ix = cur_bum->moncell - 1;
    cur_mon_odds0 = cur_bum->monturn;
    g_monpath_cur = cur_bum->path;
    sprite_of_mon = monsprbase[cur_bum->monkind - 1];   /* the table counts from 1 */
    /* The background first; then, cell by cell (8 x 6), the tile's first frame, the wall's first frame (a
       wall hangs on the right of a cell: none in column 7) and the item's sprite (179h + item). */
    board_draw_save();
    for (y = 0; y < 6; y++)
        for (x = 0; x < 8; x++) {
            idx = (y << 3) + x;
            if ((v = level_now->tile[(y << 3) + x]) != 0) {
                v = tileframe0[v];
                q1 = animframes[v];
                p1->cell = idx;
                p1->dy = q1[0];
                p1->spr = q1[1];
                tileanim_render();
                tileanim_show();
            }
            if ((v = *(level_now->wall + (y << 3) + x)) != 0 && x != 7) {
                v = wallframe0[v];
                q2 = wallframes[v];
                p2->cell = idx;
                p2->dy = q2[0];
                p2->spr = q2[1];
                wallanim_render();
                wallanim_show();
            }
            if ((v = *(level_now->item + (y << 3) + x)) != 0) {
                txt_sprite->x = ((int16 *)cellxy)[(x << 1) + (y << 3 << 1)];
                txt_sprite->y = ((int16 *)cellxy)[(x << 1) + (y << 3 << 1) + 1];
                txt_sprite->spr = v + 0x179;
                sprite_draw(b_glyph);
            }
        }
    /* Give the two borrowed slots back. */
    p1->state = p1->frame = 0;
    p2->state = p2->frame = 0;
}

/* ====================================================================================================
   Loading a world and the game files; title; reset; sprites; screen wipe
   ==================================================================================================== */

/* Enters world world_id. From world 2 on, the copy protection question is asked first if it has not been
   (protect_state 0); a failed one (FFh) sends the player to world 1. Then: the world's map tables, the
   ball's first place on the map, the done marks cleared, and the world's three files (level files 0, 1
   and 8, the world's digit set in their names) read and unpacked into ptr_tiles, decbuf60 and bumbufv0. */
void world_load(void)
{
    int32 n;
    unsigned char i;
    register int fd;

    i = 1;
    if (world_id > 1 && !protect_state)
        copy_protect();
    if (protect_state == 0xFF)
        world_id = 1;
    s_map_table = map_nodes_tab[world_id - 1];
    b_mark_pos_tab = map_marks_tab[world_id - 1];
    choiceno = 1;
    map_xpos_cur = map_ypos_cur = 0x1F;
    if (world_id == 2 || world_id == 5)
        map_xpos_cur = 0x6F;
    while (s_map_table[i * 9] != 0xFF) {
        s_map_table[i * 9] = 0;
        i++;
    }
    file_table_set(levelfiles);
    levelfiles[0].name[1] = world_id + '0';
    levelfiles[1].name[1] = world_id + '0';
    levelfiles[8].name[1] = world_id + '0';
    fd = file_open(0, 4);
    n = file_read(fd, ptr_tiles, levelfiles[0].size, 0);
    file_close(fd);
    unpack_chunks(ptr_tiles, n, levelfiles[0].size);
    fd = file_open(1, 4);
    n = file_read(fd, decbuf60, levelfiles[1].size, 0);
    file_close(fd);
    unpack_chunks(decbuf60, n, levelfiles[1].size);
    fd = file_open(8, 4);
    n = file_read(fd, bumbufv0, levelfiles[8].size, 0);
    file_close(fd);
    unpack_chunks(bumbufv0, n, levelfiles[8].size);
}

/* Once per program: the title screen with its music (title_music borrows game_sheet and iobuf), then
   game file 0, the sprite bank, into game_sheet (sprite_bank_fixup), game file 1, a picture, unpacked into
   iobuf, and tiles_cut on it. */
void files_load_game(void)
{
    int32 n;
    register int fd;

    file_table_set(gamefiles);
    title_show();
    fd = file_open(0, 4);
    file_read(fd, game_sheet, gamefiles[0].size, 0);
    file_close(fd);
    sprite_bank_fixup(game_sheet);
    fd = file_open(1, 4);
    n = file_read(fd, iobuf, gamefiles[1].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    tiles_cut();
}

/* The title: game file 2, a packed picture, on page 1 with its palette (EGA: ega_map_title), shown; then
   title_music. */
void title_show(void)
{
    int32 n;
    unsigned char i;
    register int fd;

    fd = file_open(2, 4);
    n = file_read(fd, iobuf, gamefiles[2].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_title[i];
    }
    screen_wipe();
    FAR_PUT(blt_work->img, (unsigned char *)iobuf + PIC_HDR);
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dpage = 1;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_mem_to_page(blt_work);
    palette_store(iobuf, 0);
    palette_apply(0);
    page_flip(1);
    vsync_wait();
    CHECKPOINT(1);      /* the title is on the screen */
    title_music();
}

/* Reads game files 4 (into iobuf) and 5 (into game_sheet) and plays them as the music, again each time
   it ends, until fire; with no sound device, waits for any input. title_wait_seed grows by 7 per turn of
   the wait: copy_protect seeds the random numbers with it. */
void title_music(void)
{
    unsigned char done;
    register int fd;

    done = 0;
    fd = file_open(4, 4);
    file_read(fd, iobuf, gamefiles[4].size, 0);
    file_close(fd);
    fd = file_open(5, 4);
    file_read(fd, game_sheet, gamefiles[5].size, 0);
    file_close(fd);
    if (sound_dev != SND_NONE) {
        while (!done) {
            music_play(game_sheet, iobuf, 1);
            while (MUSIC_PLAYING() && !done) {
                title_wait_seed = title_wait_seed + 7;
                if (JOY_TEST(0) & JOY_FIRE)
                    done = 1;
            }
        }
        music_stop();
        if (!sound_dev) {
            timer_chan_stop(1);
            snd_silence();
        }
    } else {
        cmd = 0;
        while (!cmd) {
            input_poll();
            title_wait_seed = title_wait_seed + 7;
        }
    }
}

/* A level's start: clears the ball's, the animations' and the monster's counters and the queue of opening
   walls, places the ball and the monster on their cells, and starts the ball 12 pixels higher on the ten
   steps of ball_reset_path (g_path 0, from step 4). */
void ball_reset(void)
{
    cur_land_rest_cnt = 0;
    cur_path_step_ch = 0;
    spr_now = 0;
    dying_cnt = 0;
    the_on_tile = slot_next0 = 0;
    the_on_wall = slot_next1 = 0;
    cmd = 0;
    jump_fx_val = 0;
    cur_drop_anim_no = 0;
    enter_cur = 0;
    s_cnt_down = 0;
    redraw_p2 = 0;
    exit_open_cur = 0;
    s_exit_cnt0 = 0;
    b_mon_step_cnt = 0;
    b_mon_steps_left0 = 0;
    phase = 0;
    cur_open_wait_no = 0;
    the_wall_open = wall_open_queue;
    *the_wall_open = 0xFF;
    ball_place();
    mon_place();
    the_by_cur = the_by_cur - 12;
    g_path = 0;
    ball_path = ball_reset_path;
    steps_val = 0x0A;
    cur_path_step_ch = bflip = 4;
    ball_out_b0 = 0;
}

/* Waits for any input. */
void key_wait(void)
{
    cmd = 0;
    while (!cmd)
        input_poll();
}

/* Copies the level (bumtab80) into the work board level_now. */
void level_copy(void)
{
    register unsigned char i;

    cur_bum = bumtab80 + the_stage;
    curlvl10 = boardsr0 + the_stage;
    level_now = (struct s_level *)buf_board;
    for (i = 0; i < BOARD_CELLS; i++) {
        level_now->tile[i] = cur_bum->tile[i];
        level_now->wall[i] = cur_bum->wall[i];
        level_now->item[i] = cur_bum->item[i];
    }
    level_now->startcell = cur_bum->startcell;
    level_now->exitcell = cur_bum->exitcell;
    level_now->nitems = cur_bum->nitems;
    level_now->moncell = cur_bum->moncell;
    level_now->path = cur_bum->path;
    level_now->monturn = cur_bum->monturn;
}

/* The three sprite descriptors (txt_sprite: letters, items and the ball; the_mon_spr; hud_icons), all on
   the bank game_sheet, shown, not flipped. */
void sprites_setup(void)
{
    txt_sprite = (struct s_drawspr *)b_glyph;
    FAR_PUT(txt_sprite->bank, game_sheet);
    txt_sprite->shown = 1;
    txt_sprite->swap23 = 0;
    txt_sprite->flip = 0;
    txt_sprite->b4 = 0;
    txt_sprite->b3 = 0;
    the_mon_spr = (struct s_drawspr *)mon_spr;
    FAR_PUT(the_mon_spr->bank, game_sheet);
    the_mon_spr->shown = 1;
    the_mon_spr->swap23 = 0;
    the_mon_spr->flip = 0;
    the_mon_spr->b4 = 0;
    the_mon_spr->b3 = 0;
    hud_icons = (struct s_drawspr *)my_blk_hud_sprs;
    FAR_PUT(hud_icons->bank, game_sheet);
    hud_icons->shown = 1;
    hud_icons->swap23 = 0;
    hud_icons->flip = 0;
    hud_icons->b4 = 0;
    hud_icons->b3 = 0;
}

/* Blacks out page 0 from the edges in: ten rings, each four lines one unit thick with a frame's wait
   after each; then an all-zero palette. */
void screen_wipe(void)
{
    unsigned char i, w, h;
    int16 buf[50];
    register unsigned j;

    blt_work->c0 = 0;
    blt_work->c1 = 0;
    blt_work->c2 = 0;
    blt_work->c3 = 0;
    blt_work->dpage = 0;
    blt_work->mode = BLT_COPY;
    w = 0x14;
    h = 0x19;
    for (i = 0; i <= 9; i++) {
        blt_work->x = i;
        blt_work->y = i;
        blt_work->cw = w;
        blt_work->ch = 1;
        rect_fill(blt_work);
        vsync_wait();
        blt_work->y = 0x18 - i;
        rect_fill(blt_work);
        vsync_wait();
        w -= 2;
        blt_work->y = i;
        blt_work->cw = 1;
        blt_work->ch = h;
        rect_fill(blt_work);
        vsync_wait();
        blt_work->x = 0x13 - i;
        rect_fill(blt_work);
        vsync_wait();
        h -= 2;
    }
    for (j = 0; j < 50; j++)
        buf[j] = 0;
    palette_store(buf, 0);
    palette_apply(0);
    vsync_wait();
}

/* ====================================================================================================
   The main menu
   ==================================================================================================== */

/* The main menu: four lines, 0 play, 1 high scores, 2 the speed option (stepped in place), 3 password.
   Returns 0, 1 or 3. */
unsigned char menu_run(void)
{
    int32 n;
    unsigned char sel = 0;
    unsigned char res = 0xFF;
    unsigned char tab[3] = { 0xFF, 0xAA, 0 };
    unsigned char i;
    register int fd;

    /* The menu picture is file 18 of the game's table: read, unpack, and for EGA take its palette map from
       ega_map_menu. */
    fd = file_open(0x12, 4);
    n = file_read(fd, iobuf, gamefiles[18].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_menu[i];
    }
    /* Draw the picture on page 1 with the arrow sprites as the sprite bank; no keys pending, no slow-down. */
    draw_page_set(0);
    FAR_PUT(txt_sprite->bank, far_arrow_spr_buf);
    cmd = s_slow_bits = 0;
    screen_wipe();
    FAR_PUT(blt_work->img, (unsigned char *)iobuf + PIC_HDR);
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dpage = 1;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_mem_to_page(blt_work);
    palette_store(iobuf, 0);
    palette_apply(0);
    /* Until a line is chosen: show the current speed word, flip, copy the clean page back and draw the
       arrow at the selected line (16 pixels apart from y = 70h). */
    while (res == 0xFF) {
        FAR_PUT(blt_work->img, menu_speed_imgs[cur_speed_opt_no]);
        blt_work->sx = 0;
        blt_work->sy = 0;
        blt_work->w = 6;
        blt_work->h = 2;
        blt_work->x = 0x0B;
        blt_work->y = 0x12;
        blt_work->cw = 6;
        blt_work->ch = 2;
        blit_mem_to_page(blt_work);
        page_flip(1);
        page_copy(0, 1);
        txt_sprite->spr = 0;
        txt_sprite->x = 0x30;
        txt_sprite->y = (sel << 4) + 0x70;
        sprite_draw(b_glyph);
        vsync_wait();
        /* Up and down move the arrow over lines 0 to 3. Fire: lines 0 (play), 1 (high scores) and 3
           (password) end the menu with their number; line 2 steps the speed option 0, 1, 2. */
        input_poll();
        if ((cmd & JOY_UP) && sel != 0)
            sel--;
        else if ((cmd & JOY_DOWN) && sel < 3)
            sel++;
        else if (cmd & JOY_FIRE) {
            switch (sel) {
            case 0:
            case 1:
            case 3:
                res = sel;
                break;
            case 2:
                cur_speed_opt_no++;
                if (cur_speed_opt_no == 3)
                    cur_speed_opt_no = 0;
                break;
            }
        }
        cmd = 0;
        /* Wait until the stick or key is released, so that one press is one step. */
        while (JOY_TEST(0))
            ;
    }
    /* The speed option becomes a bit pattern (FFh, AAh, 0) that speed_wait reads; back to the game's
       sprite sheet and page. */
    s_slow_bits = tab[cur_speed_opt_no];
    FAR_PUT(txt_sprite->bank, game_sheet);
    draw_page_set(1);
    return res;
}

/* ====================================================================================================
   The world map
   ==================================================================================================== */

/* The world map: the ball moves between the levels' places with the arrows; fire on a level not yet done
   enters it (choiceno is the level, from 1); Esc gives the game up (gameend = FFh). */
void map_run(void)
{
    int32 n;
    unsigned char done, i;
    unsigned char *pal;
    register int fd;

    CHECKPOINT(2);      /* the world map (portable.h; nothing in the DOS build) */
    /* No slow-down on the map (the bits are put back at the end), no keys pending. */
    done = 0;
    last_sel = s_slow_bits;
    s_slow_bits = 0;
    cmd = 0;
    /* The world's map picture is file world_id + 7: read, unpack, and for EGA take the world's palette
       map. */
    file_table_set(gamefiles);
    fd = file_open(world_id + 7, 4);
    n = file_read(fd, iobuf, gamefiles[world_id + 7].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        pal = ega_map_world_tab[world_id - 1];
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = pal[i];
    }
    /* Draw the picture on page 1, then the score, the lives and the marks of the levels already done. */
    screen_wipe();
    FAR_PUT(blt_work->img, (unsigned char *)iobuf + PIC_HDR);
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dpage = 1;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_mem_to_page(blt_work);
    num_text_draw(s_game_score_cur, 7, 1, 8);
    lives_draw();
    map_marks_draw();
    /* The ball stands where it was left on the map (sprite 21h): draw it on page 0, show the page, and
       save the background under it for the moves. */
    choiceno = kept_choice_cur;
    palette_store(iobuf, 0);
    the_bx_cur = map_xpos_cur;
    the_by_cur = map_ypos_cur;
    spr_now = 0x21;
    page_copy(1, 0);
    ball_draw();
    palette_apply(0);
    page_flip(1);
    vsync_wait();
    ball_calc_rect();
    ball_keep_rect();
    ball_save_bg();
    ball_keep_rect();
    map_entry_set();
    /* The arrows move the ball from level to level along the map's links; fire enters the level under it
       (map_enter_level says whether it may); Esc (scan code 1) ends the game. */
    while (!done) {
        input_poll();
        if (cmd & JOY_UP)
            map_go_up();
        else if (cmd & JOY_DOWN)
            map_go_down();
        else if (cmd & JOY_LEFT)
            map_go_left();
        else if (cmd & JOY_RIGHT)
            map_go_right();
        else if (cmd & JOY_FIRE)
            done = map_enter_level();
        else if (KEY_DOWN(SCAN_ESC))
            done = gameend = 0xFF;
        cmd = 0;
    }
    s_slow_bits = last_sel;
}

/* map_spot = the map entry of choiceno (9 bytes each in s_map_table). */
void map_entry_set(void)
{
    map_spot = s_map_table + choiceno * 9;
}

/* Up on the map: byte 1 of the map entry is the entry above (0: none) and byte 2 the way there in
   pixels, walked 4 a frame. */
void map_go_up(void)
{
    unsigned char c;
    unsigned char *p;

    p = map_spot;
    c = p[1];
    if (c) {
        choiceno = c;
        map_entry_set();
        for (c = p[2] >> 2; c; c--) {
            the_by_cur = the_by_cur - 4;
            map_ball_frame();
        }
    }
}

/* Down: bytes 3 and 4 of the entry. */
void map_go_down(void)
{
    unsigned char c;
    unsigned char *p;

    p = map_spot;
    c = p[3];
    if (c) {
        choiceno = c;
        map_entry_set();
        for (c = p[4] >> 2; c; c--) {
            the_by_cur = the_by_cur + 4;
            map_ball_frame();
        }
    }
}

/* Left: bytes 5 and 6 of the entry. */
void map_go_left(void)
{
    unsigned char c;
    unsigned char *p;

    p = map_spot;
    c = p[5];
    if (c) {
        choiceno = c;
        map_entry_set();
        for (c = p[6] >> 2; c; c--) {
            the_bx_cur = the_bx_cur - 4;
            map_ball_frame();
        }
    }
}

/* Right: bytes 7 and 8 of the entry. */
void map_go_right(void)
{
    unsigned char c;
    unsigned char *p;

    p = map_spot;
    c = p[7];
    if (c) {
        choiceno = c;
        map_entry_set();
        for (c = p[8] >> 2; c; c--) {
            the_bx_cur = the_bx_cur + 4;
            map_ball_frame();
        }
    }
}

/* Redraws the map ball for one frame. */
void map_ball_frame(void)
{
    ball_keep_rect();
    ball_calc_rect();
    ball_restore_bg();
    ball_save_bg();
    ball_draw();
    page_flip(1);
    speed_wait();
}

/* Draws a mark on every map entry from 1 whose first byte is not 0, up to the FFh entry. Keeps choiceno in
   kept_choice_cur and leaves choiceno past the end: the caller puts it back. */
void map_marks_draw(void)
{
    unsigned char done;

    done = 0;
    kept_choice_cur = choiceno;
    choiceno = 1;
    do {
        map_entry_set();
        if (*map_spot == 0xFF)
            done = 1;
        else if (*map_spot)
            map_mark_draw();
        choiceno++;
    } while (!done);
}

/* Draws one done mark. */
void map_mark_draw(void)
{
    txt_sprite->spr = 0x1DA;
    txt_sprite->x = b_mark_pos_tab[(choiceno - 1) * 2] - 1;
    txt_sprite->y = b_mark_pos_tab[(choiceno - 1) * 2 + 1];
    sprite_draw(b_glyph);
}

/* Fire on the map: if the level under the ball is not done (byte 0 of its entry is 0), keeps the ball's
   map position, plays the entry (a sound, sprite CBh under the ball, the 22 steps of map_enter_path at
   speed AAh, a 50-frame pause) and returns 1; else returns 0. */
unsigned char map_enter_level(void)
{
    unsigned char *p;
    unsigned char r;

    r = 0;
    g_path = 0;
    map_ball_frame();
    map_ball_frame();
    map_entry_set();
    p = map_spot;
    if (!*p) {
        sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_TELEPORT);
        s_slow_bits = 0xAA;
        map_ypos_cur = the_by_cur;
        map_xpos_cur = the_bx_cur;
        ball_path = map_enter_path;
        steps_val = 0x16;
        the_bx_cur = the_bx_cur - 15;
        the_by_cur = the_by_cur + 3;
        spr_now = 0xCB;
        ball_restore_bg();
        ball_draw();
        ball_save_bg();
        the_bx_cur = the_bx_cur + 15;
        the_by_cur = the_by_cur - 3;
        spr_now = 0;
        ball_keep_rect();
        map_ball_rect();
        ball_draw();
        page_flip(1);
        speed_wait();
        ball_restore_bg();
        ball_save_bg();
        ball_draw();
        page_flip(1);
        speed_wait();
        do {
            ball_keep_rect();
            ball_path_step();
            ball_calc_rect();
            ball_restore_bg();
            ball_save_bg();
            ball_draw();
            page_flip(1);
            speed_wait();
        } while (steps_val);
        pause_50();
        r = 1;
    }
    return r;
}

/* Ball save rect, offset variant for the map. */
void map_ball_rect(void)
{
    register int x, y;

    x = txt_sprite->hx;
    y = txt_sprite->hy;
    s_ball_save_col_at = ((the_bx_cur - x + 0x0E) >> 4) - 1;
    s_ball_save_row_at = (the_by_cur - y - 10) >> 3;
    if (s_ball_save_col_at < 0)
        s_ball_save_col_at = 0;
    else if (s_ball_save_col_at > 0x12)
        s_ball_save_col_at = 0x12;
    if (s_ball_save_row_at < 0)
        s_ball_save_row_at = 0;
    else if (s_ball_save_row_at > 0x16)
        s_ball_save_row_at = 0x16;
}

/* ====================================================================================================
   End of a world, the won screen, the copy protection question
   ==================================================================================================== */

/* Waits 50 frames. */
void pause_50(void)
{
    frames_wait(0x32);
}

/* 1 if all levels of the world are done. */
unsigned char world_all_done(void)
{
    register unsigned char i;
    unsigned char r;

    for (r = i = 1; s_map_table[i * 9] != 0xFF; i++)
        r &= s_map_table[i * 9];
    return r;
}

/* The game is won (world 9 finished: world_id reached 0Ah): the high scores, then game file 17, the end
   picture, until a key; gameend = 1 and world_id = 1. */
void game_won_show(void)
{
    int32 n;
    unsigned char i;
    register int fd;

    hiscore_show();
    fd = file_open(0x11, 4);
    n = file_read(fd, iobuf, gamefiles[17].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_ending[i];
    }
    screen_wipe();
    FAR_PUT(blt_work->img, (unsigned char *)iobuf + PIC_HDR);
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dpage = 1;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_mem_to_page(blt_work);
    palette_store(iobuf, 0);
    palette_apply(0);
    page_flip(1);
    vsync_wait();
    cmd = 0;
    key_wait();
    gameend = world_id = 1;
}

/* The copy protection question, up to three times: a platform's sprite is shown and its number asked
   (left and right change it, fire accepts). A right answer leaves protect_state 1; three wrong ones leave
   FFh, and world_load then goes back to world 1. */
void copy_protect(void)
{
    unsigned char i, val, done, want;
    unsigned char tries = 0;
    int16 tab1[16] = { 0, 0, 70, 79, 81, 147, 159, 168, 180, 179, 190, 196, 202, 203, 218, 225 };
    unsigned char tab2[16] = { 0, 0, 4, 6, 7, 5, 15, 16, 24, 19, 28, 26, 25, 27, 17, 18 };
    register int fd, k;

    /* Draw and write straight to the visible page; the random seed is title_wait_seed. */
    draw_page_set(0);
    text_page_set(0);
    file_table_set(levelfiles);
    rnd_seed(title_wait_seed);
    /* Only a palette is needed: the head of the level file as scratch, the question's own 16 colours over
       it. */
    fd = file_open(1, 4);
    file_read(fd, decbuf60, (int32)PIC_HDR, 0);  /* only the first 0x63 bytes, as a palette scratch */
    file_close(fd);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)decbuf60;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_worlds[0][i];
    }
    for (i = 0; i < 16; i++)
        curlvl10->pal[i] = protect_pal[i];
    pal_from_level();
    tries = 0;
    /* Up to three questions. Each picks one of 14 platforms at random (k = 2..15): tab1 is its sprite,
       tab2 the number expected (from the manual, presumably). */
    while (tries < 3) {
        while ((k = rnd_word() & 0x0F) < 2)
            ;
        want = tab2[k];
        val = done = 0;
        protect_state = 1;
        screen_wipe();
        pal_set(game_pal);
        txt_sprite->spr = tab1[k];
        txt_sprite->x = 0x90;
        txt_sprite->y = 0x64;
        sprite_draw(b_glyph);
        text_at("Enter the platform number", 0x54, 0x87);
        num_text_draw(val, 2, 0x98, 0x96);
        /* Left and right change the number (0 to 99), fire accepts it. */
        while (!done) {
            cmd = 0;
            input_poll();
            if (cmd & JOY_FIRE)
                done = 1;
            else if ((cmd & JOY_LEFT) && val != 0) {
                val--;
                text_at("    ", 0x98, 0x96);
            } else if ((cmd & JOY_RIGHT) && val < 0x63) {
                val++;
                text_at("    ", 0x98, 0x96);
            }
            num_text_draw(val, 2, 0x98, 0x96);
            frames_wait(4);
        }
        /* A wrong answer sets protect_state to FFh and asks again (the next question sets it to 1 again);
           a right one ends the loop. */
        if (val != want) {
            text_at("ERROR", 0x8C, 0xA8);
            protect_state = 0xFF;
            tries++;
        } else
            tries = 0xFF;
    }
    text_page_set(1);
    draw_page_set(1);
}
