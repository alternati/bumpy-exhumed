/* gfxbltpm.c: replaces src/gfx/GFXBLTPM.ASM (GFXBLTPM, 0DB0..1058 of its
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

uint32_t asm_mod_GFXBLTPM(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x0DB0: goto L0DB0;
    case 0x0DB3: goto L0DB3;
    case 0x0DB6: goto L0DB6;
    case 0x0DB9: goto L0DB9;
    case 0x0DBC: goto L0DBC;
    case 0x0DBF: goto L0DBF;
    case 0x0DC3: goto L0DC3;
    case 0x0DC5: goto L0DC5;
    case 0x0DC9: goto L0DC9;
    case 0x0DCA: goto L0DCA;
    case 0x0DCC: goto L0DCC;
    case 0x0DCF: goto L0DCF;
    case 0x0DD0: goto L0DD0;
    case 0x0DD1: goto L0DD1;
    case 0x0DD4: goto L0DD4;
    case 0x0DD6: goto L0DD6;
    case 0x0DD8: goto L0DD8;
    case 0x0DDC: goto L0DDC;
    case 0x0DDD: goto L0DDD;
    case 0x0DDF: goto L0DDF;
    case 0x0DE0: goto L0DE0;
    case 0x0DE1: goto L0DE1;
    case 0x0DE4: goto L0DE4;
    case 0x0DE6: goto L0DE6;
    case 0x0DE7: goto L0DE7;
    case 0x0DE9: goto L0DE9;
    case 0x0DEC: goto L0DEC;
    case 0x0DED: goto L0DED;
    case 0x0DF0: goto L0DF0;
    case 0x0DF2: goto L0DF2;
    case 0x0DF4: goto L0DF4;
    case 0x0DF6: goto L0DF6;
    case 0x0DF8: goto L0DF8;
    case 0x0DF9: goto L0DF9;
    case 0x0DFA: goto L0DFA;
    case 0x0DFB: goto L0DFB;
    case 0x0E00: goto L0E00;
    case 0x0E02: goto L0E02;
    case 0x0E04: goto L0E04;
    case 0x0E05: goto L0E05;
    case 0x0E06: goto L0E06;
    case 0x0E07: goto L0E07;
    case 0x0E09: goto L0E09;
    case 0x0E0A: goto L0E0A;
    case 0x0E0B: goto L0E0B;
    case 0x0E0C: goto L0E0C;
    case 0x0E0F: goto L0E0F;
    case 0x0E11: goto L0E11;
    case 0x0E15: goto L0E15;
    case 0x0E19: goto L0E19;
    case 0x0E1D: goto L0E1D;
    case 0x0E1F: goto L0E1F;
    case 0x0E20: goto L0E20;
    case 0x0E23: goto L0E23;
    case 0x0E25: goto L0E25;
    case 0x0E27: goto L0E27;
    case 0x0E29: goto L0E29;
    case 0x0E2B: goto L0E2B;
    case 0x0E2D: goto L0E2D;
    case 0x0E2F: goto L0E2F;
    case 0x0E31: goto L0E31;
    case 0x0E34: goto L0E34;
    case 0x0E36: goto L0E36;
    case 0x0E38: goto L0E38;
    case 0x0E39: goto L0E39;
    case 0x0E3A: goto L0E3A;
    case 0x0E3B: goto L0E3B;
    case 0x0E3C: goto L0E3C;
    case 0x0E3D: goto L0E3D;
    case 0x0E40: goto L0E40;
    case 0x0E42: goto L0E42;
    case 0x0E46: goto L0E46;
    case 0x0E4A: goto L0E4A;
    case 0x0E4E: goto L0E4E;
    case 0x0E50: goto L0E50;
    case 0x0E51: goto L0E51;
    case 0x0E53: goto L0E53;
    case 0x0E56: goto L0E56;
    case 0x0E58: goto L0E58;
    case 0x0E5A: goto L0E5A;
    case 0x0E5C: goto L0E5C;
    case 0x0E5D: goto L0E5D;
    case 0x0E5E: goto L0E5E;
    case 0x0E61: goto L0E61;
    case 0x0E62: goto L0E62;
    case 0x0E65: goto L0E65;
    case 0x0E66: goto L0E66;
    case 0x0E68: goto L0E68;
    case 0x0E6B: goto L0E6B;
    case 0x0E6C: goto L0E6C;
    case 0x0E6F: goto L0E6F;
    case 0x0E70: goto L0E70;
    case 0x0E73: goto L0E73;
    case 0x0E75: goto L0E75;
    case 0x0E77: goto L0E77;
    case 0x0E7A: goto L0E7A;
    case 0x0E7C: goto L0E7C;
    case 0x0E7F: goto L0E7F;
    case 0x0E80: goto L0E80;
    case 0x0E83: goto L0E83;
    case 0x0E85: goto L0E85;
    case 0x0E87: goto L0E87;
    case 0x0E8A: goto L0E8A;
    case 0x0E8C: goto L0E8C;
    case 0x0E8F: goto L0E8F;
    case 0x0E90: goto L0E90;
    case 0x0E93: goto L0E93;
    case 0x0E95: goto L0E95;
    case 0x0E97: goto L0E97;
    case 0x0E9A: goto L0E9A;
    case 0x0E9C: goto L0E9C;
    case 0x0E9F: goto L0E9F;
    case 0x0EA0: goto L0EA0;
    case 0x0EA3: goto L0EA3;
    case 0x0EA5: goto L0EA5;
    case 0x0EA7: goto L0EA7;
    case 0x0EAA: goto L0EAA;
    case 0x0EAB: goto L0EAB;
    case 0x0EAE: goto L0EAE;
    case 0x0EB1: goto L0EB1;
    case 0x0EB3: goto L0EB3;
    case 0x0EB4: goto L0EB4;
    case 0x0EB5: goto L0EB5;
    case 0x0EB7: goto L0EB7;
    case 0x0EB9: goto L0EB9;
    case 0x0EBB: goto L0EBB;
    case 0x0EBE: goto L0EBE;
    case 0x0EC0: goto L0EC0;
    case 0x0EC2: goto L0EC2;
    case 0x0EC3: goto L0EC3;
    case 0x0EC4: goto L0EC4;
    case 0x0ECA: goto L0ECA;
    case 0x0ECC: goto L0ECC;
    case 0x0ED2: goto L0ED2;
    case 0x0ED4: goto L0ED4;
    case 0x0EDA: goto L0EDA;
    case 0x0EDD: goto L0EDD;
    case 0x0EDF: goto L0EDF;
    case 0x0EE0: goto L0EE0;
    case 0x0EE2: goto L0EE2;
    case 0x0EE5: goto L0EE5;
    case 0x0EE6: goto L0EE6;
    case 0x0EE9: goto L0EE9;
    case 0x0EEB: goto L0EEB;
    case 0x0EED: goto L0EED;
    case 0x0EEF: goto L0EEF;
    case 0x0EF1: goto L0EF1;
    case 0x0EF3: goto L0EF3;
    case 0x0EF4: goto L0EF4;
    case 0x0EF5: goto L0EF5;
    case 0x0EF6: goto L0EF6;
    case 0x0EF7: goto L0EF7;
    case 0x0EFA: goto L0EFA;
    case 0x0EFC: goto L0EFC;
    case 0x0F00: goto L0F00;
    case 0x0F04: goto L0F04;
    case 0x0F08: goto L0F08;
    case 0x0F0A: goto L0F0A;
    case 0x0F0B: goto L0F0B;
    case 0x0F0D: goto L0F0D;
    case 0x0F10: goto L0F10;
    case 0x0F12: goto L0F12;
    case 0x0F14: goto L0F14;
    case 0x0F16: goto L0F16;
    case 0x0F18: goto L0F18;
    case 0x0F1B: goto L0F1B;
    case 0x0F1E: goto L0F1E;
    case 0x0F21: goto L0F21;
    case 0x0F23: goto L0F23;
    case 0x0F25: goto L0F25;
    case 0x0F27: goto L0F27;
    case 0x0F29: goto L0F29;
    case 0x0F2C: goto L0F2C;
    case 0x0F2E: goto L0F2E;
    case 0x0F30: goto L0F30;
    case 0x0F31: goto L0F31;
    case 0x0F32: goto L0F32;
    case 0x0F33: goto L0F33;
    case 0x0F34: goto L0F34;
    case 0x0F35: goto L0F35;
    case 0x0F36: goto L0F36;
    case 0x0F37: goto L0F37;
    case 0x0F38: goto L0F38;
    case 0x0F39: goto L0F39;
    case 0x0F3A: goto L0F3A;
    case 0x0F3B: goto L0F3B;
    case 0x0F3C: goto L0F3C;
    case 0x0F3D: goto L0F3D;
    case 0x0F3E: goto L0F3E;
    case 0x0F3F: goto L0F3F;
    case 0x0F40: goto L0F40;
    case 0x0F43: goto L0F43;
    case 0x0F45: goto L0F45;
    case 0x0F46: goto L0F46;
    case 0x0F48: goto L0F48;
    case 0x0F4B: goto L0F4B;
    case 0x0F4C: goto L0F4C;
    case 0x0F4E: goto L0F4E;
    case 0x0F50: goto L0F50;
    case 0x0F52: goto L0F52;
    case 0x0F54: goto L0F54;
    case 0x0F56: goto L0F56;
    case 0x0F57: goto L0F57;
    case 0x0F58: goto L0F58;
    case 0x0F59: goto L0F59;
    case 0x0F5E: goto L0F5E;
    case 0x0F60: goto L0F60;
    case 0x0F62: goto L0F62;
    case 0x0F63: goto L0F63;
    case 0x0F64: goto L0F64;
    case 0x0F65: goto L0F65;
    case 0x0F67: goto L0F67;
    case 0x0F68: goto L0F68;
    case 0x0F69: goto L0F69;
    case 0x0F6A: goto L0F6A;
    case 0x0F6B: goto L0F6B;
    case 0x0F6C: goto L0F6C;
    case 0x0F6F: goto L0F6F;
    case 0x0F71: goto L0F71;
    case 0x0F75: goto L0F75;
    case 0x0F79: goto L0F79;
    case 0x0F7D: goto L0F7D;
    case 0x0F7F: goto L0F7F;
    case 0x0F80: goto L0F80;
    case 0x0F82: goto L0F82;
    case 0x0F84: goto L0F84;
    case 0x0F86: goto L0F86;
    case 0x0F87: goto L0F87;
    case 0x0F89: goto L0F89;
    case 0x0F8B: goto L0F8B;
    case 0x0F8D: goto L0F8D;
    case 0x0F8F: goto L0F8F;
    case 0x0F91: goto L0F91;
    case 0x0F92: goto L0F92;
    case 0x0F94: goto L0F94;
    case 0x0F96: goto L0F96;
    case 0x0F98: goto L0F98;
    case 0x0F9A: goto L0F9A;
    case 0x0F9C: goto L0F9C;
    case 0x0F9F: goto L0F9F;
    case 0x0FA1: goto L0FA1;
    case 0x0FA3: goto L0FA3;
    case 0x0FA4: goto L0FA4;
    case 0x0FA5: goto L0FA5;
    case 0x0FA6: goto L0FA6;
    case 0x0FA7: goto L0FA7;
    case 0x0FA9: goto L0FA9;
    case 0x0FAA: goto L0FAA;
    case 0x0FAB: goto L0FAB;
    case 0x0FAE: goto L0FAE;
    case 0x0FB0: goto L0FB0;
    case 0x0FB1: goto L0FB1;
    case 0x0FB3: goto L0FB3;
    case 0x0FB6: goto L0FB6;
    case 0x0FB7: goto L0FB7;
    case 0x0FB9: goto L0FB9;
    case 0x0FBB: goto L0FBB;
    case 0x0FBD: goto L0FBD;
    case 0x0FBF: goto L0FBF;
    case 0x0FC1: goto L0FC1;
    case 0x0FC2: goto L0FC2;
    case 0x0FC3: goto L0FC3;
    case 0x0FC4: goto L0FC4;
    case 0x0FC9: goto L0FC9;
    case 0x0FCB: goto L0FCB;
    case 0x0FCD: goto L0FCD;
    case 0x0FCE: goto L0FCE;
    case 0x0FCF: goto L0FCF;
    case 0x0FD0: goto L0FD0;
    case 0x0FD2: goto L0FD2;
    case 0x0FD3: goto L0FD3;
    case 0x0FD4: goto L0FD4;
    case 0x0FD5: goto L0FD5;
    case 0x0FD6: goto L0FD6;
    case 0x0FD7: goto L0FD7;
    case 0x0FDA: goto L0FDA;
    case 0x0FDC: goto L0FDC;
    case 0x0FE0: goto L0FE0;
    case 0x0FE4: goto L0FE4;
    case 0x0FE8: goto L0FE8;
    case 0x0FEA: goto L0FEA;
    case 0x0FEB: goto L0FEB;
    case 0x0FED: goto L0FED;
    case 0x0FEF: goto L0FEF;
    case 0x0FF1: goto L0FF1;
    case 0x0FF2: goto L0FF2;
    case 0x0FF4: goto L0FF4;
    case 0x0FF7: goto L0FF7;
    case 0x0FF9: goto L0FF9;
    case 0x0FFC: goto L0FFC;
    case 0x0FFF: goto L0FFF;
    case 0x1001: goto L1001;
    case 0x1004: goto L1004;
    case 0x1006: goto L1006;
    case 0x1009: goto L1009;
    case 0x100C: goto L100C;
    case 0x100D: goto L100D;
    case 0x100F: goto L100F;
    case 0x1011: goto L1011;
    case 0x1013: goto L1013;
    case 0x1015: goto L1015;
    case 0x1017: goto L1017;
    case 0x101A: goto L101A;
    case 0x101C: goto L101C;
    case 0x101E: goto L101E;
    case 0x101F: goto L101F;
    case 0x1020: goto L1020;
    case 0x1021: goto L1021;
    case 0x1022: goto L1022;
    case 0x1024: goto L1024;
    case 0x1025: goto L1025;
    case 0x1026: goto L1026;
    case 0x1027: goto L1027;
    case 0x1028: goto L1028;
    case 0x1029: goto L1029;
    case 0x102A: goto L102A;
    case 0x102B: goto L102B;
    case 0x102C: goto L102C;
    case 0x102D: goto L102D;
    case 0x1030: goto L1030;
    case 0x1032: goto L1032;
    case 0x1034: goto L1034;
    case 0x1036: goto L1036;
    case 0x1039: goto L1039;
    case 0x103C: goto L103C;
    case 0x103E: goto L103E;
    case 0x1043: goto L1043;
    case 0x1048: goto L1048;
    case 0x104C: goto L104C;
    case 0x104E: goto L104E;
    case 0x1052: goto L1052;
    case 0x1053: goto L1053;
    case 0x1054: goto L1054;
    case 0x1055: goto L1055;
    case 0x1056: goto L1056;
    case 0x1057: goto L1057;
    default: asm_bad_entry("GFXBLTPM.ASM", entry);
    }
L0DB0: /* _blt_pm_planar */
    /* 0DB0  mov	si,offset DGROUP:_blt_pm_vga_regs */
    SI = 0x56A4;
