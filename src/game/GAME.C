/* target: GAME */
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

/* STARTUP.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt tile_spr_xy[96];
extern struct s_pt cellxy[96];
extern struct s_pt wall_spr_xy[96];
extern struct s_obj blitdesc;

/* GAME.C */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (ball_up_path) */
extern struct s_hs hiscores[7];
extern struct fileent gamefiles[19];

/* GAMEDAT1.C */
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (sound_dev == 4): a drum note (sfx_out) */
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char wasel_01[32];
extern unsigned char wasel_02[32];
extern unsigned char wasel_08[32];
extern unsigned char wasel_09[32];

#define OBJ(p) ((struct s_obj *)(p))

/* _BSS, DS:791A-A1B3, in address order (names chosen with bssnames.py). */
unsigned char cur_life_ball;                      /* DS:791A, name chosen */
char c_pad0[1];                         /* DS:791B, name chosen */
int map_xpos_cur;                               /* DS:791C, name chosen */
int map_ypos_cur;                               /* DS:791E, name chosen */
unsigned char cur_mon_odds0;                      /* DS:7920: the monster keeps its direction while the frame's random byte >= this (s_level.monturn); key fitted with bssorder.py --fit */
unsigned char m_tile;                      /* DS:7921, name chosen */
unsigned char enter_tile0;                      /* DS:7922, name chosen */
unsigned char enter_cur;                      /* DS:7923, name chosen */
unsigned char g_tileu;                      /* DS:7924, name chosen */
char pad40[1];                            /* DS:7925, name chosen */
void *iobuf;                             /* DS:7926, name chosen */
unsigned char cur_path_step_ch;                      /* DS:792A, name chosen */
char fill41[1];                         /* DS:792B, name chosen */
unsigned char g_path;                      /* DS:792C, name chosen */
char pad_30[1];                           /* DS:792D, name chosen */
unsigned char b_glyph[44];                 /* DS:792E, name chosen */
unsigned char mon_spr[44];                 /* DS:795A, name chosen */
unsigned char my_blk_hud_sprs[44];                 /* DS:7986, name chosen */
unsigned char world_id;                     /* DS:79B2, name chosen */
unsigned char mon_roll;                      /* DS:79B3: a random byte (rnd_word), drawn every frame; keys 192-211 keep its place, no readable name found (bssorder.py --fit) */
unsigned char cur_drop_anim_no;                      /* DS:79B4, name chosen */
unsigned char cur_speed_opt_no;                      /* DS:79B5, name chosen */
unsigned char kept_choice_cur;                      /* DS:79B6, name chosen */
unsigned char cur_open_wait_no;                      /* DS:79B7, name chosen */
unsigned char cur_cell_item_no;                      /* DS:79B8, name chosen */
unsigned char g_above;                      /* DS:79B9, name chosen */
int mon_xpos;                                 /* DS:79BA: the monster's x on screen (cell x + 7, then its path steps); fitted with bssorder.py --fit */
int mon_ypos;                                 /* DS:79BC: the monster's y (cell y + 7); fitted with bssorder.py --fit */
unsigned char cur_glyph_imgs_id[3][0x180];        /* DS:79BE, name chosen */
unsigned char cur_glyph_imgs2_at[4][256];          /* DS:7E3E, name chosen */
char h_pad_r0[4];                            /* DS:823E, name chosen */
unsigned char cur_land_rest_cnt;                       /* DS:8242, name chosen */
unsigned char phase;                       /* DS:8243: flips every frame; the monster moves on every other frame (likely); fitted with bssorder.py --fit */
unsigned char cmd;                   /* DS:8244: the player's input bits (joy_test) (likely); fitted with bssorder.py --fit */
char pad1[1];                           /* DS:8245, name chosen */
unsigned char *s_map_table;                    /* DS:8246, name chosen */
int spr_now;                                 /* DS:824A, name chosen */
unsigned char s_cnt_down;                       /* DS:824C, name chosen */
unsigned char steps_val;                       /* DS:824D, name chosen */
unsigned char b_speed1_img[768];               /* DS:824E, name chosen */
unsigned char choiceno;                     /* DS:854E, name chosen */
unsigned char s_slow_bits;                     /* DS:854F, name chosen */
unsigned char s_exit_cnt0;                     /* DS:8550, name chosen */
unsigned char the_wall;                     /* DS:8551, name chosen */
unsigned char done_path_no;                     /* DS:8552, name chosen */
char g_filler_x1[1];                           /* DS:8553, name chosen */
int *b_mark_pos_tab;                             /* DS:8554, name chosen */
int the_col_bg;                                 /* DS:8558, name chosen */
int the_row_bg;                                 /* DS:855A, name chosen */
unsigned char g_row_of_ball;                       /* DS:855C, name chosen */
unsigned char s_anim_timer0;                       /* DS:855D, name chosen */
unsigned char column_of_ball;                       /* DS:855E, name chosen */
char w_padding_z0[1];                          /* DS:855F, name chosen */
int monster_spr_idx;                              /* DS:8560, name chosen */
unsigned char g_monpath_cur;                      /* DS:8562: the monster's current path script (s_level.path to start); keys 590-594: g_monpath_cur fits (held live in mon_think: 4 while it went right) */
unsigned char b_mon_step_cnt;                      /* DS:8563, name chosen */
unsigned char b_enemy_col_no;                      /* DS:8564, name chosen */
unsigned char b_enemy_row_no;                      /* DS:8565, name chosen */
unsigned char b_wall_slot_no;                      /* DS:8566, name chosen */
char b_never_used_f0[5];                          /* DS:8567, name chosen */
unsigned char the_slot0;                      /* DS:856C, name chosen */
unsigned char balldead;                     /* DS:856D, name chosen */
unsigned char cell_ix;                     /* DS:856E, name chosen */
unsigned char g_tanim_cell_ix;                     /* DS:856F, name chosen */
unsigned char b_wanim_square;                     /* DS:8570, name chosen */
unsigned char monster_cell_ix;                     /* DS:8571: the monster's cell (0xFF: none; s_level.moncell - 1); key 626 exactly; name fitted with bssorder.py --check */
unsigned char exitsquare;                     /* DS:8572, name chosen */
char g_never_used_j0[1];                          /* DS:8573, name chosen */
struct s_hs *recptr;                     /* DS:8574, name chosen */
unsigned char slot_next0;                      /* DS:8578, name chosen */
unsigned char slot_next1;                      /* DS:8579, name chosen */
int s_bg_col_kept0;                                 /* DS:857A, name chosen */
int s_row_of_kept0;                                 /* DS:857C, name chosen */
unsigned char *the_io_ptr;                  /* DS:857E, name chosen */
unsigned char the_cut_blk[768];             /* DS:8582, name chosen */
int the_x_ball0;                                 /* DS:8882, name chosen */
struct s_drawspr *txt_sprite;                   /* DS:8884: sprite view of b_glyph: text glyphs (0x175 + char) and single sprites; it must keep key 660 exactly (a tie); txt_sprite has it */
unsigned char tmp_blk[768];             /* DS:8888, name chosen */
unsigned char the_bar_blk[768];             /* DS:8B88, name chosen */
int the_y_ball0;                                 /* DS:8E88, name chosen */
unsigned char last_sel;                      /* DS:8E8A, name chosen */
unsigned char the_on_tile;                      /* DS:8E8B, name chosen */
unsigned char the_on_wall;                      /* DS:8E8C, name chosen */
unsigned char m_tile_img_cur[1024];            /* DS:8E8D, name chosen */
unsigned char gameend;                      /* DS:928D, name chosen */
int s_prev_col_cur;                                 /* DS:928E, name chosen */
int the_bx_cur;                                 /* DS:9290, name chosen */
int the_by_cur;                                 /* DS:9292, name chosen */
unsigned char the_bg_mon0[1024];              /* DS:9294, name chosen */
unsigned char screen_save_pos[1280];              /* DS:9694, name chosen */
int was_row;                                 /* DS:9B94, name chosen */
struct s_pal *g_palette_of_pic;                     /* DS:9B96, name chosen */
int g_col_of_cell_ix;                                 /* DS:9B9A, name chosen */
int wb;                                 /* DS:9B9C, name chosen */
struct s_drawspr *the_mon_spr;                   /* DS:9B9E: sprite view of mon_spr: the monster, moved by the path scripts (s_path); key 692, name fitted with bssorder.py --fit */
int cell_row;                              /* DS:9BA2, name chosen */
int cur_ball_w;                              /* DS:9BA4, name chosen */
unsigned char *the_wall_open;                   /* DS:9BA6, name chosen */
unsigned char *map_spot;                   /* DS:9BAA, name chosen */
unsigned char bflip;                     /* DS:9BAE: the ball path's flip (negates dx); fitted with bssorder.py --fit */
unsigned char tile_cut_b[384];                /* DS:9BAF, name chosen */
unsigned char mflip;                     /* DS:9D2F: the monster path's flip (negates dx); fitted with bssorder.py --fit */
unsigned char g_finished_board;                     /* DS:9D30, name chosen */
char p_pad90[1];                           /* DS:9D31, name chosen */
int rest_h_id;                               /* DS:9D32, name chosen */
int rest_w_id;                               /* DS:9D34, name chosen */
int s_ball_save_col_at;                               /* DS:9D36, name chosen */
int s_ball_save_row_at;                               /* DS:9D38, name chosen */
unsigned char the_cut_img_at[384];             /* DS:9D3A, name chosen */
unsigned char the_img_cut_at[256];             /* DS:9EBA, name chosen */
unsigned char the_cut_part[256];             /* DS:9FBA, name chosen */
int *g_mon_script_ptr;                              /* DS:A0BA, name chosen */
unsigned char *b_tanim_step_cur;                    /* DS:A0BE, name chosen */
unsigned char *wanim_sp;                    /* DS:A0C2, name chosen */
void *game_sheet;                             /* DS:A0C6, name chosen */
int save_col0;                              /* DS:A0CA, name chosen */
int cur_y_cnt;                              /* DS:A0CC, name chosen */
unsigned char dying_cnt;                     /* DS:A0CE: 1 when the ball dies, +1 per run of death script 0x2E; at 3 a life is lost (likely); fitted with bssorder.py --fit */
unsigned char num_items;                     /* DS:A0CF, name chosen */
struct s_drawspr *hud_icons;                     /* DS:A0D0: sprite view of my_blk_hud_sprs: a row of cur_life_ball icons at the top; key 792, name fitted with bssorder.py --fit */
long s_game_score_cur;                              /* DS:A0D4, name chosen */
struct s_level *level_now;                    /* DS:A0D8, name chosen */
unsigned char the_aframe_no;                     /* DS:A0DC, name chosen */
char h_fill80[1];                           /* DS:A0DD, name chosen */
int sprite_of_mon;                                 /* DS:A0DE: the monster's first sprite (monsprbase[monkind - 1]); keys 808-809 only, no readable name fits (bssorder.py --fit) */
unsigned char shut_over_now;                     /* DS:A0E0, name chosen */
unsigned char shut_down_now;                     /* DS:A0E1, name chosen */
unsigned char shut_left_now;                     /* DS:A0E2, name chosen */
char h_fill90[1];                           /* DS:A0E3, name chosen */
unsigned char buf_board[194];               /* DS:A0E4, name chosen */
unsigned char board_wall_color0;                     /* DS:A1A6, name chosen */
unsigned char jump_fx_val;                     /* DS:A1A7, name chosen */
unsigned char redraw_p2;                     /* DS:A1A8, name chosen */
unsigned char ball_out_b0;                     /* DS:A1A9, name chosen */
unsigned char monster_caught_flag;                     /* DS:A1AA, name chosen */
char p_fill90[1];                           /* DS:A1AB, name chosen */
int *ball_path;                             /* DS:A1AC: the ball's movement script, 3 bytes a step; fitted with bssorder.py --fit */
unsigned char b_mon_steps_left0;                       /* DS:A1B0, name chosen */
unsigned char exit_open_cur;                       /* DS:A1B1, name chosen */
unsigned char right_shut;                       /* DS:A1B2, name chosen */
char h_filler_50[1];                          /* DS:A1B3, name chosen */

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
int protect_pal[16] = {
    0x0000, 0x0200, 0x0300, 0x5007, 0x4200, 0x0203, 0x0004, 0x2005,
    0x3006, 0x2100, 0x3200, 0x2700, 0x3702, 0x1304, 0x4304, 0x0100
};
unsigned char *menu_speed_imgs[3] = { the_bar_blk, b_speed1_img, the_cut_blk };
struct s_tilefx tilefx[48] = {
    { 3, 0 }, { 6, 64 }, { 6, 65 }, { 6, 66 }, { 0, 0 }, { 43, 67 }, { 43, 68 }, { 6, 69 },
    { 6, 70 }, { 6, 71 }, { 6, 72 }, { 7, 0 }, { 6, 73 }, { 6, 74 }, { 10, 36 }, { 6, 39 },
    { 3, 51 }, { 6, 76 }, { 44, 0 }, { 6, 77 }, { 43, 87 }, { 43, 88 }, { 6, 78 }, { 6, 79 },
    { 6, 80 }, { 3, 63 }, { 6, 81 }, { 6, 82 }, { 6, 83 }, { 6, 84 }, { 44, 85 }, { 6, 86 },
    { 6, 0 }, { 6, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }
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
int ball_hit_l = 0x0000;
int ball_hit_r = 0x0000;
int ball_hit_t = 0x0000;
int ball_hit_b = 0x0000;
int mon_hit_l = 0x0000;
int mon_hit_r = 0x0000;
int mon_hit_t = 0x0000;
int mon_hit_b = 0x0000;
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
int *map_marks_tab[9] = {
    (int *)map_marks_w1,
    (int *)map_marks_w2,
    (int *)map_marks_w3,
    (int *)map_marks_w4,
    (int *)map_marks_w5,
    (int *)map_marks_w6,
    (int *)map_marks_w7,
    (int *)map_marks_w8,
    (int *)map_marks_w9
};
int map_enter_path[67] = {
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
int title_wait_seed = 0x1E61;
/* @@DATA_END */

/* Copies the level, draws the board, resets the ball. */
void level_setup(void)
{
    level_copy();
    board_draw();
    ball_reset();
    balldead = g_finished_board = 0;
}

/* Main loop: menu, world map, level loop per frame, lose/win. */
void game_run(void)
{
    unsigned char c;

    sprites_setup();
    files_load_game();
restart:    /* goto kept: the original jumps back here from inside the loop below; no structured form tried matched */
    gameend = 0;
    cur_life_ball = 5;
    s_game_score_cur = cur_speed_opt_no = 0;
    while ((c = menu_run()) != 0) {
        if (c == 1)
            hiscore_show();
        else
            password_enter();
    }
    world_load();
    while (!gameend) {
        map_run();
        if (gameend == 0xFF) {
            gameover_show();
            goto restart;
        }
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
        while (gameend == 0 && balldead == 0 && g_finished_board == 0) {
            mon_roll = rnd_word();
            ball_keep_rect();
            mon_keep_rect();
            ball_path_step();
            mon_path_step();
            ball_calc_rect();
            mon_calc_rect();
            tileanim_step();
            wallanim_step();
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
            wall_open_step();
            game_keys();
            mon_think();
            mon_check_catch();
            exit_blink_tick();
            if (key_down(0x19))
                game_pause();
        }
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

/* Shows YOUR PASSWORD and the world's password. */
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
    file_read(fd, the_io_ptr, (long)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == 1) {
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
    while (!(joy_test(0) & 0x10))
        ;
    draw_page_set(1);
    file_table_set(levelfiles);
}

/* ENTER YOUR PASSWORD, checks it, sets world_id. */
void password_enter(void)
{
    char *m1[1] = { "ENTER YOUR PASSWORD" };
    char *m2[1] = { " PASSWORD OK  " };
    char *m3[1] = { "PASSWORD ERROR" };
    char *p;
    unsigned char col, row, ch, j, r, i;
    register int fd;

    file_table_set(gamefiles);
    draw_page_set(0);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    file_read(fd, the_io_ptr, (long)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    vsync_wait();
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

/* Shows GAME OVER. */
void gameover_show(void)
{
    char *msg[1] = { "GAME OVER" };
    char *p;
    unsigned char col, row, ch, j, i;
    register int fd;

    file_table_set(gamefiles);
    draw_page_set(0);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    file_read(fd, the_io_ptr, (long)PIC_HDR, 0);
    file_close(fd);
    if (video_mode == 1) {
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
    if (monster_cell_ix != 0xFF) {
        s_prev_col_cur = the_col_bg;
        was_row = the_row_bg;
        the_col_bg = save_col0;
        the_row_bg = cur_y_cnt;
    }
}

/* Applies one (frame,dx,dy) step of ball_path. */
void ball_path_step(void)
{
    if (!cur_land_rest_cnt && steps_val && g_path != 5 && g_path != 0x0B && g_path != 0x1C) {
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

/* Advances the 3 tile animation slots' frame scripts. */
void tileanim_step(void)
{
    int *q;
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

/* Advances the 4 wall animation slots' frame scripts. */
void wallanim_step(void)
{
    int *q;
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

/* Redraws each active tile anim slot into page 1 and saves it to cur_glyph_imgs_id. */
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
            blt_save70->dst = cur_glyph_imgs_id[i];
            blt_save70->mode = BLT_COPY;
            if (k & 1)
                blt_save70->mode = blt_save70->mode | BLT_SXHALF;
            blit_page_to_mem(blt_save70);
        }
        i++;
    } while (c != 0xFF);
}

/* Same for wall anim slots (masked), saved to cur_glyph_imgs2_at. */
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
                blt_wall_mask->img = the_cut_part;
                blit_mem_to_mem(blt_wall_mask);
                blt_wall_mask->img = the_img_cut_at;
            } else {
                blt_wall_mask->img = the_img_cut_at;
                blit_mem_to_mem(blt_wall_mask);
                blt_wall_mask->img = the_cut_part;
            }
            blt_wall_mask->x = x;
            blt_wall_mask->y = y;
            blit_mem_to_page(blt_wall_mask);
            blt_wall_mask->img = tmp_blk;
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
            blt_save71->dst = cur_glyph_imgs2_at[i];
            blit_page_to_mem(blt_save71);
        }
        i++;
    } while (c != 0xFF);
}

/* Restores the background under the monster (blt_restarea). */
void mon_restore_bg(void)
{
    if (monster_cell_ix != 0xFF) {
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
            blt_rest70->img = cur_glyph_imgs_id[i];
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
            blt_rest71->img = cur_glyph_imgs2_at[i];
            blt_rest71->x = wallxy[k].x;
            blt_rest71->y = wallxy[k].y;
            blit_mem_to_page(blt_rest71);
        }
        i++;
    } while (c != 0xFF);
}

/* Saves the screen under the ball (blt_savel3), clipped. */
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

/* Saves the screen under the monster (blt_savearea). */
void mon_save_bg(void)
{
    if (monster_cell_ix != 0xFF) {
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
    if (monster_cell_ix != 0xFF) {
        the_mon_spr->spr = sprite_of_mon + monster_spr_idx;
        the_mon_spr->x = mon_xpos;
        the_mon_spr->y = mon_ypos;
        sprite_draw(mon_spr);
    }
}

/* F1-F5 speed, Esc lose a life, F10 quit; then caught/path step/path end. */
void game_keys(void)
{
    if (key_down(0x3B))
        s_slow_bits = 0;
    else if (key_down(0x3C))
        s_slow_bits = 0x88;
    else if (key_down(0x3D))
        s_slow_bits = 0xAA;
    else if (key_down(0x3E))
        s_slow_bits = 0xEE;
    else if (key_down(0x3F))
        s_slow_bits = 0xFF;
    else if (key_down(1))
        life_lose();
    else if (key_down(0x44)) {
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

/* Cmd = input bits if any (1 up 2 down 4 left 8 right 10h fire). */
void input_poll(void)
{
    char c;

    if ((c = joy_test(0)) != 0)
        cmd = c;
}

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

/* Path 30h end: level done (g_finished_board), marks the map entry done. */
void ball_exit_end(void)
{
    ball_out_b0 = g_finished_board = 1;
    map_entry_set();
    *map_spot = 1;
}

/* Path 21h end: if wall 8 sound + ball_right_26, else path 24h. */
void ball_wall_l_end(void)
{
    if (the_wall == 8) {
        sfx_play(sound_dev != 4 ? 0x0F : 0x2B);
        ball_fly_r_end();
    } else
        g_path = 0x24;
}

/* Path 22h end: if wall 8 sound + ball_left_25, else path 23h. */
void ball_wall_r_end(void)
{
    if (the_wall == 8) {
        sfx_play(sound_dev != 4 ? 0x0F : 0x2B);
        ball_fly_l_end();
    } else
        g_path = 0x23;
}

/* Path 23h: cycles a frame list; on down resumes a left hop. */
void ball_stuck_r_wait(void)
{
    unsigned char nframes, ticks;
    int *sprites;

    nframes = 0x0B;
    ticks = 5;
    sprites = stuck_r_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & 2)
        ball_unstick_l();
}

/* Restarts path 1 (hop left) from step 9. */
void ball_unstick_l(void)
{
    g_path = 1;
    ball_path = unstick_l_path;
    steps_val = 4;
    cur_path_step_ch = bflip = 9;
    b_wanim_square = cell_ix;
    wallanim_start(0x16);
    ball_path_handler();
}

/* Path 24h: cycles a frame list; on down resumes a right hop. */
void ball_stuck_l_wait(void)
{
    unsigned char nframes, ticks;
    int *sprites;

    nframes = 0x0B;
    ticks = 5;
    sprites = stuck_l_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & 2)
        ball_unstick_r();
}

/* Restarts path 2 (hop right) from step 9. */
void ball_unstick_r(void)
{
    g_path = 2;
    ball_path = unstick_r_path;
    steps_val = 4;
    cur_path_step_ch = 9;
    bflip = 0;
    b_wanim_square = cell_ix - 1;
    wallanim_start(0x16);
    ball_path_handler();
}

/* Two-cell hop left, checking walls (paths 38h/3Ah/34h/36h/1Ah). */
void ball_longhop_left(void)
{
    the_wall = 0;
    sfx_play(sound_dev != 4 ? 2 : 0x26);
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(0x38);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if (wallpath_1a1[the_wall] == 0x38)
            ball_set_path(0x38);
        else {
            cell_get_tile(cell_ix - 1);
            if (m_tile == 0x0B)
                ball_set_path(0x3A);
            else if (column_of_ball == 1) {
                the_wall = 0x1F;
                ball_set_path(0x34);
            } else {
                cell_get_wall(b_wanim_square = cell_ix - 2);
                if (wallpath_1a2[the_wall] == 0x34)
                    ball_set_path(0x34);
                else {
                    cell_get_tile(cell_ix - 2);
                    ball_set_path(m_tile == 0x0B ? 0x36 : 0x1A);
                }
            }
        }
    }
    ball_path_handler();
}

/* Two-cell hop right (paths 39h/3Bh/35h/37h/1Bh). */
void ball_longhop_right(void)
{
    the_wall = 0;
    sfx_play(sound_dev != 4 ? 2 : 0x26);
    if (column_of_ball == 7) {
        the_wall = 0x1F;
        ball_set_path(0x39);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if (wallpath_1b1[the_wall] == 0x39)
            ball_set_path(0x39);
        else {
            cell_get_tile(cell_ix + 1);
            if (m_tile == 0x0B)
                ball_set_path(0x3B);
            else if (column_of_ball == 6) {
                the_wall = 0x1F;
                ball_set_path(0x35);
            } else {
                cell_get_wall(b_wanim_square = cell_ix + 1);
                if (wallpath_1b2[the_wall] == 0x35)
                    ball_set_path(0x35);
                else {
                    cell_get_tile(cell_ix + 2);
                    ball_set_path(m_tile == 0x0B ? 0x37 : 0x1B);
                }
            }
        }
    }
    ball_path_handler();
}

/* Path 25h end: down/fire (cmd & 0x12; was up/fire) -> 32h, else left with wall check. */
void ball_fly_l_end(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (cmd & 0x12) {
        sfx_play(sound_dev != 4 ? 0x15 : 0x2A);
        ball_set_path(0x32);
    } else if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(0x27);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        wpath = wallpath_25[the_wall];
        if (wpath != 0x25)
            ball_set_path(wpath);
        else
            ball_left_25();
    }
    ball_path_handler();
}

/* Path 29h/25h after the left wall check. */
void ball_left_25(void)
{
    cell_get_tile(cell_ix - 1);
    ball_set_path(m_tile == 0x0B ? 0x29 : 0x25);
}

/* Path 26h end: down/fire (cmd & 0x12; was up/fire) -> 33h, else right with wall check. */
void ball_fly_r_end(void)
{
    unsigned char wpath;

    if (cmd & 0x12) {
        sfx_play(sound_dev != 4 ? 0x15 : 0x2A);
        ball_set_path(0x33);
    } else if (column_of_ball == 7) {
        the_wall = 0x1F;
        ball_set_path(0x28);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        wpath = wallpath_26[the_wall];
        if (wpath != 0x26)
            ball_set_path(wpath);
        else
            ball_right_26();
    }
    ball_path_handler();
}

/* Path 2Ah/26h after the right wall check. */
void ball_right_26(void)
{
    cell_get_tile(cell_ix + 1);
    ball_set_path(m_tile == 0x0B ? 0x2A : 0x26);
}

/* Caught by the monster: dying_cnt=1, path 2Eh. */
void ball_caught(void)
{
    dying_cnt = 1;
    monster_caught_flag = cur_path_step_ch = 0;
    ball_set_path(0x2E);
}

/* Loses a life (paths 10h/2Ch end; deadly tiles 12h/1Fh). */
void ball_burst_end(void)
{
    life_lose();
}

/* Loses a life (path 2Dh end, falling out). */
void ball_fell_off_end(void)
{
    life_lose();
}

/* Path 2Eh end: repeat 3 times then lose a life. */
void ball_dying_step(void)
{
    if (++dying_cnt == 3)
        life_lose();
    else {
        ball_set_path(0x2E);
        ball_path_handler();
    }
}

/* Pause, balldead=1, lives-- or gameend=FFh. */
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

/* G_tileu = tile at the ball's cell. */
void ball_read_tile(void)
{
    g_tileu = level_now->tile[cell_ix];
}

/* Runs pathsteps[g_path][cur_path_step_ch]. */
void ball_path_handler(void)
{
    (*pathsteps[g_path][cur_path_step_ch])();
}

/* Paths 3/0Fh end: left/right hops, up under tile 0Eh, down bounce. */
void ball_rise_end(void)
{
    if (cmd & 4)
        ball_hop_left();
    else if (cmd & 8)
        ball_hop_right();
    else if (cell_ix >= 8 && level_now->tile[cell_ix - 8] == 0x0E)
        ball_go_up();
    else if (cmd & 2) {
        ball_bounce();
        if (sound_dev != 4)
            sfx_play(0x14);
        else
            sfx_play(0x2A);
    } else
        ball_go_up();
}

/* Path 5: frame cycle, left/right hops. */
void ball_rest_wait(void)
{
    unsigned char nframes, ticks;
    int *sprites;

    nframes = 0x21;
    ticks = 4;
    sprites = rest_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & 4)
        ball_hop_left();
    else if (cmd & 8)
        ball_hop_right();
}

/* Path 0Ah end: s_cnt_down=8, path 0Bh. */
void ball_hang_end(void)
{
    s_cnt_down = 8;
    ball_set_path(0x0B);
    ball_path_handler();
}

/* Path 0Bh: frame cycle, down -> path 0Ch. */
void ball_hang_wait(void)
{
    unsigned char nframes, ticks;
    int *sprites;

    nframes = 0x25;
    ticks = 6;
    sprites = hang_sprites;
    ball_anim_tick(nframes, ticks, sprites);
    if (cmd & 2) {
        ball_set_path(0x0C);
        ball_path_handler();
    }
}

/* Path 0Ch end: keys if on a tile or 0Bh below, else fall. */
void ball_unhang_end(void)
{
    if (g_tileu || level_now->tile[cell_ix + 8] == 0x0B)
        ball_on_keys();
    else
        ball_fall();
}

/* Left/right hop, down climb, else up. */
void ball_on_keys(void)
{
    if (cmd & 4)
        ball_hop_left();
    else if (cmd & 8)
        ball_hop_right();
    else if (cmd & 2)
        ball_stay_down();
    else
        ball_go_up();
}

/* Path 0Dh with sound and tile-above anim; deadly tiles kill. */
void ball_stay_down(void)
{
    if (g_tileu == 0x0F)
        ball_enter_teleport();
    else if (g_tileu == 0x12)
        ball_burst_end();
    else if (g_tileu == 0x1F)
        ball_burst_end();
    step_keys_no_down();
    sfx_play(sound_dev != 4 ? 0x14 : 9);
    s_cnt_down++;
    if (s_cnt_down == 9) {
        g_tanim_cell_ix = cell_ix - 8;
        tileanim_start(0x24);
        s_cnt_down = 0;
    }
    ball_set_path(0x0D);
    ball_path_handler();
}

/* Path 0Eh end: moves to the next tile 0Fh. */
void ball_teleport(void)
{
    unsigned char i, done;

    done = 0;
    i = cell_ix;
    while (!done) {
        if (++i == 0x30)
            i = 0;
        if (level_now->tile[i] == 0x0F) {
            cell_ix = g_tanim_cell_ix = i;
            ball_place();
            the_by_cur = the_by_cur + 0x0D;
            tileanim_start(0x27);
            sfx_play(sound_dev != 4 ? 3 : 0x28);
            ball_set_path(0x0F);
            ball_path_handler();
            done = 1;
        }
    }
}

/* Hop left, wall check (wallpath_01). */
void ball_hop_left(void)
{
    unsigned char wpath;

    the_wall = 0;
    ball_hop_sound();
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(0x12);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if ((wpath = wallpath_01[the_wall]) != 1)
            ball_set_path(wpath);
        else {
            cell_get_tile(b_wanim_square);
            ball_set_path(m_tile == 0x0B ? 0x16 : 1);
        }
    }
    ball_path_handler();
}

