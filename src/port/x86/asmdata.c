/* asmdata.c: replaces DGROUP's bytes of the assembly modules (docs/PORT.md): their
   variables as named C objects, with the initial values of their .ASM files. Written by
   tools/asmdata.py from the .ASM sources, checked against the exact link's map and EXE; do
   not edit by hand. The modules' code reaches them at DS: offsets through the DGROUP window
   (x86/dgwin.c), which sends each offset of asm_dg_map[] to its object. A public keeps its
   name without the underscore; the rest keep their .ASM names and are static. A far pointer
   is a uint32_t, its segment in the high word; a segment DOS relocates at load is written
   + PORT_LOAD_SEG. */
#include <stdint.h>
#include "port.h"
#include "dgwin.h"


/* ---- JOYKEY.ASM (src/input/JOYKEY.ASM): DGROUP:4CF2h, 218 bytes ---- */
/* JOYKEY +0h, DGROUP:4CF2h: far pointers to the logical joystick definitions */
static uint32_t joy_defs[16];
/* JOYKEY +40h, DGROUP:4D32h: PIT ticks counted while reading the port */
static uint16_t calib_count;
/* JOYKEY +42h, DGROUP:4D34h: last direction/button bits of joystick 0 */
static uint8_t joy0_buttons;
/* JOYKEY +43h, DGROUP:4D35h: and of joystick 1 */
static uint8_t joy1_buttons;
/* JOYKEY +44h, DGROUP:4D36h: joystick 0 limits: Y low, X low, Y high, X high (see _joy_calibrate) */
static uint8_t joy0_lim[4];
/* JOYKEY +48h, DGROUP:4D3Ah: joystick 1 limits: Y low, X low, Y high, X high */
static uint8_t joy1_lim[4];
/* JOYKEY +4Ch, DGROUP:4D3Eh: previous int 9 vector */
static uint16_t old_int9_off;
/* JOYKEY +4Eh, DGROUP:4D40h */
static uint16_t old_int9_seg;
/* JOYKEY +50h, DGROUP:4D42h */
static uint16_t keytab_ptr = 0x4D44 /* offset DGROUP:keytab */;
/* JOYKEY +52h, DGROUP:4D44h: nonzero while the key (scan code) is down */
static uint8_t keytab[128];
/* JOYKEY +D2h, DGROUP:4DC4h: nonzero while our int 9 handler is installed */
static uint16_t kb_installed;
/* JOYKEY +D4h, DGROUP:4DC6h: port timing of the X axis (BH: port bit 0, or 2 for stick B) */
static uint16_t joy_tx;
/* JOYKEY +D6h, DGROUP:4DC8h: port timing of the Y axis (BL: port bit 1, or 3 for stick B) */
static uint16_t joy_ty;
/* JOYKEY +D8h, DGROUP:4DCAh: 1 = joystick 0 present, 0 = absent (probed again at the next read), FFh = bad reading at calibration (never read) */
static uint8_t joy0_mode;
/* JOYKEY +D9h, DGROUP:4DCBh */
static uint8_t joy1_mode;

/* ---- GFXRECT.ASM (src/gfx/GFXRECT.ASM): DGROUP:4DCCh, 42 bytes ---- */
/* GFXRECT +0h, DGROUP:4DCCh */
uint16_t rect_fill_op_jt[7] = {
    0x002B /* offset rect_fill_op_copy */,
    0x0178 /* offset rect_fill_op_none */,
    0x00C6 /* offset rect_fill_op_special */,
    0x011D /* offset rect_fill_op_or */,
    0x0115 /* offset rect_fill_op_and */,
    0x0125 /* offset rect_fill_op_xor */,
    0x0072 /* offset rect_fill_op_masked */,
};
/* GFXRECT +Eh, DGROUP:4DDAh */
uint16_t rect_fill_mode_jt[6] = {
    0x01AE /* offset rect_fill_mode_cga */,
    0x0000 /* offset _rect_fill_planar */,
    0x0000 /* offset _rect_fill_planar */,
    0x01AF /* offset rect_fill_mode_tandy */,
    0x01B0 /* offset rect_fill_mode_mcga */,
    0x0000 /* offset _rect_fill_planar */,
};
/* GFXRECT +1Ah, DGROUP:4DE6h */
uint16_t rect_fill_vga_regs[8] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0005, 0x0F07, 0xFF08, 0x0002,
};

