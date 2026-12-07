/* gfxbltpp.c: replaces src/gfx/GFXBLTPP.ASM (GFXBLTPP, 1060..12A7 of its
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

uint32_t asm_mod_GFXBLTPP(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x1060: goto L1060;
    case 0x1063: goto L1063;
    case 0x1066: goto L1066;
    case 0x1069: goto L1069;
    case 0x106C: goto L106C;
    case 0x1070: goto L1070;
    case 0x1071: goto L1071;
    case 0x1073: goto L1073;
    case 0x1076: goto L1076;
    case 0x1077: goto L1077;
    case 0x1078: goto L1078;
    case 0x107B: goto L107B;
    case 0x107D: goto L107D;
    case 0x107F: goto L107F;
    case 0x1083: goto L1083;
    case 0x1084: goto L1084;
    case 0x1086: goto L1086;
    case 0x1087: goto L1087;
    case 0x1088: goto L1088;
    case 0x108B: goto L108B;
    case 0x108E: goto L108E;
    case 0x108F: goto L108F;
    case 0x1090: goto L1090;
    case 0x1093: goto L1093;
    case 0x1095: goto L1095;
    case 0x1099: goto L1099;
    case 0x109D: goto L109D;
    case 0x109F: goto L109F;
    case 0x10A0: goto L10A0;
    case 0x10A3: goto L10A3;
    case 0x10A5: goto L10A5;
    case 0x10A7: goto L10A7;
    case 0x10A9: goto L10A9;
    case 0x10AB: goto L10AB;
    case 0x10AD: goto L10AD;
    case 0x10AF: goto L10AF;
    case 0x10B2: goto L10B2;
    case 0x10B5: goto L10B5;
    case 0x10B7: goto L10B7;
    case 0x10B8: goto L10B8;
    case 0x10BB: goto L10BB;
    case 0x10BC: goto L10BC;
    case 0x10BF: goto L10BF;
    case 0x10C1: goto L10C1;
    case 0x10C5: goto L10C5;
    case 0x10C9: goto L10C9;
    case 0x10CB: goto L10CB;
    case 0x10CC: goto L10CC;
    case 0x10CE: goto L10CE;
    case 0x10D0: goto L10D0;
    case 0x10D3: goto L10D3;
    case 0x10D6: goto L10D6;
    case 0x10D9: goto L10D9;
    case 0x10DB: goto L10DB;
    case 0x10DD: goto L10DD;
    case 0x10DF: goto L10DF;
    case 0x10E2: goto L10E2;
    case 0x10E3: goto L10E3;
    case 0x10E5: goto L10E5;
    case 0x10E7: goto L10E7;
    case 0x10EA: goto L10EA;
    case 0x10EB: goto L10EB;
    case 0x10EE: goto L10EE;
    case 0x10EF: goto L10EF;
    case 0x10F2: goto L10F2;
    case 0x10F5: goto L10F5;
    case 0x10F6: goto L10F6;
    case 0x10F9: goto L10F9;
    case 0x10FB: goto L10FB;
    case 0x10FD: goto L10FD;
    case 0x1100: goto L1100;
    case 0x1103: goto L1103;
    case 0x1104: goto L1104;
    case 0x1107: goto L1107;
    case 0x110A: goto L110A;
    case 0x110B: goto L110B;
    case 0x110E: goto L110E;
    case 0x1110: goto L1110;
    case 0x1112: goto L1112;
    case 0x1115: goto L1115;
    case 0x1118: goto L1118;
    case 0x1119: goto L1119;
    case 0x111C: goto L111C;
    case 0x111F: goto L111F;
    case 0x1120: goto L1120;
    case 0x1123: goto L1123;
    case 0x1125: goto L1125;
    case 0x1127: goto L1127;
    case 0x112A: goto L112A;
    case 0x112D: goto L112D;
    case 0x112E: goto L112E;
    case 0x1131: goto L1131;
    case 0x1134: goto L1134;
    case 0x1135: goto L1135;
    case 0x1138: goto L1138;
    case 0x113A: goto L113A;
    case 0x113C: goto L113C;
    case 0x113F: goto L113F;
    case 0x1142: goto L1142;
    case 0x1145: goto L1145;
    case 0x1147: goto L1147;
    case 0x1149: goto L1149;
    case 0x114B: goto L114B;
    case 0x114D: goto L114D;
    case 0x1150: goto L1150;
    case 0x1153: goto L1153;
    case 0x1155: goto L1155;
    case 0x1156: goto L1156;
    case 0x1157: goto L1157;
    case 0x115D: goto L115D;
    case 0x115F: goto L115F;
    case 0x1165: goto L1165;
    case 0x1167: goto L1167;
    case 0x116D: goto L116D;
    case 0x1170: goto L1170;
    case 0x1172: goto L1172;
    case 0x1173: goto L1173;
    case 0x1176: goto L1176;
    case 0x1178: goto L1178;
    case 0x1179: goto L1179;
    case 0x117B: goto L117B;
    case 0x117D: goto L117D;
    case 0x1180: goto L1180;
    case 0x1181: goto L1181;
    case 0x1183: goto L1183;
    case 0x1186: goto L1186;
    case 0x1187: goto L1187;
    case 0x1189: goto L1189;
    case 0x118C: goto L118C;
    case 0x118E: goto L118E;
    case 0x1190: goto L1190;
    case 0x1192: goto L1192;
    case 0x1194: goto L1194;
    case 0x1196: goto L1196;
    case 0x1197: goto L1197;
    case 0x1198: goto L1198;
    case 0x1199: goto L1199;
    case 0x119A: goto L119A;
    case 0x119D: goto L119D;
    case 0x119F: goto L119F;
    case 0x11A3: goto L11A3;
    case 0x11A7: goto L11A7;
    case 0x11A9: goto L11A9;
    case 0x11AB: goto L11AB;
    case 0x11AC: goto L11AC;
    case 0x11AF: goto L11AF;
    case 0x11B1: goto L11B1;
    case 0x11B3: goto L11B3;
    case 0x11B5: goto L11B5;
    case 0x11B7: goto L11B7;
    case 0x11BA: goto L11BA;
    case 0x11BD: goto L11BD;
    case 0x11C0: goto L11C0;
    case 0x11C2: goto L11C2;
    case 0x11C4: goto L11C4;
    case 0x11C6: goto L11C6;
    case 0x11C8: goto L11C8;
    case 0x11CB: goto L11CB;
    case 0x11CE: goto L11CE;
    case 0x11D0: goto L11D0;
    case 0x11D1: goto L11D1;
    case 0x11D2: goto L11D2;
    case 0x11D3: goto L11D3;
    case 0x11D4: goto L11D4;
    case 0x11D5: goto L11D5;
    case 0x11D6: goto L11D6;
    case 0x11D7: goto L11D7;
    case 0x11D8: goto L11D8;
    case 0x11D9: goto L11D9;
    case 0x11DA: goto L11DA;
    case 0x11DB: goto L11DB;
    case 0x11DC: goto L11DC;
    case 0x11DD: goto L11DD;
    case 0x11DE: goto L11DE;
    case 0x11DF: goto L11DF;
    case 0x11E0: goto L11E0;
    case 0x11E3: goto L11E3;
    case 0x11E6: goto L11E6;
    case 0x11E7: goto L11E7;
    case 0x11E8: goto L11E8;
    case 0x11EB: goto L11EB;
    case 0x11ED: goto L11ED;
    case 0x11F1: goto L11F1;
    case 0x11F5: goto L11F5;
    case 0x11F7: goto L11F7;
    case 0x11F8: goto L11F8;
    case 0x11FA: goto L11FA;
    case 0x11FC: goto L11FC;
    case 0x11FE: goto L11FE;
    case 0x1200: goto L1200;
    case 0x1202: goto L1202;
    case 0x1204: goto L1204;
    case 0x1206: goto L1206;
    case 0x1209: goto L1209;
    case 0x120C: goto L120C;
    case 0x120E: goto L120E;
    case 0x120F: goto L120F;
    case 0x1210: goto L1210;
    case 0x1213: goto L1213;
    case 0x1215: goto L1215;
    case 0x1216: goto L1216;
    case 0x1218: goto L1218;
    case 0x121A: goto L121A;
    case 0x121D: goto L121D;
    case 0x121E: goto L121E;
    case 0x1220: goto L1220;
    case 0x1223: goto L1223;
    case 0x1224: goto L1224;
    case 0x1226: goto L1226;
    case 0x1228: goto L1228;
    case 0x122A: goto L122A;
    case 0x122C: goto L122C;
    case 0x122E: goto L122E;
    case 0x1230: goto L1230;
    case 0x1232: goto L1232;
    case 0x1233: goto L1233;
    case 0x1234: goto L1234;
    case 0x1235: goto L1235;
    case 0x1236: goto L1236;
    case 0x1239: goto L1239;
    case 0x123B: goto L123B;
    case 0x123F: goto L123F;
    case 0x1243: goto L1243;
    case 0x1245: goto L1245;
    case 0x1246: goto L1246;
    case 0x1248: goto L1248;
    case 0x124A: goto L124A;
    case 0x124C: goto L124C;
    case 0x124D: goto L124D;
    case 0x124F: goto L124F;
    case 0x1251: goto L1251;
    case 0x1254: goto L1254;
    case 0x1255: goto L1255;
    case 0x1257: goto L1257;
    case 0x1259: goto L1259;
    case 0x125B: goto L125B;
    case 0x125D: goto L125D;
    case 0x1260: goto L1260;
    case 0x1263: goto L1263;
    case 0x1265: goto L1265;
    case 0x1266: goto L1266;
    case 0x1267: goto L1267;
    case 0x1268: goto L1268;
    case 0x126A: goto L126A;
    case 0x126B: goto L126B;
    case 0x126C: goto L126C;
    case 0x126D: goto L126D;
    case 0x126E: goto L126E;
    case 0x126F: goto L126F;
    case 0x1270: goto L1270;
    case 0x1271: goto L1271;
    case 0x1272: goto L1272;
    case 0x1273: goto L1273;
    case 0x1276: goto L1276;
    case 0x1278: goto L1278;
    case 0x127A: goto L127A;
    case 0x127C: goto L127C;
    case 0x127F: goto L127F;
    case 0x1282: goto L1282;
    case 0x1284: goto L1284;
    case 0x1288: goto L1288;
    case 0x128B: goto L128B;
    case 0x128D: goto L128D;
    case 0x1292: goto L1292;
    case 0x1297: goto L1297;
    case 0x129B: goto L129B;
    case 0x129D: goto L129D;
    case 0x12A1: goto L12A1;
    case 0x12A2: goto L12A2;
    case 0x12A3: goto L12A3;
    case 0x12A4: goto L12A4;
    case 0x12A5: goto L12A5;
    case 0x12A6: goto L12A6;
    default: asm_bad_entry("GFXBLTPP.ASM", entry);
    }
L1060: /* _blt_pp_planar */
    /* 1060  mov	si,offset DGROUP:_blt_pp_vga_regs */
    SI = 0x56CE;
