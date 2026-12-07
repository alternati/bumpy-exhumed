/* gfxbltmm.c: replaces src/gfx/GFXBLTMM.ASM (GFXBLTMM, 07F0..0A9E of its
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

uint32_t asm_mod_GFXBLTMM(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x07F0: goto L07F0;
    case 0x07F3: goto L07F3;
    case 0x07F6: goto L07F6;
    case 0x07F9: goto L07F9;
    case 0x07FD: goto L07FD;
    case 0x07FF: goto L07FF;
    case 0x0802: goto L0802;
    case 0x0806: goto L0806;
    case 0x0808: goto L0808;
    case 0x080C: goto L080C;
    case 0x080F: goto L080F;
    case 0x0810: goto L0810;
    case 0x0811: goto L0811;
    case 0x0813: goto L0813;
    case 0x0816: goto L0816;
    case 0x0818: goto L0818;
    case 0x081A: goto L081A;
    case 0x081E: goto L081E;
    case 0x081F: goto L081F;
    case 0x0820: goto L0820;
    case 0x0822: goto L0822;
    case 0x0823: goto L0823;
    case 0x0824: goto L0824;
    case 0x0826: goto L0826;
    case 0x0829: goto L0829;
    case 0x082B: goto L082B;
    case 0x082E: goto L082E;
    case 0x0830: goto L0830;
    case 0x0832: goto L0832;
    case 0x0834: goto L0834;
    case 0x0835: goto L0835;
    case 0x0836: goto L0836;
    case 0x0837: goto L0837;
    case 0x0838: goto L0838;
    case 0x0839: goto L0839;
    case 0x083B: goto L083B;
    case 0x083D: goto L083D;
    case 0x083F: goto L083F;
    case 0x0844: goto L0844;
    case 0x0846: goto L0846;
    case 0x0848: goto L0848;
    case 0x0849: goto L0849;
    case 0x084A: goto L084A;
    case 0x084F: goto L084F;
    case 0x0851: goto L0851;
    case 0x0853: goto L0853;
    case 0x0854: goto L0854;
    case 0x0855: goto L0855;
    case 0x0856: goto L0856;
    case 0x0858: goto L0858;
    case 0x0859: goto L0859;
    case 0x085A: goto L085A;
    case 0x085B: goto L085B;
    case 0x085C: goto L085C;
    case 0x085D: goto L085D;
    case 0x0860: goto L0860;
    case 0x0862: goto L0862;
    case 0x0866: goto L0866;
    case 0x086A: goto L086A;
    case 0x086E: goto L086E;
    case 0x0872: goto L0872;
    case 0x0874: goto L0874;
    case 0x0875: goto L0875;
    case 0x0878: goto L0878;
    case 0x087A: goto L087A;
    case 0x087C: goto L087C;
    case 0x087E: goto L087E;
    case 0x0880: goto L0880;
    case 0x0882: goto L0882;
    case 0x0884: goto L0884;
    case 0x0886: goto L0886;
    case 0x0888: goto L0888;
    case 0x088A: goto L088A;
    case 0x088C: goto L088C;
    case 0x088D: goto L088D;
    case 0x088E: goto L088E;
    case 0x088F: goto L088F;
    case 0x0890: goto L0890;
    case 0x0891: goto L0891;
    case 0x0892: goto L0892;
    case 0x0893: goto L0893;
    case 0x0896: goto L0896;
    case 0x0898: goto L0898;
    case 0x089B: goto L089B;
    case 0x089F: goto L089F;
    case 0x08A2: goto L08A2;
    case 0x08A6: goto L08A6;
    case 0x08AA: goto L08AA;
    case 0x08AC: goto L08AC;
    case 0x08AD: goto L08AD;
    case 0x08AF: goto L08AF;
    case 0x08B2: goto L08B2;
    case 0x08B4: goto L08B4;
    case 0x08B6: goto L08B6;
    case 0x08B8: goto L08B8;
    case 0x08B9: goto L08B9;
    case 0x08BA: goto L08BA;
    case 0x08BC: goto L08BC;
    case 0x08BE: goto L08BE;
    case 0x08C0: goto L08C0;
    case 0x08C2: goto L08C2;
    case 0x08C4: goto L08C4;
    case 0x08C6: goto L08C6;
    case 0x08C8: goto L08C8;
    case 0x08CA: goto L08CA;
    case 0x08CC: goto L08CC;
    case 0x08CE: goto L08CE;
    case 0x08D0: goto L08D0;
    case 0x08D3: goto L08D3;
    case 0x08D5: goto L08D5;
    case 0x08D7: goto L08D7;
    case 0x08DA: goto L08DA;
    case 0x08DC: goto L08DC;
    case 0x08DE: goto L08DE;
    case 0x08E1: goto L08E1;
    case 0x08E3: goto L08E3;
    case 0x08E5: goto L08E5;
    case 0x08E8: goto L08E8;
    case 0x08EA: goto L08EA;
    case 0x08EC: goto L08EC;
    case 0x08EF: goto L08EF;
    case 0x08F1: goto L08F1;
    case 0x08F3: goto L08F3;
    case 0x08F6: goto L08F6;
    case 0x08F8: goto L08F8;
    case 0x08FA: goto L08FA;
    case 0x08FD: goto L08FD;
    case 0x08FF: goto L08FF;
    case 0x0901: goto L0901;
    case 0x0904: goto L0904;
    case 0x0907: goto L0907;
    case 0x090A: goto L090A;
    case 0x090C: goto L090C;
    case 0x090D: goto L090D;
    case 0x090E: goto L090E;
    case 0x0910: goto L0910;
    case 0x0912: goto L0912;
    case 0x0914: goto L0914;
    case 0x0916: goto L0916;
    case 0x091B: goto L091B;
    case 0x091D: goto L091D;
    case 0x091E: goto L091E;
    case 0x091F: goto L091F;
    case 0x0925: goto L0925;
    case 0x0927: goto L0927;
    case 0x092D: goto L092D;
    case 0x092F: goto L092F;
    case 0x0935: goto L0935;
    case 0x0937: goto L0937;
    case 0x093A: goto L093A;
    case 0x093C: goto L093C;
    case 0x093F: goto L093F;
    case 0x0941: goto L0941;
    case 0x0943: goto L0943;
    case 0x0945: goto L0945;
    case 0x0947: goto L0947;
    case 0x0948: goto L0948;
    case 0x0949: goto L0949;
    case 0x094A: goto L094A;
    case 0x094B: goto L094B;
    case 0x094C: goto L094C;
    case 0x094D: goto L094D;
    case 0x0950: goto L0950;
    case 0x0952: goto L0952;
    case 0x0956: goto L0956;
    case 0x095A: goto L095A;
    case 0x095E: goto L095E;
    case 0x0962: goto L0962;
    case 0x0964: goto L0964;
    case 0x0965: goto L0965;
    case 0x0967: goto L0967;
    case 0x096A: goto L096A;
    case 0x096C: goto L096C;
    case 0x096E: goto L096E;
    case 0x0970: goto L0970;
    case 0x0972: goto L0972;
    case 0x0975: goto L0975;
    case 0x0978: goto L0978;
    case 0x097B: goto L097B;
    case 0x097D: goto L097D;
    case 0x097F: goto L097F;
    case 0x0981: goto L0981;
    case 0x0983: goto L0983;
    case 0x0985: goto L0985;
    case 0x0987: goto L0987;
    case 0x0989: goto L0989;
    case 0x098A: goto L098A;
    case 0x098B: goto L098B;
    case 0x098C: goto L098C;
    case 0x098D: goto L098D;
    case 0x098E: goto L098E;
    case 0x098F: goto L098F;
    case 0x0990: goto L0990;
    case 0x0991: goto L0991;
    case 0x0992: goto L0992;
    case 0x0993: goto L0993;
    case 0x0994: goto L0994;
    case 0x0995: goto L0995;
    case 0x0996: goto L0996;
    case 0x0997: goto L0997;
    case 0x0998: goto L0998;
    case 0x0999: goto L0999;
    case 0x099A: goto L099A;
    case 0x099B: goto L099B;
    case 0x099D: goto L099D;
    case 0x099F: goto L099F;
    case 0x09A1: goto L09A1;
    case 0x09A4: goto L09A4;
    case 0x09A6: goto L09A6;
    case 0x09A8: goto L09A8;
    case 0x09AA: goto L09AA;
    case 0x09AB: goto L09AB;
    case 0x09AC: goto L09AC;
    case 0x09AD: goto L09AD;
    case 0x09AE: goto L09AE;
    case 0x09AF: goto L09AF;
    case 0x09B1: goto L09B1;
    case 0x09B3: goto L09B3;
    case 0x09B5: goto L09B5;
    case 0x09BA: goto L09BA;
    case 0x09BC: goto L09BC;
    case 0x09BE: goto L09BE;
    case 0x09BF: goto L09BF;
    case 0x09C0: goto L09C0;
    case 0x09C5: goto L09C5;
    case 0x09C7: goto L09C7;
    case 0x09C9: goto L09C9;
    case 0x09CA: goto L09CA;
    case 0x09CB: goto L09CB;
    case 0x09CC: goto L09CC;
    case 0x09CE: goto L09CE;
    case 0x09CF: goto L09CF;
    case 0x09D0: goto L09D0;
    case 0x09D1: goto L09D1;
    case 0x09D2: goto L09D2;
    case 0x09D3: goto L09D3;
    case 0x09D6: goto L09D6;
    case 0x09D8: goto L09D8;
    case 0x09DC: goto L09DC;
    case 0x09E0: goto L09E0;
    case 0x09E4: goto L09E4;
    case 0x09E8: goto L09E8;
    case 0x09EA: goto L09EA;
    case 0x09EB: goto L09EB;
    case 0x09ED: goto L09ED;
    case 0x09EF: goto L09EF;
    case 0x09F1: goto L09F1;
    case 0x09F3: goto L09F3;
    case 0x09F5: goto L09F5;
    case 0x09F7: goto L09F7;
    case 0x09F9: goto L09F9;
    case 0x09FB: goto L09FB;
    case 0x09FD: goto L09FD;
    case 0x09FF: goto L09FF;
    case 0x0A01: goto L0A01;
    case 0x0A02: goto L0A02;
    case 0x0A03: goto L0A03;
    case 0x0A04: goto L0A04;
    case 0x0A05: goto L0A05;
    case 0x0A07: goto L0A07;
    case 0x0A08: goto L0A08;
    case 0x0A09: goto L0A09;
    case 0x0A0B: goto L0A0B;
    case 0x0A0D: goto L0A0D;
    case 0x0A0F: goto L0A0F;
    case 0x0A12: goto L0A12;
    case 0x0A14: goto L0A14;
    case 0x0A16: goto L0A16;
    case 0x0A18: goto L0A18;
    case 0x0A1A: goto L0A1A;
    case 0x0A1B: goto L0A1B;
    case 0x0A1C: goto L0A1C;
    case 0x0A1D: goto L0A1D;
    case 0x0A1E: goto L0A1E;
    case 0x0A1F: goto L0A1F;
    case 0x0A20: goto L0A20;
    case 0x0A23: goto L0A23;
    case 0x0A25: goto L0A25;
    case 0x0A29: goto L0A29;
    case 0x0A2D: goto L0A2D;
    case 0x0A31: goto L0A31;
    case 0x0A35: goto L0A35;
    case 0x0A37: goto L0A37;
    case 0x0A38: goto L0A38;
    case 0x0A3A: goto L0A3A;
    case 0x0A3C: goto L0A3C;
    case 0x0A3E: goto L0A3E;
    case 0x0A3F: goto L0A3F;
    case 0x0A41: goto L0A41;
    case 0x0A44: goto L0A44;
    case 0x0A46: goto L0A46;
    case 0x0A49: goto L0A49;
    case 0x0A4C: goto L0A4C;
    case 0x0A4E: goto L0A4E;
    case 0x0A51: goto L0A51;
    case 0x0A53: goto L0A53;
    case 0x0A56: goto L0A56;
    case 0x0A59: goto L0A59;
    case 0x0A5A: goto L0A5A;
    case 0x0A5C: goto L0A5C;
    case 0x0A5E: goto L0A5E;
    case 0x0A60: goto L0A60;
    case 0x0A62: goto L0A62;
    case 0x0A64: goto L0A64;
    case 0x0A66: goto L0A66;
    case 0x0A68: goto L0A68;
    case 0x0A69: goto L0A69;
    case 0x0A6A: goto L0A6A;
    case 0x0A6B: goto L0A6B;
    case 0x0A6C: goto L0A6C;
    case 0x0A6D: goto L0A6D;
    case 0x0A6F: goto L0A6F;
    case 0x0A70: goto L0A70;
    case 0x0A71: goto L0A71;
    case 0x0A72: goto L0A72;
    case 0x0A73: goto L0A73;
    case 0x0A74: goto L0A74;
    case 0x0A75: goto L0A75;
    case 0x0A76: goto L0A76;
    case 0x0A77: goto L0A77;
    case 0x0A78: goto L0A78;
    case 0x0A79: goto L0A79;
    case 0x0A7C: goto L0A7C;
    case 0x0A7E: goto L0A7E;
    case 0x0A80: goto L0A80;
    case 0x0A82: goto L0A82;
    case 0x0A87: goto L0A87;
    case 0x0A8C: goto L0A8C;
    case 0x0A90: goto L0A90;
    case 0x0A92: goto L0A92;
    case 0x0A96: goto L0A96;
    case 0x0A97: goto L0A97;
    case 0x0A98: goto L0A98;
    case 0x0A99: goto L0A99;
    case 0x0A9A: goto L0A9A;
    case 0x0A9B: goto L0A9B;
    default: asm_bad_entry("GFXBLTMM.ASM", entry);
    }
L07F0: /* _blt_mm_planar */
    /* 07F0  mov	cx,2 */
    CX = 0x2;
