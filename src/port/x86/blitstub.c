/* blitstub.c: replaces src/gfx/BLITSTUB.ASM (BLITSTUB, 93B8..9434 of its
   segment). Written by tools/asm2c.py from the assembly and the bytes it assembles to; do not
   edit by hand: change the tool, or its OVERRIDES, and run it again. Each instruction is the
   C below its source line; the comments before a routine are the .ASM file's. */
#include "x86/asmrt.h"

static int asm_jcc(uint8_t op)
{
    switch (op & 0x0F) {
    case 0x0: return OF; case 0x1: return !OF; case 0x2: return CF; case 0x3: return !CF;
    case 0x4: return ZF; case 0x5: return !ZF; case 0x6: return CF || ZF; case 0x7: return !CF && !ZF;
    case 0x8: return SF; case 0x9: return !SF; case 0xC: return SF != OF; case 0xD: return SF == OF;
    case 0xE: return ZF || SF != OF; case 0xF: return !ZF && SF == OF;
    default: port_halt("a patched jump on the parity flag");
    }
}

uint32_t asm_mod_BLITSTUB(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x93B8: goto L93B8;
    case 0x93B9: goto L93B9;
    case 0x93BB: goto L93BB;
    case 0x93BE: goto L93BE;
    case 0x93C1: goto L93C1;
    case 0x93C2: goto L93C2;
    case 0x93C7: goto L93C7;
    case 0x93C8: goto L93C8;
    case 0x93C9: goto L93C9;
    case 0x93CB: goto L93CB;
    case 0x93CE: goto L93CE;
    case 0x93D1: goto L93D1;
    case 0x93D2: goto L93D2;
    case 0x93D7: goto L93D7;
    case 0x93D8: goto L93D8;
    case 0x93D9: goto L93D9;
    case 0x93DB: goto L93DB;
    case 0x93E0: goto L93E0;
    case 0x93E1: goto L93E1;
    case 0x93E2: goto L93E2;
    case 0x93E3: goto L93E3;
    case 0x93E5: goto L93E5;
    case 0x93E8: goto L93E8;
    case 0x93EB: goto L93EB;
    case 0x93EC: goto L93EC;
    case 0x93F1: goto L93F1;
    case 0x93F2: goto L93F2;
    case 0x93F3: goto L93F3;
    case 0x93F5: goto L93F5;
    case 0x93FA: goto L93FA;
    case 0x93FB: goto L93FB;
    case 0x93FC: goto L93FC;
    case 0x93FD: goto L93FD;
    case 0x93FF: goto L93FF;
    case 0x9404: goto L9404;
    case 0x9405: goto L9405;
    case 0x9406: goto L9406;
    case 0x9407: goto L9407;
    case 0x9409: goto L9409;
    case 0x940E: goto L940E;
    case 0x940F: goto L940F;
    case 0x9410: goto L9410;
    case 0x9411: goto L9411;
    case 0x9413: goto L9413;
    case 0x9418: goto L9418;
    case 0x9419: goto L9419;
    case 0x941A: goto L941A;
    case 0x941B: goto L941B;
    case 0x941D: goto L941D;
    case 0x9422: goto L9422;
    case 0x9423: goto L9423;
    case 0x9424: goto L9424;
    case 0x9429: goto L9429;
    case 0x942A: goto L942A;
    case 0x942B: goto L942B;
    case 0x942D: goto L942D;
    case 0x9432: goto L9432;
    case 0x9433: goto L9433;
    default: asm_bad_entry("BLITSTUB.ASM", entry);
    }

    /* stack arguments of _blit_page_to_mem */
L93B8: /* _blit_page_to_mem */
    /* 93B8  push	bp */
    push16(BP);
L93B9:
    /* 93B9  mov	bp,sp */
    BP = SP;
L93BB:
    /* 93BB  mov	dx,[bp+a_req+2] */
    DX = rw(pSS, BP + 0x6);
L93BE:
    /* 93BE  mov	ax,[bp+a_req] */
    AX = rw(pSS, BP + 0x4);
L93C1:
    /* 93C1  pop	bp */
    BP = pop16();
L93C2:
    /* 93C2  call	_blit_page_to_mem_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1028), 0x0000 + PORT_LOAD_SEG, 0x93C7)) != 0) return c;
L93C7:
    /* 93C7  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _blit_page_to_page */
L93C8: /* _blit_page_to_page */
    /* 93C8  push	bp */
    push16(BP);
L93C9:
    /* 93C9  mov	bp,sp */
    BP = SP;
