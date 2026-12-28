/* gfxstubs.c: GFXSTUBS.ASM (segment 0000h, CODE_TEXT, offsets 7B4Ah-7C01h) as readable C, M7
  : the translation (asm2c's src/port/x86/gfxstubs.c, now gone) replaced by hand-written
   C; the module is out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   C-callable near stubs for the far entries of the graphics driver (segment 0AB9h) and of the
   unpacker (0C28h): the C's stack arguments loaded into registers, then a far call; and two far
   entries, _key_test_retf and _kbd_flush_retf, to JOYKEY's near keyboard routines.

   Each stub does what the original does to the emulated machine: BP pushed and popped (the stack
   bytes below the return address written as the original writes them), the argument registers
   loaded, the far call made through the runtime with the original's return address (CS:IP after
   the call) so the callee sees the same stack, then the near return. No flags are changed. */
#include <stdint.h>
#include "x86/asmrt.h"

/* far targets */
#define GFX_SEG                    0x0AB9   /* the graphics driver */
#define UNPACK_SEG                 0x0C28   /* the unpacker */
#define OFF_RECT_FILL_FAR          0x0179
#define OFF_GFX_NOP_FAR            0x01C0
#define OFF_RECT_QUEUE_CLEAR_FAR   0x01C1
#define OFF_PALETTE_STORE_FAR      0x01E1
#define OFF_GFX_MODE_SET_FAR       0x01FF
#define OFF_PALETTE_TABLE_SET_FAR  0x021B
#define OFF_SCREEN_PAGES_INIT_FAR  0x0232
#define OFF_PALETTE_APPLY_FAR      0x02B1
#define OFF_VIDEO_MENU_FAR         0x02CE
#define OFF_PAGE_FLIP_FAR          0x0351
#define OFF_RECT_QUEUE_ADD_FAR     0x0384
#define OFF_UNPACK_CHUNKS_FAR      0x0000

/* JOYKEY's near routines, in this segment */
#define OFF_KEY_TEST               0x7ABB
#define OFF_KBD_FLUSH              0x7B01

/* this module's segment (CODE_TEXT) as loaded: the CS of the far calls' return addresses */
#define STUBS_CS                   (uint16_t)(0x0000 + PORT_LOAD_SEG)

/* the return addresses (IP after each call) */
#define RET_RECT_FILL              0x7B59
#define RET_UNPACK_CHUNKS          0x7B75
#define RET_GFX_NOP                0x7B85
#define RET_RECT_QUEUE_CLEAR       0x7B92
#define RET_PALETTE_STORE          0x7BA5
#define RET_GFX_MODE_SET           0x7BAC
#define RET_PALETTE_TABLE_SET      0x7BBC
#define RET_SCREEN_PAGES_INIT      0x7BC9
#define RET_PALETTE_APPLY          0x7BD6
#define RET_VIDEO_MENU             0x7BDC
#define RET_PAGE_FLIP              0x7BE9
#define RET_RECT_QUEUE_ADD         0x7BF9
#define RET_KEY_TEST               0x7BFD
#define RET_KBD_FLUSH              0x7C01

/* stack arguments, as [bp+n] after push bp / mov bp,sp */
#define ARG0                       4
#define ARG1                       6
#define ARG2                       8
#define ARG3                       0x0A
#define ARG4                       0x0C
#define ARG5                       0x0E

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

/* the frame: push bp, mov bp,sp (the argument at [bp+n] is then at SP+n) */
static void frame_enter(void)
{
    push16(BP);
    BP = SP;
}

static uint16_t arg_word(uint16_t n)
{
    return rw(pSS, (uint16_t)(BP + n));
}

/* pop bp, call far seg:off (returning to STUBS_CS:retip), ret */
static uint32_t leave_call_far(uint16_t seg, uint16_t off, uint16_t retip)
{
    uint32_t c;

    BP = pop16();
    if ((c = asm_callf(ASM_JMP(seg, off), STUBS_CS, retip)) != 0) return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _rect_fill (7B4Ah): DX:AX = the far pointer to the blit request; _rect_fill_far */
uint32_t gfxs_rect_fill(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_RECT_FILL_FAR, RET_RECT_FILL);
}

/* _unpack_chunks (7B5Ah): DI:SI = the buffer, BX:AX = the packed length, DX:CX = the buffer
   capacity; UNPACK's _unpack_chunks_far */