L07F3:
    /* 07F3  call	near ptr _blt_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0427), 0x07F6)) != 0) return c;
L07F6:
    /* 07F6  mov	ax,ds:_blt_src_stride */
    AX = rw(pDS, 0x542B);
L07F9:
    /* 07F9  mul	word ptr ds:_blt_src_h */
    mul16(rw(pDS, 0x5427));
L07FD:
    /* 07FD  mov	bp,ax */
    BP = AX;
L07FF:
    /* 07FF  mov	ax,ds:_blt_dst_stride */
    AX = rw(pDS, 0x5429);
L0802:
    /* 0802  mul	word ptr ds:_blt_dst_h */
    mul16(rw(pDS, 0x5425));
L0806:
    /* 0806  mov	bx,ax */
    BX = AX;
L0808:
    /* 0808  mov	ax,es:[di+BLTREQ_OP] */
    AX = rw(pES, DI + 0x1C);
L080C:
    /* 080C  call	near ptr _blt_set_ptrs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x052D), 0x080F)) != 0) return c;
L080F:
    /* 080F  push	bx */
    push16(BX);
L0810:
    /* 0810  push	ds */
    push16(asm_ds);
L0811:
    /* 0811  mov	bx,ax */
    BX = AX;
L0813:
    /* 0813  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0816:
    /* 0816  mov	ds,ax */
    SET_DS(AX);
