/* joykey.c: replaces src/input/JOYKEY.ASM (JOYKEY, 7532..7B49 of its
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

uint32_t asm_mod_JOYKEY(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x7532: goto L7532;
    case 0x7533: goto L7533;
    case 0x7534: goto L7534;
    case 0x7535: goto L7535;
    case 0x7536: goto L7536;
    case 0x7537: goto L7537;
    case 0x7538: goto L7538;
    case 0x7539: goto L7539;
    case 0x753A: goto L753A;
    case 0x753B: goto L753B;
    case 0x753E: goto L753E;
    case 0x7540: goto L7540;
    case 0x7542: goto L7542;
    case 0x7543: goto L7543;
    case 0x7546: goto L7546;
    case 0x7549: goto L7549;
    case 0x754B: goto L754B;
    case 0x754D: goto L754D;
    case 0x7550: goto L7550;
    case 0x7553: goto L7553;
    case 0x7556: goto L7556;
    case 0x7559: goto L7559;
    case 0x755A: goto L755A;
    case 0x755B: goto L755B;
    case 0x755C: goto L755C;
    case 0x755D: goto L755D;
    case 0x755E: goto L755E;
    case 0x755F: goto L755F;
    case 0x7560: goto L7560;
    case 0x7561: goto L7561;
    case 0x7562: goto L7562;
    case 0x7563: goto L7563;
    case 0x7564: goto L7564;
    case 0x7566: goto L7566;
    case 0x7567: goto L7567;
    case 0x7568: goto L7568;
    case 0x7569: goto L7569;
    case 0x756A: goto L756A;
    case 0x756D: goto L756D;
    case 0x756F: goto L756F;
    case 0x7572: goto L7572;
    case 0x7575: goto L7575;
    case 0x7576: goto L7576;
    case 0x7577: goto L7577;
    case 0x7578: goto L7578;
    case 0x7579: goto L7579;
    case 0x757A: goto L757A;
    case 0x757B: goto L757B;
    case 0x757C: goto L757C;
    case 0x757F: goto L757F;
    case 0x7581: goto L7581;
    case 0x7583: goto L7583;
    case 0x7585: goto L7585;
    case 0x7588: goto L7588;
    case 0x758B: goto L758B;
    case 0x758D: goto L758D;
    case 0x758F: goto L758F;
    case 0x7592: goto L7592;
    case 0x7594: goto L7594;
    case 0x7597: goto L7597;
    case 0x7599: goto L7599;
    case 0x759B: goto L759B;
    case 0x759D: goto L759D;
    case 0x75A0: goto L75A0;
    case 0x75A1: goto L75A1;
    case 0x75A2: goto L75A2;
    case 0x75A3: goto L75A3;
    case 0x75A5: goto L75A5;
    case 0x75A8: goto L75A8;
    case 0x75A9: goto L75A9;
    case 0x75AA: goto L75AA;
    case 0x75AB: goto L75AB;
    case 0x75AC: goto L75AC;
    case 0x75AD: goto L75AD;
    case 0x75B0: goto L75B0;
    case 0x75B2: goto L75B2;
    case 0x75B4: goto L75B4;
    case 0x75B7: goto L75B7;
    case 0x75B9: goto L75B9;
    case 0x75BC: goto L75BC;
    case 0x75BE: goto L75BE;
    case 0x75BF: goto L75BF;
    case 0x75C1: goto L75C1;
    case 0x75C3: goto L75C3;
    case 0x75C6: goto L75C6;
    case 0x75C8: goto L75C8;
    case 0x75CA: goto L75CA;
    case 0x75CC: goto L75CC;
    case 0x75CE: goto L75CE;
    case 0x75D0: goto L75D0;
    case 0x75D3: goto L75D3;
    case 0x75D5: goto L75D5;
    case 0x75D8: goto L75D8;
    case 0x75DB: goto L75DB;
    case 0x75DC: goto L75DC;
    case 0x75DE: goto L75DE;
    case 0x75E0: goto L75E0;
    case 0x75E1: goto L75E1;
    case 0x75E2: goto L75E2;
    case 0x75E5: goto L75E5;
    case 0x75E6: goto L75E6;
    case 0x75E7: goto L75E7;
    case 0x75E9: goto L75E9;
    case 0x75EB: goto L75EB;
    case 0x75ED: goto L75ED;
    case 0x75EF: goto L75EF;
    case 0x75F0: goto L75F0;
    case 0x75F3: goto L75F3;
    case 0x75F5: goto L75F5;
    case 0x75F9: goto L75F9;
    case 0x75FC: goto L75FC;
    case 0x75FD: goto L75FD;
    case 0x75FF: goto L75FF;
    case 0x7601: goto L7601;
    case 0x7603: goto L7603;
    case 0x7606: goto L7606;
    case 0x7607: goto L7607;
    case 0x7609: goto L7609;
    case 0x760B: goto L760B;
    case 0x760D: goto L760D;
    case 0x760E: goto L760E;
    case 0x7610: goto L7610;
    case 0x7612: goto L7612;
    case 0x7614: goto L7614;
    case 0x7616: goto L7616;
    case 0x7618: goto L7618;
    case 0x761A: goto L761A;
    case 0x761C: goto L761C;
    case 0x761E: goto L761E;
    case 0x7620: goto L7620;
    case 0x7621: goto L7621;
    case 0x7622: goto L7622;
    case 0x7623: goto L7623;
    case 0x7624: goto L7624;
    case 0x7625: goto L7625;
    case 0x7627: goto L7627;
    case 0x7629: goto L7629;
    case 0x762A: goto L762A;
    case 0x762C: goto L762C;
    case 0x762E: goto L762E;
    case 0x7630: goto L7630;
    case 0x7632: goto L7632;
    case 0x7717: goto L7717;
    case 0x7718: goto L7718;
    case 0x771A: goto L771A;
    case 0x771D: goto L771D;
    case 0x771E: goto L771E;
    case 0x771F: goto L771F;
    case 0x7720: goto L7720;
    case 0x7723: goto L7723;
    case 0x7725: goto L7725;
    case 0x7728: goto L7728;
    case 0x772A: goto L772A;
    case 0x772C: goto L772C;
    case 0x772F: goto L772F;
    case 0x7731: goto L7731;
    case 0x7733: goto L7733;
    case 0x7735: goto L7735;
    case 0x7737: goto L7737;
    case 0x7739: goto L7739;
    case 0x773A: goto L773A;
    case 0x773B: goto L773B;
    case 0x773C: goto L773C;
    case 0x773D: goto L773D;
    case 0x7740: goto L7740;
    case 0x7742: goto L7742;
    case 0x7743: goto L7743;
    case 0x7746: goto L7746;
    case 0x7747: goto L7747;
    case 0x7749: goto L7749;
    case 0x774C: goto L774C;
    case 0x774E: goto L774E;
    case 0x7751: goto L7751;
    case 0x7753: goto L7753;
    case 0x7757: goto L7757;
    case 0x7759: goto L7759;
    case 0x775C: goto L775C;
    case 0x775E: goto L775E;
    case 0x7762: goto L7762;
    case 0x7764: goto L7764;
    case 0x7767: goto L7767;
    case 0x776B: goto L776B;
    case 0x776D: goto L776D;
    case 0x7770: goto L7770;
    case 0x7772: goto L7772;
    case 0x7776: goto L7776;
    case 0x7778: goto L7778;
    case 0x777B: goto L777B;
    case 0x777E: goto L777E;
    case 0x777F: goto L777F;
    case 0x7781: goto L7781;
    case 0x7783: goto L7783;
    case 0x7785: goto L7785;
    case 0x7788: goto L7788;
    case 0x778A: goto L778A;
    case 0x778C: goto L778C;
    case 0x778F: goto L778F;
    case 0x7793: goto L7793;
    case 0x7795: goto L7795;
    case 0x7796: goto L7796;
    case 0x7797: goto L7797;
    case 0x779B: goto L779B;
    case 0x779D: goto L779D;
    case 0x77A0: goto L77A0;
    case 0x77A2: goto L77A2;
    case 0x77A6: goto L77A6;
    case 0x77A8: goto L77A8;
    case 0x77AB: goto L77AB;
    case 0x77AF: goto L77AF;
    case 0x77B1: goto L77B1;
    case 0x77B4: goto L77B4;
    case 0x77B6: goto L77B6;
    case 0x77BA: goto L77BA;
    case 0x77BC: goto L77BC;
    case 0x77BF: goto L77BF;
    case 0x77C2: goto L77C2;
    case 0x77C3: goto L77C3;
    case 0x77C5: goto L77C5;
    case 0x77C7: goto L77C7;
    case 0x77C9: goto L77C9;
    case 0x77CC: goto L77CC;
    case 0x77CE: goto L77CE;
    case 0x77D0: goto L77D0;
    case 0x77D3: goto L77D3;
    case 0x77D7: goto L77D7;
    case 0x77D9: goto L77D9;
    case 0x77DA: goto L77DA;
    case 0x77DD: goto L77DD;
    case 0x77DF: goto L77DF;
    case 0x77E2: goto L77E2;
    case 0x77E4: goto L77E4;
    case 0x77E6: goto L77E6;
    case 0x77E9: goto L77E9;
    case 0x77EB: goto L77EB;
    case 0x77ED: goto L77ED;
    case 0x77EF: goto L77EF;
    case 0x77F0: goto L77F0;
    case 0x77F1: goto L77F1;
    case 0x77F4: goto L77F4;
    case 0x77F5: goto L77F5;
    case 0x77F6: goto L77F6;
    case 0x77F9: goto L77F9;
    case 0x77FB: goto L77FB;
    case 0x77FE: goto L77FE;
    case 0x7800: goto L7800;
    case 0x7802: goto L7802;
    case 0x7804: goto L7804;
    case 0x7806: goto L7806;
    case 0x7808: goto L7808;
    case 0x780A: goto L780A;
    case 0x780C: goto L780C;
    case 0x780E: goto L780E;
    case 0x7810: goto L7810;
    case 0x7813: goto L7813;
    case 0x7815: goto L7815;
    case 0x7818: goto L7818;
    case 0x781A: goto L781A;
    case 0x781E: goto L781E;
    case 0x7822: goto L7822;
    case 0x7826: goto L7826;
    case 0x782A: goto L782A;
    case 0x782C: goto L782C;
    case 0x7830: goto L7830;
    case 0x7834: goto L7834;
    case 0x7838: goto L7838;
    case 0x783C: goto L783C;
    case 0x783D: goto L783D;
    case 0x783E: goto L783E;
    case 0x783F: goto L783F;
    case 0x7842: goto L7842;
    case 0x7844: goto L7844;
    case 0x7845: goto L7845;
    case 0x7848: goto L7848;
    case 0x784A: goto L784A;
    case 0x784C: goto L784C;
    case 0x784F: goto L784F;
    case 0x7851: goto L7851;
    case 0x7853: goto L7853;
    case 0x7856: goto L7856;
    case 0x7858: goto L7858;
    case 0x785A: goto L785A;
    case 0x785B: goto L785B;
    case 0x785D: goto L785D;
    case 0x7860: goto L7860;
    case 0x7861: goto L7861;
    case 0x7862: goto L7862;
    case 0x7863: goto L7863;
    case 0x7864: goto L7864;
    case 0x7867: goto L7867;
    case 0x7869: goto L7869;
    case 0x786B: goto L786B;
    case 0x786D: goto L786D;
    case 0x7870: goto L7870;
    case 0x7873: goto L7873;
    case 0x7875: goto L7875;
    case 0x7877: goto L7877;
    case 0x7879: goto L7879;
    case 0x787B: goto L787B;
    case 0x787E: goto L787E;
    case 0x7881: goto L7881;
    case 0x7884: goto L7884;
    case 0x7887: goto L7887;
    case 0x7889: goto L7889;
    case 0x788B: goto L788B;
    case 0x788D: goto L788D;
    case 0x788F: goto L788F;
    case 0x7892: goto L7892;
    case 0x7895: goto L7895;
    case 0x7898: goto L7898;
    case 0x789A: goto L789A;
    case 0x789B: goto L789B;
    case 0x789D: goto L789D;
    case 0x789F: goto L789F;
    case 0x78A1: goto L78A1;
    case 0x78A3: goto L78A3;
    case 0x78A5: goto L78A5;
    case 0x78A7: goto L78A7;
    case 0x78A9: goto L78A9;
    case 0x78AC: goto L78AC;
    case 0x78AF: goto L78AF;
    case 0x78B0: goto L78B0;
    case 0x78B1: goto L78B1;
    case 0x78B3: goto L78B3;
    case 0x78B5: goto L78B5;
    case 0x78B7: goto L78B7;
    case 0x78B9: goto L78B9;
    case 0x78BB: goto L78BB;
    case 0x78BD: goto L78BD;
    case 0x78BE: goto L78BE;
    case 0x78C1: goto L78C1;
    case 0x78C3: goto L78C3;
    case 0x78C4: goto L78C4;
    case 0x78C6: goto L78C6;
    case 0x78C8: goto L78C8;
    case 0x78CA: goto L78CA;
    case 0x78CD: goto L78CD;
    case 0x78CF: goto L78CF;
    case 0x78D1: goto L78D1;
    case 0x78D3: goto L78D3;
    case 0x78D5: goto L78D5;
    case 0x78D8: goto L78D8;
    case 0x78DA: goto L78DA;
    case 0x78DC: goto L78DC;
    case 0x78E0: goto L78E0;
    case 0x78E3: goto L78E3;
    case 0x78E5: goto L78E5;
    case 0x78E7: goto L78E7;
    case 0x78E9: goto L78E9;
    case 0x78EC: goto L78EC;
    case 0x78EE: goto L78EE;
    case 0x78F2: goto L78F2;
    case 0x78F3: goto L78F3;
    case 0x78F5: goto L78F5;
    case 0x78F7: goto L78F7;
    case 0x78F9: goto L78F9;
    case 0x78FB: goto L78FB;
    case 0x78FD: goto L78FD;
    case 0x78FF: goto L78FF;
    case 0x7901: goto L7901;
    case 0x7903: goto L7903;
    case 0x7905: goto L7905;
    case 0x7907: goto L7907;
    case 0x7909: goto L7909;
    case 0x790C: goto L790C;
    case 0x790E: goto L790E;
    case 0x7910: goto L7910;
    case 0x7912: goto L7912;
    case 0x7915: goto L7915;
    case 0x7918: goto L7918;
    case 0x791A: goto L791A;
    case 0x791C: goto L791C;
    case 0x791E: goto L791E;
    case 0x7920: goto L7920;
    case 0x7923: goto L7923;
    case 0x7926: goto L7926;
    case 0x7928: goto L7928;
    case 0x792A: goto L792A;
    case 0x792C: goto L792C;
    case 0x792E: goto L792E;
    case 0x7931: goto L7931;
    case 0x7933: goto L7933;
    case 0x7937: goto L7937;
    case 0x7939: goto L7939;
    case 0x793B: goto L793B;
    case 0x793D: goto L793D;
    case 0x793F: goto L793F;
    case 0x7941: goto L7941;
    case 0x7944: goto L7944;
    case 0x7946: goto L7946;
    case 0x7948: goto L7948;
    case 0x794A: goto L794A;
    case 0x794C: goto L794C;
    case 0x794E: goto L794E;
    case 0x7950: goto L7950;
    case 0x7951: goto L7951;
    case 0x7952: goto L7952;
    case 0x7953: goto L7953;
    case 0x7956: goto L7956;
    case 0x7957: goto L7957;
    case 0x7959: goto L7959;
    case 0x795B: goto L795B;
    case 0x795D: goto L795D;
    case 0x7960: goto L7960;
    case 0x7963: goto L7963;
    case 0x7965: goto L7965;
    case 0x7967: goto L7967;
    case 0x796A: goto L796A;
    case 0x796B: goto L796B;
    case 0x796D: goto L796D;
    case 0x796F: goto L796F;
    case 0x7971: goto L7971;
    case 0x7974: goto L7974;
    case 0x7977: goto L7977;
    case 0x7978: goto L7978;
    case 0x7979: goto L7979;
    case 0x797C: goto L797C;
    case 0x797F: goto L797F;
    case 0x7980: goto L7980;
    case 0x7981: goto L7981;
    case 0x7983: goto L7983;
    case 0x7984: goto L7984;
    case 0x7987: goto L7987;
    case 0x7988: goto L7988;
    case 0x7AB4: goto L7AB4;
    case 0x7AB5: goto L7AB5;
    case 0x7AB7: goto L7AB7;
    case 0x7ABA: goto L7ABA;
    case 0x7ABB: goto L7ABB;
    case 0x7ABC: goto L7ABC;
    case 0x7ABD: goto L7ABD;
    case 0x7ABE: goto L7ABE;
    case 0x7AC1: goto L7AC1;
    case 0x7AC3: goto L7AC3;
    case 0x7AC7: goto L7AC7;
    case 0x7AC9: goto L7AC9;
    case 0x7ACB: goto L7ACB;
    case 0x7ACD: goto L7ACD;
    case 0x7ACF: goto L7ACF;
    case 0x7AD0: goto L7AD0;
    case 0x7AD1: goto L7AD1;
    case 0x7AD2: goto L7AD2;
    case 0x7AD4: goto L7AD4;
    case 0x7AD5: goto L7AD5;
    case 0x7AD6: goto L7AD6;
    case 0x7AD8: goto L7AD8;
    case 0x7ADB: goto L7ADB;
    case 0x7ADC: goto L7ADC;
    case 0x7ADD: goto L7ADD;
    case 0x7AE0: goto L7AE0;
    case 0x7AE1: goto L7AE1;
    case 0x7AE3: goto L7AE3;
    case 0x7AE4: goto L7AE4;
    case 0x7AE5: goto L7AE5;
    case 0x7AE6: goto L7AE6;
    case 0x7AE8: goto L7AE8;
    case 0x7AEA: goto L7AEA;
    case 0x7AEC: goto L7AEC;
    case 0x7AEE: goto L7AEE;
    case 0x7AF1: goto L7AF1;
    case 0x7AF3: goto L7AF3;
    case 0x7AF5: goto L7AF5;
    case 0x7AF6: goto L7AF6;
    case 0x7AF7: goto L7AF7;
    case 0x7AF8: goto L7AF8;
    case 0x7AF9: goto L7AF9;
    case 0x7AFA: goto L7AFA;
    case 0x7AFC: goto L7AFC;
    case 0x7AFE: goto L7AFE;
    case 0x7AFF: goto L7AFF;
    case 0x7B00: goto L7B00;
    case 0x7B01: goto L7B01;
    case 0x7B02: goto L7B02;
    case 0x7B03: goto L7B03;
    case 0x7B04: goto L7B04;
    case 0x7B07: goto L7B07;
    case 0x7B09: goto L7B09;
    case 0x7B0C: goto L7B0C;
    case 0x7B0E: goto L7B0E;
    case 0x7B11: goto L7B11;
    case 0x7B13: goto L7B13;
    case 0x7B16: goto L7B16;
    case 0x7B17: goto L7B17;
    case 0x7B18: goto L7B18;
    case 0x7B19: goto L7B19;
    case 0x7B1A: goto L7B1A;
    case 0x7B1B: goto L7B1B;
    case 0x7B1D: goto L7B1D;
    case 0x7B1E: goto L7B1E;
    case 0x7B1F: goto L7B1F;
    case 0x7B22: goto L7B22;
    case 0x7B24: goto L7B24;
    case 0x7B27: goto L7B27;
    case 0x7B2B: goto L7B2B;
    case 0x7B2E: goto L7B2E;
    case 0x7B32: goto L7B32;
    case 0x7B33: goto L7B33;
    case 0x7B34: goto L7B34;
    case 0x7B35: goto L7B35;
    case 0x7B36: goto L7B36;
    case 0x7B37: goto L7B37;
    case 0x7B38: goto L7B38;
    case 0x7B3B: goto L7B3B;
    case 0x7B3D: goto L7B3D;
    case 0x7B3E: goto L7B3E;
    case 0x7B42: goto L7B42;
    case 0x7B47: goto L7B47;
    case 0x7B48: goto L7B48;
    default: asm_bad_entry("JOYKEY.ASM", entry);
    }
L7532: /* _joy_init */
    /* 7532  pushf */
    push16(asm_flags());
