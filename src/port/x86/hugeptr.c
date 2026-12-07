/* hugeptr.c: replaces src/sys/HUGEPTR.ASM (HUGEPTR, 0000..00A9 of its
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

uint32_t asm_mod_HUGEPTR(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x0000: goto L0000;
    case 0x0001: goto L0001;
    case 0x0002: goto L0002;
    case 0x0003: goto L0003;
    case 0x0004: goto L0004;
    case 0x0005: goto L0005;
    case 0x0008: goto L0008;
    case 0x000A: goto L000A;
    case 0x000B: goto L000B;
    case 0x000C: goto L000C;
    case 0x000D: goto L000D;
    case 0x0010: goto L0010;
    case 0x0012: goto L0012;
    case 0x0014: goto L0014;
    case 0x0015: goto L0015;
    case 0x0016: goto L0016;
    case 0x0018: goto L0018;
    case 0x001A: goto L001A;
    case 0x001C: goto L001C;
    case 0x001E: goto L001E;
    case 0x0020: goto L0020;
    case 0x0022: goto L0022;
    case 0x0024: goto L0024;
    case 0x0026: goto L0026;
    case 0x0028: goto L0028;
    case 0x002A: goto L002A;
    case 0x002D: goto L002D;
    case 0x002F: goto L002F;
    case 0x0031: goto L0031;
    case 0x0033: goto L0033;
    case 0x0035: goto L0035;
    case 0x0036: goto L0036;
    case 0x0039: goto L0039;
    case 0x003B: goto L003B;
    case 0x003E: goto L003E;
    case 0x003F: goto L003F;
    case 0x0040: goto L0040;
    case 0x0041: goto L0041;
    case 0x0042: goto L0042;
    case 0x0043: goto L0043;
    case 0x0044: goto L0044;
    case 0x0045: goto L0045;
    case 0x0046: goto L0046;
    case 0x0047: goto L0047;
    case 0x0048: goto L0048;
    case 0x0049: goto L0049;
    case 0x004A: goto L004A;
    case 0x004D: goto L004D;
    case 0x004F: goto L004F;
    case 0x0050: goto L0050;
    case 0x0051: goto L0051;
    case 0x0052: goto L0052;
    case 0x0055: goto L0055;
    case 0x0057: goto L0057;
    case 0x0059: goto L0059;
    case 0x005A: goto L005A;
    case 0x005B: goto L005B;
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
    case 0x0072: goto L0072;
    case 0x0074: goto L0074;
    case 0x0076: goto L0076;
    case 0x0079: goto L0079;
    case 0x007A: goto L007A;
    case 0x007C: goto L007C;
    case 0x007E: goto L007E;
    case 0x0080: goto L0080;
    case 0x0082: goto L0082;
    case 0x0083: goto L0083;
    case 0x0084: goto L0084;
    case 0x0085: goto L0085;
    case 0x0086: goto L0086;
    case 0x0087: goto L0087;
    case 0x0088: goto L0088;
    case 0x0089: goto L0089;
    case 0x008A: goto L008A;
    case 0x008B: goto L008B;
    case 0x008C: goto L008C;
    case 0x008D: goto L008D;
    case 0x008E: goto L008E;
    case 0x0090: goto L0090;
    case 0x0093: goto L0093;
    case 0x0095: goto L0095;
    case 0x0097: goto L0097;
    case 0x0099: goto L0099;
    case 0x009B: goto L009B;
    case 0x009D: goto L009D;
    case 0x009F: goto L009F;
    case 0x00A1: goto L00A1;
    case 0x00A3: goto L00A3;
    case 0x00A4: goto L00A4;
    case 0x00A5: goto L00A5;
    case 0x00A6: goto L00A6;
    case 0x00A7: goto L00A7;
    case 0x00A8: goto L00A8;
    default: asm_bad_entry("HUGEPTR.ASM", entry);
    }
L0000: /* _farptr_add_far */
    /* 0000  push	di */
    push16(DI);