L0818:
    /* 0818  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L081A:
    /* 081A  mov	ax,word ptr [bx+_blt_mm_op_jt] */
    AX = rw(pDS, BX + 0x5536);
L081E:
    /* 081E  pop	ds */
    SET_DS(pop16());
L081F:
    /* 081F  pop	bx */
    BX = pop16();
L0820:
    /* 0820  call	ax */
    if ((c = asm_call(ASM_JMP(0x0AB9, AX), 0x0822)) != 0) return c;
L0822:
    /* 0822  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0823: /* _blt_mm_copy */
    /* 0823  cld */
    DF = 0;
L0824:
    /* 0824  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0826: /* mm_copy_plane_loop */
    /* 0826  call	near ptr _blt_mm_copy_plane */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0858), 0x0829)) != 0) return c;
L0829:
    /* 0829  inc	ah */
    AH = (uint8_t)(AH + 1);
L082B:
    /* 082B  cmp	ah,3 */
    sub8(AH, 0x3, 0);
L082E:
    /* 082E  jg	short mm_copy_done */
    if (!ZF && SF == OF) goto L0891;
L0830:
    /* 0830  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0832:
    /* 0832  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0834:
    /* 0834  push	ax */
    push16(AX);
L0835:
    /* 0835  push	bx */
    push16(BX);
