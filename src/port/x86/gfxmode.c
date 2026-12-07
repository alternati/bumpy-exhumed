/* gfxmode.c: replaces src/gfx/GFXMODE.ASM (GFXMODE, 01C0..07E1 of its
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

uint32_t asm_mod_GFXMODE(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x01C0: goto L01C0;
    case 0x01C1: goto L01C1;
    case 0x01C2: goto L01C2;
    case 0x01C3: goto L01C3;
    case 0x01C4: goto L01C4;
    case 0x01C5: goto L01C5;
    case 0x01C6: goto L01C6;
    case 0x01C9: goto L01C9;
    case 0x01CB: goto L01CB;
    case 0x01CE: goto L01CE;
    case 0x01D0: goto L01D0;
    case 0x01D3: goto L01D3;
    case 0x01D5: goto L01D5;
    case 0x01D6: goto L01D6;
    case 0x01DB: goto L01DB;
    case 0x01DC: goto L01DC;
    case 0x01DD: goto L01DD;
    case 0x01DE: goto L01DE;
    case 0x01DF: goto L01DF;
    case 0x01E0: goto L01E0;
    case 0x01E1: goto L01E1;
    case 0x01E2: goto L01E2;
    case 0x01E3: goto L01E3;
    case 0x01E4: goto L01E4;
    case 0x01E5: goto L01E5;
    case 0x01E6: goto L01E6;
    case 0x01E9: goto L01E9;
    case 0x01EB: goto L01EB;
    case 0x01ED: goto L01ED;
    case 0x01F1: goto L01F1;
    case 0x01F3: goto L01F3;
    case 0x01F8: goto L01F8;
    case 0x01F9: goto L01F9;
    case 0x01FA: goto L01FA;
    case 0x01FB: goto L01FB;
    case 0x01FC: goto L01FC;
    case 0x01FD: goto L01FD;
    case 0x01FE: goto L01FE;
    case 0x01FF: goto L01FF;
    case 0x0200: goto L0200;
    case 0x0201: goto L0201;
    case 0x0202: goto L0202;
    case 0x0203: goto L0203;
    case 0x0204: goto L0204;
    case 0x0208: goto L0208;
    case 0x020A: goto L020A;
    case 0x020E: goto L020E;
    case 0x0211: goto L0211;
    case 0x0213: goto L0213;
    case 0x0215: goto L0215;
    case 0x0216: goto L0216;
    case 0x0217: goto L0217;
    case 0x0218: goto L0218;
    case 0x0219: goto L0219;
    case 0x021A: goto L021A;
    case 0x021B: goto L021B;
    case 0x021C: goto L021C;
    case 0x021D: goto L021D;
    case 0x021E: goto L021E;
    case 0x021F: goto L021F;
    case 0x0220: goto L0220;
    case 0x0223: goto L0223;
    case 0x0225: goto L0225;
    case 0x0229: goto L0229;
    case 0x022C: goto L022C;
    case 0x022D: goto L022D;
    case 0x022E: goto L022E;
    case 0x022F: goto L022F;
    case 0x0230: goto L0230;
    case 0x0231: goto L0231;
    case 0x0232: goto L0232;
    case 0x0233: goto L0233;
    case 0x0234: goto L0234;
    case 0x0235: goto L0235;
    case 0x0236: goto L0236;
    case 0x0237: goto L0237;
    case 0x023A: goto L023A;
    case 0x023C: goto L023C;
    case 0x023E: goto L023E;
    case 0x0241: goto L0241;
    case 0x0243: goto L0243;
    case 0x0246: goto L0246;
    case 0x0248: goto L0248;
    case 0x024A: goto L024A;
    case 0x024B: goto L024B;
    case 0x024E: goto L024E;
    case 0x0251: goto L0251;
    case 0x0252: goto L0252;
    case 0x0254: goto L0254;
    case 0x0256: goto L0256;
    case 0x0257: goto L0257;
    case 0x025A: goto L025A;
    case 0x025C: goto L025C;
    case 0x025E: goto L025E;
    case 0x0262: goto L0262;
    case 0x0264: goto L0264;
    case 0x0268: goto L0268;
    case 0x026D: goto L026D;
    case 0x0271: goto L0271;
    case 0x0276: goto L0276;
    case 0x0278: goto L0278;
    case 0x027D: goto L027D;
    case 0x0282: goto L0282;
    case 0x0285: goto L0285;
    case 0x0287: goto L0287;
    case 0x028C: goto L028C;
    case 0x0291: goto L0291;
    case 0x0293: goto L0293;
    case 0x0296: goto L0296;
    case 0x0298: goto L0298;
    case 0x0299: goto L0299;
    case 0x029A: goto L029A;
    case 0x029F: goto L029F;
    case 0x02A2: goto L02A2;
    case 0x02A4: goto L02A4;
    case 0x02A7: goto L02A7;
    case 0x02A8: goto L02A8;
    case 0x02A9: goto L02A9;
    case 0x02AB: goto L02AB;
    case 0x02AC: goto L02AC;
    case 0x02AD: goto L02AD;
    case 0x02AE: goto L02AE;
    case 0x02AF: goto L02AF;
    case 0x02B0: goto L02B0;
    case 0x02B1: goto L02B1;
    case 0x02B2: goto L02B2;
    case 0x02B3: goto L02B3;
    case 0x02B4: goto L02B4;
    case 0x02B5: goto L02B5;
    case 0x02B6: goto L02B6;
    case 0x02B9: goto L02B9;
    case 0x02BB: goto L02BB;
    case 0x02BD: goto L02BD;
    case 0x02C1: goto L02C1;
    case 0x02C3: goto L02C3;
    case 0x02C8: goto L02C8;
    case 0x02C9: goto L02C9;
    case 0x02CA: goto L02CA;
    case 0x02CB: goto L02CB;
    case 0x02CC: goto L02CC;
    case 0x02CD: goto L02CD;
    case 0x02CE: goto L02CE;
    case 0x02CF: goto L02CF;
    case 0x02D0: goto L02D0;
    case 0x02D1: goto L02D1;
    case 0x02D2: goto L02D2;
    case 0x02D3: goto L02D3;
    case 0x02D6: goto L02D6;
    case 0x02D8: goto L02D8;
    case 0x02DB: goto L02DB;
    case 0x02DD: goto L02DD;
    case 0x02E0: goto L02E0;
    case 0x02E2: goto L02E2;
    case 0x02E5: goto L02E5;
    case 0x02E7: goto L02E7;
    case 0x02E9: goto L02E9;
    case 0x02EB: goto L02EB;
    case 0x02ED: goto L02ED;
    case 0x02EF: goto L02EF;
    case 0x02F2: goto L02F2;
    case 0x02F5: goto L02F5;
    case 0x02F7: goto L02F7;
    case 0x02FA: goto L02FA;
    case 0x02FD: goto L02FD;
    case 0x0300: goto L0300;
    case 0x0302: goto L0302;
    case 0x0304: goto L0304;
    case 0x0306: goto L0306;
    case 0x0307: goto L0307;
    case 0x0309: goto L0309;
    case 0x030B: goto L030B;
    case 0x030D: goto L030D;
    case 0x030E: goto L030E;
    case 0x0310: goto L0310;
    case 0x0313: goto L0313;
    case 0x0314: goto L0314;
    case 0x0316: goto L0316;
    case 0x0318: goto L0318;
    case 0x031D: goto L031D;
    case 0x031F: goto L031F;
    case 0x0321: goto L0321;
    case 0x0326: goto L0326;
    case 0x0328: goto L0328;
    case 0x032A: goto L032A;
    case 0x0330: goto L0330;
    case 0x0336: goto L0336;
    case 0x0338: goto L0338;
    case 0x033E: goto L033E;
    case 0x0344: goto L0344;
    case 0x0346: goto L0346;
    case 0x034B: goto L034B;
    case 0x034C: goto L034C;
    case 0x034D: goto L034D;
    case 0x034E: goto L034E;
    case 0x034F: goto L034F;
    case 0x0350: goto L0350;
    case 0x0351: goto L0351;
    case 0x0352: goto L0352;
    case 0x0353: goto L0353;
    case 0x0354: goto L0354;
    case 0x0355: goto L0355;
    case 0x0356: goto L0356;
    case 0x0359: goto L0359;
    case 0x035B: goto L035B;
    case 0x035E: goto L035E;
    case 0x0360: goto L0360;
    case 0x0363: goto L0363;
    case 0x0365: goto L0365;
    case 0x0367: goto L0367;
    case 0x036B: goto L036B;
    case 0x036E: goto L036E;
    case 0x0372: goto L0372;
    case 0x0374: goto L0374;
    case 0x0379: goto L0379;
    case 0x037C: goto L037C;
    case 0x037E: goto L037E;
    case 0x037F: goto L037F;
    case 0x0380: goto L0380;
    case 0x0381: goto L0381;
    case 0x0382: goto L0382;
    case 0x0383: goto L0383;
    case 0x0384: goto L0384;
    case 0x0385: goto L0385;
    case 0x0386: goto L0386;
    case 0x0387: goto L0387;
    case 0x0388: goto L0388;
    case 0x0389: goto L0389;
    case 0x038C: goto L038C;
    case 0x038E: goto L038E;
    case 0x0390: goto L0390;
    case 0x0392: goto L0392;
    case 0x0395: goto L0395;
    case 0x0398: goto L0398;
    case 0x039B: goto L039B;
    case 0x039D: goto L039D;
    case 0x03A0: goto L03A0;
    case 0x03A3: goto L03A3;
    case 0x03A5: goto L03A5;
    case 0x03A6: goto L03A6;
    case 0x03A7: goto L03A7;
    case 0x03A8: goto L03A8;
    case 0x03A9: goto L03A9;
    case 0x03AB: goto L03AB;
    case 0x03AE: goto L03AE;
    case 0x03AF: goto L03AF;
    case 0x03B1: goto L03B1;
    case 0x03B3: goto L03B3;
    case 0x03B5: goto L03B5;
    case 0x03B7: goto L03B7;
    case 0x03B8: goto L03B8;
    case 0x03BA: goto L03BA;
    case 0x03BC: goto L03BC;
    case 0x03C0: goto L03C0;
    case 0x03C2: goto L03C2;
    case 0x03C4: goto L03C4;
    case 0x03C6: goto L03C6;
    case 0x03C8: goto L03C8;
    case 0x03CC: goto L03CC;
    case 0x03D0: goto L03D0;
    case 0x03D2: goto L03D2;
    case 0x03D6: goto L03D6;
    case 0x03D9: goto L03D9;
    case 0x03DB: goto L03DB;
    case 0x03DF: goto L03DF;
    case 0x03E0: goto L03E0;
    case 0x03E2: goto L03E2;
    case 0x03E4: goto L03E4;
    case 0x03E6: goto L03E6;
    case 0x03E8: goto L03E8;
    case 0x03E9: goto L03E9;
    case 0x03EB: goto L03EB;
    case 0x03EF: goto L03EF;
    case 0x03F0: goto L03F0;
    case 0x03F2: goto L03F2;
    case 0x03F4: goto L03F4;
    case 0x03F6: goto L03F6;
    case 0x03F8: goto L03F8;
    case 0x03F9: goto L03F9;
    case 0x03FC: goto L03FC;
    case 0x03FF: goto L03FF;
    case 0x0403: goto L0403;
    case 0x0404: goto L0404;
    case 0x0406: goto L0406;
    case 0x0408: goto L0408;
    case 0x040A: goto L040A;
    case 0x040C: goto L040C;
    case 0x040D: goto L040D;
    case 0x0410: goto L0410;
    case 0x0414: goto L0414;
    case 0x0415: goto L0415;
    case 0x0417: goto L0417;
    case 0x0419: goto L0419;
    case 0x041B: goto L041B;
    case 0x041D: goto L041D;
    case 0x041E: goto L041E;
    case 0x0421: goto L0421;
    case 0x0422: goto L0422;
    case 0x0423: goto L0423;
    case 0x0424: goto L0424;
    case 0x0425: goto L0425;
    case 0x0426: goto L0426;
    case 0x0427: goto L0427;
    case 0x042B: goto L042B;
    case 0x042C: goto L042C;
    case 0x042E: goto L042E;
    case 0x0430: goto L0430;
    case 0x0432: goto L0432;
    case 0x0434: goto L0434;
    case 0x0435: goto L0435;
    case 0x043B: goto L043B;
    case 0x043D: goto L043D;
    case 0x043E: goto L043E;
    case 0x0444: goto L0444;
    case 0x0447: goto L0447;
    case 0x044A: goto L044A;
    case 0x044F: goto L044F;
    case 0x0451: goto L0451;
    case 0x0455: goto L0455;
    case 0x0456: goto L0456;
    case 0x0458: goto L0458;
    case 0x045A: goto L045A;
    case 0x045C: goto L045C;
    case 0x045E: goto L045E;
    case 0x045F: goto L045F;
    case 0x0462: goto L0462;
    case 0x0466: goto L0466;
    case 0x0467: goto L0467;
    case 0x0469: goto L0469;
    case 0x046B: goto L046B;
    case 0x046D: goto L046D;
    case 0x046F: goto L046F;
    case 0x0470: goto L0470;
    case 0x0476: goto L0476;
    case 0x0478: goto L0478;
    case 0x0479: goto L0479;
    case 0x047F: goto L047F;
    case 0x0482: goto L0482;
    case 0x0485: goto L0485;
    case 0x048A: goto L048A;
    case 0x048C: goto L048C;
    case 0x0490: goto L0490;
    case 0x0491: goto L0491;
    case 0x0493: goto L0493;
    case 0x0495: goto L0495;
    case 0x0497: goto L0497;
    case 0x0499: goto L0499;
    case 0x049A: goto L049A;
    case 0x049D: goto L049D;
    case 0x04A1: goto L04A1;
    case 0x04A2: goto L04A2;
    case 0x04A4: goto L04A4;
    case 0x04A6: goto L04A6;
    case 0x04A8: goto L04A8;
    case 0x04AA: goto L04AA;
    case 0x04AB: goto L04AB;
    case 0x04AE: goto L04AE;
    case 0x04B1: goto L04B1;
    case 0x04B5: goto L04B5;
    case 0x04B6: goto L04B6;
    case 0x04B8: goto L04B8;
    case 0x04BA: goto L04BA;
    case 0x04BC: goto L04BC;
    case 0x04BE: goto L04BE;
    case 0x04BF: goto L04BF;
    case 0x04C5: goto L04C5;
    case 0x04C7: goto L04C7;
    case 0x04CB: goto L04CB;
    case 0x04D1: goto L04D1;
    case 0x04D4: goto L04D4;
    case 0x04D7: goto L04D7;
    case 0x04DC: goto L04DC;
    case 0x04DE: goto L04DE;
    case 0x04E2: goto L04E2;
    case 0x04E3: goto L04E3;
    case 0x04E5: goto L04E5;
    case 0x04E7: goto L04E7;
    case 0x04E9: goto L04E9;
    case 0x04EB: goto L04EB;
    case 0x04EC: goto L04EC;
    case 0x04EF: goto L04EF;
    case 0x04F3: goto L04F3;
    case 0x04F4: goto L04F4;
    case 0x04F6: goto L04F6;
    case 0x04F8: goto L04F8;
    case 0x04FA: goto L04FA;
    case 0x04FC: goto L04FC;
    case 0x04FD: goto L04FD;
    case 0x0500: goto L0500;
    case 0x0503: goto L0503;
    case 0x0508: goto L0508;
    case 0x050A: goto L050A;
    case 0x050E: goto L050E;
    case 0x050F: goto L050F;
    case 0x0511: goto L0511;
    case 0x0513: goto L0513;
    case 0x0515: goto L0515;
    case 0x0517: goto L0517;
    case 0x0518: goto L0518;
    case 0x051B: goto L051B;
    case 0x051F: goto L051F;
    case 0x0520: goto L0520;
    case 0x0522: goto L0522;
    case 0x0524: goto L0524;
    case 0x0526: goto L0526;
    case 0x0528: goto L0528;
    case 0x0529: goto L0529;
    case 0x052C: goto L052C;
    case 0x052D: goto L052D;
    case 0x052E: goto L052E;
    case 0x052F: goto L052F;
    case 0x0530: goto L0530;
    case 0x0531: goto L0531;
    case 0x0532: goto L0532;
    case 0x0534: goto L0534;
    case 0x0539: goto L0539;
    case 0x053B: goto L053B;
    case 0x053E: goto L053E;
    case 0x0542: goto L0542;
    case 0x0546: goto L0546;
    case 0x0548: goto L0548;
    case 0x054D: goto L054D;
    case 0x054F: goto L054F;
    case 0x0552: goto L0552;
    case 0x0554: goto L0554;
    case 0x0556: goto L0556;
    case 0x055B: goto L055B;
    case 0x055D: goto L055D;
    case 0x0561: goto L0561;
    case 0x0563: goto L0563;
    case 0x0564: goto L0564;
    case 0x0566: goto L0566;
    case 0x0568: goto L0568;
    case 0x056A: goto L056A;
    case 0x056B: goto L056B;
    case 0x0570: goto L0570;
    case 0x0571: goto L0571;
    case 0x0573: goto L0573;
    case 0x0575: goto L0575;
    case 0x0576: goto L0576;
    case 0x0577: goto L0577;
    case 0x057A: goto L057A;
    case 0x057C: goto L057C;
    case 0x057F: goto L057F;
    case 0x0583: goto L0583;
    case 0x0587: goto L0587;
    case 0x0589: goto L0589;
    case 0x058E: goto L058E;
    case 0x0590: goto L0590;
    case 0x0594: goto L0594;
    case 0x0596: goto L0596;
    case 0x0598: goto L0598;
    case 0x059D: goto L059D;
    case 0x059E: goto L059E;
    case 0x05A0: goto L05A0;
    case 0x05A4: goto L05A4;
    case 0x05A5: goto L05A5;
    case 0x05A7: goto L05A7;
    case 0x05AC: goto L05AC;
    case 0x05AE: goto L05AE;
    case 0x05B0: goto L05B0;
    case 0x05B1: goto L05B1;
    case 0x05B2: goto L05B2;
    case 0x05B3: goto L05B3;
    case 0x05B4: goto L05B4;
    case 0x05B5: goto L05B5;
    case 0x05B6: goto L05B6;
    case 0x05B8: goto L05B8;
    case 0x05BA: goto L05BA;
    case 0x05BC: goto L05BC;
    case 0x05BE: goto L05BE;
    case 0x05C0: goto L05C0;
    case 0x05C2: goto L05C2;
    case 0x05C4: goto L05C4;
    case 0x05C6: goto L05C6;
    case 0x05C8: goto L05C8;
    case 0x05CA: goto L05CA;
    case 0x05CC: goto L05CC;
    case 0x05CD: goto L05CD;
    case 0x05CE: goto L05CE;
    case 0x05CF: goto L05CF;
    case 0x05D1: goto L05D1;
    case 0x05D4: goto L05D4;
    case 0x05D6: goto L05D6;
    case 0x05D8: goto L05D8;
    case 0x05DA: goto L05DA;
    case 0x05DD: goto L05DD;
    case 0x05DF: goto L05DF;
    case 0x05E1: goto L05E1;
    case 0x05E3: goto L05E3;
    case 0x05E6: goto L05E6;
    case 0x05E8: goto L05E8;
    case 0x05EA: goto L05EA;
    case 0x05EC: goto L05EC;
    case 0x05EF: goto L05EF;
    case 0x05F1: goto L05F1;
    case 0x05F3: goto L05F3;
    case 0x05F5: goto L05F5;
    case 0x05F7: goto L05F7;
    case 0x05F9: goto L05F9;
    case 0x05FB: goto L05FB;
    case 0x05FD: goto L05FD;
    case 0x05FF: goto L05FF;
    case 0x0601: goto L0601;
    case 0x0603: goto L0603;
    case 0x0604: goto L0604;
    case 0x0605: goto L0605;
    case 0x0606: goto L0606;
    case 0x0609: goto L0609;
    case 0x060B: goto L060B;
    case 0x060D: goto L060D;
    case 0x060F: goto L060F;
    case 0x0612: goto L0612;
    case 0x0614: goto L0614;
    case 0x0617: goto L0617;
    case 0x061A: goto L061A;
    case 0x061D: goto L061D;
    case 0x061F: goto L061F;
    case 0x0620: goto L0620;
    case 0x0623: goto L0623;
    case 0x0625: goto L0625;
    case 0x0627: goto L0627;
    case 0x0629: goto L0629;
    case 0x062C: goto L062C;
    case 0x062E: goto L062E;
    case 0x0631: goto L0631;
    case 0x0634: goto L0634;
    case 0x0635: goto L0635;
    case 0x0638: goto L0638;
    case 0x063A: goto L063A;
    case 0x063F: goto L063F;
    case 0x0641: goto L0641;
    case 0x0644: goto L0644;
    case 0x0645: goto L0645;
    case 0x0648: goto L0648;
    case 0x064A: goto L064A;
    case 0x064B: goto L064B;
    case 0x064C: goto L064C;
    case 0x064D: goto L064D;
    case 0x0650: goto L0650;
    case 0x0653: goto L0653;
    case 0x0654: goto L0654;
    case 0x0655: goto L0655;
    case 0x0657: goto L0657;
    case 0x065A: goto L065A;
    case 0x065C: goto L065C;
    case 0x065D: goto L065D;
    case 0x065E: goto L065E;
    case 0x065F: goto L065F;
    case 0x0660: goto L0660;
    case 0x0661: goto L0661;
    case 0x0662: goto L0662;
    case 0x0665: goto L0665;
    case 0x0667: goto L0667;
    case 0x066A: goto L066A;
    case 0x066C: goto L066C;
    case 0x066F: goto L066F;
    case 0x0671: goto L0671;
    case 0x0674: goto L0674;
    case 0x0676: goto L0676;
    case 0x0677: goto L0677;
    case 0x067A: goto L067A;
    case 0x067C: goto L067C;
    case 0x067F: goto L067F;
    case 0x0681: goto L0681;
    case 0x0684: goto L0684;
    case 0x0687: goto L0687;
    case 0x0689: goto L0689;
    case 0x068A: goto L068A;
    case 0x068B: goto L068B;
    case 0x068E: goto L068E;
    case 0x0691: goto L0691;
    case 0x0692: goto L0692;
    case 0x0696: goto L0696;
    case 0x0697: goto L0697;
    case 0x069B: goto L069B;
    case 0x069C: goto L069C;
    case 0x069F: goto L069F;
    case 0x06A1: goto L06A1;
    case 0x06A2: goto L06A2;
    case 0x06A4: goto L06A4;
    case 0x06A5: goto L06A5;
    case 0x06A6: goto L06A6;
    case 0x06A9: goto L06A9;
    case 0x06AC: goto L06AC;
    case 0x06AD: goto L06AD;
    case 0x06B1: goto L06B1;
    case 0x06B2: goto L06B2;
    case 0x06B6: goto L06B6;
    case 0x06B7: goto L06B7;
    case 0x06BA: goto L06BA;
    case 0x06BC: goto L06BC;
    case 0x06BD: goto L06BD;
    case 0x06BE: goto L06BE;
    case 0x06BF: goto L06BF;
    case 0x06C0: goto L06C0;
    case 0x06C1: goto L06C1;
    case 0x06C2: goto L06C2;
    case 0x06C5: goto L06C5;
    case 0x06C7: goto L06C7;
    case 0x06C8: goto L06C8;
    case 0x06C9: goto L06C9;
    case 0x06CA: goto L06CA;
    case 0x06CC: goto L06CC;
    case 0x06CE: goto L06CE;
    case 0x06CF: goto L06CF;
    case 0x06D0: goto L06D0;
    case 0x06D2: goto L06D2;
    case 0x06D4: goto L06D4;
    case 0x06D7: goto L06D7;
    case 0x06DA: goto L06DA;
    case 0x06DD: goto L06DD;
    case 0x06DE: goto L06DE;
    case 0x06DF: goto L06DF;
    case 0x06E0: goto L06E0;
    default: asm_bad_entry("GFXMODE.ASM", entry);
    }
L01C0: /* _gfx_nop_far */
    /* 01C0  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L01C1: /* _rect_queue_clear_far */
    /* 01C1  push	di */
    push16(DI);