/* Hop right, wall check (wallpath_02). */
void ball_hop_right(void)
{
    unsigned char wpath;

    the_wall = 0;
    ball_hop_sound();
    if (column_of_ball == 7) {
        the_wall = 0x1F;
        ball_set_path(0x13);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if ((wpath = wallpath_02[the_wall]) != 2)
            ball_set_path(wpath);
        else {
            cell_get_tile(cell_ix + 1);
            ball_set_path(m_tile == 0x0B ? 0x17 : 2);
        }
    }
    ball_path_handler();
}

/* Path 8 hop left (tilemove 8), wall check. */
void ball_hop_left_8(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (!column_of_ball) {
        the_wall = 0x1F;
        ball_set_path(0x14);
    } else {
        cell_get_wall(b_wanim_square = cell_ix - 1);
        if ((wpath = wallpath_08[the_wall]) != 8)
            ball_set_path(wpath);
        else {
            cell_get_tile(b_wanim_square);
            ball_set_path(m_tile == 0x0B ? 0x18 : 8);
        }
    }
    ball_path_handler();
}

/* Path 9 hop right (tilemove 9), wall check. */
void ball_hop_right_9(void)
{
    unsigned char wpath;

    the_wall = 0;
    if (column_of_ball == 7) {
        the_wall = 0x1F;
        ball_set_path(0x15);
    } else {
        cell_get_wall(b_wanim_square = cell_ix);
        if ((wpath = wallpath_09[the_wall]) != 9)
            ball_set_path(wpath);
        else {
            cell_get_tile(cell_ix + 1);
            ball_set_path(m_tile == 0x0B ? 0x19 : 9);
        }
    }
    ball_path_handler();
}

