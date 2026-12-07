/* speaker.c: replaces src/sound/SPEAKER.ASM (SPEAKER, 9434..97A4 of its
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

uint32_t asm_mod_SPEAKER(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x9434: goto L9434;
    case 0x9436: goto L9436;
    case 0x9438: goto L9438;
    case 0x9439: goto L9439;
    case 0x943C: goto L943C;
    case 0x943F: goto L943F;
    case 0x9440: goto L9440;
    case 0x9445: goto L9445;
    case 0x9447: goto L9447;
    case 0x9449: goto L9449;
    case 0x944B: goto L944B;
    case 0x944E: goto L944E;
    case 0x9450: goto L9450;
    case 0x9451: goto L9451;
    case 0x9453: goto L9453;
    case 0x9455: goto L9455;
    case 0x9458: goto L9458;
    case 0x945A: goto L945A;
    case 0x945B: goto L945B;
    case 0x945E: goto L945E;
    case 0x9460: goto L9460;
    case 0x9465: goto L9465;
    case 0x9467: goto L9467;
    case 0x946B: goto L946B;
    case 0x946E: goto L946E;
    case 0x9471: goto L9471;
    case 0x9474: goto L9474;
    case 0x9477: goto L9477;
    case 0x9479: goto L9479;
    case 0x947C: goto L947C;
    case 0x947F: goto L947F;
    case 0x9481: goto L9481;
    case 0x9484: goto L9484;
    case 0x9487: goto L9487;
    case 0x9488: goto L9488;
    case 0x9489: goto L9489;
    case 0x948B: goto L948B;
    case 0x948C: goto L948C;
    case 0x948D: goto L948D;
    case 0x948E: goto L948E;
    case 0x948F: goto L948F;
    case 0x9490: goto L9490;
    case 0x9491: goto L9491;
    case 0x9492: goto L9492;
    case 0x9495: goto L9495;
    case 0x9498: goto L9498;
    case 0x949B: goto L949B;
    case 0x949D: goto L949D;
    case 0x94A0: goto L94A0;
    case 0x94A4: goto L94A4;
    case 0x94A7: goto L94A7;
    case 0x94AB: goto L94AB;
    case 0x94AE: goto L94AE;
    case 0x94B2: goto L94B2;
    case 0x94B6: goto L94B6;
    case 0x94B9: goto L94B9;
    case 0x94BD: goto L94BD;
    case 0x94C0: goto L94C0;
    case 0x94C4: goto L94C4;
    case 0x94C7: goto L94C7;
    case 0x94CB: goto L94CB;
    case 0x94CF: goto L94CF;
    case 0x94D2: goto L94D2;
    case 0x94D6: goto L94D6;
    case 0x94DC: goto L94DC;
    case 0x94DF: goto L94DF;
    case 0x94E4: goto L94E4;
    case 0x94E7: goto L94E7;
    case 0x94EC: goto L94EC;
    case 0x94EF: goto L94EF;
    case 0x94F2: goto L94F2;
    case 0x94F5: goto L94F5;
    case 0x94F8: goto L94F8;
    case 0x94FA: goto L94FA;
    case 0x94FB: goto L94FB;
    case 0x94FC: goto L94FC;
    case 0x94FD: goto L94FD;
    case 0x94FE: goto L94FE;
    case 0x94FF: goto L94FF;
    case 0x9500: goto L9500;
    case 0x9501: goto L9501;
    case 0x9502: goto L9502;
    case 0x9503: goto L9503;
    case 0x9505: goto L9505;
    case 0x9506: goto L9506;
    case 0x9507: goto L9507;
    case 0x9508: goto L9508;
    case 0x9509: goto L9509;
    case 0x950A: goto L950A;
    case 0x950B: goto L950B;
    case 0x950C: goto L950C;
    case 0x950F: goto L950F;
    case 0x9512: goto L9512;
    case 0x9515: goto L9515;
    case 0x9517: goto L9517;
    case 0x951A: goto L951A;
    case 0x951E: goto L951E;
    case 0x9521: goto L9521;
    case 0x9525: goto L9525;
    case 0x9528: goto L9528;
    case 0x952B: goto L952B;
    case 0x952F: goto L952F;
    case 0x9532: goto L9532;
    case 0x9536: goto L9536;
    case 0x953A: goto L953A;
    case 0x953D: goto L953D;
    case 0x9541: goto L9541;
    case 0x9547: goto L9547;
    case 0x954A: goto L954A;
    case 0x954F: goto L954F;
    case 0x9552: goto L9552;
    case 0x9557: goto L9557;
    case 0x955A: goto L955A;
    case 0x955D: goto L955D;
    case 0x9560: goto L9560;
    case 0x9563: goto L9563;
    case 0x9565: goto L9565;
    case 0x9566: goto L9566;
    case 0x9567: goto L9567;
    case 0x9568: goto L9568;
    case 0x9569: goto L9569;
    case 0x956A: goto L956A;
    case 0x956B: goto L956B;
    case 0x956C: goto L956C;
    case 0x956D: goto L956D;
    case 0x956E: goto L956E;
    case 0x9570: goto L9570;
    case 0x9571: goto L9571;
    case 0x9572: goto L9572;
    case 0x9573: goto L9573;
    case 0x9574: goto L9574;
    case 0x9575: goto L9575;
    case 0x9576: goto L9576;
    case 0x9577: goto L9577;
    case 0x957A: goto L957A;
    case 0x957D: goto L957D;
    case 0x9580: goto L9580;
    case 0x9582: goto L9582;
    case 0x9588: goto L9588;
    case 0x958B: goto L958B;
    case 0x958F: goto L958F;
    case 0x9592: goto L9592;
    case 0x9597: goto L9597;
    case 0x959A: goto L959A;
    case 0x959F: goto L959F;
    case 0x95A2: goto L95A2;
    case 0x95A5: goto L95A5;
    case 0x95A8: goto L95A8;
    case 0x95AB: goto L95AB;
    case 0x95AD: goto L95AD;
    case 0x95AE: goto L95AE;
    case 0x95AF: goto L95AF;
    case 0x95B0: goto L95B0;
    case 0x95B1: goto L95B1;
    case 0x95B2: goto L95B2;
    case 0x95B3: goto L95B3;
    case 0x95B4: goto L95B4;
    case 0x95B5: goto L95B5;
    case 0x95B6: goto L95B6;
    case 0x95B7: goto L95B7;
    case 0x95B8: goto L95B8;
    case 0x95B9: goto L95B9;
    case 0x95BA: goto L95BA;
    case 0x95BB: goto L95BB;
    case 0x95BC: goto L95BC;
    case 0x95BD: goto L95BD;
    case 0x95BE: goto L95BE;
    case 0x95C1: goto L95C1;
    case 0x95C3: goto L95C3;
    case 0x95C8: goto L95C8;
    case 0x95CE: goto L95CE;
    case 0x95D0: goto L95D0;
    case 0x95D5: goto L95D5;
    case 0x95D8: goto L95D8;
    case 0x95DD: goto L95DD;
    case 0x95E2: goto L95E2;
    case 0x95E5: goto L95E5;
    case 0x95E9: goto L95E9;
    case 0x95EC: goto L95EC;
    case 0x95F1: goto L95F1;
    case 0x95F5: goto L95F5;
    case 0x95F7: goto L95F7;
    case 0x95FB: goto L95FB;
    case 0x95FD: goto L95FD;
    case 0x95FF: goto L95FF;
    case 0x9602: goto L9602;
    case 0x9606: goto L9606;
    case 0x9608: goto L9608;
    case 0x960B: goto L960B;
    case 0x960D: goto L960D;
    case 0x960F: goto L960F;
    case 0x9613: goto L9613;
    case 0x9615: goto L9615;
    case 0x9619: goto L9619;
    case 0x961B: goto L961B;
    case 0x961E: goto L961E;
    case 0x9621: goto L9621;
    case 0x9623: goto L9623;
    case 0x9625: goto L9625;
    case 0x9627: goto L9627;
    case 0x9628: goto L9628;
    case 0x9629: goto L9629;
    case 0x962A: goto L962A;
    case 0x962B: goto L962B;
    case 0x962C: goto L962C;
    case 0x962D: goto L962D;
    case 0x962E: goto L962E;
    case 0x962F: goto L962F;
    case 0x9630: goto L9630;
    case 0x9631: goto L9631;
    case 0x9632: goto L9632;
    case 0x9633: goto L9633;
    case 0x9634: goto L9634;
    case 0x9635: goto L9635;
    case 0x9636: goto L9636;
    case 0x9637: goto L9637;
    case 0x9638: goto L9638;
    case 0x9639: goto L9639;
    case 0x963A: goto L963A;
    case 0x963D: goto L963D;
    case 0x963F: goto L963F;
    case 0x9640: goto L9640;
    case 0x9641: goto L9641;
    case 0x9642: goto L9642;
    case 0x9647: goto L9647;
    case 0x9649: goto L9649;
    case 0x964D: goto L964D;
    case 0x9651: goto L9651;
    case 0x9655: goto L9655;
    case 0x965A: goto L965A;
    case 0x965E: goto L965E;
    case 0x9663: goto L9663;
    case 0x9668: goto L9668;
    case 0x966C: goto L966C;
    case 0x966F: goto L966F;
    case 0x9672: goto L9672;
    case 0x9677: goto L9677;
    case 0x9679: goto L9679;
    case 0x967E: goto L967E;
    case 0x9680: goto L9680;
    case 0x9683: goto L9683;
    case 0x9686: goto L9686;
    case 0x9689: goto L9689;
    case 0x968C: goto L968C;
    case 0x968F: goto L968F;
    case 0x9691: goto L9691;
    case 0x9695: goto L9695;
    case 0x9699: goto L9699;
    case 0x969D: goto L969D;
    case 0x96A2: goto L96A2;
    case 0x96A6: goto L96A6;
    case 0x96A8: goto L96A8;
    case 0x96AA: goto L96AA;
    case 0x96AD: goto L96AD;
    case 0x96B1: goto L96B1;
    case 0x96B3: goto L96B3;
    case 0x96B6: goto L96B6;
    case 0x96B8: goto L96B8;
    case 0x96BA: goto L96BA;
    case 0x96BB: goto L96BB;
    case 0x96BC: goto L96BC;
    case 0x96BD: goto L96BD;
    case 0x96BE: goto L96BE;
    case 0x96BF: goto L96BF;
    case 0x96C0: goto L96C0;
    case 0x96C1: goto L96C1;
    case 0x96C2: goto L96C2;
    case 0x96C3: goto L96C3;
    case 0x96C4: goto L96C4;
    case 0x96C5: goto L96C5;
    case 0x96C6: goto L96C6;
    case 0x96C7: goto L96C7;
    case 0x96C8: goto L96C8;
    case 0x96C9: goto L96C9;
    case 0x96CA: goto L96CA;
    case 0x96CB: goto L96CB;
    case 0x96CC: goto L96CC;
    case 0x96CD: goto L96CD;
    case 0x96D0: goto L96D0;
    case 0x96D2: goto L96D2;
    case 0x96D5: goto L96D5;
    case 0x96DA: goto L96DA;
    case 0x96E0: goto L96E0;
    case 0x96E2: goto L96E2;
    case 0x96E7: goto L96E7;
    case 0x96EA: goto L96EA;
    case 0x96EF: goto L96EF;
    case 0x96F4: goto L96F4;
    case 0x96F8: goto L96F8;
    case 0x96FB: goto L96FB;
    case 0x9700: goto L9700;
    case 0x9704: goto L9704;
    case 0x9706: goto L9706;
    case 0x970A: goto L970A;
    case 0x970C: goto L970C;
    case 0x970E: goto L970E;
    case 0x9711: goto L9711;
    case 0x9715: goto L9715;
    case 0x9717: goto L9717;
    case 0x971A: goto L971A;
    case 0x971C: goto L971C;
    case 0x971E: goto L971E;
    case 0x9723: goto L9723;
    case 0x9725: goto L9725;
    case 0x972A: goto L972A;
    case 0x972C: goto L972C;
    case 0x972F: goto L972F;
    case 0x9732: goto L9732;
    case 0x9735: goto L9735;
    case 0x9738: goto L9738;
    case 0x973B: goto L973B;
    case 0x973D: goto L973D;
    case 0x9741: goto L9741;
    case 0x9745: goto L9745;
    case 0x9749: goto L9749;
    case 0x974E: goto L974E;
    case 0x9752: goto L9752;
    case 0x9757: goto L9757;
    case 0x975C: goto L975C;
    case 0x9760: goto L9760;
    case 0x9763: goto L9763;
    case 0x9766: goto L9766;
    case 0x976A: goto L976A;
    case 0x976C: goto L976C;
    case 0x9770: goto L9770;
    case 0x9772: goto L9772;
    case 0x9775: goto L9775;
    case 0x9778: goto L9778;
    case 0x977A: goto L977A;
    case 0x977C: goto L977C;
    case 0x977E: goto L977E;
    case 0x977F: goto L977F;
    case 0x9780: goto L9780;
    case 0x9781: goto L9781;
    case 0x9782: goto L9782;
    case 0x9783: goto L9783;
    case 0x9784: goto L9784;
    case 0x9785: goto L9785;
    case 0x9786: goto L9786;
    case 0x9787: goto L9787;
    default: asm_bad_entry("SPEAKER.ASM", entry);
    }
L9434: /* _snd_io_delay */
    /* 9434  jmp	short $+2 */
    goto L9436;