/* ---- UNPACK.ASM (src/sys/UNPACK.ASM): DGROUP:4DF6h, 1190 bytes ---- */
/* UNPACK +0h, DGROUP:4DF6h */
uint16_t upk_ptr_a_off;
/* UNPACK +2h, DGROUP:4DF8h */
uint16_t upk_ptr_a_seg;
/* UNPACK +4h, DGROUP:4DFAh */
uint16_t upk_ptr_b_off;
/* UNPACK +6h, DGROUP:4DFCh */
uint16_t upk_ptr_b_seg;
/* UNPACK +8h, DGROUP:4DFEh */
uint16_t upk_ptr_c_off;
/* UNPACK +Ah, DGROUP:4E00h */
uint16_t upk_ptr_c_seg;
/* UNPACK +Ch, DGROUP:4E02h */
uint16_t upk_srcend_off;
/* UNPACK +Eh, DGROUP:4E04h */
uint16_t upk_srcend_seg;
/* UNPACK +10h, DGROUP:4E06h */
uint16_t upk_src_off;
/* UNPACK +12h, DGROUP:4E08h */
uint16_t upk_src_seg;
/* UNPACK +14h, DGROUP:4E0Ah */
uint16_t upk_limit_off;
/* UNPACK +16h, DGROUP:4E0Ch */
uint16_t upk_limit_seg;
/* UNPACK +18h, DGROUP:4E0Eh */
uint16_t upk_buf_off;
/* UNPACK +1Ah, DGROUP:4E10h */
uint16_t upk_buf_seg;
/* UNPACK +1Ch, DGROUP:4E12h */
uint16_t upk_n_lo;
/* UNPACK +1Eh, DGROUP:4E14h */
uint16_t upk_n_hi;
/* UNPACK +20h, DGROUP:4E16h */
uint16_t upk_tmp_lo;
/* UNPACK +22h, DGROUP:4E18h */
uint16_t upk_tmp_hi;
/* UNPACK +24h, DGROUP:4E1Ah */
uint16_t upk_wrap_lo;
/* UNPACK +26h, DGROUP:4E1Ch */
uint16_t upk_wrap_hi;
/* UNPACK +28h, DGROUP:4E1Eh */
uint16_t upk_aux_lo;
/* UNPACK +2Ah, DGROUP:4E20h */
uint16_t upk_aux_hi;
/* UNPACK +2Ch, DGROUP:4E22h */
uint16_t upk_key;
/* UNPACK +2Eh, DGROUP:4E24h */
uint16_t upk_size_lo;
/* UNPACK +30h, DGROUP:4E26h */
uint16_t upk_size_hi;
/* UNPACK +32h, DGROUP:4E28h */
uint16_t upk_inlen_lo;
/* UNPACK +34h, DGROUP:4E2Ah */
uint16_t upk_inlen_hi;
/* UNPACK +36h, DGROUP:4E2Ch */
uint8_t upk_cur_byte;
/* UNPACK +37h, DGROUP:4E2Dh */
uint16_t upk_stop_off = 0x0001;
/* UNPACK +39h, DGROUP:4E2Fh */
uint16_t upk_stop_seg;
/* UNPACK +3Bh, DGROUP:4E31h */
uint16_t upk_type;
/* UNPACK +3Dh, DGROUP:4E33h */
uint16_t upk_outlen_lo;
/* UNPACK +3Fh, DGROUP:4E35h */
uint16_t upk_outlen_hi;
/* UNPACK +41h, DGROUP:4E37h: types 1-4 */
uint16_t upk_handlers[18] = {
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0194 /* offset _upk_type4_rle */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x04B0 /* offset _upk_type12_bitmask */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
    0x0193 /* offset _upk_type_nop */,
};
/* UNPACK +65h, DGROUP:4E5Bh */
uint16_t upk_type_ok[30] = {
    0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0001,
    0x0001, 0x0001, 0x0002, 0x0002, 0x0000, 0x0001, 0x0003, 0x0003,
    0xFFFF, 0xFFFF, 0x0001, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0x0003, 0xFFFF, 0xFFFF, 0x0003, 0x0003,
};
/* UNPACK +A1h, DGROUP:4E97h */
uint8_t upk_tail_buf[1029];

/* ---- GFXMODE.ASM (src/gfx/GFXMODE.ASM): DGROUP:529Ch, 502 bytes ---- */
/* GFXMODE +0h, DGROUP:529Ch */
uint8_t menu_title_str[24] = "BUMPY (C) LORICIEL 1992$";
/* GFXMODE +18h, DGROUP:52B4h */
uint8_t menu_mode_strs[90] = "< F1 >: CGA   $< F2 >: EGA   $< F3 >: VGA   $< F4 >: TANDY $< F5 >: MCGA  $< F6 >: VGA256$";
/* GFXMODE +72h, DGROUP:530Eh: set to 40h (a word) by _video_menu_far; never read */
uint8_t g_530E;
/* GFXMODE +73h, DGROUP:530Fh: base for [bx+_g_530F] = _rect_queue_cnt (bx = 1); never used by itself */
uint8_t g_530F;
/* GFXMODE +74h, DGROUP:5310h: rectangles queued for page 1 (index = page - 1) */
uint8_t rect_queue_cnt;
/* GFXMODE +75h, DGROUP:5311h: far pointer to the palette records (99 bytes each), set by _palette_table_set_far */
uint16_t palette_table;
/* GFXMODE +77h, DGROUP:5313h */
uint16_t palette_table_seg;
/* GFXMODE +79h, DGROUP:5315h: 8 bytes per rectangle: x, y, w, h (bytes, lines, bytes, lines); room for 32 */
uint16_t rect_queue[128];
/* GFXMODE +179h, DGROUP:5415h: far pointers to the screen pages, 4 bytes each (pages 0 and 1 are used) */
uint16_t screen_pages;
/* GFXMODE +17Bh, DGROUP:5417h */
uint16_t screen_pages_seg[3];
/* GFXMODE +181h, DGROUP:541Dh: 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256 */
int16_t video_mode;
/* GFXMODE +183h, DGROUP:541Fh */
uint8_t blt_src_kind;
/* GFXMODE +184h, DGROUP:5420h */
uint8_t blt_dst_kind;
/* GFXMODE +185h, DGROUP:5421h */
uint16_t blt_dst_x;
/* GFXMODE +187h, DGROUP:5423h */
uint16_t blt_src_x;
/* GFXMODE +189h, DGROUP:5425h */
uint16_t blt_dst_h;
/* GFXMODE +18Bh, DGROUP:5427h */
uint16_t blt_src_h;
/* GFXMODE +18Dh, DGROUP:5429h */
uint16_t blt_dst_stride;
/* GFXMODE +18Fh, DGROUP:542Bh */
uint16_t blt_src_stride;
/* GFXMODE +191h, DGROUP:542Dh */
uint16_t blt_dst_y;
/* GFXMODE +193h, DGROUP:542Fh */
uint16_t blt_src_y;
/* GFXMODE +195h, DGROUP:5431h */
uint16_t blt_w;
/* GFXMODE +197h, DGROUP:5433h */
uint16_t blt_h;
/* GFXMODE +199h, DGROUP:5435h */
uint16_t pal_store_jt[6] = {
    0x0605 /* offset pal_store_cga */,
    0x0606 /* offset _palette_store_ega */,
    0x0620 /* offset _palette_store_vga */,
    0x064B /* offset pal_store_tandy */,
    0x064C /* offset pal_store_mcga */,
    0x0620 /* offset _palette_store_vga */,
};
/* GFXMODE +1A5h, DGROUP:5441h */
uint16_t pal_show_jt[14] = {
    0x0661 /* offset pal_show_cga */,
    0x0662 /* offset _palette_apply_ega */,
    0x0677 /* offset _palette_apply_vga */,
    0x06BD /* offset pal_show_tandy */,
    0x06BE /* offset pal_show_mcga */,
    0x06BF /* offset pal_show_vga256 */,
    0x0000,
    0x0001,
    0x0002,
    0x0003,
    0x0005,
    0x0F07,
    0xFF08,
    0x0002,
};
/* GFXMODE +1C1h, DGROUP:545Dh */
uint16_t mode_set_jt[6] = {
    0x020E /* offset mode_set_cga */,
    0x020E /* offset mode_set_cga */,
    0x020E /* offset mode_set_cga */,
    0x0215 /* offset modeset_done */,
    0x0215 /* offset modeset_done */,
    0x0215 /* offset modeset_done */,
};
/* GFXMODE +1CDh, DGROUP:5469h */
uint16_t page_init_jt[6] = {
    0x0268 /* offset page_init_cga */,
    0x0268 /* offset page_init_cga */,
    0x0268 /* offset page_init_cga */,
    0x0293 /* offset page_init_tandy */,
    0x0293 /* offset page_init_tandy */,
    0x0268 /* offset page_init_cga */,
};
/* GFXMODE +1D9h, DGROUP:5475h */
uint16_t page_flip_jt[6] = {
    0x0379 /* offset page_flip_cga */,
    0x0379 /* offset page_flip_cga */,
    0x0379 /* offset page_flip_cga */,
    0x037E /* offset pgflip_done */,
    0x037E /* offset pgflip_done */,
    0x0379 /* offset page_flip_cga */,
};
/* GFXMODE +1E5h, DGROUP:5481h */
uint16_t rect_xshift_jt[5] = {
    0x03D6 /* offset rect_xshift_cga */,
    0x03D6 /* offset rect_xshift_cga */,
    0x03D6 /* offset rect_xshift_cga */,
    0x03DB /* offset rqadd_scale_set */,
    0x03DB /* offset rqadd_scale_set */,
};
/* GFXMODE +1EFh, DGROUP:548Bh: mode available flags, one per menu line */
uint8_t mode_avail[7] = {
    0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00,
};