L01C2:
    /* 01C2  push	si */
    push16(SI);
L01C3:
    /* 01C3  push	bp */
    push16(BP);
L01C4:
    /* 01C4  push	ds */
    push16(asm_ds);
L01C5:
    /* 01C5  push	es */
    push16(asm_es);
L01C6:
    /* 01C6  cmp	bx,0 */
    sub16(BX, 0x0, 0);
L01C9:
    /* 01C9  je	short rqclr_done */
    if (ZF) goto L01DB;
L01CB:
    /* 01CB  cmp	bx,1 */
    sub16(BX, 0x1, 0);
L01CE:
    /* 01CE  jg	short rqclr_done */
    if (!ZF && SF == OF) goto L01DB;
L01D0:
    /* 01D0  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L01D3:
    /* 01D3  mov	ds,ax */
    SET_DS(AX);
L01D5:
    /* 01D5  dec	bx */
    BX = dec16(BX);
L01D6:
    /* 01D6  mov	byte ptr [bx+_rect_queue_cnt],0 */
    wb(pDS, BX + 0x5310, 0x0);
L01DB: /* rqclr_done */
    /* 01DB  pop	es */
    SET_ES(pop16());
L01DC:
    /* 01DC  pop	ds */
    SET_DS(pop16());
L01DD:
    /* 01DD  pop	bp */
    BP = pop16();
