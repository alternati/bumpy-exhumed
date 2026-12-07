/* farstubs.c: replaces src/sys/FARSTUBS.ASM (FARSTUBS, 97A4..986A of its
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

uint32_t asm_mod_FARSTUBS(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x97A4: goto L97A4;
    case 0x97A9: goto L97A9;
    case 0x97AA: goto L97AA;
    case 0x97AD: goto L97AD;
    case 0x97AE: goto L97AE;
    case 0x97B1: goto L97B1;
    case 0x97B2: goto L97B2;
    case 0x97B3: goto L97B3;
    case 0x97B5: goto L97B5;
    case 0x97B8: goto L97B8;
    case 0x97B9: goto L97B9;
    case 0x97BE: goto L97BE;
    case 0x97BF: goto L97BF;
    case 0x97C4: goto L97C4;
    case 0x97C5: goto L97C5;
    case 0x97C6: goto L97C6;
    case 0x97C8: goto L97C8;
    case 0x97CB: goto L97CB;
    case 0x97CE: goto L97CE;
    case 0x97CF: goto L97CF;
    case 0x97D4: goto L97D4;
    case 0x97D5: goto L97D5;
    case 0x97D6: goto L97D6;
    case 0x97D8: goto L97D8;
    case 0x97DB: goto L97DB;
    case 0x97DE: goto L97DE;
    case 0x97DF: goto L97DF;
    case 0x97E4: goto L97E4;
    case 0x97E5: goto L97E5;
    case 0x97EA: goto L97EA;
    case 0x97EB: goto L97EB;
    case 0x97F0: goto L97F0;
    case 0x97F1: goto L97F1;
    case 0x97F6: goto L97F6;
    case 0x97F7: goto L97F7;
    case 0x97F8: goto L97F8;
    case 0x97FA: goto L97FA;
    case 0x97FD: goto L97FD;
    case 0x97FE: goto L97FE;
    case 0x9803: goto L9803;
    case 0x9804: goto L9804;
    case 0x9805: goto L9805;
    case 0x9807: goto L9807;
    case 0x980A: goto L980A;
    case 0x980D: goto L980D;
    case 0x980E: goto L980E;
    case 0x9813: goto L9813;
    case 0x9814: goto L9814;
    case 0x9815: goto L9815;
    case 0x9817: goto L9817;
    case 0x981A: goto L981A;
    case 0x981B: goto L981B;
    case 0x9820: goto L9820;
    case 0x9821: goto L9821;
    case 0x9822: goto L9822;
    case 0x9824: goto L9824;
    case 0x9827: goto L9827;
    case 0x982A: goto L982A;
    case 0x982D: goto L982D;
    case 0x9830: goto L9830;
    case 0x9831: goto L9831;
    case 0x9836: goto L9836;
    case 0x9837: goto L9837;
    case 0x9838: goto L9838;
    case 0x983A: goto L983A;
    case 0x983D: goto L983D;
    case 0x9840: goto L9840;
    case 0x9841: goto L9841;
    case 0x9846: goto L9846;
    case 0x9847: goto L9847;
    case 0x9848: goto L9848;
    case 0x984A: goto L984A;
    case 0x984D: goto L984D;
    case 0x984E: goto L984E;
    case 0x9853: goto L9853;
    case 0x9854: goto L9854;
    case 0x9855: goto L9855;
    case 0x9857: goto L9857;
    case 0x985A: goto L985A;
    case 0x985D: goto L985D;
    case 0x985E: goto L985E;
    case 0x9863: goto L9863;
    case 0x9864: goto L9864;
    case 0x9869: goto L9869;
    default: asm_bad_entry("FARSTUBS.ASM", entry);
    }
L97A4: /* _sound_menu */
    /* 97A4  call	_sound_menu_far */
    if ((c = asm_callf(ASM_JMP(0x102C, 0x0000), 0x0000 + PORT_LOAD_SEG, 0x97A9)) != 0) return c;
