/* farstubs.c: FARSTUBS.ASM (segment 0000h, CODE_TEXT, offsets 97A4h-9869h) as readable C, M7
  : the translation (asm2c's src/port/x86/farstubs.c, now gone) replaced by hand-written
   C; the module is out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   Call stubs linked into the C code's _TEXT just before the C library: near entries to the far
   start-up menu (102Ch) and the far vertical-retrace wait (1036h); two far entries, for SNDMENU's
   far segment, to JOYKEY's near keyboard routines; and C-callable near wrappers that load the C's
   stack arguments into registers for GFXTEXT's far text routines (0AB9h): a byte in AL, a word
   in AX or BX, a far pointer in DX:AX.

   Each stub does what the original does to the emulated machine: BP pushed and popped (the stack
   bytes below the return address written as the original writes them), the argument registers
   loaded, the call made through the runtime with the original's return address (CS:IP after the
   call) so the callee sees the same stack, then the near or far return. No flags are changed. */
#include <stdint.h>
#include "x86/asmrt.h"

/* far targets */
#define SNDMENU_SEG                0x102C   /* the text-mode title and sound menu */
#define VSYNC_SEG                  0x1036   /* the vertical-retrace wait */
#define GFX_SEG                    0x0AB9   /* the graphics driver (GFXTEXT) */
#define OFF_SOUND_MENU_FAR         0x0000
#define OFF_VSYNC_WAIT_FAR         0x0000
#define OFF_TEXT_CHAR_W_FAR        0x12B0
#define OFF_TEXT_WIDEST_CHAR_FAR   0x12D5
#define OFF_TEXT_COLORS_SET_FAR    0x1311
#define OFF_FONT_SET_FAR           0x132B
#define OFF_TEXT_X_GET_FAR         0x1355
#define OFF_TEXT_Y_GET_FAR         0x1368
#define OFF_TEXT_RESET_FAR         0x137B
#define OFF_TEXT_PUTC_FAR          0x13BC
#define OFF_TEXT_PRINT_FAR         0x13EC
#define OFF_TEXT_PAGE_SET_FAR      0x1409
#define OFF_TEXT_WINDOW_SET_FAR    0x1422
#define OFF_TEXT_GOTO_FAR          0x1441
#define OFF_TEXT_LINE_H_SET_FAR    0x1458
#define OFF_TEXT_STR_W_FAR         0x146B

/* JOYKEY's near routines, in this segment */
#define OFF_KEY_TEST               0x7ABB
#define OFF_KBD_FLUSH              0x7B01

/* this module's segment (CODE_TEXT) as loaded: the CS of the far calls' return addresses */
#define STUBS_CS                   (uint16_t)(0x0000 + PORT_LOAD_SEG)

/* the return addresses (IP after each call) */
#define RET_SOUND_MENU             0x97A9
#define RET_KEY_TEST               0x97AD
#define RET_KBD_FLUSH              0x97B1
#define RET_TEXT_CHAR_W            0x97BE
#define RET_TEXT_WIDEST_CHAR       0x97C4
#define RET_TEXT_COLORS_SET        0x97D4
#define RET_FONT_SET               0x97E4
#define RET_TEXT_X_GET             0x97EA
#define RET_TEXT_Y_GET             0x97F0
#define RET_TEXT_RESET             0x97F6
#define RET_TEXT_PUTC              0x9803
#define RET_TEXT_PRINT             0x9813
#define RET_TEXT_PAGE_SET          0x9820
#define RET_TEXT_WINDOW_SET        0x9836
#define RET_TEXT_GOTO              0x9846
#define RET_TEXT_LINE_H_SET        0x9853
#define RET_TEXT_STR_W             0x9863
#define RET_VSYNC_WAIT             0x9869

/* stack arguments, as [bp+n] after push bp / mov bp,sp */
#define ARG0                       4
#define ARG1                       6
#define ARG2                       8
#define ARG3                       0x0A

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

/* the frame: push bp, mov bp,sp */
static void frame_enter(void)
{
    push16(BP);
    BP = SP;
}

static uint16_t arg_word(uint16_t n)
{
    return rw(pSS, (uint16_t)(BP + n));
}

static uint8_t arg_byte(uint16_t n)
{
    return rb(pSS, (uint16_t)(BP + n));
}