L0DB3:
    /* 0DB3  call	near ptr _vga_regs_load */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x064D), 0x0DB6)) != 0) return c;
L0DB6:
    /* 0DB6  mov	cx,2 */
    CX = 0x2;
L0DB9:
    /* 0DB9  call	near ptr _blt_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0427), 0x0DBC)) != 0) return c;
L0DBC:
    /* 0DBC  mov	ax,ds:_blt_dst_stride */
    AX = rw(pDS, 0x5429);
L0DBF:
    /* 0DBF  mul	word ptr ds:_blt_dst_h */
    mul16(rw(pDS, 0x5425));
L0DC3:
    /* 0DC3  mov	bp,ax */
    BP = AX;
L0DC5:
    /* 0DC5  mov	bx,es:[di+BLTREQ_OP] */
    BX = rw(pES, DI + 0x1C);
L0DC9:
    /* 0DC9  push	bx */
    push16(BX);
L0DCA:
    /* 0DCA  mov	bx,di */
    BX = DI;
L0DCC:
    /* 0DCC  call	near ptr _blt_set_ptrs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x052D), 0x0DCF)) != 0) return c;
L0DCF:
    /* 0DCF  pop	bx */
    BX = pop16();
L0DD0:
    /* 0DD0  push	ds */
    push16(asm_ds);