L9436:
    /* 9436  jmp	short $+2 */
    goto L9438;
L9438:
    /* 9438  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9439: /* _snd_off_test */
    /* 9439  mov	ax,_snd_disabled */
    AX = rw(pDS, 0x683E);
L943C:
    /* 943C  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L943F:
    /* 943F  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9440: /* _snd_spk_on */
    /* 9440  cmp	_snd_disabled,0 */
    sub16(rw(pDS, 0x683E), 0x0, 0);
L9445:
    /* 9445  jne	short _snd_spk_off */
    if (!ZF) goto L9451;
L9447:
    /* 9447  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L9449:
    /* 9449  or	al,SPK_GATE_BITS */
    AL = (uint8_t)(AL | 0x3);
L944B:
    /* 944B  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x944E)) != 0) return c;
L944E:
    /* 944E  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L9450:
    /* 9450  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9451: /* _snd_spk_off */
    /* 9451  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L9453:
    /* 9453  and	al,SPK_GATE_OFF_MASK */
    AL = (uint8_t)(AL & 0xFC);
L9455:
    /* 9455  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x9458)) != 0) return c;
L9458:
    /* 9458  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L945A:
    /* 945A  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L945B: /* _snd_priority_claim */
    /* 945B  cmp	ax,SND_PRIO_IDLE */
    sub16(AX, 0xFF, 0);
