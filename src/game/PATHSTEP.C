/* target: PATHSTEP */
/* opts: -mc -G -O -N -Z */
/* PATHSTEP.C: the path step handlers step_*. A ball path is a list of steps (bsteps_* in STEPS.C), and a
   step may call one of these: a sound, a key mask, a wall or tile animation, a move of one cell.
   Code only: its variables and tables are defined in GAME.C and STEPS.C (one _BSS block, two _DATA blocks,
   as in the original), and reached through game.h. Split from STEPS.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject: code of the original's second C file (the one of password_input), which ran to 711Fh. */
/* Neighbours: uses GLOBALS (20), GAMEDAT1 (16), BOARDFX (9), GAMEDAT2 (4), BALLMOVE (1), SFX (1), SNDMENU (1), STEPS (1); used by GAMEDAT2 (35), GAME (2). */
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

/* Path step: plays the death sound (3 / MIDI 0x0D); paths 0x10, 0x2C. */
void step_kill_sound(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_DEATH);
}

/* Path step: if the wall left of the ball is 0x0C, path 0x2E and the death sound. */
void step_wall_left_kill(void)
{
    if (column_of_ball && *(level_now->tile + cell_ix + 0x2F) == WALL_KILL) {
        cur_path_step_ch = 0;
        dying_cnt = 1;
        ball_set_path(PATH_DYING);
        sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_DEATH);
    }
}

/* Path step: if the wall right of the ball is 0x0C, path 0x2E and the death sound. */
void step_wall_right_kill(void)
{
    if (column_of_ball != BOARD_LAST_COL && level_now->wall[cell_ix] == WALL_KILL) {
        cur_path_step_ch = 0;
        dying_cnt = 1;
        ball_set_path(PATH_DYING);
        sfx_play(sound_dev != SND_MT32 ? SFX_FALL : SFXM_DEATH);
    }
}

/* Plays the hop sound of the ball's tile (hopsnd by g_tileu); ball_hop_left/right. */
void ball_hop_sound(void)
{
    unsigned char c;

    if (done_path_no != PATH_RISE && done_path_no != PATH_RISE_B) {
        c = sound_dev != SND_MT32 ? hopsnd_spk[g_tileu] : hopsnd_midi[g_tileu];
        if (c)
            sfx_play(c);
    }
}

/* Path step: the wall's sound (wallsnd by the_wall), wall_match_check for walls 0x0E-0x11. */
void step_wall_hit(void)
{
    unsigned char c;

    c = sound_dev != SND_MT32 ? wallsnd_spk[the_wall] : wallsnd_midi[the_wall];
    if (c)
        sfx_play(c);
    if (the_wall >= WALL_MATCH_FIRST && the_wall < WALL_MATCH_END)
        wall_match_check();
}

/* Path step: plays sound 0x0B (MIDI 0x2C), the all-items sound; a step of the ten *_BLOCK paths only. */
void step_sound_b(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_ALL_ITEMS : SFXM_ALL_ITEMS);
}

/* Path step: sound of the tile above (abovesnd by g_above), then step_jump_key. */
void step_above_sound(void)
{
    unsigned char c;

    c = sound_dev != SND_MT32 ? abovesnd_spk[g_above] : abovesnd_midi[g_above];
    if (c)
        sfx_play(c);
    step_jump_key();
}

/* Path step: plays sound 0x0E (MIDI 0x21), the item sound; paths 0x21, 0x22. */
void step_sound_e(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_ITEM : SFXM_ITEM);
}

/* Path step: drops the fire key, ball cell one row up. */
void step_move_up(void)
{
    step_keys_no_fire();
    cell_ix -= 8;
    g_row_of_ball--;
}

/* Path step: drops the fire key, ball cell one row down. */
void step_move_down(void)
{
    step_keys_no_fire();
    cell_ix += 8;
    g_row_of_ball++;
}

/* Path step: drops the fire key, ball cell one column left. */
void step_move_left(void)
{
    step_keys_no_fire();
    cell_ix--;
    column_of_ball--;
}

/* Path step: drops the fire key, ball cell one column right. */
void step_move_right(void)
{
    step_keys_no_fire();
    cell_ix++;
    column_of_ball++;
}

/* Path step: on fire or up, starts the tile's jump anim (tasel_jump by g_tileu) via tileanim_jump. */
void step_jump_key(void)
{
    if (!enter_cur && ((cmd & JOY_FIRE) || (cmd & JOY_UP)))
        tileanim_jump(tasel_jump[enter_tile0 = g_tileu]);
}

/* Path step: on down over TILE_DROP, a sound and tile anim 0x34 (cur_drop_anim_no). */
void step_down_key(void)
{
    if (!jump_fx_val && g_tileu == TILE_DROP && (cmd & JOY_DOWN)) {
        sfx_play(sound_dev != SND_MT32 ? SFX_TILE_DROP : SFXM_BOUNCE);
        g_tanim_cell_ix = cell_ix;
        cur_drop_anim_no = 0x34;
        tileanim_start(0x34);
    }
}

/* Path step: cmd = 0. */
void step_keys_clear(void)
{
    cmd = 0;
}

/* Path step: keeps only the fire key (cmd &= 0x10). */
void step_keys_fire_only(void)
{
    cmd &= 0x10;
}

/* Path step: drops the down key (cmd &= 0x1D); ball_stay_down also calls it. */
void step_keys_no_down(void)
{
    cmd &= 0x1D;
}

