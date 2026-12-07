/* gfxstubs.c: replaces src/sys/GFXSTUBS.ASM (GFXSTUBS, 7B4A..7C02 of its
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

uint32_t asm_mod_GFXSTUBS(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x7B4A: goto L7B4A;
    case 0x7B4B: goto L7B4B;
    case 0x7B4D: goto L7B4D;
    case 0x7B50: goto L7B50;
    case 0x7B53: goto L7B53;
    case 0x7B54: goto L7B54;
    case 0x7B59: goto L7B59;
    case 0x7B5A: goto L7B5A;
    case 0x7B5B: goto L7B5B;
    case 0x7B5D: goto L7B5D;
    case 0x7B60: goto L7B60;
    case 0x7B63: goto L7B63;
    case 0x7B66: goto L7B66;
    case 0x7B69: goto L7B69;
    case 0x7B6C: goto L7B6C;
    case 0x7B6F: goto L7B6F;
    case 0x7B70: goto L7B70;
    case 0x7B75: goto L7B75;
    case 0x7B76: goto L7B76;
    case 0x7B77: goto L7B77;
    case 0x7B79: goto L7B79;
    case 0x7B7C: goto L7B7C;
    case 0x7B7F: goto L7B7F;
    case 0x7B80: goto L7B80;
    case 0x7B85: goto L7B85;
    case 0x7B86: goto L7B86;
    case 0x7B87: goto L7B87;
    case 0x7B89: goto L7B89;
    case 0x7B8C: goto L7B8C;
    case 0x7B8D: goto L7B8D;
    case 0x7B92: goto L7B92;
    case 0x7B93: goto L7B93;
    case 0x7B94: goto L7B94;
    case 0x7B96: goto L7B96;
    case 0x7B99: goto L7B99;
    case 0x7B9C: goto L7B9C;
    case 0x7B9F: goto L7B9F;
    case 0x7BA0: goto L7BA0;
    case 0x7BA5: goto L7BA5;
    case 0x7BA6: goto L7BA6;
    case 0x7BA7: goto L7BA7;
    case 0x7BAC: goto L7BAC;
    case 0x7BAD: goto L7BAD;
    case 0x7BAE: goto L7BAE;
    case 0x7BB0: goto L7BB0;
    case 0x7BB3: goto L7BB3;
    case 0x7BB6: goto L7BB6;
    case 0x7BB7: goto L7BB7;
    case 0x7BBC: goto L7BBC;
    case 0x7BBD: goto L7BBD;
    case 0x7BBE: goto L7BBE;
    case 0x7BC0: goto L7BC0;
    case 0x7BC3: goto L7BC3;
    case 0x7BC4: goto L7BC4;
    case 0x7BC9: goto L7BC9;
    case 0x7BCA: goto L7BCA;
    case 0x7BCB: goto L7BCB;
    case 0x7BCD: goto L7BCD;
    case 0x7BD0: goto L7BD0;
    case 0x7BD1: goto L7BD1;
    case 0x7BD6: goto L7BD6;
    case 0x7BD7: goto L7BD7;
    case 0x7BDC: goto L7BDC;
    case 0x7BDD: goto L7BDD;
    case 0x7BDE: goto L7BDE;
    case 0x7BE0: goto L7BE0;
    case 0x7BE3: goto L7BE3;
    case 0x7BE4: goto L7BE4;
    case 0x7BE9: goto L7BE9;
    case 0x7BEA: goto L7BEA;
    case 0x7BEB: goto L7BEB;
    case 0x7BED: goto L7BED;
    case 0x7BF0: goto L7BF0;
    case 0x7BF3: goto L7BF3;
    case 0x7BF4: goto L7BF4;
    case 0x7BF9: goto L7BF9;
    case 0x7BFA: goto L7BFA;
    case 0x7BFD: goto L7BFD;
    case 0x7BFE: goto L7BFE;
    case 0x7C01: goto L7C01;
    default: asm_bad_entry("GFXSTUBS.ASM", entry);
    }

    /* stack arguments of _rect_fill */
L7B4A: /* _rect_fill */
    /* 7B4A  push	bp */
    push16(BP);
L7B4B:
    /* 7B4B  mov	bp,sp */
    BP = SP;
