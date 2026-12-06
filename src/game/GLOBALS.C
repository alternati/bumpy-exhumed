/* target: GLOBALS */
/* opts: -mc -G -O -N -Z */
/* GLOBALS.C: every variable of the game, and nothing else.
   Offers: the one _BSS block of the game (DS:791A-A1B3, 141 variables), declared for the code in game.h.
   Needs: nothing. No code and no initialised data.
   The order of the variables in memory is not the order written here: Turbo C places _BSS variables by
   a hash of their names (ties by first sight, headers included), so a name cannot simply be changed:
   use `make rename`, which tests the order (docs/MATCHING.md).
   Split from GAME.C. The bytes allow it (the object is linked just before GAME.C) and do not
   say whether the original kept its variables in a file of their own. The tables could not follow:
   their strings lie in GAME.C's string pool, after its functions' local initialisers. */
/* Boundary: CHOSEN by us. The bytes prove one _BSS block for all the C code of 0BF9h-711Fh and say nothing of the file that defined it. */
/* Neighbours: uses nothing; used by GAME (107), MONSTER (28), BALLMOVE (27), BOARDFX (23), PATHSTEP (20), GFXSETUP (11), STEPS (10), HISCORE (7), STARTUP (7). */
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