L0836:
    /* 0836  push	dx */
    push16(DX);
L0837:
    /* 0837  push	di */
    push16(DI);
L0838:
    /* 0838  push	es */
    push16(asm_es);
L0839:
    /* 0839  mov	ax,ds */
    AX = asm_ds;
L083B:
    /* 083B  mov	es,ax */
    SET_ES(AX);
L083D:
    /* 083D  mov	di,si */
    DI = SI;
L083F:
    /* 083F  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0844)) != 0) return c;
L0844:
    /* 0844  mov	ds,dx */
    SET_DS(DX);
L0846:
    /* 0846  mov	si,ax */
    SI = AX;
L0848:
    /* 0848  pop	es */
    SET_ES(pop16());
L0849:
    /* 0849  pop	di */
    DI = pop16();
L084A:
    /* 084A  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x084F)) != 0) return c;
L084F:
    /* 084F  mov	es,dx */
    SET_ES(DX);
L0851:
    /* 0851  mov	di,ax */
    DI = AX;
L0853:
    /* 0853  pop	dx */
    DX = pop16();
L0854:
    /* 0854  pop	bx */
    BX = pop16();
L0855:
    /* 0855  pop	ax */
    AX = pop16();
L0856:
    /* 0856  jmp	mm_copy_plane_loop */
    goto L0826;
L0858: /* _blt_mm_copy_plane */
    /* 0858  push	bx */
    push16(BX);
L0859:
    /* 0859  push	bp */
    push16(BP);
L085A:
    /* 085A  push	si */
    push16(SI);
L085B:
    /* 085B  push	di */
    push16(DI);
L085C:
    /* 085C  push	ds */
    push16(asm_ds);
L085D:
    /* 085D  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0860:
    /* 0860  mov	ds,bx */
    SET_DS(BX);
L0862:
    /* 0862  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0866:
    /* 0866  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L086A:
    /* 086A  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L086E:
    /* 086E  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0872:
    /* 0872  mov	dh,cl */
    DH = CL;
L0874:
    /* 0874  pop	ds */
    SET_DS(pop16());
L0875: /* mm_cpl_row */
    /* 0875  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L0878:
    /* 0878  je	short mm_cpl_done */
    if (ZF) goto L088C;
L087A:
    /* 087A  dec	dl */
    DL = (uint8_t)(DL - 1);
L087C:
    /* 087C  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L087E:
    /* 087E  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L0880:
    /* 0880  mov	cl,dh */
    CL = DH;
L0882:
    /* 0882  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0884:
    /* 0884  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0886:
    /* 0886  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0888:
    /* 0888  add	di,bp */
    DI = (uint16_t)(DI + BP);
L088A:
    /* 088A  jmp	mm_cpl_row */
    goto L0875;
L088C: /* mm_cpl_done */
    /* 088C  pop	di */
    DI = pop16();
L088D:
    /* 088D  pop	si */
    SI = pop16();
L088E:
    /* 088E  pop	bp */
    BP = pop16();
L088F:
    /* 088F  pop	bx */
    BX = pop16();
L0890:
    /* 0890  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0891: /* mm_copy_done */
    /* 0891  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0892: /* _blt_mm_masked */
    /* 0892  push	ds */
    push16(asm_ds);
L0893:
    /* 0893  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0896:
    /* 0896  mov	ds,ax */
    SET_DS(AX);
L0898:
    /* 0898  mov	ax,ds:_blt_dst_stride */
    AX = rw(pDS, 0x5429);
L089B:
    /* 089B  mov	word ptr cs:mm_msk_dst_stride,ax */
    ww(CODE_GFX, 0xA9C, AX);
