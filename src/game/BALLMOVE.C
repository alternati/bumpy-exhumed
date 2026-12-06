/* target: BALLMOVE */
/* opts: -mc -G -O -N -Z */
/* BALLMOVE.C: the ball's second group of path handlers (falling off, the lift, tile moves, bounce, teleport), then board_draw_save, placing the ball and the monster on their cells, the ball's animation tick and the pause key.
   Code only: its variables and tables are defined in GAME.C (one _BSS block and one _DATA block,
   as in the original), and reached through game.h. Split from GAME.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject. The bytes prove two C files in 0BF9h-711Fh and that the first ends somewhere in 4263h-5C87h. */
/* Neighbours: uses GLOBALS (27), GAME (11), GAMEDAT1 (5), STARTUP (3), STEPS (3), BLITSTUB (2), BOARDFX (2), JOYKEY (2), FARSTUBS (1), MUSIC (1), SFX (1), SNDMENU (1); used by GAME (17), PATHSTEP (1). */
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

/* Starts ball path `path` (ballpaths): clears the keys; does nothing more while cur_land_rest_cnt runs;
   PATH_REST, PATH_HANG_WAIT and PATH_LIFT_WAIT only become g_path (they have no steps to load). */
void ball_set_path(unsigned char path)
{
    struct s_path *q;

    cmd = 0;
    if (!cur_land_rest_cnt) {
        g_path = path;
        if (g_path != PATH_REST && g_path != PATH_HANG_WAIT && g_path != PATH_LIFT_WAIT) {
            the_aframe_no = 0;
            q = ballpaths[g_path];
            steps_val = q->n;
            bflip = q->flip;
            ball_path = q->steps;
        }
    }
}

/* Sound, PATH_FELL_OFF (2Dh). */
void ball_fall_off(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_DEATH);
    ball_set_path(PATH_FELL_OFF);
    ball_path_handler();
}

/* PATH_LIFT_WAIT (1Ch) on tile 16h. */
void ball_lift_start(void)
{
    g_path = PATH_LIFT_WAIT;
    ball_lift_idle();
}

/* Left/right hop or idle. */
void ball_lift_fire(void)
{
    if (cmd & JOY_LEFT)
        ball_hop_left();
    else if (cmd & JOY_RIGHT)
        ball_hop_right();
    else
        ball_lift_idle();
}

/* PATH_LIFT_WAIT (1Ch): fire -> hold, else directions. */
void ball_lift_wait(void)
{
    if (cmd & JOY_FIRE)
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
    if (cmd & JOY_UP)
        ball_lift_up();
    else
        ball_lift_try_dn();
}

/* Tries down. */
void ball_lift_try_dn(void)
{
    if (cmd & JOY_DOWN)
        ball_lift_down();
    else
        ball_lift_try_l();
}

/* Tries left. */
void ball_lift_try_l(void)
{
    if (cmd & JOY_LEFT)
        ball_lift_left();
    else
        ball_lift_try_r();
}

/* Tries right. */
void ball_lift_try_r(void)
{
    if (cmd & JOY_RIGHT)
        ball_lift_right();
    else
        ball_lift_stop();
}

/* Stops floating: anim 2Fh or restart on 16h. */
void ball_lift_stop(void)
{
    g_tanim_cell_ix = cell_ix;
    ball_read_tile();
    if (g_tileu == TILE_LIFT)
        ball_lift_start();
    else
        tileanim_at_ball(0x2F);
}

/* Paths 1Dh-20h end. */
void ball_lift_move_end(void)
{
    if (cmd & JOY_FIRE)
        ball_lift_stop();
    else
        ball_lift_keys();
}

/* PATH_LIFT_UP (1Dh) if cell above free. */
void ball_lift_up(void)
{
    if (cell_ix < BOARD_COLS)
        ball_lift_try_dn();
    else if (cell_has_tile(cell_ix - BOARD_COLS))
        ball_lift_try_dn();
    else
        ball_lift_go(PATH_LIFT_UP);
}

/* PATH_LIFT_DOWN (1Eh) if cell below free. */
void ball_lift_down(void)
{
    if (cell_ix >= BOARD_LAST_ROW)
        ball_lift_try_l();
    else if (cell_has_tile(cell_ix + BOARD_COLS))
        ball_lift_try_l();
    else
        ball_lift_go(PATH_LIFT_DOWN);
}

/* PATH_LIFT_LEFT (1Fh) if the cell to the left has no tile and no wall is between, else a hop left; in
   column 0 it tries right. */
void ball_lift_left(void)
{
    if (!column_of_ball)
        ball_lift_try_r();
    else if (cell_has_tile(cell_ix - 1))
        ball_lift_hop_l();
    else if (cell_has_wall(cell_ix - 1))
        ball_lift_hop_l();
    else
        ball_lift_go(PATH_LIFT_LEFT);
}