L97A9:
    /* 97A9  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L97AA: /* _key_test_far */
    /* 97AA  call	_key_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7ABB), 0x97AD)) != 0) return c;
L97AD:
    /* 97AD  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L97AE: /* _kbd_flush_far */
    /* 97AE  call	_kbd_flush */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7B01), 0x97B1)) != 0) return c;
L97B1:
    /* 97B1  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* stack arguments of _text_char_w */
L97B2: /* _text_char_w */
    /* 97B2  push	bp */
    push16(BP);
L97B3:
    /* 97B3  mov	bp,sp */
    BP = SP;
L97B5:
    /* 97B5  mov	al,[bp+a_ch] */
    AL = rb(pSS, BP + 0x4);
L97B8:
    /* 97B8  pop	bp */
    BP = pop16();
L97B9:
    /* 97B9  call	_text_char_w_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x12B0), 0x0000 + PORT_LOAD_SEG, 0x97BE)) != 0) return c;
L97BE:
    /* 97BE  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L97BF: /* _text_widest_char */
    /* 97BF  call	_text_widest_char_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x12D5), 0x0000 + PORT_LOAD_SEG, 0x97C4)) != 0) return c;
L97C4:
    /* 97C4  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_colors_set */
L97C5: /* _text_colors_set */
    /* 97C5  push	bp */
    push16(BP);
L97C6:
    /* 97C6  mov	bp,sp */
    BP = SP;
L97C8:
    /* 97C8  mov	ax,[bp+a_fg] */
    AX = rw(pSS, BP + 0x4);
L97CB:
    /* 97CB  mov	dx,[bp+a_bg] */
    DX = rw(pSS, BP + 0x6);
L97CE:
    /* 97CE  pop	bp */
    BP = pop16();
L97CF:
    /* 97CF  call	_text_colors_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1311), 0x0000 + PORT_LOAD_SEG, 0x97D4)) != 0) return c;
L97D4:
    /* 97D4  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _font_set */
L97D5: /* _font_set */
    /* 97D5  push	bp */
    push16(BP);
L97D6:
    /* 97D6  mov	bp,sp */
    BP = SP;
L97D8:
    /* 97D8  mov	dx,[bp+a_font+2] */
    DX = rw(pSS, BP + 0x6);
L97DB:
    /* 97DB  mov	ax,[bp+a_font] */
    AX = rw(pSS, BP + 0x4);
L97DE:
    /* 97DE  pop	bp */
    BP = pop16();
L97DF:
    /* 97DF  call	_font_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x132B), 0x0000 + PORT_LOAD_SEG, 0x97E4)) != 0) return c;
L97E4:
    /* 97E4  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L97E5: /* _text_x_get */
    /* 97E5  call	_text_x_get_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1355), 0x0000 + PORT_LOAD_SEG, 0x97EA)) != 0) return c;
L97EA:
    /* 97EA  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L97EB: /* _text_y_get */
    /* 97EB  call	_text_y_get_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1368), 0x0000 + PORT_LOAD_SEG, 0x97F0)) != 0) return c;
L97F0:
    /* 97F0  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L97F1: /* _text_reset */
    /* 97F1  call	_text_reset_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x137B), 0x0000 + PORT_LOAD_SEG, 0x97F6)) != 0) return c;
L97F6:
    /* 97F6  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_putc */
L97F7: /* _text_putc */
    /* 97F7  push	bp */
    push16(BP);
L97F8:
    /* 97F8  mov	bp,sp */
    BP = SP;
L97FA:
    /* 97FA  mov	al,[bp+a_ch] */
    AL = rb(pSS, BP + 0x4);
L97FD:
    /* 97FD  pop	bp */
    BP = pop16();
L97FE:
    /* 97FE  call	_text_putc_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x13BC), 0x0000 + PORT_LOAD_SEG, 0x9803)) != 0) return c;
L9803:
    /* 9803  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_print */
L9804: /* _text_print */
    /* 9804  push	bp */
    push16(BP);
L9805:
    /* 9805  mov	bp,sp */
    BP = SP;
L9807:
    /* 9807  mov	dx,[bp+a_str+2] */
    DX = rw(pSS, BP + 0x6);