L7533:
    /* 7533  push	ax */
    push16(AX);
L7534:
    /* 7534  push	bx */
    push16(BX);
L7535:
    /* 7535  push	cx */
    push16(CX);
L7536:
    /* 7536  push	dx */
    push16(DX);
L7537:
    /* 7537  push	si */
    push16(SI);
L7538:
    /* 7538  push	di */
    push16(DI);
L7539:
    /* 7539  push	ds */
    push16(asm_ds);
L753A:
    /* 753A  push	es */
    push16(asm_es);
L753B:
    /* 753B  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L753E:
    /* 753E  mov	ds,ax */
    SET_DS(AX);
L7540:
    /* 7540  mov	es,ax */
    SET_ES(AX);
L7542:
    /* 7542  cld */
    DF = 0;
L7543:
    /* 7543  mov	di,offset DGROUP:joy_defs */
    DI = 0x4CF2;
L7546:
    /* 7546  mov	cx,32 */
    CX = 0x20;
L7549:
    /* 7549  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L754B:
    /* 754B  rep	stosw */
    while (CX) { ww(pES, DI, AX); DI = (uint16_t)(DI + STEP(2)); CX--; }
L754D:
    /* 754D  mov	ax,0 */
    AX = 0x0;
L7550:
    /* 7550  call	_joy_calibrate */
    if ((c = asm_call(ASM_JMP(0x0000, 0x77D9), 0x7553)) != 0) return c;