/* Path step: drops the fire key (cmd &= 0x0F). */
void step_keys_no_fire(void)
{
    cmd &= 0x0F;
}

/* Path step: reads the item at the ball's cell and collects it if any. */
void step_item_check(void)
{
    cell_get_item(cell_ix);
    if (cur_cell_item_no)
        item_collect();
}

/* Path step 0 of paths 0, 0x11 and PATH_BOUNCE_VAR1..4: bounce sound and bounce anim of the ball's tile. */
void step_bounce(void)
{
    unsigned char c;

    c = sound_dev != SND_MT32 ? bouncesnd_spk[g_tileu] : bouncesnd_midi[g_tileu];
    if (c)
        sfx_play(c);
    tileanim_at_ball_nz(tasel_bounce[g_tileu]);
}

/* Path step 0 of the left hops: tile anim tasel_01, wall anim wasel_01 if not at column 0. */
void step_hop_left(void)
{
    if (done_path_no != PATH_RISE && done_path_no != PATH_RISE_B)
        tileanim_ball_sel(tasel_01);
    if (column_of_ball)
        wallanim_start(wasel_01[the_wall]);
}

/* Path step 0 of the right hops: tile anim tasel_02, wall anim wasel_02 if not at column 7. */
void step_hop_right(void)
{
    if (done_path_no != PATH_RISE && done_path_no != PATH_RISE_B)
        tileanim_ball_sel(tasel_02);
    if (column_of_ball != BOARD_LAST_COL)
        wallanim_start(wasel_02[the_wall]);
}

/* Path step: ball_tile_enter on the ball's cell; clears exit_open_cur when the_slot0 == 0x5B. */
void step_tile_enter(void)
{
    g_tanim_cell_ix = cell_ix;
    ball_tile_enter();
    if (the_slot0 == 0x5B)
        exit_open_cur = 0;
}

/* Path step 0 of the up paths (3, 6, 7, 0x2B): does nothing. */
void step_empty(void)
{
}

/* Path step 0 of paths 8, 0x14, 0x18: sound 8, tile anim 0x18, wall anim wasel_08 if not at column 0. */
void step_hop_left_8(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_HOP : SFXM_HOP);
    tileanim_at_ball(0x18);
    if (column_of_ball)
        wallanim_start(wasel_08[the_wall]);
}

/* Path step 0 of paths 9, 0x15, 0x19: sound 8, tile anim 0x19, wall anim wasel_09 if not at column 7. */
void step_hop_right_9(void)
{
    sfx_play(sound_dev != SND_MT32 ? SFX_HOP : SFXM_HOP);
    tileanim_at_ball(0x19);
    if (column_of_ball != BOARD_LAST_COL)
        wallanim_start(wasel_09[the_wall]);
}

/* Path 0x27 step 0: step_wall_25 if not at column 0. */
void step_wall_27(void)
{
    if (column_of_ball)
        step_wall_25();
}

/* Path 0x25 step 0: wall anim wasel_27 on the left wall, keys cleared. */
void step_wall_25(void)
{
    wallanim_by_wall(wasel_27);
}

/* Path 0x28 step 0: step_wall_26 if not at column 7. */
void step_wall_28(void)
{
    if (column_of_ball != BOARD_LAST_COL)
        step_wall_26();
}

/* Path 0x26 step 0: wall anim wasel_28 on the right wall, keys cleared. */
void step_wall_26(void)
{
    b_wanim_square = cell_ix;
    wallanim_by_wall(wasel_28);
}

/* Path 0x29 step 0: wall anim wasel_27, keys cleared. */
void step_wall_29(void)
{
    wallanim_by_wall(wasel_27);
}

/* Path 0x2A step 0: wall anim wasel_28 on the right wall, keys cleared. */
void step_wall_2a(void)
{
    b_wanim_square = cell_ix;
    wallanim_by_wall(wasel_28);
}

/* Starts the wall anim p[the_wall] and clears the keys. */
void wallanim_by_wall(unsigned char *p)
{
    wallanim_start(p[the_wall]);
    cmd = 0;
}

/* Paths 0x38, 0x3A step 0: wall anim wasel_08 if not at column 0, keys cleared. */
void step_wall_38(void)
{
    if (column_of_ball) {
        wallanim_start(wasel_08[the_wall]);
        cmd = 0;
    }
}

/* Paths 0x39, 0x3B step 0: wall anim wasel_09 if not at column 7, keys cleared. */
void step_wall_39(void)
{
    if (column_of_ball != BOARD_LAST_COL) {
        wallanim_start(wasel_09[the_wall]);
        cmd = 0;
    }
}

/* Paths 0x34, 0x36 step 3: step_wall_1a if not at column 0. */
void step_wall_34(void)
{
    if (column_of_ball)
        step_wall_1a();
}

/* Path 0x1A step 3: wall anim wasel_34, keys cleared. */
void step_wall_1a(void)
{
    wallanim_start(wasel_34[the_wall]);
    cmd = 0;
}

/* Paths 0x35, 0x37 step 3: step_wall_1b if not at column 7. */
void step_wall_35(void)
{
    if (column_of_ball != BOARD_LAST_COL)
        step_wall_1b();
}

/* Path 0x1B step 3: wall anim wasel_35, keys cleared. */
void step_wall_1b(void)
{
    wallanim_start(wasel_35[the_wall]);
    cmd = 0;
}