L980A:
    /* 980A  mov	ax,[bp+a_str] */
    AX = rw(pSS, BP + 0x4);
L980D:
    /* 980D  pop	bp */
    BP = pop16();
L980E:
    /* 980E  call	_text_print_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x13EC), 0x0000 + PORT_LOAD_SEG, 0x9813)) != 0) return c;
L9813:
    /* 9813  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_page_set */
L9814: /* _text_page_set */
    /* 9814  push	bp */
    push16(BP);
L9815:
    /* 9815  mov	bp,sp */
    BP = SP;
L9817:
    /* 9817  mov	bx,[bp+a_page] */
    BX = rw(pSS, BP + 0x4);
L981A:
    /* 981A  pop	bp */
    BP = pop16();
L981B:
    /* 981B  call	_text_page_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1409), 0x0000 + PORT_LOAD_SEG, 0x9820)) != 0) return c;
L9820:
    /* 9820  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_window_set */
L9821: /* _text_window_set */
    /* 9821  push	bp */
    push16(BP);
L9822:
    /* 9822  mov	bp,sp */
    BP = SP;
L9824:
    /* 9824  mov	ax,[bp+a_left] */
    AX = rw(pSS, BP + 0x4);
L9827:
    /* 9827  mov	bx,[bp+a_top] */
    BX = rw(pSS, BP + 0x6);
L982A:
    /* 982A  mov	cx,[bp+a_right] */
    CX = rw(pSS, BP + 0x8);
L982D:
    /* 982D  mov	dx,[bp+a_bottom] */
    DX = rw(pSS, BP + 0xA);
L9830:
    /* 9830  pop	bp */
    BP = pop16();
L9831:
    /* 9831  call	_text_window_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1422), 0x0000 + PORT_LOAD_SEG, 0x9836)) != 0) return c;
L9836:
    /* 9836  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_goto */
L9837: /* _text_goto */
    /* 9837  push	bp */
    push16(BP);
L9838:
    /* 9838  mov	bp,sp */
    BP = SP;
L983A:
    /* 983A  mov	ax,[bp+a_x] */
    AX = rw(pSS, BP + 0x4);
L983D:
    /* 983D  mov	dx,[bp+a_y] */
    DX = rw(pSS, BP + 0x6);
L9840:
    /* 9840  pop	bp */
    BP = pop16();
L9841:
    /* 9841  call	_text_goto_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1441), 0x0000 + PORT_LOAD_SEG, 0x9846)) != 0) return c;
L9846:
    /* 9846  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_line_h_set */
L9847: /* _text_line_h_set */
    /* 9847  push	bp */
    push16(BP);
L9848:
    /* 9848  mov	bp,sp */
    BP = SP;
L984A:
    /* 984A  mov	al,[bp+a_h] */
    AL = rb(pSS, BP + 0x4);
L984D:
    /* 984D  pop	bp */
    BP = pop16();
L984E:
    /* 984E  call	_text_line_h_set_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x1458), 0x0000 + PORT_LOAD_SEG, 0x9853)) != 0) return c;
L9853:
    /* 9853  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _text_str_w */
L9854: /* _text_str_w */
    /* 9854  push	bp */
    push16(BP);
L9855:
    /* 9855  mov	bp,sp */
    BP = SP;
L9857:
    /* 9857  mov	dx,[bp+a_str+2] */
    DX = rw(pSS, BP + 0x6);
L985A:
    /* 985A  mov	ax,[bp+a_str] */
    AX = rw(pSS, BP + 0x4);
L985D:
    /* 985D  pop	bp */
    BP = pop16();
L985E:
    /* 985E  call	_text_str_w_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x146B), 0x0000 + PORT_LOAD_SEG, 0x9863)) != 0) return c;
L9863:
    /* 9863  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9864: /* _vsync_wait */
    /* 9864  call	_vsync_wait_far */
    if ((c = asm_callf(ASM_JMP(0x1036, 0x0000), 0x0000 + PORT_LOAD_SEG, 0x9869)) != 0) return c;
L9869:
    /* 9869  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