L1063:
    /* 1063  call	near ptr _vga_regs_load */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x064D), 0x1066)) != 0) return c;
L1066:
    /* 1066  mov	cx,2 */
    CX = 0x2;
L1069:
    /* 1069  call	near ptr _blt_setup */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x0427), 0x106C)) != 0) return c;
L106C:
    /* 106C  mov	bx,es:[di+BLTREQ_OP] */
    BX = rw(pES, DI + 0x1C);
L1070:
    /* 1070  push	bx */
    push16(BX);
L1071:
    /* 1071  mov	bx,di */
    BX = DI;
L1073:
    /* 1073  call	near ptr _blt_set_ptrs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x052D), 0x1076)) != 0) return c;
L1076:
    /* 1076  pop	bx */
    BX = pop16();
L1077:
    /* 1077  push	ds */
    push16(asm_ds);
L1078:
    /* 1078  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L107B:
    /* 107B  mov	ds,ax */
    SET_DS(AX);
L107D:
    /* 107D  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L107F:
    /* 107F  mov	ax,word ptr [bx+_blt_pp_op_jt] */
    AX = rw(pDS, BX + 0x56B4);
L1083:
    /* 1083  pop	ds */
    SET_DS(pop16());
L1084:
    /* 1084  call	ax */
    if ((c = asm_call(ASM_JMP(0x0AB9, AX), 0x1086)) != 0) return c;