/* ---- TIMER.ASM (src/sys/TIMER.ASM): DGROUP:5492h, 164 bytes ---- */
/* TIMER +0h, DGROUP:5492h: the two channel setters (near procs, far pointers) */
static uint32_t timer_data_5492[2] = {
    (uint32_t)(0x0000u + PORT_LOAD_SEG) << 16 | 0x7DF9u /* _tick_chan_start: _TEXT:7DF9h */,
    (uint32_t)(0x0000u + PORT_LOAD_SEG) << 16 | 0x7E1Fu /* _tick_chan_stop: _TEXT:7E1Fh */,
};
/* TIMER +8h, DGROUP:549Ah */
static uint16_t timer_data_549A = 0x0951 /* PIT_DIV_500HZ */;
/* TIMER +Ah, DGROUP:549Ch: 6 tick channels of 8 bytes: rate, accumulator, handler (segment at +4, offset at +6) */
uint16_t tick_channels[24];
/* TIMER +3Ah, DGROUP:54CCh: far pointer to the channel table */
uint32_t tick_channels_ptr = (uint32_t)(0x103Bu + PORT_LOAD_SEG) << 16 | 0x549Cu /* _tick_channels: DGROUP:549Ch */;
/* TIMER +3Eh, DGROUP:54D0h: old int 8 vector (offset, segment) */
static uint16_t old_int8_off;
/* TIMER +40h, DGROUP:54D2h */
static uint16_t old_int8_seg;
/* TIMER +42h, DGROUP:54D4h: nonzero while the timer driver is installed */
static uint8_t timer_installed;
/* TIMER +43h, DGROUP:54D5h: int 8 reentry depth */
static uint8_t int8_depth;
/* TIMER +44h, DGROUP:54D6h: PIT divisor measured at install */
static uint16_t pit_div_measured;
/* TIMER +46h, DGROUP:54D8h: old int 0Fh vector (offset, segment) */
static uint16_t old_int0f_off;
/* TIMER +48h, DGROUP:54DAh */
static uint16_t old_int0f_seg;
/* TIMER +4Ah, DGROUP:54DCh: PIT divisor in use */
static uint16_t pit_div_in_use;
/* TIMER +4Ch, DGROUP:54DEh: PIT divisors by rate index (with pit_div_by_rate_1 to pit_div_by_rate_11) */
static uint16_t pit_div_by_rate[12] = {
    0x00EF, 0x009F, 0x0077, 0x0050, 0x003E, 0x003E, 0x003E, 0x003E,
    0x003E, 0x003C, 0x003C, 0x003C,
};
/* TIMER +64h, DGROUP:54F6h: tick counter 0 (of the 16-word counter table) */
uint16_t tick_counters;
/* TIMER +66h, DGROUP:54F8h: tick counter 1 */
static uint16_t tick_counter_1[15];
/* TIMER +84h, DGROUP:5516h: 4 timeout slots of 8 bytes: count (-1 off), limit, callback (far) */
uint16_t timeout_slots[16];

/* ---- GFXBLTMM.ASM (src/gfx/GFXBLTMM.ASM): DGROUP:5536h, 26 bytes ---- */
/* GFXBLTMM +0h, DGROUP:5536h */
uint16_t blt_mm_op_jt[7] = {
    0x0823 /* offset _blt_mm_copy */,
    0x0990 /* offset blt_mm_op_none */,
    0x091E /* offset blt_mm_op_special */,
    0x0927 /* offset _blt_mm_or */,
    0x091F /* offset _blt_mm_and */,
    0x092F /* offset _blt_mm_xor */,
    0x0892 /* offset _blt_mm_masked */,
};
/* GFXBLTMM +Eh, DGROUP:5544h */
uint16_t blt_mm_mode_jt[6] = {
    0x0991 /* offset blt_mm_mode_cga */,
    0x07F0 /* offset _blt_mm_planar */,
    0x07F0 /* offset _blt_mm_planar */,
    0x0997 /* offset blt_mm_mode_tandy */,
    0x0998 /* offset blt_mm_mode_mcga */,
    0x0999 /* offset blt_mm_mode_vga256 */,
};