L01DE:
    /* 01DE  pop	si */
    SI = pop16();
L01DF:
    /* 01DF  pop	di */
    DI = pop16();
L01E0:
    /* 01E0  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L01E1: /* _palette_store_far */
    /* 01E1  push	di */
    push16(DI);
L01E2:
    /* 01E2  push	si */
    push16(SI);
L01E3:
    /* 01E3  push	bp */
    push16(BP);
L01E4:
    /* 01E4  push	ds */
    push16(asm_ds);
L01E5:
    /* 01E5  push	es */
    push16(asm_es);
L01E6:
    /* 01E6  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L01E9:
    /* 01E9  mov	ds,bp */
    SET_DS(BP);
L01EB:
    /* 01EB  mov	es,bp */
    SET_ES(BP);
L01ED:
    /* 01ED  mov	bp,ds:_video_mode */
    BP = rw(pDS, 0x541D);
L01F1:
    /* 01F1  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L01F3:
    /* 01F3  call	word ptr ds:[bp+_pal_store_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BP + 0x5435)), 0x01F8)) != 0) return c;
L01F8:
    /* 01F8  pop	es */
    SET_ES(pop16());
L01F9:
    /* 01F9  pop	ds */
    SET_DS(pop16());
L01FA:
    /* 01FA  pop	bp */
    BP = pop16();
L01FB:
    /* 01FB  pop	si */
    SI = pop16();
L01FC:
    /* 01FC  pop	di */
    DI = pop16();
L01FD:
    /* 01FD  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L01FE:
    /* 01FE  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L01FF: /* _gfx_mode_set_far */
    /* 01FF  push	di */
    push16(DI);
L0200:
    /* 0200  push	si */
    push16(SI);
L0201:
    /* 0201  push	bp */
    push16(BP);
L0202:
    /* 0202  push	ds */
    push16(asm_ds);
L0203:
    /* 0203  push	es */
    push16(asm_es);
L0204:
    /* 0204  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L0208:
    /* 0208  shl	bx,1 */
    BX = shl16(BX, 1);
L020A:
    /* 020A  jmp	word ptr [bx+_mode_set_jt] */
    return ASM_JMP(0x0AB9, rw(pDS, BX + 0x545D));
L020E: /* mode_set_cga */
    /* 020E  mov	ax,VID_MODE_EGA320 */
    AX = 0xD;
L0211:
    /* 0211  int	INT_VIDEO */
    asm_int(0x10);
L0213:
    /* 0213  jmp	short modeset_done */
    goto L0215;
L0215: /* modeset_done */
    /* 0215  pop	es */
    SET_ES(pop16());
L0216:
    /* 0216  pop	ds */
    SET_DS(pop16());
L0217:
    /* 0217  pop	bp */
    BP = pop16();
L0218:
    /* 0218  pop	si */
    SI = pop16();
L0219:
    /* 0219  pop	di */
    DI = pop16();
L021A:
    /* 021A  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L021B: /* _palette_table_set_far */
    /* 021B  push	di */
    push16(DI);
L021C:
    /* 021C  push	si */
    push16(SI);
L021D:
    /* 021D  push	bp */
    push16(BP);
L021E:
    /* 021E  push	ds */
    push16(asm_ds);
L021F:
    /* 021F  push	es */
    push16(asm_es);
L0220:
    /* 0220  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0223:
    /* 0223  mov	ds,bx */
    SET_DS(BX);
L0225:
    /* 0225  mov	ds:_palette_table_seg,dx */
    ww(pDS, 0x5313, DX);
L0229:
    /* 0229  mov	ds:_palette_table,ax */
    ww(pDS, 0x5311, AX);
L022C:
    /* 022C  pop	es */
    SET_ES(pop16());
L022D:
    /* 022D  pop	ds */
    SET_DS(pop16());
L022E:
    /* 022E  pop	bp */
    BP = pop16();
L022F:
    /* 022F  pop	si */
    SI = pop16();
L0230:
    /* 0230  pop	di */
    DI = pop16();
L0231:
    /* 0231  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0232: /* _screen_pages_init_far */
    /* 0232  push	di */
    push16(DI);
L0233:
    /* 0233  push	si */
    push16(SI);
L0234:
    /* 0234  push	bp */
    push16(BP);
L0235:
    /* 0235  push	ds */
    push16(asm_ds);
L0236:
    /* 0236  push	es */
    push16(asm_es);
L0237:
    /* 0237  cmp	cl,0 */
    sub8(CL, 0x0, 0);
L023A:
    /* 023A  jne	short pginit_chk_max */
    if (!ZF) goto L023E;
L023C:
    /* 023C  jmp	short pginit_done */
    goto L02AB;
L023E: /* pginit_chk_max */
    /* 023E  cmp	cl,2 */
    sub8(CL, 0x2, 0);