L7553:
    /* 7553  mov	ax,1 */
    AX = 0x1;
L7556:
    /* 7556  call	_joy_calibrate */
    if ((c = asm_call(ASM_JMP(0x0000, 0x77D9), 0x7559)) != 0) return c;
L7559:
    /* 7559  pop	es */
    SET_ES(pop16());
L755A:
    /* 755A  pop	ds */
    SET_DS(pop16());
L755B:
    /* 755B  pop	di */
    DI = pop16();
L755C:
    /* 755C  pop	si */
    SI = pop16();
L755D:
    /* 755D  pop	dx */
    DX = pop16();
L755E:
    /* 755E  pop	cx */
    CX = pop16();
L755F:
    /* 755F  pop	bx */
    BX = pop16();
L7560:
    /* 7560  pop	ax */
    AX = pop16();
L7561:
    /* 7561  popf */
    asm_set_flags(pop16());
L7562:
    /* 7562  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _joy_define */
L7563: /* _joy_define */
    /* 7563  push	bp */
    push16(BP);
L7564:
    /* 7564  mov	bp,sp */
    BP = SP;
L7566:
    /* 7566  push	ds */
    push16(asm_ds);
L7567:
    /* 7567  push	es */
    push16(asm_es);
L7568:
    /* 7568  push	si */
    push16(SI);
L7569:
    /* 7569  push	di */
    push16(DI);
L756A:
    /* 756A  mov	ax,[bp+a_n] */
    AX = rw(pSS, BP + 0x4);
L756D:
    /* 756D  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L756F:
    /* 756F  les	si,[bp+a_def] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x6)), s_ = rw(pSS, (uint16_t)(BP + 0x6 + 2));
    SI = o_;
    SET_ES(s_); }
L7572:
    /* 7572  call	_joy_def_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x757B), 0x7575)) != 0) return c;
L7575:
    /* 7575  pop	di */
    DI = pop16();
L7576:
    /* 7576  pop	si */
    SI = pop16();
L7577:
    /* 7577  pop	es */
    SET_ES(pop16());
L7578:
    /* 7578  pop	ds */
    SET_DS(pop16());
L7579:
    /* 7579  pop	bp */
    BP = pop16();
L757A:
    /* 757A  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L757B: /* _joy_def_set */
    /* 757B  push	ds */
    push16(asm_ds);
L757C:
    /* 757C  mov	dx,DGROUP */
    DX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L757F:
    /* 757F  mov	ds,dx */
    SET_DS(DX);
L7581:
    /* 7581  cmp	al,16 */
    sub8(AL, 0x10, 0);
L7583:
    /* 7583  jb	short @@ok */
    if (CF) goto L758B;
L7585:
    /* 7585  mov	dx,offset msg_defjoy_range */
    DX = 0x7676;
L7588:
    /* 7588  jmp	fatal */
    goto L762A;