L945E:
    /* 945E  je	short @@take */
    if (ZF) goto L9467;
L9460:
    /* 9460  cmp	cs:priority,ax */
    sub16(rw(CODE_TEXT, 0x946C), AX, 0);
L9465:
    /* 9465  jb	short @@done */
    if (CF) goto L946B;
L9467: /* @@take */
    /* 9467  mov	cs:priority,ax */
    ww(CODE_TEXT, 0x946C, AX);
L946B: /* @@done */
    /* 946B  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L946E: /* _snd_silence */
    /* 946E  mov	ax,_snd_disabled */
    AX = rw(pDS, 0x683E);
L9471:
    /* 9471  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L9474:
    /* 9474  mov	ax,SND_PRIO_IDLE */
    AX = 0xFF;
L9477:
    /* 9477  je	short @@off */
    if (ZF) goto L9481;
L9479:
    /* 9479  mov	ax,0 */
    AX = 0x0;
L947C:
    /* 947C  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x947F)) != 0) return c;
L947F:
    /* 947F  jmp	short @@done */
    goto L9487;
L9481: /* @@off */
    /* 9481  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x9484)) != 0) return c;
L9484:
    /* 9484  call	_snd_spk_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9451), 0x9487)) != 0) return c;
L9487: /* @@done */
    /* 9487  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _snd_tone_sweep */
L9488: /* _snd_tone_sweep */
    /* 9488  push	bp */
    push16(BP);
L9489:
    /* 9489  mov	bp,sp */
    BP = SP;
L948B:
    /* 948B  push	di */
    push16(DI);
L948C:
    /* 948C  push	si */
    push16(SI);
L948D:
    /* 948D  push	bp */
    push16(BP);
