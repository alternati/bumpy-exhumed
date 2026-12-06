/* target: GFXSETUP */
/* opts: -mc -G -O -N -Z */
/* GFXSETUP.C: copying a page, cutting the tile images out of the loaded sheet, and filling in the blit descriptors.
   Code only: its variables and tables are defined in GAME.C (one _BSS block and one _DATA block,
   as in the original), and reached through game.h. Split from GAME.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject. The bytes prove two C files in 0BF9h-711Fh and that the first ends somewhere in 4263h-5C87h. */
/* Neighbours: uses GAME (14), GLOBALS (11), BLITSTUB (1), MUSIC (1), STARTUP (1); used by GAME (2), STARTUP (1). */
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

/* Copies the whole of page src_page to page dst_page. */
void page_copy(int src_page, int dst_page)
{
    blt_work->spage = src_page;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->dpage = dst_page;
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
    /* Fills in, once, the fields that never change in the blit request blocks; the callers set the rest
       (positions, images) before each blit. Who uses which block: blt_savel3 and blt_savearea save the
       background (ball_save_bg, mon_save_bg; wallanim_show also uses blt_savel3); blt_restl3 and
       blt_restarea put it back (ball_restore_bg, mon_restore_bg; wallanim_render also uses blt_restarea);
       blt_tile_bg and blt_save70 belong to tileanim_render and blt_rest70 to tileanim_show; blt_wall_bg,
       blt_wall_mask and blt_save71 belong to wallanim_render and blt_rest71 to wallanim_show; blt_cell_bg
       redraws a cell (cell_refresh, item_score). blt_tile_bg_tmp and blt_tile_mask are filled in here and
       named by no other C function. */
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