L758B: /* @@ok */
    /* 758B  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L758D:
    /* 758D  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L758F:
    /* 758F  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7592:
    /* 7592  mov	ds,bx */
    SET_DS(BX);
L7594:
    /* 7594  mov	bx,offset DGROUP:joy_defs */
    BX = 0x4CF2;
L7597:
    /* 7597  add	bx,ax */
    BX = add16(BX, AX, 0);
L7599:
    /* 7599  mov	[bx],si */
    ww(pDS, BX, SI);
L759B:
    /* 759B  mov	ax,es */
    AX = asm_es;
L759D:
    /* 759D  mov	[bx+2],ax */
    ww(pDS, BX + 0x2, AX);
L75A0:
    /* 75A0  pop	ds */
    SET_DS(pop16());
L75A1:
    /* 75A1  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _joy_test */
L75A2: /* _joy_test */
    /* 75A2  push	bp */
    push16(BP);
L75A3:
    /* 75A3  mov	bp,sp */
    BP = SP;
L75A5:
    /* 75A5  mov	ax,[bp+a_n] */
    AX = rw(pSS, BP + 0x4);
L75A8:
    /* 75A8  pop	bp */
    BP = pop16();
L75A9:
    /* 75A9  push	ds */
    push16(asm_ds);
L75AA:
    /* 75AA  push	es */
    push16(asm_es);
L75AB:
    /* 75AB  push	si */
    push16(SI);
L75AC:
    /* 75AC  push	di */
    push16(DI);
L75AD:
    /* 75AD  mov	dx,DGROUP */
    DX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L75B0:
    /* 75B0  mov	ds,dx */
    SET_DS(DX);
L75B2:
    /* 75B2  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L75B4:
    /* 75B4  cmp	ax,16 */
    sub16(AX, 0x10, 0);
L75B7:
    /* 75B7  jb	short @@ok */
    if (CF) goto L75BF;
L75B9:
    /* 75B9  mov	dx,offset msg_tstjoy_range */
    DX = 0x76C8;
L75BC:
    /* 75BC  jmp	fatal */
    goto L762A;
L75BE: /* @@ok */
    /* 75BE  nop */
    ;
L75BF:
    /* 75BF  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L75C1:
    /* 75C1  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L75C3:
    /* 75C3  mov	bx,offset DGROUP:joy_defs */
    BX = 0x4CF2;
L75C6:
    /* 75C6  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L75C8:
    /* 75C8  les	si,[bx] */
    { uint16_t o_ = rw(pDS, (uint16_t)(BX)), s_ = rw(pDS, (uint16_t)(BX + 2));
    SI = o_;
    SET_ES(s_); }
L75CA:
    /* 75CA  mov	ax,es */
    AX = asm_es;
L75CC:
    /* 75CC  or	ax,si */
    AX = logic16((uint16_t)(AX | SI));
L75CE:
    /* 75CE  jnz	short @@defined */
    if (!ZF) goto L75D5;
L75D0:
    /* 75D0  mov	dx,offset msg_tstjoy_undef */
    DX = 0x7634;
L75D3:
    /* 75D3  jmp	short fatal */
    goto L762A;
L75D5: /* @@defined */
    /* 75D5  mov	dx,0 */
    DX = 0x0;
L75D8: /* @@next */
    /* 75D8  mov	al,es:[si] */
    AL = rb(pES, SI);
L75DB:
    /* 75DB  inc	si */
    SI = (uint16_t)(SI + 1);
L75DC:
    /* 75DC  cmp	al,JOYDEF_KEY_GROUP */
    sub8(AL, 0xFD, 0);
L75DE:
    /* 75DE  jae	short @@special */
    if (!CF) goto L75EB;
L75E0:
    /* 75E0  push	dx */
    push16(DX);
L75E1:
    /* 75E1  push	si */
    push16(SI);
L75E2:
    /* 75E2  call	_joy_stick_bits */
    if ((c = asm_call(ASM_JMP(0x0000, 0x773C), 0x75E5)) != 0) return c;
L75E5:
    /* 75E5  pop	si */
    SI = pop16();
L75E6:
    /* 75E6  pop	dx */
    DX = pop16();
L75E7:
    /* 75E7  or	dl,ch */
    DL = (uint8_t)(DL | CH);
L75E9:
    /* 75E9  jmp	@@next */
    goto L75D8;
L75EB: /* @@special */
    /* 75EB  cmp	al,JOYDEF_END */
    sub8(AL, 0xFF, 0);
L75ED:
    /* 75ED  je	short @@done */
    if (ZF) goto L7621;
L75EF:
    /* 75EF  push	ds */
    push16(asm_ds);
L75F0:
    /* 75F0  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L75F3:
    /* 75F3  mov	ds,ax */
    SET_DS(AX);
L75F5:
    /* 75F5  mov	bx,keytab_ptr */
    BX = rw(pDS, 0x4D42);
L75F9: /* @@keys */
    /* 75F9  mov	al,es:[si] */
    AL = rb(pES, SI);
L75FC:
    /* 75FC  inc	si */
    SI = (uint16_t)(SI + 1);
L75FD:
    /* 75FD  cmp	al,JOYDEF_KEY_GROUP */
    sub8(AL, 0xFD, 0);
L75FF:
    /* 75FF  jae	short @@endkeys */
    if (!CF) goto L7616;
L7601:
    /* 7601  mov	dh,al */
    DH = AL;
L7603: /* @@key */
    /* 7603  mov	al,es:[si] */
    AL = rb(pES, SI);
L7606:
    /* 7606  inc	si */
    SI = (uint16_t)(SI + 1);
L7607:
    /* 7607  cmp	al,JOYDEF_KEY_GROUP */
    sub8(AL, 0xFD, 0);
L7609:
    /* 7609  jae	short @@endkeys */
    if (!CF) goto L7616;
L760B:
    /* 760B  and	al,SCAN_CODE_MASK */
    AL = (uint8_t)(AL & 0x7F);
L760D:
    /* 760D  xlat */
    AL = rb(pDS, BX + AL);
L760E:
    /* 760E  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L7610:
    /* 7610  jz	@@key */
    if (ZF) goto L7603;
L7612:
    /* 7612  or	dl,dh */
    DL = (uint8_t)(DL | DH);
L7614:
    /* 7614  jmp	@@key */
    goto L7603;
L7616: /* @@endkeys */
    /* 7616  cmp	al,JOYDEF_KEYS_MARK */
    sub8(AL, 0xFE, 0);
L7618:
    /* 7618  je	short @@popds */
    if (ZF) goto L7620;
L761A:
    /* 761A  cmp	al,JOYDEF_END */
    sub8(AL, 0xFF, 0);
L761C:
    /* 761C  jne	@@keys */
    if (!ZF) goto L75F9;
L761E:
    /* 761E  jmp	short @@done */
    goto L7621;
L7620: /* @@popds */
    /* 7620  pop	ds */
    SET_DS(pop16());
L7621: /* @@done */
    /* 7621  pop	di */
    DI = pop16();
L7622:
    /* 7622  pop	si */
    SI = pop16();
L7623:
    /* 7623  pop	es */
    SET_ES(pop16());
L7624:
    /* 7624  pop	ds */
    SET_DS(pop16());
L7625:
    /* 7625  mov	al,dl */
    AL = DL;
L7627:
    /* 7627  xor	ah,ah */
    AH = logic8((uint8_t)(AH ^ AH));
L7629:
    /* 7629  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* Print the '$'-terminated message at CS:DX and hang. */
L762A: /* fatal */
    /* 762A  mov	ax,cs */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L762C:
    /* 762C  mov	ds,ax */
    SET_DS(AX);
L762E:
    /* 762E  mov	ah,DOS_PRINT_STRING */
    AH = 0x9;
L7630:
    /* 7630  int	INT_DOS */
    asm_int(0x21);
L7632:
    /* 7632  jmp	$ */
    goto L7632;

    /* stack arguments of _joy_status */
L7717: /* _joy_status */
    /* 7717  push	bp */
    push16(BP);
L7718:
    /* 7718  mov	bp,sp */
    BP = SP;
L771A:
    /* 771A  mov	ax,[bp+a_n] */
    AX = rw(pSS, BP + 0x4);
L771D:
    /* 771D  pop	bp */
    BP = pop16();