/* ---- GFXBLTMP.ASM (src/gfx/GFXBLTMP.ASM): DGROUP:5550h, 42 bytes ---- */
/* GFXBLTMP +0h, DGROUP:5550h */
uint16_t blt_mp_op_jt[7] = {
    0x0AD0 /* offset _blt_mp_copy */,
    0x0C7F /* offset blt_mp_op_none */,
    0x0B3C /* offset _blt_mp_masked_inv */,
    0x0C05 /* offset _blt_mp_or */,
    0x0BFD /* offset _blt_mp_and */,
    0x0C0D /* offset _blt_mp_xor */,
    0x0B33 /* offset _blt_mp_masked */,
};
/* GFXBLTMP +Eh, DGROUP:555Eh */
uint16_t blt_mp_mode_jt[6] = {
    0x0C80 /* offset blt_mp_mode_cga */,
    0x0AA0 /* offset _blt_mp_planar */,
    0x0AA0 /* offset _blt_mp_planar */,
    0x0C86 /* offset blt_mp_mode_tandy */,
    0x0C87 /* offset blt_mp_mode_mcga */,
    0x0C88 /* offset blt_mp_mode_vga256 */,
};
/* GFXBLTMP +1Ah, DGROUP:556Ah */
uint16_t blt_mp_vga_regs[8] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0005, 0x0F07, 0xFF08, 0x0002,
};

/* ---- MUSIC.ASM (src/sound/MUSIC.ASM): DGROUP:557Ah, 250 bytes ---- */
/* MUSIC +0h, DGROUP:557Ah: word: 0 = music_detect not run yet, 1 = detected, 2 = device chosen (with music_state_hi, the high byte) */
static uint16_t music_state;
/* MUSIC +2h, DGROUP:557Ch: word: nonzero = MPU-401 present (cleared by mpu_detect and by an mpu_write timeout) (with mpu_present_hi, the high byte) */
static uint16_t mpu_present = 0x0001;
/* MUSIC +4h, DGROUP:557Eh: word: nonzero = AdLib present (set by adlib_detect) (with adlib_present_hi, the high byte) */
static uint16_t adlib_present = 0x0001;
/* MUSIC +6h, DGROUP:5580h: far pointer (offset, segment) to the AdLib patch bank (music_play's second argument) (with adlib_bank_off_hi, the high byte) */
static uint16_t adlib_bank_off;
/* MUSIC +8h, DGROUP:5582h: (with adlib_bank_seg_hi, the high byte) */
static uint16_t adlib_bank_seg;
/* MUSIC +Ah, DGROUP:5584h: word: set to 1 by music_detect; otherwise used only by the dead code in music_stop (with music_detect_ran_hi, the high byte) */
static uint16_t music_detect_ran;
/* MUSIC +Ch, DGROUP:5586h: word: copy of the device word cs:music_dev_word; music_play does nothing when it is 8000h */
static uint16_t music_dev_copy;
/* MUSIC +Eh, DGROUP:5588h: DS:5588, not referenced by name */
static uint8_t music_data_5588[11] = {
    0xB0, 0x7B, 0x00, 0xB0, 0x79, 0x00, 0xB0, 0x07, 0x00, 0x01, 0x00,
};
/* MUSIC +19h, DGROUP:5593h */
uint8_t adlib_op_ofs[9] = {
    0x00, 0x01, 0x02, 0x08, 0x09, 0x0A, 0x10, 0x11, 0x12,
};
/* MUSIC +22h, DGROUP:559Ch */
static uint16_t fnumtab[12] = {
    0x0159, 0x016D, 0x0183, 0x019A, 0x01B2, 0x01CC, 0x01E8, 0x0205,
    0x0223, 0x0244, 0x0266, 0x028B,
};
/* MUSIC +3Ah, DGROUP:55B4h */
static uint8_t octavetab[96] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02, 0x02,
    0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03, 0x03,
    0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x05, 0x05, 0x05, 0x05,
    0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06, 0x06,
    0x06, 0x06, 0x06, 0x06, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07, 0x07,
};
/* MUSIC +9Ah, DGROUP:5614h */
static uint8_t semitonetab[96] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03,
    0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
};

/* ---- MOUSE.ASM (src/input/MOUSE.ASM): DGROUP:5674h, 1 bytes ---- */
/* MOUSE +0h, DGROUP:5674h: nonzero when a mouse driver is present (al of int 33h fn 0) */
uint8_t mouse_present;

/* ---- GFXBLTPM.ASM (src/gfx/GFXBLTPM.ASM): DGROUP:567Ch, 56 bytes ---- */
/* GFXBLTPM +0h, DGROUP:567Ch */
uint16_t blt_pm_nop_jt[7] = {
    0x0F37 /* offset blt_pm_nop_copy */,
    0x0F3B /* offset blt_pm_nop_none */,
    0x0F39 /* offset blt_pm_nop_special */,
    0x0F3A /* offset blt_pm_nop_or */,
    0x0F3A /* offset blt_pm_nop_or */,
    0x0F3A /* offset blt_pm_nop_or */,
    0x0F38 /* offset blt_pm_nop_masked */,
};
/* GFXBLTPM +Eh, DGROUP:568Ah */
uint16_t blt_pm_op_jt[7] = {
    0x0DE0 /* offset _blt_pm_copy */,
    0x0F35 /* offset blt_pm_op_none */,
    0x0EC3 /* offset blt_pm_op_special */,
    0x0ECC /* offset _blt_pm_or */,
    0x0EC4 /* offset _blt_pm_and */,
    0x0ED4 /* offset _blt_pm_xor */,
    0x0E3C /* offset _blt_pm_masked */,
};
/* GFXBLTPM +1Ch, DGROUP:5698h */
uint16_t blt_pm_mode_jt[6] = {
    0x0F36 /* offset blt_pm_mode_cga */,
    0x0DB0 /* offset _blt_pm_planar */,
    0x0DB0 /* offset _blt_pm_planar */,
    0x0F3C /* offset blt_pm_mode_tandy */,
    0x0F3D /* offset blt_pm_mode_mcga */,
    0x0F3E /* offset blt_pm_mode_vga256 */,
};
/* GFXBLTPM +28h, DGROUP:56A4h */
uint16_t blt_pm_vga_regs[8] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0005, 0x0F07, 0xFF08, 0x0002,
};