L0DD1:
    /* 0DD1  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0DD4:
    /* 0DD4  mov	ds,ax */
    SET_DS(AX);
L0DD6:
    /* 0DD6  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0DD8:
    /* 0DD8  mov	ax,word ptr [bx+_blt_pm_op_jt] */
    AX = rw(pDS, BX + 0x568A);
L0DDC:
    /* 0DDC  pop	ds */
    SET_DS(pop16());
L0DDD:
    /* 0DDD  call	ax */
    if ((c = asm_call(ASM_JMP(0x0AB9, AX), 0x0DDF)) != 0) return c;
L0DDF:
    /* 0DDF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0DE0: /* _blt_pm_copy */
    /* 0DE0  cld */
    DF = 0;
L0DE1:
    /* 0DE1  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0DE4:
    /* 0DE4  mov	al,GC_READ_MAP */
    AL = 0x4;
L0DE6:
    /* 0DE6  out	dx,al */
    asm_out8(DX, AL);
L0DE7:
    /* 0DE7  mov	al,0 */
    AL = 0x0;
L0DE9: /* pm_copy_plane_loop */
    /* 0DE9  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L0DEC:
    /* 0DEC  out	dx,al */
    asm_out8(DX, AL);
L0DED:
    /* 0DED  call	near ptr _blt_pm_copy_plane */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0E09), 0x0DF0)) != 0) return c;