L771E:
    /* 771E  push	ds */
    push16(asm_ds);
L771F:
    /* 771F  push	bx */
    push16(BX);
L7720:
    /* 7720  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7723:
    /* 7723  mov	ds,bx */
    SET_DS(BX);
L7725:
    /* 7725  mov	bx,offset DGROUP:joy0_mode */
    BX = 0x4DCA;
L7728:
    /* 7728  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L772A:
    /* 772A  jz	short @@got */
    if (ZF) goto L772F;
L772C:
    /* 772C  mov	bx,offset DGROUP:joy1_mode */
    BX = 0x4DCB;
L772F: /* @@got */
    /* 772F  mov	al,[bx] */
    AL = rb(pDS, BX);
L7731:
    /* 7731  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L7733:
    /* 7733  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7735:
    /* 7735  jns	short @@ret */
    if (!SF) goto L7739;
L7737:
    /* 7737  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7739: /* @@ret */
    /* 7739  pop	bx */
    BX = pop16();
L773A:
    /* 773A  pop	ds */
    SET_DS(pop16());
L773B:
    /* 773B  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L773C: /* _joy_stick_bits */
    /* 773C  push	ds */
    push16(asm_ds);
L773D:
    /* 773D  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7740:
    /* 7740  mov	ds,bx */
    SET_DS(BX);
L7742:
    /* 7742  push	ax */
    push16(AX);
L7743:
    /* 7743  call	_joy_port_read */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7861), 0x7746)) != 0) return c;
L7746:
    /* 7746  pop	bx */
    BX = pop16();
L7747:
    /* 7747  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L7749:
    /* 7749  cmp	ax,JOY_READ_FAIL */
    sub16(AX, 0xFFFF, 0);
L774C:
    /* 774C  je	short @@ret */
    if (ZF) goto L7795;
L774E:
    /* 774E  and	bx,1 */
    BX = logic16((uint16_t)(BX & 0x1));
L7751:
    /* 7751  jz	short @@joy0 */
    if (ZF) goto L7797;
L7753:
    /* 7753  cmp	ah,joy1_lim+1 */
    sub8(AH, rb(pDS, 0x4D3B), 0);
L7757:
    /* 7757  jae	short @@1notup */
    if (!CF) goto L775E;
L7759:
    /* 7759  or	ch,JOY_LEFT */
    CH = (uint8_t)(CH | 0x4);
L775C:
    /* 775C  jmp	short @@1x */
    goto L7767;
L775E: /* @@1notup */
    /* 775E  cmp	ah,joy1_lim+3 */
    sub8(AH, rb(pDS, 0x4D3D), 0);
L7762:
    /* 7762  jb	short @@1x */
    if (CF) goto L7767;
L7764:
    /* 7764  or	ch,JOY_RIGHT */
    CH = (uint8_t)(CH | 0x8);
L7767: /* @@1x */
    /* 7767  cmp	al,joy1_lim */
    sub8(AL, rb(pDS, 0x4D3A), 0);
L776B:
    /* 776B  jae	short @@1notleft */
    if (!CF) goto L7772;
L776D:
    /* 776D  or	ch,JOY_UP */
    CH = (uint8_t)(CH | 0x1);
L7770:
    /* 7770  jmp	short @@1btn */
    goto L777B;
L7772: /* @@1notleft */
    /* 7772  cmp	al,joy1_lim+2 */
    sub8(AL, rb(pDS, 0x4D3C), 0);
L7776:
    /* 7776  jb	short @@1btn */
    if (CF) goto L777B;
L7778:
    /* 7778  or	ch,JOY_DOWN */
    CH = (uint8_t)(CH | 0x2);
L777B: /* @@1btn */
    /* 777B  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L777E:
    /* 777E  in	al,dx */
    AL = asm_in8(DX);
L777F:
    /* 777F  not	al */
    AL = (uint8_t)~AL;
L7781:
    /* 7781  test	al,JOYPORT_B_BTN1 */
    logic8((uint8_t)(AL & 0x40));
L7783:
    /* 7783  jz	short @@1b2 */
    if (ZF) goto L7788;
L7785:
    /* 7785  or	ch,JOY_BUTTON1 */
    CH = (uint8_t)(CH | 0x10);
L7788: /* @@1b2 */
    /* 7788  test	al,JOYPORT_B_BTN2 */
    logic8((uint8_t)(AL & 0x80));
L778A:
    /* 778A  jz	short @@1st */
    if (ZF) goto L778F;
L778C:
    /* 778C  or	ch,JOY_BUTTON2 */
    CH = logic8((uint8_t)(CH | 0x20));
L778F: /* @@1st */
    /* 778F  mov	joy1_buttons,ch */
    wb(pDS, 0x4D35, CH);
L7793:
    /* 7793  jmp	short @@ret */
    goto L7795;
L7795: /* @@ret */
    /* 7795  pop	ds */
    SET_DS(pop16());
L7796:
    /* 7796  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7797: /* @@joy0 */
    /* 7797  cmp	ah,joy0_lim+1 */
    sub8(AH, rb(pDS, 0x4D37), 0);
L779B:
    /* 779B  jae	short @@0notup */
    if (!CF) goto L77A2;
L779D:
    /* 779D  or	ch,JOY_LEFT */
    CH = (uint8_t)(CH | 0x4);
L77A0:
    /* 77A0  jmp	short @@0x */
    goto L77AB;
L77A2: /* @@0notup */
    /* 77A2  cmp	ah,joy0_lim+3 */
    sub8(AH, rb(pDS, 0x4D39), 0);
L77A6:
    /* 77A6  jb	short @@0x */
    if (CF) goto L77AB;
L77A8:
    /* 77A8  or	ch,JOY_RIGHT */
    CH = (uint8_t)(CH | 0x8);
L77AB: /* @@0x */
    /* 77AB  cmp	al,joy0_lim */
    sub8(AL, rb(pDS, 0x4D36), 0);
L77AF:
    /* 77AF  jae	short @@0notleft */
    if (!CF) goto L77B6;
L77B1:
    /* 77B1  or	ch,JOY_UP */
    CH = (uint8_t)(CH | 0x1);
L77B4:
    /* 77B4  jmp	short @@0btn */
    goto L77BF;
L77B6: /* @@0notleft */
    /* 77B6  cmp	al,joy0_lim+2 */
    sub8(AL, rb(pDS, 0x4D38), 0);
L77BA:
    /* 77BA  jb	short @@0btn */
    if (CF) goto L77BF;
L77BC:
    /* 77BC  or	ch,JOY_DOWN */
    CH = (uint8_t)(CH | 0x2);
L77BF: /* @@0btn */
    /* 77BF  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L77C2:
    /* 77C2  in	al,dx */
    AL = asm_in8(DX);
L77C3:
    /* 77C3  not	al */
    AL = (uint8_t)~AL;
L77C5:
    /* 77C5  test	al,JOYPORT_A_BTN1 */
    logic8((uint8_t)(AL & 0x10));
L77C7:
    /* 77C7  jz	short @@0b2 */
    if (ZF) goto L77CC;
L77C9:
    /* 77C9  or	ch,JOY_BUTTON1 */
    CH = (uint8_t)(CH | 0x10);
L77CC: /* @@0b2 */
    /* 77CC  test	al,JOYPORT_A_BTN2 */
    logic8((uint8_t)(AL & 0x20));
L77CE:
    /* 77CE  jz	short @@0st */
    if (ZF) goto L77D3;
L77D0:
    /* 77D0  or	ch,JOY_BUTTON2 */
    CH = logic8((uint8_t)(CH | 0x20));
L77D3: /* @@0st */
    /* 77D3  mov	joy0_buttons,ch */
    wb(pDS, 0x4D34, CH);
L77D7:
    /* 77D7  jmp	@@ret */
    goto L7795;
L77D9: /* _joy_calibrate */
    /* 77D9  push	ds */
    push16(asm_ds);
L77DA:
    /* 77DA  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L77DD:
    /* 77DD  mov	ds,bx */
    SET_DS(BX);
L77DF:
    /* 77DF  mov	bx,offset DGROUP:joy0_mode */
    BX = 0x4DCA;
L77E2:
    /* 77E2  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L77E4:
    /* 77E4  jz	short @@got */
    if (ZF) goto L77E9;