/* ---- GFXBLTPP.ASM (src/gfx/GFXBLTPP.ASM): DGROUP:56B4h, 42 bytes ---- */
/* GFXBLTPP +0h, DGROUP:56B4h */
uint16_t blt_pp_op_jt[7] = {
    0x1087 /* offset _blt_pp_copy */,
    0x11D5 /* offset blt_pp_op_none */,
    0x1156 /* offset blt_pp_op_special */,
    0x115F /* offset _blt_pp_or */,
    0x1157 /* offset _blt_pp_and */,
    0x1167 /* offset _blt_pp_xor */,
    0x10B8 /* offset _blt_pp_masked */,
};
/* GFXBLTPP +Eh, DGROUP:56C2h */
uint16_t blt_pp_mode_jt[6] = {
    0x11D6 /* offset blt_pp_mode_cga */,
    0x1060 /* offset _blt_pp_planar */,
    0x1060 /* offset _blt_pp_planar */,
    0x11DC /* offset blt_pp_mode_tandy */,
    0x11DD /* offset blt_pp_mode_mcga */,
    0x11DE /* offset blt_pp_mode_vga256 */,
};
/* GFXBLTPP +1Ah, DGROUP:56CEh */
uint16_t blt_pp_vga_regs[8] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0105, 0x0F07, 0xFF08, 0x0002,
};

/* ---- SPRITES.ASM (src/gfx/SPRITES.ASM): DGROUP:56DEh, 4448 bytes ---- */
/* SPRITES +0h, DGROUP:56DEh: far pointer to _screen_pages */
uint32_t draw_page_ptr = (uint32_t)(0x103Bu + PORT_LOAD_SEG) << 16 | 0x5415u /* _screen_pages: DGROUP:5415h */;
/* SPRITES +4h, DGROUP:56E2h */
uint16_t draw_base_off;
/* SPRITES +6h, DGROUP:56E4h */
uint16_t draw_base_seg;
/* SPRITES +8h, DGROUP:56E6h */
uint16_t spr_src_off;
/* SPRITES +Ah, DGROUP:56E8h */
uint16_t spr_dst_off[2];
/* SPRITES +Eh, DGROUP:56ECh */
uint16_t cga_mask_seg_add;
/* SPRITES +10h, DGROUP:56EEh: near pointer to the 4 KB buffer below */
uint16_t spr_work_ptr = 0x56F0 /* offset DGROUP:_spr_work_buf */;
/* SPRITES +12h, DGROUP:56F0h */
uint16_t spr_work_buf[2048];
/* SPRITES +1012h, DGROUP:66F0h */
uint16_t flip_table[128];
/* SPRITES +1112h, DGROUP:67F0h */
uint16_t spr_one_list;
/* SPRITES +1114h, DGROUP:67F2h */
uint16_t spr_one_list_seg;
/* SPRITES +1116h, DGROUP:67F4h */
static uint8_t sprites_data_67F4[5] = {
    0x00, 0x00, 0x00, 0x00, 0x01,
};
/* SPRITES +111Bh, DGROUP:67F9h */
uint16_t cga_color_map[8] = {
    0x0003, 0x0000, 0x0003, 0x0101, 0x0103, 0x0202, 0x0100, 0x0302,
};
/* SPRITES +112Bh, DGROUP:6809h */
uint16_t sprite_list;
/* SPRITES +112Dh, DGROUP:680Bh */
uint16_t sprite_list_seg;
/* SPRITES +112Fh, DGROUP:680Dh */
uint16_t clip_left;
/* SPRITES +1131h, DGROUP:680Fh */
uint16_t clip_x2_or_w = 0x0028;
/* SPRITES +1133h, DGROUP:6811h */
uint16_t clip_top;
/* SPRITES +1135h, DGROUP:6813h */
uint16_t clip_y2_or_h = 0x00C8;
/* SPRITES +1137h, DGROUP:6815h */
uint16_t clip_w_or_x2 = 0x0028;
/* SPRITES +1139h, DGROUP:6817h */
uint16_t clip_h_or_y2 = 0x00C8;
/* SPRITES +113Bh, DGROUP:6819h */
uint16_t spr_dst_col;
/* SPRITES +113Dh, DGROUP:681Bh */
uint16_t spr_dst_row;
/* SPRITES +113Fh, DGROUP:681Dh */
uint16_t spr_skip_rows;
/* SPRITES +1141h, DGROUP:681Fh */
uint16_t spr_skip_cols;
/* SPRITES +1143h, DGROUP:6821h */
uint16_t spr_col;
/* SPRITES +1145h, DGROUP:6823h */
uint16_t spr_row;
/* SPRITES +1147h, DGROUP:6825h */
uint16_t blit_desc;
/* SPRITES +1149h, DGROUP:6827h */
uint16_t blit_src_seg;
/* SPRITES +114Bh, DGROUP:6829h */
uint16_t blit_mask_off;
/* SPRITES +114Dh, DGROUP:682Bh */
uint16_t blit_mask_seg;
/* SPRITES +114Fh, DGROUP:682Dh */
uint16_t blit_dst_off;
/* SPRITES +1151h, DGROUP:682Fh */
uint16_t blit_dst_seg;
/* SPRITES +1153h, DGROUP:6831h */
uint16_t blit_src_stride;
/* SPRITES +1155h, DGROUP:6833h */
uint16_t blit_dst_stride;
/* SPRITES +1157h, DGROUP:6835h */
uint16_t blit_width;
/* SPRITES +1159h, DGROUP:6837h */
uint16_t blit_rows;
/* SPRITES +115Bh, DGROUP:6839h */
static uint8_t sprites_data_6839;
/* SPRITES +115Ch, DGROUP:683Ah */
uint8_t blit_mode;
/* SPRITES +115Dh, DGROUP:683Bh */
uint8_t blit_shift;
/* SPRITES +115Eh, DGROUP:683Ch */
uint16_t blit_clip_flags;

/* ---- SPEAKER.ASM (src/sound/SPEAKER.ASM): DGROUP:683Eh, 2 bytes ---- */
/* SPEAKER +0h, DGROUP:683Eh: nonzero: sound switched off */
uint16_t snd_disabled;

/* ---- SNDMENU.ASM (src/sound/SNDMENU.ASM): DGROUP:6840h, 98 bytes ---- */
/* SNDMENU +0h, DGROUP:6840h: title line */
uint8_t sound_menu_title_str[24] = "BUMPY (C) LORICIEL 1992$";
/* SNDMENU +18h, DGROUP:6858h: four menu lines, 11h bytes apart */
uint8_t sound_menu_dev_strs[68] = "< F5 >: NO SOUND$< F6 >: PC BASE $< F7 >: ADLIB   $< F8 >: MT32    $";
/* SNDMENU +5Ch, DGROUP:689Ch: the choice: 8000h, 0, 1 or 4 */
uint16_t sound_dev;
/* SNDMENU +5Eh, DGROUP:689Eh: four flags: 1 = show that menu line */
uint8_t sound_menu_dev_shown[4] = {
    0x01, 0x01, 0x01, 0x01,
};