L948E:
    /* 948E  push	ds */
    push16(asm_ds);
L948F:
    /* 948F  push	es */
    push16(asm_es);
L9490:
    /* 9490  pushf */
    push16(asm_flags());
L9491:
    /* 9491  cli */
    ;
L9492:
    /* 9492  mov	ax,[bp+a_priority] */
    AX = rw(pSS, BP + 0x4);
L9495:
    /* 9495  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x9498)) != 0) return c;
L9498:
    /* 9498  mov	ax,-1 */
    AX = 0xFFFF;
L949B:
    /* 949B  jb	short @@done */
    if (CF) goto L94FA;
L949D:
    /* 949D  mov	ax,[bp+a_count] */
    AX = rw(pSS, BP + 0x6);
L94A0:
    /* 94A0  mov	cs:count,ax */
    ww(CODE_TEXT, 0x9788, AX);
L94A4:
    /* 94A4  mov	ax,[bp+a_freq] */
    AX = rw(pSS, BP + 0x8);
L94A7:
    /* 94A7  mov	cs:freq,ax */
    ww(CODE_TEXT, 0x978A, AX);
L94AB:
    /* 94AB  mov	ax,[bp+a_steps] */
    AX = rw(pSS, BP + 0xA);
L94AE:
    /* 94AE  mov	cs:steps,ax */
    ww(CODE_TEXT, 0x9796, AX);
L94B2:
    /* 94B2  mov	cs:steps0,ax */
    ww(CODE_TEXT, 0x978C, AX);
L94B6:
    /* 94B6  mov	ax,[bp+a_fstep] */
    AX = rw(pSS, BP + 0xC);
L94B9:
    /* 94B9  mov	cs:fstep,ax */
    ww(CODE_TEXT, 0x978E, AX);
L94BD:
    /* 94BD  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0xE);
L94C0:
    /* 94C0  mov	cs:rate,ax */
    ww(CODE_TEXT, 0x9790, AX);
L94C4:
    /* 94C4  mov	ax,[bp+a_period] */
    AX = rw(pSS, BP + 0x10);
L94C7:
    /* 94C7  mov	cs:period0,ax */
    ww(CODE_TEXT, 0x9792, AX);
L94CB:
    /* 94CB  mov	cs:period,ax */
    ww(CODE_TEXT, 0x9798, AX);
L94CF:
    /* 94CF  mov	ax,[bp+a_rstep] */
    AX = rw(pSS, BP + 0x12);
L94D2:
    /* 94D2  mov	cs:rstep,ax */
    ww(CODE_TEXT, 0x9794, AX);
L94D6:
    /* 94D6  mov	byte ptr cs:tick,0Fh */
    wb(CODE_TEXT, 0x979A, 0xF);
L94DC:
    /* 94DC  mov	cx,offset sweep_isr */
    CX = 0x9631;
L94DF:
    /* 94DF  mov	cs:isr_off,cx */
    ww(CODE_TEXT, 0x97A1, CX);
L94E4:
    /* 94E4  mov	dx,seg _snd_tone_sweep */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L94E7:
    /* 94E7  mov	cs:isr_seg,dx */
    ww(CODE_TEXT, 0x979F, DX);
L94EC:
    /* 94EC  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0xE);
L94EF:
    /* 94EF  mov	bx,TICK_CHAN_SFX */
    BX = 0x2;
L94F2:
    /* 94F2  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x94F5)) != 0) return c;
L94F5:
    /* 94F5  call	_snd_spk_on */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9440), 0x94F8)) != 0) return c;
L94F8:
    /* 94F8  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L94FA: /* @@done */
    /* 94FA  popf */
    asm_set_flags(pop16());
L94FB:
    /* 94FB  pop	es */
    SET_ES(pop16());
L94FC:
    /* 94FC  pop	ds */
    SET_DS(pop16());
L94FD:
    /* 94FD  pop	bp */
    BP = pop16();
L94FE:
    /* 94FE  pop	si */
    SI = pop16();
L94FF:
    /* 94FF  pop	di */
    DI = pop16();
L9500:
    /* 9500  pop	bp */
    BP = pop16();
L9501:
    /* 9501  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _snd_noise_sweep */
L9502: /* _snd_noise_sweep */
    /* 9502  push	bp */
    push16(BP);
L9503:
    /* 9503  mov	bp,sp */
    BP = SP;
L9505:
    /* 9505  push	di */
    push16(DI);
L9506:
    /* 9506  push	si */
    push16(SI);
L9507:
    /* 9507  push	bp */
    push16(BP);
L9508:
    /* 9508  push	ds */
    push16(asm_ds);
L9509:
    /* 9509  push	es */
    push16(asm_es);
L950A:
    /* 950A  pushf */
    push16(asm_flags());
L950B:
    /* 950B  cli */
    ;
L950C:
    /* 950C  mov	ax,[bp+a_priority] */
    AX = rw(pSS, BP + 0x4);
L950F:
    /* 950F  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x9512)) != 0) return c;
L9512:
    /* 9512  mov	ax,-1 */
    AX = 0xFFFF;
L9515:
    /* 9515  jb	short @@done */
    if (CF) goto L9565;
L9517:
    /* 9517  mov	ax,[bp+a_count] */
    AX = rw(pSS, BP + 0x6);
L951A:
    /* 951A  mov	cs:count,ax */
    ww(CODE_TEXT, 0x9788, AX);
L951E:
    /* 951E  mov	ax,[bp+a_freq] */
    AX = rw(pSS, BP + 0x8);
L9521:
    /* 9521  mov	cs:freq,ax */
    ww(CODE_TEXT, 0x978A, AX);