L0DF0:
    /* 0DF0  inc	al */
    AL = (uint8_t)(AL + 1);
L0DF2:
    /* 0DF2  cmp	al,3 */
    sub8(AL, 0x3, 0);
L0DF4:
    /* 0DF4  jg	short pm_copy_ret */
    if (!ZF && SF == OF) goto L0E3B;
L0DF6:
    /* 0DF6  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0DF8:
    /* 0DF8  push	ax */
    push16(AX);
L0DF9:
    /* 0DF9  push	bx */
    push16(BX);
L0DFA:
    /* 0DFA  push	dx */
    push16(DX);
L0DFB:
    /* 0DFB  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0E00)) != 0) return c;
L0E00:
    /* 0E00  mov	es,dx */
    SET_ES(DX);
L0E02:
    /* 0E02  mov	di,ax */
    DI = AX;
L0E04:
    /* 0E04  pop	dx */
    DX = pop16();
L0E05:
    /* 0E05  pop	bx */
    BX = pop16();
L0E06:
    /* 0E06  pop	ax */
    AX = pop16();
L0E07:
    /* 0E07  jmp	pm_copy_plane_loop */
    goto L0DE9;
L0E09: /* _blt_pm_copy_plane */
    /* 0E09  push	si */
    push16(SI);
L0E0A:
    /* 0E0A  push	di */
    push16(DI);
L0E0B:
    /* 0E0B  push	ds */
    push16(asm_ds);
L0E0C:
    /* 0E0C  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0E0F:
    /* 0E0F  mov	ds,bx */
    SET_DS(BX);
L0E11:
    /* 0E11  mov	bx,ds:_blt_dst_stride */
    BX = rw(pDS, 0x5429);
L0E15:
    /* 0E15  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0E19:
    /* 0E19  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0E1D:
    /* 0E1D  mov	dh,cl */
    DH = CL;
L0E1F:
    /* 0E1F  pop	ds */
    SET_DS(pop16());
L0E20: /* pm_copy_row */
    /* 0E20  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L0E23:
    /* 0E23  je	short pm_copy_plane_done */
    if (ZF) goto L0E38;
L0E25:
    /* 0E25  dec	dl */
    DL = (uint8_t)(DL - 1);
L0E27:
    /* 0E27  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0E29:
    /* 0E29  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L0E2B:
    /* 0E2B  mov	cl,dh */
    CL = DH;
L0E2D:
    /* 0E2D  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0E2F:
    /* 0E2F  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0E31:
    /* 0E31  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L0E34:
    /* 0E34  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0E36:
    /* 0E36  jmp	pm_copy_row */
    goto L0E20;
L0E38: /* pm_copy_plane_done */
    /* 0E38  pop	di */
    DI = pop16();
L0E39:
    /* 0E39  pop	si */
    SI = pop16();
L0E3A:
    /* 0E3A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0E3B: /* pm_copy_ret */
    /* 0E3B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0E3C: /* _blt_pm_masked */
    /* 0E3C  push	ds */
    push16(asm_ds);
L0E3D:
    /* 0E3D  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0E40:
    /* 0E40  mov	ds,ax */
    SET_DS(AX);
L0E42:
    /* 0E42  mov	bx,ds:_blt_dst_stride */
    BX = rw(pDS, 0x5429);
L0E46:
    /* 0E46  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0E4A:
    /* 0E4A  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0E4E:
    /* 0E4E  mov	dh,cl */
    DH = CL;