L089F:
    /* 089F  mov	ax,ds:_blt_src_stride */
    AX = rw(pDS, 0x542B);
L08A2:
    /* 08A2  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L08A6:
    /* 08A6  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L08AA:
    /* 08AA  mov	dh,cl */
    DH = CL;
L08AC:
    /* 08AC  pop	ds */
    SET_DS(pop16());
L08AD:
    /* 08AD  jcxz	short mm_msk_done */
    if (!CX) goto L091D;
L08AF: /* mm_msk_row */
    /* 08AF  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L08B2:
    /* 08B2  je	short mm_msk_done */
    if (ZF) goto L091D;
L08B4:
    /* 08B4  dec	dl */
    DL = (uint8_t)(DL - 1);
L08B6:
    /* 08B6  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L08B8:
    /* 08B8  push	ax */
    push16(AX);
L08B9:
    /* 08B9  push	dx */
    push16(DX);
L08BA: /* mm_msk_word */
    /* 08BA  mov	dx,[si] */
    DX = rw(pDS, SI);
L08BC:
    /* 08BC  add	si,bp */
    SI = (uint16_t)(SI + BP);
L08BE:
    /* 08BE  add	di,bx */
    DI = (uint16_t)(DI + BX);
L08C0:
    /* 08C0  or	dx,[si] */
    DX = (uint16_t)(DX | rw(pDS, SI));
L08C2:
    /* 08C2  add	si,bp */
    SI = (uint16_t)(SI + BP);
L08C4:
    /* 08C4  add	di,bx */
    DI = (uint16_t)(DI + BX);
L08C6:
    /* 08C6  or	dx,[si] */
    DX = (uint16_t)(DX | rw(pDS, SI));
L08C8:
    /* 08C8  add	si,bp */
    SI = (uint16_t)(SI + BP);
L08CA:
    /* 08CA  add	di,bx */
    DI = (uint16_t)(DI + BX);
L08CC:
    /* 08CC  or	dx,[si] */
    DX = (uint16_t)(DX | rw(pDS, SI));
L08CE:
    /* 08CE  not	dx */
    DX = (uint16_t)~DX;
L08D0:
    /* 08D0  mov	ax,es:[di] */
    AX = rw(pES, DI);
L08D3:
    /* 08D3  and	ax,dx */
    AX = (uint16_t)(AX & DX);
L08D5:
    /* 08D5  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L08D7:
    /* 08D7  mov	es:[di],ax */
    ww(pES, DI, AX);
L08DA:
    /* 08DA  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L08DC:
    /* 08DC  sub	di,bx */
    DI = (uint16_t)(DI - BX);
L08DE:
    /* 08DE  mov	ax,es:[di] */
    AX = rw(pES, DI);
L08E1:
    /* 08E1  and	ax,dx */
    AX = (uint16_t)(AX & DX);
L08E3:
    /* 08E3  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L08E5:
    /* 08E5  mov	es:[di],ax */
    ww(pES, DI, AX);
L08E8:
    /* 08E8  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L08EA:
    /* 08EA  sub	di,bx */
    DI = (uint16_t)(DI - BX);
L08EC:
    /* 08EC  mov	ax,es:[di] */
    AX = rw(pES, DI);
L08EF:
    /* 08EF  and	ax,dx */
    AX = (uint16_t)(AX & DX);
L08F1:
    /* 08F1  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L08F3:
    /* 08F3  mov	es:[di],ax */
    ww(pES, DI, AX);
L08F6:
    /* 08F6  sub	si,bp */
    SI = (uint16_t)(SI - BP);
L08F8:
    /* 08F8  sub	di,bx */
    DI = (uint16_t)(DI - BX);
L08FA:
    /* 08FA  mov	ax,es:[di] */
    AX = rw(pES, DI);
L08FD:
    /* 08FD  and	ax,dx */
    AX = (uint16_t)(AX & DX);
L08FF:
    /* 08FF  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L0901:
    /* 0901  mov	es:[di],ax */
    ww(pES, DI, AX);
L0904:
    /* 0904  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L0907:
    /* 0907  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L090A:
    /* 090A  loop	mm_msk_word */
    if (--CX) goto L08BA;
L090C:
    /* 090C  pop	dx */
    DX = pop16();
L090D:
    /* 090D  pop	ax */
    AX = pop16();
L090E:
    /* 090E  mov	cl,dh */
    CL = DH;
L0910:
    /* 0910  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0912:
    /* 0912  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0914:
    /* 0914  add	si,ax */
    SI = (uint16_t)(SI + AX);
L0916:
    /* 0916  add	di,word ptr cs:mm_msk_dst_stride */
    DI = (uint16_t)(DI + rw(CODE_GFX, 0xA9C));
L091B:
    /* 091B  jmp	mm_msk_row */
    goto L08AF;
L091D: /* mm_msk_done */
    /* 091D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L091E: /* blt_mm_op_special */
    /* 091E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L091F: /* _blt_mm_and */
    /* 091F  mov	byte ptr cs:mm_logic_patch+1,OPC_AND */
    wb(CODE_GFX, 0x973, 0x21);