L0241:
    /* 0241  jg	short pginit_done */
    if (!ZF && SF == OF) goto L02AB;
L0243:
    /* 0243  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0246:
    /* 0246  mov	ds,ax */
    SET_DS(AX);
L0248:
    /* 0248  mov	es,ax */
    SET_ES(AX);
L024A:
    /* 024A  push	cx */
    push16(CX);
L024B:
    /* 024B  mov	di,offset DGROUP:_rect_queue_cnt */
    DI = 0x5310;
L024E:
    /* 024E  mov	cx,1 */
    CX = 0x1;
L0251:
    /* 0251  cld */
    DF = 0;
L0252:
    /* 0252  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L0254:
    /* 0254  rep	stosb */
    while (CX) { wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1)); CX--; }
L0256:
    /* 0256  pop	cx */
    CX = pop16();
L0257:
    /* 0257  mov	si,offset DGROUP:_screen_pages */
    SI = 0x5415;
L025A:
    /* 025A  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L025C:
    /* 025C  dec	cl */
    CL = (uint8_t)(CL - 1);
L025E:
    /* 025E  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L0262:
    /* 0262  shl	bx,1 */
    BX = shl16(BX, 1);
L0264:
    /* 0264  jmp	word ptr [bx+_page_init_jt] */
    return ASM_JMP(0x0AB9, rw(pDS, BX + 0x5469));

    /* 0268h, modes 0, 1, 2, 5: page 0 = A000:0000, page 1 = A200:0000 (A400:0000 in mode 5) */
L0268: /* page_init_cga */
    /* 0268  mov	word ptr [si+2],SEG_VIDEO */
    ww(pDS, SI + 0x2, 0xA000);
L026D:
    /* 026D  mov	word ptr [si],0 */
    ww(pDS, SI, 0x0);
L0271:
    /* 0271  cmp	word ptr ds:_video_mode,VMODE_VGA256 */
    sub16(rw(pDS, 0x541D), 0x5, 0);
L0276:
    /* 0276  jne	short pginit_page1_a200 */
    if (!ZF) goto L0287;
L0278:
    /* 0278  mov	word ptr [si+6],SEG_VIDEO_PAGE1_256 */
    ww(pDS, SI + 0x6, 0xA400);
L027D:
    /* 027D  mov	word ptr [si+4],0 */
    ww(pDS, SI + 0x4, 0x0);
L0282:
    /* 0282  call	palofs_mode5_nop */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05CE), 0x0285)) != 0) return c;
L0285:
    /* 0285  jmp	short pginit_done */
    goto L02AB;
L0287: /* pginit_page1_a200 */
    /* 0287  mov	word ptr [si+6],SEG_VIDEO_PAGE1 */
    ww(pDS, SI + 0x6, 0xA200);
L028C:
    /* 028C  mov	word ptr [si+4],0 */
    ww(pDS, SI + 0x4, 0x0);
L0291:
    /* 0291  jmp	short pginit_done */
    goto L02AB;

    /* 0293h, modes 3, 4: CL - 1 pages are allocated with _dosmem_alloc_far (DX:AX = the block) */
L0293: /* page_init_tandy */
    /* 0293  cmp	cl,1 */
    sub8(CL, 0x1, 0);
L0296:
    /* 0296  jl	short pginit_done */
    if (SF != OF) goto L02AB;
L0298: /* pginit_alloc_next */
    /* 0298  push	ax */
    push16(AX);
L0299:
    /* 0299  push	dx */
    push16(DX);
L029A:
    /* 029A  call	far ptr _dosmem_alloc_far */
    if ((c = asm_callf(ASM_JMP(0x0CD5, 0x0000), 0x0AB9 + PORT_LOAD_SEG, 0x029F)) != 0) return c;
L029F:
    /* 029F  mov	[si+2],dx */
    ww(pDS, SI + 0x2, DX);
L02A2:
    /* 02A2  mov	[si],ax */
    ww(pDS, SI, AX);
L02A4:
    /* 02A4  add	si,4 */
    SI = add16(SI, 0x4, 0);
L02A7:
    /* 02A7  pop	dx */
    DX = pop16();
L02A8:
    /* 02A8  pop	ax */
    AX = pop16();
L02A9:
    /* 02A9  loop	pginit_alloc_next */
    if (--CX) goto L0298;
L02AB: /* pginit_done */
    /* 02AB  pop	es */
    SET_ES(pop16());
L02AC:
    /* 02AC  pop	ds */
    SET_DS(pop16());
L02AD:
    /* 02AD  pop	bp */
    BP = pop16();
L02AE:
    /* 02AE  pop	si */
    SI = pop16();
L02AF:
    /* 02AF  pop	di */
    DI = pop16();
L02B0:
    /* 02B0  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L02B1: /* _palette_apply_far */
    /* 02B1  push	di */
    push16(DI);
L02B2:
    /* 02B2  push	si */
    push16(SI);
L02B3:
    /* 02B3  push	bp */
    push16(BP);
L02B4:
    /* 02B4  push	ds */
    push16(asm_ds);
L02B5:
    /* 02B5  push	es */
    push16(asm_es);
L02B6:
    /* 02B6  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L02B9:
    /* 02B9  mov	ds,ax */
    SET_DS(AX);
L02BB:
    /* 02BB  mov	es,ax */
    SET_ES(AX);
L02BD:
    /* 02BD  mov	bp,ds:_video_mode */
    BP = rw(pDS, 0x541D);
L02C1:
    /* 02C1  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L02C3:
    /* 02C3  call	word ptr ds:[bp+_pal_show_jt] */
    if ((c = asm_call(ASM_JMP(0x0AB9, rw(pDS, BP + 0x5441)), 0x02C8)) != 0) return c;
L02C8:
    /* 02C8  pop	es */
    SET_ES(pop16());
L02C9:
    /* 02C9  pop	ds */
    SET_DS(pop16());
L02CA:
    /* 02CA  pop	bp */
    BP = pop16();
L02CB:
    /* 02CB  pop	si */
    SI = pop16();
L02CC:
    /* 02CC  pop	di */
    DI = pop16();
L02CD:
    /* 02CD  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L02CE: /* _video_menu_far */
    /* 02CE  push	di */
    push16(DI);
L02CF:
    /* 02CF  push	si */
    push16(SI);
L02D0:
    /* 02D0  push	bp */
    push16(BP);
L02D1:
    /* 02D1  push	ds */
    push16(asm_ds);
L02D2:
    /* 02D2  push	es */
    push16(asm_es);
L02D3:
    /* 02D3  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L02D6:
    /* 02D6  mov	ds,ax */
    SET_DS(AX);
L02D8:
    /* 02D8  mov	ax,VID_MODE_TEXT80 */
    AX = 0x2;
L02DB:
    /* 02DB  int	INT_VIDEO */
    asm_int(0x10);
L02DD:
    /* 02DD  mov	si,offset DGROUP:_menu_title_str */
    SI = 0x529C;
L02E0:
    /* 02E0  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L02E2:
    /* 02E2  mov	dx,101h */
    DX = 0x101;
L02E5:
    /* 02E5  mov	ah,VID_SET_CURSOR */
    AH = 0x2;
L02E7:
    /* 02E7  int	INT_VIDEO */
    asm_int(0x10);
L02E9:
    /* 02E9  mov	ah,DOS_PRINT_STRING */
    AH = 0x9;
L02EB:
    /* 02EB  mov	dx,si */
    DX = SI;
L02ED:
    /* 02ED  int	INT_DOS */
    asm_int(0x21);
L02EF:
    /* 02EF  mov	si,offset DGROUP:_menu_mode_strs */
    SI = 0x52B4;
L02F2:
    /* 02F2  mov	di,offset DGROUP:_mode_avail */
    DI = 0x548B;
L02F5:
    /* 02F5  mov	bh,0 */
    BH = 0x0;
L02F7:
    /* 02F7  mov	cx,MENU_MODE_COUNT */
    CX = 0x6;
L02FA:
    /* 02FA  mov	dx,0A21h */
    DX = 0xA21;
L02FD: /* menu_line_loop */
    /* 02FD  cmp	byte ptr [di],1 */
    sub8(rb(pDS, DI), 0x1, 0);
L0300:
    /* 0300  jne	short menu_line_next */
    if (!ZF) goto L0310;
L0302:
    /* 0302  mov	ah,VID_SET_CURSOR */
    AH = 0x2;
L0304:
    /* 0304  int	INT_VIDEO */
    asm_int(0x10);
L0306:
    /* 0306  push	dx */
    push16(DX);
L0307:
    /* 0307  mov	ah,DOS_PRINT_STRING */
    AH = 0x9;
L0309:
    /* 0309  mov	dx,si */
    DX = SI;
L030B:
    /* 030B  int	INT_DOS */
    asm_int(0x21);
L030D:
    /* 030D  pop	dx */
    DX = pop16();
L030E:
    /* 030E  inc	dh */
    DH = (uint8_t)(DH + 1);
L0310: /* menu_line_next */
    /* 0310  add	si,MENU_LINE_SIZE */
    SI = (uint16_t)(SI + 0xF);
L0313:
    /* 0313  inc	di */
    DI = (uint16_t)(DI + 1);
L0314:
    /* 0314  loop	menu_line_loop */
    if (--CX) goto L02FD;
L0316: /* menu_key_wait */
    /* 0316  mov	al,SCAN_F2 */
    AL = 0x3C;
L0318:
    /* 0318  call	far ptr _key_test_retf */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x7BFA), 0x0AB9 + PORT_LOAD_SEG, 0x031D)) != 0) return c;
L031D:
    /* 031D  jne	short menu_pick_ega */
    if (!ZF) goto L032A;
L031F:
    /* 031F  mov	al,SCAN_F3 */
    AL = 0x3D;
L0321:
    /* 0321  call	far ptr _key_test_retf */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x7BFA), 0x0AB9 + PORT_LOAD_SEG, 0x0326)) != 0) return c;
L0326:
    /* 0326  jne	short menu_pick_vga */
    if (!ZF) goto L0338;
L0328:
    /* 0328  jmp	menu_key_wait */
    goto L0316;
L032A: /* menu_pick_ega */
    /* 032A  mov	word ptr ds:_video_mode,VMODE_EGA */
    ww(pDS, 0x541D, 0x1);
