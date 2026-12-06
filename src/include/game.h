/* game.h: the game: the board, the ball, the monster, drawing them (GAME and the modules
   split from it). */
#ifndef GAME_H
#define GAME_H

struct s_drawspr;
struct s_hs;
struct s_level;
struct s_obj;
struct s_pal;

/* GLOBALS.C: GLOBALS */
extern unsigned char cur_life_ball;  /* DS:791A, name chosen */
extern char c_pad0[1];  /* DS:791B, name chosen */
extern int16 map_xpos_cur;  /* DS:791C, name chosen */
extern int16 map_ypos_cur;  /* DS:791E, name chosen */
extern unsigned char cur_mon_odds0;
extern unsigned char m_tile;  /* DS:7921, name chosen */
extern unsigned char enter_tile0;  /* DS:7922, name chosen */
extern unsigned char enter_cur;  /* DS:7923, name chosen */
extern unsigned char g_tileu;  /* DS:7924, name chosen */
extern char pad40[1];  /* DS:7925, name chosen */
extern void *iobuf;  /* DS:7926, name chosen */
extern char fill41[1];  /* DS:792B, name chosen */
extern unsigned char g_path;  /* DS:792C, name chosen */
extern char pad_30[1];  /* DS:792D, name chosen */
extern unsigned char b_glyph[44];  /* DS:792E, name chosen */
extern unsigned char mon_spr[44];  /* DS:795A, name chosen */
extern unsigned char my_blk_hud_sprs[44];  /* DS:7986, name chosen */
extern unsigned char world_id;  /* DS:79B2, name chosen */
extern unsigned char mon_roll;
extern unsigned char cur_drop_anim_no;  /* DS:79B4, name chosen */
extern unsigned char cur_speed_opt_no;  /* DS:79B5, name chosen */
extern unsigned char kept_choice_cur;  /* DS:79B6, name chosen */
extern unsigned char cur_open_wait_no;  /* DS:79B7, name chosen */
extern unsigned char cur_cell_item_no;  /* DS:79B8, name chosen */
extern unsigned char g_above;  /* DS:79B9, name chosen */
extern int16 mon_xpos;
extern int16 mon_ypos;
extern unsigned char cur_glyph_imgs_id[3][0x180];  /* DS:79BE, name chosen */
extern unsigned char cur_glyph_imgs2_at[4][256];  /* DS:7E3E, name chosen */
extern char h_pad_r0[4];  /* DS:823E, name chosen */
extern unsigned char cur_land_rest_cnt;  /* DS:8242, name chosen */
extern unsigned char phase;
extern unsigned char cmd;
extern char pad1[1];  /* DS:8245, name chosen */
extern unsigned char *s_map_table;  /* DS:8246, name chosen */
extern int16 spr_now;  /* DS:824A, name chosen */
extern unsigned char s_cnt_down;  /* DS:824C, name chosen */
extern unsigned char steps_val;  /* DS:824D, name chosen */
extern unsigned char b_speed1_img[768];  /* DS:824E, name chosen */
extern unsigned char choiceno;  /* DS:854E, name chosen */
extern unsigned char s_slow_bits;  /* DS:854F, name chosen */
extern unsigned char s_exit_cnt0;  /* DS:8550, name chosen */
extern unsigned char the_wall;  /* DS:8551, name chosen */
extern unsigned char done_path_no;  /* DS:8552, name chosen */
extern char g_filler_x1[1];  /* DS:8553, name chosen */
extern int16 *b_mark_pos_tab;  /* DS:8554, name chosen */
extern int16 the_col_bg;  /* DS:8558, name chosen */
extern int16 the_row_bg;  /* DS:855A, name chosen */
extern char w_padding_z0[1];  /* DS:855F, name chosen */
extern int16 monster_spr_idx;  /* DS:8560, name chosen */
extern unsigned char g_monpath_cur;
extern unsigned char b_mon_step_cnt;  /* DS:8563, name chosen */
extern unsigned char b_enemy_col_no;  /* DS:8564, name chosen */
extern unsigned char b_enemy_row_no;  /* DS:8565, name chosen */
extern unsigned char b_wall_slot_no;  /* DS:8566, name chosen */
extern char b_never_used_f0[5];  /* DS:8567, name chosen */
extern unsigned char the_slot0;  /* DS:856C, name chosen */
extern unsigned char balldead;  /* DS:856D, name chosen */
extern unsigned char cell_ix;  /* DS:856E, name chosen */
extern unsigned char g_tanim_cell_ix;  /* DS:856F, name chosen */
extern unsigned char b_wanim_square;  /* DS:8570, name chosen */
extern unsigned char monster_cell_ix;
extern unsigned char exitsquare;  /* DS:8572, name chosen */
extern struct s_hs *recptr;  /* DS:8574, name chosen */
extern unsigned char slot_next0;  /* DS:8578, name chosen */
extern unsigned char slot_next1;  /* DS:8579, name chosen */
extern int16 s_bg_col_kept0;  /* DS:857A, name chosen */
extern int16 s_row_of_kept0;  /* DS:857C, name chosen */
extern unsigned char *the_io_ptr;  /* DS:857E, name chosen */
extern unsigned char the_cut_blk[768];  /* DS:8582, name chosen */
extern int16 the_x_ball0;  /* DS:8882, name chosen */
extern struct s_drawspr *txt_sprite;
extern unsigned char tmp_blk[768];  /* DS:8888, name chosen */
extern unsigned char the_bar_blk[768];  /* DS:8B88, name chosen */
extern int16 the_y_ball0;  /* DS:8E88, name chosen */
extern unsigned char last_sel;  /* DS:8E8A, name chosen */
extern unsigned char the_on_tile;  /* DS:8E8B, name chosen */
extern unsigned char the_on_wall;  /* DS:8E8C, name chosen */
extern unsigned char m_tile_img_cur[1024];  /* DS:8E8D, name chosen */
extern unsigned char gameend;  /* DS:928D, name chosen */
extern int16 s_prev_col_cur;  /* DS:928E, name chosen */
extern int16 the_bx_cur;  /* DS:9290, name chosen */
extern int16 the_by_cur;  /* DS:9292, name chosen */
extern unsigned char the_bg_mon0[1024];  /* DS:9294, name chosen */
extern unsigned char screen_save_pos[1280];  /* DS:9694, name chosen */
extern int16 was_row;  /* DS:9B94, name chosen */
extern struct s_pal *g_palette_of_pic;  /* DS:9B96, name chosen */
extern int16 g_col_of_cell_ix;  /* DS:9B9A, name chosen */
extern int16 wb;  /* DS:9B9C, name chosen */
extern struct s_drawspr *the_mon_spr;
extern int16 cell_row;  /* DS:9BA2, name chosen */
extern int16 cur_ball_w;  /* DS:9BA4, name chosen */
extern unsigned char *the_wall_open;  /* DS:9BA6, name chosen */
extern unsigned char *map_spot;  /* DS:9BAA, name chosen */
extern unsigned char bflip;
extern unsigned char tile_cut_b[384];  /* DS:9BAF, name chosen */
extern unsigned char mflip;
extern unsigned char g_finished_board;  /* DS:9D30, name chosen */
extern char p_pad90[1];  /* DS:9D31, name chosen */
extern int16 rest_h_id;  /* DS:9D32, name chosen */
extern int16 rest_w_id;  /* DS:9D34, name chosen */
extern int16 s_ball_save_col_at;  /* DS:9D36, name chosen */
extern int16 s_ball_save_row_at;  /* DS:9D38, name chosen */
extern unsigned char the_cut_img_at[384];  /* DS:9D3A, name chosen */
extern unsigned char the_img_cut_at[256];  /* DS:9EBA, name chosen */
extern unsigned char the_cut_part[256];  /* DS:9FBA, name chosen */
extern int16 *g_mon_script_ptr;  /* DS:A0BA, name chosen */
extern unsigned char *b_tanim_step_cur;  /* DS:A0BE, name chosen */
extern unsigned char *wanim_sp;  /* DS:A0C2, name chosen */
extern void *game_sheet;  /* DS:A0C6, name chosen */
extern unsigned char dying_cnt;
extern unsigned char num_items;  /* DS:A0CF, name chosen */
extern struct s_drawspr *hud_icons;
extern int32 s_game_score_cur;  /* DS:A0D4, name chosen */
extern struct s_level *level_now;  /* DS:A0D8, name chosen */
extern unsigned char the_aframe_no;  /* DS:A0DC, name chosen */
extern char h_fill80[1];  /* DS:A0DD, name chosen */
extern int16 sprite_of_mon;
extern unsigned char shut_over_now;  /* DS:A0E0, name chosen */
extern unsigned char shut_down_now;  /* DS:A0E1, name chosen */
extern unsigned char shut_left_now;  /* DS:A0E2, name chosen */
extern char h_fill90[1];  /* DS:A0E3, name chosen */
extern unsigned char buf_board[194];  /* DS:A0E4, name chosen */
extern unsigned char board_wall_color0;  /* DS:A1A6, name chosen */
extern unsigned char jump_fx_val;  /* DS:A1A7, name chosen */
extern unsigned char redraw_p2;  /* DS:A1A8, name chosen */
extern unsigned char ball_out_b0;  /* DS:A1A9, name chosen */
extern unsigned char monster_caught_flag;  /* DS:A1AA, name chosen */
extern char p_fill90[1];  /* DS:A1AB, name chosen */
extern int16 *ball_path;
extern unsigned char b_mon_steps_left0;  /* DS:A1B0, name chosen */
extern unsigned char exit_open_cur;  /* DS:A1B1, name chosen */
extern unsigned char right_shut;  /* DS:A1B2, name chosen */
extern char h_filler_50[1];  /* DS:A1B3, name chosen */
extern char g_never_used_j0[1];  /* DS:8573, name chosen */
extern unsigned char g_row_of_ball;  /* DS:855C, name chosen */
extern unsigned char s_anim_timer0;  /* DS:855D, name chosen */
extern unsigned char column_of_ball;  /* DS:855E, name chosen */
extern int16 save_col0;  /* DS:A0CA, name chosen */
extern int16 cur_y_cnt;  /* DS:A0CC, name chosen */
extern unsigned char cur_path_step_ch;  /* DS:792A, name chosen */