/* Path 2Fh on tile 11h, else ball_up_path. */
void ball_go_up(void)
{
    jump_fx_val = enter_cur = 0;
    g_above = 0x0B;
    if (g_tileu == 0x11)
        ball_set_path(0x2F);
    else
        ball_up_path();
    ball_path_handler();
}

/* Sound, bounce path by the tile above (tilefx) and its anim. */
void ball_up_path(void)
{
    unsigned char above, bounce, tanim, snd;

    if (done_path_no != 3 && done_path_no != 0x0D && done_path_no != 0x10) {
        snd = sound_dev != 4 ? upsnd_spk[enter_tile0] : upsnd_midi[enter_tile0];
        if (snd)
            sfx_play(snd);
    }
    if (cell_ix < 8)
        ball_set_path(6);
    else {
        g_above = above = level_now->tile[g_tanim_cell_ix = cell_ix - 8];
        bounce = tilefx[above].bounce;
        tanim = tilefx[above].anim;
        ball_set_path(bounce);
        if (g_path == 0x0A)
            sfx_play(sound_dev != 4 ? 0x14 : 9);
        if (tanim)
            tileanim_start(tanim);
    }
}

/* Path 4. */
void ball_fall(void)
{
    ball_set_path(4);
    ball_path_handler();
}

