/* anim.h: board animations and sound effects (STEPS, PATHSTEP, BOARDFX, SFX), and the data
   tables (GAMEDAT1, GAMEDAT2, ANIMSLOT). */
#ifndef ANIM_H
#define ANIM_H

struct s_anim;
struct s_animslot;
struct s_path;

/* STEPS.C: STEPS */
extern struct s_path *monpaths[10];
extern char * passwords[8];
void letter_entry_draw(unsigned char y, unsigned char x, int sprite, unsigned char draw);
unsigned char password_input(unsigned char row, unsigned char col);
void wall_open_step(void);
void num_sprite_draw(uint32 n, unsigned char digits, int x, int y);
void lives_draw(void);
extern unsigned char bsteps_00[84];
#define ball_reset_path ((int16 *)(bsteps_00 + 24))   /* the last 10 steps of bsteps_00 (one array, as the path reads it) */
extern unsigned char bsteps_01[78];
#define unstick_l_path ((int16 *)(bsteps_01 + 54))   /* the last 4 steps of bsteps_01 (one array, as the path reads it) */
extern int16 lift_idle_sprites[22];
extern struct s_path *ballpaths[64];
void wall_match_check(void);
extern unsigned char bsteps_02[78];
#define unstick_r_path ((int16 *)(bsteps_02 + 54))   /* the last 4 steps of bsteps_02 (one array, as the path reads it) */
extern int16 rest_sprites[33];
extern int16 hang_sprites[37];
extern int16 stuck_r_sprites[11];
extern int16 stuck_l_sprites[11];
extern int16 monsprbase[17];  /* DS:2548, defined in STEPS */

/* PATHSTEP.C: PATHSTEP */
void step_keys_no_fire(void);
void step_wall_25(void);
void step_wall_26(void);
void wallanim_by_wall(unsigned char *p);
void step_wall_1a(void);
void step_wall_1b(void);
void ball_hop_sound(void);
void step_keys_no_down(void);
void step_jump_key(void);
void step_kill_sound(void);
void step_wall_hit(void);
void step_sound_b(void);
void step_sound_e(void);
void step_move_up(void);
void step_move_down(void);
void step_move_left(void);
void step_move_right(void);
void step_down_key(void);
void step_keys_clear(void);
void step_item_check(void);
void step_bounce(void);
void step_hop_left(void);
void step_hop_right(void);
void step_tile_enter(void);
void step_empty(void);
void step_hop_left_8(void);
void step_hop_right_9(void);
void step_wall_27(void);
void step_wall_28(void);
void step_wall_29(void);
void step_wall_2a(void);
void step_wall_38(void);
void step_wall_39(void);
void step_wall_34(void);
void step_wall_35(void);
void step_wall_right_kill(void);
void step_above_sound(void);

/* BOARDFX.C: BOARDFX */
void tileanim_start(unsigned char anim);
void wallanim_start(unsigned char anim);
void cell_get_item(unsigned char i);
void item_collect(void);
void ball_tile_enter(void);
void tileanim_jump(unsigned char anim);
void tileanim_at_ball_nz(unsigned char anim);
void cell_get_tile(unsigned char i);
void tileanim_at_ball(unsigned char anim);
void item_score(void);
void cell_get_wall(unsigned char i);
void tileanim_ball_sel(unsigned char *p);
void ball_left_enter(void);
void ball_right_enter(void);

/* SFX.C */
void sfx_play(unsigned char effect);
void sfx_out(unsigned char effect);
void step_none(void);
void sound_dev_setup(void);

/* GAMEDAT1.C: GAMEDAT1 */
extern unsigned char bouncesnd_midi[48];
extern unsigned char bouncesnd_spk[48];
extern unsigned char hopsnd_midi[48];
extern unsigned char hopsnd_spk[48];
extern unsigned char upsnd_midi[48];
extern unsigned char upsnd_spk[48];
extern unsigned char abovesnd_midi[48];
extern unsigned char abovesnd_spk[48];
extern unsigned char wanimsnd_midi[32];
extern unsigned char wanimsnd_spk[32];
extern unsigned char wallsnd_midi[32];
extern unsigned char wallsnd_spk[32];
extern unsigned char item_collect_flag;
extern struct s_anim *tileanims[97];
extern struct s_anim *wallanims[25];
extern unsigned char wasel_27[32];
extern unsigned char wasel_28[32];
extern unsigned char wasel_34[32];
extern unsigned char wasel_35[32];
extern unsigned char tilemove[48];
extern unsigned char tilemove_l[48];
extern unsigned char tilemove_r[48];
extern unsigned char ceilpath[48];
extern unsigned char tile0a_next_move[64];

/* GAMEDAT2.C: GAMEDAT2 */
extern unsigned char tasel_01[48];
extern unsigned char tasel_02[48];
extern unsigned char tasel_jump[48];
extern unsigned char tasel_bounce[48];
extern unsigned char tileframe0[48];
extern int16 *animframes[199];
extern unsigned char wallframe0[32];
extern int16 *wallframes[108];
extern unsigned char wallpath_01[32];
extern unsigned char wallpath_02[32];
extern unsigned char wallpath_08[32];
extern unsigned char wallpath_25[32];
extern unsigned char wallpath_26[32];
extern unsigned char wallpath_1a2[32];
extern unsigned char wallpath_1b2[32];
extern unsigned char wallpath_1a1[32];
extern unsigned char wallpath_1b1[32];
extern unsigned char tasel_enter[42];
extern void (*pathsteps[64][17])(void);
extern unsigned char wallpath_09[32];

/* ANIMSLOT.ASM */
extern char joy0_def[];
extern unsigned char tanim_slot0;
extern unsigned char tanim_slot1;
extern unsigned char tanim_slot2;
extern struct s_animslot *tanim_slots[];
extern unsigned char wanim_slot0;
extern unsigned char wanim_slot1;
extern unsigned char wanim_slot2;
extern unsigned char wanim_slot3;
extern unsigned char *wanim_slots[];

#endif