L7B4D:
    /* 7B4D  mov	dx,[bp+a_req+2] */
    DX = rw(pSS, BP + 0x6);
L7B50:
    /* 7B50  mov	ax,[bp+a_req] */
    AX = rw(pSS, BP + 0x4);
L7B53:
    /* 7B53  pop	bp */
    BP = pop16();
L7B54:
    /* 7B54  call	far ptr _rect_fill_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0179), 0x0000 + PORT_LOAD_SEG, 0x7B59)) != 0) return c;
L7B59:
    /* 7B59  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _unpack_chunks */
L7B5A: /* _unpack_chunks */
    /* 7B5A  push	bp */
    push16(BP);
L7B5B:
    /* 7B5B  mov	bp,sp */
    BP = SP;
L7B5D:
    /* 7B5D  mov	di,[bp+a_buf+2] */
    DI = rw(pSS, BP + 0x6);
L7B60:
    /* 7B60  mov	si,[bp+a_buf] */
    SI = rw(pSS, BP + 0x4);
L7B63:
    /* 7B63  mov	bx,[bp+a_len+2] */
    BX = rw(pSS, BP + 0xA);
L7B66:
    /* 7B66  mov	ax,[bp+a_len] */
    AX = rw(pSS, BP + 0x8);
L7B69:
    /* 7B69  mov	dx,[bp+a_size+2] */
    DX = rw(pSS, BP + 0xE);
L7B6C:
    /* 7B6C  mov	cx,[bp+a_size] */
    CX = rw(pSS, BP + 0xC);
L7B6F:
    /* 7B6F  pop	bp */
    BP = pop16();
L7B70:
    /* 7B70  call	far ptr _unpack_chunks_far */
    if ((c = asm_callf(ASM_JMP(0x0C28, 0x0000), 0x0000 + PORT_LOAD_SEG, 0x7B75)) != 0) return c;
L7B75:
    /* 7B75  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7B76: /* _gfx_nop */
    /* 7B76  push	bp */
    push16(BP);
L7B77:
    /* 7B77  mov	bp,sp */
    BP = SP;
L7B79:
    /* 7B79  mov	dx,[bp+6] */
    DX = rw(pSS, BP + 0x6);
L7B7C:
    /* 7B7C  mov	ax,[bp+4] */
    AX = rw(pSS, BP + 0x4);
L7B7F:
    /* 7B7F  pop	bp */
    BP = pop16();
L7B80:
    /* 7B80  call	far ptr _gfx_nop_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x01C0), 0x0000 + PORT_LOAD_SEG, 0x7B85)) != 0) return c;
L7B85:
    /* 7B85  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _rect_queue_clear */
L7B86: /* _rect_queue_clear */
    /* 7B86  push	bp */
    push16(BP);
L7B87:
    /* 7B87  mov	bp,sp */
    BP = SP;
L7B89:
    /* 7B89  mov	bx,[bp+a_n] */
    BX = rw(pSS, BP + 0x4);
L7B8C:
    /* 7B8C  pop	bp */
    BP = pop16();
L7B8D:
    /* 7B8D  call	far ptr _rect_queue_clear_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x01C1), 0x0000 + PORT_LOAD_SEG, 0x7B92)) != 0) return c;
L7B92:
    /* 7B92  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _palette_store */
L7B93: /* _palette_store */
    /* 7B93  push	bp */
    push16(BP);
L7B94:
    /* 7B94  mov	bp,sp */
    BP = SP;
L7B96:
    /* 7B96  mov	dx,[bp+a_pal+2] */
    DX = rw(pSS, BP + 0x6);
L7B99:
    /* 7B99  mov	ax,[bp+a_pal] */
    AX = rw(pSS, BP + 0x4);
L7B9C:
    /* 7B9C  mov	bx,[bp+a_n] */
    BX = rw(pSS, BP + 0x8);
L7B9F:
    /* 7B9F  pop	bp */
    BP = pop16();
L7BA0:
    /* 7BA0  call	far ptr _palette_store_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x01E1), 0x0000 + PORT_LOAD_SEG, 0x7BA5)) != 0) return c;
L7BA5:
    /* 7BA5  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7BA6:
    /* 7BA6  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7BA7: /* _gfx_mode_set */
    /* 7BA7  call	far ptr _gfx_mode_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x01FF), 0x0000 + PORT_LOAD_SEG, 0x7BAC)) != 0) return c;
L7BAC:
    /* 7BAC  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _palette_table_set */
