/* gfxrect.c: replaces src/gfx/GFXRECT.ASM (GFXRECT, 0000..01B1 of its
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

uint32_t asm_mod_GFXRECT(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x0000: goto L0000;
    case 0x0003: goto L0003;
    case 0x0006: goto L0006;
    case 0x0009: goto L0009;
    case 0x000C: goto L000C;
    case 0x0010: goto L0010;
    case 0x0011: goto L0011;
    case 0x0013: goto L0013;
    case 0x0014: goto L0014;
    case 0x0017: goto L0017;
    case 0x0018: goto L0018;
    case 0x001A: goto L001A;
    case 0x001B: goto L001B;
    case 0x001C: goto L001C;
    case 0x001F: goto L001F;
    case 0x0021: goto L0021;
    case 0x0023: goto L0023;
    case 0x0027: goto L0027;
    case 0x0028: goto L0028;
    case 0x002A: goto L002A;
    case 0x002B: goto L002B;
    case 0x002E: goto L002E;
    case 0x0031: goto L0031;
    case 0x0033: goto L0033;
    case 0x0035: goto L0035;
    case 0x0036: goto L0036;
    case 0x0039: goto L0039;
    case 0x003C: goto L003C;
    case 0x003E: goto L003E;
    case 0x0040: goto L0040;
    case 0x0043: goto L0043;
    case 0x0045: goto L0045;
    case 0x0047: goto L0047;
    case 0x0048: goto L0048;
    case 0x0049: goto L0049;
    case 0x004C: goto L004C;
    case 0x004E: goto L004E;
    case 0x0052: goto L0052;
    case 0x0056: goto L0056;
    case 0x005A: goto L005A;
    case 0x005C: goto L005C;
    case 0x005D: goto L005D;
    case 0x005F: goto L005F;
    case 0x0061: goto L0061;
    case 0x0063: goto L0063;
    case 0x0065: goto L0065;
    case 0x0067: goto L0067;
    case 0x0069: goto L0069;
    case 0x006B: goto L006B;
    case 0x006D: goto L006D;
    case 0x006F: goto L006F;
    case 0x0070: goto L0070;
    case 0x0071: goto L0071;
    case 0x0072: goto L0072;
    case 0x0075: goto L0075;
    case 0x0078: goto L0078;
    case 0x007A: goto L007A;
    case 0x007C: goto L007C;
    case 0x007D: goto L007D;
    case 0x0080: goto L0080;
    case 0x0082: goto L0082;
    case 0x0084: goto L0084;
    case 0x0086: goto L0086;
    case 0x0089: goto L0089;
    case 0x008B: goto L008B;
    case 0x008D: goto L008D;
    case 0x008E: goto L008E;
    case 0x008F: goto L008F;
    case 0x0092: goto L0092;
    case 0x0094: goto L0094;
    case 0x0098: goto L0098;
    case 0x009C: goto L009C;
    case 0x00A0: goto L00A0;
    case 0x00A2: goto L00A2;
    case 0x00A3: goto L00A3;
    case 0x00A5: goto L00A5;
    case 0x00A7: goto L00A7;
    case 0x00A9: goto L00A9;
    case 0x00AB: goto L00AB;
    case 0x00AD: goto L00AD;
    case 0x00AF: goto L00AF;
    case 0x00B2: goto L00B2;
    case 0x00B5: goto L00B5;
    case 0x00B8: goto L00B8;
    case 0x00BA: goto L00BA;
    case 0x00BC: goto L00BC;
    case 0x00BE: goto L00BE;
    case 0x00C0: goto L00C0;
    case 0x00C2: goto L00C2;
    case 0x00C3: goto L00C3;
    case 0x00C5: goto L00C5;
    case 0x00C6: goto L00C6;
    case 0x00C9: goto L00C9;
    case 0x00CC: goto L00CC;
    case 0x00CE: goto L00CE;
    case 0x00D0: goto L00D0;
    case 0x00D1: goto L00D1;
    case 0x00D4: goto L00D4;
    case 0x00D6: goto L00D6;
    case 0x00D9: goto L00D9;
    case 0x00DB: goto L00DB;
    case 0x00DD: goto L00DD;
    case 0x00E0: goto L00E0;
    case 0x00E2: goto L00E2;
    case 0x00E4: goto L00E4;
    case 0x00E5: goto L00E5;
    case 0x00E6: goto L00E6;
    case 0x00E9: goto L00E9;
    case 0x00EB: goto L00EB;
    case 0x00EF: goto L00EF;
    case 0x00F3: goto L00F3;
    case 0x00F7: goto L00F7;
    case 0x00F9: goto L00F9;
    case 0x00FA: goto L00FA;
    case 0x00FC: goto L00FC;
    case 0x00FE: goto L00FE;
    case 0x0100: goto L0100;
    case 0x0102: goto L0102;
    case 0x0105: goto L0105;
    case 0x0108: goto L0108;
    case 0x010A: goto L010A;
    case 0x010C: goto L010C;
    case 0x010E: goto L010E;
    case 0x0110: goto L0110;
    case 0x0112: goto L0112;
    case 0x0113: goto L0113;
    case 0x0114: goto L0114;
    case 0x0115: goto L0115;
    case 0x011B: goto L011B;
    case 0x011D: goto L011D;
    case 0x0123: goto L0123;
    case 0x0125: goto L0125;
    case 0x012B: goto L012B;
    case 0x012E: goto L012E;
    case 0x0131: goto L0131;
    case 0x0133: goto L0133;
    case 0x0135: goto L0135;
    case 0x0136: goto L0136;
    case 0x0139: goto L0139;
    case 0x013C: goto L013C;
    case 0x013E: goto L013E;
    case 0x0140: goto L0140;
    case 0x0143: goto L0143;
    case 0x0145: goto L0145;
    case 0x0147: goto L0147;
    case 0x0148: goto L0148;
    case 0x0149: goto L0149;
    case 0x014C: goto L014C;
    case 0x014E: goto L014E;
    case 0x0152: goto L0152;
    case 0x0156: goto L0156;
    case 0x015A: goto L015A;
    case 0x015C: goto L015C;
    case 0x015D: goto L015D;
    case 0x015F: goto L015F;
    case 0x0161: goto L0161;
    case 0x0163: goto L0163;
    case 0x0165: goto L0165;
    case 0x0168: goto L0168;
    case 0x016B: goto L016B;
    case 0x016D: goto L016D;
    case 0x016F: goto L016F;
    case 0x0171: goto L0171;
    case 0x0173: goto L0173;
    case 0x0175: goto L0175;
    case 0x0176: goto L0176;
    case 0x0177: goto L0177;
    case 0x0178: goto L0178;
    case 0x0179: goto L0179;
    case 0x017A: goto L017A;
    case 0x017B: goto L017B;
    case 0x017C: goto L017C;
    case 0x017D: goto L017D;
    case 0x017E: goto L017E;
    case 0x017F: goto L017F;
    case 0x0182: goto L0182;
    case 0x0184: goto L0184;
    case 0x0186: goto L0186;
    case 0x0188: goto L0188;
    case 0x018E: goto L018E;
    case 0x0194: goto L0194;
    case 0x0199: goto L0199;
    case 0x019E: goto L019E;
    case 0x01A2: goto L01A2;
    case 0x01A4: goto L01A4;
    case 0x01A8: goto L01A8;
    case 0x01A9: goto L01A9;
    case 0x01AA: goto L01AA;
    case 0x01AB: goto L01AB;
    case 0x01AC: goto L01AC;
    case 0x01AD: goto L01AD;
    case 0x01AE: goto L01AE;
    case 0x01AF: goto L01AF;
    case 0x01B0: goto L01B0;
    default: asm_bad_entry("GFXRECT.ASM", entry);
    }
L0000: /* _rect_fill_planar */
    /* 0000  mov	si,offset DGROUP:_rect_fill_vga_regs */
    SI = 0x4DE6;
