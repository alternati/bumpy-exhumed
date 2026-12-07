/* gfxbltmp.c: replaces src/gfx/GFXBLTMP.ASM (GFXBLTMP, 0AA0..0DA8 of its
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

uint32_t asm_mod_GFXBLTMP(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x0AA0: goto L0AA0;
    case 0x0AA3: goto L0AA3;
    case 0x0AA6: goto L0AA6;
    case 0x0AA9: goto L0AA9;
    case 0x0AAC: goto L0AAC;
    case 0x0AAF: goto L0AAF;
    case 0x0AB3: goto L0AB3;
    case 0x0AB5: goto L0AB5;
    case 0x0AB9: goto L0AB9;
    case 0x0ABA: goto L0ABA;
    case 0x0ABC: goto L0ABC;
    case 0x0ABF: goto L0ABF;
    case 0x0AC0: goto L0AC0;
    case 0x0AC1: goto L0AC1;
    case 0x0AC4: goto L0AC4;
    case 0x0AC6: goto L0AC6;
    case 0x0AC8: goto L0AC8;
    case 0x0ACC: goto L0ACC;
    case 0x0ACD: goto L0ACD;
    case 0x0ACF: goto L0ACF;
    case 0x0AD0: goto L0AD0;
    case 0x0AD1: goto L0AD1;
    case 0x0AD4: goto L0AD4;
    case 0x0AD6: goto L0AD6;
    case 0x0AD7: goto L0AD7;
    case 0x0AD9: goto L0AD9;
    case 0x0ADC: goto L0ADC;
    case 0x0ADD: goto L0ADD;
    case 0x0ADF: goto L0ADF;
    case 0x0AE1: goto L0AE1;
    case 0x0AE3: goto L0AE3;
    case 0x0AE5: goto L0AE5;
    case 0x0AE7: goto L0AE7;
    case 0x0AE8: goto L0AE8;
    case 0x0AE9: goto L0AE9;
    case 0x0AEA: goto L0AEA;
    case 0x0AEB: goto L0AEB;
    case 0x0AED: goto L0AED;
    case 0x0AEF: goto L0AEF;
    case 0x0AF1: goto L0AF1;
    case 0x0AF6: goto L0AF6;
    case 0x0AF8: goto L0AF8;
    case 0x0AFA: goto L0AFA;
    case 0x0AFB: goto L0AFB;
    case 0x0AFC: goto L0AFC;
    case 0x0AFD: goto L0AFD;
    case 0x0AFE: goto L0AFE;
    case 0x0B00: goto L0B00;
    case 0x0B01: goto L0B01;
    case 0x0B02: goto L0B02;
    case 0x0B03: goto L0B03;
    case 0x0B06: goto L0B06;
    case 0x0B08: goto L0B08;
    case 0x0B0C: goto L0B0C;
    case 0x0B10: goto L0B10;
    case 0x0B14: goto L0B14;
    case 0x0B16: goto L0B16;
    case 0x0B17: goto L0B17;
    case 0x0B19: goto L0B19;
    case 0x0B1B: goto L0B1B;
    case 0x0B1D: goto L0B1D;
    case 0x0B1F: goto L0B1F;
    case 0x0B21: goto L0B21;
    case 0x0B23: goto L0B23;
    case 0x0B25: goto L0B25;
    case 0x0B27: goto L0B27;
    case 0x0B29: goto L0B29;
    case 0x0B2C: goto L0B2C;
    case 0x0B2E: goto L0B2E;
    case 0x0B2F: goto L0B2F;
    case 0x0B30: goto L0B30;
    case 0x0B32: goto L0B32;
    case 0x0B33: goto L0B33;
    case 0x0B3A: goto L0B3A;
    case 0x0B3C: goto L0B3C;
    case 0x0B43: goto L0B43;
    case 0x0B46: goto L0B46;
    case 0x0B49: goto L0B49;
    case 0x0B4A: goto L0B4A;
    case 0x0B4B: goto L0B4B;
    case 0x0B4E: goto L0B4E;
    case 0x0B50: goto L0B50;
    case 0x0B54: goto L0B54;
    case 0x0B58: goto L0B58;
    case 0x0B5C: goto L0B5C;
    case 0x0B5E: goto L0B5E;
    case 0x0B5F: goto L0B5F;
    case 0x0B61: goto L0B61;
    case 0x0B63: goto L0B63;
    case 0x0B66: goto L0B66;
    case 0x0B68: goto L0B68;
    case 0x0B6A: goto L0B6A;
    case 0x0B6D: goto L0B6D;
    case 0x0B6F: goto L0B6F;
    case 0x0B71: goto L0B71;
    case 0x0B72: goto L0B72;
    case 0x0B74: goto L0B74;
    case 0x0B76: goto L0B76;
    case 0x0B78: goto L0B78;
    case 0x0B7A: goto L0B7A;
    case 0x0B7C: goto L0B7C;
    case 0x0B7E: goto L0B7E;
    case 0x0B80: goto L0B80;
    case 0x0B81: goto L0B81;
    case 0x0B82: goto L0B82;
    case 0x0B83: goto L0B83;
    case 0x0B85: goto L0B85;
    case 0x0B87: goto L0B87;
    case 0x0B8A: goto L0B8A;
    case 0x0B8C: goto L0B8C;
    case 0x0B8D: goto L0B8D;
    case 0x0B90: goto L0B90;
    case 0x0B93: goto L0B93;
    case 0x0B95: goto L0B95;
    case 0x0B96: goto L0B96;
    case 0x0B98: goto L0B98;
    case 0x0B9B: goto L0B9B;
    case 0x0B9D: goto L0B9D;
    case 0x0B9E: goto L0B9E;
    case 0x0BA0: goto L0BA0;
    case 0x0BA2: goto L0BA2;
    case 0x0BA5: goto L0BA5;
    case 0x0BA7: goto L0BA7;
    case 0x0BA8: goto L0BA8;
    case 0x0BAA: goto L0BAA;
    case 0x0BAC: goto L0BAC;
    case 0x0BAF: goto L0BAF;
    case 0x0BB1: goto L0BB1;
    case 0x0BB2: goto L0BB2;
    case 0x0BB4: goto L0BB4;
    case 0x0BB5: goto L0BB5;
    case 0x0BB7: goto L0BB7;
    case 0x0BB8: goto L0BB8;
    case 0x0BB9: goto L0BB9;
    case 0x0BBC: goto L0BBC;
    case 0x0BBE: goto L0BBE;
    case 0x0BBF: goto L0BBF;
    case 0x0BC2: goto L0BC2;
    case 0x0BC5: goto L0BC5;
    case 0x0BC7: goto L0BC7;
    case 0x0BC8: goto L0BC8;
    case 0x0BCA: goto L0BCA;
    case 0x0BCD: goto L0BCD;
    case 0x0BCF: goto L0BCF;
    case 0x0BD0: goto L0BD0;
    case 0x0BD2: goto L0BD2;
    case 0x0BD4: goto L0BD4;
    case 0x0BD7: goto L0BD7;
    case 0x0BD9: goto L0BD9;
    case 0x0BDA: goto L0BDA;
    case 0x0BDC: goto L0BDC;
    case 0x0BDE: goto L0BDE;
    case 0x0BE1: goto L0BE1;
    case 0x0BE3: goto L0BE3;
    case 0x0BE4: goto L0BE4;
    case 0x0BE6: goto L0BE6;
    case 0x0BE7: goto L0BE7;
    case 0x0BE9: goto L0BE9;
    case 0x0BEB: goto L0BEB;
    case 0x0BEC: goto L0BEC;
    case 0x0BEE: goto L0BEE;
    case 0x0BF0: goto L0BF0;
    case 0x0BF2: goto L0BF2;
    case 0x0BF4: goto L0BF4;
    case 0x0BF6: goto L0BF6;
    case 0x0BF9: goto L0BF9;
    case 0x0BFC: goto L0BFC;
    case 0x0BFD: goto L0BFD;
    case 0x0C03: goto L0C03;
    case 0x0C05: goto L0C05;
    case 0x0C0B: goto L0C0B;
    case 0x0C0D: goto L0C0D;
    case 0x0C13: goto L0C13;
    case 0x0C16: goto L0C16;
    case 0x0C18: goto L0C18;
    case 0x0C19: goto L0C19;
    case 0x0C1C: goto L0C1C;
    case 0x0C1E: goto L0C1E;
    case 0x0C1F: goto L0C1F;
    case 0x0C21: goto L0C21;
    case 0x0C23: goto L0C23;
    case 0x0C26: goto L0C26;
    case 0x0C27: goto L0C27;
    case 0x0C29: goto L0C29;
    case 0x0C2C: goto L0C2C;
    case 0x0C2D: goto L0C2D;
    case 0x0C2F: goto L0C2F;
    case 0x0C32: goto L0C32;
    case 0x0C34: goto L0C34;
    case 0x0C36: goto L0C36;
    case 0x0C38: goto L0C38;
    case 0x0C3A: goto L0C3A;
    case 0x0C3C: goto L0C3C;
    case 0x0C3E: goto L0C3E;
    case 0x0C3F: goto L0C3F;
    case 0x0C40: goto L0C40;
    case 0x0C41: goto L0C41;
    case 0x0C42: goto L0C42;
    case 0x0C45: goto L0C45;
    case 0x0C47: goto L0C47;
    case 0x0C4B: goto L0C4B;
    case 0x0C4F: goto L0C4F;
    case 0x0C53: goto L0C53;
    case 0x0C55: goto L0C55;
    case 0x0C56: goto L0C56;
    case 0x0C58: goto L0C58;
    case 0x0C5A: goto L0C5A;
    case 0x0C5C: goto L0C5C;
    case 0x0C5E: goto L0C5E;
    case 0x0C60: goto L0C60;
    case 0x0C62: goto L0C62;
    case 0x0C65: goto L0C65;
    case 0x0C68: goto L0C68;
    case 0x0C6B: goto L0C6B;
    case 0x0C6D: goto L0C6D;
    case 0x0C6F: goto L0C6F;
    case 0x0C71: goto L0C71;
    case 0x0C73: goto L0C73;
    case 0x0C75: goto L0C75;
    case 0x0C78: goto L0C78;
    case 0x0C7A: goto L0C7A;
    case 0x0C7B: goto L0C7B;
    case 0x0C7C: goto L0C7C;
    case 0x0C7D: goto L0C7D;
    case 0x0C7E: goto L0C7E;
    case 0x0C7F: goto L0C7F;
    case 0x0C80: goto L0C80;
    case 0x0C81: goto L0C81;
    case 0x0C82: goto L0C82;
    case 0x0C83: goto L0C83;
    case 0x0C84: goto L0C84;
    case 0x0C85: goto L0C85;
    case 0x0C86: goto L0C86;
    case 0x0C87: goto L0C87;
    case 0x0C88: goto L0C88;
    case 0x0C89: goto L0C89;
    case 0x0C8A: goto L0C8A;
    case 0x0C8D: goto L0C8D;
    case 0x0C8F: goto L0C8F;
    case 0x0C90: goto L0C90;
    case 0x0C92: goto L0C92;
    case 0x0C95: goto L0C95;
    case 0x0C96: goto L0C96;
    case 0x0C98: goto L0C98;
    case 0x0C9A: goto L0C9A;
    case 0x0C9C: goto L0C9C;
    case 0x0C9E: goto L0C9E;
    case 0x0CA0: goto L0CA0;
    case 0x0CA1: goto L0CA1;
    case 0x0CA2: goto L0CA2;
    case 0x0CA3: goto L0CA3;
    case 0x0CA4: goto L0CA4;
    case 0x0CA6: goto L0CA6;
    case 0x0CA8: goto L0CA8;
    case 0x0CAA: goto L0CAA;
    case 0x0CAF: goto L0CAF;
    case 0x0CB1: goto L0CB1;
    case 0x0CB3: goto L0CB3;
    case 0x0CB4: goto L0CB4;
    case 0x0CB5: goto L0CB5;
    case 0x0CB6: goto L0CB6;
    case 0x0CB7: goto L0CB7;
    case 0x0CB9: goto L0CB9;
    case 0x0CBA: goto L0CBA;
    case 0x0CBB: goto L0CBB;
    case 0x0CBC: goto L0CBC;
    case 0x0CBD: goto L0CBD;
    case 0x0CBE: goto L0CBE;
    case 0x0CC1: goto L0CC1;
    case 0x0CC3: goto L0CC3;
    case 0x0CC7: goto L0CC7;
    case 0x0CCB: goto L0CCB;
    case 0x0CCF: goto L0CCF;
    case 0x0CD1: goto L0CD1;
    case 0x0CD2: goto L0CD2;
    case 0x0CD4: goto L0CD4;
    case 0x0CD6: goto L0CD6;
    case 0x0CD8: goto L0CD8;
    case 0x0CD9: goto L0CD9;
    case 0x0CDB: goto L0CDB;
    case 0x0CDD: goto L0CDD;
    case 0x0CDF: goto L0CDF;
    case 0x0CE1: goto L0CE1;
    case 0x0CE3: goto L0CE3;
    case 0x0CE5: goto L0CE5;
    case 0x0CE8: goto L0CE8;
    case 0x0CE9: goto L0CE9;
    case 0x0CEB: goto L0CEB;
    case 0x0CED: goto L0CED;
    case 0x0CEF: goto L0CEF;
    case 0x0CF1: goto L0CF1;
    case 0x0CF3: goto L0CF3;
    case 0x0CF5: goto L0CF5;
    case 0x0CF8: goto L0CF8;
    case 0x0CFA: goto L0CFA;
    case 0x0CFB: goto L0CFB;
    case 0x0CFC: goto L0CFC;
    case 0x0CFD: goto L0CFD;
    case 0x0CFE: goto L0CFE;
    case 0x0D00: goto L0D00;
    case 0x0D01: goto L0D01;
    case 0x0D02: goto L0D02;
    case 0x0D05: goto L0D05;
    case 0x0D07: goto L0D07;
    case 0x0D08: goto L0D08;
    case 0x0D0A: goto L0D0A;
    case 0x0D0D: goto L0D0D;
    case 0x0D0E: goto L0D0E;
    case 0x0D10: goto L0D10;
    case 0x0D12: goto L0D12;
    case 0x0D14: goto L0D14;
    case 0x0D16: goto L0D16;
    case 0x0D18: goto L0D18;
    case 0x0D1A: goto L0D1A;
    case 0x0D1B: goto L0D1B;
    case 0x0D1C: goto L0D1C;
    case 0x0D1D: goto L0D1D;
    case 0x0D1E: goto L0D1E;
    case 0x0D1F: goto L0D1F;
    case 0x0D22: goto L0D22;
    case 0x0D24: goto L0D24;
    case 0x0D28: goto L0D28;
    case 0x0D2C: goto L0D2C;
    case 0x0D30: goto L0D30;
    case 0x0D32: goto L0D32;
    case 0x0D33: goto L0D33;
    case 0x0D35: goto L0D35;
    case 0x0D37: goto L0D37;
    case 0x0D39: goto L0D39;
    case 0x0D3A: goto L0D3A;
    case 0x0D3C: goto L0D3C;
    case 0x0D3E: goto L0D3E;
    case 0x0D40: goto L0D40;
    case 0x0D42: goto L0D42;
    case 0x0D44: goto L0D44;
    case 0x0D46: goto L0D46;
    case 0x0D49: goto L0D49;
    case 0x0D4B: goto L0D4B;
    case 0x0D4D: goto L0D4D;
    case 0x0D50: goto L0D50;
    case 0x0D53: goto L0D53;
    case 0x0D55: goto L0D55;
    case 0x0D59: goto L0D59;
    case 0x0D5C: goto L0D5C;
    case 0x0D5E: goto L0D5E;
    case 0x0D60: goto L0D60;
    case 0x0D62: goto L0D62;
    case 0x0D64: goto L0D64;
    case 0x0D66: goto L0D66;
    case 0x0D68: goto L0D68;
    case 0x0D6B: goto L0D6B;
    case 0x0D6D: goto L0D6D;
    case 0x0D6E: goto L0D6E;
    case 0x0D6F: goto L0D6F;
    case 0x0D70: goto L0D70;
    case 0x0D71: goto L0D71;
    case 0x0D73: goto L0D73;
    case 0x0D74: goto L0D74;
    case 0x0D75: goto L0D75;
    case 0x0D76: goto L0D76;
    case 0x0D77: goto L0D77;
    case 0x0D78: goto L0D78;
    case 0x0D79: goto L0D79;
    case 0x0D7A: goto L0D7A;
    case 0x0D7B: goto L0D7B;
    case 0x0D7C: goto L0D7C;
    case 0x0D7F: goto L0D7F;
    case 0x0D81: goto L0D81;
    case 0x0D83: goto L0D83;
    case 0x0D85: goto L0D85;
    case 0x0D89: goto L0D89;
    case 0x0D8C: goto L0D8C;
    case 0x0D8E: goto L0D8E;
    case 0x0D93: goto L0D93;
    case 0x0D98: goto L0D98;
    case 0x0D9C: goto L0D9C;
    case 0x0D9E: goto L0D9E;
    case 0x0DA2: goto L0DA2;
    case 0x0DA3: goto L0DA3;
    case 0x0DA4: goto L0DA4;
    case 0x0DA5: goto L0DA5;
    case 0x0DA6: goto L0DA6;
    case 0x0DA7: goto L0DA7;
    default: asm_bad_entry("GFXBLTMP.ASM", entry);
    }
L0AA0: /* _blt_mp_planar */
    /* 0AA0  mov	si,offset DGROUP:_blt_mp_vga_regs */
    SI = 0x556A;