L1086:
    /* 1086  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1087: /* _blt_pp_copy */
    /* 1087  cld */
    DF = 0;
L1088:
    /* 1088  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L108B:
    /* 108B  mov	ax,(0Fh shl 8) or SEQ_MAP_MASK */
    AX = 0xF02;
L108E:
    /* 108E  out	dx,ax */
    asm_out16(DX, AX);
L108F:
    /* 108F  push	ds */
    push16(asm_ds);
L1090:
    /* 1090  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1093:
    /* 1093  mov	ds,ax */
    SET_DS(AX);
L1095:
    /* 1095  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L1099:
    /* 1099  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L109D:
    /* 109D  mov	dh,cl */
    DH = CL;
L109F:
    /* 109F  pop	ds */
    SET_DS(pop16());
L10A0: /* pp_copy_row */
    /* 10A0  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L10A3:
    /* 10A3  je	short pp_copy_done */
    if (ZF) goto L10B7;
L10A5:
    /* 10A5  dec	dl */
    DL = (uint8_t)(DL - 1);
L10A7:
    /* 10A7  rep	movsb */
    while (CX) { wb(pES, DI, rb(pDS, SI)); SI = (uint16_t)(SI + STEP(1)); DI = (uint16_t)(DI + STEP(1)); CX--; }