/* ---- GFXTEXT.ASM (src/gfx/GFXTEXT.ASM): DGROUP:68A2h, 212 bytes ---- */
/* GFXTEXT +0h, DGROUP:68A2h */
uint16_t text_font;
/* GFXTEXT +2h, DGROUP:68A4h */
uint16_t text_font_seg;
/* GFXTEXT +4h, DGROUP:68A6h: foreground: one byte per plane, FFh if the colour has the plane */
uint16_t text_fg_planes[4];
/* GFXTEXT +Ch, DGROUP:68AEh: background, the same way */
uint16_t text_bg_planes[4] = {
    0x000F, 0x000F, 0x000F, 0x000F,
};
/* GFXTEXT +14h, DGROUP:68B6h: the character being built: 16 rows of 8 bytes */
uint16_t text_glyph_buf[64];
/* GFXTEXT +94h, DGROUP:6936h */
uint16_t text_win_x0;
/* GFXTEXT +96h, DGROUP:6938h */
uint16_t text_win_y0;
/* GFXTEXT +98h, DGROUP:693Ah */
uint16_t text_win_x1 = 0x013F;
/* GFXTEXT +9Ah, DGROUP:693Ch */
uint16_t text_win_y1 = 0x00C7;
/* GFXTEXT +9Ch, DGROUP:693Eh: font height + 2 (only the low byte is written) */
uint16_t text_line_h = 0x0008;
/* GFXTEXT +9Eh, DGROUP:6940h: screen page to draw into (0 or 1) */
uint16_t text_page;
/* GFXTEXT +A0h, DGROUP:6942h */
uint16_t text_x = 0x000A;
/* GFXTEXT +A2h, DGROUP:6944h */
uint16_t text_y = 0x000A;
/* GFXTEXT +A4h, DGROUP:6946h */
uint16_t text_color_fns[6] = {
    0x14EE /* offset text_color_cga */,
    0x14EF /* offset _text_colors_planar */,
    0x14EF /* offset _text_colors_planar */,
    0x152F /* offset text_color_tandy */,
    0x152E /* offset text_color_mcga */,
    0x14EF /* offset _text_colors_planar */,
};
/* GFXTEXT +B0h, DGROUP:6952h */
uint16_t text_char_fns[6] = {
    0x1606 /* offset text_char_cga */,
    0x1607 /* offset _text_char_planar */,
    0x1607 /* offset _text_char_planar */,
    0x16E2 /* offset text_char_tandy */,
    0x16E1 /* offset text_char_mcga */,
    0x1607 /* offset _text_char_planar */,
};
/* GFXTEXT +BCh, DGROUP:695Eh: the descriptor _text_glyph_blit hands to _blit_desc_draw_far */
uint16_t page_blit_req[12];

/* ---- VSYNC.ASM (src/gfx/VSYNC.ASM): DGROUP:6976h, 12 bytes ---- */
/* VSYNC +0h, DGROUP:6976h */
uint16_t vsync_wait_jt[6] = {
    0x0015 /* offset _vsync_wait_crt */,
    0x0015 /* offset _vsync_wait_crt */,
    0x0015 /* offset _vsync_wait_crt */,
    0x0023 /* offset _vsync_none_tandy */,
    0x0024 /* offset _vsync_none_mcga */,
    0x0015 /* offset _vsync_wait_crt */,
};