L0AA3:
    /* 0AA3  call	near ptr _vga_regs_load */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x064D), 0x0AA6)) != 0) return c;
L0AA6:
    /* 0AA6  mov	cx,2 */
    CX = 0x2;
L0AA9:
    /* 0AA9  call	near ptr _blt_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0427), 0x0AAC)) != 0) return c;
L0AAC:
    /* 0AAC  mov	ax,ds:_blt_src_stride */
    AX = rw(pDS, 0x542B);
L0AAF:
    /* 0AAF  mul	word ptr ds:_blt_src_h */
    mul16(rw(pDS, 0x5427));
L0AB3:
    /* 0AB3  mov	bp,ax */
    BP = AX;
L0AB5:
    /* 0AB5  mov	bx,es:[di+BLTREQ_OP] */
    BX = rw(pES, DI + 0x1C);
L0AB9:
    /* 0AB9  push	bx */
    push16(BX);
L0ABA:
    /* 0ABA  mov	bx,di */
    BX = DI;
L0ABC:
    /* 0ABC  call	near ptr _blt_set_ptrs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x052D), 0x0ABF)) != 0) return c;
L0ABF:
    /* 0ABF  pop	bx */
    BX = pop16();
L0AC0:
    /* 0AC0  push	ds */
    push16(asm_ds);