L0925:
    /* 0925  jmp	short mm_logic_start */
    goto L0935;
L0927: /* _blt_mm_or */
    /* 0927  mov	byte ptr cs:mm_logic_patch+1,OPC_OR */
    wb(CODE_GFX, 0x973, 0x9);
L092D:
    /* 092D  jmp	short mm_logic_start */
    goto L0935;
L092F: /* _blt_mm_xor */
    /* 092F  mov	byte ptr cs:mm_logic_patch+1,OPC_XOR */
    wb(CODE_GFX, 0x973, 0x31);
L0935: /* mm_logic_start */
    /* 0935  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0937: /* mm_logic_plane_loop */
    /* 0937  call	mm_logic_plane */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0947), 0x093A)) != 0) return c;
L093A:
    /* 093A  inc	ah */
    AH = (uint8_t)(AH + 1);
L093C:
    /* 093C  cmp	ah,3 */
    sub8(AH, 0x3, 0);
L093F:
    /* 093F  jg	short mm_logic_done */
    if (!ZF && SF == OF) goto L098F;
L0941:
    /* 0941  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0943:
    /* 0943  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0945:
    /* 0945  jmp	mm_logic_plane_loop */
    goto L0937;
L0947: /* mm_logic_plane */
    /* 0947  push	ax */
    push16(AX);
L0948:
    /* 0948  push	bx */
    push16(BX);
L0949:
    /* 0949  push	bp */
    push16(BP);
L094A:
    /* 094A  push	si */
    push16(SI);
L094B:
    /* 094B  push	di */
    push16(DI);
L094C:
    /* 094C  push	ds */
    push16(asm_ds);
L094D:
    /* 094D  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0950:
    /* 0950  mov	ds,bx */
    SET_DS(BX);
L0952:
    /* 0952  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0956:
    /* 0956  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L095A:
    /* 095A  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L095E:
    /* 095E  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0962:
    /* 0962  mov	dh,cl */
    DH = CL;
L0964:
    /* 0964  pop	ds */
    SET_DS(pop16());
L0965:
    /* 0965  jcxz	short mm_logic_plane_ret */
    if (!CX) goto L0989;
L0967: /* mm_logic_row */
    /* 0967  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L096A:
    /* 096A  je	short mm_logic_plane_ret */
    if (ZF) goto L0989;
L096C:
    /* 096C  dec	dl */
    DL = (uint8_t)(DL - 1);
L096E:
    /* 096E  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0970: /* mm_logic_word */
    /* 0970  mov	ax,[si] */
    AX = rw(pDS, SI);
L0972: /* mm_logic_patch */
    /* 0972  and	es:[di],ax */
    /* by hand: and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1 */
    { uint8_t op_ = CODE_GFX[0x0973]; uint16_t v_ = rw(pES, DI);
      v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));
      ww(pES, DI, v_); }
L0975:
    /* 0975  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L0978:
    /* 0978  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L097B:
    /* 097B  loop	mm_logic_word */
    if (--CX) goto L0970;
L097D:
    /* 097D  mov	cl,dh */
    CL = DH;
L097F:
    /* 097F  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0981:
    /* 0981  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0983:
    /* 0983  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0985:
    /* 0985  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0987:
    /* 0987  jmp	mm_logic_row */
    goto L0967;
L0989: /* mm_logic_plane_ret */
    /* 0989  pop	di */
    DI = pop16();
L098A:
    /* 098A  pop	si */
    SI = pop16();
L098B:
    /* 098B  pop	bp */
    BP = pop16();
L098C:
    /* 098C  pop	bx */
    BX = pop16();
L098D:
    /* 098D  pop	ax */
    AX = pop16();
L098E:
    /* 098E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L098F: /* mm_logic_done */
    /* 098F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0990: /* blt_mm_op_none */
    /* 0990  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0991: /* blt_mm_mode_cga */
    /* 0991  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0992:
    /* 0992  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0993:
    /* 0993  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0994:
    /* 0994  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0995:
    /* 0995  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0996:
    /* 0996  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0997: /* blt_mm_mode_tandy */
    /* 0997  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0998: /* blt_mm_mode_mcga */
    /* 0998  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0999: /* blt_mm_mode_vga256 */
    /* 0999  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L099A:
    /* 099A  cld */
    DF = 0;
L099B:
    /* 099B  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L099D: /* mm_dcopy_plane_loop */
    /* 099D  jmp	short mm_dcopy_plane */
    goto L09CE;
L099F: /* mm_dcopy_next_plane */
    /* 099F  inc	ah */
    AH = (uint8_t)(AH + 1);
L09A1:
    /* 09A1  cmp	ah,3 */
    sub8(AH, 0x3, 0);
L09A4:
    /* 09A4  jg	short mm_dcopy_done */
    if (!ZF && SF == OF) goto L0A07;
L09A6:
    /* 09A6  add	si,bp */
    SI = (uint16_t)(SI + BP);
L09A8:
    /* 09A8  add	di,bx */
    DI = (uint16_t)(DI + BX);
L09AA:
    /* 09AA  push	ax */
    push16(AX);
