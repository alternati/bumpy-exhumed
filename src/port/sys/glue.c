/* glue.c: the glue table (the runtime's x86/asmrt.c, asm_glues): every place where translated
   code, or the C through bumpy_c_call, reaches a routine that is hand-written C (M7,
   readable C). One entry per entry point of a module taken out
   of src/port/asm2c_spec.py's MODULES. */
#include <stdint.h>
#include "x86/asmrt.h"

uint32_t hugeptr_add(void), hugeptr_sub(void), hugeptr_norm(void);   /* sys/hugeptr.c */

/* sys/speaker.c */
uint32_t speaker_io_delay(void);
uint32_t speaker_off_test(void);
uint32_t speaker_spk_on(void);
uint32_t speaker_spk_off(void);
uint32_t speaker_priority_claim(void);
uint32_t speaker_silence(void);
uint32_t speaker_tone_sweep(void);
uint32_t speaker_noise_sweep(void);
uint32_t speaker_noise(void);
uint32_t speaker_noise_isr(void);
uint32_t speaker_sweep_isr(void);
uint32_t speaker_nsweep_isr(void);

/* sys/gfxrect.c */
uint32_t gfxrect_fill_planar(void);
uint32_t gfxrect_fill_plane_store(void);
uint32_t gfxrect_fill_plane_and(void);
uint32_t gfxrect_fill_far(void);

/* sys/vsync.c */
uint32_t vsync_wait_far(void);
uint32_t vsync_wait_crt(void);
uint32_t vsync_none_tandy(void);
uint32_t vsync_none_mcga(void);
uint32_t vsync_wait_mono(void);

/* sys/gfxstubs.c */
uint32_t gfxs_rect_fill(void);
uint32_t gfxs_unpack_chunks(void);
uint32_t gfxs_gfx_nop(void);
uint32_t gfxs_rect_queue_clear(void);
uint32_t gfxs_palette_store(void);
uint32_t gfxs_gfx_mode_set(void);
uint32_t gfxs_palette_table_set(void);
uint32_t gfxs_screen_pages_init(void);
uint32_t gfxs_palette_apply(void);
uint32_t gfxs_video_menu(void);
uint32_t gfxs_page_flip(void);
uint32_t gfxs_rect_queue_add(void);
uint32_t gfxs_key_test_retf(void);
uint32_t gfxs_kbd_flush_retf(void);

/* sys/blitstub.c */
uint32_t blitstub_blit_page_to_mem(void);
uint32_t blitstub_blit_page_to_page(void);
uint32_t blitstub_sprite_bank_fixup(void);
uint32_t blitstub_blit_desc_draw(void);
uint32_t blitstub_rect_show(void);
uint32_t blitstub_sprite_list_draw(void);
uint32_t blitstub_clip_rect_set(void);
uint32_t blitstub_draw_page_set(void);
uint32_t blitstub_sprite_list_prep(void);
uint32_t blitstub_flip_table_init(void);
uint32_t blitstub_sprite_draw(void);

/* sys/farstubs.c */
uint32_t fars_sound_menu(void);
uint32_t fars_key_test_far(void);
uint32_t fars_kbd_flush_far(void);
uint32_t fars_text_char_w(void);
uint32_t fars_text_widest_char(void);
uint32_t fars_text_colors_set(void);
uint32_t fars_font_set(void);
uint32_t fars_text_x_get(void);
uint32_t fars_text_y_get(void);
uint32_t fars_text_reset(void);
uint32_t fars_text_putc(void);
uint32_t fars_text_print(void);
uint32_t fars_text_page_set(void);
uint32_t fars_text_window_set(void);
uint32_t fars_text_goto(void);
uint32_t fars_text_line_h_set(void);
uint32_t fars_text_str_w(void);
uint32_t fars_vsync_wait(void);

/* sys/sndmenu.c */
uint32_t sndmenu_sound_menu_far(void);