L0AC1:
    /* 0AC1  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0AC4:
    /* 0AC4  mov	ds,ax */
    SET_DS(AX);
L0AC6:
    /* 0AC6  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0AC8:
    /* 0AC8  mov	ax,word ptr [bx+_blt_mp_op_jt] */
    AX = rw(pDS, BX + 0x5550);
L0ACC:
    /* 0ACC  pop	ds */
    SET_DS(pop16());
L0ACD:
    /* 0ACD  call	ax */
    if ((c = asm_call(ASM_JMP(0x0AB9, AX), 0x0ACF)) != 0) return c;
L0ACF:
    /* 0ACF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0AD0: /* _blt_mp_copy */
    /* 0AD0  cld */
    DF = 0;
L0AD1:
    /* 0AD1  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0AD4:
    /* 0AD4  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0AD6:
    /* 0AD6  out	dx,al */
    asm_out8(DX, AL);
L0AD7:
    /* 0AD7  mov	al,1 */
    AL = 0x1;
L0AD9: /* mp_copy_set_plane */
    /* 0AD9  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0ADC:
    /* 0ADC  out	dx,al */
    asm_out8(DX, AL);
L0ADD:
    /* 0ADD  jmp	short mp_copy_rows */
    goto L0B00;
L0ADF: /* mp_copy_next_plane */
    /* 0ADF  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L0AE1:
    /* 0AE1  cmp	al,8 */
    sub8(AL, 0x8, 0);