L09AB:
    /* 09AB  push	bx */
    push16(BX);
L09AC:
    /* 09AC  push	dx */
    push16(DX);
L09AD:
    /* 09AD  push	di */
    push16(DI);
L09AE:
    /* 09AE  push	es */
    push16(asm_es);
L09AF:
    /* 09AF  mov	ax,ds */
    AX = asm_ds;
L09B1:
    /* 09B1  mov	es,ax */
    SET_ES(AX);
L09B3:
    /* 09B3  mov	di,si */
    DI = SI;
L09B5:
    /* 09B5  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x09BA)) != 0) return c;
L09BA:
    /* 09BA  mov	ds,dx */
    SET_DS(DX);
L09BC:
    /* 09BC  mov	si,ax */
    SI = AX;
L09BE:
    /* 09BE  pop	es */
    SET_ES(pop16());
L09BF:
    /* 09BF  pop	di */
    DI = pop16();
L09C0:
    /* 09C0  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x09C5)) != 0) return c;
L09C5:
    /* 09C5  mov	es,dx */
    SET_ES(DX);
L09C7:
    /* 09C7  mov	di,ax */
    DI = AX;
L09C9:
    /* 09C9  pop	dx */
    DX = pop16();
L09CA:
    /* 09CA  pop	bx */
    BX = pop16();
L09CB:
    /* 09CB  pop	ax */
    AX = pop16();
L09CC:
    /* 09CC  jmp	mm_dcopy_plane_loop */
    goto L099D;
L09CE: /* mm_dcopy_plane */
    /* 09CE  push	bx */
    push16(BX);
L09CF:
    /* 09CF  push	bp */
    push16(BP);
L09D0:
    /* 09D0  push	si */
    push16(SI);
L09D1:
    /* 09D1  push	di */
    push16(DI);
L09D2:
    /* 09D2  push	ds */
    push16(asm_ds);
L09D3:
    /* 09D3  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L09D6:
    /* 09D6  mov	ds,bx */
    SET_DS(BX);
L09D8:
    /* 09D8  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L09DC:
    /* 09DC  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L09E0:
    /* 09E0  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L09E4:
    /* 09E4  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L09E8:
    /* 09E8  mov	dh,cl */
    DH = CL;
L09EA:
    /* 09EA  pop	ds */
    SET_DS(pop16());
L09EB: /* mm_dcopy_row */
    /* 09EB  cmp	dl,ch */
    sub8(DL, CH, 0);
L09ED:
    /* 09ED  je	short mm_dcopy_plane_end */
    if (ZF) goto L0A01;
L09EF:
    /* 09EF  dec	dl */
    DL = (uint8_t)(DL - 1);
L09F1:
    /* 09F1  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L09F3:
    /* 09F3  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L09F5:
    /* 09F5  mov	cl,dh */
    CL = DH;
L09F7:
    /* 09F7  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L09F9:
    /* 09F9  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L09FB:
    /* 09FB  add	si,bx */
    SI = (uint16_t)(SI + BX);
L09FD:
    /* 09FD  add	di,bp */
    DI = (uint16_t)(DI + BP);
L09FF:
    /* 09FF  jmp	mm_dcopy_row */
    goto L09EB;
L0A01: /* mm_dcopy_plane_end */
    /* 0A01  pop	di */
    DI = pop16();
L0A02:
    /* 0A02  pop	si */
    SI = pop16();
L0A03:
    /* 0A03  pop	bp */
    BP = pop16();
L0A04:
    /* 0A04  pop	bx */
    BX = pop16();
L0A05:
    /* 0A05  jmp	mm_dcopy_next_plane */
    goto L099F;
L0A07: /* mm_dcopy_done */
    /* 0A07  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A08:
    /* 0A08  cld */
    DF = 0;
L0A09:
    /* 0A09  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0A0B: /* mm_nib_plane_loop */
    /* 0A0B  jmp	short mm_nib_plane */
    goto L0A1A;
L0A0D: /* mm_nib_next_plane */
    /* 0A0D  inc	ah */
    AH = (uint8_t)(AH + 1);
L0A0F:
    /* 0A0F  cmp	ah,3 */
    sub8(AH, 0x3, 0);
L0A12:
    /* 0A12  jg	short mm_nib_done */
    if (!ZF && SF == OF) goto L0A6F;
L0A14:
    /* 0A14  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0A16:
    /* 0A16  add	di,bx */
    DI = (uint16_t)(DI + BX);
L0A18:
    /* 0A18  jmp	mm_nib_plane_loop */
    goto L0A0B;
L0A1A: /* mm_nib_plane */
    /* 0A1A  push	ax */
    push16(AX);
L0A1B:
    /* 0A1B  push	bx */
    push16(BX);
L0A1C:
    /* 0A1C  push	bp */
    push16(BP);
L0A1D:
    /* 0A1D  push	si */
    push16(SI);
L0A1E:
    /* 0A1E  push	di */
    push16(DI);
L0A1F:
    /* 0A1F  push	ds */
    push16(asm_ds);
L0A20:
    /* 0A20  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0A23:
    /* 0A23  mov	ds,ax */
    SET_DS(AX);
