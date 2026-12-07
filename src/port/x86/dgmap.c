/* dgmap.c: replaces nothing. DGROUP's variables that the port has as C objects, by offset
   (src/port/x86/dgwin.c). Written by tools/dgmap.py from the exact link's map and the linked
   port; do not edit by hand. asm: an assembly module owns it, so it starts with the EXE's
   bytes. */
#include "dgwin.h"

extern unsigned char levelfiles[];
extern unsigned char tile_spr_xy[];
extern unsigned char cellxy[];
extern unsigned char wall_spr_xy[];
extern unsigned char blt_work[];
extern unsigned char game_pal[];
extern unsigned char ega_map_title[];
extern unsigned char ega_map_menu[];
extern unsigned char ega_map_worlds[];
extern unsigned char ega_map_world_tab[];
extern unsigned char ega_map_game[];
extern unsigned char ega_map_score[];
extern unsigned char ega_map_ending[];
extern unsigned char protect_pal[];
extern unsigned char menu_speed_imgs[];
extern unsigned char tilefx[];
extern unsigned char ball_after_path[];
extern unsigned char ball_hit_l[];
extern unsigned char ball_hit_r[];
extern unsigned char ball_hit_t[];
extern unsigned char ball_hit_b[];
extern unsigned char mon_hit_l[];
extern unsigned char mon_hit_r[];
extern unsigned char mon_hit_t[];
extern unsigned char mon_hit_b[];
extern unsigned char mon_cell_by_path[];
extern unsigned char mon_after_path[];
extern unsigned char wall_open_queue[];
extern unsigned char blt_savel3[];
extern unsigned char blt_rest71[];
extern unsigned char blt_rest70[];
extern unsigned char blt_restl3[];
extern unsigned char blt_wall_bg[];
extern unsigned char blt_wall_mask[];
extern unsigned char blt_save71[];
extern unsigned char blt_tile_bg[];
extern unsigned char blt_tile_bg_tmp[];
extern unsigned char blt_tile_mask[];
extern unsigned char blt_save70[];
extern unsigned char blt_cell_bg[];
extern unsigned char blt_restarea[];
extern unsigned char blt_savearea[];
extern unsigned char hiscores[];
extern unsigned char gamefiles[];
extern unsigned char map_nodes_w1[];
extern unsigned char map_marks_w1[];
extern unsigned char map_nodes_w2[];
extern unsigned char map_marks_w2[];
extern unsigned char map_nodes_w3[];
extern unsigned char map_marks_w3[];
extern unsigned char map_nodes_w4[];
extern unsigned char map_marks_w4[];
extern unsigned char map_nodes_w5[];
extern unsigned char map_marks_w5[];
extern unsigned char map_nodes_w6[];
extern unsigned char map_marks_w6[];
extern unsigned char map_nodes_w7[];
extern unsigned char map_marks_w7[];
extern unsigned char map_nodes_w8[];
extern unsigned char map_marks_w8[];
extern unsigned char map_nodes_w9[];
extern unsigned char map_marks_w9[];
extern unsigned char map_nodes_tab[];
extern unsigned char map_marks_tab[];
extern unsigned char map_enter_path[];
extern unsigned char protect_state[];
extern unsigned char protect_state_pad[];
extern unsigned char title_wait_seed[];
extern unsigned char passwords[];
extern unsigned char bsteps_00[];
extern unsigned char ball_reset_path[];
extern unsigned char bpath_00[];
extern unsigned char bpath_00p[];
extern unsigned char bsteps_01[];
extern unsigned char unstick_l_path[];
extern unsigned char bpath_01[];
extern unsigned char bpath_01p[];
extern unsigned char bsteps_02[];
extern unsigned char unstick_r_path[];
extern unsigned char bpath_02[];
extern unsigned char bpath_02p[];
extern unsigned char bsteps_03[];
extern unsigned char bpath_03[];
extern unsigned char bpath_03p[];
extern unsigned char bsteps_04[];
extern unsigned char bpath_04[];
extern unsigned char bpath_04p[];
extern unsigned char rest_sprites[];
extern unsigned char bsteps_06[];
extern unsigned char bpath_06[];
extern unsigned char bpath_06p[];
extern unsigned char bsteps_07[];
extern unsigned char bpath_07[];
extern unsigned char bpath_07p[];
extern unsigned char bsteps_08[];
extern unsigned char bpath_08[];
extern unsigned char bpath_08p[];
extern unsigned char bpath_09[];
extern unsigned char bpath_09p[];
extern unsigned char bsteps_0A[];
extern unsigned char bpath_0A[];
extern unsigned char bpath_0Ap[];
extern unsigned char hang_sprites[];
extern unsigned char bsteps_0C[];
extern unsigned char bpath_0C[];
extern unsigned char bpath_0Cp[];
extern unsigned char bsteps_0D[];
extern unsigned char bpath_0D[];
extern unsigned char bpath_0Dp[];
extern unsigned char bsteps_0E[];
extern unsigned char bpath_0E[];
extern unsigned char bpath_0Ep[];
extern unsigned char bsteps_0F[];
extern unsigned char bpath_0F[];
extern unsigned char bpath_0Fp[];
extern unsigned char bsteps_10[];
extern unsigned char bpath_10[];
extern unsigned char bpath_10p[];
extern unsigned char bsteps_11[];
extern unsigned char bpath_11[];
extern unsigned char bpath_11p[];
extern unsigned char bsteps_12[];
extern unsigned char bpath_12[];
extern unsigned char bpath_12p[];
extern unsigned char bsteps_13[];
extern unsigned char bpath_13[];
extern unsigned char bpath_13p[];
extern unsigned char bsteps_14[];
extern unsigned char bpath_14[];
extern unsigned char bpath_14p[];
extern unsigned char bsteps_15[];
extern unsigned char bpath_15[];
extern unsigned char bpath_15p[];
extern unsigned char bsteps_16[];
extern unsigned char bpath_16[];
extern unsigned char bpath_16p[];
extern unsigned char bsteps_17[];
extern unsigned char bpath_17[];
extern unsigned char bpath_17p[];
extern unsigned char bsteps_18[];
extern unsigned char bpath_18[];
extern unsigned char bpath_18p[];
extern unsigned char bsteps_19[];
extern unsigned char bpath_19[];
extern unsigned char bpath_19p[];
extern unsigned char bsteps_1A[];
extern unsigned char bpath_1A[];
extern unsigned char bpath_1Ap[];
extern unsigned char bpath_1B[];
extern unsigned char bpath_1Bp[];
extern unsigned char lift_idle_sprites[];
extern unsigned char bsteps_1D[];
extern unsigned char bpath_1D[];
extern unsigned char bpath_1Dp[];
extern unsigned char bsteps_1E[];
extern unsigned char bpath_1E[];
extern unsigned char bpath_1Ep[];
extern unsigned char bsteps_1F[];
extern unsigned char bpath_1F[];
extern unsigned char bpath_1Fp[];
extern unsigned char bpath_20[];
extern unsigned char bpath_20p[];
extern unsigned char bsteps_21[];
extern unsigned char bpath_21[];
extern unsigned char bpath_21p[];
extern unsigned char bpath_22[];
extern unsigned char bpath_22p[];
extern unsigned char stuck_r_sprites[];
extern unsigned char stuck_l_sprites[];
extern unsigned char bsteps_25[];
extern unsigned char bpath_25[];
extern unsigned char bpath_25p[];
extern unsigned char bpath_26[];
extern unsigned char bpath_26p[];
extern unsigned char bsteps_27[];
extern unsigned char bpath_27[];
extern unsigned char bpath_27p[];
extern unsigned char bpath_28[];
extern unsigned char bpath_28p[];
extern unsigned char bsteps_29[];
extern unsigned char bpath_29[];
extern unsigned char bpath_29p[];
extern unsigned char bpath_2A[];
extern unsigned char bpath_2Ap[];
extern unsigned char bsteps_2B[];
extern unsigned char bpath_2B[];
extern unsigned char bpath_2Bp[];
extern unsigned char bsteps_2C[];
extern unsigned char bpath_2C[];
extern unsigned char bpath_2Cp[];
extern unsigned char bsteps_2E[];
extern unsigned char bpath_2E[];
extern unsigned char bpath_2Ep[];
extern unsigned char bsteps_2F[];
extern unsigned char bpath_2F[];
extern unsigned char bpath_2Fp[];
extern unsigned char bsteps_32[];
extern unsigned char bpath_32[];
extern unsigned char bpath_32p[];
extern unsigned char bpath_33[];
extern unsigned char bpath_33p[];
extern unsigned char bsteps_34[];
extern unsigned char bpath_34[];
extern unsigned char bpath_34p[];
extern unsigned char bpath_35[];
extern unsigned char bpath_35p[];
extern unsigned char bsteps_36[];
extern unsigned char bpath_36[];
extern unsigned char bpath_36p[];
extern unsigned char bpath_37[];
extern unsigned char bpath_37p[];
extern unsigned char bsteps_38[];
extern unsigned char bpath_38[];
extern unsigned char bpath_38p[];
extern unsigned char bpath_39[];
extern unsigned char bpath_39p[];
extern unsigned char bsteps_3A[];
extern unsigned char bpath_3A[];
extern unsigned char bpath_3Ap[];
extern unsigned char bpath_3B[];
extern unsigned char bpath_3Bp[];
extern unsigned char bsteps_3C[];
extern unsigned char bpath_3C[];
extern unsigned char bpath_3Cp[];
extern unsigned char bsteps_3D[];
extern unsigned char bpath_3D[];
extern unsigned char bpath_3Dp[];
extern unsigned char bsteps_3E[];
extern unsigned char bpath_3E[];
extern unsigned char bpath_3Ep[];
extern unsigned char bsteps_3F[];
extern unsigned char bpath_3F[];
extern unsigned char bpath_3Fp[];
extern unsigned char ballpaths[];
extern unsigned char ballpaths_05[];
extern unsigned char ballpaths_06[];
extern unsigned char ballpaths_0B[];
extern unsigned char ballpaths_0C[];
extern unsigned char ballpaths_1C[];
extern unsigned char ballpaths_1D[];
extern unsigned char ballpaths_23[];
extern unsigned char ballpaths_25[];
extern unsigned char msteps_01[];
extern unsigned char mpath_01[];
extern unsigned char mpath_01p[];
extern unsigned char msteps_02[];
extern unsigned char mpath_02[];
extern unsigned char mpath_02p[];
extern unsigned char msteps_03[];
extern unsigned char mpath_03[];
extern unsigned char mpath_03p[];
extern unsigned char mpath_04[];
extern unsigned char mpath_04p[];
extern unsigned char msteps_05[];
extern unsigned char mpath_05[];
extern unsigned char mpath_05p[];
extern unsigned char msteps_06[];
extern unsigned char mpath_06[];
extern unsigned char mpath_06p[];
extern unsigned char msteps_07[];
extern unsigned char mpath_07[];
extern unsigned char mpath_07p[];
extern unsigned char mpath_08[];
extern unsigned char mpath_08p[];
extern unsigned char msteps_09[];
extern unsigned char mpath_09[];
extern unsigned char mpath_09p[];
extern unsigned char monpaths[];
extern unsigned char monsprbase[];
extern unsigned char bouncesnd_midi[];
extern unsigned char bouncesnd_spk[];
extern unsigned char hopsnd_midi[];
extern unsigned char hopsnd_spk[];
extern unsigned char upsnd_midi[];
extern unsigned char upsnd_spk[];
extern unsigned char abovesnd_midi[];
extern unsigned char abovesnd_spk[];
extern unsigned char wanimsnd_midi[];
extern unsigned char wanimsnd_spk[];
extern unsigned char wallsnd_midi[];
extern unsigned char wallsnd_spk[];
extern unsigned char drums[];
extern unsigned char item_collect_flag[];
extern unsigned char tascript_01[];
extern unsigned char tanim_01[];
extern unsigned char tascript_02[];
extern unsigned char tanim_02[];
extern unsigned char tascript_03[];
extern unsigned char tanim_03[];
extern unsigned char tascript_04[];
extern unsigned char tanim_04[];
extern unsigned char tascript_05[];
extern unsigned char tanim_05[];
extern unsigned char tascript_06[];
extern unsigned char tanim_06[];
extern unsigned char tascript_07[];
extern unsigned char tanim_07[];
extern unsigned char tascript_08[];
extern unsigned char tanim_08[];
extern unsigned char tascript_09[];
extern unsigned char tanim_09[];
extern unsigned char tascript_0A[];
extern unsigned char tanim_0A[];
extern unsigned char tascript_0B[];
extern unsigned char tanim_0B[];
extern unsigned char tascript_0C[];
extern unsigned char tanim_0C[];
extern unsigned char tascript_0D[];
extern unsigned char tanim_0D[];
extern unsigned char tascript_0E[];
extern unsigned char tanim_0E[];
extern unsigned char tascript_0F[];
extern unsigned char tanim_0F[];
extern unsigned char tascript_10[];
extern unsigned char tanim_10[];
extern unsigned char tascript_11[];
extern unsigned char tanim_11[];
extern unsigned char tascript_12[];
extern unsigned char tanim_12[];
extern unsigned char tascript_13[];
extern unsigned char tanim_13[];
extern unsigned char tascript_31[];
extern unsigned char tanim_31[];
extern unsigned char tascript_32[];
extern unsigned char tanim_32[];
extern unsigned char tascript_14[];
extern unsigned char tanim_14[];
extern unsigned char tascript_15[];
extern unsigned char tanim_15[];
extern unsigned char tascript_16[];
extern unsigned char tanim_16[];
extern unsigned char tascript_17[];
extern unsigned char tanim_17[];
extern unsigned char tascript_18[];
extern unsigned char tanim_18[];
extern unsigned char tascript_19[];
extern unsigned char tanim_19[];
extern unsigned char tascript_1A[];
extern unsigned char tanim_1A[];
extern unsigned char tascript_1B[];
extern unsigned char tanim_1B[];
extern unsigned char tascript_1C[];
extern unsigned char tanim_1C[];
extern unsigned char tascript_1D[];
extern unsigned char tanim_1D[];
extern unsigned char tascript_3F[];
extern unsigned char tanim_3F[];
extern unsigned char tascript_1E[];
extern unsigned char tanim_1E[];
extern unsigned char tascript_1F[];
extern unsigned char tanim_1F[];
extern unsigned char tascript_20[];
extern unsigned char tanim_20[];
extern unsigned char tascript_21[];
extern unsigned char tanim_21[];
extern unsigned char tascript_23[];
extern unsigned char tanim_23[];
extern unsigned char tascript_24[];
extern unsigned char tanim_24[];
extern unsigned char tascript_22[];
extern unsigned char tanim_22[];
extern unsigned char tascript_35[];
extern unsigned char tanim_35[];
extern unsigned char tascript_36[];
extern unsigned char tanim_36[];
extern unsigned char tascript_25[];
extern unsigned char tanim_25[];
extern unsigned char tascript_26[];
extern unsigned char tanim_26[];
extern unsigned char tascript_27[];
extern unsigned char tanim_27[];
extern unsigned char tascript_33[];
extern unsigned char tanim_33[];
extern unsigned char tascript_37[];
extern unsigned char tanim_37[];
extern unsigned char tascript_38[];
extern unsigned char tanim_38[];
extern unsigned char tascript_39[];
extern unsigned char tanim_39[];
extern unsigned char tascript_3A[];
extern unsigned char tanim_3A[];
extern unsigned char tascript_34[];
extern unsigned char tanim_34[];
extern unsigned char tascript_3B[];
extern unsigned char tanim_3B[];
extern unsigned char tascript_3C[];
extern unsigned char tanim_3C[];
extern unsigned char tascript_3D[];
extern unsigned char tanim_3D[];
extern unsigned char tascript_3E[];
extern unsigned char tanim_3E[];
extern unsigned char tascript_28[];
extern unsigned char tanim_28[];
extern unsigned char tascript_29[];
extern unsigned char tanim_29[];
extern unsigned char tascript_2A[];
extern unsigned char tanim_2A[];
extern unsigned char tascript_2B[];
extern unsigned char tanim_2B[];
extern unsigned char tascript_2C[];
extern unsigned char tanim_2C[];
extern unsigned char tascript_2D[];
extern unsigned char tanim_2D[];
extern unsigned char tascript_2E[];
extern unsigned char tanim_2E[];
extern unsigned char tascript_2F[];
extern unsigned char tanim_2F[];
extern unsigned char tascript_30[];
extern unsigned char tanim_30[];
extern unsigned char tascript_40[];
extern unsigned char tanim_40[];
extern unsigned char tascript_41[];
extern unsigned char tanim_41[];
extern unsigned char tascript_42[];
extern unsigned char tanim_42[];
extern unsigned char tascript_43[];
extern unsigned char tanim_43[];
extern unsigned char tascript_44[];
extern unsigned char tanim_44[];
extern unsigned char tascript_45[];
extern unsigned char tanim_45[];
extern unsigned char tascript_46[];
extern unsigned char tanim_46[];
extern unsigned char tascript_47[];
extern unsigned char tanim_47[];
extern unsigned char tascript_48[];
extern unsigned char tanim_48[];
extern unsigned char tascript_49[];
extern unsigned char tanim_49[];
extern unsigned char tascript_4A[];
extern unsigned char tanim_4A[];
extern unsigned char tascript_4B[];
extern unsigned char tanim_4B[];
extern unsigned char tascript_4C[];
extern unsigned char tanim_4C[];
extern unsigned char tascript_4D[];
extern unsigned char tanim_4D[];
extern unsigned char tascript_57[];
extern unsigned char tanim_57[];
extern unsigned char tascript_58[];
extern unsigned char tanim_58[];
extern unsigned char tascript_4E[];
extern unsigned char tanim_4E[];
extern unsigned char tascript_4F[];
extern unsigned char tanim_4F[];
extern unsigned char tascript_50[];
extern unsigned char tanim_50[];
extern unsigned char tascript_51[];
extern unsigned char tanim_51[];
extern unsigned char tascript_52[];
extern unsigned char tanim_52[];
extern unsigned char tascript_53[];
extern unsigned char tanim_53[];
extern unsigned char tascript_54[];
extern unsigned char tanim_54[];
extern unsigned char tascript_55[];
extern unsigned char tanim_55[];
extern unsigned char tascript_56[];
extern unsigned char tanim_56[];
extern unsigned char tascript_59[];
extern unsigned char tanim_59[];
extern unsigned char tascript_5A[];
extern unsigned char tanim_5A[];
extern unsigned char tascript_5B[];
extern unsigned char tanim_5B[];
extern unsigned char tascript_5C[];
extern unsigned char tanim_5C[];
extern unsigned char tascript_5D[];
extern unsigned char tanim_5D[];
extern unsigned char tascript_5E[];
extern unsigned char tanim_5E[];
extern unsigned char tascript_5F[];
extern unsigned char tanim_5F[];
extern unsigned char tileanims[];
extern unsigned char wascript_01[];
extern unsigned char wanim_01[];
extern unsigned char wascript_02[];
extern unsigned char wanim_02[];
extern unsigned char wascript_03[];
extern unsigned char wanim_03[];
extern unsigned char wascript_04[];
extern unsigned char wanim_04[];
extern unsigned char wascript_05[];
extern unsigned char wanim_05[];
extern unsigned char wascript_06[];
extern unsigned char wanim_06[];
extern unsigned char wascript_07[];
extern unsigned char wanim_07[];
extern unsigned char wascript_08[];
extern unsigned char wanim_08[];
extern unsigned char wascript_09[];
extern unsigned char wanim_09[];
extern unsigned char wascript_0A[];
extern unsigned char wanim_0A[];
extern unsigned char wascript_0B[];
extern unsigned char wanim_0B[];
extern unsigned char wascript_0C[];
extern unsigned char wanim_0C[];
extern unsigned char wascript_0D[];
extern unsigned char wanim_0D[];
extern unsigned char wascript_0E[];
extern unsigned char wanim_0E[];
extern unsigned char wascript_0F[];
extern unsigned char wanim_0F[];
extern unsigned char wascript_10[];
extern unsigned char wanim_10[];
extern unsigned char wascript_11[];
extern unsigned char wanim_11[];
extern unsigned char wascript_12[];
extern unsigned char wanim_12[];
extern unsigned char wascript_13[];
extern unsigned char wanim_13[];
extern unsigned char wascript_14[];
extern unsigned char wanim_14[];
extern unsigned char wascript_15[];
extern unsigned char wanim_15[];
extern unsigned char wascript_16[];
extern unsigned char wanim_16[];
extern unsigned char wascript_17[];
extern unsigned char wanim_17[];
extern unsigned char wascript_18[];
extern unsigned char wanim_18[];
extern unsigned char wallanims[];
extern unsigned char wallanims_spare[];
extern unsigned char tilexy[];
extern unsigned char wallxy[];
extern unsigned char wasel_01[];
extern unsigned char wasel_02[];
extern unsigned char wasel_08[];
extern unsigned char wasel_09[];
extern unsigned char wasel_27[];
extern unsigned char wasel_28[];
extern unsigned char wasel_34[];
extern unsigned char wasel_35[];
extern unsigned char tilemove[];
extern unsigned char tilemove_l[];
extern unsigned char tilemove_r[];
extern unsigned char ceilpath[];
extern unsigned char tile0a_next_move[];
extern unsigned char frames[];
extern unsigned char tasel_01[];
extern unsigned char tasel_02[];
extern unsigned char tasel_jump[];
extern unsigned char tasel_bounce[];
extern unsigned char tileframe0[];
extern unsigned char animframes[];
extern unsigned char wallframe0[];
extern unsigned char wallframes[];
extern unsigned char wallpath_01[];
extern unsigned char wallpath_02[];
extern unsigned char wallpath_08[];
extern unsigned char wallpath_09[];
extern unsigned char wallpath_25[];
extern unsigned char wallpath_26[];
extern unsigned char wallpath_1a2[];
extern unsigned char wallpath_1b2[];
extern unsigned char wallpath_1a1[];
extern unsigned char wallpath_1b1[];
extern unsigned char tasel_enter[];
extern unsigned char pathsteps[];
extern unsigned char tanim_slot0[];
extern unsigned char tanim_slot1[];
extern unsigned char tanim_slot2[];
extern unsigned char tanim_slot_end[];
extern unsigned char tanim_slots[];
extern unsigned char wanim_slot0[];
extern unsigned char wanim_slot1[];
extern unsigned char wanim_slot2[];
extern unsigned char wanim_slot3[];
extern unsigned char wanim_slot_end[];
extern unsigned char wanim_slots[];
extern unsigned char joy0_def[];
extern unsigned char disk_err_installed[];
extern unsigned char cur_disk_letter[];
extern unsigned char video_mode[];
extern unsigned char rnd_value[];
extern unsigned char rnd_mix_b[];
extern unsigned char rnd_mix_c[];
extern unsigned char sound_dev[];
extern unsigned char f_never_read90[];
extern unsigned char k_never_read90[];
extern unsigned char s_never_read90[];
extern unsigned char c_unread0[];
extern unsigned char k_unread0[];
extern unsigned char r_unread0[];
extern unsigned char f_unread_0[];
extern unsigned char f_unread_1[];
extern unsigned char f_unread_3[];
extern unsigned char f_unread_2[];
extern unsigned char not_read_0[];
extern unsigned char curlvl10[];
extern unsigned char c_not_read[];
extern unsigned char f_not_read[];
extern unsigned char boardsr0[];
extern unsigned char k_not_read[];
extern unsigned char n_not_read[];
extern unsigned char v_not_read[];
extern unsigned char v_never_read_90[];
extern unsigned char f_set_once[];
extern unsigned char f_wr_only[];
extern unsigned char k_wr_only[];
extern unsigned char s_wr_only[];
extern unsigned char cmdarg60[];
extern unsigned char decbuf60[];
extern unsigned char c_wr_only_0[];
extern unsigned char spare1[];
extern unsigned char bumtab80[];
extern unsigned char no_reader_0[];
extern unsigned char c_unread_a0[];
extern unsigned char k_pad_z0[];
extern unsigned char not_read_b0[];
extern unsigned char s_pad_z0[];
extern unsigned char far_arrow_spr_buf[];
extern unsigned char blitbuf0[];
extern unsigned char not_read_m0[];
extern unsigned char g_spare_y0[];
extern unsigned char n_wr_only0[];
extern unsigned char v_wr_only0[];
extern unsigned char pals[];
extern unsigned char g_filler_v0[];
extern unsigned char ptr_tiles[];
extern unsigned char set_once_50[];
extern unsigned char g_filler_x0[];
extern unsigned char all_paltab[];
extern unsigned char the_stage[];
extern unsigned char set_once_80[];
extern unsigned char spare_p0[];
extern unsigned char set_once_81[];
extern unsigned char limit[];
extern unsigned char unused00[];
extern unsigned char not_read_y0[];
extern unsigned char g_filler_z0[];
extern unsigned char blitdesc[];
extern unsigned char unused10[];
extern unsigned char g_blt_a_desc[];
extern unsigned char g_blt_b_desc[];
extern unsigned char s_unread_z0[];
extern unsigned char never_read60[];
extern unsigned char g_padding_w0[];
extern unsigned char stateav0[];
extern unsigned char levdone[];
extern unsigned char cur_bum[];
extern unsigned char a_pad90[];
extern unsigned char fntmem[];
extern unsigned char bumbufv0[];
extern unsigned char b_unread_byte_w0[];
extern unsigned char unused1[];
extern unsigned char never_read_0[];
extern unsigned char col_r[];
extern unsigned char col_g[];
extern unsigned char col_b[];
extern unsigned char unusedea[];
extern unsigned char cur_life_ball[];
extern unsigned char c_pad0[];
extern unsigned char map_xpos_cur[];
extern unsigned char map_ypos_cur[];
extern unsigned char cur_mon_odds0[];
extern unsigned char m_tile[];
extern unsigned char enter_tile0[];
extern unsigned char enter_cur[];
extern unsigned char g_tileu[];
extern unsigned char pad40[];
extern unsigned char iobuf[];
extern unsigned char cur_path_step_ch[];
extern unsigned char fill41[];
extern unsigned char g_path[];
extern unsigned char pad_30[];
extern unsigned char b_glyph[];
extern unsigned char mon_spr[];
extern unsigned char my_blk_hud_sprs[];
extern unsigned char world_id[];
extern unsigned char mon_roll[];
extern unsigned char cur_drop_anim_no[];
extern unsigned char cur_speed_opt_no[];
extern unsigned char kept_choice_cur[];
extern unsigned char cur_open_wait_no[];
extern unsigned char cur_cell_item_no[];
extern unsigned char g_above[];
extern unsigned char mon_xpos[];
extern unsigned char mon_ypos[];
extern unsigned char cur_glyph_imgs_id[];
extern unsigned char cur_glyph_imgs2_at[];
extern unsigned char h_pad_r0[];
extern unsigned char cur_land_rest_cnt[];
extern unsigned char phase[];
extern unsigned char cmd[];
extern unsigned char pad1[];
extern unsigned char s_map_table[];
extern unsigned char spr_now[];
extern unsigned char s_cnt_down[];
extern unsigned char steps_val[];
extern unsigned char b_speed1_img[];
extern unsigned char choiceno[];
extern unsigned char s_slow_bits[];
extern unsigned char s_exit_cnt0[];
extern unsigned char the_wall[];
extern unsigned char done_path_no[];
extern unsigned char g_filler_x1[];
extern unsigned char b_mark_pos_tab[];
extern unsigned char the_col_bg[];
extern unsigned char the_row_bg[];
extern unsigned char g_row_of_ball[];
extern unsigned char s_anim_timer0[];
extern unsigned char column_of_ball[];
extern unsigned char w_padding_z0[];
extern unsigned char monster_spr_idx[];
extern unsigned char g_monpath_cur[];
extern unsigned char b_mon_step_cnt[];
extern unsigned char b_enemy_col_no[];
extern unsigned char b_enemy_row_no[];
extern unsigned char b_wall_slot_no[];
extern unsigned char b_never_used_f0[];
extern unsigned char the_slot0[];
extern unsigned char balldead[];
extern unsigned char cell_ix[];
extern unsigned char g_tanim_cell_ix[];
extern unsigned char b_wanim_square[];
extern unsigned char monster_cell_ix[];
extern unsigned char exitsquare[];
extern unsigned char g_never_used_j0[];
extern unsigned char recptr[];
extern unsigned char slot_next0[];
extern unsigned char slot_next1[];
extern unsigned char s_bg_col_kept0[];
extern unsigned char s_row_of_kept0[];
extern unsigned char the_io_ptr[];
extern unsigned char the_cut_blk[];
extern unsigned char the_x_ball0[];
extern unsigned char txt_sprite[];
extern unsigned char tmp_blk[];
extern unsigned char the_bar_blk[];
extern unsigned char the_y_ball0[];
extern unsigned char last_sel[];
extern unsigned char the_on_tile[];
extern unsigned char the_on_wall[];
extern unsigned char m_tile_img_cur[];
extern unsigned char gameend[];
extern unsigned char s_prev_col_cur[];
extern unsigned char the_bx_cur[];
extern unsigned char the_by_cur[];
extern unsigned char the_bg_mon0[];
extern unsigned char screen_save_pos[];
extern unsigned char was_row[];
extern unsigned char g_palette_of_pic[];
extern unsigned char g_col_of_cell_ix[];
extern unsigned char wb[];
extern unsigned char the_mon_spr[];
extern unsigned char cell_row[];
extern unsigned char cur_ball_w[];
extern unsigned char the_wall_open[];
extern unsigned char map_spot[];
extern unsigned char bflip[];
extern unsigned char tile_cut_b[];
extern unsigned char mflip[];
extern unsigned char g_finished_board[];
extern unsigned char p_pad90[];
extern unsigned char rest_h_id[];
extern unsigned char rest_w_id[];
extern unsigned char s_ball_save_col_at[];
extern unsigned char s_ball_save_row_at[];
extern unsigned char the_cut_img_at[];
extern unsigned char the_img_cut_at[];
extern unsigned char the_cut_part[];
extern unsigned char g_mon_script_ptr[];
extern unsigned char b_tanim_step_cur[];
extern unsigned char wanim_sp[];
extern unsigned char game_sheet[];
extern unsigned char save_col0[];
extern unsigned char cur_y_cnt[];
extern unsigned char dying_cnt[];
extern unsigned char num_items[];
extern unsigned char hud_icons[];
extern unsigned char s_game_score_cur[];
extern unsigned char level_now[];
extern unsigned char the_aframe_no[];
extern unsigned char h_fill80[];
extern unsigned char sprite_of_mon[];
extern unsigned char shut_over_now[];
extern unsigned char shut_down_now[];
extern unsigned char shut_left_now[];
extern unsigned char h_fill90[];
extern unsigned char buf_board[];
extern unsigned char board_wall_color0[];
extern unsigned char jump_fx_val[];
extern unsigned char redraw_p2[];
extern unsigned char ball_out_b0[];
extern unsigned char monster_caught_flag[];
extern unsigned char p_fill90[];
extern unsigned char ball_path[];
extern unsigned char b_mon_steps_left0[];
extern unsigned char exit_open_cur[];
extern unsigned char right_shut[];
extern unsigned char h_filler_50[];
extern unsigned char file_tab[];
extern unsigned char disk_swap_cb[];
extern unsigned char disk_id_buf[];