L0AE3:
    /* 0AE3  jg	short mp_copy_ret */
    if (!ZF && SF == OF) goto L0B32;
L0AE5:
    /* 0AE5  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0AE7:
    /* 0AE7  push	ax */
    push16(AX);
L0AE8:
    /* 0AE8  push	bx */
    push16(BX);
L0AE9:
    /* 0AE9  push	di */
    push16(DI);
L0AEA:
    /* 0AEA  push	es */
    push16(asm_es);
L0AEB:
    /* 0AEB  mov	ax,ds */
    AX = asm_ds;
L0AED:
    /* 0AED  mov	es,ax */
    SET_ES(AX);
L0AEF:
    /* 0AEF  mov	di,si */
    DI = SI;
L0AF1:
    /* 0AF1  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0AF6)) != 0) return c;
L0AF6:
    /* 0AF6  mov	ds,dx */
    SET_DS(DX);
L0AF8:
    /* 0AF8  mov	si,ax */
    SI = AX;
L0AFA:
    /* 0AFA  pop	es */
    SET_ES(pop16());
L0AFB:
    /* 0AFB  pop	di */
    DI = pop16();
L0AFC:
    /* 0AFC  pop	bx */
    BX = pop16();
L0AFD:
    /* 0AFD  pop	ax */
    AX = pop16();
L0AFE:
    /* 0AFE  jmp	mp_copy_set_plane */
    goto L0AD9;
L0B00: /* mp_copy_rows */
    /* 0B00  push	si */
    push16(SI);
L0B01:
    /* 0B01  push	di */
    push16(DI);
L0B02:
    /* 0B02  push	ds */
    push16(asm_ds);
L0B03:
    /* 0B03  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0B06:
    /* 0B06  mov	ds,bx */
    SET_DS(BX);
L0B08:
    /* 0B08  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0B0C:
    /* 0B0C  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0B10:
    /* 0B10  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0B14:
    /* 0B14  mov	dh,cl */
    DH = CL;
L0B16:
    /* 0B16  pop	ds */
    SET_DS(pop16());
L0B17: /* mp_copy_row */
    /* 0B17  cmp	dl,ch */
    sub8(DL, CH, 0);
L0B19:
    /* 0B19  je	short mp_copy_plane_done */
    if (ZF) goto L0B2E;
L0B1B:
    /* 0B1B  dec	dl */
    DL = (uint8_t)(DL - 1);
L0B1D:
    /* 0B1D  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0B1F:
    /* 0B1F  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L0B21:
    /* 0B21  mov	cl,dh */
    CL = DH;
L0B23:
    /* 0B23  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0B25:
    /* 0B25  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0B27:
    /* 0B27  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0B29:
    /* 0B29  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L0B2C:
    /* 0B2C  jmp	mp_copy_row */
    goto L0B17;
L0B2E: /* mp_copy_plane_done */
    /* 0B2E  pop	di */
    DI = pop16();
L0B2F:
    /* 0B2F  pop	si */
    SI = pop16();
L0B30:
    /* 0B30  jmp	mp_copy_next_plane */
    goto L0ADF;
L0B32: /* mp_copy_ret */
    /* 0B32  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0B33: /* _blt_mp_masked */
    /* 0B33  mov	word ptr cs:mp_mask_patch,OPC_NOP_NOP */
    ww(CODE_GFX, 0xB81, 0x9090);
L0B3A:
    /* 0B3A  jmp	short mp_mask_common */
    goto L0B43;
L0B3C: /* _blt_mp_masked_inv */
    /* 0B3C  mov	word ptr cs:mp_mask_patch,OPC_NOT_AX */
    ww(CODE_GFX, 0xB81, 0xD0F7);
L0B43: /* mp_mask_common */
    /* 0B43  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0B46:
    /* 0B46  mov	ax,2 */
    AX = 0x2;
L0B49:
    /* 0B49  out	dx,ax */
    asm_out16(DX, AX);