L0003:
    /* 0003  call	near ptr _vga_regs_load */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x064D), 0x0006)) != 0) return c;
L0006:
    /* 0006  mov	cx,2 */
    CX = 0x2;
L0009:
    /* 0009  call	near ptr _blt_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0427), 0x000C)) != 0) return c;
L000C:
    /* 000C  mov	bx,es:[di+BLTREQ_OP] */
    BX = rw(pES, DI + 0x1C);
L0010:
    /* 0010  push	bx */
    push16(BX);
L0011:
    /* 0011  mov	bx,di */
    BX = DI;
L0013:
    /* 0013  push	es */
    push16(asm_es);
L0014:
    /* 0014  call	near ptr _blt_set_ptrs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x052D), 0x0017)) != 0) return c;
L0017:
    /* 0017  pop	ds */
    SET_DS(pop16());
L0018:
    /* 0018  mov	si,bx */
    SI = BX;
L001A:
    /* 001A  pop	bx */
    BX = pop16();
L001B:
    /* 001B  push	ds */
    push16(asm_ds);
L001C:
    /* 001C  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L001F:
    /* 001F  mov	ds,ax */
    SET_DS(AX);
L0021:
    /* 0021  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0023:
    /* 0023  mov	ax,word ptr [bx+_rect_fill_op_jt] */
    AX = rw(pDS, BX + 0x4DCC);