/* sys/joykey.c */
uint32_t joykey_joy_init(void);
uint32_t joykey_joy_define(void);
uint32_t joykey_joy_def_set(void);
uint32_t joykey_joy_test(void);
uint32_t joykey_joy_status(void);
uint32_t joykey_joy_stick_bits(void);
uint32_t joykey_joy_calibrate(void);
uint32_t joykey_joy_read_pos(void);
uint32_t joykey_joy_port_read(void);
uint32_t joykey_key_down(void);
uint32_t joykey_key_test(void);
uint32_t joykey_key_wait_down(void);
uint32_t joykey_kbhit_dos(void);
uint32_t joykey_dos_getch(void);
uint32_t joykey_kbd_flush(void);
uint32_t joykey_kb_hook_set(void);
uint32_t joykey_set_hook_regs(void);

/* sys/gfxmode.c */
uint32_t gfxmode_gfx_nop_far(void);
uint32_t gfxmode_rect_queue_clear_far(void);
uint32_t gfxmode_palette_store_far(void);
uint32_t gfxmode_gfx_mode_set_far(void);
uint32_t gfxmode_palette_table_set_far(void);
uint32_t gfxmode_screen_pages_init_far(void);
uint32_t gfxmode_palette_apply_far(void);
uint32_t gfxmode_video_menu_far(void);
uint32_t gfxmode_page_flip_far(void);
uint32_t gfxmode_rect_queue_add_far(void);
uint32_t gfxmode_blt_setup(void);
uint32_t gfxmode_blt_set_ptrs(void);
uint32_t gfxmode_palette_entry_ofs(void);
uint32_t gfxmode_fill_plane_pattern(void);
uint32_t gfxmode_palette_store_ega(void);
uint32_t gfxmode_palette_store_vga(void);
uint32_t gfxmode_vga_regs_load(void);
uint32_t gfxmode_palette_apply_ega(void);
uint32_t gfxmode_palette_apply_vga(void);
uint32_t gfxmode_page_flip_crtc(void);
uint32_t gfxmode_retn(void);

/* sys/gfxtext.c */
uint32_t gfxtext_char_w_far(void);
uint32_t gfxtext_widest_char_far(void);
uint32_t gfxtext_colors_set_far(void);
uint32_t gfxtext_font_set_far(void);
uint32_t gfxtext_x_get_far(void);
uint32_t gfxtext_y_get_far(void);
uint32_t gfxtext_reset_far(void);
uint32_t gfxtext_putc_far(void);
uint32_t gfxtext_print_far(void);
uint32_t gfxtext_page_set_far(void);
uint32_t gfxtext_window_set_far(void);
uint32_t gfxtext_goto_far(void);
uint32_t gfxtext_line_h_set_far(void);
uint32_t gfxtext_str_w_far(void);
uint32_t gfxtext_glyph_blit(void);
uint32_t gfxtext_font_glyph_ptr(void);
uint32_t gfxtext_retn(void);
uint32_t gfxtext_colors_planar(void);
uint32_t gfxtext_color_to_planes(void);
uint32_t gfxtext_clip_test(void);
uint32_t gfxtext_glyph_buf_clear(void);
uint32_t gfxtext_glyph_setup(void);
uint32_t gfxtext_glyph_edge_mask(void);
uint32_t gfxtext_char_planar(void);

/* sys/sprcga.c */
uint32_t sprcga_rect_show(void);
uint32_t sprcga_bank_fixup(void);
uint32_t sprcga_clip_rect_set(void);
uint32_t sprcga_list_draw(void);
uint32_t sprcga_spr_list_set(void);
uint32_t sprcga_spr_list_draw(void);
uint32_t sprcga_spr_clip(void);
uint32_t sprcga_spr_draw(void);
uint32_t sprcga_blit(void);
/* sys/sprtdy.c */
uint32_t sprtdy_rect_show(void);
uint32_t sprtdy_image_fixup(void);
uint32_t sprtdy_bank_fixup(void);
uint32_t sprtdy_clip_rect_set(void);
uint32_t sprtdy_list_draw(void);
uint32_t sprtdy_spr_list_set(void);
uint32_t sprtdy_spr_list_draw(void);
uint32_t sprtdy_spr_clip(void);
uint32_t sprtdy_spr_draw(void);
uint32_t sprtdy_blit(void);
/* sys/sprblit.c */
uint32_t sprblit_ega_blit(void);

/* one rows file per part (MUSIC's: sys/music.glue, sys/musmpu.glue, sys/musadlib.glue;
   unpack, timerdrv (TIMER), bltmm, bltpm, bltmp, bltpp (the GFXBLT* modules)),
   each a list of GLUE(segment, offset, function, "name") lines, read twice: the declarations here,
   the rows in the table. A part's author edits only its own file, not this one. */