L0B4A:
    /* 0B4A  push	ds */
    push16(asm_ds);
L0B4B:
    /* 0B4B  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0B4E:
    /* 0B4E  mov	ds,bx */
    SET_DS(BX);
L0B50:
    /* 0B50  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0B54:
    /* 0B54  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0B58:
    /* 0B58  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0B5C:
    /* 0B5C  mov	dh,cl */
    DH = CL;
L0B5E:
    /* 0B5E  pop	ds */
    SET_DS(pop16());
L0B5F:
    /* 0B5F  jcxz	short mp_mask_no_w */
    if (!CX) goto L0B63;
L0B61:
    /* 0B61  jmp	short mp_mask_row_test */
    goto L0B66;
L0B63: /* mp_mask_no_w */
    /* 0B63  jmp	mp_mask_ret */
    goto L0BFC;
L0B66: /* mp_mask_row_test */
    /* 0B66  cmp	dl,ch */
    sub8(DL, CH, 0);
L0B68:
    /* 0B68  jne $+5 */
    if (!ZF) goto L0B6D;
L0B6A:
    /* 0B6A  jmp	mp_mask_ret */
    goto L0BFC;
L0B6D: /* mp_mask_row */
    /* 0B6D  dec	dl */
    DL = (uint8_t)(DL - 1);
L0B6F:
    /* 0B6F  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0B71:
    /* 0B71  push	dx */
    push16(DX);
L0B72: /* mp_mask_word */
    /* 0B72  mov	ax,[si] */
    AX = rw(pDS, SI);
L0B74:
    /* 0B74  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0B76:
    /* 0B76  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0B78:
    /* 0B78  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0B7A:
    /* 0B7A  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0B7C:
    /* 0B7C  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0B7E:
    /* 0B7E  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0B80:
    /* 0B80  push	si */
    push16(SI);
L0B81: /* mp_mask_patch */
    /* 0B81  nop */
    /* by hand: mp_mask_patch: nop nop, or not ax when the word is F7 D0 */
    if (rw(CODE_GFX, 0x0B81) == 0xD0F7) AX = (uint16_t)~AX;
L0B82:
    /* 0B82  nop */
    /* by hand: the second nop of mp_mask_patch (part of not ax when patched) */
    ;
L0B83:
    /* 0B83  mov	ch,ah */
    CH = AH;
L0B85:
    /* 0B85  mov	ah,al */
    AH = AL;
L0B87:
    /* 0B87  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0B8A:
    /* 0B8A  mov	al,GC_BIT_MASK */
    AL = 0x8;
L0B8C:
    /* 0B8C  out	dx,ax */
    asm_out16(DX, AX);
L0B8D:
    /* 0B8D  mov	al,es:[di] */
    AL = rb(pES, DI);
L0B90:
    /* 0B90  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0B93:
    /* 0B93  mov	al,8 */
    AL = 0x8;
L0B95:
    /* 0B95  out	dx,al */
    asm_out8(DX, AL);
L0B96:
    /* 0B96  mov	ah,[si] */
    AH = rb(pDS, SI);
L0B98:
    /* 0B98  mov	es:[di],ah */
    wb(pES, DI, AH);
L0B9B:
    /* 0B9B  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0B9D:
    /* 0B9D  out	dx,al */
    asm_out8(DX, AL);
L0B9E:
    /* 0B9E  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BA0:
    /* 0BA0  mov	ah,[si] */
    AH = rb(pDS, SI);
L0BA2:
    /* 0BA2  mov	es:[di],ah */
    wb(pES, DI, AH);
L0BA5:
    /* 0BA5  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0BA7:
    /* 0BA7  out	dx,al */
    asm_out8(DX, AL);
L0BA8:
    /* 0BA8  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BAA:
    /* 0BAA  mov	ah,[si] */
    AH = rb(pDS, SI);
L0BAC:
    /* 0BAC  mov	es:[di],ah */
    wb(pES, DI, AH);
L0BAF:
    /* 0BAF  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0BB1:
    /* 0BB1  out	dx,al */
    asm_out8(DX, AL);
L0BB2:
    /* 0BB2  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BB4:
    /* 0BB4  movsb */
    wb(pES, DI, rb(pDS, SI)); SI = (uint16_t)(SI + STEP(1)); DI = (uint16_t)(DI + STEP(1));
L0BB5:
    /* 0BB5  mov	ah,ch */
    AH = CH;
L0BB7:
    /* 0BB7  pop	si */
    SI = pop16();
L0BB8:
    /* 0BB8  inc	si */
    SI = (uint16_t)(SI + 1);
L0BB9:
    /* 0BB9  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0BBC:
    /* 0BBC  mov	al,GC_BIT_MASK */
    AL = 0x8;
L0BBE:
    /* 0BBE  out	dx,ax */
    asm_out16(DX, AX);
L0BBF:
    /* 0BBF  mov	al,es:[di] */
    AL = rb(pES, DI);
L0BC2:
    /* 0BC2  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0BC5:
    /* 0BC5  mov	al,8 */
    AL = 0x8;
L0BC7:
    /* 0BC7  out	dx,al */
    asm_out8(DX, AL);
L0BC8:
    /* 0BC8  mov	ah,[si] */
    AH = rb(pDS, SI);
L0BCA:
    /* 0BCA  mov	es:[di],ah */
    wb(pES, DI, AH);
L0BCD:
    /* 0BCD  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0BCF:
    /* 0BCF  out	dx,al */
    asm_out8(DX, AL);
L0BD0:
    /* 0BD0  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BD2:
    /* 0BD2  mov	ah,[si] */
    AH = rb(pDS, SI);
L0BD4:
    /* 0BD4  mov	es:[di],ah */
    wb(pES, DI, AH);
L0BD7:
    /* 0BD7  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0BD9:
    /* 0BD9  out	dx,al */
    asm_out8(DX, AL);
L0BDA:
    /* 0BDA  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BDC:
    /* 0BDC  mov	ah,[si] */
    AH = rb(pDS, SI);
L0BDE:
    /* 0BDE  mov	es:[di],ah */
    wb(pES, DI, AH);