/* GAME.C: GAME */
void ball_path_handler(void);
char life_lose(void);
void ball_land_keys(void);
void ball_reset(void);
void level_copy(void);
void map_entry_set(void);
void speed_wait(void);
void ball_hop_left_8(void);
void ball_on_keys(void);
void ball_go_up(void);
void ball_fall(void);
void ball_save_bg(void);
void ball_fly_l_end(void);
void ball_fly_r_end(void);
void ball_stay_down(void);
void ball_hop_left(void);
void ball_hop_right(void);
void ball_up_path(void);
void ball_read_tile(void);
void ball_restore_bg(void);
void ball_draw(void);
void ball_keep_rect(void);
extern struct s_obj *blt_restarea;
extern struct s_obj *blt_cell_bg;
extern struct s_obj *blt_tile_bg_tmp;
extern struct s_obj *blt_tile_mask;
extern unsigned char ega_map_menu[16];
extern unsigned char *menu_speed_imgs[3];
extern unsigned char *ega_map_world_tab[9];
void map_marks_draw(void);
void map_go_up(void);
void map_go_down(void);
void map_go_left(void);
void map_go_right(void);
unsigned char map_enter_level(void);
extern unsigned char ega_map_worlds[9][16];
extern int16 protect_pal[16];
extern unsigned char protect_state;
extern unsigned char *map_nodes_tab[9];
extern int16 *map_marks_tab[9];
void copy_protect(void);
void sprites_setup(void);
void files_load_game(void);
unsigned char menu_run(void);
void map_run(void);
void gameover_show(void);
void level_setup(void);
void mon_keep_rect(void);
void mon_save_bg(void);
void mon_restore_bg(void);
void ball_path_step(void);
void tileanim_step(void);
void wallanim_step(void);
void cell_refresh(void);
void tileanim_render(void);
void wallanim_render(void);
void tileanim_show(void);
void wallanim_show(void);
void mon_draw(void);
void game_keys(void);
void exit_blink_tick(void);
unsigned char world_all_done(void);
void game_won_show(void);
void password_show(void);
void world_load(void);
void key_wait(void);
extern void (*mon_after_path[11])(void);
extern struct s_obj *blt_tile_bg;
extern struct s_obj *blt_save70;
void screen_wipe(void);
extern struct s_obj *blt_wall_bg;
extern struct s_obj *blt_wall_mask;
extern struct s_obj *blt_save71;
extern unsigned char ega_map_title[16];
void title_music(void);
extern unsigned char ega_map_score[16];
extern int16 map_enter_path[67];
void map_ball_rect(void);
extern int16 title_wait_seed;
extern struct s_obj *blt_rest70;
void title_show(void);
void ball_path_end(void);
void ball_caught(void);
void input_poll(void);
void ball_longhop_left(void);
extern struct s_obj *blt_rest71;
extern struct s_obj *blt_restl3;
extern void (*ball_after_path[65])(void);
void ball_left_25(void);
void ball_right_26(void);
extern struct s_obj *blt_savel3;
extern struct s_obj *blt_savearea;
extern unsigned char wall_open_queue[50];
void board_draw_bg(void);
void map_ball_frame(void);
void ball_unstick_l(void);
void ball_land_nokey(void);
void map_mark_draw(void);
extern void (*mon_cell_by_path[10])(void);
void ball_exit_end(void);
void ball_wall_l_end(void);
void ball_wall_r_end(void);
void ball_stuck_r_wait(void);
void ball_stuck_l_wait(void);
void ball_burst_end(void);
void ball_fell_off_end(void);
void ball_dying_step(void);
void ball_rise_end(void);
void ball_rest_wait(void);
void ball_hang_wait(void);
void ball_unhang_end(void);
void ball_teleport(void);
void ball_land(void);
extern unsigned char ega_map_game[16];
extern int16 ball_hit_l;
extern int16 ball_hit_r;
extern int16 ball_hit_t;
extern int16 ball_hit_b;
extern int16 mon_hit_l;
extern int16 mon_hit_r;
extern int16 mon_hit_t;
extern int16 mon_hit_b;
extern unsigned char map_nodes_w1[154];
extern unsigned char map_marks_w1[60];
extern unsigned char map_nodes_w2[154];
extern unsigned char map_marks_w2[60];
extern unsigned char map_nodes_w3[154];
extern unsigned char map_marks_w4[48];
extern unsigned char map_nodes_w5[126];
extern unsigned char map_marks_w5[48];
extern unsigned char map_nodes_w6[154];
extern unsigned char map_marks_w6[60];
extern unsigned char map_nodes_w7[126];
extern unsigned char map_marks_w7[48];
extern unsigned char map_nodes_w8[154];
extern unsigned char map_marks_w8[60];
extern unsigned char map_nodes_w9[126];
extern unsigned char map_marks_w9[48];
extern char protect_state_pad;
extern unsigned char ega_map_ending[16];
extern unsigned char map_marks_w3[60];
extern unsigned char map_nodes_w4[126];
void board_draw(void);
void ball_hop_right_9(void);
void ball_calc_rect(void);
void password_enter(void);
void pause_50(void);
void ball_longhop_right(void);
void ball_unstick_r(void);
void ball_hang_end(void);
void game_run(void);