const struct dg_entry dg_map[] = {
    { 0x0090, 100, 0, levelfiles },
    { 0x00F4, 384, 0, tile_spr_xy },
    { 0x0274, 384, 0, cellxy },
    { 0x03F4, 384, 0, wall_spr_xy },
    { 0x0574, 4, 0, blt_work },
    { 0x0578, 32, 0, game_pal },
    { 0x063A, 16, 0, ega_map_title },
    { 0x064A, 16, 0, ega_map_menu },
    { 0x065A, 144, 0, ega_map_worlds },
    { 0x06EA, 36, 0, ega_map_world_tab },
    { 0x070E, 16, 0, ega_map_game },
    { 0x071E, 16, 0, ega_map_score },
    { 0x072E, 16, 0, ega_map_ending },
    { 0x073E, 32, 0, protect_pal },
    { 0x075E, 12, 0, menu_speed_imgs },
    { 0x076A, 96, 0, tilefx },
    { 0x07CA, 130, 0, ball_after_path },
    { 0x084C, 2, 0, ball_hit_l },
    { 0x084E, 2, 0, ball_hit_r },
    { 0x0850, 2, 0, ball_hit_t },
    { 0x0852, 2, 0, ball_hit_b },
    { 0x0854, 2, 0, mon_hit_l },
    { 0x0856, 2, 0, mon_hit_r },
    { 0x0858, 2, 0, mon_hit_t },
    { 0x085A, 2, 0, mon_hit_b },
    { 0x085C, 20, 0, mon_cell_by_path },
    { 0x0870, 22, 0, mon_after_path },
    { 0x0886, 50, 0, wall_open_queue },
    { 0x08B8, 4, 0, blt_savel3 },
    { 0x08BC, 4, 0, blt_rest71 },
    { 0x08C0, 4, 0, blt_rest70 },
    { 0x08C4, 4, 0, blt_restl3 },
    { 0x08C8, 4, 0, blt_wall_bg },
    { 0x08CC, 4, 0, blt_wall_mask },
    { 0x08D0, 4, 0, blt_save71 },
    { 0x08D4, 4, 0, blt_tile_bg },
    { 0x08D8, 4, 0, blt_tile_bg_tmp },
    { 0x08DC, 4, 0, blt_tile_mask },
    { 0x08E0, 4, 0, blt_save70 },
    { 0x08E4, 4, 0, blt_cell_bg },
    { 0x08E8, 4, 0, blt_restarea },
    { 0x08EC, 4, 0, blt_savearea },
    { 0x08F0, 56, 0, hiscores },
    { 0x0928, 190, 0, gamefiles },
    { 0x09E6, 154, 0, map_nodes_w1 },
    { 0x0A80, 60, 0, map_marks_w1 },
    { 0x0ABC, 154, 0, map_nodes_w2 },
    { 0x0B56, 60, 0, map_marks_w2 },
    { 0x0B92, 154, 0, map_nodes_w3 },
    { 0x0C2C, 60, 0, map_marks_w3 },
    { 0x0C68, 126, 0, map_nodes_w4 },
    { 0x0CE6, 48, 0, map_marks_w4 },
    { 0x0D16, 126, 0, map_nodes_w5 },
    { 0x0D94, 48, 0, map_marks_w5 },
    { 0x0DC4, 154, 0, map_nodes_w6 },
    { 0x0E5E, 60, 0, map_marks_w6 },
    { 0x0E9A, 126, 0, map_nodes_w7 },
    { 0x0F18, 48, 0, map_marks_w7 },
    { 0x0F48, 154, 0, map_nodes_w8 },
    { 0x0FE2, 60, 0, map_marks_w8 },
    { 0x101E, 126, 0, map_nodes_w9 },
    { 0x109C, 48, 0, map_marks_w9 },
    { 0x10CC, 36, 0, map_nodes_tab },
    { 0x10F0, 36, 0, map_marks_tab },
    { 0x1114, 134, 0, map_enter_path },
    { 0x119A, 1, 0, protect_state },
    { 0x119B, 1, 0, protect_state_pad },
    { 0x119C, 2, 0, title_wait_seed },
    { 0x135C, 32, 0, passwords },
    { 0x137C, 24, 0, bsteps_00 },
    { 0x1394, 60, 0, ball_reset_path },
    { 0x13D0, 2, 0, bpath_00 },
    { 0x13D2, 4, 0, bpath_00p },
    { 0x13D6, 54, 0, bsteps_01 },
    { 0x140C, 24, 0, unstick_l_path },
    { 0x1424, 2, 0, bpath_01 },
    { 0x1426, 4, 0, bpath_01p },
    { 0x142A, 54, 0, bsteps_02 },
    { 0x1460, 24, 0, unstick_r_path },
    { 0x1478, 2, 0, bpath_02 },
    { 0x147A, 4, 0, bpath_02p },
    { 0x147E, 48, 0, bsteps_03 },
    { 0x14AE, 2, 0, bpath_03 },
    { 0x14B0, 4, 0, bpath_03p },
    { 0x14B4, 48, 0, bsteps_04 },
    { 0x14E4, 2, 0, bpath_04 },
    { 0x14E6, 4, 0, bpath_04p },
    { 0x14EA, 66, 0, rest_sprites },
    { 0x152C, 60, 0, bsteps_06 },
    { 0x1568, 2, 0, bpath_06 },
    { 0x156A, 4, 0, bpath_06p },
    { 0x156E, 66, 0, bsteps_07 },
    { 0x15B0, 2, 0, bpath_07 },
    { 0x15B2, 4, 0, bpath_07p },
    { 0x15B6, 66, 0, bsteps_08 },
    { 0x15F8, 2, 0, bpath_08 },
    { 0x15FA, 4, 0, bpath_08p },
    { 0x15FE, 2, 0, bpath_09 },
    { 0x1600, 4, 0, bpath_09p },
    { 0x1604, 90, 0, bsteps_0A },
    { 0x165E, 2, 0, bpath_0A },
    { 0x1660, 4, 0, bpath_0Ap },
    { 0x1664, 74, 0, hang_sprites },
    { 0x16AE, 24, 0, bsteps_0C },
    { 0x16C6, 2, 0, bpath_0C },
    { 0x16C8, 4, 0, bpath_0Cp },
    { 0x16CC, 12, 0, bsteps_0D },
    { 0x16D8, 2, 0, bpath_0D },
    { 0x16DA, 4, 0, bpath_0Dp },
    { 0x16DE, 120, 0, bsteps_0E },
    { 0x1756, 2, 0, bpath_0E },
    { 0x1758, 4, 0, bpath_0Ep },
    { 0x175C, 54, 0, bsteps_0F },
    { 0x1792, 2, 0, bpath_0F },
    { 0x1794, 4, 0, bpath_0Fp },
    { 0x1798, 102, 0, bsteps_10 },
    { 0x17FE, 2, 0, bpath_10 },
    { 0x1800, 4, 0, bpath_10p },
    { 0x1804, 72, 0, bsteps_11 },
    { 0x184C, 2, 0, bpath_11 },
    { 0x184E, 4, 0, bpath_11p },
    { 0x1852, 66, 0, bsteps_12 },
    { 0x1894, 2, 0, bpath_12 },
    { 0x1896, 4, 0, bpath_12p },
    { 0x189A, 66, 0, bsteps_13 },
    { 0x18DC, 2, 0, bpath_13 },
    { 0x18DE, 4, 0, bpath_13p },
    { 0x18E2, 72, 0, bsteps_14 },
    { 0x192A, 2, 0, bpath_14 },
    { 0x192C, 4, 0, bpath_14p },
    { 0x1930, 72, 0, bsteps_15 },
    { 0x1978, 2, 0, bpath_15 },
    { 0x197A, 4, 0, bpath_15p },
    { 0x197E, 96, 0, bsteps_16 },
    { 0x19DE, 2, 0, bpath_16 },
    { 0x19E0, 4, 0, bpath_16p },
    { 0x19E4, 96, 0, bsteps_17 },
    { 0x1A44, 2, 0, bpath_17 },
    { 0x1A46, 4, 0, bpath_17p },
    { 0x1A4A, 96, 0, bsteps_18 },
    { 0x1AAA, 2, 0, bpath_18 },
    { 0x1AAC, 4, 0, bpath_18p },
    { 0x1AB0, 96, 0, bsteps_19 },
    { 0x1B10, 2, 0, bpath_19 },
    { 0x1B12, 4, 0, bpath_19p },
    { 0x1B16, 78, 0, bsteps_1A },
    { 0x1B64, 2, 0, bpath_1A },
    { 0x1B66, 4, 0, bpath_1Ap },
    { 0x1B6A, 2, 0, bpath_1B },
    { 0x1B6C, 4, 0, bpath_1Bp },
    { 0x1B70, 44, 0, lift_idle_sprites },
    { 0x1B9C, 48, 0, bsteps_1D },
    { 0x1BCC, 2, 0, bpath_1D },
    { 0x1BCE, 4, 0, bpath_1Dp },
    { 0x1BD2, 48, 0, bsteps_1E },
    { 0x1C02, 2, 0, bpath_1E },
    { 0x1C04, 4, 0, bpath_1Ep },
    { 0x1C08, 60, 0, bsteps_1F },
    { 0x1C44, 2, 0, bpath_1F },
    { 0x1C46, 4, 0, bpath_1Fp },
    { 0x1C4A, 2, 0, bpath_20 },
    { 0x1C4C, 4, 0, bpath_20p },
    { 0x1C50, 72, 0, bsteps_21 },
    { 0x1C98, 2, 0, bpath_21 },
    { 0x1C9A, 4, 0, bpath_21p },
    { 0x1C9E, 2, 0, bpath_22 },
    { 0x1CA0, 4, 0, bpath_22p },
    { 0x1CA4, 22, 0, stuck_r_sprites },
    { 0x1CBA, 22, 0, stuck_l_sprites },
    { 0x1CD0, 30, 0, bsteps_25 },
    { 0x1CEE, 2, 0, bpath_25 },
    { 0x1CF0, 4, 0, bpath_25p },
    { 0x1CF4, 2, 0, bpath_26 },
    { 0x1CF6, 4, 0, bpath_26p },
    { 0x1CFA, 60, 0, bsteps_27 },
    { 0x1D36, 2, 0, bpath_27 },
    { 0x1D38, 4, 0, bpath_27p },
    { 0x1D3C, 2, 0, bpath_28 },
    { 0x1D3E, 4, 0, bpath_28p },
    { 0x1D42, 78, 0, bsteps_29 },
    { 0x1D90, 2, 0, bpath_29 },
    { 0x1D92, 4, 0, bpath_29p },
    { 0x1D96, 2, 0, bpath_2A },
    { 0x1D98, 4, 0, bpath_2Ap },
    { 0x1D9C, 60, 0, bsteps_2B },
    { 0x1DD8, 2, 0, bpath_2B },
    { 0x1DDA, 4, 0, bpath_2Bp },
    { 0x1DDE, 114, 0, bsteps_2C },
    { 0x1E50, 2, 0, bpath_2C },
    { 0x1E52, 4, 0, bpath_2Cp },
    { 0x1E56, 156, 0, bsteps_2E },
    { 0x1EF2, 2, 0, bpath_2E },
    { 0x1EF4, 4, 0, bpath_2Ep },
    { 0x1EF8, 36, 0, bsteps_2F },
    { 0x1F1C, 2, 0, bpath_2F },
    { 0x1F1E, 4, 0, bpath_2Fp },
    { 0x1F22, 60, 0, bsteps_32 },
    { 0x1F5E, 2, 0, bpath_32 },
    { 0x1F60, 4, 0, bpath_32p },
    { 0x1F64, 2, 0, bpath_33 },
    { 0x1F66, 4, 0, bpath_33p },
    { 0x1F6A, 90, 0, bsteps_34 },
    { 0x1FC4, 2, 0, bpath_34 },
    { 0x1FC6, 4, 0, bpath_34p },
    { 0x1FCA, 2, 0, bpath_35 },
    { 0x1FCC, 4, 0, bpath_35p },
    { 0x1FD0, 102, 0, bsteps_36 },
    { 0x2036, 2, 0, bpath_36 },
    { 0x2038, 4, 0, bpath_36p },
    { 0x203C, 2, 0, bpath_37 },
    { 0x203E, 4, 0, bpath_37p },
    { 0x2042, 66, 0, bsteps_38 },
    { 0x2084, 2, 0, bpath_38 },
    { 0x2086, 4, 0, bpath_38p },
    { 0x208A, 2, 0, bpath_39 },
    { 0x208C, 4, 0, bpath_39p },
    { 0x2090, 78, 0, bsteps_3A },
    { 0x20DE, 2, 0, bpath_3A },
    { 0x20E0, 4, 0, bpath_3Ap },
    { 0x20E4, 2, 0, bpath_3B },
    { 0x20E6, 4, 0, bpath_3Bp },
    { 0x20EA, 84, 0, bsteps_3C },
    { 0x213E, 2, 0, bpath_3C },
    { 0x2140, 4, 0, bpath_3Cp },
    { 0x2144, 84, 0, bsteps_3D },
    { 0x2198, 2, 0, bpath_3D },
    { 0x219A, 4, 0, bpath_3Dp },
    { 0x219E, 84, 0, bsteps_3E },
    { 0x21F2, 2, 0, bpath_3E },
    { 0x21F4, 4, 0, bpath_3Ep },
    { 0x21F8, 84, 0, bsteps_3F },
    { 0x224C, 2, 0, bpath_3F },
    { 0x224E, 4, 0, bpath_3Fp },
    { 0x2252, 20, 0, ballpaths },
    { 0x2266, 4, 0, ballpaths_05 },
    { 0x226A, 20, 0, ballpaths_06 },
    { 0x227E, 4, 0, ballpaths_0B },
    { 0x2282, 64, 0, ballpaths_0C },
    { 0x22C2, 4, 0, ballpaths_1C },
    { 0x22C6, 24, 0, ballpaths_1D },
    { 0x22DE, 8, 0, ballpaths_23 },
    { 0x22E6, 108, 0, ballpaths_25 },
    { 0x2352, 48, 0, msteps_01 },
    { 0x2382, 2, 0, mpath_01 },
    { 0x2384, 4, 0, mpath_01p },
    { 0x2388, 48, 0, msteps_02 },
    { 0x23B8, 2, 0, mpath_02 },
    { 0x23BA, 4, 0, mpath_02p },
    { 0x23BE, 60, 0, msteps_03 },
    { 0x23FA, 2, 0, mpath_03 },
    { 0x23FC, 4, 0, mpath_03p },
    { 0x2400, 2, 0, mpath_04 },
    { 0x2402, 4, 0, mpath_04p },
    { 0x2406, 54, 0, msteps_05 },
    { 0x243C, 2, 0, mpath_05 },
    { 0x243E, 4, 0, mpath_05p },
    { 0x2442, 54, 0, msteps_06 },
    { 0x2478, 2, 0, mpath_06 },
    { 0x247A, 4, 0, mpath_06p },
    { 0x247E, 60, 0, msteps_07 },
    { 0x24BA, 2, 0, mpath_07 },
    { 0x24BC, 4, 0, mpath_07p },
    { 0x24C0, 2, 0, mpath_08 },
    { 0x24C2, 4, 0, mpath_08p },
    { 0x24C6, 84, 0, msteps_09 },
    { 0x251A, 2, 0, mpath_09 },
    { 0x251C, 4, 0, mpath_09p },
    { 0x2520, 40, 0, monpaths },
    { 0x2548, 34, 0, monsprbase },
    { 0x25AE, 48, 0, bouncesnd_midi },
    { 0x25DE, 48, 0, bouncesnd_spk },
    { 0x260E, 48, 0, hopsnd_midi },
    { 0x263E, 48, 0, hopsnd_spk },
    { 0x266E, 48, 0, upsnd_midi },
    { 0x269E, 48, 0, upsnd_spk },
    { 0x26CE, 48, 0, abovesnd_midi },
    { 0x26FE, 48, 0, abovesnd_spk },
    { 0x272E, 32, 0, wanimsnd_midi },
    { 0x274E, 32, 0, wanimsnd_spk },
    { 0x276E, 32, 0, wallsnd_midi },
    { 0x278E, 32, 0, wallsnd_spk },
    { 0x27AE, 98, 0, drums },
    { 0x2810, 1, 0, item_collect_flag },
    { 0x2811, 9, 0, tascript_01 },
    { 0x281A, 6, 0, tanim_01 },
    { 0x2820, 8, 0, tascript_02 },
    { 0x2828, 6, 0, tanim_02 },
    { 0x282E, 14, 0, tascript_03 },
    { 0x283C, 6, 0, tanim_03 },
    { 0x2842, 6, 0, tascript_04 },
    { 0x2848, 6, 0, tanim_04 },
    { 0x284E, 8, 0, tascript_05 },
    { 0x2856, 6, 0, tanim_05 },
    { 0x285C, 8, 0, tascript_06 },
    { 0x2864, 6, 0, tanim_06 },
    { 0x286A, 14, 0, tascript_07 },
    { 0x2878, 6, 0, tanim_07 },
    { 0x287E, 16, 0, tascript_08 },
    { 0x288E, 6, 0, tanim_08 },
    { 0x2894, 16, 0, tascript_09 },
    { 0x28A4, 6, 0, tanim_09 },
    { 0x28AA, 18, 0, tascript_0A },
    { 0x28BC, 6, 0, tanim_0A },
    { 0x28C2, 16, 0, tascript_0B },
    { 0x28D2, 6, 0, tanim_0B },
    { 0x28D8, 16, 0, tascript_0C },
    { 0x28E8, 6, 0, tanim_0C },
    { 0x28EE, 18, 0, tascript_0D },
    { 0x2900, 6, 0, tanim_0D },
    { 0x2906, 20, 0, tascript_0E },
    { 0x291A, 6, 0, tanim_0E },
    { 0x2920, 20, 0, tascript_0F },
    { 0x2934, 6, 0, tanim_0F },
    { 0x293A, 24, 0, tascript_10 },
    { 0x2952, 6, 0, tanim_10 },
    { 0x2958, 10, 0, tascript_11 },
    { 0x2962, 6, 0, tanim_11 },
    { 0x2968, 10, 0, tascript_12 },
    { 0x2972, 6, 0, tanim_12 },
    { 0x2978, 16, 0, tascript_13 },
    { 0x2988, 6, 0, tanim_13 },
    { 0x298E, 6, 0, tascript_31 },
    { 0x2994, 6, 0, tanim_31 },
    { 0x299A, 6, 0, tascript_32 },
    { 0x29A0, 6, 0, tanim_32 },
    { 0x29A6, 8, 0, tascript_14 },
    { 0x29AE, 6, 0, tanim_14 },
    { 0x29B4, 8, 0, tascript_15 },
    { 0x29BC, 6, 0, tanim_15 },
    { 0x29C2, 14, 0, tascript_16 },
    { 0x29D0, 6, 0, tanim_16 },
    { 0x29D6, 14, 0, tascript_17 },
    { 0x29E4, 6, 0, tanim_17 },
    { 0x29EA, 12, 0, tascript_18 },
    { 0x29F6, 6, 0, tanim_18 },
    { 0x29FC, 12, 0, tascript_19 },
    { 0x2A08, 6, 0, tanim_19 },
    { 0x2A0E, 4, 0, tascript_1A },
    { 0x2A12, 6, 0, tanim_1A },
    { 0x2A18, 4, 0, tascript_1B },
    { 0x2A1C, 6, 0, tanim_1B },
    { 0x2A22, 14, 0, tascript_1C },
    { 0x2A30, 6, 0, tanim_1C },
    { 0x2A36, 12, 0, tascript_1D },
    { 0x2A42, 6, 0, tanim_1D },
    { 0x2A48, 10, 0, tascript_3F },
    { 0x2A52, 6, 0, tanim_3F },
    { 0x2A58, 14, 0, tascript_1E },
    { 0x2A66, 6, 0, tanim_1E },
    { 0x2A6C, 14, 0, tascript_1F },
    { 0x2A7A, 6, 0, tanim_1F },
    { 0x2A80, 18, 0, tascript_20 },
    { 0x2A92, 6, 0, tanim_20 },
    { 0x2A98, 10, 0, tascript_21 },
    { 0x2AA2, 6, 0, tanim_21 },
    { 0x2AA8, 8, 0, tascript_23 },
    { 0x2AB0, 6, 0, tanim_23 },
    { 0x2AB6, 22, 0, tascript_24 },
    { 0x2ACC, 6, 0, tanim_24 },
    { 0x2AD2, 12, 0, tascript_22 },
    { 0x2ADE, 6, 0, tanim_22 },
    { 0x2AE4, 12, 0, tascript_35 },
    { 0x2AF0, 6, 0, tanim_35 },
    { 0x2AF6, 12, 0, tascript_36 },
    { 0x2B02, 6, 0, tanim_36 },
    { 0x2B08, 10, 0, tascript_25 },
    { 0x2B12, 6, 0, tanim_25 },
    { 0x2B18, 10, 0, tascript_26 },
    { 0x2B22, 6, 0, tanim_26 },
    { 0x2B28, 18, 0, tascript_27 },
    { 0x2B3A, 6, 0, tanim_27 },
    { 0x2B40, 14, 0, tascript_33 },
    { 0x2B4E, 6, 0, tanim_33 },
    { 0x2B54, 8, 0, tascript_37 },
    { 0x2B5C, 6, 0, tanim_37 },
    { 0x2B62, 8, 0, tascript_38 },
    { 0x2B6A, 6, 0, tanim_38 },
    { 0x2B70, 14, 0, tascript_39 },
    { 0x2B7E, 6, 0, tanim_39 },
    { 0x2B84, 6, 0, tascript_3A },
    { 0x2B8A, 6, 0, tanim_3A },
    { 0x2B90, 14, 0, tascript_34 },
    { 0x2B9E, 6, 0, tanim_34 },
    { 0x2BA4, 8, 0, tascript_3B },
    { 0x2BAC, 6, 0, tanim_3B },
    { 0x2BB2, 8, 0, tascript_3C },
    { 0x2BBA, 6, 0, tanim_3C },
    { 0x2BC0, 14, 0, tascript_3D },
    { 0x2BCE, 6, 0, tanim_3D },
    { 0x2BD4, 6, 0, tascript_3E },
    { 0x2BDA, 6, 0, tanim_3E },
    { 0x2BE0, 10, 0, tascript_28 },
    { 0x2BEA, 6, 0, tanim_28 },
    { 0x2BF0, 10, 0, tascript_29 },
    { 0x2BFA, 6, 0, tanim_29 },
    { 0x2C00, 18, 0, tascript_2A },
    { 0x2C12, 6, 0, tanim_2A },
    { 0x2C18, 12, 0, tascript_2B },
    { 0x2C24, 6, 0, tanim_2B },
    { 0x2C2A, 16, 0, tascript_2C },
    { 0x2C3A, 6, 0, tanim_2C },
    { 0x2C40, 20, 0, tascript_2D },
    { 0x2C54, 6, 0, tanim_2D },
    { 0x2C5A, 20, 0, tascript_2E },
    { 0x2C6E, 6, 0, tanim_2E },
    { 0x2C74, 4, 0, tascript_2F },
    { 0x2C78, 6, 0, tanim_2F },
    { 0x2C7E, 4, 0, tascript_30 },
    { 0x2C82, 6, 0, tanim_30 },
    { 0x2C88, 12, 0, tascript_40 },
    { 0x2C94, 6, 0, tanim_40 },
    { 0x2C9A, 12, 0, tascript_41 },
    { 0x2CA6, 6, 0, tanim_41 },
    { 0x2CAC, 12, 0, tascript_42 },
    { 0x2CB8, 6, 0, tanim_42 },
    { 0x2CBE, 12, 0, tascript_43 },
    { 0x2CCA, 6, 0, tanim_43 },
    { 0x2CD0, 12, 0, tascript_44 },
    { 0x2CDC, 6, 0, tanim_44 },
    { 0x2CE2, 12, 0, tascript_45 },
    { 0x2CEE, 6, 0, tanim_45 },
    { 0x2CF4, 12, 0, tascript_46 },
    { 0x2D00, 6, 0, tanim_46 },
    { 0x2D06, 12, 0, tascript_47 },
    { 0x2D12, 6, 0, tanim_47 },
    { 0x2D18, 12, 0, tascript_48 },
    { 0x2D24, 6, 0, tanim_48 },
    { 0x2D2A, 12, 0, tascript_49 },
    { 0x2D36, 6, 0, tanim_49 },
    { 0x2D3C, 16, 0, tascript_4A },
    { 0x2D4C, 6, 0, tanim_4A },
    { 0x2D52, 20, 0, tascript_4B },
    { 0x2D66, 6, 0, tanim_4B },
    { 0x2D6C, 18, 0, tascript_4C },
    { 0x2D7E, 6, 0, tanim_4C },
    { 0x2D84, 12, 0, tascript_4D },
    { 0x2D90, 6, 0, tanim_4D },
    { 0x2D96, 14, 0, tascript_57 },
    { 0x2DA4, 6, 0, tanim_57 },
    { 0x2DAA, 14, 0, tascript_58 },
    { 0x2DB8, 6, 0, tanim_58 },
    { 0x2DBE, 12, 0, tascript_4E },
    { 0x2DCA, 6, 0, tanim_4E },
    { 0x2DD0, 12, 0, tascript_4F },
    { 0x2DDC, 6, 0, tanim_4F },
    { 0x2DE2, 12, 0, tascript_50 },
    { 0x2DEE, 6, 0, tanim_50 },
    { 0x2DF4, 16, 0, tascript_51 },
    { 0x2E04, 6, 0, tanim_51 },
    { 0x2E0A, 12, 0, tascript_52 },
    { 0x2E16, 6, 0, tanim_52 },
    { 0x2E1C, 12, 0, tascript_53 },
    { 0x2E28, 6, 0, tanim_53 },
    { 0x2E2E, 12, 0, tascript_54 },
    { 0x2E3A, 6, 0, tanim_54 },
    { 0x2E40, 16, 0, tascript_55 },
    { 0x2E50, 6, 0, tanim_55 },
    { 0x2E56, 16, 0, tascript_56 },
    { 0x2E66, 6, 0, tanim_56 },
    { 0x2E6C, 24, 0, tascript_59 },
    { 0x2E84, 6, 0, tanim_59 },
    { 0x2E8A, 6, 0, tascript_5A },
    { 0x2E90, 6, 0, tanim_5A },
    { 0x2E96, 4, 0, tascript_5B },
    { 0x2E9A, 6, 0, tanim_5B },
    { 0x2EA0, 8, 0, tascript_5C },
    { 0x2EA8, 6, 0, tanim_5C },
    { 0x2EAE, 8, 0, tascript_5D },
    { 0x2EB6, 6, 0, tanim_5D },
    { 0x2EBC, 14, 0, tascript_5E },
    { 0x2ECA, 6, 0, tanim_5E },
    { 0x2ED0, 8, 0, tascript_5F },
    { 0x2ED8, 6, 0, tanim_5F },
    { 0x2EDE, 388, 0, tileanims },
    { 0x3062, 8, 0, wascript_01 },
    { 0x306A, 6, 0, wanim_01 },
    { 0x3070, 18, 0, wascript_02 },
    { 0x3082, 6, 0, wanim_02 },
    { 0x3088, 18, 0, wascript_03 },
    { 0x309A, 6, 0, wanim_03 },
    { 0x30A0, 18, 0, wascript_04 },
    { 0x30B2, 6, 0, wanim_04 },
    { 0x30B8, 14, 0, wascript_05 },
    { 0x30C6, 6, 0, wanim_05 },
    { 0x30CC, 14, 0, wascript_06 },
    { 0x30DA, 6, 0, wanim_06 },
    { 0x30E0, 18, 0, wascript_07 },
    { 0x30F2, 6, 0, wanim_07 },
    { 0x30F8, 8, 0, wascript_08 },
    { 0x3100, 6, 0, wanim_08 },
    { 0x3106, 8, 0, wascript_09 },
    { 0x310E, 6, 0, wanim_09 },
    { 0x3114, 18, 0, wascript_0A },
    { 0x3126, 6, 0, wanim_0A },
    { 0x312C, 14, 0, wascript_0B },
    { 0x313A, 6, 0, wanim_0B },
    { 0x3140, 14, 0, wascript_0C },
    { 0x314E, 6, 0, wanim_0C },
    { 0x3154, 14, 0, wascript_0D },
    { 0x3162, 6, 0, wanim_0D },
    { 0x3168, 14, 0, wascript_0E },
    { 0x3176, 6, 0, wanim_0E },
    { 0x317C, 14, 0, wascript_0F },
    { 0x318A, 6, 0, wanim_0F },
    { 0x3190, 8, 0, wascript_10 },
    { 0x3198, 6, 0, wanim_10 },
    { 0x319E, 16, 0, wascript_11 },
    { 0x31AE, 6, 0, wanim_11 },
    { 0x31B4, 16, 0, wascript_12 },
    { 0x31C4, 6, 0, wanim_12 },
    { 0x31CA, 16, 0, wascript_13 },
    { 0x31DA, 6, 0, wanim_13 },
    { 0x31E0, 14, 0, wascript_14 },
    { 0x31EE, 6, 0, wanim_14 },
    { 0x31F4, 14, 0, wascript_15 },
    { 0x3202, 6, 0, wanim_15 },
    { 0x3208, 30, 0, wascript_16 },
    { 0x3226, 6, 0, wanim_16 },
    { 0x322C, 16, 0, wascript_17 },
    { 0x323C, 6, 0, wanim_17 },
    { 0x3242, 14, 0, wascript_18 },
    { 0x3250, 6, 0, wanim_18 },
    { 0x3256, 100, 0, wallanims },
    { 0x32BA, 4, 0, wallanims_spare },
    { 0x32BE, 384, 0, tilexy },
    { 0x343E, 384, 0, wallxy },
    { 0x35BE, 32, 0, wasel_01 },
    { 0x35DE, 32, 0, wasel_02 },
    { 0x35FE, 32, 0, wasel_08 },
    { 0x361E, 32, 0, wasel_09 },
    { 0x363E, 32, 0, wasel_27 },
    { 0x365E, 32, 0, wasel_28 },
    { 0x367E, 32, 0, wasel_34 },
    { 0x369E, 32, 0, wasel_35 },
    { 0x36BE, 48, 0, tilemove },
    { 0x36EE, 48, 0, tilemove_l },
    { 0x371E, 48, 0, tilemove_r },
    { 0x374E, 48, 0, ceilpath },
    { 0x377E, 64, 0, tile0a_next_move },
    { 0x37BE, 1212, 0, frames },
    { 0x3C7A, 48, 0, tasel_01 },
    { 0x3CAA, 48, 0, tasel_02 },
    { 0x3CDA, 48, 0, tasel_jump },
    { 0x3D0A, 48, 0, tasel_bounce },
    { 0x3D3A, 48, 0, tileframe0 },
    { 0x3D6A, 796, 0, animframes },
    { 0x4086, 32, 0, wallframe0 },
    { 0x40A6, 432, 0, wallframes },
    { 0x4256, 32, 0, wallpath_01 },
    { 0x4276, 32, 0, wallpath_02 },
    { 0x4296, 32, 0, wallpath_08 },
    { 0x42B6, 32, 0, wallpath_09 },
    { 0x42D6, 32, 0, wallpath_25 },
    { 0x42F6, 32, 0, wallpath_26 },
    { 0x4316, 32, 0, wallpath_1a2 },
    { 0x4336, 32, 0, wallpath_1b2 },
    { 0x4356, 32, 0, wallpath_1a1 },
    { 0x4376, 32, 0, wallpath_1b1 },
    { 0x4396, 42, 0, tasel_enter },
    { 0x43C0, 2176, 0, pathsteps },
    { 0x4C40, 12, 0, tanim_slot0 },
    { 0x4C4C, 12, 0, tanim_slot1 },
    { 0x4C58, 12, 0, tanim_slot2 },
    { 0x4C64, 12, 0, tanim_slot_end },
    { 0x4C70, 16, 0, tanim_slots },
    { 0x4C80, 12, 0, wanim_slot0 },
    { 0x4C8C, 12, 0, wanim_slot1 },
    { 0x4C98, 12, 0, wanim_slot2 },
    { 0x4CA4, 12, 0, wanim_slot3 },
    { 0x4CB0, 12, 0, wanim_slot_end },
    { 0x4CBC, 20, 0, wanim_slots },
    { 0x4CD0, 22, 0, joy0_def },
    { 0x4CE6, 1, 0, disk_err_installed },
    { 0x4CE7, 1, 0, cur_disk_letter },
    { 0x541D, 2, 1, video_mode },
    { 0x5676, 2, 0, rnd_value },
    { 0x5678, 2, 0, rnd_mix_b },
    { 0x567A, 2, 0, rnd_mix_c },
    { 0x689C, 2, 1, sound_dev },
    { 0x6BBB, 1, 0, f_never_read90 },
    { 0x6BBC, 2, 0, k_never_read90 },
    { 0x6BBE, 2, 0, s_never_read90 },
    { 0x6BC0, 2, 0, c_unread0 },
    { 0x6BC2, 2, 0, k_unread0 },
    { 0x6BC4, 1, 0, r_unread0 },
    { 0x6BC5, 1, 0, f_unread_0 },
    { 0x6BC6, 1, 0, f_unread_1 },
    { 0x6BC7, 1, 0, f_unread_3 },
    { 0x6BC8, 1, 0, f_unread_2 },
    { 0x6BC9, 1, 0, not_read_0 },
    { 0x6BCA, 4, 0, curlvl10 },
    { 0x6BCE, 2, 0, c_not_read },
    { 0x6BD0, 2, 0, f_not_read },
    { 0x6BD2, 4, 0, boardsr0 },
    { 0x6BD6, 2, 0, k_not_read },
    { 0x6BD8, 2, 0, n_not_read },
    { 0x6BDA, 2, 0, v_not_read },
    { 0x6BDC, 2, 0, v_never_read_90 },
    { 0x6BDE, 1, 0, f_set_once },
    { 0x6BDF, 1, 0, f_wr_only },
    { 0x6BE0, 2, 0, k_wr_only },
    { 0x6BE2, 2, 0, s_wr_only },
    { 0x6BE4, 4, 0, cmdarg60 },
    { 0x6BE8, 4, 0, decbuf60 },
    { 0x6BEC, 1, 0, c_wr_only_0 },
    { 0x6BED, 5, 0, spare1 },
    { 0x6BF2, 4, 0, bumtab80 },
    { 0x6BF6, 1, 0, no_reader_0 },
    { 0x6BF8, 2, 0, c_unread_a0 },
    { 0x6BFA, 44, 0, k_pad_z0 },
    { 0x6C26, 1, 0, not_read_b0 },
    { 0x6C27, 5, 0, s_pad_z0 },
    { 0x6C2C, 4, 0, far_arrow_spr_buf },
    { 0x6C30, 4, 0, blitbuf0 },
    { 0x6C34, 1, 0, not_read_m0 },
    { 0x6C35, 9, 0, g_spare_y0 },
    { 0x6C3E, 2, 0, n_wr_only0 },
    { 0x6C40, 2, 0, v_wr_only0 },
    { 0x6C42, 99, 0, pals },
    { 0x6CA5, 769, 0, g_filler_v0 },
    { 0x6FA6, 4, 0, ptr_tiles },
    { 0x6FAA, 1, 0, set_once_50 },
    { 0x6FAB, 1, 0, g_filler_x0 },
    { 0x6FAC, 868, 0, all_paltab },
    { 0x7310, 2, 0, the_stage },
    { 0x7312, 1, 0, set_once_80 },
    { 0x7313, 1, 0, spare_p0 },
    { 0x7314, 1, 0, set_once_81 },
    { 0x7316, 2, 0, limit },
    { 0x7318, 3, 0, unused00 },
    { 0x731B, 1, 0, not_read_y0 },
    { 0x731C, 52, 0, g_filler_z0 },
    { 0x7350, 38, 0, blitdesc },
    { 0x7376, 340, 0, unused10 },
    { 0x74CA, 42, 0, g_blt_a_desc },
    { 0x74F4, 210, 0, g_blt_b_desc },
    { 0x75C6, 1, 0, s_unread_z0 },
    { 0x75C8, 2, 0, never_read60 },
    { 0x75CA, 4, 0, g_padding_w0 },
    { 0x75CE, 1, 0, stateav0 },
    { 0x75CF, 1, 0, levdone },
    { 0x75D0, 4, 0, cur_bum },
    { 0x75D4, 6, 0, a_pad90 },
    { 0x75DA, 4, 0, fntmem },
    { 0x75DE, 4, 0, bumbufv0 },
    { 0x75E2, 1, 0, b_unread_byte_w0 },
    { 0x75E3, 7, 0, unused1 },
    { 0x75EA, 1, 0, never_read_0 },
    { 0x75EB, 1, 0, col_r },
    { 0x75EC, 1, 0, col_g },
    { 0x75ED, 1, 0, col_b },
    { 0x75EE, 812, 0, unusedea },
    { 0x791A, 1, 0, cur_life_ball },
    { 0x791B, 1, 0, c_pad0 },
    { 0x791C, 2, 0, map_xpos_cur },
    { 0x791E, 2, 0, map_ypos_cur },
    { 0x7920, 1, 0, cur_mon_odds0 },
    { 0x7921, 1, 0, m_tile },
    { 0x7922, 1, 0, enter_tile0 },
    { 0x7923, 1, 0, enter_cur },
    { 0x7924, 1, 0, g_tileu },
    { 0x7925, 1, 0, pad40 },
    { 0x7926, 4, 0, iobuf },
    { 0x792A, 1, 0, cur_path_step_ch },
    { 0x792B, 1, 0, fill41 },
    { 0x792C, 1, 0, g_path },
    { 0x792D, 1, 0, pad_30 },
    { 0x792E, 44, 0, b_glyph },
    { 0x795A, 44, 0, mon_spr },
    { 0x7986, 44, 0, my_blk_hud_sprs },
    { 0x79B2, 1, 0, world_id },
    { 0x79B3, 1, 0, mon_roll },
    { 0x79B4, 1, 0, cur_drop_anim_no },
    { 0x79B5, 1, 0, cur_speed_opt_no },
    { 0x79B6, 1, 0, kept_choice_cur },
    { 0x79B7, 1, 0, cur_open_wait_no },
    { 0x79B8, 1, 0, cur_cell_item_no },
    { 0x79B9, 1, 0, g_above },
    { 0x79BA, 2, 0, mon_xpos },
    { 0x79BC, 2, 0, mon_ypos },
    { 0x79BE, 1152, 0, cur_glyph_imgs_id },
    { 0x7E3E, 1024, 0, cur_glyph_imgs2_at },
    { 0x823E, 4, 0, h_pad_r0 },
    { 0x8242, 1, 0, cur_land_rest_cnt },
    { 0x8243, 1, 0, phase },
    { 0x8244, 1, 0, cmd },
    { 0x8245, 1, 0, pad1 },
    { 0x8246, 4, 0, s_map_table },
    { 0x824A, 2, 0, spr_now },
    { 0x824C, 1, 0, s_cnt_down },
    { 0x824D, 1, 0, steps_val },
    { 0x824E, 768, 0, b_speed1_img },
    { 0x854E, 1, 0, choiceno },
    { 0x854F, 1, 0, s_slow_bits },
    { 0x8550, 1, 0, s_exit_cnt0 },
    { 0x8551, 1, 0, the_wall },
    { 0x8552, 1, 0, done_path_no },
    { 0x8553, 1, 0, g_filler_x1 },
    { 0x8554, 4, 0, b_mark_pos_tab },
    { 0x8558, 2, 0, the_col_bg },
    { 0x855A, 2, 0, the_row_bg },
    { 0x855C, 1, 0, g_row_of_ball },
    { 0x855D, 1, 0, s_anim_timer0 },
    { 0x855E, 1, 0, column_of_ball },
    { 0x855F, 1, 0, w_padding_z0 },
    { 0x8560, 2, 0, monster_spr_idx },
    { 0x8562, 1, 0, g_monpath_cur },
    { 0x8563, 1, 0, b_mon_step_cnt },
    { 0x8564, 1, 0, b_enemy_col_no },
    { 0x8565, 1, 0, b_enemy_row_no },
    { 0x8566, 1, 0, b_wall_slot_no },
    { 0x8567, 5, 0, b_never_used_f0 },
    { 0x856C, 1, 0, the_slot0 },
    { 0x856D, 1, 0, balldead },
    { 0x856E, 1, 0, cell_ix },
    { 0x856F, 1, 0, g_tanim_cell_ix },
    { 0x8570, 1, 0, b_wanim_square },
    { 0x8571, 1, 0, monster_cell_ix },
    { 0x8572, 1, 0, exitsquare },
    { 0x8573, 1, 0, g_never_used_j0 },
    { 0x8574, 4, 0, recptr },
    { 0x8578, 1, 0, slot_next0 },
    { 0x8579, 1, 0, slot_next1 },
    { 0x857A, 2, 0, s_bg_col_kept0 },
    { 0x857C, 2, 0, s_row_of_kept0 },
    { 0x857E, 4, 0, the_io_ptr },
    { 0x8582, 768, 0, the_cut_blk },
    { 0x8882, 2, 0, the_x_ball0 },
    { 0x8884, 4, 0, txt_sprite },
    { 0x8888, 768, 0, tmp_blk },
    { 0x8B88, 768, 0, the_bar_blk },
    { 0x8E88, 2, 0, the_y_ball0 },
    { 0x8E8A, 1, 0, last_sel },
    { 0x8E8B, 1, 0, the_on_tile },
    { 0x8E8C, 1, 0, the_on_wall },
    { 0x8E8D, 1024, 0, m_tile_img_cur },
    { 0x928D, 1, 0, gameend },
    { 0x928E, 2, 0, s_prev_col_cur },
    { 0x9290, 2, 0, the_bx_cur },
    { 0x9292, 2, 0, the_by_cur },
    { 0x9294, 1024, 0, the_bg_mon0 },
    { 0x9694, 1280, 0, screen_save_pos },
    { 0x9B94, 2, 0, was_row },
    { 0x9B96, 4, 0, g_palette_of_pic },
    { 0x9B9A, 2, 0, g_col_of_cell_ix },
    { 0x9B9C, 2, 0, wb },
    { 0x9B9E, 4, 0, the_mon_spr },
    { 0x9BA2, 2, 0, cell_row },
    { 0x9BA4, 2, 0, cur_ball_w },
    { 0x9BA6, 4, 0, the_wall_open },
    { 0x9BAA, 4, 0, map_spot },
    { 0x9BAE, 1, 0, bflip },
    { 0x9BAF, 384, 0, tile_cut_b },
    { 0x9D2F, 1, 0, mflip },
    { 0x9D30, 1, 0, g_finished_board },
    { 0x9D31, 1, 0, p_pad90 },
    { 0x9D32, 2, 0, rest_h_id },
    { 0x9D34, 2, 0, rest_w_id },
    { 0x9D36, 2, 0, s_ball_save_col_at },
    { 0x9D38, 2, 0, s_ball_save_row_at },
    { 0x9D3A, 384, 0, the_cut_img_at },
    { 0x9EBA, 256, 0, the_img_cut_at },
    { 0x9FBA, 256, 0, the_cut_part },
    { 0xA0BA, 4, 0, g_mon_script_ptr },
    { 0xA0BE, 4, 0, b_tanim_step_cur },
    { 0xA0C2, 4, 0, wanim_sp },
    { 0xA0C6, 4, 0, game_sheet },
    { 0xA0CA, 2, 0, save_col0 },
    { 0xA0CC, 2, 0, cur_y_cnt },
    { 0xA0CE, 1, 0, dying_cnt },
    { 0xA0CF, 1, 0, num_items },
    { 0xA0D0, 4, 0, hud_icons },
    { 0xA0D4, 4, 0, s_game_score_cur },
    { 0xA0D8, 4, 0, level_now },
    { 0xA0DC, 1, 0, the_aframe_no },
    { 0xA0DD, 1, 0, h_fill80 },
    { 0xA0DE, 2, 0, sprite_of_mon },
    { 0xA0E0, 1, 0, shut_over_now },
    { 0xA0E1, 1, 0, shut_down_now },
    { 0xA0E2, 1, 0, shut_left_now },
    { 0xA0E3, 1, 0, h_fill90 },
    { 0xA0E4, 194, 0, buf_board },
    { 0xA1A6, 1, 0, board_wall_color0 },
    { 0xA1A7, 1, 0, jump_fx_val },
    { 0xA1A8, 1, 0, redraw_p2 },
    { 0xA1A9, 1, 0, ball_out_b0 },
    { 0xA1AA, 1, 0, monster_caught_flag },
    { 0xA1AB, 1, 0, p_fill90 },
    { 0xA1AC, 4, 0, ball_path },
    { 0xA1B0, 1, 0, b_mon_steps_left0 },
    { 0xA1B1, 1, 0, exit_open_cur },
    { 0xA1B2, 1, 0, right_shut },
    { 0xA1B3, 1, 0, h_filler_50 },
    { 0xA1B4, 4, 0, file_tab },
    { 0xA1B8, 2, 0, disk_swap_cb },
    { 0xA1BA, 4, 0, disk_id_buf },
};
const int dg_nmap = 796;