L0027:
    /* 0027  pop	ds */
    SET_DS(pop16());
L0028:
    /* 0028  call	ax */
    if ((c = asm_call(ASM_JMP(0x0AB9, AX), 0x002A)) != 0) return c;
L002A:
    /* 002A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* op 0 (002Bh), store. Plane loop: BH = map mask bit (1, 2, 4, 8), BL counts with it (1..4, not used). */
L002B: /* rect_fill_op_copy */
    /* 002B  mov	bx,101h */
    BX = 0x101;
L002E: /* fill_store_plane */
    /* 002E  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0031:
    /* 0031  mov	ah,bh */
    AH = BH;
L0033:
    /* 0033  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0035:
    /* 0035  out	dx,ax */
    asm_out16(DX, AX);
L0036:
    /* 0036  call	near ptr _fill_plane_pattern */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05CF), 0x0039)) != 0) return c;
L0039:
    /* 0039  call	near ptr _fill_plane_store */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0047), 0x003C)) != 0) return c;
L003C:
    /* 003C  inc	bl */
    BL = (uint8_t)(BL + 1);
L003E:
    /* 003E  shl	bh,1 */
    BH = (uint8_t)(BH << 1);
L0040:
    /* 0040  cmp	bh,8 */
    sub8(BH, 0x8, 0);
L0043:
    /* 0043  jg	short fill_store_ret */
    if (!ZF && SF == OF) goto L0071;
L0045:
    /* 0045  jmp	fill_store_plane */
    goto L002E;
L0047: /* _fill_plane_store */
    /* 0047  push	di */
    push16(DI);
L0048:
    /* 0048  push	ds */
    push16(asm_ds);
L0049:
    /* 0049  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L004C:
    /* 004C  mov	ds,bp */
    SET_DS(BP);
L004E:
    /* 004E  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0052:
    /* 0052  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0056:
    /* 0056  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L005A:
    /* 005A  mov	dh,cl */
    DH = CL;
L005C:
    /* 005C  pop	ds */
    SET_DS(pop16());
L005D: /* fstore_row */
    /* 005D  cmp	dl,ch */
    sub8(DL, CH, 0);
L005F:
    /* 005F  je	short fstore_done */
    if (ZF) goto L006F;
L0061:
    /* 0061  dec	dl */
    DL = (uint8_t)(DL - 1);
L0063:
    /* 0063  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0065:
    /* 0065  rep	stosw */
    while (CX) { ww(pES, DI, AX); DI = (uint16_t)(DI + STEP(2)); CX--; }
L0067:
    /* 0067  mov	cl,dh */
    CL = DH;
L0069:
    /* 0069  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L006B:
    /* 006B  add	di,bp */
    DI = (uint16_t)(DI + BP);
L006D:
    /* 006D  jmp	fstore_row */
    goto L005D;
L006F: /* fstore_done */
    /* 006F  pop	di */
    DI = pop16();
L0070:
    /* 0070  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0071: /* fill_store_ret */
    /* 0071  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* op 6 (0072h; still inside the proc _fill_plane_store): per plane, dst = (dst and not pattern) or
       pattern, which gives the same bits as op 3 (or). The row loop is inline (fill_set_rows-fill_set_rows_done).
       The read map select (3CEh index 4) is not set anywhere in this module: the read half of ops 2 to 6
       uses whichever plane was selected last, not the plane being written. */