/* call far seg:off (returning to STUBS_CS:retip), then ret */
static uint32_t call_far_ret(uint16_t seg, uint16_t off, uint16_t retip)
{
    uint32_t c;

    if ((c = asm_callf(ASM_JMP(seg, off), STUBS_CS, retip)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* pop bp, call far seg:off, ret */
static uint32_t leave_call_far(uint16_t seg, uint16_t off, uint16_t retip)
{
    BP = pop16();
    return call_far_ret(seg, off, retip);
}

/* near call to a routine of this segment (returning to retip), then retf */
static uint32_t call_near_retf(uint16_t off, uint16_t retip)
{
    uint32_t c;

    if ((c = asm_call(ASM_JMP(0x0000, off), retip)) != 0) return c;
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _sound_menu (97A4h): no arguments; SNDMENU's _sound_menu_far */
uint32_t fars_sound_menu(void)
{
    return call_far_ret(SNDMENU_SEG, OFF_SOUND_MENU_FAR, RET_SOUND_MENU);
}

/* _key_test_far (97AAh): far entry; near call to JOYKEY's _key_test (AL = scan code), then retf */
uint32_t fars_key_test_far(void)
{
    return call_near_retf(OFF_KEY_TEST, RET_KEY_TEST);
}

/* _kbd_flush_far (97AEh): far entry; near call to JOYKEY's _kbd_flush, then retf */
uint32_t fars_kbd_flush_far(void)
{
    return call_near_retf(OFF_KBD_FLUSH, RET_KBD_FLUSH);
}

/* _text_char_w (97B2h): AL = the character (AH kept); _text_char_w_far */
uint32_t fars_text_char_w(void)
{
    frame_enter();
    AL = arg_byte(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_CHAR_W_FAR, RET_TEXT_CHAR_W);
}

/* _text_widest_char (97BFh): no arguments, no frame; _text_widest_char_far */
uint32_t fars_text_widest_char(void)
{
    return call_far_ret(GFX_SEG, OFF_TEXT_WIDEST_CHAR_FAR, RET_TEXT_WIDEST_CHAR);
}

/* _text_colors_set (97C5h): AX = foreground, DX = background; _text_colors_set_far */
uint32_t fars_text_colors_set(void)
{
    frame_enter();
    AX = arg_word(ARG0);
    DX = arg_word(ARG1);
    return leave_call_far(GFX_SEG, OFF_TEXT_COLORS_SET_FAR, RET_TEXT_COLORS_SET);
}

/* _font_set (97D5h): DX:AX = the far pointer to the font; _font_set_far */
uint32_t fars_font_set(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_FONT_SET_FAR, RET_FONT_SET);
}

/* _text_x_get (97E5h): no arguments, no frame; _text_x_get_far */
uint32_t fars_text_x_get(void)
{
    return call_far_ret(GFX_SEG, OFF_TEXT_X_GET_FAR, RET_TEXT_X_GET);
}

/* _text_y_get (97EBh): no arguments, no frame; _text_y_get_far */
uint32_t fars_text_y_get(void)
{
    return call_far_ret(GFX_SEG, OFF_TEXT_Y_GET_FAR, RET_TEXT_Y_GET);
}

/* _text_reset (97F1h): no arguments, no frame; _text_reset_far */
uint32_t fars_text_reset(void)
{
    return call_far_ret(GFX_SEG, OFF_TEXT_RESET_FAR, RET_TEXT_RESET);
}

/* _text_putc (97F7h): AL = the character (AH kept); _text_putc_far */
uint32_t fars_text_putc(void)
{
    frame_enter();
    AL = arg_byte(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_PUTC_FAR, RET_TEXT_PUTC);
}

/* _text_print (9804h): DX:AX = the far pointer to the string; _text_print_far */
uint32_t fars_text_print(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_PRINT_FAR, RET_TEXT_PRINT);
}

/* _text_page_set (9814h): BX = the page, 0 or 1; _text_page_set_far */
uint32_t fars_text_page_set(void)
{
    frame_enter();
    BX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_PAGE_SET_FAR, RET_TEXT_PAGE_SET);
}

/* _text_window_set (9821h): AX = left, BX = top, CX = right, DX = bottom; _text_window_set_far */
uint32_t fars_text_window_set(void)
{
    frame_enter();
    AX = arg_word(ARG0);
    BX = arg_word(ARG1);
    CX = arg_word(ARG2);
    DX = arg_word(ARG3);
    return leave_call_far(GFX_SEG, OFF_TEXT_WINDOW_SET_FAR, RET_TEXT_WINDOW_SET);
}

/* _text_goto (9837h): AX = x, DX = y; _text_goto_far */
uint32_t fars_text_goto(void)
{
    frame_enter();
    AX = arg_word(ARG0);
    DX = arg_word(ARG1);
    return leave_call_far(GFX_SEG, OFF_TEXT_GOTO_FAR, RET_TEXT_GOTO);
}

/* _text_line_h_set (9847h): AL = the line height (AH kept); _text_line_h_set_far */
uint32_t fars_text_line_h_set(void)
{
    frame_enter();
    AL = arg_byte(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_LINE_H_SET_FAR, RET_TEXT_LINE_H_SET);
}

/* _text_str_w (9854h): DX:AX = the far pointer to the string; _text_str_w_far */
uint32_t fars_text_str_w(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_TEXT_STR_W_FAR, RET_TEXT_STR_W);
}

/* _vsync_wait (9864h): no arguments; VSYNC's _vsync_wait_far */
uint32_t fars_vsync_wait(void)
{
    return call_far_ret(VSYNC_SEG, OFF_VSYNC_WAIT_FAR, RET_VSYNC_WAIT);
}