#define GLUE(seg, off, fn, name) uint32_t fn(void);
#include "music.glue"
#include "musmpu.glue"
#include "musadlib.glue"
#include "unpack.glue"
#include "timerdrv.glue"
#include "bltmm.glue"
#include "bltpm.glue"
#include "bltmp.glue"
#include "bltpp.glue"
#undef GLUE

#define HUGEPTR_SEG 0x0CDA
/* sys/sprites.c */
uint32_t sprites_spr_mode_abort(void);
uint32_t sprites_retn(void);
uint32_t sprites_ega_bank_fixup(void);
uint32_t sprites_ega_spr_image_fixup(void);
uint32_t sprites_ega_clip_rect_set(void);
uint32_t sprites_ega_list_draw(void);
uint32_t sprites_ega_spr_list_set(void);
uint32_t sprites_ega_spr_list_draw(void);
uint32_t sprites_ega_spr_clip(void);
uint32_t sprites_ega_spr_draw(void);
uint32_t sprites_sprite_bank_fixup_far(void);
uint32_t sprites_blit_desc_draw_far(void);
uint32_t sprites_rect_show_far(void);
uint32_t sprites_sprite_list_draw_far(void);
uint32_t sprites_clip_rect_set_far(void);
uint32_t sprites_draw_page_set_far(void);
uint32_t sprites_sprite_list_prep_far(void);
uint32_t sprites_flip_table_init_far(void);
uint32_t sprites_sprite_draw_far(void);