L0E50:
    /* 0E50  pop	ds */
    SET_DS(pop16());
L0E51:
    /* 0E51  jcxz	short pm_msk_done */
    if (!CX) goto L0EC2;
L0E53: /* pm_msk_row */
    /* 0E53  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L0E56:
    /* 0E56  je	short pm_msk_done */
    if (ZF) goto L0EC2;
L0E58:
    /* 0E58  dec	dl */
    DL = (uint8_t)(DL - 1);
L0E5A:
    /* 0E5A  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0E5C:
    /* 0E5C  push	bx */
    push16(BX);
L0E5D:
    /* 0E5D  push	dx */
    push16(DX);
L0E5E:
    /* 0E5E  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0E61: /* pm_msk_word */
    /* 0E61  push	di */
    push16(DI);
L0E62:
    /* 0E62  mov	ax,(8 shl 8) or GC_MODE */
    AX = 0x805;
L0E65:
    /* 0E65  out	dx,ax */
    asm_out16(DX, AX);
L0E66:
    /* 0E66  mov	bx,[si] */
    BX = rw(pDS, SI);
L0E68:
    /* 0E68  mov	ax,5 */
    AX = 0x5;
L0E6B:
    /* 0E6B  out	dx,ax */
    asm_out16(DX, AX);
L0E6C:
    /* 0E6C  mov	ax,4 */
    AX = 0x4;
L0E6F:
    /* 0E6F  out	dx,ax */
    asm_out16(DX, AX);
L0E70:
    /* 0E70  mov	ax,es:[di] */
    AX = rw(pES, DI);
L0E73:
    /* 0E73  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L0E75:
    /* 0E75  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0E77:
    /* 0E77  mov	es:[di],ax */
    ww(pES, DI, AX);
L0E7A:
    /* 0E7A  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0E7C:
    /* 0E7C  mov	ax,(1 shl 8) or GC_READ_MAP */
    AX = 0x104;
L0E7F:
    /* 0E7F  out	dx,ax */
    asm_out16(DX, AX);
L0E80:
    /* 0E80  mov	ax,es:[di] */
    AX = rw(pES, DI);
L0E83:
    /* 0E83  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L0E85:
    /* 0E85  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0E87:
    /* 0E87  mov	es:[di],ax */
    ww(pES, DI, AX);
L0E8A:
    /* 0E8A  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0E8C:
    /* 0E8C  mov	ax,(2 shl 8) or GC_READ_MAP */
    AX = 0x204;
L0E8F:
    /* 0E8F  out	dx,ax */
    asm_out16(DX, AX);
L0E90:
    /* 0E90  mov	ax,es:[di] */
    AX = rw(pES, DI);
L0E93:
    /* 0E93  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L0E95:
    /* 0E95  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0E97:
    /* 0E97  mov	es:[di],ax */
    ww(pES, DI, AX);
L0E9A:
    /* 0E9A  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0E9C:
    /* 0E9C  mov	ax,(3 shl 8) or GC_READ_MAP */
    AX = 0x304;
L0E9F:
    /* 0E9F  out	dx,ax */
    asm_out16(DX, AX);
L0EA0:
    /* 0EA0  mov	ax,es:[di] */
    AX = rw(pES, DI);
L0EA3:
    /* 0EA3  and	ax,bx */
    AX = (uint16_t)(AX & BX);
L0EA5:
    /* 0EA5  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0EA7:
    /* 0EA7  mov	es:[di],ax */
    ww(pES, DI, AX);
L0EAA:
    /* 0EAA  pop	di */
    DI = pop16();
L0EAB:
    /* 0EAB  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L0EAE:
    /* 0EAE  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L0EB1:
    /* 0EB1  loop	pm_msk_word */
    if (--CX) goto L0E61;
L0EB3:
    /* 0EB3  pop	dx */
    DX = pop16();
L0EB4:
    /* 0EB4  pop	bx */
    BX = pop16();
L0EB5:
    /* 0EB5  mov	cl,dh */
    CL = DH;
L0EB7:
    /* 0EB7  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0EB9:
    /* 0EB9  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0EBB:
    /* 0EBB  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L0EBE:
    /* 0EBE  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0EC0:
    /* 0EC0  jmp	pm_msk_row */
    goto L0E53;
L0EC2: /* pm_msk_done */
    /* 0EC2  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0EC3: /* blt_pm_op_special */
    /* 0EC3  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0EC4: /* _blt_pm_and */
    /* 0EC4  mov	byte ptr cs:pm_logic_patch+1,OPC_AND */
    wb(CODE_GFX, 0xF19, 0x21);
L0ECA:
    /* 0ECA  jmp	short pm_logic_start */
    goto L0EDA;
L0ECC: /* _blt_pm_or */
    /* 0ECC  mov	byte ptr cs:pm_logic_patch+1,OPC_OR */
    wb(CODE_GFX, 0xF19, 0x9);
L0ED2:
    /* 0ED2  jmp	short pm_logic_start */
    goto L0EDA;
L0ED4: /* _blt_pm_xor */
    /* 0ED4  mov	byte ptr cs:pm_logic_patch+1,OPC_XOR */
    wb(CODE_GFX, 0xF19, 0x31);
L0EDA: /* pm_logic_start */
    /* 0EDA  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0EDD:
    /* 0EDD  mov	al,GC_READ_MAP */
    AL = 0x4;