L0330:
    /* 0330  mov	word ptr ds:_g_530E,40h */
    ww(pDS, 0x530E, 0x40);
L0336:
    /* 0336  jmp	short menu_done */
    goto L034B;
L0338: /* menu_pick_vga */
    /* 0338  mov	word ptr ds:_video_mode,VMODE_VGA */
    ww(pDS, 0x541D, 0x2);
L033E:
    /* 033E  mov	word ptr ds:_g_530E,40h */
    ww(pDS, 0x530E, 0x40);
L0344:
    /* 0344  jmp	short menu_done */
    goto L034B;
L0346:
    /* 0346  call	far ptr _kbd_flush_retf */
    if ((c = asm_callf(ASM_JMP(0x0000, 0x7BFE), 0x0AB9 + PORT_LOAD_SEG, 0x034B)) != 0) return c;
L034B: /* menu_done */
    /* 034B  pop	es */
    SET_ES(pop16());
L034C:
    /* 034C  pop	ds */
    SET_DS(pop16());
L034D:
    /* 034D  pop	bp */
    BP = pop16();
L034E:
    /* 034E  pop	si */
    SI = pop16();
L034F:
    /* 034F  pop	di */
    DI = pop16();
L0350:
    /* 0350  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0351: /* _page_flip_far */
    /* 0351  push	di */
    push16(DI);
L0352:
    /* 0352  push	si */
    push16(SI);
L0353:
    /* 0353  push	bp */
    push16(BP);
L0354:
    /* 0354  push	ds */
    push16(asm_ds);
L0355:
    /* 0355  push	es */
    push16(asm_es);
L0356:
    /* 0356  cmp	bx,0 */
    sub16(BX, 0x0, 0);
L0359:
    /* 0359  je	short pgflip_done */
    if (ZF) goto L037E;
L035B:
    /* 035B  cmp	bx,1 */
    sub16(BX, 0x1, 0);
L035E:
    /* 035E  jg	short pgflip_done */
    if (!ZF && SF == OF) goto L037E;
L0360:
    /* 0360  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0363:
    /* 0363  mov	ds,ax */
    SET_DS(AX);
L0365:
    /* 0365  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L0367:
    /* 0367  xchg	cl,byte ptr [bx+_g_530F] */
    { uint8_t t_ = rb(pDS, BX + 0x530F);
    wb(pDS, BX + 0x530F, CL);
    CL = t_; }
L036B:
    /* 036B  mov	si,offset DGROUP:_screen_pages */
    SI = 0x5415;
L036E:
    /* 036E  mov	bp,ds:_video_mode */
    BP = rw(pDS, 0x541D);
L0372:
    /* 0372  shl	bp,1 */
    BP = shl16(BP, 1);
L0374:
    /* 0374  jmp	word ptr ds:[bp+_page_flip_jt] */
    return ASM_JMP(0x0AB9, rw(pDS, BP + 0x5475));
L0379: /* page_flip_cga */
    /* 0379  call	near ptr _page_flip_crtc */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x06C1), 0x037C)) != 0) return c;
L037C:
    /* 037C  jmp	short pgflip_done */
    goto L037E;
L037E: /* pgflip_done */
    /* 037E  pop	es */
    SET_ES(pop16());
L037F:
    /* 037F  pop	ds */
    SET_DS(pop16());
L0380:
    /* 0380  pop	bp */
    BP = pop16();
L0381:
    /* 0381  pop	si */
    SI = pop16();
L0382:
    /* 0382  pop	di */
    DI = pop16();
L0383:
    /* 0383  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0384: /* _rect_queue_add_far */
    /* 0384  push	di */
    push16(DI);
L0385:
    /* 0385  push	si */
    push16(SI);
L0386:
    /* 0386  push	bp */
    push16(BP);
L0387:
    /* 0387  push	ds */
    push16(asm_ds);
L0388:
    /* 0388  push	es */
    push16(asm_es);
L0389:
    /* 0389  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L038C:
    /* 038C  mov	ds,bx */
    SET_DS(BX);
L038E:
    /* 038E  mov	es,dx */
    SET_ES(DX);
L0390:
    /* 0390  mov	di,ax */
    DI = AX;
L0392:
    /* 0392  mov	si,offset DGROUP:_rect_queue */
    SI = 0x5315;
L0395:
    /* 0395  mov	bx,es:[di] */
    BX = rw(pES, DI);
L0398:
    /* 0398  cmp	bx,0 */
    sub16(BX, 0x0, 0);
L039B:
    /* 039B  jne $+5 */
    if (!ZF) goto L03A0;
L039D:
    /* 039D  jmp	rqadd_done */
    goto L0421;
L03A0: /* rqadd_page_max */
    /* 03A0  cmp	bx,1 */
    sub16(BX, 0x1, 0);
L03A3:
    /* 03A3  jg	rqadd_done */
    if (!ZF && SF == OF) goto L0421;
L03A5:
    /* 03A5  nop */
    ;
L03A6:
    /* 03A6  nop */
    ;
L03A7:
    /* 03A7  nop */
    ;
L03A8:
    /* 03A8  dec	bx */
    BX = (uint16_t)(BX - 1);
L03A9:
    /* 03A9  mov	ax,bx */
    AX = BX;
L03AB:
    /* 03AB  mov	dx,100h */
    DX = 0x100;
L03AE:
    /* 03AE  push	dx */
    push16(DX);
L03AF: /* rqadd_base_shl */
    /* 03AF  shr	dx,1 */
    DX = shr16(DX, 1);
L03B1:
    /* 03B1  je	short rqadd_base_done */
    if (ZF) goto L03B7;
L03B3:
    /* 03B3  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03B5:
    /* 03B5  jmp	rqadd_base_shl */
    goto L03AF;
L03B7: /* rqadd_base_done */
    /* 03B7  pop	dx */
    DX = pop16();
L03B8:
    /* 03B8  add	si,ax */
    SI = (uint16_t)(SI + AX);
L03BA:
    /* 03BA  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L03BC:
    /* 03BC  mov	al,byte ptr [bx+_rect_queue_cnt] */
    AL = rb(pDS, BX + 0x5310);
L03C0:
    /* 03C0  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03C2:
    /* 03C2  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03C4:
    /* 03C4  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03C6:
    /* 03C6  add	si,ax */
    SI = (uint16_t)(SI + AX);
L03C8:
    /* 03C8  inc	byte ptr [bx+_rect_queue_cnt] */
    wb(pDS, BX + 0x5310, (uint8_t)(rb(pDS, BX + 0x5310) + 1));
L03CC:
    /* 03CC  mov	bx,ds:_video_mode */
    BX = rw(pDS, 0x541D);
L03D0:
    /* 03D0  shl	bx,1 */
    BX = shl16(BX, 1);
L03D2:
    /* 03D2  jmp	word ptr [bx+_rect_xshift_jt] */
    return ASM_JMP(0x0AB9, rw(pDS, BX + 0x5481));
L03D6: /* rect_xshift_cga */
    /* 03D6  mov	bx,2 */
    BX = 0x2;
L03D9:
    /* 03D9  jmp	short rqadd_scale_set */
    goto L03DB;
L03DB: /* rqadd_scale_set */
    /* 03DB  mov	ax,es:[di+2] */
    AX = rw(pES, DI + 0x2);
L03DF:
    /* 03DF  push	bx */
    push16(BX);
L03E0: /* rqadd_x_shl */
    /* 03E0  shr	bx,1 */
    BX = shr16(BX, 1);
L03E2:
    /* 03E2  je	short rqadd_x_done */
    if (ZF) goto L03E8;
L03E4:
    /* 03E4  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03E6:
    /* 03E6  jmp	rqadd_x_shl */
    goto L03E0;
L03E8: /* rqadd_x_done */
    /* 03E8  pop	bx */
    BX = pop16();
L03E9:
    /* 03E9  mov	[si],ax */
    ww(pDS, SI, AX);
L03EB:
    /* 03EB  mov	ax,es:[di+6] */
    AX = rw(pES, DI + 0x6);
L03EF:
    /* 03EF  push	bx */
    push16(BX);
L03F0: /* rqadd_w_shl */
    /* 03F0  shr	bx,1 */
    BX = shr16(BX, 1);
L03F2:
    /* 03F2  je	short rqadd_w_done */
    if (ZF) goto L03F8;
L03F4:
    /* 03F4  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L03F6:
    /* 03F6  jmp	rqadd_w_shl */
    goto L03F0;
L03F8: /* rqadd_w_done */
    /* 03F8  pop	bx */
    BX = pop16();
L03F9:
    /* 03F9  mov	[si+4],ax */
    ww(pDS, SI + 0x4, AX);
L03FC:
    /* 03FC  mov	bx,LINES_PER_ROW */
    BX = 0x8;
L03FF:
    /* 03FF  mov	ax,es:[di+4] */
    AX = rw(pES, DI + 0x4);
L0403:
    /* 0403  push	bx */
    push16(BX);
L0404: /* rqadd_y_shl */
    /* 0404  shr	bx,1 */
    BX = shr16(BX, 1);
L0406:
    /* 0406  je	short rqadd_y_done */
    if (ZF) goto L040C;
L0408:
    /* 0408  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L040A:
    /* 040A  jmp	rqadd_y_shl */
    goto L0404;
L040C: /* rqadd_y_done */
    /* 040C  pop	bx */
    BX = pop16();
L040D:
    /* 040D  mov	[si+2],ax */
    ww(pDS, SI + 0x2, AX);
L0410:
    /* 0410  mov	ax,es:[di+8] */
    AX = rw(pES, DI + 0x8);
L0414:
    /* 0414  push	bx */
    push16(BX);
L0415: /* rqadd_h_shl */
    /* 0415  shr	bx,1 */
    BX = shr16(BX, 1);
L0417:
    /* 0417  je	short rqadd_h_done */
    if (ZF) goto L041D;
L0419:
    /* 0419  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L041B:
    /* 041B  jmp	rqadd_h_shl */
    goto L0415;
L041D: /* rqadd_h_done */
    /* 041D  pop	bx */
    BX = pop16();
L041E:
    /* 041E  mov	[si+6],ax */
    ww(pDS, SI + 0x6, AX);