L0001:
    /* 0001  push	si */
    push16(SI);
L0002:
    /* 0002  push	bp */
    push16(BP);
L0003:
    /* 0003  push	ds */
    push16(asm_ds);
L0004:
    /* 0004  push	es */
    push16(asm_es);
L0005:
    /* 0005  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0008:
    /* 0008  mov	ds,bp */
    SET_DS(BP);
L000A:
    /* 000A  push	ax */
    push16(AX);
L000B:
    /* 000B  push	bx */
    push16(BX);
L000C:
    /* 000C  push	cs */
    push16((uint16_t)(0x0CDA + PORT_LOAD_SEG));
L000D:
    /* 000D  call	near ptr _farptr_norm_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0CDA + PORT_LOAD_SEG, 0x0010)) != 0) return c;
L0010:
    /* 0010  mov	es,dx */
    SET_ES(DX);
L0012:
    /* 0012  mov	di,ax */
    DI = AX;
L0014:
    /* 0014  pop	bx */
    BX = pop16();
L0015:
    /* 0015  pop	ax */
    AX = pop16();
L0016:
    /* 0016  mov	cx,ax */
    CX = AX;
L0018:
    /* 0018  shr	bx,1 */
    BX = shr16(BX, 1);
L001A:
    /* 001A  rcr	ax,1 */
    AX = rcr16(AX, 1);
L001C:
    /* 001C  shr	bx,1 */
    BX = shr16(BX, 1);
L001E:
    /* 001E  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0020:
    /* 0020  shr	bx,1 */
    BX = shr16(BX, 1);
L0022:
    /* 0022  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0024:
    /* 0024  shr	bx,1 */
    BX = shr16(BX, 1);
L0026:
    /* 0026  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0028:
    /* 0028  mov	bx,cx */
    BX = CX;
L002A:
    /* 002A  and	bx,PARA_OFFSET_MASK */
    BX = (uint16_t)(BX & 0xF);
L002D:
    /* 002D  add	bx,di */
    BX = (uint16_t)(BX + DI);
L002F:
    /* 002F  mov	dx,bx */
    DX = BX;
L0031:
    /* 0031  mov	bx,es */
    BX = asm_es;
L0033:
    /* 0033  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L0035:
    /* 0035  xchg	ax,dx */
    { uint16_t t_ = DX;
    DX = AX;
    AX = t_; }
L0036:
    /* 0036  cmp	ax,0Fh */
    sub16(AX, 0xF, 0);
L0039:
    /* 0039  jle	short add_done */
    if (ZF || SF != OF) goto L003F;
L003B:
    /* 003B  and	ax,PARA_OFFSET_MASK */
    AX = logic16((uint16_t)(AX & 0xF));
L003E:
    /* 003E  inc	dx */
    DX = inc16(DX);
L003F: /* add_done */
    /* 003F  pop	es */
    SET_ES(pop16());
L0040:
    /* 0040  pop	ds */
    SET_DS(pop16());
L0041:
    /* 0041  pop	bp */
    BP = pop16();
L0042:
    /* 0042  pop	si */
    SI = pop16();
L0043:
    /* 0043  pop	di */
    DI = pop16();
L0044:
    /* 0044  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0045: /* _farptr_sub_far */
    /* 0045  push	di */
    push16(DI);
L0046:
    /* 0046  push	si */
    push16(SI);
L0047:
    /* 0047  push	bp */
    push16(BP);
L0048:
    /* 0048  push	ds */
    push16(asm_ds);
L0049:
    /* 0049  push	es */
    push16(asm_es);
L004A:
    /* 004A  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L004D:
    /* 004D  mov	ds,bp */
    SET_DS(BP);
L004F:
    /* 004F  push	ax */
    push16(AX);
L0050:
    /* 0050  push	bx */
    push16(BX);
L0051:
    /* 0051  push	cs */
    push16((uint16_t)(0x0CDA + PORT_LOAD_SEG));