L9525:
    /* 9525  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0xA);
L9528:
    /* 9528  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0xA);
L952B:
    /* 952B  mov	cs:rate,ax */
    ww(CODE_TEXT, 0x9790, AX);
L952F:
    /* 952F  mov	ax,[bp+a_period] */
    AX = rw(pSS, BP + 0xC);
L9532:
    /* 9532  mov	cs:period0,ax */
    ww(CODE_TEXT, 0x9792, AX);
L9536:
    /* 9536  mov	cs:period,ax */
    ww(CODE_TEXT, 0x9798, AX);
L953A:
    /* 953A  mov	ax,[bp+a_rstep] */
    AX = rw(pSS, BP + 0xE);
L953D:
    /* 953D  mov	cs:rstep,ax */
    ww(CODE_TEXT, 0x9794, AX);
L9541:
    /* 9541  mov	byte ptr cs:tick,0Fh */
    wb(CODE_TEXT, 0x979A, 0xF);
L9547:
    /* 9547  mov	cx,offset nsweep_isr */
    CX = 0x96C4;
L954A:
    /* 954A  mov	cs:isr_off,cx */
    ww(CODE_TEXT, 0x97A1, CX);
L954F:
    /* 954F  mov	dx,seg _snd_noise_sweep */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L9552:
    /* 9552  mov	cs:isr_seg,dx */
    ww(CODE_TEXT, 0x979F, DX);
L9557:
    /* 9557  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0xA);
L955A:
    /* 955A  mov	bx,TICK_CHAN_SFX */
    BX = 0x2;
L955D:
    /* 955D  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x9560)) != 0) return c;
L9560:
    /* 9560  call	_snd_spk_on */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9440), 0x9563)) != 0) return c;
L9563:
    /* 9563  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L9565: /* @@done */
    /* 9565  popf */
    asm_set_flags(pop16());
L9566:
    /* 9566  pop	es */
    SET_ES(pop16());
L9567:
    /* 9567  pop	ds */
    SET_DS(pop16());
L9568:
    /* 9568  pop	bp */
    BP = pop16();
L9569:
    /* 9569  pop	si */
    SI = pop16();
L956A:
    /* 956A  pop	di */
    DI = pop16();
L956B:
    /* 956B  pop	bp */
    BP = pop16();
L956C:
    /* 956C  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _snd_noise */
L956D: /* _snd_noise */
    /* 956D  push	bp */
    push16(BP);
L956E:
    /* 956E  mov	bp,sp */
    BP = SP;
L9570:
    /* 9570  push	di */
    push16(DI);
L9571:
    /* 9571  push	si */
    push16(SI);
L9572:
    /* 9572  push	bp */
    push16(BP);
L9573:
    /* 9573  push	ds */
    push16(asm_ds);
L9574:
    /* 9574  push	es */
    push16(asm_es);
L9575:
    /* 9575  pushf */
    push16(asm_flags());
L9576:
    /* 9576  cli */
    ;
L9577:
    /* 9577  mov	ax,[bp+a_priority] */
    AX = rw(pSS, BP + 0x4);
L957A:
    /* 957A  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x957D)) != 0) return c;
L957D:
    /* 957D  mov	ax,-1 */
    AX = 0xFFFF;
L9580:
    /* 9580  jb	short @@done */
    if (CF) goto L95AD;
L9582:
    /* 9582  mov	byte ptr cs:tick,0Fh */
    wb(CODE_TEXT, 0x979A, 0xF);
L9588:
    /* 9588  mov	ax,[bp+a_freq] */
    AX = rw(pSS, BP + 0x6);
L958B:
    /* 958B  mov	cs:freq,ax */
    ww(CODE_TEXT, 0x978A, AX);
L958F:
    /* 958F  mov	cx,offset noise_isr */
    CX = 0x95B5;
L9592:
    /* 9592  mov	cs:isr_off,cx */
    ww(CODE_TEXT, 0x97A1, CX);
L9597:
    /* 9597  mov	dx,seg _snd_noise */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L959A:
    /* 959A  mov	cs:isr_seg,dx */
    ww(CODE_TEXT, 0x979F, DX);
L959F:
    /* 959F  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0x8);
L95A2:
    /* 95A2  mov	bx,TICK_CHAN_SFX */
    BX = 0x2;
L95A5:
    /* 95A5  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x95A8)) != 0) return c;
L95A8:
    /* 95A8  call	_snd_spk_on */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9440), 0x95AB)) != 0) return c;
L95AB:
    /* 95AB  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L95AD: /* @@done */
    /* 95AD  popf */
    asm_set_flags(pop16());
L95AE:
    /* 95AE  pop	es */
    SET_ES(pop16());
L95AF:
    /* 95AF  pop	ds */
    SET_DS(pop16());
L95B0:
    /* 95B0  pop	bp */
    BP = pop16();
L95B1:
    /* 95B1  pop	si */
    SI = pop16();
L95B2:
    /* 95B2  pop	di */
    DI = pop16();
L95B3:
    /* 95B3  pop	bp */
    BP = pop16();
L95B4:
    /* 95B4  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* Noise tick: every 16 ticks stir the random seed and reload the PIT divisor;
       every tick toggle the speaker data bit from the seed's top bit. */
L95B5: /* noise_isr */
    /* 95B5  push	ax */
    push16(AX);
L95B6:
    /* 95B6  push	bx */
    push16(BX);
L95B7:
    /* 95B7  push	cx */
    push16(CX);
L95B8:
    /* 95B8  push	dx */
    push16(DX);
L95B9:
    /* 95B9  push	bp */
    push16(BP);