L0421: /* rqadd_done */
    /* 0421  pop	es */
    SET_ES(pop16());
L0422:
    /* 0422  pop	ds */
    SET_DS(pop16());
L0423:
    /* 0423  pop	bp */
    BP = pop16();
L0424:
    /* 0424  pop	si */
    SI = pop16();
L0425:
    /* 0425  pop	di */
    DI = pop16();
L0426:
    /* 0426  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L0427: /* _blt_setup */
    /* 0427  mov	ax,es:[di+BLTREQ_SRC_X] */
    AX = rw(pES, DI + 0x6);
L042B:
    /* 042B  push	cx */
    push16(CX);
L042C: /* bset_sx_shl */
    /* 042C  shr	cx,1 */
    CX = shr16(CX, 1);
L042E:
    /* 042E  je	short bset_sx_scaled */
    if (ZF) goto L0434;
L0430:
    /* 0430  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L0432:
    /* 0432  jmp	bset_sx_shl */
    goto L042C;
L0434: /* bset_sx_scaled */
    /* 0434  pop	cx */
    CX = pop16();
L0435:
    /* 0435  test	word ptr es:[di+BLTREQ_OP],BLTOP_SRC_X_BYTE */
    logic16((uint16_t)(rw(pES, DI + 0x1C) & 0x200));
L043B:
    /* 043B  je	short bset_sx_store */
    if (ZF) goto L0444;
L043D:
    /* 043D  inc	ax */
    AX = (uint16_t)(AX + 1);
L043E:
    /* 043E  and	word ptr es:[di+BLTREQ_OP],0FDFFh */
    ww(pES, DI + 0x1C, (uint16_t)(rw(pES, DI + 0x1C) & 0xFDFF));
L0444: /* bset_sx_store */
    /* 0444  mov	ds:_blt_src_x,ax */
    ww(pDS, 0x5423, AX);
L0447:
    /* 0447  mov	ax,PAGE_WIDTH_WORDS */
    AX = 0x14;
L044A:
    /* 044A  cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x541F), 0x1, 0);
L044F:
    /* 044F  je	short bset_sstride_scale */
    if (ZF) goto L0455;
L0451:
    /* 0451  mov	ax,es:[di+BLTREQ_SRC_W] */
    AX = rw(pES, DI + 0xA);
L0455: /* bset_sstride_scale */
    /* 0455  push	cx */
    push16(CX);
L0456: /* bset_sstride_shl */
    /* 0456  shr	cx,1 */
    CX = shr16(CX, 1);
L0458:
    /* 0458  je	short bset_sstride_store */
    if (ZF) goto L045E;
L045A:
    /* 045A  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L045C:
    /* 045C  jmp	bset_sstride_shl */
    goto L0456;
L045E: /* bset_sstride_store */
    /* 045E  pop	cx */
    CX = pop16();
L045F:
    /* 045F  mov	ds:_blt_src_stride,ax */
    ww(pDS, 0x542B, AX);
L0462:
    /* 0462  mov	ax,es:[di+BLTREQ_DST_X] */
    AX = rw(pES, DI + 0x14);
L0466:
    /* 0466  push	cx */
    push16(CX);
L0467: /* bset_dx_shl */
    /* 0467  shr	cx,1 */
    CX = shr16(CX, 1);
L0469:
    /* 0469  je	short bset_dx_scaled */
    if (ZF) goto L046F;
L046B:
    /* 046B  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L046D:
    /* 046D  jmp	bset_dx_shl */
    goto L0467;
L046F: /* bset_dx_scaled */
    /* 046F  pop	cx */
    CX = pop16();
L0470:
    /* 0470  test	word ptr es:[di+BLTREQ_OP],BLTOP_DST_X_BYTE */
    logic16((uint16_t)(rw(pES, DI + 0x1C) & 0x400));
L0476:
    /* 0476  je	short bset_dx_store */
    if (ZF) goto L047F;
L0478:
    /* 0478  inc	ax */
    AX = (uint16_t)(AX + 1);
L0479:
    /* 0479  and	word ptr es:[di+BLTREQ_OP],0FBFFh */
    ww(pES, DI + 0x1C, (uint16_t)(rw(pES, DI + 0x1C) & 0xFBFF));
L047F: /* bset_dx_store */
    /* 047F  mov	ds:_blt_dst_x,ax */
    ww(pDS, 0x5421, AX);
L0482:
    /* 0482  mov	ax,PAGE_WIDTH_WORDS */
    AX = 0x14;
L0485:
    /* 0485  cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x5420), 0x1, 0);
L048A:
    /* 048A  je	short bset_dstride_scale */
    if (ZF) goto L0490;
L048C:
    /* 048C  mov	ax,es:[di+BLTREQ_DST_W] */
    AX = rw(pES, DI + 0x18);
L0490: /* bset_dstride_scale */
    /* 0490  push	cx */
    push16(CX);
L0491: /* bset_dstride_shl */
    /* 0491  shr	cx,1 */
    CX = shr16(CX, 1);
L0493:
    /* 0493  je	short bset_dstride_store */
    if (ZF) goto L0499;
L0495:
    /* 0495  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L0497:
    /* 0497  jmp	bset_dstride_shl */
    goto L0491;
L0499: /* bset_dstride_store */
    /* 0499  pop	cx */
    CX = pop16();
L049A:
    /* 049A  mov	ds:_blt_dst_stride,ax */
    ww(pDS, 0x5429, AX);
L049D:
    /* 049D  mov	ax,es:[di+BLTREQ_W] */
    AX = rw(pES, DI + 0x1E);
L04A1:
    /* 04A1  push	cx */
    push16(CX);
L04A2: /* bset_w_shl */
    /* 04A2  shr	cx,1 */
    CX = shr16(CX, 1);
L04A4:
    /* 04A4  je	short bset_w_store */
    if (ZF) goto L04AA;
L04A6:
    /* 04A6  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L04A8:
    /* 04A8  jmp	bset_w_shl */
    goto L04A2;
L04AA: /* bset_w_store */
    /* 04AA  pop	cx */
    CX = pop16();
L04AB:
    /* 04AB  mov	ds:_blt_w,ax */
    ww(pDS, 0x5431, AX);
L04AE:
    /* 04AE  mov	cx,LINES_PER_ROW */
    CX = 0x8;
L04B1:
    /* 04B1  mov	ax,es:[di+BLTREQ_SRC_Y] */
    AX = rw(pES, DI + 0x8);
L04B5:
    /* 04B5  push	cx */
    push16(CX);
L04B6: /* bset_sy_shl */
    /* 04B6  shr	cx,1 */
    CX = shr16(CX, 1);
L04B8:
    /* 04B8  je	short bset_sy_scaled */
    if (ZF) goto L04BE;
L04BA:
    /* 04BA  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L04BC:
    /* 04BC  jmp	bset_sy_shl */
    goto L04B6;
L04BE: /* bset_sy_scaled */
    /* 04BE  pop	cx */
    CX = pop16();
L04BF:
    /* 04BF  test	word ptr es:[di+BLTREQ_OP],BLTOP_SRC_SKIP */
    logic16((uint16_t)(rw(pES, DI + 0x1C) & 0x100));
L04C5:
    /* 04C5  je	short bset_sy_store */
    if (ZF) goto L04D1;
L04C7:
    /* 04C7  add	ax,es:[di+BLTREQ_SRC_SKIP] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x26));
L04CB:
    /* 04CB  and	word ptr es:[di+BLTREQ_OP],0FEh */
    ww(pES, DI + 0x1C, (uint16_t)(rw(pES, DI + 0x1C) & 0xFE));
L04D1: /* bset_sy_store */
    /* 04D1  mov	ds:_blt_src_y,ax */
    ww(pDS, 0x542F, AX);
L04D4:
    /* 04D4  mov	ax,PAGE_HEIGHT_ROWS */
    AX = 0x19;
L04D7:
    /* 04D7  cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x541F), 0x1, 0);
L04DC:
    /* 04DC  je	short bset_sh_scale */
    if (ZF) goto L04E2;
L04DE:
    /* 04DE  mov	ax,es:[di+BLTREQ_SRC_H] */
    AX = rw(pES, DI + 0xC);
L04E2: /* bset_sh_scale */
    /* 04E2  push	cx */
    push16(CX);
L04E3: /* bset_sh_shl */
    /* 04E3  shr	cx,1 */
    CX = shr16(CX, 1);
L04E5:
    /* 04E5  je	short bset_sh_store */
    if (ZF) goto L04EB;
L04E7:
    /* 04E7  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L04E9:
    /* 04E9  jmp	bset_sh_shl */
    goto L04E3;
L04EB: /* bset_sh_store */
    /* 04EB  pop	cx */
    CX = pop16();
L04EC:
    /* 04EC  mov	ds:_blt_src_h,ax */
    ww(pDS, 0x5427, AX);
L04EF:
    /* 04EF  mov	ax,es:[di+BLTREQ_DST_Y] */
    AX = rw(pES, DI + 0x16);
L04F3:
    /* 04F3  push	cx */
    push16(CX);
L04F4: /* bset_dy_shl */
    /* 04F4  shr	cx,1 */
    CX = shr16(CX, 1);
L04F6:
    /* 04F6  je	short bset_dy_store */
    if (ZF) goto L04FC;
L04F8:
    /* 04F8  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L04FA:
    /* 04FA  jmp	bset_dy_shl */
    goto L04F4;
L04FC: /* bset_dy_store */
    /* 04FC  pop	cx */
    CX = pop16();
L04FD:
    /* 04FD  mov	ds:_blt_dst_y,ax */
    ww(pDS, 0x542D, AX);
L0500:
    /* 0500  mov	ax,PAGE_HEIGHT_ROWS */
    AX = 0x19;
L0503:
    /* 0503  cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x5420), 0x1, 0);
L0508:
    /* 0508  je	short bset_dh_scale */
    if (ZF) goto L050E;
L050A:
    /* 050A  mov	ax,es:[di+BLTREQ_DST_H] */
    AX = rw(pES, DI + 0x1A);
L050E: /* bset_dh_scale */
    /* 050E  push	cx */
    push16(CX);
L050F: /* bset_dh_shl */
    /* 050F  shr	cx,1 */
    CX = shr16(CX, 1);