L0072: /* rect_fill_op_masked */
    /* 0072  mov	bx,101h */
    BX = 0x101;
L0075: /* fill_set_plane */
    /* 0075  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0078:
    /* 0078  mov	ah,bh */
    AH = BH;
L007A:
    /* 007A  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L007C:
    /* 007C  out	dx,ax */
    asm_out16(DX, AX);
L007D:
    /* 007D  call	near ptr _fill_plane_pattern */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05CF), 0x0080)) != 0) return c;
L0080:
    /* 0080  jmp	short fill_set_rows */
    goto L008D;
L0082: /* fill_set_next */
    /* 0082  inc	bl */
    BL = (uint8_t)(BL + 1);
L0084:
    /* 0084  shl	bh,1 */
    BH = (uint8_t)(BH << 1);
L0086:
    /* 0086  cmp	bh,8 */
    sub8(BH, 0x8, 0);
L0089:
    /* 0089  jg	short fill_set_ret */
    if (!ZF && SF == OF) goto L00C5;
L008B:
    /* 008B  jmp	fill_set_plane */
    goto L0075;
L008D: /* fill_set_rows */
    /* 008D  push	di */
    push16(DI);
L008E:
    /* 008E  push	ds */
    push16(asm_ds);
L008F:
    /* 008F  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0092:
    /* 0092  mov	ds,bp */
    SET_DS(BP);
L0094:
    /* 0094  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0098:
    /* 0098  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L009C:
    /* 009C  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L00A0:
    /* 00A0  mov	dh,cl */
    DH = CL;
L00A2:
    /* 00A2  pop	ds */
    SET_DS(pop16());
L00A3:
    /* 00A3  mov	si,ax */
    SI = AX;
L00A5:
    /* 00A5  not	si */
    SI = (uint16_t)~SI;
L00A7: /* fill_set_row */
    /* 00A7  cmp	dl,ch */
    sub8(DL, CH, 0);
L00A9:
    /* 00A9  je	short fill_set_rows_done */
    if (ZF) goto L00C2;
L00AB:
    /* 00AB  dec	dl */
    DL = (uint8_t)(DL - 1);
L00AD:
    /* 00AD  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L00AF: /* fill_set_word */
    /* 00AF  and	es:[di],si */
    ww(pES, DI, (uint16_t)(rw(pES, DI) & SI));
L00B2:
    /* 00B2  or	es:[di],ax */
    ww(pES, DI, (uint16_t)(rw(pES, DI) | AX));
L00B5:
    /* 00B5  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L00B8:
    /* 00B8  loop	fill_set_word */
    if (--CX) goto L00AF;
L00BA:
    /* 00BA  mov	cl,dh */
    CL = DH;
L00BC:
    /* 00BC  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L00BE:
    /* 00BE  add	di,bp */
    DI = (uint16_t)(DI + BP);
L00C0:
    /* 00C0  jmp	fill_set_row */
    goto L00A7;
L00C2: /* fill_set_rows_done */
    /* 00C2  pop	di */
    DI = pop16();
L00C3:
    /* 00C3  jmp	fill_set_next */
    goto L0082;
L00C5: /* fill_set_ret */
    /* 00C5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* op 2 (00C6h): per plane, dst = dst and not pattern (clears the pattern's bits). */
L00C6: /* rect_fill_op_special */
    /* 00C6  mov	bx,101h */
    BX = 0x101;
L00C9: /* fill_clr_plane */
    /* 00C9  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L00CC:
    /* 00CC  mov	ah,bh */
    AH = BH;
L00CE:
    /* 00CE  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L00D0:
    /* 00D0  out	dx,ax */
    asm_out16(DX, AX);
L00D1:
    /* 00D1  call	near ptr _fill_plane_pattern */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05CF), 0x00D4)) != 0) return c;
L00D4:
    /* 00D4  not	ax */
    AX = (uint16_t)~AX;
L00D6:
    /* 00D6  call	near ptr _fill_plane_and */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x00E4), 0x00D9)) != 0) return c;