L95BA:
    /* 95BA  push	di */
    push16(DI);
L95BB:
    /* 95BB  push	si */
    push16(SI);
L95BC:
    /* 95BC  push	ds */
    push16(asm_ds);
L95BD:
    /* 95BD  push	es */
    push16(asm_es);
L95BE:
    /* 95BE  call	_snd_off_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9439), 0x95C1)) != 0) return c;
L95C1:
    /* 95C1  jne	short @@exit */
    if (!ZF) goto L9627;
L95C3:
    /* 95C3  inc	byte ptr cs:tick */
    wb(CODE_TEXT, 0x979A, (uint8_t)(rb(CODE_TEXT, 0x979A) + 1));
L95C8:
    /* 95C8  test	byte ptr cs:tick,10h */
    logic8((uint8_t)(rb(CODE_TEXT, 0x979A) & 0x10));
L95CE:
    /* 95CE  je	short @@toggle */
    if (ZF) goto L960F;
L95D0:
    /* 95D0  xor	ax,word ptr cs:seed */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979B));
L95D5:
    /* 95D5  add	ax,2345h */
    AX = (uint16_t)(AX + 0x2345);
L95D8:
    /* 95D8  xor	ax,word ptr cs:seed+1 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979C));
L95DD:
    /* 95DD  xor	ax,word ptr cs:seed+2 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979D));
L95E2:
    /* 95E2  and	ax,0DB6Dh */
    AX = (uint16_t)(AX & 0xDB6D);
L95E5:
    /* 95E5  mov	word ptr cs:seed,ax */
    ww(CODE_TEXT, 0x979B, AX);
L95E9:
    /* 95E9  add	ax,4567h */
    AX = (uint16_t)(AX + 0x4567);
L95EC:
    /* 95EC  xor	ax,word ptr cs:seed+1 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979C));
L95F1:
    /* 95F1  mov	word ptr cs:seed+2,ax */
    ww(CODE_TEXT, 0x979D, AX);
L95F5:
    /* 95F5  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L95F7:
    /* 95F7  mov	cs:tick,al */
    wb(CODE_TEXT, 0x979A, AL);
L95FB:
    /* 95FB  mov	al,PIT_CMD_CH2_RATE */
    AL = 0xB4;
L95FD:
    /* 95FD  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L95FF:
    /* 95FF  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x9602)) != 0) return c;
L9602:
    /* 9602  mov	ax,cs:freq */
    AX = rw(CODE_TEXT, 0x978A);
L9606:
    /* 9606  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L9608:
    /* 9608  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x960B)) != 0) return c;
L960B:
    /* 960B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L960D:
    /* 960D  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L960F: /* @@toggle */
    /* 960F  mov	ax,word ptr cs:seed */
    AX = rw(CODE_TEXT, 0x979B);
L9613:
    /* 9613  rol	ax,1 */
    AX = rol16(AX, 1);
L9615:
    /* 9615  mov	word ptr cs:seed,ax */
    ww(CODE_TEXT, 0x979B, AX);
L9619:
    /* 9619  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L961B:
    /* 961B  and	ah,2 */
    AH = (uint8_t)(AH & 0x2);
L961E:
    /* 961E  or	ah,1 */
    AH = (uint8_t)(AH | 0x1);
L9621:
    /* 9621  and	al,0FFh-SPK_DATA_BIT */
    AL = (uint8_t)(AL & 0xFD);
L9623:
    /* 9623  or	al,ah */
    AL = logic8((uint8_t)(AL | AH));
L9625:
    /* 9625  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L9627: /* @@exit */
    /* 9627  pop	es */
    SET_ES(pop16());
L9628:
    /* 9628  pop	ds */
    SET_DS(pop16());
L9629:
    /* 9629  pop	si */
    SI = pop16();
L962A:
    /* 962A  pop	di */
    DI = pop16();
L962B:
    /* 962B  pop	bp */
    BP = pop16();
L962C:
    /* 962C  pop	dx */
    DX = pop16();
L962D:
    /* 962D  pop	cx */
    CX = pop16();
L962E:
    /* 962E  pop	bx */
    BX = pop16();
L962F:
    /* 962F  pop	ax */
    AX = pop16();
L9630:
    /* 9630  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* Tone sweep tick: step the tick rate every period ticks, and the frequency
       every steps ticks until count runs out. */
L9631: /* sweep_isr */
    /* 9631  push	ax */
    push16(AX);
L9632:
    /* 9632  push	bx */
    push16(BX);
L9633:
    /* 9633  push	cx */
    push16(CX);
L9634:
    /* 9634  push	dx */
    push16(DX);
L9635:
    /* 9635  push	bp */
    push16(BP);
L9636:
    /* 9636  push	di */
    push16(DI);
L9637:
    /* 9637  push	si */
    push16(SI);
L9638:
    /* 9638  push	ds */
    push16(asm_ds);
L9639:
    /* 9639  push	es */
    push16(asm_es);
L963A:
    /* 963A  call	_snd_off_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9439), 0x963D)) != 0) return c;
L963D:
    /* 963D  jne	@@exit */
    if (!ZF) goto L96BA;
L963F:
    /* 963F  nop */
    ;
L9640:
    /* 9640  nop */
    ;
L9641:
    /* 9641  nop */
    ;
L9642:
    /* 9642  dec	cs:period */
    ww(CODE_TEXT, 0x9798, dec16(rw(CODE_TEXT, 0x9798)));
L9647:
    /* 9647  jne	short @@freq */
    if (!ZF) goto L9672;