L0BE1:
    /* 0BE1  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L0BE3:
    /* 0BE3  out	dx,al */
    asm_out8(DX, AL);
L0BE4:
    /* 0BE4  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L0BE6:
    /* 0BE6  movsb */
    wb(pES, DI, rb(pDS, SI)); SI = (uint16_t)(SI + STEP(1)); DI = (uint16_t)(DI + STEP(1));
L0BE7:
    /* 0BE7  dec	cl */
    CL = dec8(CL);
L0BE9:
    /* 0BE9  jne	mp_mask_word */
    if (!ZF) goto L0B72;
L0BEB:
    /* 0BEB  pop	dx */
    DX = pop16();
L0BEC:
    /* 0BEC  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L0BEE:
    /* 0BEE  mov	cl,dh */
    CL = DH;
L0BF0:
    /* 0BF0  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0BF2:
    /* 0BF2  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0BF4:
    /* 0BF4  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0BF6:
    /* 0BF6  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L0BF9:
    /* 0BF9  jmp	mp_mask_row_test */
    goto L0B66;
L0BFC: /* mp_mask_ret */
    /* 0BFC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0BFD: /* _blt_mp_and */
    /* 0BFD  mov	byte ptr cs:mp_rop_patch+1,OPC_AND */
    wb(CODE_GFX, 0xC63, 0x21);
L0C03:
    /* 0C03  jmp	short mp_rop_common */
    goto L0C13;
L0C05: /* _blt_mp_or */
    /* 0C05  mov	byte ptr cs:mp_rop_patch+1,OPC_OR */
    wb(CODE_GFX, 0xC63, 0x9);
L0C0B:
    /* 0C0B  jmp	short mp_rop_common */
    goto L0C13;
L0C0D: /* _blt_mp_xor */
    /* 0C0D  mov	byte ptr cs:mp_rop_patch+1,OPC_XOR */
    wb(CODE_GFX, 0xC63, 0x31);
L0C13: /* mp_rop_common */
    /* 0C13  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0C16:
    /* 0C16  mov	al,GC_READ_MAP */
    AL = 0x4;
L0C18:
    /* 0C18  out	dx,al */
    asm_out8(DX, AL);
L0C19:
    /* 0C19  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0C1C:
    /* 0C1C  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0C1E:
    /* 0C1E  out	dx,al */
    asm_out8(DX, AL);
L0C1F:
    /* 0C1F  mov	al,0 */
    AL = 0x0;
L0C21:
    /* 0C21  mov	ah,1 */
    AH = 0x1;
L0C23: /* mp_rop_plane */
    /* 0C23  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L0C26:
    /* 0C26  out	dx,al */
    asm_out8(DX, AL);
L0C27:
    /* 0C27  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0C29:
    /* 0C29  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0C2C:
    /* 0C2C  out	dx,al */
    asm_out8(DX, AL);
L0C2D:
    /* 0C2D  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0C2F:
    /* 0C2F  call	mp_rop_rows */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0C3E), 0x0C32)) != 0) return c;
L0C32:
    /* 0C32  inc	al */
    AL = (uint8_t)(AL + 1);
L0C34:
    /* 0C34  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0C36:
    /* 0C36  cmp	al,3 */
    sub8(AL, 0x3, 0);
L0C38:
    /* 0C38  jg	short mp_rop_ret */
    if (!ZF && SF == OF) goto L0C7E;
L0C3A:
    /* 0C3A  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0C3C:
    /* 0C3C  jmp	mp_rop_plane */
    goto L0C23;
L0C3E: /* mp_rop_rows */
    /* 0C3E  push	ax */
    push16(AX);
L0C3F:
    /* 0C3F  push	si */
    push16(SI);
L0C40:
    /* 0C40  push	di */
    push16(DI);
L0C41:
    /* 0C41  push	ds */
    push16(asm_ds);
L0C42:
    /* 0C42  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0C45:
    /* 0C45  mov	ds,ax */
    SET_DS(AX);
L0C47:
    /* 0C47  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0C4B:
    /* 0C4B  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0C4F:
    /* 0C4F  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0C53:
    /* 0C53  mov	dh,cl */
    DH = CL;
L0C55:
    /* 0C55  pop	ds */
    SET_DS(pop16());
L0C56:
    /* 0C56  jcxz	short mp_rop_rows_ret */
    if (!CX) goto L0C7A;
L0C58: /* mp_rop_row */
    /* 0C58  cmp	dl,ch */
    sub8(DL, CH, 0);
L0C5A:
    /* 0C5A  je	short mp_rop_rows_ret */
    if (ZF) goto L0C7A;
L0C5C:
    /* 0C5C  dec	dl */
    DL = (uint8_t)(DL - 1);
L0C5E:
    /* 0C5E  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0C60: /* mp_rop_word */
    /* 0C60  mov	ax,[si] */
    AX = rw(pDS, SI);
L0C62: /* mp_rop_patch */
    /* 0C62  and	es:[di],ax */
    /* by hand: and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1 */
    { uint8_t op_ = CODE_GFX[0x0C63]; uint16_t v_ = rw(pES, DI);
      v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));
      ww(pES, DI, v_); }
L0C65:
    /* 0C65  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L0C68:
    /* 0C68  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L0C6B:
    /* 0C6B  loop	mp_rop_word */
    if (--CX) goto L0C60;
L0C6D:
    /* 0C6D  mov	cl,dh */
    CL = DH;
L0C6F:
    /* 0C6F  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0C71:
    /* 0C71  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0C73:
    /* 0C73  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0C75:
    /* 0C75  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L0C78:
    /* 0C78  jmp	mp_rop_row */
    goto L0C58;
L0C7A: /* mp_rop_rows_ret */
    /* 0C7A  pop	di */
    DI = pop16();
L0C7B:
    /* 0C7B  pop	si */
    SI = pop16();
L0C7C:
    /* 0C7C  pop	ax */
    AX = pop16();