L10A9:
    /* 10A9  mov	cl,dh */
    CL = DH;
L10AB:
    /* 10AB  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L10AD:
    /* 10AD  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L10AF:
    /* 10AF  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L10B2:
    /* 10B2  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L10B5:
    /* 10B5  jmp	pp_copy_row */
    goto L10A0;
L10B7: /* pp_copy_done */
    /* 10B7  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L10B8: /* _blt_pp_masked */
    /* 10B8  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L10BB:
    /* 10BB  push	ds */
    push16(asm_ds);
L10BC:
    /* 10BC  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L10BF:
    /* 10BF  mov	ds,ax */
    SET_DS(AX);
L10C1:
    /* 10C1  mov	bx,ds:_blt_h */
    BX = rw(pDS, 0x5433);
L10C5:
    /* 10C5  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L10C9:
    /* 10C9  mov	bh,cl */
    BH = CL;
L10CB:
    /* 10CB  pop	ds */
    SET_DS(pop16());
L10CC:
    /* 10CC  jcxz	short pp_msk_none */
    if (!CX) goto L10D0;
L10CE:
    /* 10CE  jmp	short pp_msk_start */
    goto L10D3;
L10D0: /* pp_msk_none */
    /* 10D0  jmp	pp_msk_done */
    goto L1155;
L10D3: /* pp_msk_start */
    /* 10D3  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L10D6: /* pp_msk_row */
    /* 10D6  cmp	bl,0 */
    sub8(BL, 0x0, 0);
L10D9:
    /* 10D9  je	short pp_msk_done */
    if (ZF) goto L1155;
L10DB:
    /* 10DB  dec	bl */
    BL = (uint8_t)(BL - 1);
L10DD:
    /* 10DD  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L10DF: /* pp_msk_word */
    /* 10DF  mov	ax,(8 shl 8) or GC_MODE */
    AX = 0x805;
L10E2:
    /* 10E2  out	dx,ax */
    asm_out16(DX, AX);
L10E3:
    /* 10E3  mov	ax,[si] */
    AX = rw(pDS, SI);
L10E5:
    /* 10E5  mov	bp,ax */
    BP = AX;
L10E7:
    /* 10E7  mov	ax,5 */
    AX = 0x5;
L10EA:
    /* 10EA  out	dx,ax */
    asm_out16(DX, AX);
L10EB:
    /* 10EB  mov	ax,4 */
    AX = 0x4;
L10EE:
    /* 10EE  out	dx,ax */
    asm_out16(DX, AX);
L10EF:
    /* 10EF  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L10F2:
    /* 10F2  mov	ax,(1 shl 8) or SEQ_MAP_MASK */
    AX = 0x102;
L10F5:
    /* 10F5  out	dx,ax */
    asm_out16(DX, AX);
L10F6:
    /* 10F6  mov	ax,es:[di] */
    AX = rw(pES, DI);
L10F9:
    /* 10F9  and	ax,bp */
    AX = (uint16_t)(AX & BP);
L10FB:
    /* 10FB  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L10FD:
    /* 10FD  mov	es:[di],ax */
    ww(pES, DI, AX);