/* Hop left out of floating. */
void ball_lift_hop_l(void)
{
    if (g_tileu != TILE_LIFT) {
        g_tanim_cell_ix = cell_ix;
        tileanim_at_ball(0x2F);
    }
    ball_hop_left();
}

/* PATH_LIFT_RIGHT (20h) if the cell to the right has no tile and no wall is between, else a hop right; in
   the last column it stops floating. */
void ball_lift_right(void)
{
    if (column_of_ball == BOARD_LAST_COL)
        ball_lift_stop();
    else if (cell_has_tile(cell_ix + 1))
        ball_lift_hop_r();
    else if (cell_has_wall(cell_ix))
        ball_lift_hop_r();
    else
        ball_lift_go(PATH_LIFT_RIGHT);
}

/* Hop right out of floating. */
void ball_lift_hop_r(void)
{
    if (g_tileu != TILE_LIFT) {
        g_tanim_cell_ix = cell_ix;
        tileanim_at_ball(0x2F);
    }
    ball_hop_right();
}

/* Sets the path, starts tile anim 30h at the ball if it is on a tile, and runs the path handler. */
void ball_lift_go(unsigned char path)
{
    ball_set_path(path);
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
    if (level_now->tile[i] != 0 && level_now->tile[i] != TILE_OPEN)
        r = 1;
    return r;
}

/* Wall i not 0 or 13h. */
char cell_has_wall(unsigned char i)
{
    char r;

    r = 0;
    if (level_now->wall[i] != 0 && level_now->wall[i] != WALL_OPEN)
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
void ball_do_move(unsigned char move)
{
    switch (move) {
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
        ball_path_go(move);
    }
}

/* Set path and run its handler. */
void ball_path_go(unsigned char path)
{
    ball_set_path(path);
    ball_path_handler();
}

/* The bounce in place: the path ceilpath gives for the tile above (11h under some tiles), else one of
   PATH_BOUNCE_VAR1..4 by mon_roll, else path 0, the plain bounce (0 is both "none" and that path). */
void ball_bounce(void)
{
    unsigned char t, r;

    if (cell_ix < BOARD_COLS)
        r = 0;
    else {
        t = level_now->tile[cell_ix - BOARD_COLS];
        r = ceilpath[t];
    }
    if (!r) {
        if (mon_roll > 0xEB)
            r = PATH_BOUNCE_VAR1;
        else if (mon_roll > 0xD7)
            r = PATH_BOUNCE_VAR2;
        else if (mon_roll > 0xC3)
            r = PATH_BOUNCE_VAR3;
        else if (mon_roll > 0xAF)
            r = PATH_BOUNCE_VAR4;
    }
    ball_path_go(r);
}

/* Left/right, else tile0a_next_move[g_path]. */
void ball_end_tile0a(void)
{
    if (cmd & JOY_LEFT)
        ball_hop_left();
    else if (cmd & JOY_RIGHT)
        ball_hop_right();
    else
        ball_do_move(tile0a_next_move[g_path]);
}

/* Sound, anim 27h, PATH_TELEPORT (0Eh). */
void ball_enter_teleport(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_TELEPORT);
    g_tanim_cell_ix = cell_ix;
    tileanim_start(0x27);
    ball_set_path(PATH_TELEPORT);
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
    if (monster_cell_ix != MONSTER_NONE) {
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

/* Every `ticks` calls: the next frame of the list. */
void ball_anim_tick(unsigned char nframes, unsigned char ticks, int *sprites)
{
    s_anim_timer0++;
    if (s_anim_timer0 == ticks)
        ball_anim_next(nframes, sprites);
    else if (s_anim_timer0 > ticks)
        s_anim_timer0 = 0;
}

/* spr_now = the next frame of `sprites`, back to the first after `nframes`. */
void ball_anim_next(unsigned char nframes, int *sprites)
{
    s_anim_timer0 = 0;
    the_aframe_no + 1 < nframes ? the_aframe_no++ : (the_aframe_no = 0);
    spr_now = sprites[the_aframe_no];
}

/* The pause (key P): shows the score and the lives on the top row until P or the joystick button; while
   paused, Ctrl+F marks every entry of the world map as done (s_map_table). The top row is restored. */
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
    while (key_down(SCAN_P))
        ;
    while (!key_down(SCAN_P) && !joy_test(0)) {
        if (key_down(SCAN_CTRL) && key_down(SCAN_F))
            for (i = 1; s_map_table[i * 9] != 0xFF; i++)
                s_map_table[i * 9] = 1;
    }
    while (key_down(SCAN_P) || joy_test(0))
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