L93CB:
    /* 93CB  mov	dx,[bp+a_req+2] */
    DX = rw(pSS, BP + 0x6);
L93CE:
    /* 93CE  mov	ax,[bp+a_req] */
    AX = rw(pSS, BP + 0x4);
L93D1:
    /* 93D1  pop	bp */
    BP = pop16();
L93D2:
    /* 93D2  call	_blit_page_to_page_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x126E), 0x0000 + PORT_LOAD_SEG, 0x93D7)) != 0) return c;
L93D7:
    /* 93D7  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L93D8: /* _sprite_bank_fixup */
    /* 93D8  push	bp */
    push16(BP);
L93D9:
    /* 93D9  mov	bp,sp */
    BP = SP;
L93DB:
    /* 93DB  call	_sprite_bank_fixup_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2CED), 0x0000 + PORT_LOAD_SEG, 0x93E0)) != 0) return c;
L93E0:
    /* 93E0  pop	bp */
    BP = pop16();
L93E1:
    /* 93E1  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _blit_desc_draw */
L93E2: /* _blit_desc_draw */
    /* 93E2  push	bp */
    push16(BP);
L93E3:
    /* 93E3  mov	bp,sp */
    BP = SP;
L93E5:
    /* 93E5  mov	dx,[bp+a_desc+2] */
    DX = rw(pSS, BP + 0x6);
L93E8:
    /* 93E8  mov	ax,[bp+a_desc] */
    AX = rw(pSS, BP + 0x4);
L93EB:
    /* 93EB  pop	bp */
    BP = pop16();
L93EC:
    /* 93EC  call	_blit_desc_draw_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2D15), 0x0000 + PORT_LOAD_SEG, 0x93F1)) != 0) return c;
L93F1:
    /* 93F1  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L93F2: /* _rect_show */
    /* 93F2  push	bp */
    push16(BP);
L93F3:
    /* 93F3  mov	bp,sp */
    BP = SP;
L93F5:
    /* 93F5  call	_rect_show_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2D43), 0x0000 + PORT_LOAD_SEG, 0x93FA)) != 0) return c;
L93FA:
    /* 93FA  pop	bp */
    BP = pop16();
L93FB:
    /* 93FB  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L93FC: /* _sprite_list_draw */
    /* 93FC  push	bp */
    push16(BP);
L93FD:
    /* 93FD  mov	bp,sp */
    BP = SP;
L93FF:
    /* 93FF  call	_sprite_list_draw_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2D6D), 0x0000 + PORT_LOAD_SEG, 0x9404)) != 0) return c;
L9404:
    /* 9404  pop	bp */
    BP = pop16();
L9405:
    /* 9405  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9406: /* _clip_rect_set */
    /* 9406  push	bp */
    push16(BP);
L9407:
    /* 9407  mov	bp,sp */
    BP = SP;
L9409:
    /* 9409  call	_clip_rect_set_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2DA8), 0x0000 + PORT_LOAD_SEG, 0x940E)) != 0) return c;
L940E:
    /* 940E  pop	bp */
    BP = pop16();
L940F:
    /* 940F  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9410: /* _draw_page_set */
    /* 9410  push	bp */
    push16(BP);
L9411:
    /* 9411  mov	bp,sp */
    BP = SP;
L9413:
    /* 9413  call	_draw_page_set_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2DD2), 0x0000 + PORT_LOAD_SEG, 0x9418)) != 0) return c;
L9418:
    /* 9418  pop	bp */
    BP = pop16();
L9419:
    /* 9419  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L941A: /* _sprite_list_prep */
    /* 941A  push	bp */
    push16(BP);
L941B:
    /* 941B  mov	bp,sp */
    BP = SP;
L941D:
    /* 941D  call	_sprite_list_prep_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2DED), 0x0000 + PORT_LOAD_SEG, 0x9422)) != 0) return c;
L9422:
    /* 9422  pop	bp */
    BP = pop16();
L9423:
    /* 9423  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9424: /* _flip_table_init */
    /* 9424  call	_flip_table_init_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x3137), 0x0000 + PORT_LOAD_SEG, 0x9429)) != 0) return c;
L9429:
    /* 9429  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L942A: /* _sprite_draw */
    /* 942A  push	bp */
    push16(BP);
L942B:
    /* 942B  mov	bp,sp */
    BP = SP;
L942D:
    /* 942D  call	_sprite_draw_far */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x31B7), 0x0000 + PORT_LOAD_SEG, 0x9432)) != 0) return c;
L9432:
    /* 9432  pop	bp */
    BP = pop16();
L9433:
    /* 9433  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