L9649:
    /* 9649  mov	ax,cs:period0 */
    AX = rw(CODE_TEXT, 0x9792);
L964D:
    /* 964D  mov	cs:period,ax */
    ww(CODE_TEXT, 0x9798, AX);
L9651:
    /* 9651  mov	ax,cs:rate */
    AX = rw(CODE_TEXT, 0x9790);
L9655:
    /* 9655  add	ax,cs:rstep */
    AX = (uint16_t)(AX + rw(CODE_TEXT, 0x9794));
L965A:
    /* 965A  mov	cs:rate,ax */
    ww(CODE_TEXT, 0x9790, AX);
L965E:
    /* 965E  mov	cx,cs:isr_off */
    CX = rw(CODE_TEXT, 0x97A1);
L9663:
    /* 9663  mov	dx,cs:isr_seg */
    DX = rw(CODE_TEXT, 0x979F);
L9668:
    /* 9668  mov	ax,cs:rate */
    AX = rw(CODE_TEXT, 0x9790);
L966C:
    /* 966C  mov	bx,TICK_CHAN_SFX */
    BX = 0x2;
L966F:
    /* 966F  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x9672)) != 0) return c;
L9672: /* @@freq */
    /* 9672  dec	cs:steps */
    ww(CODE_TEXT, 0x9796, dec16(rw(CODE_TEXT, 0x9796)));
L9677:
    /* 9677  jne	short @@exit */
    if (!ZF) goto L96BA;
L9679:
    /* 9679  dec	cs:count */
    ww(CODE_TEXT, 0x9788, dec16(rw(CODE_TEXT, 0x9788)));
L967E:
    /* 967E  jne	short @@next */
    if (!ZF) goto L9691;
L9680:
    /* 9680  mov	ax,SND_PRIO_IDLE */
    AX = 0xFF;
L9683:
    /* 9683  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x9686)) != 0) return c;
L9686:
    /* 9686  mov	ax,TICK_CHAN_SFX */
    AX = 0x2;
L9689:
    /* 9689  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x968C)) != 0) return c;
L968C:
    /* 968C  call	_snd_spk_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9451), 0x968F)) != 0) return c;
L968F:
    /* 968F  jmp	short @@exit */
    goto L96BA;
L9691: /* @@next */
    /* 9691  mov	ax,cs:steps0 */
    AX = rw(CODE_TEXT, 0x978C);
L9695:
    /* 9695  mov	cs:steps,ax */
    ww(CODE_TEXT, 0x9796, AX);
L9699:
    /* 9699  mov	ax,cs:freq */
    AX = rw(CODE_TEXT, 0x978A);
L969D:
    /* 969D  add	ax,cs:fstep */
    AX = (uint16_t)(AX + rw(CODE_TEXT, 0x978E));
L96A2:
    /* 96A2  mov	cs:freq,ax */
    ww(CODE_TEXT, 0x978A, AX);
L96A6:
    /* 96A6  mov	al,PIT_CMD_CH2_SQUARE */
    AL = 0xB6;
L96A8:
    /* 96A8  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L96AA:
    /* 96AA  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x96AD)) != 0) return c;
L96AD:
    /* 96AD  mov	ax,cs:freq */
    AX = rw(CODE_TEXT, 0x978A);
L96B1:
    /* 96B1  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L96B3:
    /* 96B3  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x96B6)) != 0) return c;
L96B6:
    /* 96B6  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L96B8:
    /* 96B8  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L96BA: /* @@exit */
    /* 96BA  pop	es */
    SET_ES(pop16());
L96BB:
    /* 96BB  pop	ds */
    SET_DS(pop16());
L96BC:
    /* 96BC  pop	si */
    SI = pop16();
L96BD:
    /* 96BD  pop	di */
    DI = pop16();
L96BE:
    /* 96BE  pop	bp */
    BP = pop16();
L96BF:
    /* 96BF  pop	dx */
    DX = pop16();
L96C0:
    /* 96C0  pop	cx */
    CX = pop16();
L96C1:
    /* 96C1  pop	bx */
    BX = pop16();
L96C2:
    /* 96C2  pop	ax */
    AX = pop16();
L96C3:
    /* 96C3  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* Noise sweep tick: noise as above, with the tick rate stepped every period
       ticks until count runs out. */
L96C4: /* nsweep_isr */
    /* 96C4  push	ax */
    push16(AX);
L96C5:
    /* 96C5  push	bx */
    push16(BX);
L96C6:
    /* 96C6  push	cx */
    push16(CX);
L96C7:
    /* 96C7  push	dx */
    push16(DX);
L96C8:
    /* 96C8  push	bp */
    push16(BP);
L96C9:
    /* 96C9  push	di */
    push16(DI);
L96CA:
    /* 96CA  push	si */
    push16(SI);
L96CB:
    /* 96CB  push	ds */
    push16(asm_ds);
L96CC:
    /* 96CC  push	es */
    push16(asm_es);
L96CD:
    /* 96CD  call	_snd_off_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9439), 0x96D0)) != 0) return c;
L96D0:
    /* 96D0  je $+5 */
    if (ZF) goto L96D5;
L96D2:
    /* 96D2  jmp	@@exit */
    goto L977E;
L96D5:
    /* 96D5  inc	byte ptr cs:tick */
    wb(CODE_TEXT, 0x979A, (uint8_t)(rb(CODE_TEXT, 0x979A) + 1));
L96DA:
    /* 96DA  test	byte ptr cs:tick,10h */
    logic8((uint8_t)(rb(CODE_TEXT, 0x979A) & 0x10));
L96E0:
    /* 96E0  je	short @@rate */
    if (ZF) goto L971E;