const struct dg_entry asm_dg_map[] = {
    { 0x4CF2, 64, 0, (unsigned char *)&joy_defs },
    { 0x4D32, 2, 0, (unsigned char *)&calib_count },
    { 0x4D34, 1, 0, (unsigned char *)&joy0_buttons },
    { 0x4D35, 1, 0, (unsigned char *)&joy1_buttons },
    { 0x4D36, 4, 0, (unsigned char *)&joy0_lim },
    { 0x4D3A, 4, 0, (unsigned char *)&joy1_lim },
    { 0x4D3E, 2, 0, (unsigned char *)&old_int9_off },
    { 0x4D40, 2, 0, (unsigned char *)&old_int9_seg },
    { 0x4D42, 2, 0, (unsigned char *)&keytab_ptr },
    { 0x4D44, 128, 0, (unsigned char *)&keytab },
    { 0x4DC4, 2, 0, (unsigned char *)&kb_installed },
    { 0x4DC6, 2, 0, (unsigned char *)&joy_tx },
    { 0x4DC8, 2, 0, (unsigned char *)&joy_ty },
    { 0x4DCA, 1, 0, (unsigned char *)&joy0_mode },
    { 0x4DCB, 1, 0, (unsigned char *)&joy1_mode },
    { 0x4DCC, 14, 0, (unsigned char *)&rect_fill_op_jt },
    { 0x4DDA, 12, 0, (unsigned char *)&rect_fill_mode_jt },
    { 0x4DE6, 16, 0, (unsigned char *)&rect_fill_vga_regs },
    { 0x4DF6, 2, 0, (unsigned char *)&upk_ptr_a_off },
    { 0x4DF8, 2, 0, (unsigned char *)&upk_ptr_a_seg },
    { 0x4DFA, 2, 0, (unsigned char *)&upk_ptr_b_off },
    { 0x4DFC, 2, 0, (unsigned char *)&upk_ptr_b_seg },
    { 0x4DFE, 2, 0, (unsigned char *)&upk_ptr_c_off },
    { 0x4E00, 2, 0, (unsigned char *)&upk_ptr_c_seg },
    { 0x4E02, 2, 0, (unsigned char *)&upk_srcend_off },
    { 0x4E04, 2, 0, (unsigned char *)&upk_srcend_seg },
    { 0x4E06, 2, 0, (unsigned char *)&upk_src_off },
    { 0x4E08, 2, 0, (unsigned char *)&upk_src_seg },
    { 0x4E0A, 2, 0, (unsigned char *)&upk_limit_off },
    { 0x4E0C, 2, 0, (unsigned char *)&upk_limit_seg },
    { 0x4E0E, 2, 0, (unsigned char *)&upk_buf_off },
    { 0x4E10, 2, 0, (unsigned char *)&upk_buf_seg },
    { 0x4E12, 2, 0, (unsigned char *)&upk_n_lo },
    { 0x4E14, 2, 0, (unsigned char *)&upk_n_hi },
    { 0x4E16, 2, 0, (unsigned char *)&upk_tmp_lo },
    { 0x4E18, 2, 0, (unsigned char *)&upk_tmp_hi },
    { 0x4E1A, 2, 0, (unsigned char *)&upk_wrap_lo },
    { 0x4E1C, 2, 0, (unsigned char *)&upk_wrap_hi },
    { 0x4E1E, 2, 0, (unsigned char *)&upk_aux_lo },
    { 0x4E20, 2, 0, (unsigned char *)&upk_aux_hi },
    { 0x4E22, 2, 0, (unsigned char *)&upk_key },
    { 0x4E24, 2, 0, (unsigned char *)&upk_size_lo },
    { 0x4E26, 2, 0, (unsigned char *)&upk_size_hi },
    { 0x4E28, 2, 0, (unsigned char *)&upk_inlen_lo },
    { 0x4E2A, 2, 0, (unsigned char *)&upk_inlen_hi },
    { 0x4E2C, 1, 0, (unsigned char *)&upk_cur_byte },
    { 0x4E2D, 2, 0, (unsigned char *)&upk_stop_off },
    { 0x4E2F, 2, 0, (unsigned char *)&upk_stop_seg },
    { 0x4E31, 2, 0, (unsigned char *)&upk_type },
    { 0x4E33, 2, 0, (unsigned char *)&upk_outlen_lo },
    { 0x4E35, 2, 0, (unsigned char *)&upk_outlen_hi },
    { 0x4E37, 36, 0, (unsigned char *)&upk_handlers },
    { 0x4E5B, 60, 0, (unsigned char *)&upk_type_ok },
    { 0x4E97, 1029, 0, (unsigned char *)&upk_tail_buf },
    { 0x529C, 24, 0, (unsigned char *)&menu_title_str },
    { 0x52B4, 90, 0, (unsigned char *)&menu_mode_strs },
    { 0x530E, 1, 0, (unsigned char *)&g_530E },
    { 0x530F, 1, 0, (unsigned char *)&g_530F },
    { 0x5310, 1, 0, (unsigned char *)&rect_queue_cnt },
    { 0x5311, 2, 0, (unsigned char *)&palette_table },
    { 0x5313, 2, 0, (unsigned char *)&palette_table_seg },
    { 0x5315, 256, 0, (unsigned char *)&rect_queue },
    { 0x5415, 2, 0, (unsigned char *)&screen_pages },
    { 0x5417, 6, 0, (unsigned char *)&screen_pages_seg },
    { 0x541D, 2, 0, (unsigned char *)&video_mode },
    { 0x541F, 1, 0, (unsigned char *)&blt_src_kind },
    { 0x5420, 1, 0, (unsigned char *)&blt_dst_kind },
    { 0x5421, 2, 0, (unsigned char *)&blt_dst_x },
    { 0x5423, 2, 0, (unsigned char *)&blt_src_x },
    { 0x5425, 2, 0, (unsigned char *)&blt_dst_h },
    { 0x5427, 2, 0, (unsigned char *)&blt_src_h },
    { 0x5429, 2, 0, (unsigned char *)&blt_dst_stride },
    { 0x542B, 2, 0, (unsigned char *)&blt_src_stride },
    { 0x542D, 2, 0, (unsigned char *)&blt_dst_y },
    { 0x542F, 2, 0, (unsigned char *)&blt_src_y },
    { 0x5431, 2, 0, (unsigned char *)&blt_w },
    { 0x5433, 2, 0, (unsigned char *)&blt_h },
    { 0x5435, 12, 0, (unsigned char *)&pal_store_jt },
    { 0x5441, 28, 0, (unsigned char *)&pal_show_jt },
    { 0x545D, 12, 0, (unsigned char *)&mode_set_jt },
    { 0x5469, 12, 0, (unsigned char *)&page_init_jt },
    { 0x5475, 12, 0, (unsigned char *)&page_flip_jt },
    { 0x5481, 10, 0, (unsigned char *)&rect_xshift_jt },
    { 0x548B, 7, 0, (unsigned char *)&mode_avail },
    { 0x5492, 8, 0, (unsigned char *)&timer_data_5492 },
    { 0x549A, 2, 0, (unsigned char *)&timer_data_549A },
    { 0x549C, 48, 0, (unsigned char *)&tick_channels },
    { 0x54CC, 4, 0, (unsigned char *)&tick_channels_ptr },
    { 0x54D0, 2, 0, (unsigned char *)&old_int8_off },
    { 0x54D2, 2, 0, (unsigned char *)&old_int8_seg },
    { 0x54D4, 1, 0, (unsigned char *)&timer_installed },
    { 0x54D5, 1, 0, (unsigned char *)&int8_depth },
    { 0x54D6, 2, 0, (unsigned char *)&pit_div_measured },
    { 0x54D8, 2, 0, (unsigned char *)&old_int0f_off },
    { 0x54DA, 2, 0, (unsigned char *)&old_int0f_seg },
    { 0x54DC, 2, 0, (unsigned char *)&pit_div_in_use },
    { 0x54DE, 24, 0, (unsigned char *)&pit_div_by_rate },
    { 0x54F6, 2, 0, (unsigned char *)&tick_counters },
    { 0x54F8, 30, 0, (unsigned char *)&tick_counter_1 },
    { 0x5516, 32, 0, (unsigned char *)&timeout_slots },
    { 0x5536, 14, 0, (unsigned char *)&blt_mm_op_jt },
    { 0x5544, 12, 0, (unsigned char *)&blt_mm_mode_jt },
    { 0x5550, 14, 0, (unsigned char *)&blt_mp_op_jt },
    { 0x555E, 12, 0, (unsigned char *)&blt_mp_mode_jt },
    { 0x556A, 16, 0, (unsigned char *)&blt_mp_vga_regs },
    { 0x557A, 2, 0, (unsigned char *)&music_state },
    { 0x557C, 2, 0, (unsigned char *)&mpu_present },
    { 0x557E, 2, 0, (unsigned char *)&adlib_present },
    { 0x5580, 2, 0, (unsigned char *)&adlib_bank_off },
    { 0x5582, 2, 0, (unsigned char *)&adlib_bank_seg },
    { 0x5584, 2, 0, (unsigned char *)&music_detect_ran },
    { 0x5586, 2, 0, (unsigned char *)&music_dev_copy },
    { 0x5588, 11, 0, (unsigned char *)&music_data_5588 },
    { 0x5593, 9, 0, (unsigned char *)&adlib_op_ofs },
    { 0x559C, 24, 0, (unsigned char *)&fnumtab },
    { 0x55B4, 96, 0, (unsigned char *)&octavetab },
    { 0x5614, 96, 0, (unsigned char *)&semitonetab },
    { 0x5674, 1, 0, (unsigned char *)&mouse_present },
    { 0x567C, 14, 0, (unsigned char *)&blt_pm_nop_jt },
    { 0x568A, 14, 0, (unsigned char *)&blt_pm_op_jt },
    { 0x5698, 12, 0, (unsigned char *)&blt_pm_mode_jt },
    { 0x56A4, 16, 0, (unsigned char *)&blt_pm_vga_regs },
    { 0x56B4, 14, 0, (unsigned char *)&blt_pp_op_jt },
    { 0x56C2, 12, 0, (unsigned char *)&blt_pp_mode_jt },
    { 0x56CE, 16, 0, (unsigned char *)&blt_pp_vga_regs },
    { 0x56DE, 4, 0, (unsigned char *)&draw_page_ptr },
    { 0x56E2, 2, 0, (unsigned char *)&draw_base_off },
    { 0x56E4, 2, 0, (unsigned char *)&draw_base_seg },
    { 0x56E6, 2, 0, (unsigned char *)&spr_src_off },
    { 0x56E8, 4, 0, (unsigned char *)&spr_dst_off },
    { 0x56EC, 2, 0, (unsigned char *)&cga_mask_seg_add },
    { 0x56EE, 2, 0, (unsigned char *)&spr_work_ptr },
    { 0x56F0, 4096, 0, (unsigned char *)&spr_work_buf },
    { 0x66F0, 256, 0, (unsigned char *)&flip_table },
    { 0x67F0, 2, 0, (unsigned char *)&spr_one_list },
    { 0x67F2, 2, 0, (unsigned char *)&spr_one_list_seg },
    { 0x67F4, 5, 0, (unsigned char *)&sprites_data_67F4 },
    { 0x67F9, 16, 0, (unsigned char *)&cga_color_map },
    { 0x6809, 2, 0, (unsigned char *)&sprite_list },
    { 0x680B, 2, 0, (unsigned char *)&sprite_list_seg },
    { 0x680D, 2, 0, (unsigned char *)&clip_left },
    { 0x680F, 2, 0, (unsigned char *)&clip_x2_or_w },
    { 0x6811, 2, 0, (unsigned char *)&clip_top },
    { 0x6813, 2, 0, (unsigned char *)&clip_y2_or_h },
    { 0x6815, 2, 0, (unsigned char *)&clip_w_or_x2 },
    { 0x6817, 2, 0, (unsigned char *)&clip_h_or_y2 },
    { 0x6819, 2, 0, (unsigned char *)&spr_dst_col },
    { 0x681B, 2, 0, (unsigned char *)&spr_dst_row },
    { 0x681D, 2, 0, (unsigned char *)&spr_skip_rows },
    { 0x681F, 2, 0, (unsigned char *)&spr_skip_cols },
    { 0x6821, 2, 0, (unsigned char *)&spr_col },
    { 0x6823, 2, 0, (unsigned char *)&spr_row },
    { 0x6825, 2, 0, (unsigned char *)&blit_desc },
    { 0x6827, 2, 0, (unsigned char *)&blit_src_seg },
    { 0x6829, 2, 0, (unsigned char *)&blit_mask_off },
    { 0x682B, 2, 0, (unsigned char *)&blit_mask_seg },
    { 0x682D, 2, 0, (unsigned char *)&blit_dst_off },
    { 0x682F, 2, 0, (unsigned char *)&blit_dst_seg },
    { 0x6831, 2, 0, (unsigned char *)&blit_src_stride },
    { 0x6833, 2, 0, (unsigned char *)&blit_dst_stride },
    { 0x6835, 2, 0, (unsigned char *)&blit_width },
    { 0x6837, 2, 0, (unsigned char *)&blit_rows },
    { 0x6839, 1, 0, (unsigned char *)&sprites_data_6839 },
    { 0x683A, 1, 0, (unsigned char *)&blit_mode },
    { 0x683B, 1, 0, (unsigned char *)&blit_shift },
    { 0x683C, 2, 0, (unsigned char *)&blit_clip_flags },
    { 0x683E, 2, 0, (unsigned char *)&snd_disabled },
    { 0x6840, 24, 0, (unsigned char *)&sound_menu_title_str },
    { 0x6858, 68, 0, (unsigned char *)&sound_menu_dev_strs },
    { 0x689C, 2, 0, (unsigned char *)&sound_dev },
    { 0x689E, 4, 0, (unsigned char *)&sound_menu_dev_shown },
    { 0x68A2, 2, 0, (unsigned char *)&text_font },
    { 0x68A4, 2, 0, (unsigned char *)&text_font_seg },
    { 0x68A6, 8, 0, (unsigned char *)&text_fg_planes },
    { 0x68AE, 8, 0, (unsigned char *)&text_bg_planes },
    { 0x68B6, 128, 0, (unsigned char *)&text_glyph_buf },
    { 0x6936, 2, 0, (unsigned char *)&text_win_x0 },
    { 0x6938, 2, 0, (unsigned char *)&text_win_y0 },
    { 0x693A, 2, 0, (unsigned char *)&text_win_x1 },
    { 0x693C, 2, 0, (unsigned char *)&text_win_y1 },
    { 0x693E, 2, 0, (unsigned char *)&text_line_h },
    { 0x6940, 2, 0, (unsigned char *)&text_page },
    { 0x6942, 2, 0, (unsigned char *)&text_x },
    { 0x6944, 2, 0, (unsigned char *)&text_y },
    { 0x6946, 12, 0, (unsigned char *)&text_color_fns },
    { 0x6952, 12, 0, (unsigned char *)&text_char_fns },
    { 0x695E, 24, 0, (unsigned char *)&page_blit_req },
    { 0x6976, 12, 0, (unsigned char *)&vsync_wait_jt },
};
const int asm_dg_nmap = 188;