L0511:
    /* 0511  je	short bset_dh_store */
    if (ZF) goto L0517;
L0513:
    /* 0513  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L0515:
    /* 0515  jmp	bset_dh_shl */
    goto L050F;
L0517: /* bset_dh_store */
    /* 0517  pop	cx */
    CX = pop16();
L0518:
    /* 0518  mov	ds:_blt_dst_h,ax */
    ww(pDS, 0x5425, AX);
L051B:
    /* 051B  mov	ax,es:[di+BLTREQ_H] */
    AX = rw(pES, DI + 0x20);
L051F:
    /* 051F  push	cx */
    push16(CX);
L0520: /* bset_h_shl */
    /* 0520  shr	cx,1 */
    CX = shr16(CX, 1);
L0522:
    /* 0522  je	short bset_h_store */
    if (ZF) goto L0528;
L0524:
    /* 0524  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L0526:
    /* 0526  jmp	bset_h_shl */
    goto L0520;
L0528: /* bset_h_store */
    /* 0528  pop	cx */
    CX = pop16();
L0529:
    /* 0529  mov	ds:_blt_h,ax */
    ww(pDS, 0x5433, AX);
L052C:
    /* 052C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L052D: /* _blt_set_ptrs */
    /* 052D  push	ax */
    push16(AX);
L052E:
    /* 052E  push	bx */
    push16(BX);
L052F:
    /* 052F  push	cx */
    push16(CX);
L0530:
    /* 0530  push	dx */
    push16(DX);
L0531:
    /* 0531  push	bp */
    push16(BP);
L0532:
    /* 0532  mov	bx,di */
    BX = DI;
L0534:
    /* 0534  cmp	byte ptr ds:_blt_src_kind,BLT_KIND_NONE */
    sub8(rb(pDS, 0x541F), 0x2, 0);
L0539:
    /* 0539  je	short bptr_dst */
    if (ZF) goto L0576;
L053B:
    /* 053B  mov	ax,ds:_blt_src_y */
    AX = rw(pDS, 0x542F);
L053E:
    /* 053E  mul	word ptr ds:_blt_src_stride */
    mul16(rw(pDS, 0x542B));
L0542:
    /* 0542  add	ax,ds:_blt_src_x */
    AX = (uint16_t)(AX + rw(pDS, 0x5423));
L0546:
    /* 0546  mov	si,ax */
    SI = AX;
L0548:
    /* 0548  cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x541F), 0x1, 0);
L054D:
    /* 054D  jne	short bptr_src_mem */
    if (!ZF) goto L055D;
L054F:
    /* 054F  mov	bp,es:[bx] */
    BP = rw(pES, BX);
L0552:
    /* 0552  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L0554:
    /* 0554  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L0556:
    /* 0556  lds	ax,dword ptr ds:[bp+_screen_pages] */
    { uint16_t o_ = rw(pDS, (uint16_t)(BP + 0x5415)), s_ = rw(pDS, (uint16_t)(BP + 0x5415 + 2));
    AX = o_;
    SET_DS(s_); }
L055B:
    /* 055B  jmp	short bptr_src_norm */
    goto L0561;
L055D: /* bptr_src_mem */
    /* 055D  lds	ax,es:[bx+BLTREQ_SRC_PTR] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX + 0x2)), s_ = rw(pES, (uint16_t)(BX + 0x2 + 2));
    AX = o_;
    SET_DS(s_); }
L0561: /* bptr_src_norm */
    /* 0561  add	si,ax */
    SI = (uint16_t)(SI + AX);
L0563:
    /* 0563  push	es */
    push16(asm_es);
L0564:
    /* 0564  mov	ax,ds */
    AX = asm_ds;
L0566:
    /* 0566  mov	es,ax */
    SET_ES(AX);
L0568:
    /* 0568  mov	di,si */
    DI = SI;
L056A:
    /* 056A  push	bx */
    push16(BX);
L056B:
    /* 056B  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x0570)) != 0) return c;
L0570:
    /* 0570  pop	bx */
    BX = pop16();
L0571:
    /* 0571  mov	ds,dx */
    SET_DS(DX);
L0573:
    /* 0573  mov	si,ax */
    SI = AX;
L0575:
    /* 0575  pop	es */
    SET_ES(pop16());
L0576: /* bptr_dst */
    /* 0576  push	ds */
    push16(asm_ds);
L0577:
    /* 0577  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L057A:
    /* 057A  mov	ds,ax */
    SET_DS(AX);
L057C:
    /* 057C  mov	ax,ds:_blt_dst_y */
    AX = rw(pDS, 0x542D);
L057F:
    /* 057F  mul	word ptr ds:_blt_dst_stride */
    mul16(rw(pDS, 0x5429));
L0583:
    /* 0583  add	ax,ds:_blt_dst_x */
    AX = (uint16_t)(AX + rw(pDS, 0x5421));
L0587:
    /* 0587  mov	di,ax */
    DI = AX;
L0589:
    /* 0589  cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE */
    sub8(rb(pDS, 0x5420), 0x1, 0);
L058E:
    /* 058E  jne	short bptr_dst_mem */
    if (!ZF) goto L05A0;
L0590:
    /* 0590  mov	bp,es:[bx+BLTREQ_DST_PAGE] */
    BP = rw(pES, BX + 0xE);
L0594:
    /* 0594  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L0596:
    /* 0596  shl	bp,1 */
    BP = shl16(BP, 1);
L0598:
    /* 0598  les	ax,dword ptr ds:[bp+_screen_pages] */
    { uint16_t o_ = rw(pDS, (uint16_t)(BP + 0x5415)), s_ = rw(pDS, (uint16_t)(BP + 0x5415 + 2));
    AX = o_;
    SET_ES(s_); }
L059D:
    /* 059D  pop	ds */
    SET_DS(pop16());
L059E:
    /* 059E  jmp	short bptr_done */
    goto L05B0;
L05A0: /* bptr_dst_mem */
    /* 05A0  les	ax,es:[bx+BLTREQ_DST_PTR] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX + 0x10)), s_ = rw(pES, (uint16_t)(BX + 0x10 + 2));
    AX = o_;
    SET_ES(s_); }
L05A4:
    /* 05A4  pop	ds */
    SET_DS(pop16());
L05A5:
    /* 05A5  add	di,ax */
    DI = (uint16_t)(DI + AX);
L05A7:
    /* 05A7  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0AB9 + PORT_LOAD_SEG, 0x05AC)) != 0) return c;
L05AC:
    /* 05AC  mov	es,dx */
    SET_ES(DX);
L05AE:
    /* 05AE  mov	di,ax */
    DI = AX;
L05B0: /* bptr_done */
    /* 05B0  pop	bp */
    BP = pop16();
L05B1:
    /* 05B1  pop	dx */
    DX = pop16();
L05B2:
    /* 05B2  pop	cx */
    CX = pop16();
L05B3:
    /* 05B3  pop	bx */
    BX = pop16();
L05B4:
    /* 05B4  pop	ax */
    AX = pop16();
L05B5:
    /* 05B5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L05B6: /* _palette_entry_ofs */
    /* 05B6  mov	dx,bx */
    DX = BX;
L05B8:
    /* 05B8  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L05BA:
    /* 05BA  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L05BC:
    /* 05BC  mov	ax,dx */
    AX = DX;
L05BE:
    /* 05BE  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L05C0:
    /* 05C0  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L05C2:
    /* 05C2  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L05C4:
    /* 05C4  add	dx,ax */
    DX = (uint16_t)(DX + AX);
L05C6:
    /* 05C6  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L05C8:
    /* 05C8  add	ax,dx */
    AX = (uint16_t)(AX + DX);
L05CA:
    /* 05CA  sub	ax,bx */
    AX = sub16(AX, BX, 0);
L05CC:
    /* 05CC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L05CD:
    /* 05CD  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L05CE: /* palofs_mode5_nop */
    /* 05CE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L05CF: /* _fill_plane_pattern */
    /* 05CF  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L05D1:
    /* 05D1  mov	dl,[si+BLTREQ_COLOR0] */
    DL = rb(pDS, SI + 0x22);
L05D4:
    /* 05D4  test	dl,bh */
    logic8((uint8_t)(BH & DL));
L05D6:
    /* 05D6  je	short fpat_col1 */
    if (ZF) goto L05DA;
L05D8:
    /* 05D8  mov	al,1 */
    AL = 0x1;
L05DA: /* fpat_col1 */
    /* 05DA  mov	dl,[si+BLTREQ_COLOR1] */
    DL = rb(pDS, SI + 0x23);
L05DD:
    /* 05DD  test	dl,bh */
    logic8((uint8_t)(BH & DL));
L05DF:
    /* 05DF  je	short fpat_col2 */
    if (ZF) goto L05E3;
L05E1:
    /* 05E1  or	al,2 */
    AL = (uint8_t)(AL | 0x2);
L05E3: /* fpat_col2 */
    /* 05E3  mov	dl,[si+BLTREQ_COLOR2] */
    DL = rb(pDS, SI + 0x24);
L05E6:
    /* 05E6  test	dl,bh */
    logic8((uint8_t)(BH & DL));
L05E8:
    /* 05E8  je	short fpat_col3 */
    if (ZF) goto L05EC;
L05EA:
    /* 05EA  or	al,4 */
    AL = (uint8_t)(AL | 0x4);
L05EC: /* fpat_col3 */
    /* 05EC  mov	dl,[si+BLTREQ_COLOR3] */
    DL = rb(pDS, SI + 0x25);
L05EF:
    /* 05EF  test	dl,bh */
    logic8((uint8_t)(BH & DL));
L05F1:
    /* 05F1  je	short fpat_repeat */
    if (ZF) goto L05F5;
L05F3:
    /* 05F3  or	al,8 */
    AL = (uint8_t)(AL | 0x8);
L05F5: /* fpat_repeat */
    /* 05F5  mov	dl,al */
    DL = AL;
L05F7:
    /* 05F7  shl	dl,1 */
    DL = (uint8_t)(DL << 1);
L05F9:
    /* 05F9  shl	dl,1 */
    DL = (uint8_t)(DL << 1);