L96E2:
    /* 96E2  xor	ax,word ptr cs:seed */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979B));
L96E7:
    /* 96E7  add	ax,2345h */
    AX = (uint16_t)(AX + 0x2345);
L96EA:
    /* 96EA  xor	ax,word ptr cs:seed+1 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979C));
L96EF:
    /* 96EF  xor	ax,word ptr cs:seed+2 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979D));
L96F4:
    /* 96F4  mov	word ptr cs:seed,ax */
    ww(CODE_TEXT, 0x979B, AX);
L96F8:
    /* 96F8  add	ax,4567h */
    AX = (uint16_t)(AX + 0x4567);
L96FB:
    /* 96FB  xor	ax,word ptr cs:seed+1 */
    AX = (uint16_t)(AX ^ rw(CODE_TEXT, 0x979C));
L9700:
    /* 9700  mov	word ptr cs:seed+2,ax */
    ww(CODE_TEXT, 0x979D, AX);
L9704:
    /* 9704  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L9706:
    /* 9706  mov	cs:tick,al */
    wb(CODE_TEXT, 0x979A, AL);
L970A:
    /* 970A  mov	al,PIT_CMD_CH2_RATE */
    AL = 0xB4;
L970C:
    /* 970C  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L970E:
    /* 970E  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x9711)) != 0) return c;
L9711:
    /* 9711  mov	ax,cs:freq */
    AX = rw(CODE_TEXT, 0x978A);
L9715:
    /* 9715  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L9717:
    /* 9717  call	_snd_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9434), 0x971A)) != 0) return c;
L971A:
    /* 971A  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L971C:
    /* 971C  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L971E: /* @@rate */
    /* 971E  dec	cs:period */
    ww(CODE_TEXT, 0x9798, dec16(rw(CODE_TEXT, 0x9798)));
L9723:
    /* 9723  jne	short @@toggle */
    if (!ZF) goto L9766;
L9725:
    /* 9725  dec	cs:count */
    ww(CODE_TEXT, 0x9788, dec16(rw(CODE_TEXT, 0x9788)));
L972A:
    /* 972A  jne	short @@next */
    if (!ZF) goto L973D;
L972C:
    /* 972C  mov	ax,SND_PRIO_IDLE */
    AX = 0xFF;
L972F:
    /* 972F  call	_snd_priority_claim */
    if ((c = asm_call(ASM_JMP(0x0000, 0x945B), 0x9732)) != 0) return c;
L9732:
    /* 9732  mov	ax,TICK_CHAN_SFX */
    AX = 0x2;
L9735:
    /* 9735  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x9738)) != 0) return c;
L9738:
    /* 9738  call	_snd_spk_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9451), 0x973B)) != 0) return c;
L973B:
    /* 973B  jmp	short @@exit */
    goto L977E;
L973D: /* @@next */
    /* 973D  mov	ax,cs:period0 */
    AX = rw(CODE_TEXT, 0x9792);
L9741:
    /* 9741  mov	cs:period,ax */
    ww(CODE_TEXT, 0x9798, AX);
L9745:
    /* 9745  mov	ax,cs:rate */
    AX = rw(CODE_TEXT, 0x9790);
L9749:
    /* 9749  add	ax,cs:rstep */
    AX = (uint16_t)(AX + rw(CODE_TEXT, 0x9794));
L974E:
    /* 974E  mov	cs:rate,ax */
    ww(CODE_TEXT, 0x9790, AX);
L9752:
    /* 9752  mov	cx,cs:isr_off */
    CX = rw(CODE_TEXT, 0x97A1);
L9757:
    /* 9757  mov	dx,cs:isr_seg */
    DX = rw(CODE_TEXT, 0x979F);
L975C:
    /* 975C  mov	ax,cs:rate */
    AX = rw(CODE_TEXT, 0x9790);
L9760:
    /* 9760  mov	bx,TICK_CHAN_SFX */
    BX = 0x2;
L9763:
    /* 9763  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x9766)) != 0) return c;
L9766: /* @@toggle */
    /* 9766  mov	ax,word ptr cs:seed */
    AX = rw(CODE_TEXT, 0x979B);
L976A:
    /* 976A  rol	ax,1 */
    AX = rol16(AX, 1);
L976C:
    /* 976C  mov	word ptr cs:seed,ax */
    ww(CODE_TEXT, 0x979B, AX);
L9770:
    /* 9770  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L9772:
    /* 9772  and	ah,2 */
    AH = (uint8_t)(AH & 0x2);
L9775:
    /* 9775  or	ah,1 */
    AH = (uint8_t)(AH | 0x1);
L9778:
    /* 9778  and	al,0FFh-SPK_DATA_BIT */
    AL = (uint8_t)(AL & 0xFD);
L977A:
    /* 977A  or	al,ah */
    AL = logic8((uint8_t)(AL | AH));
L977C:
    /* 977C  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L977E: /* @@exit */
    /* 977E  pop	es */
    SET_ES(pop16());
L977F:
    /* 977F  pop	ds */
    SET_DS(pop16());
L9780:
    /* 9780  pop	si */
    SI = pop16();
L9781:
    /* 9781  pop	di */
    DI = pop16();
L9782:
    /* 9782  pop	bp */
    BP = pop16();
L9783:
    /* 9783  pop	dx */
    DX = pop16();
L9784:
    /* 9784  pop	cx */
    CX = pop16();
L9785:
    /* 9785  pop	bx */
    BX = pop16();
L9786:
    /* 9786  pop	ax */
    AX = pop16();
L9787:
    /* 9787  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