L1100:
    /* 1100  mov	ax,(2 shl 8) or SEQ_MAP_MASK */
    AX = 0x202;
L1103:
    /* 1103  out	dx,ax */
    asm_out16(DX, AX);
L1104:
    /* 1104  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1107:
    /* 1107  mov	ax,(1 shl 8) or GC_READ_MAP */
    AX = 0x104;
L110A:
    /* 110A  out	dx,ax */
    asm_out16(DX, AX);
L110B:
    /* 110B  mov	ax,es:[di] */
    AX = rw(pES, DI);
L110E:
    /* 110E  and	ax,bp */
    AX = (uint16_t)(AX & BP);
L1110:
    /* 1110  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L1112:
    /* 1112  mov	es:[di],ax */
    ww(pES, DI, AX);
L1115:
    /* 1115  mov	ax,(2 shl 8) or GC_READ_MAP */
    AX = 0x204;
L1118:
    /* 1118  out	dx,ax */
    asm_out16(DX, AX);
L1119:
    /* 1119  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L111C:
    /* 111C  mov	ax,(4 shl 8) or SEQ_MAP_MASK */
    AX = 0x402;
L111F:
    /* 111F  out	dx,ax */
    asm_out16(DX, AX);
L1120:
    /* 1120  mov	ax,es:[di] */
    AX = rw(pES, DI);
L1123:
    /* 1123  and	ax,bp */
    AX = (uint16_t)(AX & BP);
L1125:
    /* 1125  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L1127:
    /* 1127  mov	es:[di],ax */
    ww(pES, DI, AX);
L112A:
    /* 112A  mov	ax,(8 shl 8) or SEQ_MAP_MASK */
    AX = 0x802;
L112D:
    /* 112D  out	dx,ax */
    asm_out16(DX, AX);
L112E:
    /* 112E  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1131:
    /* 1131  mov	ax,(3 shl 8) or GC_READ_MAP */
    AX = 0x304;
L1134:
    /* 1134  out	dx,ax */
    asm_out16(DX, AX);
L1135:
    /* 1135  mov	ax,es:[di] */
    AX = rw(pES, DI);
L1138:
    /* 1138  and	ax,bp */
    AX = (uint16_t)(AX & BP);
L113A:
    /* 113A  or	ax,[si] */
    AX = (uint16_t)(AX | rw(pDS, SI));
L113C:
    /* 113C  mov	es:[di],ax */
    ww(pES, DI, AX);
L113F:
    /* 113F  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L1142:
    /* 1142  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L1145:
    /* 1145  loop	pp_msk_word */
    if (--CX) goto L10DF;
L1147:
    /* 1147  mov	cl,bh */
    CL = BH;
L1149:
    /* 1149  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L114B:
    /* 114B  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L114D:
    /* 114D  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L1150:
    /* 1150  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L1153:
    /* 1153  jmp	pp_msk_row */
    goto L10D6;
L1155: /* pp_msk_done */
    /* 1155  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1156: /* blt_pp_op_special */
    /* 1156  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L1157: /* _blt_pp_and */
    /* 1157  mov	byte ptr cs:pp_logic_patch+1,OPC_AND */
    wb(CODE_GFX, 0x11B8, 0x21);
L115D:
    /* 115D  jmp	short pp_logic_start */
    goto L116D;
L115F: /* _blt_pp_or */
    /* 115F  mov	byte ptr cs:pp_logic_patch+1,OPC_OR */
    wb(CODE_GFX, 0x11B8, 0x9);
L1165:
    /* 1165  jmp	short pp_logic_start */
    goto L116D;
L1167: /* _blt_pp_xor */
    /* 1167  mov	byte ptr cs:pp_logic_patch+1,OPC_XOR */
    wb(CODE_GFX, 0x11B8, 0x31);
L116D: /* pp_logic_start */
    /* 116D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1170:
    /* 1170  mov	al,GC_READ_MAP */
    AL = 0x4;
L1172:
    /* 1172  out	dx,al */
    asm_out8(DX, AL);
L1173:
    /* 1173  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1176:
    /* 1176  mov	al,SEQ_MAP_MASK */
    AL = 0x2;
L1178:
    /* 1178  out	dx,al */
    asm_out8(DX, AL);
L1179:
    /* 1179  mov	al,0 */
    AL = 0x0;