L05FB:
    /* 05FB  shl	dl,1 */
    DL = (uint8_t)(DL << 1);
L05FD:
    /* 05FD  shl	dl,1 */
    DL = (uint8_t)(DL << 1);
L05FF:
    /* 05FF  or	al,dl */
    AL = logic8((uint8_t)(AL | DL));
L0601:
    /* 0601  mov	ah,al */
    AH = AL;
L0603:
    /* 0603  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0604:
    /* 0604  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0605: /* pal_store_cga */
    /* 0605  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0606: /* _palette_store_ega */
    /* 0606  mov	di,offset DGROUP:_palette_table */
    DI = 0x5311;
L0609:
    /* 0609  les	di,[di] */
    { uint16_t o_ = rw(pDS, (uint16_t)(DI)), s_ = rw(pDS, (uint16_t)(DI + 2));
    DI = o_;
    SET_ES(s_); }
L060B:
    /* 060B  mov	si,ax */
    SI = AX;
L060D:
    /* 060D  mov	ds,dx */
    SET_DS(DX);
L060F:
    /* 060F  call	near ptr _palette_entry_ofs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05B6), 0x0612)) != 0) return c;
L0612:
    /* 0612  add	di,ax */
    DI = (uint16_t)(DI + AX);
L0614:
    /* 0614  add	di,PALREC_EGA_REGS */
    DI = (uint16_t)(DI + 0x23);
L0617:
    /* 0617  add	si,PALREC_EGA_REGS */
    SI = add16(SI, 0x23, 0);
L061A:
    /* 061A  mov	cx,8 */
    CX = 0x8;
L061D:
    /* 061D  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L061F:
    /* 061F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0620: /* _palette_store_vga */
    /* 0620  mov	di,offset DGROUP:_palette_table */
    DI = 0x5311;
L0623:
    /* 0623  les	di,[di] */
    { uint16_t o_ = rw(pDS, (uint16_t)(DI)), s_ = rw(pDS, (uint16_t)(DI + 2));
    DI = o_;
    SET_ES(s_); }
L0625:
    /* 0625  mov	si,ax */
    SI = AX;
L0627:
    /* 0627  mov	ds,dx */
    SET_DS(DX);
L0629:
    /* 0629  call	near ptr _palette_entry_ofs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05B6), 0x062C)) != 0) return c;
L062C:
    /* 062C  add	di,ax */
    DI = (uint16_t)(DI + AX);
L062E:
    /* 062E  add	di,PALREC_VGA_RGB */
    DI = (uint16_t)(DI + 0x33);
L0631:
    /* 0631  add	si,PALREC_VGA_RGB */
    SI = (uint16_t)(SI + 0x33);
L0634:
    /* 0634  push	ds */
    push16(asm_ds);
L0635:
    /* 0635  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0638:
    /* 0638  mov	ds,ax */
    SET_DS(AX);
L063A:
    /* 063A  cmp	word ptr ds:_video_mode,VMODE_VGA256 */
    sub16(rw(pDS, 0x541D), 0x5, 0);
L063F:
    /* 063F  jne	short pstv_copy */
    if (!ZF) goto L0644;
L0641:
    /* 0641  add	di,48 */
    DI = add16(DI, 0x30, 0);
L0644: /* pstv_copy */
    /* 0644  pop	ds */
    SET_DS(pop16());
L0645:
    /* 0645  mov	cx,18h */
    CX = 0x18;
L0648:
    /* 0648  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L064A:
    /* 064A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L064B: /* pal_store_tandy */
    /* 064B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L064C: /* pal_store_mcga */
    /* 064C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L064D: /* _vga_regs_load */
    /* 064D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L0650:
    /* 0650  mov	cx,7 */
    CX = 0x7;
L0653: /* vregs_gc_next */
    /* 0653  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L0654:
    /* 0654  out	dx,ax */
    asm_out16(DX, AX);
L0655:
    /* 0655  loop	vregs_gc_next */
    if (--CX) goto L0653;
L0657:
    /* 0657  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L065A:
    /* 065A  mov	ax,[si] */
    AX = rw(pDS, SI);
L065C:
    /* 065C  out	dx,ax */
    asm_out16(DX, AX);
L065D:
    /* 065D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L065E:
    /* 065E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L065F: /* _text_char_end_nop */
    /* 065F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0660:
    /* 0660  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0661: /* pal_show_cga */
    /* 0661  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0662: /* _palette_apply_ega */
    /* 0662  mov	si,offset DGROUP:_palette_table */
    SI = 0x5311;
L0665:
    /* 0665  les	si,[si] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    SI = o_;
    SET_ES(s_); }
L0667:
    /* 0667  call	near ptr _palette_entry_ofs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05B6), 0x066A)) != 0) return c;
L066A:
    /* 066A  add	si,ax */
    SI = (uint16_t)(SI + AX);
L066C:
    /* 066C  add	si,PALREC_EGA_REGS */
    SI = (uint16_t)(SI + 0x23);
L066F:
    /* 066F  mov	dx,si */
    DX = SI;
L0671:
    /* 0671  mov	ax,VID_SET_ALL_PALETTE */
    AX = 0x1002;
L0674:
    /* 0674  int	INT_VIDEO */
    asm_int(0x10);
L0676:
    /* 0676  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0677: /* _palette_apply_vga */
    /* 0677  mov	si,offset DGROUP:_palette_table */
    SI = 0x5311;
L067A:
    /* 067A  les	si,[si] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    SI = o_;
    SET_ES(s_); }
L067C:
    /* 067C  call	near ptr _palette_entry_ofs */
    if ((c = asm_call(ASM_JMP(0x0AB9, 0x05B6), 0x067F)) != 0) return c;
L067F:
    /* 067F  add	si,ax */
    SI = (uint16_t)(SI + AX);
L0681:
    /* 0681  add	si,PALREC_VGA_RGB */
    SI = (uint16_t)(SI + 0x33);
L0684:
    /* 0684  mov	dx,PORT_DAC_WRITE_INDEX */
    DX = 0x3C8;
L0687:
    /* 0687  mov	al,0 */
    AL = 0x0;
L0689:
    /* 0689  out	dx,al */
    asm_out8(DX, AL);
L068A:
    /* 068A  inc	dx */
    DX = (uint16_t)(DX + 1);
L068B:
    /* 068B  mov	cx,8 */
    CX = 0x8;
L068E: /* papv_low8_next */
    /* 068E  mov	al,es:[si] */
    AL = rb(pES, SI);
L0691:
    /* 0691  out	dx,al */
    asm_out8(DX, AL);
L0692:
    /* 0692  mov	al,es:[si+1] */
    AL = rb(pES, SI + 0x1);
L0696:
    /* 0696  out	dx,al */
    asm_out8(DX, AL);
L0697:
    /* 0697  mov	al,es:[si+2] */
    AL = rb(pES, SI + 0x2);
L069B:
    /* 069B  out	dx,al */
    asm_out8(DX, AL);
L069C:
    /* 069C  add	si,3 */
    SI = (uint16_t)(SI + 0x3);
L069F:
    /* 069F  loop	papv_low8_next */
    if (--CX) goto L068E;
L06A1:
    /* 06A1  dec	dx */
    DX = (uint16_t)(DX - 1);
L06A2:
    /* 06A2  mov	al,10h */
    AL = 0x10;
L06A4:
    /* 06A4  out	dx,al */
    asm_out8(DX, AL);
L06A5:
    /* 06A5  inc	dx */
    DX = (uint16_t)(DX + 1);
L06A6:
    /* 06A6  mov	cx,8 */
    CX = 0x8;
L06A9: /* papv_high8_next */
    /* 06A9  mov	al,es:[si] */
    AL = rb(pES, SI);
L06AC:
    /* 06AC  out	dx,al */
    asm_out8(DX, AL);
L06AD:
    /* 06AD  mov	al,es:[si+1] */
    AL = rb(pES, SI + 0x1);
L06B1:
    /* 06B1  out	dx,al */
    asm_out8(DX, AL);
L06B2:
    /* 06B2  mov	al,es:[si+2] */
    AL = rb(pES, SI + 0x2);
L06B6:
    /* 06B6  out	dx,al */
    asm_out8(DX, AL);
L06B7:
    /* 06B7  add	si,3 */
    SI = add16(SI, 0x3, 0);
L06BA:
    /* 06BA  loop	papv_high8_next */
    if (--CX) goto L06A9;
L06BC:
    /* 06BC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06BD: /* pal_show_tandy */
    /* 06BD  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06BE: /* pal_show_mcga */
    /* 06BE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06BF: /* pal_show_vga256 */
    /* 06BF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06C0:
    /* 06C0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06C1: /* _page_flip_crtc */
    /* 06C1  cli */
    ;
L06C2:
    /* 06C2  mov	dx,PORT_CRTC_INDEX */
    DX = 0x3D4;
L06C5:
    /* 06C5  mov	al,CRTC_START_HIGH */
    AL = 0xC;
L06C7:
    /* 06C7  out	dx,al */
    asm_out8(DX, AL);
L06C8:
    /* 06C8  inc	dx */
    DX = (uint16_t)(DX + 1);
L06C9:
    /* 06C9  in	al,dx */
    AL = asm_in8(DX);
L06CA:
    /* 06CA  mov	ah,20h */
    AH = 0x20;
L06CC:
    /* 06CC  xor	al,ah */
    AL = (uint8_t)(AL ^ AH);
L06CE:
    /* 06CE  out	dx,al */
    asm_out8(DX, AL);
L06CF:
    /* 06CF  sti */
    ;
L06D0:
    /* 06D0  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L06D2:
    /* 06D2  shl	bx,1 */
    BX = shl16(BX, 1);
L06D4:
    /* 06D4  mov	ax,[si+2] */
    AX = rw(pDS, SI + 0x2);
L06D7:
    /* 06D7  xchg	ax,[bx+si+2] */
    { uint16_t t_ = rw(pDS, BX + SI + 0x2);
    ww(pDS, BX + SI + 0x2, AX);
    AX = t_; }
L06DA:
    /* 06DA  mov	[si+2],ax */
    ww(pDS, SI + 0x2, AX);
L06DD:
    /* 06DD  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06DE:
    /* 06DE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06DF:
    /* 06DF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L06E0:
    /* 06E0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