L0C7D:
    /* 0C7D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C7E: /* mp_rop_ret */
    /* 0C7E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C7F: /* blt_mp_op_none */
    /* 0C7F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C80: /* blt_mp_mode_cga */
    /* 0C80  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C81:
    /* 0C81  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C82:
    /* 0C82  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C83:
    /* 0C83  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C84:
    /* 0C84  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C85:
    /* 0C85  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C86: /* blt_mp_mode_tandy */
    /* 0C86  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C87: /* blt_mp_mode_mcga */
    /* 0C87  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C88: /* blt_mp_mode_vga256 */
    /* 0C88  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0C89:
    /* 0C89  cld */
    DF = 0;
L0C8A:
    /* 0C8A  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0C8D:
    /* 0C8D  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0C8F:
    /* 0C8F  out	dx,al */
    asm_out8(DX, AL);
L0C90:
    /* 0C90  mov	al,1 */
    AL = 0x1;
L0C92: /* mp_nib_set_plane */
    /* 0C92  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0C95:
    /* 0C95  out	dx,al */
    asm_out8(DX, AL);
L0C96:
    /* 0C96  jmp	short mp_nib_rows */
    goto L0CB9;
L0C98: /* mp_nib_next_plane */
    /* 0C98  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L0C9A:
    /* 0C9A  cmp	al,8 */
    sub8(AL, 0x8, 0);
L0C9C:
    /* 0C9C  jg	short mp_nib_ret */
    if (!ZF && SF == OF) goto L0D00;
L0C9E:
    /* 0C9E  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0CA0:
    /* 0CA0  push	ax */
    push16(AX);
L0CA1:
    /* 0CA1  push	bx */
    push16(BX);
L0CA2:
    /* 0CA2  push	di */
    push16(DI);
L0CA3:
    /* 0CA3  push	es */
    push16(asm_es);
L0CA4:
    /* 0CA4  mov	ax,ds */
    AX = asm_ds;
L0CA6:
    /* 0CA6  mov	es,ax */
    SET_ES(AX);
L0CA8:
    /* 0CA8  mov	di,si */
    DI = SI;
L0CAA:
    /* 0CAA  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0CAF)) != 0) return c;
L0CAF:
    /* 0CAF  mov	ds,dx */
    SET_DS(DX);
L0CB1:
    /* 0CB1  mov	si,ax */
    SI = AX;
L0CB3:
    /* 0CB3  pop	es */
    SET_ES(pop16());
L0CB4:
    /* 0CB4  pop	di */
    DI = pop16();
L0CB5:
    /* 0CB5  pop	bx */
    BX = pop16();
L0CB6:
    /* 0CB6  pop	ax */
    AX = pop16();
L0CB7:
    /* 0CB7  jmp	mp_nib_set_plane */
    goto L0C92;
L0CB9: /* mp_nib_rows */
    /* 0CB9  push	ax */
    push16(AX);
L0CBA:
    /* 0CBA  push	si */
    push16(SI);
L0CBB:
    /* 0CBB  push	di */
    push16(DI);
L0CBC:
    /* 0CBC  push	bp */
    push16(BP);
L0CBD:
    /* 0CBD  push	ds */
    push16(asm_ds);
L0CBE:
    /* 0CBE  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0CC1:
    /* 0CC1  mov	ds,ax */
    SET_DS(AX);
L0CC3:
    /* 0CC3  mov	bp,ds:_blt_src_stride */
    BP = rw(pDS, 0x542B);
L0CC7:
    /* 0CC7  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0CCB:
    /* 0CCB  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0CCF:
    /* 0CCF  mov	dh,cl */
    DH = CL;
L0CD1:
    /* 0CD1  pop	ds */
    SET_DS(pop16());
L0CD2: /* mp_nib_row */
    /* 0CD2  cmp	dl,ch */
    sub8(DL, CH, 0);
L0CD4:
    /* 0CD4  je	short mp_nib_plane_done */
    if (ZF) goto L0CFA;
L0CD6:
    /* 0CD6  dec	dl */
    DL = (uint8_t)(DL - 1);
L0CD8: /* mp_nib_byte */
    /* 0CD8  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L0CD9:
    /* 0CD9  mov	ah,al */
    AH = AL;
L0CDB:
    /* 0CDB  and	al,0Fh */
    AL = (uint8_t)(AL & 0xF);
L0CDD:
    /* 0CDD  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0CDF:
    /* 0CDF  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0CE1:
    /* 0CE1  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0CE3:
    /* 0CE3  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0CE5:
    /* 0CE5  add	ax,0 */
    AX = (uint16_t)(AX + 0x0);
L0CE8:
    /* 0CE8  stosw */
    ww(pES, DI, AX); DI = (uint16_t)(DI + STEP(2));
L0CE9:
    /* 0CE9  loop	mp_nib_byte */
    if (--CX) goto L0CD8;
L0CEB:
    /* 0CEB  mov	cl,dh */
    CL = DH;
L0CED:
    /* 0CED  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0CEF:
    /* 0CEF  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0CF1:
    /* 0CF1  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0CF3:
    /* 0CF3  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0CF5:
    /* 0CF5  add	di,80 */
    DI = (uint16_t)(DI + 0x50);
L0CF8:
    /* 0CF8  jmp	mp_nib_row */
    goto L0CD2;
L0CFA: /* mp_nib_plane_done */
    /* 0CFA  pop	bp */
    BP = pop16();
L0CFB:
    /* 0CFB  pop	di */
    DI = pop16();
L0CFC:
    /* 0CFC  pop	si */
    SI = pop16();
L0CFD:
    /* 0CFD  pop	ax */
    AX = pop16();
L0CFE:
    /* 0CFE  jmp	mp_nib_next_plane */
    goto L0C98;
L0D00: /* mp_nib_ret */
    /* 0D00  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0D01:
    /* 0D01  cld */
    DF = 0;
L0D02:
    /* 0D02  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0D05:
    /* 0D05  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0D07:
    /* 0D07  out	dx,al */
    asm_out8(DX, AL);
L0D08:
    /* 0D08  mov	al,1 */
    AL = 0x1;
L0D0A: /* mp_nibt_set_plane */
    /* 0D0A  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L0D0D:
    /* 0D0D  out	dx,al */
    asm_out8(DX, AL);
L0D0E:
    /* 0D0E  jmp	short mp_nibt_rows */
    goto L0D1A;