L117B:
    /* 117B  mov	ah,1 */
    AH = 0x1;
L117D: /* pp_logic_plane_loop */
    /* 117D  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L1180:
    /* 1180  out	dx,al */
    asm_out8(DX, AL);
L1181:
    /* 1181  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L1183:
    /* 1183  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L1186:
    /* 1186  out	dx,al */
    asm_out8(DX, AL);
L1187:
    /* 1187  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L1189:
    /* 1189  call	pp_logic_plane */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x1196), 0x118C)) != 0) return c;
L118C:
    /* 118C  inc	al */
    AL = (uint8_t)(AL + 1);
L118E:
    /* 118E  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L1190:
    /* 1190  cmp	al,3 */
    sub8(AL, 0x3, 0);
L1192:
    /* 1192  jg	short pp_logic_done */
    if (!ZF && SF == OF) goto L11D4;
L1194:
    /* 1194  jmp	pp_logic_plane_loop */
    goto L117D;
L1196: /* pp_logic_plane */
    /* 1196  push	ax */
    push16(AX);
L1197:
    /* 1197  push	si */
    push16(SI);
L1198:
    /* 1198  push	di */
    push16(DI);
L1199:
    /* 1199  push	ds */
    push16(asm_ds);
L119A:
    /* 119A  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L119D:
    /* 119D  mov	ds,ax */
    SET_DS(AX);
L119F:
    /* 119F  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L11A3:
    /* 11A3  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L11A7:
    /* 11A7  mov	dh,cl */
    DH = CL;
L11A9:
    /* 11A9  jcxz	short pp_logic_plane_done */
    if (!CX) goto L11D0;
L11AB:
    /* 11AB  pop	ds */
    SET_DS(pop16());
L11AC: /* pp_logic_row */
    /* 11AC  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L11AF:
    /* 11AF  je	short pp_logic_plane_done */
    if (ZF) goto L11D0;
L11B1:
    /* 11B1  dec	dl */
    DL = (uint8_t)(DL - 1);
L11B3:
    /* 11B3  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L11B5: /* pp_logic_word */
    /* 11B5  mov	ax,[si] */
    AX = rw(pDS, SI);
L11B7: /* pp_logic_patch */
    /* 11B7  and	es:[di],ax */
    /* by hand: and/or/xor es:[di],ax: the blit entries write the opcode byte (21h, 09h, 31h) at +1 */
    { uint8_t op_ = CODE_GFX[0x11B8]; uint16_t v_ = rw(pES, DI);
      v_ = op_ == 0x21 ? logic16((uint16_t)(v_ & AX)) : op_ == 0x09 ? logic16((uint16_t)(v_ | AX)) : logic16((uint16_t)(v_ ^ AX));
      ww(pES, DI, v_); }
L11BA:
    /* 11BA  add	si,2 */
    SI = (uint16_t)(SI + 0x2);
L11BD:
    /* 11BD  add	di,2 */
    DI = (uint16_t)(DI + 0x2);
L11C0:
    /* 11C0  loop	pp_logic_word */
    if (--CX) goto L11B5;
L11C2:
    /* 11C2  mov	cl,dh */
    CL = DH;
L11C4:
    /* 11C4  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L11C6:
    /* 11C6  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L11C8:
    /* 11C8  add	si,PAGE_ROW_BYTES */
    SI = (uint16_t)(SI + 0x28);
L11CB:
    /* 11CB  add	di,PAGE_ROW_BYTES */
    DI = (uint16_t)(DI + 0x28);
L11CE:
    /* 11CE  jmp	pp_logic_row */
    goto L11AC;
L11D0: /* pp_logic_plane_done */
    /* 11D0  pop	di */
    DI = pop16();
L11D1:
    /* 11D1  pop	si */
    SI = pop16();
L11D2:
    /* 11D2  pop	ax */
    AX = pop16();
L11D3:
    /* 11D3  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D4: /* pp_logic_done */
    /* 11D4  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D5: /* blt_pp_op_none */
    /* 11D5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D6: /* blt_pp_mode_cga */
    /* 11D6  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D7:
    /* 11D7  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D8:
    /* 11D8  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11D9:
    /* 11D9  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DA:
    /* 11DA  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DB:
    /* 11DB  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DC: /* blt_pp_mode_tandy */
    /* 11DC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DD: /* blt_pp_mode_mcga */
    /* 11DD  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DE: /* blt_pp_mode_vga256 */
    /* 11DE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L11DF:
    /* 11DF  cld */
    DF = 0;