L00D9:
    /* 00D9  inc	bl */
    BL = (uint8_t)(BL + 1);
L00DB:
    /* 00DB  shl	bh,1 */
    BH = (uint8_t)(BH << 1);
L00DD:
    /* 00DD  cmp	bh,8 */
    sub8(BH, 0x8, 0);
L00E0:
    /* 00E0  jg	short fill_clr_ret */
    if (!ZF && SF == OF) goto L0114;
L00E2:
    /* 00E2  jmp	fill_clr_plane */
    goto L00C9;
L00E4: /* _fill_plane_and */
    /* 00E4  push	di */
    push16(DI);
L00E5:
    /* 00E5  push	ds */
    push16(asm_ds);
L00E6:
    /* 00E6  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L00E9:
    /* 00E9  mov	ds,bp */
    SET_DS(BP);
L00EB:
    /* 00EB  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L00EF:
    /* 00EF  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L00F3:
    /* 00F3  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L00F7:
    /* 00F7  mov	dh,cl */
    DH = CL;
L00F9:
    /* 00F9  pop	ds */
    SET_DS(pop16());
L00FA: /* fand_row */
    /* 00FA  cmp	dl,ch */
    sub8(DL, CH, 0);
L00FC:
    /* 00FC  je	short fand_done */
    if (ZF) goto L0112;
L00FE:
    /* 00FE  dec	dl */
    DL = (uint8_t)(DL - 1);
L0100:
    /* 0100  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0102: /* fand_word */
    /* 0102  and	es:[di],ax */
    ww(pES, DI, (uint16_t)(rw(pES, DI) & AX));
L0105:
    /* 0105  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L0108:
    /* 0108  loop	fand_word */
    if (--CX) goto L0102;
L010A:
    /* 010A  mov	cl,dh */
    CL = DH;
L010C:
    /* 010C  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L010E:
    /* 010E  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0110:
    /* 0110  jmp	fand_row */
    goto L00FA;
L0112: /* fand_done */
    /* 0112  pop	di */
    DI = pop16();
L0113:
    /* 0113  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0114: /* fill_clr_ret */
    /* 0114  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* ops 4 (0115h, and), 3 (011Dh, or) and 5 (0125h, xor): each patches the opcode byte of the
       `and es:[di],ax` at fill_logic_patch (26h is the es: prefix, the byte after it becomes 21h, 09h or 31h),
       then the common plane loop fill_logic_start runs the row loop fill_logic_rows. */
L0115: /* rect_fill_op_and */
    /* 0115  mov	byte ptr cs:fill_logic_patch+1,OPC_AND */
    wb(CODE_GFX, 0x166, 0x21);
L011B:
    /* 011B  jmp	short fill_logic_start */
    goto L012B;
L011D: /* rect_fill_op_or */
    /* 011D  mov	byte ptr cs:fill_logic_patch+1,OPC_OR */
    wb(CODE_GFX, 0x166, 0x9);
L0123:
    /* 0123  jmp	short fill_logic_start */
    goto L012B;
L0125: /* rect_fill_op_xor */
    /* 0125  mov	byte ptr cs:fill_logic_patch+1,OPC_XOR */
    wb(CODE_GFX, 0x166, 0x31);
L012B: /* fill_logic_start */
    /* 012B  mov	bx,101h */
    BX = 0x101;
L012E: /* fill_logic_plane */
    /* 012E  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L0131:
    /* 0131  mov	ah,bh */
    AH = BH;
L0133:
    /* 0133  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L0135:
    /* 0135  out	dx,ax */
    asm_out16(DX, AX);
L0136:
    /* 0136  call	near ptr _fill_plane_pattern */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05CF), 0x0139)) != 0) return c;
L0139:
    /* 0139  call	fill_logic_rows */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0147), 0x013C)) != 0) return c;
L013C:
    /* 013C  inc	bl */
    BL = (uint8_t)(BL + 1);
L013E:
    /* 013E  shl	bh,1 */
    BH = (uint8_t)(BH << 1);
L0140:
    /* 0140  cmp	bh,8 */
    sub8(BH, 0x8, 0);
L0143:
    /* 0143  jg	short fill_logic_ret */
    if (!ZF && SF == OF) goto L0177;