L77E6:
    /* 77E6  mov	bx,offset DGROUP:joy1_mode */
    BX = 0x4DCB;
L77E9: /* @@got */
    /* 77E9  mov	cl,1 */
    CL = 0x1;
L77EB:
    /* 77EB  mov	[bx],cl */
    wb(pDS, BX, CL);
L77ED:
    /* 77ED  mov	bx,ax */
    BX = AX;
L77EF:
    /* 77EF  push	ax */
    push16(AX);
L77F0:
    /* 77F0  push	bx */
    push16(BX);
L77F1:
    /* 77F1  call	_joy_port_read */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7861), 0x77F4)) != 0) return c;
L77F4:
    /* 77F4  pop	bx */
    BX = pop16();
L77F5:
    /* 77F5  pop	cx */
    CX = pop16();
L77F6:
    /* 77F6  cmp	ax,0FFFFh */
    sub16(AX, 0xFFFF, 0);
L77F9:
    /* 77F9  je	short @@absent */
    if (ZF) goto L784A;
L77FB:
    /* 77FB  cmp	ah,2 */
    sub8(AH, 0x2, 0);
L77FE:
    /* 77FE  jb	short @@bad */
    if (CF) goto L783E;
L7800:
    /* 7800  cmp	al,2 */
    sub8(AL, 0x2, 0);
L7802:
    /* 7802  jb	short @@bad */
    if (CF) goto L783E;
L7804:
    /* 7804  mov	cx,ax */
    CX = AX;
L7806:
    /* 7806  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L7808:
    /* 7808  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L780A:
    /* 780A  mov	dx,ax */
    DX = AX;
L780C:
    /* 780C  add	cx,cx */
    CX = (uint16_t)(CX + CX);
L780E:
    /* 780E  sub	cx,dx */
    CX = (uint16_t)(CX - DX);
L7810:
    /* 7810  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7813:
    /* 7813  mov	ds,ax */
    SET_DS(AX);
L7815:
    /* 7815  and	bx,1 */
    BX = logic16((uint16_t)(BX & 0x1));
L7818:
    /* 7818  jz	short @@set0 */
    if (ZF) goto L782C;
L781A:
    /* 781A  mov	joy1_lim,dl */
    wb(pDS, 0x4D3A, DL);
L781E:
    /* 781E  mov	joy1_lim+1,dh */
    wb(pDS, 0x4D3B, DH);
L7822:
    /* 7822  mov	joy1_lim+2,cl */
    wb(pDS, 0x4D3C, CL);
L7826:
    /* 7826  mov	joy1_lim+3,ch */
    wb(pDS, 0x4D3D, CH);
L782A:
    /* 782A  jmp	short @@ret */
    goto L783C;
L782C: /* @@set0 */
    /* 782C  mov	joy0_lim,dl */
    wb(pDS, 0x4D36, DL);
L7830:
    /* 7830  mov	joy0_lim+1,dh */
    wb(pDS, 0x4D37, DH);
L7834:
    /* 7834  mov	joy0_lim+2,cl */
    wb(pDS, 0x4D38, CL);
L7838:
    /* 7838  mov	joy0_lim+3,ch */
    wb(pDS, 0x4D39, CH);
L783C: /* @@ret */
    /* 783C  pop	ds */
    SET_DS(pop16());
L783D:
    /* 783D  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L783E: /* @@bad */
    /* 783E  push	cx */
    push16(CX);
L783F:
    /* 783F  mov	cx,0 */
    CX = 0x0;
L7842: /* @@wait */
    /* 7842  loop	@@wait */
    if (--CX) goto L7842;
L7844:
    /* 7844  pop	cx */
    CX = pop16();
L7845:
    /* 7845  mov	ax,0FFFFh */
    AX = 0xFFFF;
L7848:
    /* 7848  jmp	short @@mark */
    goto L784C;
L784A: /* @@absent */
    /* 784A  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L784C: /* @@mark */
    /* 784C  mov	bx,offset DGROUP:joy0_mode */
    BX = 0x4DCA;
L784F:
    /* 784F  and	cx,cx */
    CX = logic16((uint16_t)(CX & CX));
L7851:
    /* 7851  jz	short @@put */
    if (ZF) goto L7856;
L7853:
    /* 7853  mov	bx,offset DGROUP:joy1_mode */
    BX = 0x4DCB;
L7856: /* @@put */
    /* 7856  mov	[bx],al */
    wb(pDS, BX, AL);
L7858:
    /* 7858  jmp	@@ret */
    goto L783C;
L785A: /* _joy_read_pos */
    /* 785A  push	bp */
    push16(BP);
L785B:
    /* 785B  mov	bp,sp */
    BP = SP;
L785D:
    /* 785D  mov	ax,[bp+4] */
    AX = rw(pSS, BP + 0x4);
L7860:
    /* 7860  pop	bp */
    BP = pop16();
L7861: /* _joy_port_read */
    /* 7861  pushf */
    push16(asm_flags());
L7862:
    /* 7862  cli */
    ;
L7863:
    /* 7863  push	ds */
    push16(asm_ds);
L7864:
    /* 7864  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7867:
    /* 7867  mov	ds,bx */
    SET_DS(BX);
L7869:
    /* 7869  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L786B:
    /* 786B  jz	short @@stick0 */
    if (ZF) goto L7881;
L786D:
    /* 786D  mov	bx,408h */
    BX = 0x408;
L7870:
    /* 7870  mov	al,joy1_mode */
    AL = rb(pDS, 0x4DCB);
L7873:
    /* 7873  dec	al */
    AL = dec8(AL);
L7875:
    /* 7875  jz	short @@read */
    if (ZF) goto L7895;
L7877:
    /* 7877  inc	al */
    AL = inc8(AL);
L7879:
    /* 7879  jz	short @@probe1x */
    if (ZF) goto L787E;
L787B:
    /* 787B  jmp	joy_fail */
    goto L792E;
L787E: /* @@probe1x */
    /* 787E  jmp	joy_probe1 */
    goto L7967;
L7881: /* @@stick0 */
    /* 7881  mov	bx,102h */
    BX = 0x102;
L7884:
    /* 7884  mov	al,joy0_mode */
    AL = rb(pDS, 0x4DCA);
L7887:
    /* 7887  dec	al */
    AL = dec8(AL);
L7889:
    /* 7889  jz	short @@read */
    if (ZF) goto L7895;
L788B:
    /* 788B  inc	al */
    AL = inc8(AL);
L788D:
    /* 788D  jz	short @@probe0x */
    if (ZF) goto L7892;
L788F:
    /* 788F  jmp	joy_fail */
    goto L792E;
L7892: /* @@probe0x */
    /* 7892  jmp	joy_probe0 */
    goto L7953;
L7895: /* @@read */
    /* 7895  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L7898:
    /* 7898  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L789A: /* @@settle */
    /* 789A  in	al,dx */
    AL = asm_in8(DX);
L789B:
    /* 789B  test	al,bl */
    logic8((uint8_t)(BL & AL));
L789D:
    /* 789D  loopnz	@@settle */
    if (--CX && !ZF) goto L789A;
L789F:
    /* 789F  jcxz	short @@timeout */
    if (!CX) goto L78A5;
L78A1:
    /* 78A1  test	al,bh */
    logic8((uint8_t)(BH & AL));
L78A3:
    /* 78A3  loopnz	@@settle */
    if (--CX && !ZF) goto L789A;
L78A5: /* @@timeout */
    /* 78A5  jcxz	short @@failx */
    if (!CX) goto L78A9;
L78A7:
    /* 78A7  jmp	short @@fire */
    goto L78AC;
L78A9: /* @@failx */
    /* 78A9  jmp	joy_fail */
    goto L792E;
L78AC: /* @@fire */
    /* 78AC  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L78AF:
    /* 78AF  out	dx,al */
    asm_out8(DX, AL);
L78B0:
    /* 78B0  in	al,dx */
    AL = asm_in8(DX);
L78B1:
    /* 78B1  test	al,bh */
    logic8((uint8_t)(BH & AL));
L78B3:
    /* 78B3  jnz	short @@count */
    if (!ZF) goto L78DA;
L78B5:
    /* 78B5  test	al,bl */
    logic8((uint8_t)(BL & AL));
L78B7:
    /* 78B7  jnz	short @@count */
    if (!ZF) goto L78DA;