L0052:
    /* 0052  call	near ptr _farptr_norm_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0CDA + PORT_LOAD_SEG, 0x0055)) != 0) return c;
L0055:
    /* 0055  mov	es,dx */
    SET_ES(DX);
L0057:
    /* 0057  mov	di,ax */
    DI = AX;
L0059:
    /* 0059  pop	bx */
    BX = pop16();
L005A:
    /* 005A  pop	ax */
    AX = pop16();
L005B:
    /* 005B  mov	cx,ax */
    CX = AX;
L005D:
    /* 005D  shr	bx,1 */
    BX = shr16(BX, 1);
L005F:
    /* 005F  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0061:
    /* 0061  shr	bx,1 */
    BX = shr16(BX, 1);
L0063:
    /* 0063  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0065:
    /* 0065  shr	bx,1 */
    BX = shr16(BX, 1);
L0067:
    /* 0067  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0069:
    /* 0069  shr	bx,1 */
    BX = shr16(BX, 1);
L006B:
    /* 006B  rcr	ax,1 */
    AX = rcr16(AX, 1);
L006D:
    /* 006D  mov	bx,cx */
    BX = CX;
L006F:
    /* 006F  and	bx,PARA_OFFSET_MASK */
    BX = (uint16_t)(BX & 0xF);
L0072:
    /* 0072  sub	di,bx */
    DI = sub16(DI, BX, 0);
L0074:
    /* 0074  jae	short sub_nob */
    if (!CF) goto L007A;
L0076:
    /* 0076  add	di,PARA_SIZE */
    DI = (uint16_t)(DI + 0x10);
L0079:
    /* 0079  inc	ax */
    AX = (uint16_t)(AX + 1);
L007A: /* sub_nob */
    /* 007A  mov	dx,di */
    DX = DI;
L007C:
    /* 007C  mov	bx,es */
    BX = asm_es;
L007E:
    /* 007E  sub	bx,ax */
    BX = sub16(BX, AX, 0);
L0080:
    /* 0080  mov	ax,bx */
    AX = BX;
L0082:
    /* 0082  xchg	ax,dx */
    { uint16_t t_ = DX;
    DX = AX;
    AX = t_; }
L0083:
    /* 0083  pop	es */
    SET_ES(pop16());
L0084:
    /* 0084  pop	ds */
    SET_DS(pop16());
L0085:
    /* 0085  pop	bp */
    BP = pop16();
L0086:
    /* 0086  pop	si */
    SI = pop16();
L0087:
    /* 0087  pop	di */
    DI = pop16();
L0088:
    /* 0088  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0089: /* _farptr_norm_far */
    /* 0089  push	di */
    push16(DI);
L008A:
    /* 008A  push	si */
    push16(SI);
L008B:
    /* 008B  push	bp */
    push16(BP);
L008C:
    /* 008C  push	ds */
    push16(asm_ds);
L008D:
    /* 008D  push	es */
    push16(asm_es);
L008E:
    /* 008E  mov	ax,di */
    AX = DI;
L0090:
    /* 0090  and	di,PARA_OFFSET_MASK */
    DI = (uint16_t)(DI & 0xF);
L0093:
    /* 0093  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0095:
    /* 0095  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0097:
    /* 0097  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0099:
    /* 0099  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L009B:
    /* 009B  mov	bx,es */
    BX = asm_es;
L009D:
    /* 009D  add	ax,bx */
    AX = add16(AX, BX, 0);
L009F:
    /* 009F  mov	dx,ax */
    DX = AX;
L00A1:
    /* 00A1  mov	ax,di */
    AX = DI;
L00A3:
    /* 00A3  pop	es */
    SET_ES(pop16());
L00A4:
    /* 00A4  pop	ds */
    SET_DS(pop16());
L00A5:
    /* 00A5  pop	bp */
    BP = pop16();
L00A6:
    /* 00A6  pop	si */
    SI = pop16();
L00A7:
    /* 00A7  pop	di */
    DI = pop16();
L00A8:
    /* 00A8  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