/* Default path end: by tile under the ball. */
void ball_land(void)
{
    s_cnt_down = 8;
    if (cur_drop_anim_no || g_tileu == 0) {
        cur_drop_anim_no = 0;
        if (cell_ix < 0x28)
            ball_fall();
        else
            ball_fall_off();
    } else {
        if (g_tileu == 0x20)
            sfx_play(sound_dev != 4 ? 3 : 0x28);
        if (g_tileu == 0x16)
            ball_lift_start();
        else if (g_tileu == 3)
            ball_land_rest();
        else
            ball_land_keys();
    }
}

/* Left/right/tile 0Ah/0Fh or no key. */
void ball_land_keys(void)
{
    if (cmd & 4)
        ball_tile_move_l();
    else if (cmd & 8)
        ball_tile_move_r();
    else if (g_tileu == 0x0A)
        ball_end_tile0a();
    else if (g_tileu == 0x0F)
        ball_enter_teleport();
    else
        ball_land_nokey();
}

/* Tilemove, or climb under tile 0Eh. */
void ball_land_nokey(void)
{
    if (cell_ix < 8)
        ball_tile_move();
    else if (level_now->tile[g_tanim_cell_ix = cell_ix - 8] != 0x0E)
        ball_tile_move();
    else if (cmd & 2)
        ball_stay_down();
    else {
        sfx_play(sound_dev != 4 ? 0x14 : 9);
        tileanim_start(0x24);
        ball_set_path(0x0A);
    }
}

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
    int *q1;
    int *q2;
    struct s_animslot *p1;
    struct s_animslot *p2;
    register int v;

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
                txt_sprite->x = ((int *)cellxy)[(x << 1) + (y << 3 << 1)];
                txt_sprite->y = ((int *)cellxy)[(x << 1) + (y << 3 << 1) + 1];
                txt_sprite->spr = v + 0x179;
                sprite_draw(b_glyph);
            }
        }
    p1->state = p1->frame = 0;
    p2->state = p2->frame = 0;
}