L0D10: /* mp_nibt_next_plane */
    /* 0D10  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L0D12:
    /* 0D12  cmp	al,8 */
    sub8(AL, 0x8, 0);
L0D14:
    /* 0D14  jg	short mp_nibt_ret */
    if (!ZF && SF == OF) goto L0D73;
L0D16:
    /* 0D16  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0D18:
    /* 0D18  jmp	mp_nibt_set_plane */
    goto L0D0A;
L0D1A: /* mp_nibt_rows */
    /* 0D1A  push	ax */
    push16(AX);
L0D1B:
    /* 0D1B  push	si */
    push16(SI);
L0D1C:
    /* 0D1C  push	di */
    push16(DI);
L0D1D:
    /* 0D1D  push	bp */
    push16(BP);
L0D1E:
    /* 0D1E  push	ds */
    push16(asm_ds);
L0D1F:
    /* 0D1F  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0D22:
    /* 0D22  mov	ds,ax */
    SET_DS(AX);
L0D24:
    /* 0D24  mov	bp,ds:_blt_src_stride */
    BP = rw(pDS, 0x542B);
L0D28:
    /* 0D28  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0D2C:
    /* 0D2C  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0D30:
    /* 0D30  mov	dh,cl */
    DH = CL;
L0D32:
    /* 0D32  pop	ds */
    SET_DS(pop16());
L0D33: /* mp_nibt_row */
    /* 0D33  cmp	dl,ch */
    sub8(DL, CH, 0);
L0D35:
    /* 0D35  je	short mp_nibt_plane_done */
    if (ZF) goto L0D6D;
L0D37:
    /* 0D37  dec	dl */
    DL = (uint8_t)(DL - 1);
L0D39: /* mp_nibt_byte */
    /* 0D39  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L0D3A:
    /* 0D3A  mov	ah,al */
    AH = AL;
L0D3C:
    /* 0D3C  and	al,0Fh */
    AL = (uint8_t)(AL & 0xF);
L0D3E:
    /* 0D3E  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0D40:
    /* 0D40  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0D42:
    /* 0D42  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0D44:
    /* 0D44  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L0D46:
    /* 0D46  add	ax,0 */
    AX = (uint16_t)(AX + 0x0);
L0D49:
    /* 0D49  cmp	al,0 */
    sub8(AL, 0x0, 0);
L0D4B:
    /* 0D4B  je	short mp_nibt_hi */
    if (ZF) goto L0D50;
L0D4D:
    /* 0D4D  mov	es:[di],al */
    wb(pES, DI, AL);
L0D50: /* mp_nibt_hi */
    /* 0D50  cmp	ah,0 */
    sub8(AH, 0x0, 0);
L0D53:
    /* 0D53  je	short mp_nibt_advance */
    if (ZF) goto L0D59;
L0D55:
    /* 0D55  mov	es:[di+1],ah */
    wb(pES, DI + 0x1, AH);
L0D59: /* mp_nibt_advance */
    /* 0D59  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L0D5C:
    /* 0D5C  loop	mp_nibt_byte */
    if (--CX) goto L0D39;
L0D5E:
    /* 0D5E  mov	cl,dh */
    CL = DH;
L0D60:
    /* 0D60  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0D62:
    /* 0D62  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0D64:
    /* 0D64  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0D66:
    /* 0D66  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0D68:
    /* 0D68  add	di,80 */
    DI = (uint16_t)(DI + 0x50);
L0D6B:
    /* 0D6B  jmp	mp_nibt_row */
    goto L0D33;
L0D6D: /* mp_nibt_plane_done */
    /* 0D6D  pop	bp */
    BP = pop16();
L0D6E:
    /* 0D6E  pop	di */
    DI = pop16();
L0D6F:
    /* 0D6F  pop	si */
    SI = pop16();
L0D70:
    /* 0D70  pop	ax */
    AX = pop16();
L0D71:
    /* 0D71  jmp	mp_nibt_next_plane */
    goto L0D10;
L0D73: /* mp_nibt_ret */
    /* 0D73  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0D74:
    /* 0D74  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0D75:
    /* 0D75  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0D76:
    /* 0D76  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0D77: /* _blit_mem_to_page_far */
    /* 0D77  push	di */
    push16(DI);
L0D78:
    /* 0D78  push	si */
    push16(SI);
L0D79:
    /* 0D79  push	bp */
    push16(BP);
L0D7A:
    /* 0D7A  push	ds */
    push16(asm_ds);
L0D7B:
    /* 0D7B  push	es */
    push16(asm_es);
L0D7C:
    /* 0D7C  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0D7F:
    /* 0D7F  mov	ds,bx */
    SET_DS(BX);
L0D81:
    /* 0D81  mov	es,dx */
    SET_ES(DX);
L0D83:
    /* 0D83  mov	di,ax */
    DI = AX;
L0D85:
    /* 0D85  mov	bp,es:[di+BLTREQ_DST_PAGE] */
    BP = rw(pES, DI + 0xE);
L0D89:
    /* 0D89  cmp	bp,1 */
    sub16(BP, 0x1, 0);
L0D8C:
    /* 0D8C  jg	short mem_to_page_done */
    if (!ZF && SF == OF) goto L0DA2;
L0D8E:
    /* 0D8E  mov	byte ptr ds:_blt_src_kind,BLT_KIND_MEM */
    wb(pDS, 0x541F, 0x0);
L0D93:
    /* 0D93  mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    wb(pDS, 0x5420, 0x1);
L0D98:
    /* 0D98  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L0D9C:
    /* 0D9C  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0D9E:
    /* 0D9E  call	word ptr [bx+_blt_mp_mode_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x555E)), 0x0DA2)) != 0) return c;
L0DA2: /* mem_to_page_done */
    /* 0DA2  pop	es */
    SET_ES(pop16());
L0DA3:
    /* 0DA3  pop	ds */
    SET_DS(pop16());
L0DA4:
    /* 0DA4  pop	bp */
    BP = pop16();
L0DA5:
    /* 0DA5  pop	si */
    SI = pop16();
L0DA6:
    /* 0DA6  pop	di */
    DI = pop16();
L0DA7:
    /* 0DA7  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
