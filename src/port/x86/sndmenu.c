/* sndmenu.c: replaces src/sound/SNDMENU.ASM (SNDMENU, 0000..0099 of its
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

uint32_t asm_mod_SNDMENU(uint16_t entry)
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
    case 0x000D: goto L000D;
    case 0x000F: goto L000F;
    case 0x0012: goto L0012;
    case 0x0014: goto L0014;
    case 0x0017: goto L0017;
    case 0x0019: goto L0019;
    case 0x001B: goto L001B;
    case 0x001D: goto L001D;
    case 0x001F: goto L001F;
    case 0x0021: goto L0021;
    case 0x0024: goto L0024;
    case 0x0027: goto L0027;
    case 0x0029: goto L0029;
    case 0x002C: goto L002C;
    case 0x002F: goto L002F;
    case 0x0032: goto L0032;
    case 0x0034: goto L0034;
    case 0x0036: goto L0036;
    case 0x0038: goto L0038;
    case 0x0039: goto L0039;
    case 0x003B: goto L003B;
    case 0x003D: goto L003D;
    case 0x003F: goto L003F;
    case 0x0040: goto L0040;
    case 0x0042: goto L0042;
    case 0x0045: goto L0045;
    case 0x0046: goto L0046;
    case 0x0048: goto L0048;
    case 0x004A: goto L004A;
    case 0x004F: goto L004F;
    case 0x0051: goto L0051;
    case 0x0053: goto L0053;
    case 0x0058: goto L0058;
    case 0x005A: goto L005A;
    case 0x005C: goto L005C;
    case 0x0061: goto L0061;
    case 0x0063: goto L0063;
    case 0x0065: goto L0065;
    case 0x006A: goto L006A;
    case 0x006C: goto L006C;
    case 0x006E: goto L006E;
    case 0x0074: goto L0074;
    case 0x0076: goto L0076;
    case 0x007C: goto L007C;
    case 0x007E: goto L007E;
    case 0x0084: goto L0084;
    case 0x0086: goto L0086;
    case 0x008C: goto L008C;
    case 0x008E: goto L008E;
    case 0x0093: goto L0093;
    case 0x0094: goto L0094;
    case 0x0095: goto L0095;
    case 0x0096: goto L0096;
    case 0x0097: goto L0097;
    case 0x0098: goto L0098;
    default: asm_bad_entry("SNDMENU.ASM", entry);
    }
L0000: /* _sound_menu_far */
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
    /* 0005  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0008:
    /* 0008  mov	ds,ax */
    SET_DS(AX);
L000A:
    /* 000A  mov	ax,2 */
    AX = 0x2;
L000D:
    /* 000D  int	INT_VIDEO */
    asm_int(0x10);
L000F:
    /* 000F  mov	si,offset DGROUP:_sound_menu_title_str */
    SI = 0x6840;
L0012:
    /* 0012  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L0014:
    /* 0014  mov	dx,101h */
    DX = 0x101;
L0017:
    /* 0017  mov	ah,BIOS_SET_CURSOR */
    AH = 0x2;
L0019:
    /* 0019  int	INT_VIDEO */
    asm_int(0x10);
L001B:
    /* 001B  mov	ah,DOS_PRINT_STRING */
    AH = 0x9;
L001D:
    /* 001D  mov	dx,si */
    DX = SI;
L001F:
    /* 001F  int	INT_DOS */
    asm_int(0x21);
L0021:
    /* 0021  mov	si,offset DGROUP:_sound_menu_dev_strs */
    SI = 0x6858;
L0024:
    /* 0024  mov	di,offset DGROUP:_sound_menu_dev_shown */
    DI = 0x689E;
L0027:
    /* 0027  mov	bh,0 */
    BH = 0x0;
L0029:
    /* 0029  mov	cx,4 */
    CX = 0x4;
L002C:
    /* 002C  mov	dx,0A21h */
    DX = 0xA21;
L002F: /* next_line */
    /* 002F  cmp	byte ptr [di],1 */
    sub8(rb(pDS, DI), 0x1, 0);