const struct asm_glue asm_glues[] = {
    { HUGEPTR_SEG, 0x0000, hugeptr_add,  "_farptr_add_far" },
    { HUGEPTR_SEG, 0x0045, hugeptr_sub,  "_farptr_sub_far" },
    { HUGEPTR_SEG, 0x0089, hugeptr_norm, "_farptr_norm_far" },
    { 0x0000, 0x93B8, blitstub_blit_page_to_mem, "_blit_page_to_mem" },
    { 0x0000, 0x93C8, blitstub_blit_page_to_page, "_blit_page_to_page" },
    { 0x0000, 0x93D8, blitstub_sprite_bank_fixup, "_sprite_bank_fixup" },
    { 0x0000, 0x93E2, blitstub_blit_desc_draw, "_blit_desc_draw" },
    { 0x0000, 0x93F2, blitstub_rect_show, "_rect_show" },
    { 0x0000, 0x93FC, blitstub_sprite_list_draw, "_sprite_list_draw" },
    { 0x0000, 0x9406, blitstub_clip_rect_set, "_clip_rect_set" },
    { 0x0000, 0x9410, blitstub_draw_page_set, "_draw_page_set" },
    { 0x0000, 0x941A, blitstub_sprite_list_prep, "_sprite_list_prep" },
    { 0x0000, 0x9424, blitstub_flip_table_init, "_flip_table_init" },
    { 0x0000, 0x942A, blitstub_sprite_draw, "_sprite_draw" },
    { 0x0000, 0x9434, speaker_io_delay, "_snd_io_delay" },
    { 0x0000, 0x9439, speaker_off_test, "_snd_off_test" },
    { 0x0000, 0x9440, speaker_spk_on, "_snd_spk_on" },
    { 0x0000, 0x9451, speaker_spk_off, "_snd_spk_off" },
    { 0x0000, 0x945B, speaker_priority_claim, "_snd_priority_claim" },
    { 0x0000, 0x946E, speaker_silence, "_snd_silence" },
    { 0x0000, 0x9488, speaker_tone_sweep, "_snd_tone_sweep" },
    { 0x0000, 0x9502, speaker_noise_sweep, "_snd_noise_sweep" },
    { 0x0000, 0x956D, speaker_noise, "_snd_noise" },
    { 0x0000, 0x95B5, speaker_noise_isr, "noise_isr" },
    { 0x0000, 0x9631, speaker_sweep_isr, "sweep_isr" },
    { 0x0000, 0x96C4, speaker_nsweep_isr, "nsweep_isr" },
    { 0x0AB9, 0x0000, gfxrect_fill_planar, "_rect_fill_planar" },
    { 0x0AB9, 0x0047, gfxrect_fill_plane_store, "_fill_plane_store" },
    { 0x0AB9, 0x00E4, gfxrect_fill_plane_and, "_fill_plane_and" },
    { 0x0AB9, 0x0179, gfxrect_fill_far, "_rect_fill_far" },
    { 0x0AB9, 0x01C0, gfxmode_gfx_nop_far, "_gfx_nop_far" },
    { 0x0AB9, 0x01C1, gfxmode_rect_queue_clear_far, "_rect_queue_clear_far" },
    { 0x0AB9, 0x01E1, gfxmode_palette_store_far, "_palette_store_far" },
    { 0x0AB9, 0x01FF, gfxmode_gfx_mode_set_far, "_gfx_mode_set_far" },
    { 0x0AB9, 0x021B, gfxmode_palette_table_set_far, "_palette_table_set_far" },
    { 0x0AB9, 0x0232, gfxmode_screen_pages_init_far, "_screen_pages_init_far" },
    { 0x0AB9, 0x02B1, gfxmode_palette_apply_far, "_palette_apply_far" },
    { 0x0AB9, 0x02CE, gfxmode_video_menu_far, "_video_menu_far" },
    { 0x0AB9, 0x0351, gfxmode_page_flip_far, "_page_flip_far" },
    { 0x0AB9, 0x0384, gfxmode_rect_queue_add_far, "_rect_queue_add_far" },
    { 0x0AB9, 0x0427, gfxmode_blt_setup, "_blt_setup" },
    { 0x0AB9, 0x052D, gfxmode_blt_set_ptrs, "_blt_set_ptrs" },
    { 0x0AB9, 0x05B6, gfxmode_palette_entry_ofs, "_palette_entry_ofs" },
    { 0x0AB9, 0x05CD, gfxmode_retn, "retn" },
    { 0x0AB9, 0x05CE, gfxmode_retn, "palofs_mode5_nop" },
    { 0x0AB9, 0x05CF, gfxmode_fill_plane_pattern, "_fill_plane_pattern" },
    { 0x0AB9, 0x0604, gfxmode_retn, "retn" },
    { 0x0AB9, 0x0605, gfxmode_retn, "pal_store_cga" },
    { 0x0AB9, 0x0606, gfxmode_palette_store_ega, "_palette_store_ega" },
    { 0x0AB9, 0x0620, gfxmode_palette_store_vga, "_palette_store_vga" },
    { 0x0AB9, 0x064B, gfxmode_retn, "pal_store_tandy" },
    { 0x0AB9, 0x064C, gfxmode_retn, "pal_store_mcga" },
    { 0x0AB9, 0x064D, gfxmode_vga_regs_load, "_vga_regs_load" },
    { 0x0AB9, 0x065E, gfxmode_retn, "retn" },
    { 0x0AB9, 0x065F, gfxmode_retn, "_text_char_end_nop" },
    { 0x0AB9, 0x0660, gfxmode_retn, "retn" },
    { 0x0AB9, 0x0661, gfxmode_retn, "pal_show_cga" },
    { 0x0AB9, 0x0662, gfxmode_palette_apply_ega, "_palette_apply_ega" },
    { 0x0AB9, 0x0677, gfxmode_palette_apply_vga, "_palette_apply_vga" },
    { 0x0AB9, 0x06BD, gfxmode_retn, "pal_show_tandy" },
    { 0x0AB9, 0x06BE, gfxmode_retn, "pal_show_mcga" },
    { 0x0AB9, 0x06BF, gfxmode_retn, "pal_show_vga256" },
    { 0x0AB9, 0x06C0, gfxmode_retn, "retn" },
    { 0x0AB9, 0x06C1, gfxmode_page_flip_crtc, "_page_flip_crtc" },
    { 0x0AB9, 0x06DE, gfxmode_retn, "retn" },
    { 0x0AB9, 0x06DF, gfxmode_retn, "retn" },
    { 0x0AB9, 0x06E0, gfxmode_retn, "retn" },
    { 0x1036, 0x0000, vsync_wait_far, "_vsync_wait_far" },
    { 0x1036, 0x0015, vsync_wait_crt, "_vsync_wait_crt" },
    { 0x1036, 0x0023, vsync_none_tandy, "_vsync_none_tandy" },
    { 0x1036, 0x0024, vsync_none_mcga, "_vsync_none_mcga" },
    { 0x1036, 0x0025, vsync_wait_mono, "_vsync_wait_mono" },
    { 0x0000, 0x7B4A, gfxs_rect_fill, "_rect_fill" },
    { 0x0000, 0x7B5A, gfxs_unpack_chunks, "_unpack_chunks" },
    { 0x0000, 0x7B76, gfxs_gfx_nop, "_gfx_nop" },
    { 0x0000, 0x7B86, gfxs_rect_queue_clear, "_rect_queue_clear" },
    { 0x0000, 0x7B93, gfxs_palette_store, "_palette_store" },
    { 0x0000, 0x7BA7, gfxs_gfx_mode_set, "_gfx_mode_set" },
    { 0x0000, 0x7BAD, gfxs_palette_table_set, "_palette_table_set" },
    { 0x0000, 0x7BBD, gfxs_screen_pages_init, "_screen_pages_init" },
    { 0x0000, 0x7BCA, gfxs_palette_apply, "_palette_apply" },
    { 0x0000, 0x7BD7, gfxs_video_menu, "_video_menu" },
    { 0x0000, 0x7BDD, gfxs_page_flip, "_page_flip" },
    { 0x0000, 0x7BEA, gfxs_rect_queue_add, "_rect_queue_add" },
    { 0x0000, 0x7BFA, gfxs_key_test_retf, "_key_test_retf" },
    { 0x0000, 0x7BFE, gfxs_kbd_flush_retf, "_kbd_flush_retf" },
    { 0x0000, 0x97A4, fars_sound_menu, "_sound_menu" },
    { 0x0000, 0x97AA, fars_key_test_far, "_key_test_far" },
    { 0x0000, 0x97AE, fars_kbd_flush_far, "_kbd_flush_far" },
    { 0x0000, 0x97B2, fars_text_char_w, "_text_char_w" },
    { 0x0000, 0x97BF, fars_text_widest_char, "_text_widest_char" },
    { 0x0000, 0x97C5, fars_text_colors_set, "_text_colors_set" },
    { 0x0000, 0x97D5, fars_font_set, "_font_set" },
    { 0x0000, 0x97E5, fars_text_x_get, "_text_x_get" },
    { 0x0000, 0x97EB, fars_text_y_get, "_text_y_get" },
    { 0x0000, 0x97F1, fars_text_reset, "_text_reset" },
    { 0x0000, 0x97F7, fars_text_putc, "_text_putc" },
    { 0x0000, 0x9804, fars_text_print, "_text_print" },
    { 0x0000, 0x9814, fars_text_page_set, "_text_page_set" },
    { 0x0000, 0x9821, fars_text_window_set, "_text_window_set" },
    { 0x0000, 0x9837, fars_text_goto, "_text_goto" },
    { 0x0000, 0x9847, fars_text_line_h_set, "_text_line_h_set" },
    { 0x0000, 0x9854, fars_text_str_w, "_text_str_w" },
    { 0x0000, 0x9864, fars_vsync_wait, "_vsync_wait" },
    { 0x102C, 0x0000, sndmenu_sound_menu_far, "_sound_menu_far" },
    { 0x0000, 0x7532, joykey_joy_init, "_joy_init" },
    { 0x0000, 0x7563, joykey_joy_define, "_joy_define" },
    { 0x0000, 0x757B, joykey_joy_def_set, "_joy_def_set" },
    { 0x0000, 0x75A2, joykey_joy_test, "_joy_test" },
    { 0x0000, 0x7717, joykey_joy_status, "_joy_status" },
    { 0x0000, 0x773C, joykey_joy_stick_bits, "_joy_stick_bits" },
    { 0x0000, 0x77D9, joykey_joy_calibrate, "_joy_calibrate" },
    { 0x0000, 0x785A, joykey_joy_read_pos, "_joy_read_pos" },
    { 0x0000, 0x7861, joykey_joy_port_read, "_joy_port_read" },
    { 0x0000, 0x7AB4, joykey_key_down, "_key_down" },
    { 0x0000, 0x7ABB, joykey_key_test, "_key_test" },
    { 0x0000, 0x7AD5, joykey_key_wait_down, "_key_wait_down" },
    { 0x0000, 0x7AE4, joykey_kbhit_dos, "kbhit_dos" },
    { 0x0000, 0x7AF8, joykey_dos_getch, "_dos_getch" },
    { 0x0000, 0x7B01, joykey_kbd_flush, "_kbd_flush" },
    { 0x0000, 0x7B1A, joykey_kb_hook_set, "_kb_hook_set" },
    { 0x0000, 0x7B36, joykey_set_hook_regs, "set_hook_regs" },
    { 0x0AB9, 0x12B0, gfxtext_char_w_far, "_text_char_w_far" },
    { 0x0AB9, 0x12D5, gfxtext_widest_char_far, "_text_widest_char_far" },
    { 0x0AB9, 0x1311, gfxtext_colors_set_far, "_text_colors_set_far" },
    { 0x0AB9, 0x132B, gfxtext_font_set_far, "_font_set_far" },
    { 0x0AB9, 0x1355, gfxtext_x_get_far, "_text_x_get_far" },
    { 0x0AB9, 0x1368, gfxtext_y_get_far, "_text_y_get_far" },
    { 0x0AB9, 0x137B, gfxtext_reset_far, "_text_reset_far" },
    { 0x0AB9, 0x13BC, gfxtext_putc_far, "_text_putc_far" },
    { 0x0AB9, 0x13EC, gfxtext_print_far, "_text_print_far" },
    { 0x0AB9, 0x1409, gfxtext_page_set_far, "_text_page_set_far" },
    { 0x0AB9, 0x1422, gfxtext_window_set_far, "_text_window_set_far" },
    { 0x0AB9, 0x1441, gfxtext_goto_far, "_text_goto_far" },
    { 0x0AB9, 0x1458, gfxtext_line_h_set_far, "_text_line_h_set_far" },
    { 0x0AB9, 0x146B, gfxtext_str_w_far, "_text_str_w_far" },
    { 0x0AB9, 0x148E, gfxtext_glyph_blit, "_text_glyph_blit" },
    { 0x0AB9, 0x14D3, gfxtext_font_glyph_ptr, "_font_glyph_ptr" },
    { 0x0AB9, 0x14EE, gfxtext_retn, "text_color_cga" },
    { 0x0AB9, 0x14EF, gfxtext_colors_planar, "_text_colors_planar" },
    { 0x0AB9, 0x14FF, gfxtext_color_to_planes, "_text_color_to_planes" },
    { 0x0AB9, 0x152E, gfxtext_retn, "text_color_mcga" },
    { 0x0AB9, 0x152F, gfxtext_retn, "text_color_tandy" },
    { 0x0AB9, 0x1530, gfxtext_clip_test, "_text_clip_test" },
    { 0x0AB9, 0x155F, gfxtext_glyph_buf_clear, "_text_glyph_buf_clear" },
    { 0x0AB9, 0x158E, gfxtext_glyph_setup, "_text_glyph_setup" },
    { 0x0AB9, 0x15BD, gfxtext_glyph_edge_mask, "_text_glyph_edge_mask" },
    { 0x0AB9, 0x1606, gfxtext_retn, "text_char_cga" },
    { 0x0AB9, 0x1607, gfxtext_char_planar, "_text_char_planar" },
    { 0x0AB9, 0x16E1, gfxtext_retn, "text_char_mcga" },
    { 0x0AB9, 0x16E2, gfxtext_retn, "text_char_tandy" },
    { 0x0CEC, 0x0C24, sprites_spr_mode_abort, "spr_mode_abort" },
    { 0x0CEC, 0x0C33, sprites_retn, "ega_rect_show_ret" },
    { 0x0CEC, 0x0C34, sprites_ega_bank_fixup, "ega_bank_fixup" },
    { 0x0CEC, 0x0C77, sprites_ega_spr_image_fixup, "_ega_spr_image_fixup" },
    { 0x0CEC, 0x0DEF, sprites_ega_clip_rect_set, "ega_clip_rect_set" },
    { 0x0CEC, 0x0E29, sprites_ega_list_draw, "ega_list_draw" },
    { 0x0CEC, 0x0E34, sprites_ega_spr_list_set, "_ega_spr_list_set" },
    { 0x0CEC, 0x0E48, sprites_ega_spr_list_draw, "_ega_spr_list_draw" },
    { 0x0CEC, 0x0F50, sprites_ega_spr_clip, "_ega_spr_clip" },
    { 0x0CEC, 0x103D, sprites_ega_spr_draw, "_ega_spr_draw" },
    { 0x0CEC, 0x2CE8, sprites_retn, "bank_fixup_m5_ret" },
    { 0x0CEC, 0x2CE9, sprites_retn, "blit_desc_m5_ret" },
    { 0x0CEC, 0x2CEA, sprites_retn, "rect_show_m5_ret" },
    { 0x0CEC, 0x2CEB, sprites_retn, "list_draw_m5_ret" },
    { 0x0CEC, 0x2CEC, sprites_retn, "clip_set_m5_ret" },
    { 0x0CEC, 0x2CED, sprites_sprite_bank_fixup_far, "_sprite_bank_fixup_far" },
    { 0x0CEC, 0x2D15, sprites_blit_desc_draw_far, "_blit_desc_draw_far" },
    { 0x0CEC, 0x2D43, sprites_rect_show_far, "_rect_show_far" },
    { 0x0CEC, 0x2D6D, sprites_sprite_list_draw_far, "_sprite_list_draw_far" },
    { 0x0CEC, 0x2DA8, sprites_clip_rect_set_far, "_clip_rect_set_far" },
    { 0x0CEC, 0x2DD2, sprites_draw_page_set_far, "_draw_page_set_far" },
    { 0x0CEC, 0x2DED, sprites_sprite_list_prep_far, "_sprite_list_prep_far" },
    { 0x0CEC, 0x3137, sprites_flip_table_init_far, "_flip_table_init_far" },
    { 0x0CEC, 0x31B7, sprites_sprite_draw_far, "_sprite_draw_far" },
    /* sys/sprcga.c */
    { 0x0CEC, 0x0000, sprcga_rect_show, "_cga_rect_show" },
    { 0x0CEC, 0x006A, sprcga_bank_fixup, "cga_bank_fixup" },
    { 0x0CEC, 0x0228, sprcga_clip_rect_set, "cga_clip_rect_set" },
    { 0x0CEC, 0x0262, sprcga_list_draw, "cga_list_draw" },
    { 0x0CEC, 0x026D, sprcga_spr_list_set, "_cga_spr_list_set" },
    { 0x0CEC, 0x0281, sprcga_spr_list_draw, "_cga_spr_list_draw" },
    { 0x0CEC, 0x034C, sprcga_spr_clip, "_cga_spr_clip" },
    { 0x0CEC, 0x0426, sprcga_spr_draw, "_cga_spr_draw" },
    { 0x0CEC, 0x048E, sprcga_blit, "cga_blit" },
    /* sys/sprtdy.c */
    { 0x0CEC, 0x25E6, sprtdy_rect_show, "tdy_rect_show" },
    { 0x0CEC, 0x266A, sprtdy_image_fixup, "tdy_image_fixup" },
    { 0x0CEC, 0x27F2, sprtdy_bank_fixup, "tdy_bank_fixup" },
    { 0x0CEC, 0x283D, sprtdy_clip_rect_set, "tdy_clip_rect_set" },
    { 0x0CEC, 0x286B, sprtdy_list_draw, "tdy_list_draw" },
    { 0x0CEC, 0x2876, sprtdy_spr_list_set, "tdy_spr_list_set" },
    { 0x0CEC, 0x288A, sprtdy_spr_list_draw, "tdy_spr_list_draw" },
    { 0x0CEC, 0x2975, sprtdy_spr_clip, "tdy_spr_clip" },
    { 0x0CEC, 0x2A59, sprtdy_spr_draw, "tdy_spr_draw" },
    { 0x0CEC, 0x2AF0, sprtdy_blit, "_tdy_blit" },
    /* sys/sprblit.c */
    { 0x0CEC, 0x10E1, sprblit_ega_blit, "_ega_blit" },
#define GLUE(seg, off, fn, name) { seg, off, fn, name },
#include "music.glue"
#include "musmpu.glue"
#include "musadlib.glue"
#include "unpack.glue"
#include "timerdrv.glue"
#include "bltmm.glue"
#include "bltpm.glue"
#include "bltmp.glue"
#include "bltpp.glue"
#undef GLUE
    { 0, 0, 0, 0 }
};
const int asm_nglues = (int)(sizeof asm_glues / sizeof asm_glues[0]) - 1;
