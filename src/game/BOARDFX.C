/* target: BOARDFX */
/* opts: -mc -G -O -N -Z */
/* BOARDFX.C: what the ball does to the board: starting tile and wall animations, reading a cell's tile, wall and item, collecting and scoring items, entering a tile.
   Code only: its variables and tables are defined in GAME.C and STEPS.C (one _BSS block, two _DATA blocks,
   as in the original), and reached through game.h. Split from STEPS.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject: code of the original's second C file (the one of password_input), which ran to 711Fh. */
/* Neighbours: uses GLOBALS (23), GAMEDAT1 (5), ANIMSLOT (2), GAME (1), GAMEDAT2 (1), SFX (1), SNDMENU (1), STARTUP (1); used by PATHSTEP (9), GAME (4), BALLMOVE (2), STEPS (1). */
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

/* Tile anim `anim` (if not 0) at the ball's cell, marking the jump (jump_fx_val: ball_path_end then goes up). */
void tileanim_jump(unsigned char anim)
{
    g_tanim_cell_ix = cell_ix;
    if (anim) {
        jump_fx_val = anim;
        tileanim_start(anim);
    }
}

/* Tile anim `anim` at the ball's cell if it is not 0. */
void tileanim_at_ball_nz(unsigned char anim)
{
    g_tanim_cell_ix = cell_ix;
    if (anim)
        tileanim_start(anim);
}

/* Starts tile anim `anim` on cell g_tanim_cell_ix in a free (or the cell's) slot of tanim_slots, sets the new tile. */
void tileanim_start(unsigned char anim)
{
    struct s_anim *q;
    struct s_animslot *p;
    register unsigned char i;

    q = tileanims[anim];
    i = 0;
again:    /* goto kept: copies the original's jumps (the parameter is reused as a loop variable in crossing loops); no structured form tried matched */
    p = tanim_slots[i];
    anim = p->state;
    i++;
    if (!anim)
        goto again;
    if (anim == 0xFF) {
        i = 0;
        do {
            p = tanim_slots[i];
            anim = p->state;
            i++;
        } while (anim != 0 && anim != 0xFF);
        if (!anim)
            goto assign;
        return;
    } else if (p->cell != g_tanim_cell_ix)
        goto again;
assign:    /* goto target kept, see again: above */
    p->cell = g_tanim_cell_ix;
    level_now->tile[g_tanim_cell_ix] = q->newval;
    p->script = q->script;
    p->state = 1;
}

/* Starts wall anim `anim` (0: nothing) with its sound on wall b_wanim_square in a slot of wanim_slots, sets the new wall. */
void wallanim_start(unsigned char anim)
{
    struct s_anim *q;
    struct s_animslot *p;
    unsigned char i, c;

    if ((b_wall_slot_no = anim) != 0) {
        c = sound_dev != SND_MT32 ? wanimsnd_spk[anim] : wanimsnd_midi[anim];
        if (c)
            sfx_play(c);
        q = wallanims[anim];
        i = 0;
again:    /* goto kept: as in tileanim_start */
        p = (struct s_animslot *)wanim_slots[i];
        anim = p->state;
        i++;
        if (!anim)
            goto again;
        if (anim == 0xFF) {
            i = 0;
            do {
                p = (struct s_animslot *)wanim_slots[i];
                anim = p->state;
                i++;
            } while (anim != 0 && anim != 0xFF);
            if (!anim)
                goto assign;
            if (anim == 0xFF)
                return;
            return;
        } else if (p->cell != b_wanim_square)
            goto again;
assign:    /* goto target kept, see again: above */
        p->cell = b_wanim_square;
        level_now->wall[b_wanim_square] = q->newval;
        p->script = q->script;
        p->state = 1;
    }
}

/* M_tile = the tile of cell i. */
void cell_get_tile(unsigned char i)
{
    m_tile = level_now->tile[i];
}

/* The_wall = the wall of cell i. */
void cell_get_wall(unsigned char i)
{
    the_wall = level_now->wall[i];
}

/* Cur_cell_item_no = the item of cell i. */
void cell_get_item(unsigned char i)
{
    cur_cell_item_no = level_now->item[i];
}

/* Removes the ball's item, scores it; ITEM_UNCOUNTED and ITEM_LIFE are not counted and play no sound here;
   the last counted item: exit anim 0x59, exit blink (exit_open_cur). */
void item_collect(void)
{
    item_collect_flag = 0x0F;
    item_score();
    level_now->item[cell_ix] = 0;
    if (cur_cell_item_no != ITEM_UNCOUNTED && cur_cell_item_no != ITEM_LIFE) {
        num_items--;
        if (!num_items) {
            sfx_play(sound_dev != SND_MT32 ? SFX_ALL_ITEMS : SFXM_ALL_ITEMS);
            g_tanim_cell_ix = exitsquare;
            tileanim_start(0x59);
            exit_open_cur = 1;
            s_exit_cnt0 = 0xF2;
        } else
            sfx_play(sound_dev != SND_MT32 ? SFX_ITEM : SFXM_ITEM);
    }
}

/* Erases the item's cell, +250, item 0x23 a life, 0x2F +9750, 0x30 +49750. */
void item_score(void)
{
    redraw_p2 = 2;
    g_col_of_cell_ix = cellxy[cell_ix].x >> 4;
    cell_row = cellxy[cell_ix].y >> 3;
    blt_cell_bg->cw = (cell_ix & 1) ? 1 : 2;
    s_game_score_cur += 0xFA;
    if (cur_cell_item_no == ITEM_LIFE)
        cur_life_ball++;
    else if (cur_cell_item_no == ITEM_BONUS_A)
        s_game_score_cur += 0x2616;
    else if (cur_cell_item_no == ITEM_BONUS_B)
        s_game_score_cur += 0xC256;
}

/* Tile anim tasel_enter of the tile the ball enters (enter_cur). */
void ball_tile_enter(void)
{
    unsigned char c;

    cell_get_tile(cell_ix);
    c = tasel_enter[m_tile];
    if (c) {
        enter_tile0 = g_tileu;
        enter_cur = c;
        tileanim_at_ball(c);
    }
}

/* Unless cur_land_rest_cnt, tile anim p[g_tileu] at the ball's cell. */
void tileanim_ball_sel(unsigned char *p)
{
    if (!cur_land_rest_cnt)
        tileanim_at_ball_nz(p[g_tileu]);
}

/* Tile anim `anim` at the ball's cell. */
void tileanim_at_ball(unsigned char anim)
{
    g_tanim_cell_ix = cell_ix;
    tileanim_start(anim);
}

/* Ball one column left, then ball_tile_enter; no caller. */
void ball_left_enter(void)
{
    cell_ix--;
    column_of_ball--;
    ball_tile_enter();
}

/* Ball one column right, then ball_tile_enter; no caller. */
void ball_right_enter(void)
{
    cell_ix++;
    column_of_ball++;
    ball_tile_enter();
}