L78B9:
    /* 78B9  mov	al,6 */
    AL = 0x6;
L78BB:
    /* 78BB  out	PORT_PIT_MODE,al */
    asm_out8(0x43, AL);
L78BD:
    /* 78BD  push	cx */
    push16(CX);
L78BE:
    /* 78BE  mov	cx,100 */
    CX = 0x64;
L78C1: /* @@delay */
    /* 78C1  loop	@@delay */
    if (--CX) goto L78C1;
L78C3:
    /* 78C3  pop	cx */
    CX = pop16();
L78C4: /* @@sync1 */
    /* 78C4  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78C6:
    /* 78C6  mov	ah,al */
    AH = AL;
L78C8:
    /* 78C8  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78CA:
    /* 78CA  and	ah,10h */
    AH = logic8((uint8_t)(AH & 0x10));
L78CD:
    /* 78CD  jz	@@sync1 */
    if (ZF) goto L78C4;
L78CF: /* @@sync2 */
    /* 78CF  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78D1:
    /* 78D1  mov	ah,al */
    AH = AL;
L78D3:
    /* 78D3  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78D5:
    /* 78D5  and	ah,10h */
    AH = logic8((uint8_t)(AH & 0x10));
L78D8:
    /* 78D8  jnz	@@sync2 */
    if (!ZF) goto L78CF;
L78DA: /* @@count */
    /* 78DA  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L78DC:
    /* 78DC  mov	calib_count,cx */
    ww(pDS, 0x4D32, CX);
L78E0:
    /* 78E0  mov	cx,1000 */
    CX = 0x3E8;
L78E3: /* @@tick */
    /* 78E3  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78E5:
    /* 78E5  mov	ah,al */
    AH = AL;
L78E7:
    /* 78E7  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L78E9:
    /* 78E9  and	ah,10h */
    AH = logic8((uint8_t)(AH & 0x10));
L78EC:
    /* 78EC  jz	@@tick */
    if (ZF) goto L78E3;
L78EE:
    /* 78EE  inc	calib_count */
    ww(pDS, 0x4D32, (uint16_t)(rw(pDS, 0x4D32) + 1));
L78F2:
    /* 78F2  in	al,dx */
    AL = asm_in8(DX);
L78F3:
    /* 78F3  and	bl,bl */
    BL = logic8((uint8_t)(BL & BL));
L78F5:
    /* 78F5  jz	short @@testbh */
    if (ZF) goto L78FF;
L78F7:
    /* 78F7  test	al,bl */
    logic8((uint8_t)(BL & AL));
L78F9:
    /* 78F9  jz	short @@bldone */
    if (ZF) goto L7920;
L78FB:
    /* 78FB  and	bh,bh */
    BH = logic8((uint8_t)(BH & BH));
L78FD:
    /* 78FD  jz	short @@tock */
    if (ZF) goto L7903;
L78FF: /* @@testbh */
    /* 78FF  test	al,bh */
    logic8((uint8_t)(BH & AL));
L7901:
    /* 7901  jz	short @@bhdone */
    if (ZF) goto L7912;
L7903: /* @@tock */
    /* 7903  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L7905:
    /* 7905  mov	ah,al */
    AH = AL;
L7907:
    /* 7907  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L7909:
    /* 7909  test	ah,10h */
    logic8((uint8_t)(AH & 0x10));
L790C:
    /* 790C  jnz	@@tock */
    if (!ZF) goto L7903;
L790E:
    /* 790E  loop	@@tick */
    if (--CX) goto L78E3;
L7910:
    /* 7910  jmp	short joy_fail */
    goto L792E;
L7912: /* @@bhdone */
    /* 7912  mov	ax,calib_count */
    AX = rw(pDS, 0x4D32);
L7915:
    /* 7915  mov	joy_tx,ax */
    ww(pDS, 0x4DC6, AX);
L7918:
    /* 7918  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L791A:
    /* 791A  and	bl,bl */
    BL = logic8((uint8_t)(BL & BL));
L791C:
    /* 791C  jz	short @@result */
    if (ZF) goto L7933;
L791E:
    /* 791E  jmp	@@tock */
    goto L7903;
L7920: /* @@bldone */
    /* 7920  mov	ax,calib_count */
    AX = rw(pDS, 0x4D32);
L7923:
    /* 7923  mov	joy_ty,ax */
    ww(pDS, 0x4DC8, AX);
L7926:
    /* 7926  xor	bl,bl */
    BL = (uint8_t)(BL ^ BL);
L7928:
    /* 7928  and	bh,bh */
    BH = logic8((uint8_t)(BH & BH));
L792A:
    /* 792A  jz	short @@result */
    if (ZF) goto L7933;
L792C:
    /* 792C  jmp	@@tock */
    goto L7903;
L792E: /* joy_fail */
    /* 792E  mov	ax,JOY_READ_FAIL */
    AX = 0xFFFF;
L7931:
    /* 7931  jmp	short joy_ret */
    goto L7950;
L7933: /* @@result */
    /* 7933  mov	dx,joy_tx */
    DX = rw(pDS, 0x4DC6);
L7937:
    /* 7937  and	dx,dx */
    DX = logic16((uint16_t)(DX & DX));
L7939:
    /* 7939  jns	short @@map_ypos_cur */
    if (!SF) goto L793D;
L793B:
    /* 793B  xor	dx,dx */
    DX = logic16((uint16_t)(DX ^ DX));
L793D: /* @@map_ypos_cur */
    /* 793D  mov	cl,1 */
    CL = 0x1;
L793F:
    /* 793F  shr	dx,cl */
    DX = (uint16_t)(DX >> (CL & 31));
L7941:
    /* 7941  mov	ax,joy_ty */
    AX = rw(pDS, 0x4DC8);
L7944:
    /* 7944  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7946:
    /* 7946  jns	short @@pos2 */
    if (!SF) goto L794A;
L7948:
    /* 7948  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L794A: /* @@pos2 */
    /* 794A  mov	cl,1 */
    CL = 0x1;
L794C:
    /* 794C  shr	ax,cl */
    AX = (uint16_t)(AX >> (CL & 31));
L794E:
    /* 794E  mov	ah,dl */
    AH = DL;
L7950: /* joy_ret */
    /* 7950  pop	ds */
    SET_DS(pop16());
L7951:
    /* 7951  popf */
    asm_set_flags(pop16());
L7952:
    /* 7952  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* Probe (mode 0): fail if an axis bit of the port is set, else mark the joystick present. */
L7953: /* joy_probe0 */
    /* 7953  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L7956:
    /* 7956  in	al,dx */
    AL = asm_in8(DX);
L7957:
    /* 7957  and	al,JOYPORT_A_AXES */
    AL = logic8((uint8_t)(AL & 0x3));
L7959:
    /* 7959  jnz	joy_fail */
    if (!ZF) goto L792E;
L795B:
    /* 795B  mov	al,1 */
    AL = 0x1;
L795D:
    /* 795D  mov	joy0_mode,al */
    wb(pDS, 0x4DCA, AL);
L7960:
    /* 7960  mov	ax,0 */
    AX = 0x0;
L7963:
    /* 7963  jmp	short @@retry */
    goto L7977;
L7965: /* @@fail */
    /* 7965  jmp	joy_fail */
    goto L792E;
L7967: /* joy_probe1 */
    /* 7967  mov	dx,PORT_JOYSTICK */
    DX = 0x201;
L796A:
    /* 796A  in	al,dx */
    AL = asm_in8(DX);
L796B:
    /* 796B  and	al,JOYPORT_B_AXES */
    AL = logic8((uint8_t)(AL & 0xC));
L796D:
    /* 796D  jnz	@@fail */
    if (!ZF) goto L7965;
L796F:
    /* 796F  mov	al,1 */
    AL = 0x1;
L7971:
    /* 7971  mov	joy1_mode,al */
    wb(pDS, 0x4DCB, AL);
L7974:
    /* 7974  mov	ax,1 */
    AX = 0x1;

    /* original's dead test: ax is loaded with FFFFh and compared with FFFFh, so je @@fail is
       always taken: the probe marks the joystick present and fails; the recursive call
       below is never reached. */
L7977: /* @@retry */
    /* 7977  push	bx */
    push16(BX);
L7978:
    /* 7978  push	ax */
    push16(AX);