/* where each assembly module's own DGROUP data starts (its unnamed variables are at fixed
   distances from it, as its .ASM file lays them out) */
const uint16_t dg_mod_C0 = 0x0000;
const uint16_t dg_mod_ANIMSLOT = 0x4C40;
const uint16_t dg_mod_JOYKEY = 0x4CF2;
const uint16_t dg_mod_GFXRECT = 0x4DCC;
const uint16_t dg_mod_UNPACK = 0x4DF6;
const uint16_t dg_mod_GFXMODE = 0x529C;
const uint16_t dg_mod_TIMER = 0x5492;
const uint16_t dg_mod_GFXBLTMM = 0x5536;
const uint16_t dg_mod_GFXBLTMP = 0x5550;
const uint16_t dg_mod_MUSIC = 0x557A;
const uint16_t dg_mod_MOUSE = 0x5674;
const uint16_t dg_mod_RANDOM = 0x5676;
const uint16_t dg_mod_GFXBLTPM = 0x567C;
const uint16_t dg_mod_GFXBLTPP = 0x56B4;
const uint16_t dg_mod_SPRITES = 0x56DE;
const uint16_t dg_mod_SPEAKER = 0x683E;
const uint16_t dg_mod_SNDMENU = 0x6840;
const uint16_t dg_mod_GFXTEXT = 0x68A2;
const uint16_t dg_mod_VSYNC = 0x6976;