/* Loads the world's level files. */
void world_load(void)
{
    long n;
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

/* Loads sprites and data, title, cut tables. */
void files_load_game(void)
{
    long n;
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

/* Shows the title screen. */
void title_show(void)
{
    long n;
    unsigned char i;
    register int fd;

    fd = file_open(2, 4);
    n = file_read(fd, iobuf, gamefiles[2].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_title[i];
    }
    screen_wipe();
    blt_work->img = (unsigned char *)iobuf + PIC_HDR;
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
    title_music();
}

/* Plays the title music until fire. */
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
    if (sound_dev != 0x8000) {
        while (!done) {
            music_play(game_sheet, iobuf, 1);
            while (music_playing() && !done) {
                title_wait_seed = title_wait_seed + 7;
                if (joy_test(0) & 0x10)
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

/* Resets ball state, places ball and monster. */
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
    for (i = 0; i < 0x30; i++) {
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

/* Sets up the three sprite descriptors. */
void sprites_setup(void)
{
    txt_sprite = (struct s_drawspr *)b_glyph;
    txt_sprite->bank = game_sheet;
    txt_sprite->shown = 1;
    txt_sprite->swap23 = 0;
    txt_sprite->flip = 0;
    txt_sprite->b4 = 0;
    txt_sprite->b3 = 0;
    the_mon_spr = (struct s_drawspr *)mon_spr;
    the_mon_spr->bank = game_sheet;
    the_mon_spr->shown = 1;
    the_mon_spr->swap23 = 0;
    the_mon_spr->flip = 0;
    the_mon_spr->b4 = 0;
    the_mon_spr->b3 = 0;
    hud_icons = (struct s_drawspr *)my_blk_hud_sprs;
    hud_icons->bank = game_sheet;
    hud_icons->shown = 1;
    hud_icons->swap23 = 0;
    hud_icons->flip = 0;
    hud_icons->b4 = 0;
    hud_icons->b3 = 0;
}

/* Wipes the screen from the edges in, black palette. */
void screen_wipe(void)
{
    unsigned char i, w, h;
    int buf[50];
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

/* Main menu (start/password/speed/quit), returns choice. */
unsigned char menu_run(void)
{
    long n;
    unsigned char sel = 0;
    unsigned char res = 0xFF;
    unsigned char tab[3] = { 0xFF, 0xAA, 0 };
    unsigned char i;
    register int fd;

    fd = file_open(0x12, 4);
    n = file_read(fd, iobuf, gamefiles[18].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_menu[i];
    }
    draw_page_set(0);
    txt_sprite->bank = far_arrow_spr_buf;
    cmd = s_slow_bits = 0;
    screen_wipe();
    blt_work->img = (unsigned char *)iobuf + PIC_HDR;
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
    while (res == 0xFF) {
        blt_work->img = menu_speed_imgs[cur_speed_opt_no];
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
        input_poll();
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
                cur_speed_opt_no++;
                if (cur_speed_opt_no == 3)
                    cur_speed_opt_no = 0;
                break;
            }
        }
        cmd = 0;
        while (joy_test(0))
            ;
    }
    s_slow_bits = tab[cur_speed_opt_no];
    txt_sprite->bank = game_sheet;
    draw_page_set(1);
    return res;
}

/* World map: move between levels, pick one. */
void map_run(void)
{
    long n;
    unsigned char done, i;
    unsigned char *pal;
    register int fd;

    done = 0;
    last_sel = s_slow_bits;
    s_slow_bits = 0;
    cmd = 0;
    file_table_set(gamefiles);
    fd = file_open(world_id + 7, 4);
    n = file_read(fd, iobuf, gamefiles[world_id + 7].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        pal = ega_map_world_tab[world_id - 1];
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = pal[i];
    }
    screen_wipe();
    blt_work->img = (unsigned char *)iobuf + PIC_HDR;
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
    while (!done) {
        input_poll();
        if (cmd & 1)
            map_go_up();
        else if (cmd & 2)
            map_go_down();
        else if (cmd & 4)
            map_go_left();
        else if (cmd & 8)
            map_go_right();
        else if (cmd & 0x10)
            done = map_enter_level();
        else if (key_down(1))
            done = gameend = 0xFF;
        cmd = 0;
    }
    s_slow_bits = last_sel;
}

/* Map_spot = map entry for choiceno. */
void map_entry_set(void)
{
    map_spot = s_map_table + choiceno * 9;
}

/* Moves up on the map. */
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

/* Moves down on the map. */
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

/* Moves left on the map. */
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

/* Moves right on the map. */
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

/* Draws marks on done levels. */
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

/* Enters an undone level with a ball animation. */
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
        sfx_play(sound_dev != 4 ? 3 : 0x28);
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

/* Final screen after world 10. */
void game_won_show(void)
{
    long n;
    unsigned char i;
    register int fd;

    hiscore_show();
    fd = file_open(0x11, 4);
    n = file_read(fd, iobuf, gamefiles[17].size, 0);
    file_close(fd);
    unpack_chunks(iobuf, n, 0x7D63L);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)iobuf;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_ending[i];
    }
    screen_wipe();
    blt_work->img = (unsigned char *)iobuf + PIC_HDR;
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

/* Platform number check from the manual. */
void copy_protect(void)
{
    unsigned char i, val, done, want;
    unsigned char tries = 0;
    int tab1[16] = { 0, 0, 70, 79, 81, 147, 159, 168, 180, 179, 190, 196, 202, 203, 218, 225 };
    unsigned char tab2[16] = { 0, 0, 4, 6, 7, 5, 15, 16, 24, 19, 28, 26, 25, 27, 17, 18 };
    register int fd, k;

    draw_page_set(0);
    text_page_set(0);
    file_table_set(levelfiles);
    rnd_seed(title_wait_seed);
    fd = file_open(1, 4);
    file_read(fd, decbuf60, (long)PIC_HDR, 0);   /* only the first 0x63 bytes, as a palette scratch */
    file_close(fd);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)decbuf60;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_worlds[0][i];
    }
    for (i = 0; i < 16; i++)
        curlvl10->pal[i] = protect_pal[i];
    pal_from_level();
    tries = 0;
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
        while (!done) {
            cmd = 0;
            input_poll();
            if (cmd & 0x10)
                done = 1;
            else if ((cmd & 4) && val != 0) {
                val--;
                text_at("    ", 0x98, 0x96);
            } else if ((cmd & 8) && val < 0x63) {
                val++;
                text_at("    ", 0x98, 0x96);
            }
            num_text_draw(val, 2, 0x98, 0x96);
            frames_wait(4);
        }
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

/* Starts ball path a (ballpaths). */
void ball_set_path(unsigned char a)
{
    struct s_path *q;

    cmd = 0;
    if (!cur_land_rest_cnt) {
        g_path = a;
        if (g_path != 5 && g_path != 0x0B && g_path != 0x1C) {
            the_aframe_no = 0;
            q = ballpaths[g_path];
            steps_val = q->n;
            bflip = q->flip;
            ball_path = q->steps;
        }
    }
}

/* Sound, path 2Dh. */
void ball_fall_off(void)
{
    sfx_play(sound_dev != 4 ? 3 : 0x0D);
    ball_set_path(0x2D);
    ball_path_handler();
}

/* Path 1Ch on tile 16h. */
void ball_lift_start(void)
{
    g_path = 0x1C;
    ball_lift_idle();
}

/* Left/right hop or idle. */
void ball_lift_fire(void)
{
    if (cmd & 4)
        ball_hop_left();
    else if (cmd & 8)
        ball_hop_right();
    else
        ball_lift_idle();
}

/* Path 1Ch: fire -> hold, else directions. */
void ball_lift_wait(void)
{
    if (cmd & 0x10)
        ball_lift_fire();
    else
        ball_lift_keys();
}

/* Frame cycle (lift_idle_sprites). */
void ball_lift_idle(void)
{
    unsigned char nframes, ticks;
    int *sprites;

    nframes = 0x15;
    ticks = 4;
    sprites = lift_idle_sprites;
    ball_anim_tick(nframes, ticks, sprites);
}

/* Tries up, down, left, right. */
void ball_lift_keys(void)
{
    if (cmd & 1)
        ball_lift_up();
    else
        ball_lift_try_dn();
}

/* Tries down. */
void ball_lift_try_dn(void)
{
    if (cmd & 2)
        ball_lift_down();
    else
        ball_lift_try_l();
}

/* Tries left. */
void ball_lift_try_l(void)
{
    if (cmd & 4)
        ball_lift_left();
    else
        ball_lift_try_r();
}

/* Tries right. */
void ball_lift_try_r(void)
{
    if (cmd & 8)
        ball_lift_right();
    else
        ball_lift_stop();
}

/* Stops floating: anim 2Fh or restart on 16h. */
void ball_lift_stop(void)
{
    g_tanim_cell_ix = cell_ix;
    ball_read_tile();
    if (g_tileu == 0x16)
        ball_lift_start();
    else
        tileanim_at_ball(0x2F);
}

/* Paths 1Dh-20h end. */
void ball_lift_move_end(void)
{
    if (cmd & 0x10)
        ball_lift_stop();
    else
        ball_lift_keys();
}

/* Path 1Dh if cell above free. */
void ball_lift_up(void)
{
    if (cell_ix < 8)
        ball_lift_try_dn();
    else if (cell_has_tile(cell_ix - 8))
        ball_lift_try_dn();
    else
        ball_lift_go(0x1D);
}

/* Path 1Eh if cell below free. */
void ball_lift_down(void)
{
    if (cell_ix >= 0x28)
        ball_lift_try_l();
    else if (cell_has_tile(cell_ix + 8))
        ball_lift_try_l();
    else
        ball_lift_go(0x1E);
}

/* Path 1Fh if free, else hop. */
void ball_lift_left(void)
{
    if (!column_of_ball)
        ball_lift_try_r();
    else if (cell_has_tile(cell_ix - 1))
        ball_lift_hop_l();
    else if (cell_has_wall(cell_ix - 1))
        ball_lift_hop_l();
    else
        ball_lift_go(0x1F);
}

/* Hop left out of floating. */
void ball_lift_hop_l(void)
{
    if (g_tileu != 0x16) {
        g_tanim_cell_ix = cell_ix;
        tileanim_at_ball(0x2F);
    }
    ball_hop_left();
}

/* Path 20h if free, else hop. */
void ball_lift_right(void)
{
    if (column_of_ball == 7)
        ball_lift_stop();
    else if (cell_has_tile(cell_ix + 1))
        ball_lift_hop_r();
    else if (cell_has_wall(cell_ix))
        ball_lift_hop_r();
    else
        ball_lift_go(0x20);
}

/* Hop right out of floating. */
void ball_lift_hop_r(void)
{
    if (g_tileu != 0x16) {
        g_tanim_cell_ix = cell_ix;
        tileanim_at_ball(0x2F);
    }
    ball_hop_right();
}

/* Set path a, anim 30h. */
void ball_lift_go(unsigned char a)
{
    ball_set_path(a);
    if (g_tileu) {
        g_tanim_cell_ix = cell_ix;
        tileanim_at_ball(0x30);
    }
    ball_path_handler();
}

/* Tile i not 0 or 19h. */
char cell_has_tile(unsigned char i)
{
    char r;

    r = 0;
    if (level_now->tile[i] != 0 && level_now->tile[i] != 0x19)
        r = 1;
    return r;
}

/* Wall i not 0 or 13h. */
char cell_has_wall(unsigned char i)
{
    char r;

    r = 0;
    if (level_now->wall[i] != 0 && level_now->wall[i] != 0x13)
        r = 1;
    return r;
}

/* Every 3rd call lands. */
void ball_land_rest(void)
{
    cur_land_rest_cnt++;
    if (cur_land_rest_cnt == 3) {
        cur_land_rest_cnt = 0;
        ball_land_keys();
    }
}

/* Tilemove[g_tileu]. */
void ball_tile_move(void)
{
    ball_do_move(tilemove[g_tileu]);
}

/* Tilemove_l[g_tileu]. */
void ball_tile_move_l(void)
{
    ball_do_move(tilemove_l[g_tileu]);
}

/* Tilemove_r[g_tileu]. */
void ball_tile_move_r(void)
{
    ball_do_move(tilemove_r[g_tileu]);
}

/* Move code -> bounce/hop/up/longhop/path. */
void ball_do_move(unsigned char a)
{
    switch (a) {
    case 0:
        ball_bounce();
        break;
    case 1:
        ball_hop_left();
        break;
    case 2:
        ball_hop_right();
        break;
    case 3:
        ball_go_up();
        break;
    case 8:
        ball_hop_left_8();
        break;
    case 9:
        ball_hop_right_9();
        break;
    case 0x1A:
        ball_longhop_left();
        break;
    case 0x1B:
        ball_longhop_right();
        break;
    default:
        ball_path_go(a);
    }
}

/* Set path and run its handler. */
void ball_path_go(unsigned char a)
{
    ball_set_path(a);
    ball_path_handler();
}

/* Bounce path by ceilpath or random 3Ch-3Fh. */
void ball_bounce(void)
{
    unsigned char t, r;

    if (cell_ix < 8)
        r = 0;
    else {
        t = level_now->tile[cell_ix - 8];
        r = ceilpath[t];
    }
    if (!r) {
        if (mon_roll > 0xEB)
            r = 0x3C;
        else if (mon_roll > 0xD7)
            r = 0x3D;
        else if (mon_roll > 0xC3)
            r = 0x3E;
        else if (mon_roll > 0xAF)
            r = 0x3F;
    }
    ball_path_go(r);
}

/* Left/right, else tile0a_next_move[g_path]. */
void ball_end_tile0a(void)
{
    if (cmd & 4)
        ball_hop_left();
    else if (cmd & 8)
        ball_hop_right();
    else
        ball_do_move(tile0a_next_move[g_path]);
}

/* Sound, anim 27h, path 0Eh. */
void ball_enter_teleport(void)
{
    sfx_play(sound_dev != 4 ? 3 : 0x28);
    g_tanim_cell_ix = cell_ix;
    tileanim_start(0x27);
    ball_set_path(0x0E);
    ball_path_handler();
}

/* Draws bg and saves page 1 to iobuf. */
void board_draw_save(void)
{
    board_draw_bg();
    blt_work->spage = 1;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->dst = iobuf;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->dstw = 0x14;
    blt_work->dsth = 0x19;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_page_to_mem(blt_work);
}

/* Monster position from its cell. */
void mon_place(void)
{
    if (monster_cell_ix != 0xFF) {
        b_enemy_col_no = monster_cell_ix - ((b_enemy_row_no = monster_cell_ix >> 3) << 3);
        mon_xpos = cellxy[monster_cell_ix].x + 7;
        mon_ypos = cellxy[monster_cell_ix].y + 7;
    }
}

/* Ball position from its cell. */
void ball_place(void)
{
    column_of_ball = cell_ix - ((g_row_of_ball = cell_ix >> 3) << 3);
    the_bx_cur = cellxy[cell_ix].x + 7;
    the_by_cur = cellxy[cell_ix].y + 0x0F;
}

/* Every b calls next frame. */
void ball_anim_tick(unsigned char nframes, unsigned char ticks, int *sprites)
{
    s_anim_timer0++;
    if (s_anim_timer0 == ticks)
        ball_anim_next(nframes, sprites);
    else if (s_anim_timer0 > ticks)
        s_anim_timer0 = 0;
}

/* Next frame of list p. */
void ball_anim_next(unsigned char nframes, int *sprites)
{
    s_anim_timer0 = 0;
    the_aframe_no + 1 < nframes ? the_aframe_no++ : (the_aframe_no = 0);
    spr_now = sprites[the_aframe_no];
}

/* Pause key with cheat. */
void game_pause(void)
{
    unsigned char i;

    blt_work->spage = 0;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->dst = screen_save_pos;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->dstw = 0x14;
    blt_work->dsth = 1;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 1;
    blit_page_to_mem(blt_work);
    text_page_set(0);
    draw_page_set(0);
    num_text_draw(s_game_score_cur, 7, 0, 7);
    lives_draw();
    draw_page_set(1);
    text_page_set(1);
    while (key_down(0x19))
        ;
    while (!key_down(0x19) && !joy_test(0)) {
        if (key_down(0x1D) && key_down(0x21))
            for (i = 1; s_map_table[i * 9] != 0xFF; i++)
                s_map_table[i * 9] = 1;
    }
    while (key_down(0x19) || joy_test(0))
        ;
    blt_work->img = screen_save_pos;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 1;
    blt_work->dpage = 0;
    blt_work->x = 0;
    blt_work->y = 0;
    blit_mem_to_page(blt_work);
}

/* Monster save rect. */
void mon_calc_rect(void)
{
    register int x, y;

    if (monster_cell_ix != 0xFF) {
        x = the_mon_spr->hx;
        y = the_mon_spr->hy;
        save_col0 = ((mon_xpos - x) >> 4) - 1;
        cur_y_cnt = (mon_ypos - y) >> 3;
        if (save_col0 < 0)
            save_col0 = 0;
        else if (save_col0 > 0x12)
            save_col0 = 0x12;
        if (cur_y_cnt < 0)
            cur_y_cnt = 0;
        else if (cur_y_cnt > 0x16)
            cur_y_cnt = 0x16;
    }
}

/* Starts monster path a. */
void mon_set_path(unsigned char a)
{
    struct s_path *q;

    q = monpaths[g_monpath_cur = a];
    b_mon_steps_left0 = q->n;
    mflip = q->flip;
    g_mon_script_ptr = q->steps;
}

/* Monster path step on alternate frames. */
void mon_path_step(void)
{
    phase ^= 1;
    if (phase && monster_cell_ix != 0xFF) {
        monster_spr_idx = g_mon_script_ptr[0];
        mflip ? (mon_xpos = mon_xpos + -g_mon_script_ptr[1]) : (mon_xpos += g_mon_script_ptr[1]);
        mon_ypos += g_mon_script_ptr[2];
        g_mon_script_ptr += 3;
        !--b_mon_steps_left0 ? (b_mon_step_cnt = 0) : b_mon_step_cnt++;
    }
}

/* Picks next path. */
void mon_think(void)
{
    if (phase && monster_cell_ix != 0xFF) {
        if (b_mon_steps_left0)
            mon_cell_update();
        else {
            shut_over_now = shut_down_now = shut_left_now = right_shut = 1;
            if (monster_cell_ix >= 8 && !level_now->tile[monster_cell_ix - 8])
                shut_over_now = 0;
            if (monster_cell_ix < 0x28 && !level_now->tile[monster_cell_ix])
                shut_down_now = 0;
            if (b_enemy_col_no && !*(level_now->tile + monster_cell_ix + 0x2F)) {
                shut_left_now = 0;
                if (level_now->tile[monster_cell_ix - 1] == 0x0B)
                    shut_left_now = 1;
            }
            if (b_enemy_col_no != 7 && !level_now->wall[monster_cell_ix]) {
                right_shut = 0;
                if (level_now->tile[monster_cell_ix + 1] == 0x0B)
                    right_shut = 1;
            }
            if (shut_over_now + shut_down_now + shut_left_now + right_shut == 4)
                mon_boxed_in();
            else
                (*mon_after_path[g_monpath_cur])();
        }
    }
}

/* Next dir after path 1. */
void mon_after_up(void)
{
    if (!shut_over_now)
        mon_try_up();
    else if (!right_shut)
        mon_try_right();
    else if (!shut_left_now)
        mon_try_left();
    else
        mon_try_down();
}

/* Keep up or turn. */
void mon_try_up(void)
{
    mon_roll >= cur_mon_odds0 ? mon_set_path(1) :
    (mon_roll & 1) ? (shut_left_now ? mon_set_path(1) : (mon_set_path(3), (void)0)) :
    mon_set_path(right_shut ? 1 : 4);
}

/* Next dir after path 2. */
void mon_after_down(void)
{
    if (!shut_down_now)
        mon_try_down();
    else if (!shut_left_now)
        mon_try_left();
    else if (!right_shut)
        mon_try_right();
    else
        mon_try_up();
}

/* Keep down or turn. */
void mon_try_down(void)
{
    mon_roll >= cur_mon_odds0 ? mon_set_path(2) :
    (mon_roll & 1) ? (shut_left_now ? mon_set_path(2) : (mon_set_path(3), (void)0)) :
    mon_set_path(right_shut ? 2 : 4);
}

/* Next dir after path 3. */
void mon_after_left(void)
{
    if (!shut_left_now)
        mon_try_left();
    else if (!shut_over_now)
        mon_try_up();
    else if (!shut_down_now)
        mon_try_down();
    else
        mon_try_right();
}

/* Keep left or turn. */
void mon_try_left(void)
{
    mon_roll >= cur_mon_odds0 ? mon_set_path(3) :
    (mon_roll & 1) ? (shut_over_now ? mon_set_path(3) : (mon_set_path(1), (void)0)) :
    mon_set_path(shut_down_now ? 3 : 2);
}

/* Next dir after path 4. */
void mon_after_right(void)
{
    if (!right_shut)
        mon_try_right();
    else if (!shut_down_now)
        mon_try_down();
    else if (!shut_over_now)
        mon_try_up();
    else
        mon_try_left();
}

/* Keep right or turn. */
void mon_try_right(void)
{
    mon_roll >= cur_mon_odds0 ? mon_set_path(4) :
    (mon_roll & 1) ? (shut_over_now ? mon_set_path(4) : (mon_set_path(1), (void)0)) :
    mon_set_path(shut_down_now ? 4 : 2);
}

/* Random idle path 5-8. */
void mon_boxed_in(void)
{
    unsigned char c, t;

    t = mon_roll & 3;
    c = ((mon_roll = rnd_word()) & 1) + t + 5;
    mon_set_path(c);
}

/* At step 5 updates monster cell. */
void mon_cell_update(void)
{
    if (b_mon_step_cnt == 5)
        (*mon_cell_by_path[g_monpath_cur])();
}

/* Cell -= 8. */
void mon_cell_up(void)
{
    monster_cell_ix -= 8;
    b_enemy_row_no--;
}

/* Cell += 8. */
void mon_cell_down(void)
{
    monster_cell_ix += 8;
    b_enemy_row_no++;
}

/* Cell -= 1. */
void mon_cell_left(void)
{
    monster_cell_ix--;
    b_enemy_col_no--;
}

/* Cell += 1. */
void mon_cell_right(void)
{
    monster_cell_ix++;
    b_enemy_col_no++;
}

/* Ball box. */
void ball_hitbox(void)
{
    if (!dying_cnt) {
        ball_hit_l = the_bx_cur - 5;
        ball_hit_r = the_bx_cur + 6;
        ball_hit_t = the_by_cur - 5;
        ball_hit_b = the_by_cur + 5;
    }
}

/* Monster box. */
void mon_hitbox(void)
{
    if (!dying_cnt) {
        mon_hit_l = mon_xpos - 5;
        mon_hit_r = mon_xpos + 6;
        mon_hit_t = mon_ypos - 5;
        mon_hit_b = mon_ypos + 5;
    }
}

/* Box overlap. */
void mon_check_catch(void)
{
    if (monster_cell_ix != 0xFF && !dying_cnt && !balldead && g_path != 0x30) {
        if (mon_hit_l > ball_hit_r)
            monster_caught_flag = 0;
        else if (ball_hit_l > mon_hit_r)
            monster_caught_flag = 0;
        else if (mon_hit_t > ball_hit_b)
            monster_caught_flag = 0;
        else if (ball_hit_t > mon_hit_b)
            monster_caught_flag = 0;
        else {
            monster_caught_flag = 1;
            sfx_play(sound_dev != 4 ? 3 : 0x0D);
        }
    }
}

/* Copies page a to b. */
void page_copy(int a, int b)
{
    blt_work->spage = a;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->dpage = b;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_page_to_page(blt_work);
}

/* Cuts tables from the sprite sheet. */
void tiles_cut(void)
{
    blt_work->img = (unsigned char *)iobuf + PIC_HDR;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dst = the_cut_img_at;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->dstw = 3;
    blt_work->dsth = 2;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 3;
    blt_work->ch = 2;
    blit_mem_to_mem(blt_work);
    blt_work->sx = 4;
    blt_work->dst = tile_cut_b;
    blit_mem_to_mem(blt_work);
    blt_work->sx = 0;
    blt_work->sy = 8;
    blt_work->dst = the_img_cut_at;
    blt_work->dstw = 1;
    blt_work->dsth = 4;
    blt_work->cw = 1;
    blt_work->ch = 4;
    blit_mem_to_mem(blt_work);
    blt_work->sy = 3;
    blt_work->dst = the_cut_part;
    blit_mem_to_mem(blt_work);
    blt_work->sx = 0;
    blt_work->sy = 0x0D;
    blt_work->dst = the_bar_blk;
    blt_work->dstw = 6;
    blt_work->dsth = 2;
    blt_work->cw = 6;
    blt_work->ch = 2;
    blit_mem_to_mem(blt_work);
    blt_work->sy = 0x11;
    blt_work->dst = b_speed1_img;
    blit_mem_to_mem(blt_work);
    blt_work->sy = 0x15;
    blt_work->dst = the_cut_blk;
    blit_mem_to_mem(blt_work);
}

/* Sets up blit descriptors. */
void blit_setup(void)
{
    blt_work->c0 = 0;
    blt_work->c1 = 0;
    blt_work->c2 = 0;
    blt_work->c3 = 0;
    OBJ(blt_savel3)->spage = 1;
    OBJ(blt_savel3)->dst = m_tile_img_cur;
    OBJ(blt_savel3)->x = 0;
    OBJ(blt_savel3)->y = 0;
    OBJ(blt_savel3)->dstw = 4;
    OBJ(blt_savel3)->dsth = 4;
    OBJ(blt_savel3)->mode = BLT_COPY;
    OBJ(blt_savearea)->spage = 1;
    OBJ(blt_savearea)->dst = the_bg_mon0;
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
    OBJ(blt_restl3)->img = m_tile_img_cur;
    OBJ(blt_restl3)->sx = 0;
    OBJ(blt_restl3)->sy = 0;
    OBJ(blt_restl3)->w = 4;
    OBJ(blt_restl3)->h = 4;
    OBJ(blt_restl3)->dpage = 1;
    OBJ(blt_restl3)->mode = BLT_COPY;
    OBJ(blt_restarea)->img = the_bg_mon0;
    OBJ(blt_restarea)->sx = 0;
    OBJ(blt_restarea)->sy = 0;
    OBJ(blt_restarea)->w = 4;
    OBJ(blt_restarea)->h = 4;
    OBJ(blt_restarea)->dpage = 1;
    OBJ(blt_restarea)->mode = BLT_COPY;
    blt_wall_bg->img = iobuf;
    blt_wall_bg->w = 0x14;
    blt_wall_bg->h = 0x19;
    blt_wall_bg->dst = tmp_blk;
    blt_wall_bg->x = 0;
    blt_wall_bg->y = 0;
    blt_wall_bg->dstw = 3;
    blt_wall_bg->dsth = 4;
    blt_wall_bg->mode = BLT_COPY;
    blt_wall_bg->cw = 1;
    blt_wall_bg->ch = 4;
    blt_wall_mask->sx = 0;
    blt_wall_mask->sy = 0;
    blt_wall_mask->h = 4;
    blt_wall_mask->dst = tmp_blk;
    blt_wall_mask->dpage = 1;
    blt_wall_mask->dstw = 3;
    blt_wall_mask->dsth = 4;
    blt_wall_mask->cw = 1;
    blt_wall_mask->ch = 4;
    blt_save71->spage = 1;
    blt_save71->x = 0;
    blt_save71->y = 0;
    blt_save71->dstw = 1;
    blt_save71->dsth = 4;
    blt_save71->mode = BLT_COPY;
    blt_save71->cw = 1;
    blt_save71->ch = 4;
    blt_tile_bg->img = iobuf;
    blt_tile_bg->w = 0x14;
    blt_tile_bg->h = 0x19;
    blt_tile_bg->dpage = 1;
    blt_tile_bg->cw = 2;
    blt_tile_bg->ch = 2;
    blt_tile_bg_tmp->img = iobuf;
    blt_tile_bg_tmp->w = 0x14;
    blt_tile_bg_tmp->h = 0x19;
    blt_tile_bg_tmp->dst = tmp_blk;
    blt_tile_bg_tmp->x = 0;
    blt_tile_bg_tmp->y = 0;
    blt_tile_bg_tmp->dstw = 3;
    blt_tile_bg_tmp->dsth = 4;
    blt_tile_bg_tmp->mode = BLT_COPY;
    blt_tile_bg_tmp->cw = 3;
    blt_tile_bg_tmp->ch = 2;
    blt_tile_mask->sx = 0;
    blt_tile_mask->sy = 0;
    blt_tile_mask->w = 3;
    blt_tile_mask->dpage = 1;
    blt_tile_mask->dst = tmp_blk;
    blt_tile_mask->dstw = 3;
    blt_tile_mask->dsth = 4;
    blt_tile_mask->cw = 3;
    blt_tile_mask->ch = 2;
    blt_save70->spage = 1;
    blt_save70->x = 0;
    blt_save70->y = 0;
    blt_save70->dstw = 3;
    blt_save70->dsth = 2;
    blt_save70->cw = 3;
    blt_save70->ch = 2;
    OBJ(blt_cell_bg)->img = iobuf;
    OBJ(blt_cell_bg)->w = 0x14;
    OBJ(blt_cell_bg)->h = 0x19;
    OBJ(blt_cell_bg)->dpage = 1;
    OBJ(blt_cell_bg)->mode = BLT_COPY;
    OBJ(blt_cell_bg)->ch = 2;
}

/* High score screen. */
void hiscore_show(void)
{
    long n;
    unsigned char i;
    register int fd;

    file_table_set(gamefiles);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    n = file_read(fd, the_io_ptr, gamefiles[3].size, 0);
    file_close(fd);
    unpack_chunks(the_io_ptr, n, 0x7D63L);
    if (video_mode == 1) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    blt_work->img = the_io_ptr + PIC_HDR;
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
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    page_flip(1);
    vsync_wait();
    blt_work->dpage = 0;
    blt_work->cw = 1;
    blt_work->ch = 2;
    hiscore_list();
}

/* Shows the table, inserts a new score. */
void hiscore_list(void)
{
    unsigned char i, pos;
    char *save;
    unsigned char j, ch, found, k;

    draw_page_set(0);
    found = 0;
    for (i = 0; i < 7; i++) {
        recptr = &hiscores[i];
        if (recptr->score < s_game_score_cur && !found) {
            found = 1;
            pos = i;
            save = hiscores[6].name;
            for (k = 6; k > i; k--) {
                hiscores[k].name = hiscores[k - 1].name;
                hiscores[k].score = hiscores[k - 1].score;
            }
            recptr->name = save;
            for (k = 0; k < 8; k++)
                recptr->name[k] = 'A';
            recptr->score = s_game_score_cur;
        }
        txt_sprite->y = (i << 4) + 0x41;
        for (j = 0; j < 8; j++) {
            if ((ch = recptr->name[j]) == '.')
                ch = (found && pos == i) ? 0x5B : 0x20;
            txt_sprite->spr = ch + 0x175;
            txt_sprite->x = j << 4;
            if (ch != ' ')
                sprite_draw(b_glyph);
        }
        num_sprite_draw(recptr->score, 7, 0xB0, (i << 4) + 0x41);
    }
    if (found)
        hiscore_name_enter(pos);
    else
        key_wait();
    draw_page_set(1);
}

/* Edits a name. */
void hiscore_name_enter(unsigned char row)
{
    unsigned char key, pos, blink;
    int ch;

    pos = 0;
    recptr = &hiscores[row];
    ch = 0x1B6;
    recptr->name[pos] = 'A';
    blt_work->x = pos;
    blt_work->y = (row << 1) + 8;
    letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
    while (((key = joy_test(0)) & 0x10) != 0x10) {
        if ((key & 1) && ch > 0x1AC) {
            ch--;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
        } else if ((key & 2) && ch < 0x1D0) {
            ch++;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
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
            sprite_draw(b_glyph);
            letter_entry_draw((row << 4) + 0x41, pos, ch, 0);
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
            sprite_draw(b_glyph);
            letter_entry_draw((row << 4) + 0x41, pos, ch, 0);
        } else {
            blink++;
            if (blink & 8)
                rect_fill(blt_work);
            else
                sprite_draw(b_glyph);
            frames_wait(1);
        }
    }
    sprite_draw(b_glyph);
}