L0EDF:
    /* 0EDF  out	dx,al */
    asm_out8(DX, AL);
L0EE0:
    /* 0EE0  mov	al,0 */
    AL = 0x0;
L0EE2: /* pm_logic_plane_loop */
    /* 0EE2  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L0EE5:
    /* 0EE5  out	dx,al */
    asm_out8(DX, AL);
L0EE6:
    /* 0EE6  call	pm_logic_plane */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0EF3), 0x0EE9)) != 0) return c;
L0EE9:
    /* 0EE9  inc	al */
    AL = (uint8_t)(AL + 1);
L0EEB:
    /* 0EEB  cmp	al,3 */
    sub8(AL, 0x3, 0);
L0EED:
    /* 0EED  jg	short pm_logic_done */
    if (!ZF && SF == OF) goto L0F34;
L0EEF:
    /* 0EEF  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0EF1:
    /* 0EF1  jmp	pm_logic_plane_loop */
    goto L0EE2;
L0EF3: /* pm_logic_plane */
    /* 0EF3  push	ax */
    push16(AX);
L0EF4:
    /* 0EF4  push	si */
    push16(SI);
L0EF5:
    /* 0EF5  push	di */
    push16(DI);
L0EF6:
    /* 0EF6  push	ds */
    push16(asm_ds);
L0EF7:
    /* 0EF7  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0EFA:
    /* 0EFA  mov	ds,ax */
    SET_DS(AX);
L0EFC:
    /* 0EFC  mov	bx,ds:_blt_dst_stride */
    BX = rw(pDS, 0x5429);
L0F00:
    /* 0F00  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0F04:
    /* 0F04  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0F08:
    /* 0F08  mov	dh,cl */
    DH = CL;
L0F0A:
    /* 0F0A  pop	ds */
    SET_DS(pop16());
L0F0B:
    /* 0F0B  jcxz	short pm_logic_plane_done */
    if (!CX) goto L0F30;
L0F0D: /* pm_logic_row */
    /* 0F0D  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L0F10:
    /* 0F10  je	short pm_logic_plane_done */
    if (ZF) goto L0F30;
L0F12:
    /* 0F12  dec	dl */
    DL = (uint8_t)(DL - 1);
L0F14:
    /* 0F14  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0F16: /* pm_logic_word */
    /* 0F16  mov	ax,[si] */
    AX = rw(pDS, SI);
L0F18: /* pm_logic_patch */
    /* 0F18  and	es:[di],ax */
    /* by hand: and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1 */
    { uint8_t op_ = CODE_GFX[0x0F19]; uint16_t v_ = rw(pES, DI);
      v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));
      ww(pES, DI, v_); }
L0F1B:
    /* 0F1B  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L0F1E:
    /* 0F1E  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L0F21:
    /* 0F21  loop	pm_logic_word */
    if (--CX) goto L0F16;
L0F23:
    /* 0F23  mov	cl,dh */
    CL = DH;
L0F25:
    /* 0F25  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0F27:
    /* 0F27  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0F29:
    /* 0F29  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L0F2C:
    /* 0F2C  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0F2E:
    /* 0F2E  jmp	pm_logic_row */
    goto L0F0D;
L0F30: /* pm_logic_plane_done */
    /* 0F30  pop	di */
    DI = pop16();
L0F31:
    /* 0F31  pop	si */
    SI = pop16();
L0F32:
    /* 0F32  pop	ax */
    AX = pop16();
L0F33:
    /* 0F33  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F34: /* pm_logic_done */
    /* 0F34  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F35: /* blt_pm_op_none */
    /* 0F35  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F36: /* blt_pm_mode_cga */
    /* 0F36  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F37: /* blt_pm_nop_copy */
    /* 0F37  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F38: /* blt_pm_nop_masked */
    /* 0F38  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F39: /* blt_pm_nop_special */
    /* 0F39  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3A: /* blt_pm_nop_or */
    /* 0F3A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3B: /* blt_pm_nop_none */
    /* 0F3B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3C: /* blt_pm_mode_tandy */
    /* 0F3C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3D: /* blt_pm_mode_mcga */
    /* 0F3D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3E: /* blt_pm_mode_vga256 */
    /* 0F3E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F3F:
    /* 0F3F  cld */
    DF = 0;
L0F40:
    /* 0F40  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0F43:
    /* 0F43  mov	al,GC_READ_MAP */
    AL = 0x4;
L0F45:
    /* 0F45  out	dx,al */
    asm_out8(DX, AL);
L0F46:
    /* 0F46  mov	al,0 */
    AL = 0x0;
L0F48: /* pm_dead_pack_plane */
    /* 0F48  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L0F4B:
    /* 0F4B  out	dx,al */
    asm_out8(DX, AL);
L0F4C:
    /* 0F4C  jmp	short pm_dead_pack_rows */
    goto L0F67;
L0F4E: /* pm_dead_pack_next_plane */
    /* 0F4E  inc	al */
    AL = (uint8_t)(AL + 1);
L0F50:
    /* 0F50  cmp	al,3 */
    sub8(AL, 0x3, 0);
L0F52:
    /* 0F52  jg	short pm_dead_pack_done */
    if (!ZF && SF == OF) goto L0FA9;
L0F54:
    /* 0F54  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0F56:
    /* 0F56  push	ax */
    push16(AX);
L0F57:
    /* 0F57  push	bx */
    push16(BX);