L7BAD: /* _palette_table_set */
    /* 7BAD  push	bp */
    push16(BP);
L7BAE:
    /* 7BAE  mov	bp,sp */
    BP = SP;
L7BB0:
    /* 7BB0  mov	dx,[bp+a_table+2] */
    DX = rw(pSS, BP + 0x6);
L7BB3:
    /* 7BB3  mov	ax,[bp+a_table] */
    AX = rw(pSS, BP + 0x4);
L7BB6:
    /* 7BB6  pop	bp */
    BP = pop16();
L7BB7:
    /* 7BB7  call	far ptr _palette_table_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x021B), 0x0000 + PORT_LOAD_SEG, 0x7BBC)) != 0) return c;
L7BBC:
    /* 7BBC  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _screen_pages_init */
L7BBD: /* _screen_pages_init */
    /* 7BBD  push	bp */
    push16(BP);
L7BBE:
    /* 7BBE  mov	bp,sp */
    BP = SP;
L7BC0:
    /* 7BC0  mov	cl,[bp+a_n] */
    CL = rb(pSS, BP + 0x4);
L7BC3:
    /* 7BC3  pop	bp */
    BP = pop16();
L7BC4:
    /* 7BC4  call	far ptr _screen_pages_init_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0232), 0x0000 + PORT_LOAD_SEG, 0x7BC9)) != 0) return c;
L7BC9:
    /* 7BC9  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _palette_apply */
L7BCA: /* _palette_apply */
    /* 7BCA  push	bp */
    push16(BP);
L7BCB:
    /* 7BCB  mov	bp,sp */
    BP = SP;
L7BCD:
    /* 7BCD  mov	bx,[bp+a_n] */
    BX = rw(pSS, BP + 0x4);
L7BD0:
    /* 7BD0  pop	bp */
    BP = pop16();
L7BD1:
    /* 7BD1  call	far ptr _palette_apply_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x02B1), 0x0000 + PORT_LOAD_SEG, 0x7BD6)) != 0) return c;
L7BD6:
    /* 7BD6  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7BD7: /* _video_menu */
    /* 7BD7  call	far ptr _video_menu_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x02CE), 0x0000 + PORT_LOAD_SEG, 0x7BDC)) != 0) return c;
L7BDC:
    /* 7BDC  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _page_flip */
L7BDD: /* _page_flip */
    /* 7BDD  push	bp */
    push16(BP);
L7BDE:
    /* 7BDE  mov	bp,sp */
    BP = SP;
L7BE0:
    /* 7BE0  mov	bx,[bp+a_n] */
    BX = rw(pSS, BP + 0x4);
L7BE3:
    /* 7BE3  pop	bp */
    BP = pop16();
L7BE4:
    /* 7BE4  call	far ptr _page_flip_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0351), 0x0000 + PORT_LOAD_SEG, 0x7BE9)) != 0) return c;
L7BE9:
    /* 7BE9  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _rect_queue_add */
L7BEA: /* _rect_queue_add */
    /* 7BEA  push	bp */
    push16(BP);
L7BEB:
    /* 7BEB  mov	bp,sp */
    BP = SP;
L7BED:
    /* 7BED  mov	dx,[bp+a_rect+2] */
    DX = rw(pSS, BP + 0x6);
L7BF0:
    /* 7BF0  mov	ax,[bp+a_rect] */
    AX = rw(pSS, BP + 0x4);
L7BF3:
    /* 7BF3  pop	bp */
    BP = pop16();
L7BF4:
    /* 7BF4  call	far ptr _rect_queue_add_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0384), 0x0000 + PORT_LOAD_SEG, 0x7BF9)) != 0) return c;
L7BF9:
    /* 7BF9  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7BFA: /* _key_test_retf */
    /* 7BFA  call	_key_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7ABB), 0x7BFD)) != 0) return c;
L7BFD:
    /* 7BFD  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L7BFE: /* _kbd_flush_retf */
    /* 7BFE  call	_kbd_flush */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7B01), 0x7C01)) != 0) return c;
L7C01:
    /* 7C01  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
