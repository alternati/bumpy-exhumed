/* vsync.c: replaces src/gfx/VSYNC.ASM (VSYNC, 0000..0033 of its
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

uint32_t asm_mod_VSYNC(uint16_t entry)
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
    case 0x0009: goto L0009;
    case 0x000B: goto L000B;
    case 0x000F: goto L000F;
    case 0x0010: goto L0010;
    case 0x0011: goto L0011;
    case 0x0012: goto L0012;
    case 0x0013: goto L0013;
    case 0x0014: goto L0014;
    case 0x0015: goto L0015;
    case 0x0018: goto L0018;
    case 0x0019: goto L0019;
    case 0x001B: goto L001B;
    case 0x001D: goto L001D;
    case 0x001E: goto L001E;
    case 0x0020: goto L0020;
    case 0x0022: goto L0022;
    case 0x0023: goto L0023;
    case 0x0024: goto L0024;
    case 0x0025: goto L0025;
    case 0x0028: goto L0028;
    case 0x0029: goto L0029;
    case 0x002B: goto L002B;
    case 0x002D: goto L002D;
    case 0x002E: goto L002E;
    case 0x0030: goto L0030;
    case 0x0032: goto L0032;
    default: asm_bad_entry("VSYNC.ASM", entry);
    }
L0000: /* _vsync_wait_far */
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
    /* 0005  mov	bx,_video_mode */
    BX = rw(pDS, 0x541D);
L0009:
    /* 0009  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L000B:
    /* 000B  call	_vsync_wait_jt[bx] */
    if ((c = asm_call(ASM_JMP(0x1036, rw(pDS, BX + 0x6976)), 0x000F)) != 0) return c;
L000F:
    /* 000F  pop	es */
    SET_ES(pop16());
L0010:
    /* 0010  pop	ds */
    SET_DS(pop16());
L0011:
    /* 0011  pop	bp */
    BP = pop16();
L0012:
    /* 0012  pop	si */
    SI = pop16();
L0013:
    /* 0013  pop	di */
    DI = pop16();
L0014:
    /* 0014  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0015: /* _vsync_wait_crt */
    /* 0015  mov	dx,PORT_INPUT_STATUS1 */
    DX = 0x3DA;
L0018: /* in_display */
    /* 0018  in	al,dx */
    AL = asm_in8(DX);
L0019:
    /* 0019  test	al,STATUS_VRETRACE */
    logic8((uint8_t)(AL & 0x8));
L001B:
    /* 001B  jz	in_display */
    if (ZF) goto L0018;
L001D: /* in_retrace */
    /* 001D  in	al,dx */
    AL = asm_in8(DX);
L001E:
    /* 001E  test	al,STATUS_VRETRACE */
    logic8((uint8_t)(AL & 0x8));
L0020:
    /* 0020  jnz	in_retrace */
    if (!ZF) goto L001D;
L0022:
    /* 0022  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0023: /* _vsync_none_tandy */
    /* 0023  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0024: /* _vsync_none_mcga */
    /* 0024  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0025: /* _vsync_wait_mono */
    /* 0025  mov	dx,PORT_MONO_STATUS */
    DX = 0x3BA;
L0028: /* mono_wait1 */
    /* 0028  in	al,dx */
    AL = asm_in8(DX);
L0029:
    /* 0029  and	al,MONO_STATUS_VSYNC */
    AL = logic8((uint8_t)(AL & 0x80));
L002B:
    /* 002B  jnz	mono_wait1 */
    if (!ZF) goto L0028;
L002D: /* mono_wait2 */
    /* 002D  in	al,dx */
    AL = asm_in8(DX);
L002E:
    /* 002E  and	al,MONO_STATUS_VSYNC */
    AL = logic8((uint8_t)(AL & 0x80));
L0030:
    /* 0030  jz	mono_wait2 */
    if (ZF) goto L002D;
L0032:
    /* 0032  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