L0F58:
    /* 0F58  push	dx */
    push16(DX);
L0F59:
    /* 0F59  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0F5E)) != 0) return c;
L0F5E:
    /* 0F5E  mov	es,dx */
    SET_ES(DX);
L0F60:
    /* 0F60  mov	di,ax */
    DI = AX;
L0F62:
    /* 0F62  pop	dx */
    DX = pop16();
L0F63:
    /* 0F63  pop	bx */
    BX = pop16();
L0F64:
    /* 0F64  pop	ax */
    AX = pop16();
L0F65:
    /* 0F65  jmp	pm_dead_pack_plane */
    goto L0F48;
L0F67: /* pm_dead_pack_rows */
    /* 0F67  push	ax */
    push16(AX);
L0F68:
    /* 0F68  push	si */
    push16(SI);
L0F69:
    /* 0F69  push	di */
    push16(DI);
L0F6A:
    /* 0F6A  push	bp */
    push16(BP);
L0F6B:
    /* 0F6B  push	ds */
    push16(asm_ds);
L0F6C:
    /* 0F6C  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0F6F:
    /* 0F6F  mov	ds,ax */
    SET_DS(AX);
L0F71:
    /* 0F71  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0F75:
    /* 0F75  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0F79:
    /* 0F79  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0F7D:
    /* 0F7D  mov	dh,cl */
    DH = CL;
L0F7F:
    /* 0F7F  pop	ds */
    SET_DS(pop16());
L0F80: /* pm_dead_pack_row */
    /* 0F80  cmp	dl,ch */
    sub8(DL, CH, 0);
L0F82:
    /* 0F82  je	short pm_dead_pack_rows_done */
    if (ZF) goto L0FA3;
L0F84:
    /* 0F84  dec	dl */
    DL = (uint8_t)(DL - 1);
L0F86: /* pm_dead_pack_byte */
    /* 0F86  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L0F87:
    /* 0F87  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0F89:
    /* 0F89  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0F8B:
    /* 0F8B  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0F8D:
    /* 0F8D  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0F8F:
    /* 0F8F  or	al,ah */
    AL = (uint8_t)(AL | AH);
L0F91:
    /* 0F91  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L0F92:
    /* 0F92  loop	pm_dead_pack_byte */
    if (--CX) goto L0F86;
L0F94:
    /* 0F94  mov	cl,dh */
    CL = DH;
L0F96:
    /* 0F96  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0F98:
    /* 0F98  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0F9A:
    /* 0F9A  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0F9C:
    /* 0F9C  add	si,80 */
    SI = (uint16_t)(SI + 0x50);
L0F9F:
    /* 0F9F  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0FA1:
    /* 0FA1  jmp	pm_dead_pack_row */
    goto L0F80;
L0FA3: /* pm_dead_pack_rows_done */
    /* 0FA3  pop	bp */
    BP = pop16();
L0FA4:
    /* 0FA4  pop	di */
    DI = pop16();
L0FA5:
    /* 0FA5  pop	si */
    SI = pop16();
L0FA6:
    /* 0FA6  pop	ax */
    AX = pop16();
L0FA7:
    /* 0FA7  jmp	pm_dead_pack_next_plane */
    goto L0F4E;
L0FA9: /* pm_dead_pack_done */
    /* 0FA9  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0FAA:
    /* 0FAA  cld */
    DF = 0;
L0FAB:
    /* 0FAB  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0FAE:
    /* 0FAE  mov	al,GC_READ_MAP */
    AL = 0x4;
L0FB0:
    /* 0FB0  out	dx,al */
    asm_out8(DX, AL);
L0FB1:
    /* 0FB1  mov	al,0 */
    AL = 0x0;
L0FB3: /* pm_dead_msk_plane */
    /* 0FB3  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L0FB6:
    /* 0FB6  out	dx,al */
    asm_out8(DX, AL);
L0FB7:
    /* 0FB7  jmp	short pm_dead_msk_rows */
    goto L0FD2;
L0FB9: /* pm_dead_msk_next_plane */
    /* 0FB9  inc	al */
    AL = (uint8_t)(AL + 1);
L0FBB:
    /* 0FBB  cmp	al,3 */
    sub8(AL, 0x3, 0);
L0FBD:
    /* 0FBD  jg	short pm_dead_msk_done */
    if (!ZF && SF == OF) goto L1024;
L0FBF:
    /* 0FBF  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0FC1:
    /* 0FC1  push	ax */
    push16(AX);
L0FC2:
    /* 0FC2  push	bx */
    push16(BX);
L0FC3:
    /* 0FC3  push	dx */
    push16(DX);
L0FC4:
    /* 0FC4  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0FC9)) != 0) return c;
L0FC9:
    /* 0FC9  mov	es,dx */
    SET_ES(DX);
L0FCB:
    /* 0FCB  mov	di,ax */
    DI = AX;
L0FCD:
    /* 0FCD  pop	dx */
    DX = pop16();
L0FCE:
    /* 0FCE  pop	bx */
    BX = pop16();
L0FCF:
    /* 0FCF  pop	ax */
    AX = pop16();
L0FD0:
    /* 0FD0  jmp	pm_dead_msk_plane */
    goto L0FB3;
L0FD2: /* pm_dead_msk_rows */
    /* 0FD2  push	ax */
    push16(AX);
L0FD3:
    /* 0FD3  push	si */
    push16(SI);