L11E0:
    /* 11E0  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L11E3:
    /* 11E3  mov	ax,(0Fh shl 8) or SEQ_MAP_MASK */
    AX = 0xF02;
L11E6:
    /* 11E6  out	dx,ax */
    asm_out16(DX, AX);
L11E7:
    /* 11E7  push	ds */
    push16(asm_ds);
L11E8:
    /* 11E8  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L11EB:
    /* 11EB  mov	ds,ax */
    SET_DS(AX);
L11ED:
    /* 11ED  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L11F1:
    /* 11F1  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L11F5:
    /* 11F5  mov	dh,cl */
    DH = CL;
L11F7:
    /* 11F7  pop	ds */
    SET_DS(pop16());
L11F8: /* pp_dead_copy_row */
    /* 11F8  cmp	dl,ch */
    sub8(DL, CH, 0);
L11FA:
    /* 11FA  je	short pp_dead_copy_done */
    if (ZF) goto L120E;
L11FC:
    /* 11FC  dec	dl */
    DL = (uint8_t)(DL - 1);
L11FE:
    /* 11FE  rep	movsb */
    while (CX) { wb(pES, DI, rb(pDS, SI)); SI = (uint16_t)(SI + STEP(1)); DI = (uint16_t)(DI + STEP(1)); CX--; }
L1200:
    /* 1200  mov	cl,dh */
    CL = DH;
L1202:
    /* 1202  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L1204:
    /* 1204  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L1206:
    /* 1206  add	si,80 */
    SI = (uint16_t)(SI + 0x50);
L1209:
    /* 1209  add	di,80 */
    DI = (uint16_t)(DI + 0x50);
L120C:
    /* 120C  jmp	pp_dead_copy_row */
    goto L11F8;
L120E: /* pp_dead_copy_done */
    /* 120E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L120F:
    /* 120F  cld */
    DF = 0;
L1210:
    /* 1210  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1213:
    /* 1213  mov	al,GC_READ_MAP */
    AL = 0x4;
L1215:
    /* 1215  out	dx,al */
    asm_out8(DX, AL);
L1216:
    /* 1216  mov	al,0 */
    AL = 0x0;
L1218:
    /* 1218  mov	ah,1 */
    AH = 0x1;
L121A: /* pp_dead_skip_plane */
    /* 121A  mov	dx,PORT_GC_DATA */
    DX = 0x3CF;
L121D:
    /* 121D  out	dx,al */
    asm_out8(DX, AL);
L121E:
    /* 121E  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L1220:
    /* 1220  mov	dx,PORT_SEQ_DATA */
    DX = 0x3C5;
L1223:
    /* 1223  out	dx,al */
    asm_out8(DX, AL);
L1224:
    /* 1224  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L1226:
    /* 1226  jmp	short pp_dead_skip_rows */
    goto L1232;
L1228: /* pp_dead_skip_next_plane */
    /* 1228  inc	al */
    AL = (uint8_t)(AL + 1);
L122A:
    /* 122A  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L122C:
    /* 122C  cmp	al,3 */
    sub8(AL, 0x3, 0);
L122E:
    /* 122E  jg	short pp_dead_skip_done */
    if (!ZF && SF == OF) goto L126A;
L1230:
    /* 1230  jmp	pp_dead_skip_plane */
    goto L121A;
L1232: /* pp_dead_skip_rows */
    /* 1232  push	ax */
    push16(AX);
L1233:
    /* 1233  push	si */
    push16(SI);
L1234:
    /* 1234  push	di */
    push16(DI);
L1235:
    /* 1235  push	ds */
    push16(asm_ds);
L1236:
    /* 1236  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1239:
    /* 1239  mov	ds,ax */
    SET_DS(AX);
L123B:
    /* 123B  mov	dx,ds:_blt_h */
    DX = rw(pDS, 0x5433);
L123F:
    /* 123F  mov	cx,ds:_blt_w */
    CX = rw(pDS, 0x5431);
L1243:
    /* 1243  mov	dh,cl */
    DH = CL;