L0A25:
    /* 0A25  mov	bx,ds:_blt_src_stride */
    BX = rw(pDS, 0x542B);
L0A29:
    /* 0A29  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0A2D:
    /* 0A2D  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0A31:
    /* 0A31  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L0A35:
    /* 0A35  mov	dh,cl */
    DH = CL;
L0A37:
    /* 0A37  pop	ds */
    SET_DS(pop16());
L0A38: /* mm_nib_row */
    /* 0A38  cmp	dl,ch */
    sub8(DL, CH, 0);
L0A3A:
    /* 0A3A  je	short mm_nib_plane_end */
    if (ZF) goto L0A68;
L0A3C:
    /* 0A3C  dec	dl */
    DL = (uint8_t)(DL - 1);
L0A3E: /* mm_nib_byte */
    /* 0A3E  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L0A3F:
    /* 0A3F  mov	ah,al */
    AH = AL;
L0A41:
    /* 0A41  test	ah,0Fh */
    logic8((uint8_t)(AH & 0xF));
L0A44:
    /* 0A44  je	short mm_nib_test_hi */
    if (ZF) goto L0A49;
L0A46:
    /* 0A46  or	ah,0Fh */
    AH = (uint8_t)(AH | 0xF);
L0A49: /* mm_nib_test_hi */
    /* 0A49  test	ah,0F0h */
    logic8((uint8_t)(AH & 0xF0));
L0A4C:
    /* 0A4C  je	short mm_nib_store */
    if (ZF) goto L0A51;
L0A4E:
    /* 0A4E  or	ah,0F0h */
    AH = (uint8_t)(AH | 0xF0);
L0A51: /* mm_nib_store */
    /* 0A51  not	ah */
    AH = (uint8_t)~AH;
L0A53:
    /* 0A53  and	es:[di],ah */
    wb(pES, DI, (uint8_t)(rb(pES, DI) & AH));
L0A56:
    /* 0A56  or	es:[di],al */
    wb(pES, DI, (uint8_t)(rb(pES, DI) | AL));
L0A59:
    /* 0A59  inc	di */
    DI = (uint16_t)(DI + 1);
L0A5A:
    /* 0A5A  loop	mm_nib_byte */
    if (--CX) goto L0A3E;
L0A5C:
    /* 0A5C  mov	cl,dh */
    CL = DH;
L0A5E:
    /* 0A5E  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L0A60:
    /* 0A60  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0A62:
    /* 0A62  add	si,bx */
    SI = (uint16_t)(SI + BX);
L0A64:
    /* 0A64  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0A66:
    /* 0A66  jmp	mm_nib_row */
    goto L0A38;
L0A68: /* mm_nib_plane_end */
    /* 0A68  pop	di */
    DI = pop16();
L0A69:
    /* 0A69  pop	si */
    SI = pop16();
L0A6A:
    /* 0A6A  pop	bp */
    BP = pop16();
L0A6B:
    /* 0A6B  pop	bx */
    BX = pop16();
L0A6C:
    /* 0A6C  pop	ax */
    AX = pop16();
L0A6D:
    /* 0A6D  jmp	mm_nib_next_plane */
    goto L0A0D;
L0A6F: /* mm_nib_done */
    /* 0A6F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A70:
    /* 0A70  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A71:
    /* 0A71  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A72:
    /* 0A72  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A73: /* _blit_mem_to_mem_far */
    /* 0A73  push	di */
    push16(DI);
L0A74:
    /* 0A74  push	si */
    push16(SI);
L0A75:
    /* 0A75  push	bp */
    push16(BP);
L0A76:
    /* 0A76  push	ds */
    push16(asm_ds);
L0A77:
    /* 0A77  push	es */
    push16(asm_es);
L0A78:
    /* 0A78  cld */
    DF = 0;
L0A79:
    /* 0A79  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0A7C:
    /* 0A7C  mov	ds,bx */
    SET_DS(BX);
L0A7E:
    /* 0A7E  mov	es,dx */
    SET_ES(DX);
L0A80:
    /* 0A80  mov	di,ax */
    DI = AX;
L0A82:
    /* 0A82  mov	byte ptr ds:_blt_src_kind,BLT_KIND_MEM */
    wb(pDS, 0x541F, 0x0);
L0A87:
    /* 0A87  mov	byte ptr ds:_blt_dst_kind,BLT_KIND_MEM */
    wb(pDS, 0x5420, 0x0);
L0A8C:
    /* 0A8C  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L0A90:
    /* 0A90  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0A92:
    /* 0A92  call	word ptr [bx+_blt_mm_mode_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x5544)), 0x0A96)) != 0) return c;
L0A96:
    /* 0A96  pop	es */
    SET_ES(pop16());
L0A97:
    /* 0A97  pop	ds */
    SET_DS(pop16());
L0A98:
    /* 0A98  pop	bp */
    BP = pop16();
L0A99:
    /* 0A99  pop	si */
    SI = pop16();
L0A9A:
    /* 0A9A  pop	di */
    DI = pop16();
L0A9B:
    /* 0A9B  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