L0FD4:
    /* 0FD4  push	di */
    push16(DI);
L0FD5:
    /* 0FD5  push	bp */
    push16(BP);
L0FD6:
    /* 0FD6  push	ds */
    push16(asm_ds);
L0FD7:
    /* 0FD7  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0FDA:
    /* 0FDA  mov	ds,ax */
    SET_DS(AX);
L0FDC:
    /* 0FDC  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0FE0:
    /* 0FE0  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0FE4:
    /* 0FE4  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0FE8:
    /* 0FE8  mov	dh,cl */
    DH = CL;
L0FEA:
    /* 0FEA  pop	ds */
    SET_DS(pop16());
L0FEB: /* pm_dead_msk_row */
    /* 0FEB  cmp	dl,ch */
    sub8(DL, CH, 0);
L0FED:
    /* 0FED  je	short pm_dead_msk_rows_done */
    if (ZF) goto L101E;
L0FEF:
    /* 0FEF  dec	dl */
    DL = (uint8_t)(DL - 1);
L0FF1: /* pm_dead_msk_byte */
    /* 0FF1  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L0FF2:
    /* 0FF2  mov	ah,al */
    AH = AL;
L0FF4:
    /* 0FF4  test	ah,0Fh */
    logic8((uint8_t)(AH & 0xF));
L0FF7:
    /* 0FF7  je	short pm_dead_msk_low_done */
    if (ZF) goto L0FFC;
L0FF9:
    /* 0FF9  or	ah,0Fh */
    AH = (uint8_t)(AH | 0xF);
L0FFC: /* pm_dead_msk_low_done */
    /* 0FFC  test	ah,0F0h */
    logic8((uint8_t)(AH & 0xF0));
L0FFF:
    /* 0FFF  je	short pm_dead_msk_high_done */
    if (ZF) goto L1004;
L1001:
    /* 1001  or	ah,0F0h */
    AH = (uint8_t)(AH | 0xF0);
L1004: /* pm_dead_msk_high_done */
    /* 1004  not	ah */
    AH = (uint8_t)~AH;
L1006:
    /* 1006  and	es:[di],ah */
    wb(pES, DI, (uint8_t)(rb(pES, DI) & AH));
L1009:
    /* 1009  or	es:[di],al */
    wb(pES, DI, (uint8_t)(rb(pES, DI) | AL));
L100C:
    /* 100C  inc	di */
    DI = (uint16_t)(DI + 1);
L100D:
    /* 100D  loop	pm_dead_msk_byte */
    if (--CX) goto L0FF1;
L100F:
    /* 100F  mov	cl,dh */
    CL = DH;
L1011:
    /* 1011  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L1013:
    /* 1013  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L1015:
    /* 1015  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L1017:
    /* 1017  add	si,80 */
    SI = (uint16_t)(SI + 0x50);
L101A:
    /* 101A  add	di,bp */
    DI = (uint16_t)(DI + BP);
L101C:
    /* 101C  jmp	pm_dead_msk_row */
    goto L0FEB;
L101E: /* pm_dead_msk_rows_done */
    /* 101E  pop	bp */
    BP = pop16();
L101F:
    /* 101F  pop	di */
    DI = pop16();
L1020:
    /* 1020  pop	si */
    SI = pop16();
L1021:
    /* 1021  pop	ax */
    AX = pop16();
L1022:
    /* 1022  jmp	pm_dead_msk_next_plane */
    goto L0FB9;
L1024: /* pm_dead_msk_done */
    /* 1024  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1025:
    /* 1025  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1026:
    /* 1026  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1027:
    /* 1027  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1028: /* _blit_page_to_mem_far */
    /* 1028  push	di */
    push16(DI);
L1029:
    /* 1029  push	si */
    push16(SI);
L102A:
    /* 102A  push	bp */
    push16(BP);
L102B:
    /* 102B  push	ds */
    push16(asm_ds);
L102C:
    /* 102C  push	es */
    push16(asm_es);
L102D:
    /* 102D  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1030:
    /* 1030  mov	ds,bx */
    SET_DS(BX);
L1032:
    /* 1032  mov	es,dx */
    SET_ES(DX);
L1034:
    /* 1034  mov	di,ax */
    DI = AX;
L1036:
    /* 1036  mov	bp,es:[di] */
    BP = rw(pES, DI);
L1039:
    /* 1039  cmp	bp,1 */
    sub16(BP, 0x1, 0);
L103C:
    /* 103C  jg	short page_to_mem_done */
    if (!ZF && SF == OF) goto L1052;
L103E:
    /* 103E  mov	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE */
    wb(pDS, 0x541F, 0x1);
L1043:
    /* 1043  mov	byte ptr ds:_blt_dst_kind,BLT_KIND_MEM */
    wb(pDS, 0x5420, 0x0);
L1048:
    /* 1048  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L104C:
    /* 104C  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L104E:
    /* 104E  call	word ptr [bx+_blt_pm_mode_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x5698)), 0x1052)) != 0) return c;
L1052: /* page_to_mem_done */
    /* 1052  pop	es */
    SET_ES(pop16());
L1053:
    /* 1053  pop	ds */
    SET_DS(pop16());
L1054:
    /* 1054  pop	bp */
    BP = pop16();
L1055:
    /* 1055  pop	si */
    SI = pop16();
L1056:
    /* 1056  pop	di */
    DI = pop16();
L1057:
    /* 1057  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