L0032:
    /* 0032  jne	short skip_line */
    if (!ZF) goto L0042;
L0034:
    /* 0034  mov	ah,BIOS_SET_CURSOR */
    AH = 0x2;
L0036:
    /* 0036  int	INT_VIDEO */
    asm_int(0x10);
L0038:
    /* 0038  push	dx */
    push16(DX);
L0039:
    /* 0039  mov	ah,DOS_PRINT_STRING */
    AH = 0x9;
L003B:
    /* 003B  mov	dx,si */
    DX = SI;
L003D:
    /* 003D  int	INT_DOS */
    asm_int(0x21);
L003F:
    /* 003F  pop	dx */
    DX = pop16();
L0040:
    /* 0040  inc	dh */
    DH = (uint8_t)(DH + 1);
L0042: /* skip_line */
    /* 0042  add	si,MENU_LINE_SIZE */
    SI = (uint16_t)(SI + 0x11);
L0045:
    /* 0045  inc	di */
    DI = (uint16_t)(DI + 1);
L0046:
    /* 0046  loop	next_line */
    if (--CX) goto L002F;
L0048: /* wait_key */
    /* 0048  mov	al,SCAN_F5 */
    AL = 0x3F;
L004A:
    /* 004A  call	_key_test_far */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x97AA), 0x102C + PORT_LOAD_SEG, 0x004F)) != 0) return c;
L004F:
    /* 004F  jnz	short is_f5 */
    if (!ZF) goto L006E;
L0051:
    /* 0051  mov	al,SCAN_F6 */
    AL = 0x40;
L0053:
    /* 0053  call	_key_test_far */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x97AA), 0x102C + PORT_LOAD_SEG, 0x0058)) != 0) return c;
L0058:
    /* 0058  jnz	short is_f6 */
    if (!ZF) goto L0076;
L005A:
    /* 005A  mov	al,SCAN_F7 */
    AL = 0x41;
L005C:
    /* 005C  call	_key_test_far */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x97AA), 0x102C + PORT_LOAD_SEG, 0x0061)) != 0) return c;
L0061:
    /* 0061  jnz	short is_f7 */
    if (!ZF) goto L007E;
L0063:
    /* 0063  mov	al,SCAN_F8 */
    AL = 0x42;
L0065:
    /* 0065  call	_key_test_far */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x97AA), 0x102C + PORT_LOAD_SEG, 0x006A)) != 0) return c;
L006A:
    /* 006A  jnz	short is_f8 */
    if (!ZF) goto L0086;
L006C:
    /* 006C  jmp	wait_key */
    goto L0048;
L006E: /* is_f5 */
    /* 006E  mov	_sound_dev,SND_NONE */
    ww(pDS, 0x689C, 0x8000);
L0074:
    /* 0074  jmp	short done */
    goto L0093;
L0076: /* is_f6 */
    /* 0076  mov	_sound_dev,SND_SPEAKER */
    ww(pDS, 0x689C, 0x0);
L007C:
    /* 007C  jmp	short done */
    goto L0093;
L007E: /* is_f7 */
    /* 007E  mov	_sound_dev,SND_ADLIB */
    ww(pDS, 0x689C, 0x1);
L0084:
    /* 0084  jmp	short done */
    goto L0093;
L0086: /* is_f8 */
    /* 0086  mov	_sound_dev,SND_MT32 */
    ww(pDS, 0x689C, 0x4);
L008C:
    /* 008C  jmp	short done */
    goto L0093;
L008E:
    /* 008E  call	_kbd_flush_far */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x97AE), 0x102C + PORT_LOAD_SEG, 0x0093)) != 0) return c;
L0093: /* done */
    /* 0093  pop	es */
    SET_ES(pop16());
L0094:
    /* 0094  pop	ds */
    SET_DS(pop16());
L0095:
    /* 0095  pop	bp */
    BP = pop16();
L0096:
    /* 0096  pop	si */
    SI = pop16();
L0097:
    /* 0097  pop	di */
    DI = pop16();
L0098:
    /* 0098  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