L7979:
    /* 7979  mov	ax,0FFFFh */
    AX = 0xFFFF;
L797C:
    /* 797C  cmp	ax,0FFFFh */
    sub16(AX, 0xFFFF, 0);
L797F:
    /* 797F  pop	ax */
    AX = pop16();
L7980:
    /* 7980  pop	bx */
    BX = pop16();
L7981:
    /* 7981  je	@@fail */
    if (ZF) goto L7965;
L7983:
    /* 7983  push	bx */
    push16(BX);
L7984:
    /* 7984  call	_joy_port_read */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7861), 0x7987)) != 0) return c;
L7987:
    /* 7987  pop	bx */
    BX = pop16();
L7988:
    /* 7988  jmp	joy_ret */
    goto L7950;

    /* stack arguments of _key_down */
L7AB4: /* _key_down */
    /* 7AB4  push	bp */
    push16(BP);
L7AB5:
    /* 7AB5  mov	bp,sp */
    BP = SP;
L7AB7:
    /* 7AB7  mov	ax,[bp+a_scan] */
    AX = rw(pSS, BP + 0x4);
L7ABA:
    /* 7ABA  pop	bp */
    BP = pop16();
L7ABB: /* _key_test */
    /* 7ABB  push	ds */
    push16(asm_ds);
L7ABC:
    /* 7ABC  push	bx */
    push16(BX);
L7ABD:
    /* 7ABD  push	di */
    push16(DI);
L7ABE:
    /* 7ABE  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7AC1:
    /* 7AC1  mov	ds,bx */
    SET_DS(BX);
L7AC3:
    /* 7AC3  mov	di,keytab_ptr */
    DI = rw(pDS, 0x4D42);
L7AC7:
    /* 7AC7  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L7AC9:
    /* 7AC9  and	al,SCAN_CODE_MASK */
    AL = (uint8_t)(AL & 0x7F);
L7ACB:
    /* 7ACB  add	di,ax */
    DI = (uint16_t)(DI + AX);
L7ACD:
    /* 7ACD  mov	al,[di] */
    AL = rb(pDS, DI);
L7ACF:
    /* 7ACF  pop	di */
    DI = pop16();
L7AD0:
    /* 7AD0  pop	bx */
    BX = pop16();
L7AD1:
    /* 7AD1  pop	ds */
    SET_DS(pop16());
L7AD2:
    /* 7AD2  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7AD4:
    /* 7AD4  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _key_wait_down */
L7AD5: /* _key_wait_down */
    /* 7AD5  push	bp */
    push16(BP);
L7AD6:
    /* 7AD6  mov	bp,sp */
    BP = SP;
L7AD8:
    /* 7AD8  mov	ax,[bp+a_scan] */
    AX = rw(pSS, BP + 0x4);
L7ADB:
    /* 7ADB  pop	bp */
    BP = pop16();
L7ADC: /* @@wait */
    /* 7ADC  push	ax */
    push16(AX);
L7ADD:
    /* 7ADD  call	_key_test */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7ABB), 0x7AE0)) != 0) return c;
L7AE0:
    /* 7AE0  pop	ax */
    AX = pop16();
L7AE1:
    /* 7AE1  jz	@@wait */
    if (ZF) goto L7ADC;
L7AE3:
    /* 7AE3  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* kbhit(): a character from DOS if one is waiting, else 0. */
L7AE4: /* kbhit_dos */
    /* 7AE4  push	si */
    push16(SI);
L7AE5:
    /* 7AE5  push	di */
    push16(DI);
L7AE6:
    /* 7AE6  mov	ah,DOS_KBD_STATUS */
    AH = 0xB;
L7AE8:
    /* 7AE8  int	INT_DOS */
    asm_int(0x21);
L7AEA:
    /* 7AEA  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L7AEC:
    /* 7AEC  jz	short @@none */
    if (ZF) goto L7AF1;
L7AEE:
    /* 7AEE  call	_dos_getch */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7AF8), 0x7AF1)) != 0) return c;
L7AF1: /* @@none */
    /* 7AF1  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L7AF3:
    /* 7AF3  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7AF5:
    /* 7AF5  pop	di */
    DI = pop16();
L7AF6:
    /* 7AF6  pop	si */
    SI = pop16();
L7AF7:
    /* 7AF7  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7AF8: /* _dos_getch */
    /* 7AF8  push	si */
    push16(SI);
L7AF9:
    /* 7AF9  push	di */
    push16(DI);
L7AFA:
    /* 7AFA  mov	ah,DOS_GETCH */
    AH = 0x8;
L7AFC:
    /* 7AFC  int	INT_DOS */
    asm_int(0x21);
L7AFE:
    /* 7AFE  pop	di */
    DI = pop16();
L7AFF:
    /* 7AFF  pop	si */
    SI = pop16();
L7B00:
    /* 7B00  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7B01: /* _kbd_flush */
    /* 7B01  push	ds */
    push16(asm_ds);
L7B02:
    /* 7B02  push	ax */
    push16(AX);
L7B03:
    /* 7B03  push	bx */
    push16(BX);
L7B04:
    /* 7B04  mov	ax,SEG_BIOS_DATA */
    AX = 0x40;
L7B07:
    /* 7B07  mov	ds,ax */
    SET_DS(AX);
L7B09:
    /* 7B09  mov	bx,BIOS_KBD_BUF_START */
    BX = 0x80;
L7B0C:
    /* 7B0C  mov	ax,[bx] */
    AX = rw(pDS, BX);
L7B0E:
    /* 7B0E  mov	bx,BIOS_KBD_HEAD */
    BX = 0x1A;
L7B11:
    /* 7B11  mov	[bx],ax */
    ww(pDS, BX, AX);
L7B13:
    /* 7B13  mov	[bx+2],ax */
    ww(pDS, BX + 0x2, AX);
L7B16:
    /* 7B16  pop	bx */
    BX = pop16();
L7B17:
    /* 7B17  pop	ax */
    AX = pop16();
L7B18:
    /* 7B18  pop	ds */
    SET_DS(pop16());
L7B19:
    /* 7B19  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _kb_hook_set */
L7B1A: /* _kb_hook_set */
    /* 7B1A  push	bp */
    push16(BP);
L7B1B:
    /* 7B1B  mov	bp,sp */
    BP = SP;
L7B1D:
    /* 7B1D  push	ax */
    push16(AX);
L7B1E:
    /* 7B1E  push	ds */
    push16(asm_ds);
L7B1F:
    /* 7B1F  mov	ax,@code */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7B22:
    /* 7B22  mov	ds,ax */
    SET_DS(AX);
L7B24:
    /* 7B24  mov	ax,[bp+a_hook] */
    AX = rw(pSS, BP + 0x4);
L7B27:
    /* 7B27  mov	word ptr cs:kb_hook,ax */
    ww(CODE_TEXT, 0x7A73, AX);
L7B2B:
    /* 7B2B  mov	ax,[bp+a_hook+2] */
    AX = rw(pSS, BP + 0x6);
L7B2E:
    /* 7B2E  mov	word ptr cs:kb_hook+2,ax */
    ww(CODE_TEXT, 0x7A75, AX);
L7B32:
    /* 7B32  pop	ds */
    SET_DS(pop16());
L7B33:
    /* 7B33  pop	ax */
    AX = pop16();
L7B34:
    /* 7B34  pop	bp */
    BP = pop16();
L7B35:
    /* 7B35  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* Set kb_hook from DX:AX. */
L7B36: /* set_hook_regs */
    /* 7B36  push	ds */
    push16(asm_ds);
L7B37:
    /* 7B37  push	ax */
    push16(AX);
L7B38:
    /* 7B38  mov	ax,@code */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7B3B:
    /* 7B3B  mov	ds,ax */
    SET_DS(AX);
L7B3D:
    /* 7B3D  pop	ax */
    AX = pop16();
L7B3E:
    /* 7B3E  mov	word ptr cs:kb_hook,ax */
    ww(CODE_TEXT, 0x7A73, AX);
L7B42:
    /* 7B42  mov	word ptr cs:kb_hook+2,dx */
    ww(CODE_TEXT, 0x7A75, DX);
L7B47:
    /* 7B47  pop	ds */
    SET_DS(pop16());
L7B48:
    /* 7B48  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
