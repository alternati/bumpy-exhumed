/* blitstub.c: BLITSTUB.ASM (CODE_TEXT, segment 0000h, offsets 93B8h-9433h) as readable C:
   the translation (asm2c's src/port/x86/blitstub.c, now gone) replaced by hand-written C; the
   module is out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   Eleven near, C-callable stubs for far entries of the page blits (GFXBLTPM, GFXBLTPP in CODE_GFX,
   0AB9h) and of SPRITES (CODE_SPRITES, 0CECh). Three shapes:
     - a far pointer argument passed on in DX:AX (blit_page_to_mem, blit_page_to_page,
       blit_desc_draw): push bp / mov bp,sp / load DX:AX / pop bp / call far / ret;
     - BP set up so the far routine reads the C arguments at [bp+4] (the rest):
       push bp / mov bp,sp / call far / pop bp / ret;
     - no arguments (flip_table_init): call far / ret.
   Every far call pushes CS (0000h + load segment) and the original's return offset, so the
   emulated stack bytes are those of the original. No flags are changed by the stubs themselves. */
#include <stdint.h>
#include "x86/asmrt.h"

#define BLITSTUB_SEG   ((uint16_t)(0x0000 + PORT_LOAD_SEG))   /* CODE_TEXT, the far calls' CS */
#define GFX_SEG        0x0AB9                                 /* CODE_GFX (GFXBLTPM, GFXBLTPP) */
#define SPRITES_SEG    0x0CEC                                 /* CODE_SPRITES */

/* C stack arguments, from BP after push bp / mov bp,sp */
#define ARG_PTR_OFF    4     /* far pointer: offset word */
#define ARG_PTR_SEG    6     /* far pointer: segment word */

/* the far entries called */
#define FAR_BLIT_PAGE_TO_MEM    ASM_JMP(GFX_SEG, 0x1028)
#define FAR_BLIT_PAGE_TO_PAGE   ASM_JMP(GFX_SEG, 0x126E)
#define FAR_SPRITE_BANK_FIXUP   ASM_JMP(SPRITES_SEG, 0x2CED)
#define FAR_BLIT_DESC_DRAW      ASM_JMP(SPRITES_SEG, 0x2D15)
#define FAR_RECT_SHOW           ASM_JMP(SPRITES_SEG, 0x2D43)
#define FAR_SPRITE_LIST_DRAW    ASM_JMP(SPRITES_SEG, 0x2D6D)
#define FAR_CLIP_RECT_SET       ASM_JMP(SPRITES_SEG, 0x2DA8)
#define FAR_DRAW_PAGE_SET       ASM_JMP(SPRITES_SEG, 0x2DD2)
#define FAR_SPRITE_LIST_PREP    ASM_JMP(SPRITES_SEG, 0x2DED)
#define FAR_FLIP_TABLE_INIT     ASM_JMP(SPRITES_SEG, 0x3137)
#define FAR_SPRITE_DRAW         ASM_JMP(SPRITES_SEG, 0x31B7)

/* the return offsets of the far calls (the byte after each call far) */
#define RET_BLIT_PAGE_TO_MEM    0x93C7
#define RET_BLIT_PAGE_TO_PAGE   0x93D7
#define RET_SPRITE_BANK_FIXUP   0x93E0
#define RET_BLIT_DESC_DRAW      0x93F1
#define RET_RECT_SHOW           0x93FA
#define RET_SPRITE_LIST_DRAW    0x9404
#define RET_CLIP_RECT_SET       0x940E
#define RET_DRAW_PAGE_SET       0x9418
#define RET_SPRITE_LIST_PREP    0x9422
#define RET_FLIP_TABLE_INIT     0x9429
#define RET_SPRITE_DRAW         0x9432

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

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* push bp / mov bp,sp / mov dx,[bp+6] / mov ax,[bp+4] / pop bp / call far / ret:
   the far pointer argument passed in DX:AX */