L1245:
    /* 1245  pop	ds */
    SET_DS(pop16());
L1246: /* pp_dead_skip_row */
    /* 1246  cmp	dl,ch */
    sub8(DL, CH, 0);
L1248:
    /* 1248  je	short pp_dead_skip_rows_done */
    if (ZF) goto L1265;
L124A:
    /* 124A  dec	dl */
    DL = (uint8_t)(DL - 1);
L124C: /* pp_dead_skip_byte */
    /* 124C  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L124D:
    /* 124D  cmp	al,ch */
    sub8(AL, CH, 0);
L124F:
    /* 124F  je	short pp_dead_skip_next_byte */
    if (ZF) goto L1254;
L1251:
    /* 1251  mov	es:[di],al */
    wb(pES, DI, AL);
L1254: /* pp_dead_skip_next_byte */
    /* 1254  inc	di */
    DI = (uint16_t)(DI + 1);
L1255:
    /* 1255  loop	pp_dead_skip_byte */
    if (--CX) goto L124C;
L1257:
    /* 1257  mov	cl,dh */
    CL = DH;
L1259:
    /* 1259  sub	si,cx */
    SI = (uint16_t)(SI - CX);
L125B:
    /* 125B  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L125D:
    /* 125D  add	si,80 */
    SI = (uint16_t)(SI + 0x50);
L1260:
    /* 1260  add	di,80 */
    DI = (uint16_t)(DI + 0x50);
L1263:
    /* 1263  jmp	pp_dead_skip_row */
    goto L1246;
L1265: /* pp_dead_skip_rows_done */
    /* 1265  pop	di */
    DI = pop16();
L1266:
    /* 1266  pop	si */
    SI = pop16();
L1267:
    /* 1267  pop	ax */
    AX = pop16();
L1268:
    /* 1268  jmp	pp_dead_skip_next_plane */
    goto L1228;
L126A: /* pp_dead_skip_done */
    /* 126A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L126B:
    /* 126B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L126C:
    /* 126C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L126D:
    /* 126D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L126E: /* _blit_page_to_page_far */
    /* 126E  push	di */
    push16(DI);
L126F:
    /* 126F  push	si */
    push16(SI);
L1270:
    /* 1270  push	bp */
    push16(BP);
L1271:
    /* 1271  push	ds */
    push16(asm_ds);
L1272:
    /* 1272  push	es */
    push16(asm_es);
L1273:
    /* 1273  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L1276:
    /* 1276  mov	ds,bx */
    SET_DS(BX);
L1278:
    /* 1278  mov	es,dx */
    SET_ES(DX);
L127A:
    /* 127A  mov	di,ax */
    DI = AX;
L127C:
    /* 127C  mov	bx,es:[di] */
    BX = rw(pES, DI);
L127F:
    /* 127F  cmp	bx,1 */
    sub16(BX, 0x1, 0);
L1282:
    /* 1282  jg	short page_to_page_done */
    if (!ZF && SF == OF) goto L12A1;
L1284:
    /* 1284  mov	bp,es:[di+BLTREQ_DST_PAGE] */
    BP = rw(pES, DI + 0xE);
L1288:
    /* 1288  cmp	bp,1 */
    sub16(BP, 0x1, 0);
L128B:
    /* 128B  jg	short page_to_page_done */
    if (!ZF && SF == OF) goto L12A1;
L128D:
    /* 128D  mov	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE */
    wb(pDS, 0x541F, 0x1);
L1292:
    /* 1292  mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    wb(pDS, 0x5420, 0x1);
L1297:
    /* 1297  mov	si,ds:_video_mode */
    SI = rw(pDS, 0x541D);
L129B:
    /* 129B  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L129D:
    /* 129D  call	word ptr [si+_blt_pp_mode_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, SI + 0x56C2)), 0x12A1)) != 0) return c;
L12A1: /* page_to_page_done */
    /* 12A1  pop	es */
    SET_ES(pop16());
L12A2:
    /* 12A2  pop	ds */
    SET_DS(pop16());
L12A3:
    /* 12A3  pop	bp */
    BP = pop16();
L12A4:
    /* 12A4  pop	si */
    SI = pop16();
L12A5:
    /* 12A5  pop	di */
    DI = pop16();
L12A6:
    /* 12A6  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