L0145:
    /* 0145  jmp	fill_logic_plane */
    goto L012E;

    /* row loop of ops 3, 4, 5: dst = dst <op> pattern word */
L0147: /* fill_logic_rows */
    /* 0147  push	di */
    push16(DI);
L0148:
    /* 0148  push	ds */
    push16(asm_ds);
L0149:
    /* 0149  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L014C:
    /* 014C  mov	ds,bp */
    SET_DS(BP);
L014E:
    /* 014E  mov	bp,ds:_blt_dst_stride */
    BP = rw(pDS, 0x5429);
L0152:
    /* 0152  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L0156:
    /* 0156  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L015A:
    /* 015A  mov	dh,cl */
    DH = CL;
L015C:
    /* 015C  pop	ds */
    SET_DS(pop16());
L015D: /* fill_logic_row */
    /* 015D  cmp	dl,ch */
    sub8(DL, CH, 0);
L015F:
    /* 015F  je	short fill_logic_rows_done */
    if (ZF) goto L0175;
L0161:
    /* 0161  dec	dl */
    DL = (uint8_t)(DL - 1);
L0163:
    /* 0163  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0165: /* fill_logic_patch */
    /* 0165  and	es:[di],ax */
    /* by hand: and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1 */
    { uint8_t op_ = CODE_GFX[0x0166]; uint16_t v_ = rw(pES, DI);
      v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));
      ww(pES, DI, v_); }
L0168:
    /* 0168  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L016B:
    /* 016B  loop	fill_logic_patch */
    if (--CX) goto L0165;
L016D:
    /* 016D  mov	cl,dh */
    CL = DH;
L016F:
    /* 016F  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L0171:
    /* 0171  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0173:
    /* 0173  jmp	fill_logic_row */
    goto L015D;
L0175: /* fill_logic_rows_done */
    /* 0175  pop	di */
    DI = pop16();
L0176:
    /* 0176  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0177: /* fill_logic_ret */
    /* 0177  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0178: /* rect_fill_op_none */
    /* 0178  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0179: /* _rect_fill_far */
    /* 0179  push	di */
    push16(DI);
L017A:
    /* 017A  push	si */
    push16(SI);
L017B:
    /* 017B  push	bp */
    push16(BP);
L017C:
    /* 017C  push	ds */
    push16(asm_ds);
L017D:
    /* 017D  push	es */
    push16(asm_es);
L017E:
    /* 017E  cld */
    DF = 0;
L017F:
    /* 017F  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0182:
    /* 0182  mov	ds,bx */
    SET_DS(BX);
L0184:
    /* 0184  mov	es,dx */
    SET_ES(DX);
L0186:
    /* 0186  mov	di,ax */
    DI = AX;
L0188:
    /* 0188  mov	word ptr es:[di+BLTREQ_DST_W],PAGE_WIDTH_WORDS */
    ww(pES, DI + 0x18, 0x14);
L018E:
    /* 018E  mov	word ptr es:[di+BLTREQ_DST_H],PAGE_HEIGHT_ROWS */
    ww(pES, DI + 0x1A, 0x19);
L0194:
    /* 0194  mov	byte ptr ds:_blt_src_kind,BLT_KIND_NONE */
    wb(pDS, 0x541F, 0x2);
L0199:
    /* 0199  mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    wb(pDS, 0x5420, 0x1);
L019E:
    /* 019E  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L01A2:
    /* 01A2  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L01A4:
    /* 01A4  call	word ptr [bx+_rect_fill_mode_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BX + 0x4DDA)), 0x01A8)) != 0) return c;
L01A8:
    /* 01A8  pop	es */
    SET_ES(pop16());
L01A9:
    /* 01A9  pop	ds */
    SET_DS(pop16());
L01AA:
    /* 01AA  pop	bp */
    BP = pop16();
L01AB:
    /* 01AB  pop	si */
    SI = pop16();
L01AC:
    /* 01AC  pop	di */
    DI = pop16();
L01AD:
    /* 01AD  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L01AE: /* rect_fill_mode_cga */
    /* 01AE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L01AF: /* rect_fill_mode_tandy */
    /* 01AF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L01B0: /* rect_fill_mode_mcga */
    /* 01B0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