static uint32_t ptr_in_dxax(uint32_t target, uint16_t retip)
{
    uint32_t c;

    push16(BP);
    BP = SP;
    DX = rw(pSS, BP + ARG_PTR_SEG);
    AX = rw(pSS, BP + ARG_PTR_OFF);
    BP = pop16();
    if ((c = asm_callf(target, BLITSTUB_SEG, retip)) != 0) return c;
    return near_return();
}

/* push bp / mov bp,sp / call far / pop bp / ret: the far routine reads the C arguments at [bp+4] */
static uint32_t args_at_bp(uint32_t target, uint16_t retip)
{
    uint32_t c;

    push16(BP);
    BP = SP;
    if ((c = asm_callf(target, BLITSTUB_SEG, retip)) != 0) return c;
    BP = pop16();
    return near_return();
}

/* _blit_page_to_mem (93B8h): blit_page_to_mem(far req) -> GFXBLTPM's far entry, DX:AX = req */
uint32_t blitstub_blit_page_to_mem(void)
{
    return ptr_in_dxax(FAR_BLIT_PAGE_TO_MEM, RET_BLIT_PAGE_TO_MEM);
}

/* _blit_page_to_page (93C8h): blit_page_to_page(far req) -> GFXBLTPP's far entry, DX:AX = req */
uint32_t blitstub_blit_page_to_page(void)
{
    return ptr_in_dxax(FAR_BLIT_PAGE_TO_PAGE, RET_BLIT_PAGE_TO_PAGE);
}

/* _sprite_bank_fixup (93D8h): sprite_bank_fixup(far bank), the pointer read at [bp+4] */
uint32_t blitstub_sprite_bank_fixup(void)
{
    return args_at_bp(FAR_SPRITE_BANK_FIXUP, RET_SPRITE_BANK_FIXUP);
}

/* _blit_desc_draw (93E2h): blit_desc_draw(far desc), DX:AX = desc */
uint32_t blitstub_blit_desc_draw(void)
{
    return ptr_in_dxax(FAR_BLIT_DESC_DRAW, RET_BLIT_DESC_DRAW);
}

/* _rect_show (93F2h): rect_show(four words), read at [bp+4..0Ah] */
uint32_t blitstub_rect_show(void)
{
    return args_at_bp(FAR_RECT_SHOW, RET_RECT_SHOW);
}

/* _sprite_list_draw (93FCh): sprite_list_draw(far list), read at [bp+4] */
uint32_t blitstub_sprite_list_draw(void)
{
    return args_at_bp(FAR_SPRITE_LIST_DRAW, RET_SPRITE_LIST_DRAW);
}

/* _clip_rect_set (9406h): clip_rect_set(left, top, right, bottom), read at [bp+4..0Ah] */
uint32_t blitstub_clip_rect_set(void)
{
    return args_at_bp(FAR_CLIP_RECT_SET, RET_CLIP_RECT_SET);
}

/* _draw_page_set (9410h): draw_page_set(n), read at [bp+4] */
uint32_t blitstub_draw_page_set(void)
{
    return args_at_bp(FAR_DRAW_PAGE_SET, RET_DRAW_PAGE_SET);
}

/* _sprite_list_prep (941Ah): sprite_list_prep(far list), read at [bp+4] */
uint32_t blitstub_sprite_list_prep(void)
{
    return args_at_bp(FAR_SPRITE_LIST_PREP, RET_SPRITE_LIST_PREP);
}

/* _flip_table_init (9424h): flip_table_init(), no arguments: call far / ret */
uint32_t blitstub_flip_table_init(void)
{
    uint32_t c;

    if ((c = asm_callf(FAR_FLIP_TABLE_INIT, BLITSTUB_SEG, RET_FLIP_TABLE_INIT)) != 0) return c;
    return near_return();
}

/* _sprite_draw (942Ah): sprite_draw(far sprite), read at [bp+4] */
uint32_t blitstub_sprite_draw(void)
{
    return args_at_bp(FAR_SPRITE_DRAW, RET_SPRITE_DRAW);
}