uint32_t gfxs_unpack_chunks(void)
{
    frame_enter();
    DI = arg_word(ARG1);
    SI = arg_word(ARG0);
    BX = arg_word(ARG3);
    AX = arg_word(ARG2);
    DX = arg_word(ARG5);
    CX = arg_word(ARG4);
    return leave_call_far(UNPACK_SEG, OFF_UNPACK_CHUNKS_FAR, RET_UNPACK_CHUNKS);
}

/* _gfx_nop (7B76h): DX:AX = the argument; _gfx_nop_far */
uint32_t gfxs_gfx_nop(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_GFX_NOP_FAR, RET_GFX_NOP);
}

/* _rect_queue_clear (7B86h): BX = n; _rect_queue_clear_far */
uint32_t gfxs_rect_queue_clear(void)
{
    frame_enter();
    BX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_RECT_QUEUE_CLEAR_FAR, RET_RECT_QUEUE_CLEAR);
}

/* _palette_store (7B93h): DX:AX = the far pointer, BX = n; _palette_store_far. (The second ret
   at 7BA6h is never reached and has no entry.) */
uint32_t gfxs_palette_store(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    BX = arg_word(ARG2);
    return leave_call_far(GFX_SEG, OFF_PALETTE_STORE_FAR, RET_PALETTE_STORE);
}

/* _gfx_mode_set (7BA7h): no arguments, no frame; _gfx_mode_set_far */
uint32_t gfxs_gfx_mode_set(void)
{
    uint32_t c;

    if ((c = asm_callf(ASM_JMP(GFX_SEG, OFF_GFX_MODE_SET_FAR), STUBS_CS, RET_GFX_MODE_SET)) != 0)
        return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _palette_table_set (7BADh): DX:AX = the table; _palette_table_set_far */
uint32_t gfxs_palette_table_set(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_PALETTE_TABLE_SET_FAR, RET_PALETTE_TABLE_SET);
}

/* _screen_pages_init (7BBDh): CL = the argument's low byte (CH kept); _screen_pages_init_far */
uint32_t gfxs_screen_pages_init(void)
{
    frame_enter();
    CL = rb(pSS, (uint16_t)(BP + ARG0));
    return leave_call_far(GFX_SEG, OFF_SCREEN_PAGES_INIT_FAR, RET_SCREEN_PAGES_INIT);
}

/* _palette_apply (7BCAh): BX = n; _palette_apply_far */
uint32_t gfxs_palette_apply(void)
{
    frame_enter();
    BX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_PALETTE_APPLY_FAR, RET_PALETTE_APPLY);
}

/* _video_menu (7BD7h): no arguments, no frame; _video_menu_far */
uint32_t gfxs_video_menu(void)
{
    uint32_t c;

    if ((c = asm_callf(ASM_JMP(GFX_SEG, OFF_VIDEO_MENU_FAR), STUBS_CS, RET_VIDEO_MENU)) != 0)
        return c;
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _page_flip (7BDDh): BX = the page; _page_flip_far */
uint32_t gfxs_page_flip(void)
{
    frame_enter();
    BX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_PAGE_FLIP_FAR, RET_PAGE_FLIP);
}

/* _rect_queue_add (7BEAh): DX:AX = the far pointer to the rectangle; _rect_queue_add_far */
uint32_t gfxs_rect_queue_add(void)
{
    frame_enter();
    DX = arg_word(ARG1);
    AX = arg_word(ARG0);
    return leave_call_far(GFX_SEG, OFF_RECT_QUEUE_ADD_FAR, RET_RECT_QUEUE_ADD);
}

/* _key_test_retf (7BFAh): far entry; near call to JOYKEY's _key_test, then retf */
uint32_t gfxs_key_test_retf(void)
{
    uint32_t c;

    if ((c = asm_call(ASM_JMP(0x0000, OFF_KEY_TEST), RET_KEY_TEST)) != 0) return c;
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* _kbd_flush_retf (7BFEh): far entry; near call to JOYKEY's _kbd_flush, then retf */
uint32_t gfxs_kbd_flush_retf(void)
{
    uint32_t c;

    if ((c = asm_call(ASM_JMP(0x0000, OFF_KBD_FLUSH), RET_KBD_FLUSH)) != 0) return c;
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
