/* target: MONSTER */
/* opts: -mc -G -O -N -Z */
/* MONSTER.C: the monster: its rectangle, path, choice of direction, cell moves, and the hit boxes and catch test with the ball.
   Code only: its variables and tables are defined in GAME.C (one _BSS block and one _DATA block,
   as in the original), and reached through game.h. Split from GAME.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject. The bytes prove two C files in 0BF9h-711Fh and that the first ends somewhere in 4263h-5C87h. */
/* Neighbours: uses GLOBALS (28), GAME (10), PTRSTUBS (1), SFX (1), SNDMENU (1), STEPS (1); used by GAME (15). */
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

#pragma option -a  /* as in the second half of GAME.C, where this code was */

/* The monster's save rectangle: its top left cell (save_col0, cur_y_cnt) from its position and the sprite's
   hot spot, kept on the screen. */
void mon_calc_rect(void)
{
    register int x, y;

    if (monster_cell_ix != MONSTER_NONE) {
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

/* Starts monster path `path`: 1 up, 2 down, 3 left, 4 right (mon_cell_by_path moves the cell that way), 5-8
   the idle paths of mon_boxed_in. */
void mon_set_path(unsigned char path)
{
    struct s_path *q;

    q = monpaths[g_monpath_cur = path];
    b_mon_steps_left0 = q->n;
    mflip = q->flip;
    g_mon_script_ptr = q->steps;
}

/* Monster path step on alternate frames. */
void mon_path_step(void)
{
    phase ^= 1;
    if (phase && monster_cell_ix != MONSTER_NONE) {
        monster_spr_idx = g_mon_script_ptr[0];
        mflip ? (mon_xpos = mon_xpos + -g_mon_script_ptr[1]) : (mon_xpos += g_mon_script_ptr[1]);
        mon_ypos += g_mon_script_ptr[2];
        g_mon_script_ptr += 3;
        !--b_mon_steps_left0 ? (b_mon_step_cnt = 0) : b_mon_step_cnt++;
    }
}

/* On the monster's frames: while its path runs, mon_cell_update. At the path's end, which ways are shut:
   up by a tile in the cell above (or the top row), down by a tile in the monster's own cell (or the bottom
   row), left and right by a wall on that side (or the board's edge) or a TILE_BLOCK in the next cell. All
   four shut: mon_boxed_in; else the handler of the path just done (mon_after_path). */
void mon_think(void)
{
    if (phase && monster_cell_ix != MONSTER_NONE) {
        if (b_mon_steps_left0)
            mon_cell_update();
        else {
            shut_over_now = shut_down_now = shut_left_now = right_shut = 1;
            if (monster_cell_ix >= BOARD_COLS && !level_now->tile[monster_cell_ix - BOARD_COLS])
                shut_over_now = 0;
            if (monster_cell_ix < BOARD_LAST_ROW && !level_now->tile[monster_cell_ix])
                shut_down_now = 0;
            if (b_enemy_col_no && !*(level_now->tile + monster_cell_ix + 0x2F)) {
                shut_left_now = 0;
                if (level_now->tile[monster_cell_ix - 1] == TILE_BLOCK)
                    shut_left_now = 1;
            }
            if (b_enemy_col_no != BOARD_LAST_COL && !level_now->wall[monster_cell_ix]) {
                right_shut = 0;
                if (level_now->tile[monster_cell_ix + 1] == TILE_BLOCK)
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

/* At step 5 of the path the monster's cell changes (mon_cell_by_path of the path). */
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

/* The ball's hit box around (the_bx_cur, the_by_cur): 5 left and up, 6 right, 5 down; not
   updated while the ball is dying. */
void ball_hitbox(void)
{
    if (!dying_cnt) {
        ball_hit_l = the_bx_cur - 5;
        ball_hit_r = the_bx_cur + 6;
        ball_hit_t = the_by_cur - 5;
        ball_hit_b = the_by_cur + 5;
    }
}

/* The monster's hit box, the same size around (mon_xpos, mon_ypos); not updated while the
   ball is dying. */
void mon_hitbox(void)
{
    if (!dying_cnt) {
        mon_hit_l = mon_xpos - 5;
        mon_hit_r = mon_xpos + 6;
        mon_hit_t = mon_ypos - 5;
        mon_hit_b = mon_ypos + 5;
    }
}

/* If the monster's box and the ball's overlap: monster_caught_flag = 1 and the death sound; else the flag
   is cleared. Not while the ball is dying or dead, nor on PATH_EXIT. */
void mon_check_catch(void)
{
    if (monster_cell_ix != MONSTER_NONE && !dying_cnt && !balldead && g_path != PATH_EXIT) {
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
            sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_DEATH);
        }
    }
}