/* BALLMOVE.C: BALLMOVE */
void ball_set_path(unsigned char path);
void ball_lift_fire(void);
void ball_lift_idle(void);
void ball_lift_keys(void);
void ball_lift_try_dn(void);
void ball_lift_try_l(void);
void ball_lift_try_r(void);
void ball_lift_stop(void);
void ball_lift_up(void);
void ball_lift_down(void);
void ball_lift_left(void);
void ball_lift_right(void);
void ball_do_move(unsigned char move);
void ball_place(void);
void ball_anim_tick(unsigned char nframes, unsigned char ticks, int16 *sprites);
void ball_anim_next(unsigned char nframes, int16 *sprites);
char cell_has_tile(unsigned char i);
char cell_has_wall(unsigned char i);
void ball_lift_go(unsigned char path);
void ball_lift_start(void);
void board_draw_save(void);
void game_pause(void);
void mon_place(void);
void ball_path_go(unsigned char path);
void ball_bounce(void);
void ball_fall_off(void);
void ball_land_rest(void);
void ball_tile_move(void);
void ball_tile_move_r(void);
void ball_end_tile0a(void);
void ball_enter_teleport(void);
void ball_lift_hop_l(void);
void ball_lift_wait(void);
void ball_lift_move_end(void);
void ball_tile_move_l(void);
void ball_lift_hop_r(void);

/* MONSTER.C: MONSTER */
void mon_set_path(unsigned char path);
void mon_try_up(void);
void mon_try_left(void);
void mon_try_right(void);
void mon_calc_rect(void);
void mon_path_step(void);
void ball_hitbox(void);
void mon_hitbox(void);
void mon_think(void);
void mon_check_catch(void);
void mon_boxed_in(void);
void mon_cell_update(void);
void mon_after_up(void);
void mon_after_down(void);
void mon_after_left(void);
void mon_after_right(void);
void mon_cell_up(void);
void mon_cell_down(void);
void mon_cell_left(void);
void mon_cell_right(void);
void mon_try_down(void);

/* GFXSETUP.C: GFXSETUP */
void page_copy(int src_page, int dst_page);
void tiles_cut(void);
void blit_setup(void);

/* HISCORE.C: HISCORE */
void hiscore_name_enter(unsigned char row);
void hiscore_show(void);
void hiscore_list(void);

#endif
