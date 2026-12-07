/* sprites.c: replaces src/gfx/SPRITES.ASM (SPRITES, 0000..33FD of its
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

uint32_t asm_mod_SPRITES(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x0000: goto L0000;
    case 0x0003: goto L0003;
    case 0x0005: goto L0005;
    case 0x0007: goto L0007;
    case 0x000A: goto L000A;
    case 0x000D: goto L000D;
    case 0x0010: goto L0010;
    case 0x0012: goto L0012;
    case 0x0014: goto L0014;
    case 0x0017: goto L0017;
    case 0x0019: goto L0019;
    case 0x001C: goto L001C;
    case 0x001E: goto L001E;
    case 0x0021: goto L0021;
    case 0x0024: goto L0024;
    case 0x0027: goto L0027;
    case 0x0029: goto L0029;
    case 0x002B: goto L002B;
    case 0x002E: goto L002E;
    case 0x0030: goto L0030;
    case 0x0032: goto L0032;
    case 0x0034: goto L0034;
    case 0x0036: goto L0036;
    case 0x0039: goto L0039;
    case 0x003B: goto L003B;
    case 0x003D: goto L003D;
    case 0x003F: goto L003F;
    case 0x0041: goto L0041;
    case 0x0043: goto L0043;
    case 0x0045: goto L0045;
    case 0x0048: goto L0048;
    case 0x004A: goto L004A;
    case 0x004C: goto L004C;
    case 0x004E: goto L004E;
    case 0x0050: goto L0050;
    case 0x0054: goto L0054;
    case 0x0056: goto L0056;
    case 0x0058: goto L0058;
    case 0x005A: goto L005A;
    case 0x005C: goto L005C;
    case 0x005E: goto L005E;
    case 0x0062: goto L0062;
    case 0x0064: goto L0064;
    case 0x0066: goto L0066;
    case 0x0067: goto L0067;
    case 0x0069: goto L0069;
    case 0x006A: goto L006A;
    case 0x006C: goto L006C;
    case 0x006F: goto L006F;
    case 0x0071: goto L0071;
    case 0x0073: goto L0073;
    case 0x0075: goto L0075;
    case 0x0077: goto L0077;
    case 0x0079: goto L0079;
    case 0x007B: goto L007B;
    case 0x007D: goto L007D;
    case 0x0081: goto L0081;
    case 0x0083: goto L0083;
    case 0x0085: goto L0085;
    case 0x0087: goto L0087;
    case 0x0089: goto L0089;
    case 0x008C: goto L008C;
    case 0x0090: goto L0090;
    case 0x0093: goto L0093;
    case 0x0095: goto L0095;
    case 0x0097: goto L0097;
    case 0x0099: goto L0099;
    case 0x009B: goto L009B;
    case 0x009D: goto L009D;
    case 0x00A1: goto L00A1;
    case 0x00A4: goto L00A4;
    case 0x00A7: goto L00A7;
    case 0x00A9: goto L00A9;
    case 0x00AA: goto L00AA;
    case 0x00AB: goto L00AB;
    case 0x00AD: goto L00AD;
    case 0x00AE: goto L00AE;
    case 0x00AF: goto L00AF;
    case 0x00B0: goto L00B0;
    case 0x00B1: goto L00B1;
    case 0x00B2: goto L00B2;
    case 0x00B5: goto L00B5;
    case 0x00B8: goto L00B8;
    case 0x00BB: goto L00BB;
    case 0x00BE: goto L00BE;
    case 0x00C0: goto L00C0;
    case 0x00C2: goto L00C2;
    case 0x00C4: goto L00C4;
    case 0x00C6: goto L00C6;
    case 0x00C7: goto L00C7;
    case 0x00CA: goto L00CA;
    case 0x00CE: goto L00CE;
    case 0x00D2: goto L00D2;
    case 0x00D6: goto L00D6;
    case 0x00D9: goto L00D9;
    case 0x00DB: goto L00DB;
    case 0x00DD: goto L00DD;
    case 0x00DF: goto L00DF;
    case 0x00E1: goto L00E1;
    case 0x00E3: goto L00E3;
    case 0x00E5: goto L00E5;
    case 0x00E7: goto L00E7;
    case 0x00E9: goto L00E9;
    case 0x00EB: goto L00EB;
    case 0x00ED: goto L00ED;
    case 0x00EF: goto L00EF;
    case 0x00F3: goto L00F3;
    case 0x00F5: goto L00F5;
    case 0x00F7: goto L00F7;
    case 0x00F9: goto L00F9;
    case 0x00FB: goto L00FB;
    case 0x00FF: goto L00FF;
    case 0x0102: goto L0102;
    case 0x0104: goto L0104;
    case 0x0107: goto L0107;
    case 0x0109: goto L0109;
    case 0x010B: goto L010B;
    case 0x010E: goto L010E;
    case 0x0110: goto L0110;
    case 0x0112: goto L0112;
    case 0x0116: goto L0116;
    case 0x011A: goto L011A;
    case 0x011E: goto L011E;
    case 0x0122: goto L0122;
    case 0x0125: goto L0125;
    case 0x0127: goto L0127;
    case 0x012B: goto L012B;
    case 0x012E: goto L012E;
    case 0x0130: goto L0130;
    case 0x0132: goto L0132;
    case 0x0134: goto L0134;
    case 0x0136: goto L0136;
    case 0x0138: goto L0138;
    case 0x013A: goto L013A;
    case 0x013C: goto L013C;
    case 0x013E: goto L013E;
    case 0x0140: goto L0140;
    case 0x0142: goto L0142;
    case 0x0144: goto L0144;
    case 0x0148: goto L0148;
    case 0x014A: goto L014A;
    case 0x014C: goto L014C;
    case 0x014E: goto L014E;
    case 0x0150: goto L0150;
    case 0x0154: goto L0154;
    case 0x0157: goto L0157;
    case 0x0159: goto L0159;
    case 0x015C: goto L015C;
    case 0x015E: goto L015E;
    case 0x0160: goto L0160;
    case 0x0163: goto L0163;
    case 0x0165: goto L0165;
    case 0x0167: goto L0167;
    case 0x016B: goto L016B;
    case 0x016D: goto L016D;
    case 0x0171: goto L0171;
    case 0x0174: goto L0174;
    case 0x0175: goto L0175;
    case 0x0176: goto L0176;
    case 0x0178: goto L0178;
    case 0x017B: goto L017B;
    case 0x017C: goto L017C;
    case 0x017D: goto L017D;
    case 0x017E: goto L017E;
    case 0x017F: goto L017F;
    case 0x0180: goto L0180;
    case 0x0181: goto L0181;
    case 0x0182: goto L0182;
    case 0x0183: goto L0183;
    case 0x0185: goto L0185;
    case 0x0186: goto L0186;
    case 0x0187: goto L0187;
    case 0x0188: goto L0188;
    case 0x0189: goto L0189;
    case 0x018A: goto L018A;
    case 0x018D: goto L018D;
    case 0x0190: goto L0190;
    case 0x0192: goto L0192;
    case 0x0195: goto L0195;
    case 0x0198: goto L0198;
    case 0x019A: goto L019A;
    case 0x019C: goto L019C;
    case 0x019E: goto L019E;
    case 0x01A0: goto L01A0;
    case 0x01A2: goto L01A2;
    case 0x01A3: goto L01A3;
    case 0x01A5: goto L01A5;
    case 0x01A6: goto L01A6;
    case 0x01A9: goto L01A9;
    case 0x01AB: goto L01AB;
    case 0x01AD: goto L01AD;
    case 0x01AF: goto L01AF;
    case 0x01B0: goto L01B0;
    case 0x01B1: goto L01B1;
    case 0x01B3: goto L01B3;
    case 0x01B4: goto L01B4;
    case 0x01B6: goto L01B6;
    case 0x01B7: goto L01B7;
    case 0x01B8: goto L01B8;
    case 0x01B9: goto L01B9;
    case 0x01BA: goto L01BA;
    case 0x01BB: goto L01BB;
    case 0x01BC: goto L01BC;
    case 0x01BD: goto L01BD;
    case 0x01BE: goto L01BE;
    case 0x01C0: goto L01C0;
    case 0x01C1: goto L01C1;
    case 0x01C2: goto L01C2;
    case 0x01C3: goto L01C3;
    case 0x01C4: goto L01C4;
    case 0x01C5: goto L01C5;
    case 0x01C8: goto L01C8;
    case 0x01CB: goto L01CB;
    case 0x01CD: goto L01CD;
    case 0x01D1: goto L01D1;
    case 0x01D5: goto L01D5;
    case 0x01D7: goto L01D7;
    case 0x01D9: goto L01D9;
    case 0x01DB: goto L01DB;
    case 0x01DD: goto L01DD;
    case 0x01DF: goto L01DF;
    case 0x01E0: goto L01E0;
    case 0x01E1: goto L01E1;
    case 0x01E3: goto L01E3;
    case 0x01E6: goto L01E6;
    case 0x01E9: goto L01E9;
    case 0x01EC: goto L01EC;
    case 0x01EF: goto L01EF;
    case 0x01F2: goto L01F2;
    case 0x01F5: goto L01F5;
    case 0x01F8: goto L01F8;
    case 0x01FB: goto L01FB;
    case 0x01FE: goto L01FE;
    case 0x01FF: goto L01FF;
    case 0x0201: goto L0201;
    case 0x0204: goto L0204;
    case 0x0206: goto L0206;
    case 0x0207: goto L0207;
    case 0x0209: goto L0209;
    case 0x020B: goto L020B;
    case 0x020C: goto L020C;
    case 0x020F: goto L020F;
    case 0x0211: goto L0211;
    case 0x0214: goto L0214;
    case 0x0215: goto L0215;
    case 0x0216: goto L0216;
    case 0x0218: goto L0218;
    case 0x021B: goto L021B;
    case 0x021D: goto L021D;
    case 0x021F: goto L021F;
    case 0x0221: goto L0221;
    case 0x0222: goto L0222;
    case 0x0223: goto L0223;
    case 0x0224: goto L0224;
    case 0x0225: goto L0225;
    case 0x0226: goto L0226;
    case 0x0227: goto L0227;
    case 0x0228: goto L0228;
    case 0x022B: goto L022B;
    case 0x022D: goto L022D;
    case 0x022F: goto L022F;
    case 0x0232: goto L0232;
    case 0x0235: goto L0235;
    case 0x0238: goto L0238;
    case 0x023A: goto L023A;
    case 0x023C: goto L023C;
    case 0x023F: goto L023F;
    case 0x0243: goto L0243;
    case 0x0245: goto L0245;
    case 0x0249: goto L0249;
    case 0x024D: goto L024D;
    case 0x0250: goto L0250;
    case 0x0254: goto L0254;
    case 0x0257: goto L0257;
    case 0x025B: goto L025B;
    case 0x025D: goto L025D;
    case 0x0261: goto L0261;
    case 0x0262: goto L0262;
    case 0x0265: goto L0265;
    case 0x0267: goto L0267;
    case 0x0269: goto L0269;
    case 0x026C: goto L026C;
    case 0x026D: goto L026D;
    case 0x0271: goto L0271;
    case 0x0273: goto L0273;
    case 0x0277: goto L0277;
    case 0x0279: goto L0279;
    case 0x027B: goto L027B;
    case 0x027D: goto L027D;
    case 0x0280: goto L0280;
    case 0x0281: goto L0281;
    case 0x0285: goto L0285;
    case 0x0286: goto L0286;
    case 0x0289: goto L0289;
    case 0x028B: goto L028B;
    case 0x028D: goto L028D;
    case 0x028F: goto L028F;
    case 0x0290: goto L0290;
    case 0x0293: goto L0293;
    case 0x0295: goto L0295;
    case 0x0297: goto L0297;
    case 0x0298: goto L0298;
    case 0x029A: goto L029A;
    case 0x029B: goto L029B;
    case 0x029F: goto L029F;
    case 0x02A1: goto L02A1;
    case 0x02A3: goto L02A3;
    case 0x02A6: goto L02A6;
    case 0x02AA: goto L02AA;
    case 0x02AC: goto L02AC;
    case 0x02AF: goto L02AF;
    case 0x02B1: goto L02B1;
    case 0x02B5: goto L02B5;
    case 0x02B7: goto L02B7;
    case 0x02B9: goto L02B9;
    case 0x02BC: goto L02BC;
    case 0x02C0: goto L02C0;
    case 0x02C4: goto L02C4;
    case 0x02C7: goto L02C7;
    case 0x02CB: goto L02CB;
    case 0x02CE: goto L02CE;
    case 0x02D0: goto L02D0;
    case 0x02D2: goto L02D2;
    case 0x02D6: goto L02D6;
    case 0x02D9: goto L02D9;
    case 0x02DB: goto L02DB;
    case 0x02DD: goto L02DD;
    case 0x02DF: goto L02DF;
    case 0x02E3: goto L02E3;
    case 0x02E5: goto L02E5;
    case 0x02E7: goto L02E7;
    case 0x02EA: goto L02EA;
    case 0x02EC: goto L02EC;
    case 0x02EE: goto L02EE;
    case 0x02F1: goto L02F1;
    case 0x02F3: goto L02F3;
    case 0x02F7: goto L02F7;
    case 0x02F9: goto L02F9;
    case 0x02FB: goto L02FB;
    case 0x02FE: goto L02FE;
    case 0x0300: goto L0300;
    case 0x0302: goto L0302;
    case 0x0303: goto L0303;
    case 0x0304: goto L0304;
    case 0x0307: goto L0307;
    case 0x0308: goto L0308;
    case 0x0309: goto L0309;
    case 0x030B: goto L030B;
    case 0x030C: goto L030C;
    case 0x030D: goto L030D;
    case 0x0310: goto L0310;
    case 0x0313: goto L0313;
    case 0x0314: goto L0314;
    case 0x0315: goto L0315;
    case 0x031A: goto L031A;
    case 0x031C: goto L031C;
    case 0x031E: goto L031E;
    case 0x031F: goto L031F;
    case 0x0322: goto L0322;
    case 0x0326: goto L0326;
    case 0x0328: goto L0328;
    case 0x032C: goto L032C;
    case 0x032E: goto L032E;
    case 0x0331: goto L0331;
    case 0x0335: goto L0335;
    case 0x0337: goto L0337;
    case 0x033B: goto L033B;
    case 0x033D: goto L033D;
    case 0x0341: goto L0341;
    case 0x0343: goto L0343;
    case 0x0346: goto L0346;
    case 0x034A: goto L034A;
    case 0x034C: goto L034C;
    case 0x0351: goto L0351;
    case 0x0357: goto L0357;
    case 0x035A: goto L035A;
    case 0x035E: goto L035E;
    case 0x0360: goto L0360;
    case 0x0362: goto L0362;
    case 0x0365: goto L0365;
    case 0x0367: goto L0367;
    case 0x036A: goto L036A;
    case 0x036C: goto L036C;
    case 0x036E: goto L036E;
    case 0x0373: goto L0373;
    case 0x0376: goto L0376;
    case 0x037A: goto L037A;
    case 0x037C: goto L037C;
    case 0x0380: goto L0380;
    case 0x0382: goto L0382;
    case 0x0387: goto L0387;
    case 0x038A: goto L038A;
    case 0x038C: goto L038C;
    case 0x0390: goto L0390;
    case 0x0393: goto L0393;
    case 0x0395: goto L0395;
    case 0x0397: goto L0397;
    case 0x0398: goto L0398;
    case 0x039D: goto L039D;
    case 0x03A0: goto L03A0;
    case 0x03A2: goto L03A2;
    case 0x03A6: goto L03A6;
    case 0x03AA: goto L03AA;
    case 0x03AD: goto L03AD;
    case 0x03B3: goto L03B3;
    case 0x03B6: goto L03B6;
    case 0x03BA: goto L03BA;
    case 0x03BC: goto L03BC;
    case 0x03BE: goto L03BE;
    case 0x03C1: goto L03C1;
    case 0x03C3: goto L03C3;
    case 0x03C6: goto L03C6;
    case 0x03C9: goto L03C9;
    case 0x03CD: goto L03CD;
    case 0x03CF: goto L03CF;
    case 0x03D3: goto L03D3;
    case 0x03D5: goto L03D5;
    case 0x03D8: goto L03D8;
    case 0x03DA: goto L03DA;
    case 0x03DE: goto L03DE;
    case 0x03E0: goto L03E0;
    case 0x03E3: goto L03E3;
    case 0x03E5: goto L03E5;
    case 0x03E9: goto L03E9;
    case 0x03ED: goto L03ED;
    case 0x03F0: goto L03F0;
    case 0x03F3: goto L03F3;
    case 0x03F7: goto L03F7;
    case 0x03F9: goto L03F9;
    case 0x03FB: goto L03FB;
    case 0x03FD: goto L03FD;
    case 0x03FF: goto L03FF;
    case 0x0401: goto L0401;
    case 0x0405: goto L0405;
    case 0x0409: goto L0409;
    case 0x040C: goto L040C;
    case 0x0411: goto L0411;
    case 0x0413: goto L0413;
    case 0x0415: goto L0415;
    case 0x041B: goto L041B;
    case 0x041D: goto L041D;
    case 0x041F: goto L041F;
    case 0x0422: goto L0422;
    case 0x0423: goto L0423;
    case 0x0426: goto L0426;
    case 0x0429: goto L0429;
    case 0x042C: goto L042C;
    case 0x042E: goto L042E;
    case 0x0430: goto L0430;
    case 0x0434: goto L0434;
    case 0x0436: goto L0436;
    case 0x043A: goto L043A;
    case 0x043D: goto L043D;
    case 0x0440: goto L0440;
    case 0x0443: goto L0443;
    case 0x0446: goto L0446;
    case 0x044A: goto L044A;
    case 0x044E: goto L044E;
    case 0x0451: goto L0451;
    case 0x0455: goto L0455;
    case 0x0458: goto L0458;
    case 0x045B: goto L045B;
    case 0x045D: goto L045D;
    case 0x0460: goto L0460;
    case 0x0463: goto L0463;
    case 0x0467: goto L0467;
    case 0x046A: goto L046A;
    case 0x046E: goto L046E;
    case 0x0472: goto L0472;
    case 0x0476: goto L0476;
    case 0x047A: goto L047A;
    case 0x047E: goto L047E;
    case 0x0480: goto L0480;
    case 0x0483: goto L0483;
    case 0x0486: goto L0486;
    case 0x0487: goto L0487;
    case 0x0488: goto L0488;
    case 0x048B: goto L048B;
    case 0x048C: goto L048C;
    case 0x048D: goto L048D;
    case 0x048E: goto L048E;
    case 0x0491: goto L0491;
    case 0x0492: goto L0492;
    case 0x0496: goto L0496;
    case 0x0499: goto L0499;
    case 0x049D: goto L049D;
    case 0x04A0: goto L04A0;
    case 0x04A3: goto L04A3;
    case 0x04A5: goto L04A5;
    case 0x04AA: goto L04AA;
    case 0x04AD: goto L04AD;
    case 0x04AF: goto L04AF;
    case 0x04B4: goto L04B4;
    case 0x04B7: goto L04B7;
    case 0x04BA: goto L04BA;
    case 0x04BC: goto L04BC;
    case 0x04BF: goto L04BF;
    case 0x04C4: goto L04C4;
    case 0x04C7: goto L04C7;
    case 0x04CA: goto L04CA;
    case 0x04CC: goto L04CC;
    case 0x04CF: goto L04CF;
    case 0x04D4: goto L04D4;
    case 0x04D5: goto L04D5;
    case 0x04D8: goto L04D8;
    case 0x04DD: goto L04DD;
    case 0x04E1: goto L04E1;
    case 0x04E6: goto L04E6;
    case 0x04EA: goto L04EA;
    case 0x04EF: goto L04EF;
    case 0x04F0: goto L04F0;
    case 0x04F1: goto L04F1;
    case 0x04F4: goto L04F4;
    case 0x04F7: goto L04F7;
    case 0x04F9: goto L04F9;
    case 0x04FB: goto L04FB;
    case 0x0500: goto L0500;
    case 0x0503: goto L0503;
    case 0x0505: goto L0505;
    case 0x0507: goto L0507;
    case 0x050B: goto L050B;
    case 0x050D: goto L050D;
    case 0x050F: goto L050F;
    case 0x0513: goto L0513;
    case 0x0515: goto L0515;
    case 0x0517: goto L0517;
    case 0x0519: goto L0519;
    case 0x051B: goto L051B;
    case 0x051D: goto L051D;
    case 0x0520: goto L0520;
    case 0x0522: goto L0522;
    case 0x0526: goto L0526;
    case 0x0528: goto L0528;
    case 0x052A: goto L052A;
    case 0x052C: goto L052C;
    case 0x052E: goto L052E;
    case 0x0530: goto L0530;
    case 0x0532: goto L0532;
    case 0x0533: goto L0533;
    case 0x0534: goto L0534;
    case 0x0536: goto L0536;
    case 0x0538: goto L0538;
    case 0x053A: goto L053A;
    case 0x053C: goto L053C;
    case 0x053E: goto L053E;
    case 0x0541: goto L0541;
    case 0x0543: goto L0543;
    case 0x0547: goto L0547;
    case 0x0549: goto L0549;
    case 0x054B: goto L054B;
    case 0x054D: goto L054D;
    case 0x054F: goto L054F;
    case 0x0551: goto L0551;
    case 0x0553: goto L0553;
    case 0x0555: goto L0555;
    case 0x0556: goto L0556;
    case 0x0557: goto L0557;
    case 0x0558: goto L0558;
    case 0x0559: goto L0559;
    case 0x055B: goto L055B;
    case 0x055D: goto L055D;
    case 0x055F: goto L055F;
    case 0x0561: goto L0561;
    case 0x0565: goto L0565;
    case 0x0567: goto L0567;
    case 0x0569: goto L0569;
    case 0x056B: goto L056B;
    case 0x056D: goto L056D;
    case 0x056F: goto L056F;
    case 0x0571: goto L0571;
    case 0x0573: goto L0573;
    case 0x0574: goto L0574;
    case 0x0575: goto L0575;
    case 0x0576: goto L0576;
    case 0x0577: goto L0577;
    case 0x0579: goto L0579;
    case 0x057B: goto L057B;
    case 0x057D: goto L057D;
    case 0x057F: goto L057F;
    case 0x0583: goto L0583;
    case 0x0585: goto L0585;
    case 0x0587: goto L0587;
    case 0x0589: goto L0589;
    case 0x058B: goto L058B;
    case 0x058D: goto L058D;
    case 0x058F: goto L058F;
    case 0x0591: goto L0591;
    case 0x0592: goto L0592;
    case 0x0593: goto L0593;
    case 0x0594: goto L0594;
    case 0x0595: goto L0595;
    case 0x0597: goto L0597;
    case 0x0599: goto L0599;
    case 0x059B: goto L059B;
    case 0x059D: goto L059D;
    case 0x05A1: goto L05A1;
    case 0x05A3: goto L05A3;
    case 0x05A5: goto L05A5;
    case 0x05A7: goto L05A7;
    case 0x05A9: goto L05A9;
    case 0x05AB: goto L05AB;
    case 0x05AD: goto L05AD;
    case 0x05AF: goto L05AF;
    case 0x05B0: goto L05B0;
    case 0x05B1: goto L05B1;
    case 0x05B2: goto L05B2;
    case 0x05B3: goto L05B3;
    case 0x05B5: goto L05B5;
    case 0x05B7: goto L05B7;
    case 0x05B9: goto L05B9;
    case 0x05BB: goto L05BB;
    case 0x05BF: goto L05BF;
    case 0x05C1: goto L05C1;
    case 0x05C3: goto L05C3;
    case 0x05C5: goto L05C5;
    case 0x05C7: goto L05C7;
    case 0x05C9: goto L05C9;
    case 0x05CB: goto L05CB;
    case 0x05CD: goto L05CD;
    case 0x05CE: goto L05CE;
    case 0x05CF: goto L05CF;
    case 0x05D0: goto L05D0;
    case 0x05D1: goto L05D1;
    case 0x05D3: goto L05D3;
    case 0x05D5: goto L05D5;
    case 0x05D7: goto L05D7;
    case 0x05D9: goto L05D9;
    case 0x05DD: goto L05DD;
    case 0x05DF: goto L05DF;
    case 0x05E1: goto L05E1;
    case 0x05E3: goto L05E3;
    case 0x05E5: goto L05E5;
    case 0x05E7: goto L05E7;
    case 0x05E9: goto L05E9;
    case 0x05EB: goto L05EB;
    case 0x05EC: goto L05EC;
    case 0x05ED: goto L05ED;
    case 0x05EE: goto L05EE;
    case 0x05EF: goto L05EF;
    case 0x05F1: goto L05F1;
    case 0x05F3: goto L05F3;
    case 0x05F5: goto L05F5;
    case 0x05F7: goto L05F7;
    case 0x05FB: goto L05FB;
    case 0x05FD: goto L05FD;
    case 0x05FF: goto L05FF;
    case 0x0601: goto L0601;
    case 0x0603: goto L0603;
    case 0x0605: goto L0605;
    case 0x0607: goto L0607;
    case 0x0609: goto L0609;
    case 0x060A: goto L060A;
    case 0x060B: goto L060B;
    case 0x060C: goto L060C;
    case 0x060D: goto L060D;
    case 0x060F: goto L060F;
    case 0x0611: goto L0611;
    case 0x0613: goto L0613;
    case 0x0615: goto L0615;
    case 0x0619: goto L0619;
    case 0x061B: goto L061B;
    case 0x061D: goto L061D;
    case 0x061F: goto L061F;
    case 0x0621: goto L0621;
    case 0x0623: goto L0623;
    case 0x0625: goto L0625;
    case 0x0627: goto L0627;
    case 0x0628: goto L0628;
    case 0x0629: goto L0629;
    case 0x062A: goto L062A;
    case 0x062B: goto L062B;
    case 0x062D: goto L062D;
    case 0x062F: goto L062F;
    case 0x0631: goto L0631;
    case 0x0633: goto L0633;
    case 0x0637: goto L0637;
    case 0x0639: goto L0639;
    case 0x063B: goto L063B;
    case 0x063D: goto L063D;
    case 0x063F: goto L063F;
    case 0x0641: goto L0641;
    case 0x0643: goto L0643;
    case 0x0645: goto L0645;
    case 0x0646: goto L0646;
    case 0x0647: goto L0647;
    case 0x0648: goto L0648;
    case 0x0649: goto L0649;
    case 0x064B: goto L064B;
    case 0x064D: goto L064D;
    case 0x064F: goto L064F;
    case 0x0651: goto L0651;
    case 0x0655: goto L0655;
    case 0x0657: goto L0657;
    case 0x0659: goto L0659;
    case 0x065B: goto L065B;
    case 0x065D: goto L065D;
    case 0x065F: goto L065F;
    case 0x0661: goto L0661;
    case 0x0663: goto L0663;
    case 0x0664: goto L0664;
    case 0x0665: goto L0665;
    case 0x0666: goto L0666;
    case 0x0667: goto L0667;
    case 0x0669: goto L0669;
    case 0x066B: goto L066B;
    case 0x066D: goto L066D;
    case 0x066F: goto L066F;
    case 0x0673: goto L0673;
    case 0x0675: goto L0675;
    case 0x0677: goto L0677;
    case 0x0679: goto L0679;
    case 0x067B: goto L067B;
    case 0x067D: goto L067D;
    case 0x067F: goto L067F;
    case 0x0681: goto L0681;
    case 0x0682: goto L0682;
    case 0x0683: goto L0683;
    case 0x0684: goto L0684;
    case 0x0685: goto L0685;
    case 0x0687: goto L0687;
    case 0x0689: goto L0689;
    case 0x068B: goto L068B;
    case 0x068D: goto L068D;
    case 0x0691: goto L0691;
    case 0x0693: goto L0693;
    case 0x0695: goto L0695;
    case 0x0697: goto L0697;
    case 0x0699: goto L0699;
    case 0x069B: goto L069B;
    case 0x069D: goto L069D;
    case 0x069F: goto L069F;
    case 0x06A0: goto L06A0;
    case 0x06A1: goto L06A1;
    case 0x06A2: goto L06A2;
    case 0x06A3: goto L06A3;
    case 0x06A5: goto L06A5;
    case 0x06A7: goto L06A7;
    case 0x06A9: goto L06A9;
    case 0x06AB: goto L06AB;
    case 0x06AF: goto L06AF;
    case 0x06B1: goto L06B1;
    case 0x06B3: goto L06B3;
    case 0x06B5: goto L06B5;
    case 0x06B7: goto L06B7;
    case 0x06B9: goto L06B9;
    case 0x06BB: goto L06BB;
    case 0x06BD: goto L06BD;
    case 0x06BE: goto L06BE;
    case 0x06BF: goto L06BF;
    case 0x06C0: goto L06C0;
    case 0x06C1: goto L06C1;
    case 0x06C3: goto L06C3;
    case 0x06C5: goto L06C5;
    case 0x06C7: goto L06C7;
    case 0x06C9: goto L06C9;
    case 0x06CD: goto L06CD;
    case 0x06CF: goto L06CF;
    case 0x06D1: goto L06D1;
    case 0x06D3: goto L06D3;
    case 0x06D5: goto L06D5;
    case 0x06D7: goto L06D7;
    case 0x06D9: goto L06D9;
    case 0x06DB: goto L06DB;
    case 0x06DC: goto L06DC;
    case 0x06DD: goto L06DD;
    case 0x06DE: goto L06DE;
    case 0x06DF: goto L06DF;
    case 0x06E1: goto L06E1;
    case 0x06E3: goto L06E3;
    case 0x06E5: goto L06E5;
    case 0x06E7: goto L06E7;
    case 0x06EB: goto L06EB;
    case 0x06ED: goto L06ED;
    case 0x06EF: goto L06EF;
    case 0x06F1: goto L06F1;
    case 0x06F3: goto L06F3;
    case 0x06F5: goto L06F5;
    case 0x06F7: goto L06F7;
    case 0x06F9: goto L06F9;
    case 0x06FA: goto L06FA;
    case 0x06FB: goto L06FB;
    case 0x06FC: goto L06FC;
    case 0x06FD: goto L06FD;
    case 0x06FF: goto L06FF;
    case 0x0701: goto L0701;
    case 0x0703: goto L0703;
    case 0x0705: goto L0705;
    case 0x0709: goto L0709;
    case 0x070B: goto L070B;
    case 0x070D: goto L070D;
    case 0x070F: goto L070F;
    case 0x0711: goto L0711;
    case 0x0713: goto L0713;
    case 0x0715: goto L0715;
    case 0x0717: goto L0717;
    case 0x0718: goto L0718;
    case 0x0719: goto L0719;
    case 0x071A: goto L071A;
    case 0x071B: goto L071B;
    case 0x071D: goto L071D;
    case 0x071F: goto L071F;
    case 0x0721: goto L0721;
    case 0x0723: goto L0723;
    case 0x0727: goto L0727;
    case 0x0729: goto L0729;
    case 0x072B: goto L072B;
    case 0x072D: goto L072D;
    case 0x072F: goto L072F;
    case 0x0731: goto L0731;
    case 0x0733: goto L0733;
    case 0x0735: goto L0735;
    case 0x0736: goto L0736;
    case 0x0737: goto L0737;
    case 0x0738: goto L0738;
    case 0x0739: goto L0739;
    case 0x073B: goto L073B;
    case 0x073D: goto L073D;
    case 0x073F: goto L073F;
    case 0x0741: goto L0741;
    case 0x0745: goto L0745;
    case 0x0747: goto L0747;
    case 0x0749: goto L0749;
    case 0x074B: goto L074B;
    case 0x074D: goto L074D;
    case 0x074F: goto L074F;
    case 0x0751: goto L0751;
    case 0x0753: goto L0753;
    case 0x0754: goto L0754;
    case 0x0755: goto L0755;
    case 0x0756: goto L0756;
    case 0x0757: goto L0757;
    case 0x0759: goto L0759;
    case 0x075B: goto L075B;
    case 0x075D: goto L075D;
    case 0x075F: goto L075F;
    case 0x0763: goto L0763;
    case 0x0765: goto L0765;
    case 0x0767: goto L0767;
    case 0x0769: goto L0769;
    case 0x076B: goto L076B;
    case 0x076D: goto L076D;
    case 0x076F: goto L076F;
    case 0x0771: goto L0771;
    case 0x0772: goto L0772;
    case 0x0773: goto L0773;
    case 0x0774: goto L0774;
    case 0x0775: goto L0775;
    case 0x0777: goto L0777;
    case 0x0779: goto L0779;
    case 0x077B: goto L077B;
    case 0x077D: goto L077D;
    case 0x0781: goto L0781;
    case 0x0783: goto L0783;
    case 0x0785: goto L0785;
    case 0x0787: goto L0787;
    case 0x0789: goto L0789;
    case 0x078B: goto L078B;
    case 0x078D: goto L078D;
    case 0x078F: goto L078F;
    case 0x0790: goto L0790;
    case 0x0791: goto L0791;
    case 0x0792: goto L0792;
    case 0x0793: goto L0793;
    case 0x0795: goto L0795;
    case 0x0797: goto L0797;
    case 0x0799: goto L0799;
    case 0x079B: goto L079B;
    case 0x079F: goto L079F;
    case 0x07A1: goto L07A1;
    case 0x07A3: goto L07A3;
    case 0x07A5: goto L07A5;
    case 0x07A7: goto L07A7;
    case 0x07A9: goto L07A9;
    case 0x07AB: goto L07AB;
    case 0x07AD: goto L07AD;
    case 0x07AE: goto L07AE;
    case 0x07AF: goto L07AF;
    case 0x07B0: goto L07B0;
    case 0x07B1: goto L07B1;
    case 0x07B3: goto L07B3;
    case 0x07B5: goto L07B5;
    case 0x07B7: goto L07B7;
    case 0x07B9: goto L07B9;
    case 0x07BD: goto L07BD;
    case 0x07BF: goto L07BF;
    case 0x07C1: goto L07C1;
    case 0x07C3: goto L07C3;
    case 0x07C5: goto L07C5;
    case 0x07C7: goto L07C7;
    case 0x07C9: goto L07C9;
    case 0x07CB: goto L07CB;
    case 0x07CC: goto L07CC;
    case 0x07CD: goto L07CD;
    case 0x07CE: goto L07CE;
    case 0x07CF: goto L07CF;
    case 0x07D1: goto L07D1;
    case 0x07D3: goto L07D3;
    case 0x07D5: goto L07D5;
    case 0x07D7: goto L07D7;
    case 0x07DB: goto L07DB;
    case 0x07DD: goto L07DD;
    case 0x07DF: goto L07DF;
    case 0x07E1: goto L07E1;
    case 0x07E3: goto L07E3;
    case 0x07E5: goto L07E5;
    case 0x07E7: goto L07E7;
    case 0x07E9: goto L07E9;
    case 0x07EA: goto L07EA;
    case 0x07EB: goto L07EB;
    case 0x07EC: goto L07EC;
    case 0x07ED: goto L07ED;
    case 0x07EF: goto L07EF;
    case 0x07F1: goto L07F1;
    case 0x07F3: goto L07F3;
    case 0x07F5: goto L07F5;
    case 0x07F9: goto L07F9;
    case 0x07FB: goto L07FB;
    case 0x07FD: goto L07FD;
    case 0x07FF: goto L07FF;
    case 0x0801: goto L0801;
    case 0x0803: goto L0803;
    case 0x0805: goto L0805;
    case 0x0807: goto L0807;
    case 0x0808: goto L0808;
    case 0x0809: goto L0809;
    case 0x080A: goto L080A;
    case 0x080B: goto L080B;
    case 0x080D: goto L080D;
    case 0x080F: goto L080F;
    case 0x0811: goto L0811;
    case 0x0813: goto L0813;
    case 0x0817: goto L0817;
    case 0x0819: goto L0819;
    case 0x081B: goto L081B;
    case 0x081D: goto L081D;
    case 0x081F: goto L081F;
    case 0x0821: goto L0821;
    case 0x0823: goto L0823;
    case 0x0825: goto L0825;
    case 0x0826: goto L0826;
    case 0x0827: goto L0827;
    case 0x0828: goto L0828;
    case 0x0829: goto L0829;
    case 0x082B: goto L082B;
    case 0x082D: goto L082D;
    case 0x082F: goto L082F;
    case 0x0831: goto L0831;
    case 0x0835: goto L0835;
    case 0x0837: goto L0837;
    case 0x0839: goto L0839;
    case 0x083B: goto L083B;
    case 0x083D: goto L083D;
    case 0x083F: goto L083F;
    case 0x0841: goto L0841;
    case 0x0843: goto L0843;
    case 0x0844: goto L0844;
    case 0x0845: goto L0845;
    case 0x0846: goto L0846;
    case 0x0847: goto L0847;
    case 0x0849: goto L0849;
    case 0x084B: goto L084B;
    case 0x084D: goto L084D;
    case 0x084F: goto L084F;
    case 0x0853: goto L0853;
    case 0x0855: goto L0855;
    case 0x0857: goto L0857;
    case 0x0859: goto L0859;
    case 0x085B: goto L085B;
    case 0x085D: goto L085D;
    case 0x085F: goto L085F;
    case 0x0861: goto L0861;
    case 0x0862: goto L0862;
    case 0x0863: goto L0863;
    case 0x0864: goto L0864;
    case 0x0865: goto L0865;
    case 0x0867: goto L0867;
    case 0x0869: goto L0869;
    case 0x086B: goto L086B;
    case 0x086D: goto L086D;
    case 0x0871: goto L0871;
    case 0x0873: goto L0873;
    case 0x0875: goto L0875;
    case 0x0877: goto L0877;
    case 0x0879: goto L0879;
    case 0x087E: goto L087E;
    case 0x0880: goto L0880;
    case 0x0885: goto L0885;
    case 0x088A: goto L088A;
    case 0x088D: goto L088D;
    case 0x088E: goto L088E;
    case 0x088F: goto L088F;
    case 0x0894: goto L0894;
    case 0x0897: goto L0897;
    case 0x0899: goto L0899;
    case 0x089C: goto L089C;
    case 0x089F: goto L089F;
    case 0x08A3: goto L08A3;
    case 0x08A5: goto L08A5;
    case 0x08A7: goto L08A7;
    case 0x08AB: goto L08AB;
    case 0x08AD: goto L08AD;
    case 0x08AF: goto L08AF;
    case 0x08B1: goto L08B1;
    case 0x08B3: goto L08B3;
    case 0x08B5: goto L08B5;
    case 0x08B8: goto L08B8;
    case 0x08BA: goto L08BA;
    case 0x08BE: goto L08BE;
    case 0x08C0: goto L08C0;
    case 0x08C2: goto L08C2;
    case 0x08C4: goto L08C4;
    case 0x08C6: goto L08C6;
    case 0x08C8: goto L08C8;
    case 0x08CA: goto L08CA;
    case 0x08CB: goto L08CB;
    case 0x08CC: goto L08CC;
    case 0x08CE: goto L08CE;
    case 0x08D0: goto L08D0;
    case 0x08D2: goto L08D2;
    case 0x08D4: goto L08D4;
    case 0x08D6: goto L08D6;
    case 0x08D9: goto L08D9;
    case 0x08DB: goto L08DB;
    case 0x08DF: goto L08DF;
    case 0x08E1: goto L08E1;
    case 0x08E3: goto L08E3;
    case 0x08E5: goto L08E5;
    case 0x08E7: goto L08E7;
    case 0x08E9: goto L08E9;
    case 0x08EB: goto L08EB;
    case 0x08ED: goto L08ED;
    case 0x08EE: goto L08EE;
    case 0x08EF: goto L08EF;
    case 0x08F0: goto L08F0;
    case 0x08F1: goto L08F1;
    case 0x08F3: goto L08F3;
    case 0x08F5: goto L08F5;
    case 0x08F7: goto L08F7;
    case 0x08F9: goto L08F9;
    case 0x08FD: goto L08FD;
    case 0x08FF: goto L08FF;
    case 0x0901: goto L0901;
    case 0x0903: goto L0903;
    case 0x0905: goto L0905;
    case 0x0907: goto L0907;
    case 0x0909: goto L0909;
    case 0x090B: goto L090B;
    case 0x090C: goto L090C;
    case 0x090D: goto L090D;
    case 0x090E: goto L090E;
    case 0x090F: goto L090F;
    case 0x0911: goto L0911;
    case 0x0913: goto L0913;
    case 0x0915: goto L0915;
    case 0x0917: goto L0917;
    case 0x091B: goto L091B;
    case 0x091D: goto L091D;
    case 0x091F: goto L091F;
    case 0x0921: goto L0921;
    case 0x0923: goto L0923;
    case 0x0925: goto L0925;
    case 0x0927: goto L0927;
    case 0x0929: goto L0929;
    case 0x092A: goto L092A;
    case 0x092B: goto L092B;
    case 0x092C: goto L092C;
    case 0x092D: goto L092D;
    case 0x092F: goto L092F;
    case 0x0931: goto L0931;
    case 0x0933: goto L0933;
    case 0x0935: goto L0935;
    case 0x0939: goto L0939;
    case 0x093B: goto L093B;
    case 0x093D: goto L093D;
    case 0x093F: goto L093F;
    case 0x0941: goto L0941;
    case 0x0943: goto L0943;
    case 0x0945: goto L0945;
    case 0x0947: goto L0947;
    case 0x0948: goto L0948;
    case 0x0949: goto L0949;
    case 0x094A: goto L094A;
    case 0x094B: goto L094B;
    case 0x094D: goto L094D;
    case 0x094F: goto L094F;
    case 0x0951: goto L0951;
    case 0x0953: goto L0953;
    case 0x0957: goto L0957;
    case 0x0959: goto L0959;
    case 0x095B: goto L095B;
    case 0x095D: goto L095D;
    case 0x095F: goto L095F;
    case 0x0961: goto L0961;
    case 0x0963: goto L0963;
    case 0x0965: goto L0965;
    case 0x0966: goto L0966;
    case 0x0967: goto L0967;
    case 0x0968: goto L0968;
    case 0x0969: goto L0969;
    case 0x096B: goto L096B;
    case 0x096D: goto L096D;
    case 0x096F: goto L096F;
    case 0x0971: goto L0971;
    case 0x0975: goto L0975;
    case 0x0977: goto L0977;
    case 0x0979: goto L0979;
    case 0x097B: goto L097B;
    case 0x097D: goto L097D;
    case 0x097F: goto L097F;
    case 0x0981: goto L0981;
    case 0x0983: goto L0983;
    case 0x0984: goto L0984;
    case 0x0985: goto L0985;
    case 0x0986: goto L0986;
    case 0x0987: goto L0987;
    case 0x0989: goto L0989;
    case 0x098B: goto L098B;
    case 0x098D: goto L098D;
    case 0x098F: goto L098F;
    case 0x0993: goto L0993;
    case 0x0995: goto L0995;
    case 0x0997: goto L0997;
    case 0x0999: goto L0999;
    case 0x099B: goto L099B;
    case 0x099D: goto L099D;
    case 0x099F: goto L099F;
    case 0x09A1: goto L09A1;
    case 0x09A2: goto L09A2;
    case 0x09A3: goto L09A3;
    case 0x09A4: goto L09A4;
    case 0x09A5: goto L09A5;
    case 0x09A7: goto L09A7;
    case 0x09A9: goto L09A9;
    case 0x09AB: goto L09AB;
    case 0x09AD: goto L09AD;
    case 0x09B1: goto L09B1;
    case 0x09B3: goto L09B3;
    case 0x09B5: goto L09B5;
    case 0x09B7: goto L09B7;
    case 0x09B9: goto L09B9;
    case 0x09BB: goto L09BB;
    case 0x09BD: goto L09BD;
    case 0x09BF: goto L09BF;
    case 0x09C0: goto L09C0;
    case 0x09C1: goto L09C1;
    case 0x09C2: goto L09C2;
    case 0x09C3: goto L09C3;
    case 0x09C5: goto L09C5;
    case 0x09C7: goto L09C7;
    case 0x09C9: goto L09C9;
    case 0x09CB: goto L09CB;
    case 0x09CF: goto L09CF;
    case 0x09D1: goto L09D1;
    case 0x09D3: goto L09D3;
    case 0x09D5: goto L09D5;
    case 0x09D7: goto L09D7;
    case 0x09D9: goto L09D9;
    case 0x09DB: goto L09DB;
    case 0x09DD: goto L09DD;
    case 0x09DE: goto L09DE;
    case 0x09DF: goto L09DF;
    case 0x09E0: goto L09E0;
    case 0x09E1: goto L09E1;
    case 0x09E3: goto L09E3;
    case 0x09E5: goto L09E5;
    case 0x09E7: goto L09E7;
    case 0x09E9: goto L09E9;
    case 0x09ED: goto L09ED;
    case 0x09EF: goto L09EF;
    case 0x09F1: goto L09F1;
    case 0x09F3: goto L09F3;
    case 0x09F5: goto L09F5;
    case 0x09F7: goto L09F7;
    case 0x09F9: goto L09F9;
    case 0x09FB: goto L09FB;
    case 0x09FC: goto L09FC;
    case 0x09FD: goto L09FD;
    case 0x09FE: goto L09FE;
    case 0x09FF: goto L09FF;
    case 0x0A01: goto L0A01;
    case 0x0A03: goto L0A03;
    case 0x0A05: goto L0A05;
    case 0x0A07: goto L0A07;
    case 0x0A0B: goto L0A0B;
    case 0x0A0D: goto L0A0D;
    case 0x0A0F: goto L0A0F;
    case 0x0A11: goto L0A11;
    case 0x0A13: goto L0A13;
    case 0x0A15: goto L0A15;
    case 0x0A17: goto L0A17;
    case 0x0A19: goto L0A19;
    case 0x0A1A: goto L0A1A;
    case 0x0A1B: goto L0A1B;
    case 0x0A1C: goto L0A1C;
    case 0x0A1D: goto L0A1D;
    case 0x0A1F: goto L0A1F;
    case 0x0A21: goto L0A21;
    case 0x0A23: goto L0A23;
    case 0x0A25: goto L0A25;
    case 0x0A29: goto L0A29;
    case 0x0A2B: goto L0A2B;
    case 0x0A2D: goto L0A2D;
    case 0x0A2F: goto L0A2F;
    case 0x0A31: goto L0A31;
    case 0x0A33: goto L0A33;
    case 0x0A35: goto L0A35;
    case 0x0A37: goto L0A37;
    case 0x0A38: goto L0A38;
    case 0x0A39: goto L0A39;
    case 0x0A3A: goto L0A3A;
    case 0x0A3B: goto L0A3B;
    case 0x0A3D: goto L0A3D;
    case 0x0A3F: goto L0A3F;
    case 0x0A41: goto L0A41;
    case 0x0A43: goto L0A43;
    case 0x0A47: goto L0A47;
    case 0x0A49: goto L0A49;
    case 0x0A4B: goto L0A4B;
    case 0x0A4D: goto L0A4D;
    case 0x0A4F: goto L0A4F;
    case 0x0A51: goto L0A51;
    case 0x0A53: goto L0A53;
    case 0x0A55: goto L0A55;
    case 0x0A56: goto L0A56;
    case 0x0A57: goto L0A57;
    case 0x0A58: goto L0A58;
    case 0x0A59: goto L0A59;
    case 0x0A5B: goto L0A5B;
    case 0x0A5D: goto L0A5D;
    case 0x0A5F: goto L0A5F;
    case 0x0A61: goto L0A61;
    case 0x0A65: goto L0A65;
    case 0x0A67: goto L0A67;
    case 0x0A69: goto L0A69;
    case 0x0A6B: goto L0A6B;
    case 0x0A6D: goto L0A6D;
    case 0x0A6F: goto L0A6F;
    case 0x0A71: goto L0A71;
    case 0x0A73: goto L0A73;
    case 0x0A74: goto L0A74;
    case 0x0A75: goto L0A75;
    case 0x0A76: goto L0A76;
    case 0x0A77: goto L0A77;
    case 0x0A79: goto L0A79;
    case 0x0A7B: goto L0A7B;
    case 0x0A7D: goto L0A7D;
    case 0x0A7F: goto L0A7F;
    case 0x0A83: goto L0A83;
    case 0x0A85: goto L0A85;
    case 0x0A87: goto L0A87;
    case 0x0A89: goto L0A89;
    case 0x0A8B: goto L0A8B;
    case 0x0A8D: goto L0A8D;
    case 0x0A8F: goto L0A8F;
    case 0x0A91: goto L0A91;
    case 0x0A92: goto L0A92;
    case 0x0A93: goto L0A93;
    case 0x0A94: goto L0A94;
    case 0x0A95: goto L0A95;
    case 0x0A97: goto L0A97;
    case 0x0A99: goto L0A99;
    case 0x0A9B: goto L0A9B;
    case 0x0A9D: goto L0A9D;
    case 0x0AA1: goto L0AA1;
    case 0x0AA3: goto L0AA3;
    case 0x0AA5: goto L0AA5;
    case 0x0AA7: goto L0AA7;
    case 0x0AA9: goto L0AA9;
    case 0x0AAB: goto L0AAB;
    case 0x0AAD: goto L0AAD;
    case 0x0AAF: goto L0AAF;
    case 0x0AB0: goto L0AB0;
    case 0x0AB1: goto L0AB1;
    case 0x0AB2: goto L0AB2;
    case 0x0AB3: goto L0AB3;
    case 0x0AB5: goto L0AB5;
    case 0x0AB7: goto L0AB7;
    case 0x0AB9: goto L0AB9;
    case 0x0ABB: goto L0ABB;
    case 0x0ABF: goto L0ABF;
    case 0x0AC1: goto L0AC1;
    case 0x0AC3: goto L0AC3;
    case 0x0AC5: goto L0AC5;
    case 0x0AC7: goto L0AC7;
    case 0x0AC9: goto L0AC9;
    case 0x0ACB: goto L0ACB;
    case 0x0ACD: goto L0ACD;
    case 0x0ACE: goto L0ACE;
    case 0x0ACF: goto L0ACF;
    case 0x0AD0: goto L0AD0;
    case 0x0AD1: goto L0AD1;
    case 0x0AD3: goto L0AD3;
    case 0x0AD5: goto L0AD5;
    case 0x0AD7: goto L0AD7;
    case 0x0AD9: goto L0AD9;
    case 0x0ADD: goto L0ADD;
    case 0x0ADF: goto L0ADF;
    case 0x0AE1: goto L0AE1;
    case 0x0AE3: goto L0AE3;
    case 0x0AE5: goto L0AE5;
    case 0x0AE7: goto L0AE7;
    case 0x0AE9: goto L0AE9;
    case 0x0AEB: goto L0AEB;
    case 0x0AEC: goto L0AEC;
    case 0x0AED: goto L0AED;
    case 0x0AEE: goto L0AEE;
    case 0x0AEF: goto L0AEF;
    case 0x0AF1: goto L0AF1;
    case 0x0AF3: goto L0AF3;
    case 0x0AF5: goto L0AF5;
    case 0x0AF7: goto L0AF7;
    case 0x0AFB: goto L0AFB;
    case 0x0AFD: goto L0AFD;
    case 0x0AFF: goto L0AFF;
    case 0x0B01: goto L0B01;
    case 0x0B03: goto L0B03;
    case 0x0B05: goto L0B05;
    case 0x0B07: goto L0B07;
    case 0x0B09: goto L0B09;
    case 0x0B0A: goto L0B0A;
    case 0x0B0B: goto L0B0B;
    case 0x0B0C: goto L0B0C;
    case 0x0B0D: goto L0B0D;
    case 0x0B0F: goto L0B0F;
    case 0x0B11: goto L0B11;
    case 0x0B13: goto L0B13;
    case 0x0B15: goto L0B15;
    case 0x0B19: goto L0B19;
    case 0x0B1B: goto L0B1B;
    case 0x0B1D: goto L0B1D;
    case 0x0B1F: goto L0B1F;
    case 0x0B21: goto L0B21;
    case 0x0B23: goto L0B23;
    case 0x0B25: goto L0B25;
    case 0x0B27: goto L0B27;
    case 0x0B28: goto L0B28;
    case 0x0B29: goto L0B29;
    case 0x0B2A: goto L0B2A;
    case 0x0B2B: goto L0B2B;
    case 0x0B2D: goto L0B2D;
    case 0x0B2F: goto L0B2F;
    case 0x0B31: goto L0B31;
    case 0x0B33: goto L0B33;
    case 0x0B37: goto L0B37;
    case 0x0B39: goto L0B39;
    case 0x0B3B: goto L0B3B;
    case 0x0B3D: goto L0B3D;
    case 0x0B3F: goto L0B3F;
    case 0x0B41: goto L0B41;
    case 0x0B43: goto L0B43;
    case 0x0B45: goto L0B45;
    case 0x0B46: goto L0B46;
    case 0x0B47: goto L0B47;
    case 0x0B48: goto L0B48;
    case 0x0B49: goto L0B49;
    case 0x0B4B: goto L0B4B;
    case 0x0B4D: goto L0B4D;
    case 0x0B4F: goto L0B4F;
    case 0x0B51: goto L0B51;
    case 0x0B55: goto L0B55;
    case 0x0B57: goto L0B57;
    case 0x0B59: goto L0B59;
    case 0x0B5B: goto L0B5B;
    case 0x0B5D: goto L0B5D;
    case 0x0B5F: goto L0B5F;
    case 0x0B61: goto L0B61;
    case 0x0B63: goto L0B63;
    case 0x0B64: goto L0B64;
    case 0x0B65: goto L0B65;
    case 0x0B66: goto L0B66;
    case 0x0B67: goto L0B67;
    case 0x0B69: goto L0B69;
    case 0x0B6B: goto L0B6B;
    case 0x0B6D: goto L0B6D;
    case 0x0B6F: goto L0B6F;
    case 0x0B73: goto L0B73;
    case 0x0B75: goto L0B75;
    case 0x0B77: goto L0B77;
    case 0x0B79: goto L0B79;
    case 0x0B7B: goto L0B7B;
    case 0x0B7D: goto L0B7D;
    case 0x0B7F: goto L0B7F;
    case 0x0B81: goto L0B81;
    case 0x0B82: goto L0B82;
    case 0x0B83: goto L0B83;
    case 0x0B84: goto L0B84;
    case 0x0B85: goto L0B85;
    case 0x0B87: goto L0B87;
    case 0x0B89: goto L0B89;
    case 0x0B8B: goto L0B8B;
    case 0x0B8D: goto L0B8D;
    case 0x0B91: goto L0B91;
    case 0x0B93: goto L0B93;
    case 0x0B95: goto L0B95;
    case 0x0B97: goto L0B97;
    case 0x0B99: goto L0B99;
    case 0x0B9B: goto L0B9B;
    case 0x0B9D: goto L0B9D;
    case 0x0B9F: goto L0B9F;
    case 0x0BA0: goto L0BA0;
    case 0x0BA1: goto L0BA1;
    case 0x0BA2: goto L0BA2;
    case 0x0BA3: goto L0BA3;
    case 0x0BA5: goto L0BA5;
    case 0x0BA7: goto L0BA7;
    case 0x0BA9: goto L0BA9;
    case 0x0BAB: goto L0BAB;
    case 0x0BAF: goto L0BAF;
    case 0x0BB1: goto L0BB1;
    case 0x0BB3: goto L0BB3;
    case 0x0BB5: goto L0BB5;
    case 0x0BB7: goto L0BB7;
    case 0x0BB9: goto L0BB9;
    case 0x0BBB: goto L0BBB;
    case 0x0BBD: goto L0BBD;
    case 0x0BBE: goto L0BBE;
    case 0x0BBF: goto L0BBF;
    case 0x0BC0: goto L0BC0;
    case 0x0BC1: goto L0BC1;
    case 0x0BC3: goto L0BC3;
    case 0x0BC5: goto L0BC5;
    case 0x0BC7: goto L0BC7;
    case 0x0BC9: goto L0BC9;
    case 0x0BCD: goto L0BCD;
    case 0x0BCF: goto L0BCF;
    case 0x0BD1: goto L0BD1;
    case 0x0BD3: goto L0BD3;
    case 0x0BD5: goto L0BD5;
    case 0x0BD7: goto L0BD7;
    case 0x0BD9: goto L0BD9;
    case 0x0BDB: goto L0BDB;
    case 0x0BDC: goto L0BDC;
    case 0x0BDD: goto L0BDD;
    case 0x0BDE: goto L0BDE;
    case 0x0BDF: goto L0BDF;
    case 0x0BE1: goto L0BE1;
    case 0x0BE3: goto L0BE3;
    case 0x0BE5: goto L0BE5;
    case 0x0BE7: goto L0BE7;
    case 0x0BEB: goto L0BEB;
    case 0x0BED: goto L0BED;
    case 0x0BEF: goto L0BEF;
    case 0x0BF1: goto L0BF1;
    case 0x0BF3: goto L0BF3;
    case 0x0BF5: goto L0BF5;
    case 0x0BF7: goto L0BF7;
    case 0x0BF9: goto L0BF9;
    case 0x0BFA: goto L0BFA;
    case 0x0BFB: goto L0BFB;
    case 0x0BFC: goto L0BFC;
    case 0x0BFD: goto L0BFD;
    case 0x0BFF: goto L0BFF;
    case 0x0C01: goto L0C01;
    case 0x0C03: goto L0C03;
    case 0x0C05: goto L0C05;
    case 0x0C09: goto L0C09;
    case 0x0C0B: goto L0C0B;
    case 0x0C0D: goto L0C0D;
    case 0x0C0F: goto L0C0F;
    case 0x0C14: goto L0C14;
    case 0x0C16: goto L0C16;
    case 0x0C1B: goto L0C1B;
    case 0x0C20: goto L0C20;
    case 0x0C23: goto L0C23;
    case 0x0C24: goto L0C24;
    case 0x0C25: goto L0C25;
    case 0x0C28: goto L0C28;
    case 0x0C2A: goto L0C2A;
    case 0x0C2B: goto L0C2B;
    case 0x0C2D: goto L0C2D;
    case 0x0C2F: goto L0C2F;
    case 0x0C31: goto L0C31;
    case 0x0C33: goto L0C33;
    case 0x0C34: goto L0C34;
    case 0x0C36: goto L0C36;
    case 0x0C39: goto L0C39;
    case 0x0C3B: goto L0C3B;
    case 0x0C3D: goto L0C3D;
    case 0x0C3F: goto L0C3F;
    case 0x0C41: goto L0C41;
    case 0x0C43: goto L0C43;
    case 0x0C45: goto L0C45;
    case 0x0C47: goto L0C47;
    case 0x0C4B: goto L0C4B;
    case 0x0C4D: goto L0C4D;
    case 0x0C4F: goto L0C4F;
    case 0x0C51: goto L0C51;
    case 0x0C53: goto L0C53;
    case 0x0C56: goto L0C56;
    case 0x0C5A: goto L0C5A;
    case 0x0C5D: goto L0C5D;
    case 0x0C5F: goto L0C5F;
    case 0x0C61: goto L0C61;
    case 0x0C63: goto L0C63;
    case 0x0C65: goto L0C65;
    case 0x0C67: goto L0C67;
    case 0x0C6B: goto L0C6B;
    case 0x0C6E: goto L0C6E;
    case 0x0C71: goto L0C71;
    case 0x0C74: goto L0C74;
    case 0x0C76: goto L0C76;
    case 0x0C77: goto L0C77;
    case 0x0C78: goto L0C78;
    case 0x0C79: goto L0C79;
    case 0x0C7A: goto L0C7A;
    case 0x0C7B: goto L0C7B;
    case 0x0C7C: goto L0C7C;
    case 0x0C7F: goto L0C7F;
    case 0x0C83: goto L0C83;
    case 0x0C86: goto L0C86;
    case 0x0C89: goto L0C89;
    case 0x0C8B: goto L0C8B;
    case 0x0C8E: goto L0C8E;
    case 0x0C90: goto L0C90;
    case 0x0C92: goto L0C92;
    case 0x0C94: goto L0C94;
    case 0x0C96: goto L0C96;
    case 0x0C99: goto L0C99;
    case 0x0C9C: goto L0C9C;
    case 0x0C9E: goto L0C9E;
    case 0x0CA1: goto L0CA1;
    case 0x0CA4: goto L0CA4;
    case 0x0CA6: goto L0CA6;
    case 0x0CA9: goto L0CA9;
    case 0x0CAC: goto L0CAC;
    case 0x0CAE: goto L0CAE;
    case 0x0CB1: goto L0CB1;
    case 0x0CB4: goto L0CB4;
    case 0x0CB6: goto L0CB6;
    case 0x0CB9: goto L0CB9;
    case 0x0CBC: goto L0CBC;
    case 0x0CBE: goto L0CBE;
    case 0x0CC1: goto L0CC1;
    case 0x0CC3: goto L0CC3;
    case 0x0CC5: goto L0CC5;
    case 0x0CC7: goto L0CC7;
    case 0x0CCB: goto L0CCB;
    case 0x0CCE: goto L0CCE;
    case 0x0CD0: goto L0CD0;
    case 0x0CD3: goto L0CD3;
    case 0x0CD6: goto L0CD6;
    case 0x0CD8: goto L0CD8;
    case 0x0CDA: goto L0CDA;
    case 0x0CDC: goto L0CDC;
    case 0x0CDE: goto L0CDE;
    case 0x0CE0: goto L0CE0;
    case 0x0CE2: goto L0CE2;
    case 0x0CE5: goto L0CE5;
    case 0x0CE8: goto L0CE8;
    case 0x0CEB: goto L0CEB;
    case 0x0CEE: goto L0CEE;
    case 0x0CF1: goto L0CF1;
    case 0x0CF4: goto L0CF4;
    case 0x0CF7: goto L0CF7;
    case 0x0CFA: goto L0CFA;
    case 0x0CFD: goto L0CFD;
    case 0x0D00: goto L0D00;
    case 0x0D03: goto L0D03;
    case 0x0D06: goto L0D06;
    case 0x0D08: goto L0D08;
    case 0x0D0A: goto L0D0A;
    case 0x0D0C: goto L0D0C;
    case 0x0D0E: goto L0D0E;
    case 0x0D10: goto L0D10;
    case 0x0D12: goto L0D12;
    case 0x0D14: goto L0D14;
    case 0x0D16: goto L0D16;
    case 0x0D18: goto L0D18;
    case 0x0D1A: goto L0D1A;
    case 0x0D1C: goto L0D1C;
    case 0x0D1E: goto L0D1E;
    case 0x0D20: goto L0D20;
    case 0x0D22: goto L0D22;
    case 0x0D24: goto L0D24;
    case 0x0D26: goto L0D26;
    case 0x0D28: goto L0D28;
    case 0x0D2A: goto L0D2A;
    case 0x0D2C: goto L0D2C;
    case 0x0D2E: goto L0D2E;
    case 0x0D30: goto L0D30;
    case 0x0D32: goto L0D32;
    case 0x0D34: goto L0D34;
    case 0x0D36: goto L0D36;
    case 0x0D38: goto L0D38;
    case 0x0D3A: goto L0D3A;
    case 0x0D3C: goto L0D3C;
    case 0x0D3E: goto L0D3E;
    case 0x0D40: goto L0D40;
    case 0x0D42: goto L0D42;
    case 0x0D44: goto L0D44;
    case 0x0D46: goto L0D46;
    case 0x0D48: goto L0D48;
    case 0x0D4A: goto L0D4A;
    case 0x0D4C: goto L0D4C;
    case 0x0D4F: goto L0D4F;
    case 0x0D51: goto L0D51;
    case 0x0D53: goto L0D53;
    case 0x0D55: goto L0D55;
    case 0x0D57: goto L0D57;
    case 0x0D59: goto L0D59;
    case 0x0D5B: goto L0D5B;
    case 0x0D5D: goto L0D5D;
    case 0x0D5F: goto L0D5F;
    case 0x0D61: goto L0D61;
    case 0x0D63: goto L0D63;
    case 0x0D65: goto L0D65;
    case 0x0D67: goto L0D67;
    case 0x0D69: goto L0D69;
    case 0x0D6B: goto L0D6B;
    case 0x0D6D: goto L0D6D;
    case 0x0D6F: goto L0D6F;
    case 0x0D71: goto L0D71;
    case 0x0D73: goto L0D73;
    case 0x0D75: goto L0D75;
    case 0x0D77: goto L0D77;
    case 0x0D79: goto L0D79;
    case 0x0D7B: goto L0D7B;
    case 0x0D7D: goto L0D7D;
    case 0x0D7F: goto L0D7F;
    case 0x0D81: goto L0D81;
    case 0x0D83: goto L0D83;
    case 0x0D85: goto L0D85;
    case 0x0D87: goto L0D87;
    case 0x0D89: goto L0D89;
    case 0x0D8B: goto L0D8B;
    case 0x0D8D: goto L0D8D;
    case 0x0D8F: goto L0D8F;
    case 0x0D91: goto L0D91;
    case 0x0D94: goto L0D94;
    case 0x0D96: goto L0D96;
    case 0x0D99: goto L0D99;
    case 0x0D9C: goto L0D9C;
    case 0x0D9F: goto L0D9F;
    case 0x0DA0: goto L0DA0;
    case 0x0DA2: goto L0DA2;
    case 0x0DA4: goto L0DA4;
    case 0x0DA6: goto L0DA6;
    case 0x0DA9: goto L0DA9;
    case 0x0DAC: goto L0DAC;
    case 0x0DAF: goto L0DAF;
    case 0x0DB1: goto L0DB1;
    case 0x0DB3: goto L0DB3;
    case 0x0DB5: goto L0DB5;
    case 0x0DB7: goto L0DB7;
    case 0x0DB9: goto L0DB9;
    case 0x0DBB: goto L0DBB;
    case 0x0DBE: goto L0DBE;
    case 0x0DC1: goto L0DC1;
    case 0x0DC4: goto L0DC4;
    case 0x0DC7: goto L0DC7;
    case 0x0DCA: goto L0DCA;
    case 0x0DCD: goto L0DCD;
    case 0x0DD0: goto L0DD0;
    case 0x0DD3: goto L0DD3;
    case 0x0DD6: goto L0DD6;
    case 0x0DD9: goto L0DD9;
    case 0x0DDC: goto L0DDC;
    case 0x0DDF: goto L0DDF;
    case 0x0DE2: goto L0DE2;
    case 0x0DE3: goto L0DE3;
    case 0x0DE5: goto L0DE5;
    case 0x0DE7: goto L0DE7;
    case 0x0DE8: goto L0DE8;
    case 0x0DE9: goto L0DE9;
    case 0x0DEA: goto L0DEA;
    case 0x0DEB: goto L0DEB;
    case 0x0DEC: goto L0DEC;
    case 0x0DEF: goto L0DEF;
    case 0x0DF2: goto L0DF2;
    case 0x0DF4: goto L0DF4;
    case 0x0DF6: goto L0DF6;
    case 0x0DF8: goto L0DF8;
    case 0x0DFB: goto L0DFB;
    case 0x0DFE: goto L0DFE;
    case 0x0E01: goto L0E01;
    case 0x0E02: goto L0E02;
    case 0x0E04: goto L0E04;
    case 0x0E06: goto L0E06;
    case 0x0E08: goto L0E08;
    case 0x0E0B: goto L0E0B;
    case 0x0E0F: goto L0E0F;
    case 0x0E11: goto L0E11;
    case 0x0E15: goto L0E15;
    case 0x0E18: goto L0E18;
    case 0x0E1B: goto L0E1B;
    case 0x0E1E: goto L0E1E;
    case 0x0E22: goto L0E22;
    case 0x0E24: goto L0E24;
    case 0x0E28: goto L0E28;
    case 0x0E29: goto L0E29;
    case 0x0E2C: goto L0E2C;
    case 0x0E2E: goto L0E2E;
    case 0x0E30: goto L0E30;
    case 0x0E33: goto L0E33;
    case 0x0E34: goto L0E34;
    case 0x0E38: goto L0E38;
    case 0x0E3A: goto L0E3A;
    case 0x0E3E: goto L0E3E;
    case 0x0E40: goto L0E40;
    case 0x0E42: goto L0E42;
    case 0x0E44: goto L0E44;
    case 0x0E47: goto L0E47;
    case 0x0E48: goto L0E48;
    case 0x0E4C: goto L0E4C;
    case 0x0E4D: goto L0E4D;
    case 0x0E50: goto L0E50;
    case 0x0E52: goto L0E52;
    case 0x0E54: goto L0E54;
    case 0x0E56: goto L0E56;
    case 0x0E57: goto L0E57;
    case 0x0E59: goto L0E59;
    case 0x0E5C: goto L0E5C;
    case 0x0E5F: goto L0E5F;
    case 0x0E63: goto L0E63;
    case 0x0E65: goto L0E65;
    case 0x0E67: goto L0E67;
    case 0x0E6A: goto L0E6A;
    case 0x0E6F: goto L0E6F;
    case 0x0E71: goto L0E71;
    case 0x0E75: goto L0E75;
    case 0x0E77: goto L0E77;
    case 0x0E79: goto L0E79;
    case 0x0E7B: goto L0E7B;
    case 0x0E7F: goto L0E7F;
    case 0x0E81: goto L0E81;
    case 0x0E85: goto L0E85;
    case 0x0E8A: goto L0E8A;
    case 0x0E8C: goto L0E8C;
    case 0x0E8F: goto L0E8F;
    case 0x0E92: goto L0E92;
    case 0x0E94: goto L0E94;
    case 0x0E97: goto L0E97;
    case 0x0E9C: goto L0E9C;
    case 0x0E9E: goto L0E9E;
    case 0x0EA0: goto L0EA0;
    case 0x0EA2: goto L0EA2;
    case 0x0EA5: goto L0EA5;
    case 0x0EA9: goto L0EA9;
    case 0x0EAD: goto L0EAD;
    case 0x0EB0: goto L0EB0;
    case 0x0EB4: goto L0EB4;
    case 0x0EB7: goto L0EB7;
    case 0x0EB9: goto L0EB9;
    case 0x0EBB: goto L0EBB;
    case 0x0EBF: goto L0EBF;
    case 0x0EC2: goto L0EC2;
    case 0x0EC4: goto L0EC4;
    case 0x0EC6: goto L0EC6;
    case 0x0EC8: goto L0EC8;
    case 0x0ECC: goto L0ECC;
    case 0x0ECE: goto L0ECE;
    case 0x0ED0: goto L0ED0;
    case 0x0ED2: goto L0ED2;
    case 0x0ED5: goto L0ED5;
    case 0x0ED7: goto L0ED7;
    case 0x0ED9: goto L0ED9;
    case 0x0EDC: goto L0EDC;
    case 0x0EDE: goto L0EDE;
    case 0x0EE2: goto L0EE2;
    case 0x0EE4: goto L0EE4;
    case 0x0EE6: goto L0EE6;
    case 0x0EE9: goto L0EE9;
    case 0x0EEB: goto L0EEB;
    case 0x0EED: goto L0EED;
    case 0x0EEE: goto L0EEE;
    case 0x0EEF: goto L0EEF;
    case 0x0EF2: goto L0EF2;
    case 0x0EF3: goto L0EF3;
    case 0x0EF4: goto L0EF4;
    case 0x0EF7: goto L0EF7;
    case 0x0EF8: goto L0EF8;
    case 0x0EF9: goto L0EF9;
    case 0x0EFC: goto L0EFC;
    case 0x0EFF: goto L0EFF;
    case 0x0F00: goto L0F00;
    case 0x0F01: goto L0F01;
    case 0x0F06: goto L0F06;
    case 0x0F08: goto L0F08;
    case 0x0F0B: goto L0F0B;
    case 0x0F0F: goto L0F0F;
    case 0x0F11: goto L0F11;
    case 0x0F15: goto L0F15;
    case 0x0F17: goto L0F17;
    case 0x0F1B: goto L0F1B;
    case 0x0F1D: goto L0F1D;
    case 0x0F21: goto L0F21;
    case 0x0F24: goto L0F24;
    case 0x0F26: goto L0F26;
    case 0x0F2A: goto L0F2A;
    case 0x0F2C: goto L0F2C;
    case 0x0F2D: goto L0F2D;
    case 0x0F2E: goto L0F2E;
    case 0x0F2F: goto L0F2F;
    case 0x0F33: goto L0F33;
    case 0x0F35: goto L0F35;
    case 0x0F36: goto L0F36;
    case 0x0F37: goto L0F37;
    case 0x0F38: goto L0F38;
    case 0x0F3B: goto L0F3B;
    case 0x0F3F: goto L0F3F;
    case 0x0F41: goto L0F41;
    case 0x0F44: goto L0F44;
    case 0x0F48: goto L0F48;
    case 0x0F4A: goto L0F4A;
    case 0x0F4E: goto L0F4E;
    case 0x0F50: goto L0F50;
    case 0x0F55: goto L0F55;
    case 0x0F5B: goto L0F5B;
    case 0x0F5E: goto L0F5E;
    case 0x0F62: goto L0F62;
    case 0x0F64: goto L0F64;
    case 0x0F66: goto L0F66;
    case 0x0F69: goto L0F69;
    case 0x0F6B: goto L0F6B;
    case 0x0F6E: goto L0F6E;
    case 0x0F70: goto L0F70;
    case 0x0F72: goto L0F72;
    case 0x0F77: goto L0F77;
    case 0x0F7A: goto L0F7A;
    case 0x0F7E: goto L0F7E;
    case 0x0F80: goto L0F80;
    case 0x0F84: goto L0F84;
    case 0x0F86: goto L0F86;
    case 0x0F87: goto L0F87;
    case 0x0F89: goto L0F89;
    case 0x0F8B: goto L0F8B;
    case 0x0F8F: goto L0F8F;
    case 0x0F91: goto L0F91;
    case 0x0F95: goto L0F95;
    case 0x0F97: goto L0F97;
    case 0x0F99: goto L0F99;
    case 0x0F9C: goto L0F9C;
    case 0x0F9E: goto L0F9E;
    case 0x0FA0: goto L0FA0;
    case 0x0FA1: goto L0FA1;
    case 0x0FA4: goto L0FA4;
    case 0x0FA6: goto L0FA6;
    case 0x0FAA: goto L0FAA;
    case 0x0FAE: goto L0FAE;
    case 0x0FB3: goto L0FB3;
    case 0x0FB6: goto L0FB6;
    case 0x0FBC: goto L0FBC;
    case 0x0FBF: goto L0FBF;
    case 0x0FC3: goto L0FC3;
    case 0x0FC5: goto L0FC5;
    case 0x0FC7: goto L0FC7;
    case 0x0FCA: goto L0FCA;
    case 0x0FCC: goto L0FCC;
    case 0x0FCF: goto L0FCF;
    case 0x0FD2: goto L0FD2;
    case 0x0FD6: goto L0FD6;
    case 0x0FDA: goto L0FDA;
    case 0x0FDC: goto L0FDC;
    case 0x0FE0: goto L0FE0;
    case 0x0FE2: goto L0FE2;
    case 0x0FE5: goto L0FE5;
    case 0x0FE7: goto L0FE7;
    case 0x0FEB: goto L0FEB;
    case 0x0FED: goto L0FED;
    case 0x0FF0: goto L0FF0;
    case 0x0FF2: goto L0FF2;
    case 0x0FF6: goto L0FF6;
    case 0x0FFA: goto L0FFA;
    case 0x0FFE: goto L0FFE;
    case 0x1001: goto L1001;
    case 0x1004: goto L1004;
    case 0x1008: goto L1008;
    case 0x100A: goto L100A;
    case 0x100C: goto L100C;
    case 0x100E: goto L100E;
    case 0x1010: goto L1010;
    case 0x1014: goto L1014;
    case 0x1018: goto L1018;
    case 0x101C: goto L101C;
    case 0x101F: goto L101F;
    case 0x1022: goto L1022;
    case 0x1024: goto L1024;
    case 0x1026: goto L1026;
    case 0x1028: goto L1028;
    case 0x102B: goto L102B;
    case 0x102D: goto L102D;
    case 0x102F: goto L102F;
    case 0x1031: goto L1031;
    case 0x1034: goto L1034;
    case 0x1036: goto L1036;
    case 0x1039: goto L1039;
    case 0x103A: goto L103A;
    case 0x103D: goto L103D;
    case 0x1040: goto L1040;
    case 0x1043: goto L1043;
    case 0x1045: goto L1045;
    case 0x1047: goto L1047;
    case 0x104B: goto L104B;
    case 0x104D: goto L104D;
    case 0x104F: goto L104F;
    case 0x1053: goto L1053;
    case 0x1057: goto L1057;
    case 0x105B: goto L105B;
    case 0x105F: goto L105F;
    case 0x1062: goto L1062;
    case 0x1065: goto L1065;
    case 0x1069: goto L1069;
    case 0x106B: goto L106B;
    case 0x106D: goto L106D;
    case 0x106F: goto L106F;
    case 0x1071: goto L1071;
    case 0x1073: goto L1073;
    case 0x1078: goto L1078;
    case 0x107A: goto L107A;
    case 0x107D: goto L107D;
    case 0x107F: goto L107F;
    case 0x1081: goto L1081;
    case 0x1085: goto L1085;
    case 0x1087: goto L1087;
    case 0x108B: goto L108B;
    case 0x108F: goto L108F;
    case 0x1092: goto L1092;
    case 0x1095: goto L1095;
    case 0x1099: goto L1099;
    case 0x109B: goto L109B;
    case 0x109D: goto L109D;
    case 0x109F: goto L109F;
    case 0x10A1: goto L10A1;
    case 0x10A6: goto L10A6;
    case 0x10A7: goto L10A7;
    case 0x10A8: goto L10A8;
    case 0x10AC: goto L10AC;
    case 0x10AF: goto L10AF;
    case 0x10B3: goto L10B3;
    case 0x10B7: goto L10B7;
    case 0x10BB: goto L10BB;
    case 0x10BD: goto L10BD;
    case 0x10C0: goto L10C0;
    case 0x10C4: goto L10C4;
    case 0x10C8: goto L10C8;
    case 0x10CB: goto L10CB;
    case 0x10CE: goto L10CE;
    case 0x10D4: goto L10D4;
    case 0x10D8: goto L10D8;
    case 0x10DB: goto L10DB;
    case 0x10DE: goto L10DE;
    case 0x10DF: goto L10DF;
    case 0x10E0: goto L10E0;
    case 0x10E1: goto L10E1;
    case 0x10E2: goto L10E2;
    case 0x10E5: goto L10E5;
    case 0x10E9: goto L10E9;
    case 0x10EC: goto L10EC;
    case 0x10F0: goto L10F0;
    case 0x10F3: goto L10F3;
    case 0x10F4: goto L10F4;
    case 0x10F8: goto L10F8;
    case 0x10FA: goto L10FA;
    case 0x10FD: goto L10FD;
    case 0x1100: goto L1100;
    case 0x1103: goto L1103;
    case 0x1105: goto L1105;
    case 0x1109: goto L1109;
    case 0x110C: goto L110C;
    case 0x110E: goto L110E;
    case 0x1111: goto L1111;
    case 0x1112: goto L1112;
    case 0x1113: goto L1113;
    case 0x1116: goto L1116;
    case 0x1118: goto L1118;
    case 0x1119: goto L1119;
    case 0x111B: goto L111B;
    case 0x111D: goto L111D;
    case 0x111E: goto L111E;
    case 0x1120: goto L1120;
    case 0x1121: goto L1121;
    case 0x1122: goto L1122;
    case 0x1123: goto L1123;
    case 0x1124: goto L1124;
    case 0x1125: goto L1125;
    case 0x1128: goto L1128;
    case 0x112A: goto L112A;
    case 0x112B: goto L112B;
    case 0x112D: goto L112D;
    case 0x112F: goto L112F;
    case 0x1130: goto L1130;
    case 0x1132: goto L1132;
    case 0x1133: goto L1133;
    case 0x1134: goto L1134;
    case 0x1135: goto L1135;
    case 0x1136: goto L1136;
    case 0x1137: goto L1137;
    case 0x113A: goto L113A;
    case 0x113C: goto L113C;
    case 0x113D: goto L113D;
    case 0x113F: goto L113F;
    case 0x1141: goto L1141;
    case 0x1142: goto L1142;
    case 0x1144: goto L1144;
    case 0x1145: goto L1145;
    case 0x1146: goto L1146;
    case 0x1147: goto L1147;
    case 0x1149: goto L1149;
    case 0x114B: goto L114B;
    case 0x114D: goto L114D;
    case 0x114F: goto L114F;
    case 0x1151: goto L1151;
    case 0x1153: goto L1153;
    case 0x1156: goto L1156;
    case 0x1158: goto L1158;
    case 0x115C: goto L115C;
    case 0x1160: goto L1160;
    case 0x1163: goto L1163;
    case 0x1167: goto L1167;
    case 0x116B: goto L116B;
    case 0x116C: goto L116C;
    case 0x116D: goto L116D;
    case 0x1171: goto L1171;
    case 0x1174: goto L1174;
    case 0x1176: goto L1176;
    case 0x1178: goto L1178;
    case 0x117B: goto L117B;
    case 0x117E: goto L117E;
    case 0x1182: goto L1182;
    case 0x1186: goto L1186;
    case 0x118A: goto L118A;
    case 0x118E: goto L118E;
    case 0x1192: goto L1192;
    case 0x1196: goto L1196;
    case 0x119A: goto L119A;
    case 0x119B: goto L119B;
    case 0x119C: goto L119C;
    case 0x119E: goto L119E;
    case 0x11A1: goto L11A1;
    case 0x11A6: goto L11A6;
    case 0x11A8: goto L11A8;
    case 0x11AA: goto L11AA;
    case 0x11AF: goto L11AF;
    case 0x11B2: goto L11B2;
    case 0x11B4: goto L11B4;
    case 0x11B7: goto L11B7;
    case 0x11B9: goto L11B9;
    case 0x11BC: goto L11BC;
    case 0x11BE: goto L11BE;
    case 0x11C1: goto L11C1;
    case 0x11C3: goto L11C3;
    case 0x11C5: goto L11C5;
    case 0x11C8: goto L11C8;
    case 0x11CA: goto L11CA;
    case 0x11CC: goto L11CC;
    case 0x11CE: goto L11CE;
    case 0x11D3: goto L11D3;
    case 0x11EA: goto L11EA;
    case 0x11EE: goto L11EE;
    case 0x11F2: goto L11F2;
    case 0x11F5: goto L11F5;
    case 0x11F6: goto L11F6;
    case 0x11FB: goto L11FB;
    case 0x11FD: goto L11FD;
    case 0x11FF: goto L11FF;
    case 0x1200: goto L1200;
    case 0x1201: goto L1201;
    case 0x1202: goto L1202;
    case 0x1204: goto L1204;
    case 0x1206: goto L1206;
    case 0x1208: goto L1208;
    case 0x120A: goto L120A;
    case 0x120C: goto L120C;
    case 0x120E: goto L120E;
    case 0x1210: goto L1210;
    case 0x1213: goto L1213;
    case 0x1215: goto L1215;
    case 0x1216: goto L1216;
    case 0x1219: goto L1219;
    case 0x121D: goto L121D;
    case 0x121E: goto L121E;
    case 0x1220: goto L1220;
    case 0x1221: goto L1221;
    case 0x1223: goto L1223;
    case 0x1225: goto L1225;
    case 0x1229: goto L1229;
    case 0x122A: goto L122A;
    case 0x122C: goto L122C;
    case 0x1230: goto L1230;
    case 0x1231: goto L1231;
    case 0x1233: goto L1233;
    case 0x1237: goto L1237;
    case 0x1238: goto L1238;
    case 0x123A: goto L123A;
    case 0x123B: goto L123B;
    case 0x123C: goto L123C;
    case 0x123D: goto L123D;
    case 0x123F: goto L123F;
    case 0x1241: goto L1241;
    case 0x1243: goto L1243;
    case 0x1245: goto L1245;
    case 0x1247: goto L1247;
    case 0x1249: goto L1249;
    case 0x124D: goto L124D;
    case 0x1251: goto L1251;
    case 0x1254: goto L1254;
    case 0x1255: goto L1255;
    case 0x125A: goto L125A;
    case 0x125C: goto L125C;
    case 0x125E: goto L125E;
    case 0x125F: goto L125F;
    case 0x1260: goto L1260;
    case 0x1261: goto L1261;
    case 0x1263: goto L1263;
    case 0x1265: goto L1265;
    case 0x1267: goto L1267;
    case 0x1269: goto L1269;
    case 0x126B: goto L126B;
    case 0x126D: goto L126D;
    case 0x126F: goto L126F;
    case 0x1272: goto L1272;
    case 0x1274: goto L1274;
    case 0x1275: goto L1275;
    case 0x1278: goto L1278;
    case 0x127C: goto L127C;
    case 0x127D: goto L127D;
    case 0x127F: goto L127F;
    case 0x1280: goto L1280;
    case 0x1282: goto L1282;
    case 0x1284: goto L1284;
    case 0x1288: goto L1288;
    case 0x1289: goto L1289;
    case 0x128B: goto L128B;
    case 0x128F: goto L128F;
    case 0x1290: goto L1290;
    case 0x1292: goto L1292;
    case 0x1296: goto L1296;
    case 0x1297: goto L1297;
    case 0x1299: goto L1299;
    case 0x129A: goto L129A;
    case 0x129B: goto L129B;
    case 0x129C: goto L129C;
    case 0x129E: goto L129E;
    case 0x12A0: goto L12A0;
    case 0x12A2: goto L12A2;
    case 0x12A4: goto L12A4;
    case 0x12A6: goto L12A6;
    case 0x12A8: goto L12A8;
    case 0x12AC: goto L12AC;
    case 0x12B0: goto L12B0;
    case 0x12B3: goto L12B3;
    case 0x12B4: goto L12B4;
    case 0x12B9: goto L12B9;
    case 0x12BB: goto L12BB;
    case 0x12BD: goto L12BD;
    case 0x12BE: goto L12BE;
    case 0x12BF: goto L12BF;
    case 0x12C0: goto L12C0;
    case 0x12C2: goto L12C2;
    case 0x12C4: goto L12C4;
    case 0x12C6: goto L12C6;
    case 0x12C8: goto L12C8;
    case 0x12CA: goto L12CA;
    case 0x12CC: goto L12CC;
    case 0x12CE: goto L12CE;
    case 0x12D1: goto L12D1;
    case 0x12D3: goto L12D3;
    case 0x12D4: goto L12D4;
    case 0x12D7: goto L12D7;
    case 0x12DB: goto L12DB;
    case 0x12DC: goto L12DC;
    case 0x12DE: goto L12DE;
    case 0x12DF: goto L12DF;
    case 0x12E1: goto L12E1;
    case 0x12E3: goto L12E3;
    case 0x12E7: goto L12E7;
    case 0x12E8: goto L12E8;
    case 0x12EA: goto L12EA;
    case 0x12EE: goto L12EE;
    case 0x12EF: goto L12EF;
    case 0x12F1: goto L12F1;
    case 0x12F5: goto L12F5;
    case 0x12F6: goto L12F6;
    case 0x12F8: goto L12F8;
    case 0x12F9: goto L12F9;
    case 0x12FA: goto L12FA;
    case 0x12FB: goto L12FB;
    case 0x12FD: goto L12FD;
    case 0x12FF: goto L12FF;
    case 0x1301: goto L1301;
    case 0x1303: goto L1303;
    case 0x1305: goto L1305;
    case 0x1307: goto L1307;
    case 0x130B: goto L130B;
    case 0x130F: goto L130F;
    case 0x1312: goto L1312;
    case 0x1313: goto L1313;
    case 0x1318: goto L1318;
    case 0x131A: goto L131A;
    case 0x131C: goto L131C;
    case 0x131D: goto L131D;
    case 0x131E: goto L131E;
    case 0x131F: goto L131F;
    case 0x1321: goto L1321;
    case 0x1323: goto L1323;
    case 0x1325: goto L1325;
    case 0x1327: goto L1327;
    case 0x1329: goto L1329;
    case 0x132B: goto L132B;
    case 0x132D: goto L132D;
    case 0x1330: goto L1330;
    case 0x1332: goto L1332;
    case 0x1333: goto L1333;
    case 0x1336: goto L1336;
    case 0x133A: goto L133A;
    case 0x133B: goto L133B;
    case 0x133D: goto L133D;
    case 0x133E: goto L133E;
    case 0x1340: goto L1340;
    case 0x1342: goto L1342;
    case 0x1346: goto L1346;
    case 0x1347: goto L1347;
    case 0x1349: goto L1349;
    case 0x134D: goto L134D;
    case 0x134E: goto L134E;
    case 0x1350: goto L1350;
    case 0x1354: goto L1354;
    case 0x1355: goto L1355;
    case 0x1357: goto L1357;
    case 0x1358: goto L1358;
    case 0x1359: goto L1359;
    case 0x135A: goto L135A;
    case 0x135C: goto L135C;
    case 0x135E: goto L135E;
    case 0x1360: goto L1360;
    case 0x1362: goto L1362;
    case 0x1364: goto L1364;
    case 0x1366: goto L1366;
    case 0x136A: goto L136A;
    case 0x136E: goto L136E;
    case 0x1371: goto L1371;
    case 0x1372: goto L1372;
    case 0x1377: goto L1377;
    case 0x1379: goto L1379;
    case 0x137B: goto L137B;
    case 0x137C: goto L137C;
    case 0x137D: goto L137D;
    case 0x137E: goto L137E;
    case 0x1380: goto L1380;
    case 0x1382: goto L1382;
    case 0x1384: goto L1384;
    case 0x1386: goto L1386;
    case 0x1388: goto L1388;
    case 0x138A: goto L138A;
    case 0x138C: goto L138C;
    case 0x138F: goto L138F;
    case 0x1391: goto L1391;
    case 0x1392: goto L1392;
    case 0x1395: goto L1395;
    case 0x1399: goto L1399;
    case 0x139A: goto L139A;
    case 0x139C: goto L139C;
    case 0x139D: goto L139D;
    case 0x139F: goto L139F;
    case 0x13A1: goto L13A1;
    case 0x13A5: goto L13A5;
    case 0x13A6: goto L13A6;
    case 0x13A8: goto L13A8;
    case 0x13AC: goto L13AC;
    case 0x13AD: goto L13AD;
    case 0x13AF: goto L13AF;
    case 0x13B3: goto L13B3;
    case 0x13B4: goto L13B4;
    case 0x13B6: goto L13B6;
    case 0x13B7: goto L13B7;
    case 0x13B8: goto L13B8;
    case 0x13B9: goto L13B9;
    case 0x13BB: goto L13BB;
    case 0x13BD: goto L13BD;
    case 0x13BF: goto L13BF;
    case 0x13C1: goto L13C1;
    case 0x13C3: goto L13C3;
    case 0x13C5: goto L13C5;
    case 0x13C9: goto L13C9;
    case 0x13CD: goto L13CD;
    case 0x13D0: goto L13D0;
    case 0x13D1: goto L13D1;
    case 0x13D6: goto L13D6;
    case 0x13D8: goto L13D8;
    case 0x13DA: goto L13DA;
    case 0x13DB: goto L13DB;
    case 0x13DC: goto L13DC;
    case 0x13DD: goto L13DD;
    case 0x13DF: goto L13DF;
    case 0x13E1: goto L13E1;
    case 0x13E3: goto L13E3;
    case 0x13E5: goto L13E5;
    case 0x13E7: goto L13E7;
    case 0x13E9: goto L13E9;
    case 0x13EB: goto L13EB;
    case 0x13EE: goto L13EE;
    case 0x13F0: goto L13F0;
    case 0x13F1: goto L13F1;
    case 0x13F4: goto L13F4;
    case 0x13F8: goto L13F8;
    case 0x13F9: goto L13F9;
    case 0x13FB: goto L13FB;
    case 0x13FC: goto L13FC;
    case 0x13FE: goto L13FE;
    case 0x1400: goto L1400;
    case 0x1404: goto L1404;
    case 0x1405: goto L1405;
    case 0x1407: goto L1407;
    case 0x140B: goto L140B;
    case 0x140C: goto L140C;
    case 0x140E: goto L140E;
    case 0x1412: goto L1412;
    case 0x1413: goto L1413;
    case 0x1415: goto L1415;
    case 0x1416: goto L1416;
    case 0x1417: goto L1417;
    case 0x1418: goto L1418;
    case 0x141A: goto L141A;
    case 0x141C: goto L141C;
    case 0x141E: goto L141E;
    case 0x1420: goto L1420;
    case 0x1422: goto L1422;
    case 0x1424: goto L1424;
    case 0x1428: goto L1428;
    case 0x142C: goto L142C;
    case 0x142F: goto L142F;
    case 0x1430: goto L1430;
    case 0x1435: goto L1435;
    case 0x1437: goto L1437;
    case 0x1439: goto L1439;
    case 0x143A: goto L143A;
    case 0x143B: goto L143B;
    case 0x143C: goto L143C;
    case 0x143E: goto L143E;
    case 0x1440: goto L1440;
    case 0x1442: goto L1442;
    case 0x1444: goto L1444;
    case 0x1446: goto L1446;
    case 0x1448: goto L1448;
    case 0x144A: goto L144A;
    case 0x144D: goto L144D;
    case 0x144F: goto L144F;
    case 0x1450: goto L1450;
    case 0x1453: goto L1453;
    case 0x1457: goto L1457;
    case 0x1458: goto L1458;
    case 0x145A: goto L145A;
    case 0x145B: goto L145B;
    case 0x145D: goto L145D;
    case 0x145F: goto L145F;
    case 0x1463: goto L1463;
    case 0x1464: goto L1464;
    case 0x1466: goto L1466;
    case 0x146A: goto L146A;
    case 0x146B: goto L146B;
    case 0x146D: goto L146D;
    case 0x1471: goto L1471;
    case 0x1472: goto L1472;
    case 0x1474: goto L1474;
    case 0x1475: goto L1475;
    case 0x1476: goto L1476;
    case 0x1477: goto L1477;
    case 0x1479: goto L1479;
    case 0x147B: goto L147B;
    case 0x147D: goto L147D;
    case 0x147F: goto L147F;
    case 0x1481: goto L1481;
    case 0x1483: goto L1483;
    case 0x1487: goto L1487;
    case 0x148B: goto L148B;
    case 0x148E: goto L148E;
    case 0x148F: goto L148F;
    case 0x1494: goto L1494;
    case 0x1496: goto L1496;
    case 0x1498: goto L1498;
    case 0x1499: goto L1499;
    case 0x149A: goto L149A;
    case 0x149B: goto L149B;
    case 0x149D: goto L149D;
    case 0x149F: goto L149F;
    case 0x14A1: goto L14A1;
    case 0x14A3: goto L14A3;
    case 0x14A5: goto L14A5;
    case 0x14A7: goto L14A7;
    case 0x14A9: goto L14A9;
    case 0x14AC: goto L14AC;
    case 0x14AE: goto L14AE;
    case 0x14AF: goto L14AF;
    case 0x14B2: goto L14B2;
    case 0x14B6: goto L14B6;
    case 0x14B7: goto L14B7;
    case 0x14B9: goto L14B9;
    case 0x14BA: goto L14BA;
    case 0x14BC: goto L14BC;
    case 0x14BE: goto L14BE;
    case 0x14C2: goto L14C2;
    case 0x14C3: goto L14C3;
    case 0x14C5: goto L14C5;
    case 0x14C9: goto L14C9;
    case 0x14CA: goto L14CA;
    case 0x14CC: goto L14CC;
    case 0x14D0: goto L14D0;
    case 0x14D1: goto L14D1;
    case 0x14D3: goto L14D3;
    case 0x14D4: goto L14D4;
    case 0x14D5: goto L14D5;
    case 0x14D6: goto L14D6;
    case 0x14D8: goto L14D8;
    case 0x14DA: goto L14DA;
    case 0x14DC: goto L14DC;
    case 0x14DE: goto L14DE;
    case 0x14E0: goto L14E0;
    case 0x14E2: goto L14E2;
    case 0x14E6: goto L14E6;
    case 0x14EA: goto L14EA;
    case 0x14ED: goto L14ED;
    case 0x14EE: goto L14EE;
    case 0x14F3: goto L14F3;
    case 0x14F5: goto L14F5;
    case 0x14F7: goto L14F7;
    case 0x14F8: goto L14F8;
    case 0x14F9: goto L14F9;
    case 0x14FA: goto L14FA;
    case 0x14FC: goto L14FC;
    case 0x14FE: goto L14FE;
    case 0x1500: goto L1500;
    case 0x1502: goto L1502;
    case 0x1504: goto L1504;
    case 0x1506: goto L1506;
    case 0x1508: goto L1508;
    case 0x150B: goto L150B;
    case 0x150D: goto L150D;
    case 0x150E: goto L150E;
    case 0x1511: goto L1511;
    case 0x1515: goto L1515;
    case 0x1516: goto L1516;
    case 0x1518: goto L1518;
    case 0x1519: goto L1519;
    case 0x151B: goto L151B;
    case 0x151D: goto L151D;
    case 0x1521: goto L1521;
    case 0x1522: goto L1522;
    case 0x1524: goto L1524;
    case 0x1528: goto L1528;
    case 0x1529: goto L1529;
    case 0x152B: goto L152B;
    case 0x152F: goto L152F;
    case 0x1530: goto L1530;
    case 0x1532: goto L1532;
    case 0x1533: goto L1533;
    case 0x1534: goto L1534;
    case 0x1535: goto L1535;
    case 0x1537: goto L1537;
    case 0x1539: goto L1539;
    case 0x153B: goto L153B;
    case 0x153D: goto L153D;
    case 0x153F: goto L153F;
    case 0x1541: goto L1541;
    case 0x1545: goto L1545;
    case 0x1549: goto L1549;
    case 0x154C: goto L154C;
    case 0x154D: goto L154D;
    case 0x1552: goto L1552;
    case 0x1554: goto L1554;
    case 0x1556: goto L1556;
    case 0x1557: goto L1557;
    case 0x1558: goto L1558;
    case 0x1559: goto L1559;
    case 0x155B: goto L155B;
    case 0x155D: goto L155D;
    case 0x155F: goto L155F;
    case 0x1561: goto L1561;
    case 0x1563: goto L1563;
    case 0x1565: goto L1565;
    case 0x1567: goto L1567;
    case 0x156A: goto L156A;
    case 0x156C: goto L156C;
    case 0x156D: goto L156D;
    case 0x1570: goto L1570;
    case 0x1574: goto L1574;
    case 0x1575: goto L1575;
    case 0x1577: goto L1577;
    case 0x1578: goto L1578;
    case 0x157A: goto L157A;
    case 0x157C: goto L157C;
    case 0x1580: goto L1580;
    case 0x1581: goto L1581;
    case 0x1583: goto L1583;
    case 0x1587: goto L1587;
    case 0x1588: goto L1588;
    case 0x158A: goto L158A;
    case 0x158E: goto L158E;
    case 0x158F: goto L158F;
    case 0x1591: goto L1591;
    case 0x1592: goto L1592;
    case 0x1593: goto L1593;
    case 0x1594: goto L1594;
    case 0x1596: goto L1596;
    case 0x1598: goto L1598;
    case 0x159A: goto L159A;
    case 0x159C: goto L159C;
    case 0x159E: goto L159E;
    case 0x15A0: goto L15A0;
    case 0x15A4: goto L15A4;
    case 0x15A8: goto L15A8;
    case 0x15AB: goto L15AB;
    case 0x15AC: goto L15AC;
    case 0x15B1: goto L15B1;
    case 0x15B3: goto L15B3;
    case 0x15B5: goto L15B5;
    case 0x15B6: goto L15B6;
    case 0x15B7: goto L15B7;
    case 0x15B8: goto L15B8;
    case 0x15BA: goto L15BA;
    case 0x15BC: goto L15BC;
    case 0x15BE: goto L15BE;
    case 0x15C0: goto L15C0;
    case 0x15C2: goto L15C2;
    case 0x15C4: goto L15C4;
    case 0x15C6: goto L15C6;
    case 0x15C9: goto L15C9;
    case 0x15CB: goto L15CB;
    case 0x15CC: goto L15CC;
    case 0x15CF: goto L15CF;
    case 0x15D3: goto L15D3;
    case 0x15D4: goto L15D4;
    case 0x15D6: goto L15D6;
    case 0x15D7: goto L15D7;
    case 0x15D9: goto L15D9;
    case 0x15DB: goto L15DB;
    case 0x15DF: goto L15DF;
    case 0x15E0: goto L15E0;
    case 0x15E2: goto L15E2;
    case 0x15E6: goto L15E6;
    case 0x15E7: goto L15E7;
    case 0x15E9: goto L15E9;
    case 0x15ED: goto L15ED;
    case 0x15EE: goto L15EE;
    case 0x15F0: goto L15F0;
    case 0x15F1: goto L15F1;
    case 0x15F2: goto L15F2;
    case 0x15F3: goto L15F3;
    case 0x15F5: goto L15F5;
    case 0x15F7: goto L15F7;
    case 0x15F9: goto L15F9;
    case 0x15FB: goto L15FB;
    case 0x15FD: goto L15FD;
    case 0x15FF: goto L15FF;
    case 0x1603: goto L1603;
    case 0x1607: goto L1607;
    case 0x160A: goto L160A;
    case 0x160B: goto L160B;
    case 0x1610: goto L1610;
    case 0x1612: goto L1612;
    case 0x1614: goto L1614;
    case 0x1615: goto L1615;
    case 0x1616: goto L1616;
    case 0x1617: goto L1617;
    case 0x1619: goto L1619;
    case 0x161B: goto L161B;
    case 0x161D: goto L161D;
    case 0x161F: goto L161F;
    case 0x1621: goto L1621;
    case 0x1623: goto L1623;
    case 0x1625: goto L1625;
    case 0x1628: goto L1628;
    case 0x162A: goto L162A;
    case 0x162B: goto L162B;
    case 0x162E: goto L162E;
    case 0x1632: goto L1632;
    case 0x1633: goto L1633;
    case 0x1635: goto L1635;
    case 0x1636: goto L1636;
    case 0x1638: goto L1638;
    case 0x163A: goto L163A;
    case 0x163E: goto L163E;
    case 0x163F: goto L163F;
    case 0x1641: goto L1641;
    case 0x1645: goto L1645;
    case 0x1646: goto L1646;
    case 0x1648: goto L1648;
    case 0x164C: goto L164C;
    case 0x164D: goto L164D;
    case 0x164F: goto L164F;
    case 0x1650: goto L1650;
    case 0x1651: goto L1651;
    case 0x1652: goto L1652;
    case 0x1654: goto L1654;
    case 0x1656: goto L1656;
    case 0x1658: goto L1658;
    case 0x165A: goto L165A;
    case 0x165C: goto L165C;
    case 0x165E: goto L165E;
    case 0x1662: goto L1662;
    case 0x1666: goto L1666;
    case 0x1669: goto L1669;
    case 0x166A: goto L166A;
    case 0x166F: goto L166F;
    case 0x1671: goto L1671;
    case 0x1673: goto L1673;
    case 0x1674: goto L1674;
    case 0x1675: goto L1675;
    case 0x1676: goto L1676;
    case 0x1678: goto L1678;
    case 0x167A: goto L167A;
    case 0x167C: goto L167C;
    case 0x167E: goto L167E;
    case 0x1680: goto L1680;
    case 0x1682: goto L1682;
    case 0x1684: goto L1684;
    case 0x1687: goto L1687;
    case 0x1689: goto L1689;
    case 0x168A: goto L168A;
    case 0x168D: goto L168D;
    case 0x1691: goto L1691;
    case 0x1692: goto L1692;
    case 0x1694: goto L1694;
    case 0x1695: goto L1695;
    case 0x1697: goto L1697;
    case 0x1699: goto L1699;
    case 0x169D: goto L169D;
    case 0x169E: goto L169E;
    case 0x16A0: goto L16A0;
    case 0x16A4: goto L16A4;
    case 0x16A5: goto L16A5;
    case 0x16A7: goto L16A7;
    case 0x16AB: goto L16AB;
    case 0x16AC: goto L16AC;
    case 0x16AE: goto L16AE;
    case 0x16AF: goto L16AF;
    case 0x16B0: goto L16B0;
    case 0x16B1: goto L16B1;
    case 0x16B3: goto L16B3;
    case 0x16B5: goto L16B5;
    case 0x16B7: goto L16B7;
    case 0x16B9: goto L16B9;
    case 0x16BB: goto L16BB;
    case 0x16BD: goto L16BD;
    case 0x16C1: goto L16C1;
    case 0x16C5: goto L16C5;
    case 0x16C8: goto L16C8;
    case 0x16C9: goto L16C9;
    case 0x16CE: goto L16CE;
    case 0x16D0: goto L16D0;
    case 0x16D2: goto L16D2;
    case 0x16D3: goto L16D3;
    case 0x16D4: goto L16D4;
    case 0x16D5: goto L16D5;
    case 0x16D7: goto L16D7;
    case 0x16D9: goto L16D9;
    case 0x16DB: goto L16DB;
    case 0x16DD: goto L16DD;
    case 0x16DF: goto L16DF;
    case 0x16E1: goto L16E1;
    case 0x16E3: goto L16E3;
    case 0x16E6: goto L16E6;
    case 0x16E8: goto L16E8;
    case 0x16E9: goto L16E9;
    case 0x16EC: goto L16EC;
    case 0x16F0: goto L16F0;
    case 0x16F1: goto L16F1;
    case 0x16F3: goto L16F3;
    case 0x16F4: goto L16F4;
    case 0x16F6: goto L16F6;
    case 0x16F8: goto L16F8;
    case 0x16FC: goto L16FC;
    case 0x16FD: goto L16FD;
    case 0x16FF: goto L16FF;
    case 0x1703: goto L1703;
    case 0x1704: goto L1704;
    case 0x1706: goto L1706;
    case 0x170A: goto L170A;
    case 0x170B: goto L170B;
    case 0x170D: goto L170D;
    case 0x170E: goto L170E;
    case 0x170F: goto L170F;
    case 0x1710: goto L1710;
    case 0x1712: goto L1712;
    case 0x1714: goto L1714;
    case 0x1716: goto L1716;
    case 0x1718: goto L1718;
    case 0x171A: goto L171A;
    case 0x171C: goto L171C;
    case 0x1720: goto L1720;
    case 0x1724: goto L1724;
    case 0x1727: goto L1727;
    case 0x1728: goto L1728;
    case 0x172D: goto L172D;
    case 0x172F: goto L172F;
    case 0x1731: goto L1731;
    case 0x1732: goto L1732;
    case 0x1733: goto L1733;
    case 0x1734: goto L1734;
    case 0x1736: goto L1736;
    case 0x1738: goto L1738;
    case 0x173A: goto L173A;
    case 0x173C: goto L173C;
    case 0x173E: goto L173E;
    case 0x1740: goto L1740;
    case 0x1742: goto L1742;
    case 0x1745: goto L1745;
    case 0x1747: goto L1747;
    case 0x1748: goto L1748;
    case 0x174B: goto L174B;
    case 0x174F: goto L174F;
    case 0x1750: goto L1750;
    case 0x1752: goto L1752;
    case 0x1753: goto L1753;
    case 0x1755: goto L1755;
    case 0x1757: goto L1757;
    case 0x175B: goto L175B;
    case 0x175C: goto L175C;
    case 0x175E: goto L175E;
    case 0x1762: goto L1762;
    case 0x1763: goto L1763;
    case 0x1765: goto L1765;
    case 0x1769: goto L1769;
    case 0x176A: goto L176A;
    case 0x176C: goto L176C;
    case 0x176D: goto L176D;
    case 0x176E: goto L176E;
    case 0x176F: goto L176F;
    case 0x1771: goto L1771;
    case 0x1773: goto L1773;
    case 0x1775: goto L1775;
    case 0x1777: goto L1777;
    case 0x1779: goto L1779;
    case 0x177B: goto L177B;
    case 0x177F: goto L177F;
    case 0x1783: goto L1783;
    case 0x1786: goto L1786;
    case 0x1787: goto L1787;
    case 0x178C: goto L178C;
    case 0x178E: goto L178E;
    case 0x1790: goto L1790;
    case 0x1791: goto L1791;
    case 0x1792: goto L1792;
    case 0x1793: goto L1793;
    case 0x1795: goto L1795;
    case 0x1797: goto L1797;
    case 0x1799: goto L1799;
    case 0x179B: goto L179B;
    case 0x179D: goto L179D;
    case 0x179F: goto L179F;
    case 0x17A1: goto L17A1;
    case 0x17A4: goto L17A4;
    case 0x17A6: goto L17A6;
    case 0x17A7: goto L17A7;
    case 0x17AA: goto L17AA;
    case 0x17AE: goto L17AE;
    case 0x17AF: goto L17AF;
    case 0x17B1: goto L17B1;
    case 0x17B2: goto L17B2;
    case 0x17B4: goto L17B4;
    case 0x17B6: goto L17B6;
    case 0x17BA: goto L17BA;
    case 0x17BB: goto L17BB;
    case 0x17BD: goto L17BD;
    case 0x17C1: goto L17C1;
    case 0x17C2: goto L17C2;
    case 0x17C4: goto L17C4;
    case 0x17C8: goto L17C8;
    case 0x17C9: goto L17C9;
    case 0x17CB: goto L17CB;
    case 0x17CC: goto L17CC;
    case 0x17CD: goto L17CD;
    case 0x17CE: goto L17CE;
    case 0x17D0: goto L17D0;
    case 0x17D2: goto L17D2;
    case 0x17D4: goto L17D4;
    case 0x17D6: goto L17D6;
    case 0x17D8: goto L17D8;
    case 0x17DA: goto L17DA;
    case 0x17DE: goto L17DE;
    case 0x17E2: goto L17E2;
    case 0x17E5: goto L17E5;
    case 0x17E6: goto L17E6;
    case 0x17EB: goto L17EB;
    case 0x17ED: goto L17ED;
    case 0x17EF: goto L17EF;
    case 0x17F0: goto L17F0;
    case 0x17F1: goto L17F1;
    case 0x17F2: goto L17F2;
    case 0x17F4: goto L17F4;
    case 0x17F6: goto L17F6;
    case 0x17F8: goto L17F8;
    case 0x17FA: goto L17FA;
    case 0x17FC: goto L17FC;
    case 0x17FE: goto L17FE;
    case 0x1800: goto L1800;
    case 0x1803: goto L1803;
    case 0x1805: goto L1805;
    case 0x1806: goto L1806;
    case 0x1809: goto L1809;
    case 0x180D: goto L180D;
    case 0x180E: goto L180E;
    case 0x1810: goto L1810;
    case 0x1811: goto L1811;
    case 0x1813: goto L1813;
    case 0x1815: goto L1815;
    case 0x1819: goto L1819;
    case 0x181A: goto L181A;
    case 0x181C: goto L181C;
    case 0x1820: goto L1820;
    case 0x1821: goto L1821;
    case 0x1823: goto L1823;
    case 0x1827: goto L1827;
    case 0x1828: goto L1828;
    case 0x182A: goto L182A;
    case 0x182B: goto L182B;
    case 0x182C: goto L182C;
    case 0x182D: goto L182D;
    case 0x182F: goto L182F;
    case 0x1831: goto L1831;
    case 0x1833: goto L1833;
    case 0x1835: goto L1835;
    case 0x1837: goto L1837;
    case 0x1839: goto L1839;
    case 0x183D: goto L183D;
    case 0x1841: goto L1841;
    case 0x1844: goto L1844;
    case 0x1845: goto L1845;
    case 0x184A: goto L184A;
    case 0x184C: goto L184C;
    case 0x184E: goto L184E;
    case 0x184F: goto L184F;
    case 0x1850: goto L1850;
    case 0x1851: goto L1851;
    case 0x1853: goto L1853;
    case 0x1855: goto L1855;
    case 0x1857: goto L1857;
    case 0x1859: goto L1859;
    case 0x185B: goto L185B;
    case 0x185D: goto L185D;
    case 0x185F: goto L185F;
    case 0x1862: goto L1862;
    case 0x1864: goto L1864;
    case 0x1865: goto L1865;
    case 0x1868: goto L1868;
    case 0x186C: goto L186C;
    case 0x186D: goto L186D;
    case 0x186F: goto L186F;
    case 0x1870: goto L1870;
    case 0x1872: goto L1872;
    case 0x1874: goto L1874;
    case 0x1878: goto L1878;
    case 0x1879: goto L1879;
    case 0x187B: goto L187B;
    case 0x187F: goto L187F;
    case 0x1880: goto L1880;
    case 0x1882: goto L1882;
    case 0x1886: goto L1886;
    case 0x1887: goto L1887;
    case 0x1889: goto L1889;
    case 0x188A: goto L188A;
    case 0x188B: goto L188B;
    case 0x188C: goto L188C;
    case 0x188E: goto L188E;
    case 0x1890: goto L1890;
    case 0x1892: goto L1892;
    case 0x1894: goto L1894;
    case 0x1896: goto L1896;
    case 0x1898: goto L1898;
    case 0x189C: goto L189C;
    case 0x18A0: goto L18A0;
    case 0x18A3: goto L18A3;
    case 0x18A4: goto L18A4;
    case 0x18A9: goto L18A9;
    case 0x18AB: goto L18AB;
    case 0x18AD: goto L18AD;
    case 0x18AE: goto L18AE;
    case 0x18AF: goto L18AF;
    case 0x18B0: goto L18B0;
    case 0x18B2: goto L18B2;
    case 0x18B4: goto L18B4;
    case 0x18B6: goto L18B6;
    case 0x18B8: goto L18B8;
    case 0x18BA: goto L18BA;
    case 0x18BC: goto L18BC;
    case 0x18BE: goto L18BE;
    case 0x18C1: goto L18C1;
    case 0x18C3: goto L18C3;
    case 0x18C4: goto L18C4;
    case 0x18C7: goto L18C7;
    case 0x18CB: goto L18CB;
    case 0x18CC: goto L18CC;
    case 0x18CE: goto L18CE;
    case 0x18CF: goto L18CF;
    case 0x18D1: goto L18D1;
    case 0x18D3: goto L18D3;
    case 0x18D7: goto L18D7;
    case 0x18D8: goto L18D8;
    case 0x18DA: goto L18DA;
    case 0x18DE: goto L18DE;
    case 0x18DF: goto L18DF;
    case 0x18E1: goto L18E1;
    case 0x18E5: goto L18E5;
    case 0x18E6: goto L18E6;
    case 0x18E8: goto L18E8;
    case 0x18E9: goto L18E9;
    case 0x18EA: goto L18EA;
    case 0x18EB: goto L18EB;
    case 0x18ED: goto L18ED;
    case 0x18EF: goto L18EF;
    case 0x18F1: goto L18F1;
    case 0x18F3: goto L18F3;
    case 0x18F5: goto L18F5;
    case 0x18F7: goto L18F7;
    case 0x18FB: goto L18FB;
    case 0x18FF: goto L18FF;
    case 0x1902: goto L1902;
    case 0x1903: goto L1903;
    case 0x1908: goto L1908;
    case 0x190A: goto L190A;
    case 0x190C: goto L190C;
    case 0x190D: goto L190D;
    case 0x190E: goto L190E;
    case 0x190F: goto L190F;
    case 0x1911: goto L1911;
    case 0x1913: goto L1913;
    case 0x1915: goto L1915;
    case 0x1917: goto L1917;
    case 0x1919: goto L1919;
    case 0x191B: goto L191B;
    case 0x191D: goto L191D;
    case 0x1920: goto L1920;
    case 0x1922: goto L1922;
    case 0x1923: goto L1923;
    case 0x1926: goto L1926;
    case 0x192A: goto L192A;
    case 0x192B: goto L192B;
    case 0x192D: goto L192D;
    case 0x192E: goto L192E;
    case 0x1930: goto L1930;
    case 0x1932: goto L1932;
    case 0x1936: goto L1936;
    case 0x1937: goto L1937;
    case 0x1939: goto L1939;
    case 0x193D: goto L193D;
    case 0x193E: goto L193E;
    case 0x1940: goto L1940;
    case 0x1944: goto L1944;
    case 0x1945: goto L1945;
    case 0x1947: goto L1947;
    case 0x1948: goto L1948;
    case 0x1949: goto L1949;
    case 0x194A: goto L194A;
    case 0x194C: goto L194C;
    case 0x194E: goto L194E;
    case 0x1950: goto L1950;
    case 0x1952: goto L1952;
    case 0x1954: goto L1954;
    case 0x1956: goto L1956;
    case 0x195A: goto L195A;
    case 0x195E: goto L195E;
    case 0x1961: goto L1961;
    case 0x1962: goto L1962;
    case 0x1967: goto L1967;
    case 0x1969: goto L1969;
    case 0x196B: goto L196B;
    case 0x196C: goto L196C;
    case 0x196D: goto L196D;
    case 0x196E: goto L196E;
    case 0x1970: goto L1970;
    case 0x1972: goto L1972;
    case 0x1974: goto L1974;
    case 0x1976: goto L1976;
    case 0x1978: goto L1978;
    case 0x197A: goto L197A;
    case 0x197C: goto L197C;
    case 0x197F: goto L197F;
    case 0x1981: goto L1981;
    case 0x1982: goto L1982;
    case 0x1985: goto L1985;
    case 0x1989: goto L1989;
    case 0x198A: goto L198A;
    case 0x198C: goto L198C;
    case 0x198D: goto L198D;
    case 0x198F: goto L198F;
    case 0x1991: goto L1991;
    case 0x1995: goto L1995;
    case 0x1996: goto L1996;
    case 0x1998: goto L1998;
    case 0x199C: goto L199C;
    case 0x199D: goto L199D;
    case 0x199F: goto L199F;
    case 0x19A3: goto L19A3;
    case 0x19A4: goto L19A4;
    case 0x19A6: goto L19A6;
    case 0x19A7: goto L19A7;
    case 0x19A8: goto L19A8;
    case 0x19A9: goto L19A9;
    case 0x19AB: goto L19AB;
    case 0x19AD: goto L19AD;
    case 0x19AF: goto L19AF;
    case 0x19B1: goto L19B1;
    case 0x19B3: goto L19B3;
    case 0x19B5: goto L19B5;
    case 0x19B9: goto L19B9;
    case 0x19BD: goto L19BD;
    case 0x19C0: goto L19C0;
    case 0x19C1: goto L19C1;
    case 0x19C6: goto L19C6;
    case 0x19C8: goto L19C8;
    case 0x19CA: goto L19CA;
    case 0x19CB: goto L19CB;
    case 0x19CC: goto L19CC;
    case 0x19CD: goto L19CD;
    case 0x19CF: goto L19CF;
    case 0x19D1: goto L19D1;
    case 0x19D3: goto L19D3;
    case 0x19D5: goto L19D5;
    case 0x19D7: goto L19D7;
    case 0x19D9: goto L19D9;
    case 0x19DB: goto L19DB;
    case 0x19DE: goto L19DE;
    case 0x19E0: goto L19E0;
    case 0x19E1: goto L19E1;
    case 0x19E4: goto L19E4;
    case 0x19E8: goto L19E8;
    case 0x19E9: goto L19E9;
    case 0x19EB: goto L19EB;
    case 0x19EC: goto L19EC;
    case 0x19EE: goto L19EE;
    case 0x19F0: goto L19F0;
    case 0x19F4: goto L19F4;
    case 0x19F5: goto L19F5;
    case 0x19F7: goto L19F7;
    case 0x19FB: goto L19FB;
    case 0x19FC: goto L19FC;
    case 0x19FE: goto L19FE;
    case 0x1A02: goto L1A02;
    case 0x1A03: goto L1A03;
    case 0x1A05: goto L1A05;
    case 0x1A06: goto L1A06;
    case 0x1A07: goto L1A07;
    case 0x1A08: goto L1A08;
    case 0x1A0A: goto L1A0A;
    case 0x1A0C: goto L1A0C;
    case 0x1A0E: goto L1A0E;
    case 0x1A10: goto L1A10;
    case 0x1A12: goto L1A12;
    case 0x1A14: goto L1A14;
    case 0x1A18: goto L1A18;
    case 0x1A1C: goto L1A1C;
    case 0x1A1F: goto L1A1F;
    case 0x1A20: goto L1A20;
    case 0x1A25: goto L1A25;
    case 0x1A27: goto L1A27;
    case 0x1A29: goto L1A29;
    case 0x1A2A: goto L1A2A;
    case 0x1A2B: goto L1A2B;
    case 0x1A2C: goto L1A2C;
    case 0x1A2E: goto L1A2E;
    case 0x1A30: goto L1A30;
    case 0x1A32: goto L1A32;
    case 0x1A34: goto L1A34;
    case 0x1A36: goto L1A36;
    case 0x1A38: goto L1A38;
    case 0x1A3A: goto L1A3A;
    case 0x1A3D: goto L1A3D;
    case 0x1A3F: goto L1A3F;
    case 0x1A40: goto L1A40;
    case 0x1A43: goto L1A43;
    case 0x1A47: goto L1A47;
    case 0x1A48: goto L1A48;
    case 0x1A4A: goto L1A4A;
    case 0x1A4B: goto L1A4B;
    case 0x1A4D: goto L1A4D;
    case 0x1A4F: goto L1A4F;
    case 0x1A53: goto L1A53;
    case 0x1A54: goto L1A54;
    case 0x1A56: goto L1A56;
    case 0x1A5A: goto L1A5A;
    case 0x1A5B: goto L1A5B;
    case 0x1A5D: goto L1A5D;
    case 0x1A61: goto L1A61;
    case 0x1A62: goto L1A62;
    case 0x1A64: goto L1A64;
    case 0x1A65: goto L1A65;
    case 0x1A66: goto L1A66;
    case 0x1A67: goto L1A67;
    case 0x1A69: goto L1A69;
    case 0x1A6B: goto L1A6B;
    case 0x1A6D: goto L1A6D;
    case 0x1A6F: goto L1A6F;
    case 0x1A71: goto L1A71;
    case 0x1A73: goto L1A73;
    case 0x1A77: goto L1A77;
    case 0x1A7B: goto L1A7B;
    case 0x1A7E: goto L1A7E;
    case 0x1A7F: goto L1A7F;
    case 0x1A84: goto L1A84;
    case 0x1A86: goto L1A86;
    case 0x1A88: goto L1A88;
    case 0x1A89: goto L1A89;
    case 0x1A8A: goto L1A8A;
    case 0x1A8B: goto L1A8B;
    case 0x1A8D: goto L1A8D;
    case 0x1A8F: goto L1A8F;
    case 0x1A91: goto L1A91;
    case 0x1A93: goto L1A93;
    case 0x1A95: goto L1A95;
    case 0x1A97: goto L1A97;
    case 0x1A99: goto L1A99;
    case 0x1A9C: goto L1A9C;
    case 0x1A9E: goto L1A9E;
    case 0x1A9F: goto L1A9F;
    case 0x1AA2: goto L1AA2;
    case 0x1AA6: goto L1AA6;
    case 0x1AA7: goto L1AA7;
    case 0x1AA9: goto L1AA9;
    case 0x1AAA: goto L1AAA;
    case 0x1AAC: goto L1AAC;
    case 0x1AAE: goto L1AAE;
    case 0x1AB2: goto L1AB2;
    case 0x1AB3: goto L1AB3;
    case 0x1AB5: goto L1AB5;
    case 0x1AB9: goto L1AB9;
    case 0x1ABA: goto L1ABA;
    case 0x1ABC: goto L1ABC;
    case 0x1AC0: goto L1AC0;
    case 0x1AC1: goto L1AC1;
    case 0x1AC3: goto L1AC3;
    case 0x1AC4: goto L1AC4;
    case 0x1AC5: goto L1AC5;
    case 0x1AC6: goto L1AC6;
    case 0x1AC8: goto L1AC8;
    case 0x1ACA: goto L1ACA;
    case 0x1ACC: goto L1ACC;
    case 0x1ACE: goto L1ACE;
    case 0x1AD0: goto L1AD0;
    case 0x1AD2: goto L1AD2;
    case 0x1AD6: goto L1AD6;
    case 0x1ADA: goto L1ADA;
    case 0x1ADD: goto L1ADD;
    case 0x1ADE: goto L1ADE;
    case 0x1AE3: goto L1AE3;
    case 0x1AE5: goto L1AE5;
    case 0x1AE7: goto L1AE7;
    case 0x1AE8: goto L1AE8;
    case 0x1AE9: goto L1AE9;
    case 0x1AEA: goto L1AEA;
    case 0x1AEC: goto L1AEC;
    case 0x1AEE: goto L1AEE;
    case 0x1AF0: goto L1AF0;
    case 0x1AF2: goto L1AF2;
    case 0x1AF4: goto L1AF4;
    case 0x1AF6: goto L1AF6;
    case 0x1AF8: goto L1AF8;
    case 0x1AFB: goto L1AFB;
    case 0x1AFD: goto L1AFD;
    case 0x1AFE: goto L1AFE;
    case 0x1B01: goto L1B01;
    case 0x1B05: goto L1B05;
    case 0x1B06: goto L1B06;
    case 0x1B08: goto L1B08;
    case 0x1B09: goto L1B09;
    case 0x1B0B: goto L1B0B;
    case 0x1B0D: goto L1B0D;
    case 0x1B11: goto L1B11;
    case 0x1B12: goto L1B12;
    case 0x1B14: goto L1B14;
    case 0x1B18: goto L1B18;
    case 0x1B19: goto L1B19;
    case 0x1B1B: goto L1B1B;
    case 0x1B1F: goto L1B1F;
    case 0x1B20: goto L1B20;
    case 0x1B22: goto L1B22;
    case 0x1B23: goto L1B23;
    case 0x1B24: goto L1B24;
    case 0x1B25: goto L1B25;
    case 0x1B27: goto L1B27;
    case 0x1B29: goto L1B29;
    case 0x1B2B: goto L1B2B;
    case 0x1B2D: goto L1B2D;
    case 0x1B2F: goto L1B2F;
    case 0x1B31: goto L1B31;
    case 0x1B35: goto L1B35;
    case 0x1B39: goto L1B39;
    case 0x1B3C: goto L1B3C;
    case 0x1B3D: goto L1B3D;
    case 0x1B42: goto L1B42;
    case 0x1B44: goto L1B44;
    case 0x1B46: goto L1B46;
    case 0x1B47: goto L1B47;
    case 0x1B48: goto L1B48;
    case 0x1B49: goto L1B49;
    case 0x1B4B: goto L1B4B;
    case 0x1B4D: goto L1B4D;
    case 0x1B4F: goto L1B4F;
    case 0x1B51: goto L1B51;
    case 0x1B53: goto L1B53;
    case 0x1B55: goto L1B55;
    case 0x1B57: goto L1B57;
    case 0x1B5A: goto L1B5A;
    case 0x1B5C: goto L1B5C;
    case 0x1B5D: goto L1B5D;
    case 0x1B60: goto L1B60;
    case 0x1B64: goto L1B64;
    case 0x1B65: goto L1B65;
    case 0x1B67: goto L1B67;
    case 0x1B68: goto L1B68;
    case 0x1B6A: goto L1B6A;
    case 0x1B6C: goto L1B6C;
    case 0x1B70: goto L1B70;
    case 0x1B71: goto L1B71;
    case 0x1B73: goto L1B73;
    case 0x1B77: goto L1B77;
    case 0x1B78: goto L1B78;
    case 0x1B7A: goto L1B7A;
    case 0x1B7E: goto L1B7E;
    case 0x1B7F: goto L1B7F;
    case 0x1B81: goto L1B81;
    case 0x1B82: goto L1B82;
    case 0x1B83: goto L1B83;
    case 0x1B84: goto L1B84;
    case 0x1B86: goto L1B86;
    case 0x1B88: goto L1B88;
    case 0x1B8A: goto L1B8A;
    case 0x1B8C: goto L1B8C;
    case 0x1B8E: goto L1B8E;
    case 0x1B90: goto L1B90;
    case 0x1B94: goto L1B94;
    case 0x1B98: goto L1B98;
    case 0x1B9B: goto L1B9B;
    case 0x1B9C: goto L1B9C;
    case 0x1BA1: goto L1BA1;
    case 0x1BA3: goto L1BA3;
    case 0x1BA5: goto L1BA5;
    case 0x1BA6: goto L1BA6;
    case 0x1BA7: goto L1BA7;
    case 0x1BA8: goto L1BA8;
    case 0x1BAA: goto L1BAA;
    case 0x1BAC: goto L1BAC;
    case 0x1BAE: goto L1BAE;
    case 0x1BB0: goto L1BB0;
    case 0x1BB2: goto L1BB2;
    case 0x1BB4: goto L1BB4;
    case 0x1BB6: goto L1BB6;
    case 0x1BB9: goto L1BB9;
    case 0x1BBB: goto L1BBB;
    case 0x1BBC: goto L1BBC;
    case 0x1BBF: goto L1BBF;
    case 0x1BC3: goto L1BC3;
    case 0x1BC4: goto L1BC4;
    case 0x1BC6: goto L1BC6;
    case 0x1BC7: goto L1BC7;
    case 0x1BC9: goto L1BC9;
    case 0x1BCB: goto L1BCB;
    case 0x1BCF: goto L1BCF;
    case 0x1BD0: goto L1BD0;
    case 0x1BD2: goto L1BD2;
    case 0x1BD6: goto L1BD6;
    case 0x1BD7: goto L1BD7;
    case 0x1BD9: goto L1BD9;
    case 0x1BDD: goto L1BDD;
    case 0x1BDE: goto L1BDE;
    case 0x1BE0: goto L1BE0;
    case 0x1BE1: goto L1BE1;
    case 0x1BE2: goto L1BE2;
    case 0x1BE3: goto L1BE3;
    case 0x1BE5: goto L1BE5;
    case 0x1BE7: goto L1BE7;
    case 0x1BE9: goto L1BE9;
    case 0x1BEB: goto L1BEB;
    case 0x1BED: goto L1BED;
    case 0x1BEF: goto L1BEF;
    case 0x1BF3: goto L1BF3;
    case 0x1BF7: goto L1BF7;
    case 0x1BFA: goto L1BFA;
    case 0x1BFB: goto L1BFB;
    case 0x1C00: goto L1C00;
    case 0x1C02: goto L1C02;
    case 0x1C04: goto L1C04;
    case 0x1C05: goto L1C05;
    case 0x1C06: goto L1C06;
    case 0x1C07: goto L1C07;
    case 0x1C09: goto L1C09;
    case 0x1C0B: goto L1C0B;
    case 0x1C0D: goto L1C0D;
    case 0x1C0F: goto L1C0F;
    case 0x1C11: goto L1C11;
    case 0x1C13: goto L1C13;
    case 0x1C15: goto L1C15;
    case 0x1C18: goto L1C18;
    case 0x1C1A: goto L1C1A;
    case 0x1C1B: goto L1C1B;
    case 0x1C1E: goto L1C1E;
    case 0x1C22: goto L1C22;
    case 0x1C23: goto L1C23;
    case 0x1C25: goto L1C25;
    case 0x1C26: goto L1C26;
    case 0x1C28: goto L1C28;
    case 0x1C2A: goto L1C2A;
    case 0x1C2E: goto L1C2E;
    case 0x1C2F: goto L1C2F;
    case 0x1C31: goto L1C31;
    case 0x1C35: goto L1C35;
    case 0x1C36: goto L1C36;
    case 0x1C38: goto L1C38;
    case 0x1C3C: goto L1C3C;
    case 0x1C3D: goto L1C3D;
    case 0x1C3F: goto L1C3F;
    case 0x1C40: goto L1C40;
    case 0x1C41: goto L1C41;
    case 0x1C42: goto L1C42;
    case 0x1C44: goto L1C44;
    case 0x1C46: goto L1C46;
    case 0x1C48: goto L1C48;
    case 0x1C4A: goto L1C4A;
    case 0x1C4C: goto L1C4C;
    case 0x1C4E: goto L1C4E;
    case 0x1C52: goto L1C52;
    case 0x1C56: goto L1C56;
    case 0x1C59: goto L1C59;
    case 0x1C5A: goto L1C5A;
    case 0x1C5F: goto L1C5F;
    case 0x1C61: goto L1C61;
    case 0x1C63: goto L1C63;
    case 0x1C64: goto L1C64;
    case 0x1C65: goto L1C65;
    case 0x1C66: goto L1C66;
    case 0x1C68: goto L1C68;
    case 0x1C6A: goto L1C6A;
    case 0x1C6C: goto L1C6C;
    case 0x1C6E: goto L1C6E;
    case 0x1C70: goto L1C70;
    case 0x1C72: goto L1C72;
    case 0x1C74: goto L1C74;
    case 0x1C77: goto L1C77;
    case 0x1C79: goto L1C79;
    case 0x1C7A: goto L1C7A;
    case 0x1C7D: goto L1C7D;
    case 0x1C81: goto L1C81;
    case 0x1C82: goto L1C82;
    case 0x1C84: goto L1C84;
    case 0x1C85: goto L1C85;
    case 0x1C87: goto L1C87;
    case 0x1C89: goto L1C89;
    case 0x1C8D: goto L1C8D;
    case 0x1C8E: goto L1C8E;
    case 0x1C90: goto L1C90;
    case 0x1C94: goto L1C94;
    case 0x1C95: goto L1C95;
    case 0x1C97: goto L1C97;
    case 0x1C9B: goto L1C9B;
    case 0x1C9C: goto L1C9C;
    case 0x1C9E: goto L1C9E;
    case 0x1C9F: goto L1C9F;
    case 0x1CA0: goto L1CA0;
    case 0x1CA1: goto L1CA1;
    case 0x1CA3: goto L1CA3;
    case 0x1CA5: goto L1CA5;
    case 0x1CA7: goto L1CA7;
    case 0x1CA9: goto L1CA9;
    case 0x1CAB: goto L1CAB;
    case 0x1CAD: goto L1CAD;
    case 0x1CB1: goto L1CB1;
    case 0x1CB5: goto L1CB5;
    case 0x1CB8: goto L1CB8;
    case 0x1CB9: goto L1CB9;
    case 0x1CBE: goto L1CBE;
    case 0x1CC0: goto L1CC0;
    case 0x1CC2: goto L1CC2;
    case 0x1CC3: goto L1CC3;
    case 0x1CC4: goto L1CC4;
    case 0x1CC5: goto L1CC5;
    case 0x1CC7: goto L1CC7;
    case 0x1CC9: goto L1CC9;
    case 0x1CCB: goto L1CCB;
    case 0x1CCD: goto L1CCD;
    case 0x1CCF: goto L1CCF;
    case 0x1CD1: goto L1CD1;
    case 0x1CD3: goto L1CD3;
    case 0x1CD6: goto L1CD6;
    case 0x1CD8: goto L1CD8;
    case 0x1CD9: goto L1CD9;
    case 0x1CDC: goto L1CDC;
    case 0x1CE0: goto L1CE0;
    case 0x1CE1: goto L1CE1;
    case 0x1CE3: goto L1CE3;
    case 0x1CE4: goto L1CE4;
    case 0x1CE6: goto L1CE6;
    case 0x1CE8: goto L1CE8;
    case 0x1CEC: goto L1CEC;
    case 0x1CED: goto L1CED;
    case 0x1CEF: goto L1CEF;
    case 0x1CF3: goto L1CF3;
    case 0x1CF4: goto L1CF4;
    case 0x1CF6: goto L1CF6;
    case 0x1CFA: goto L1CFA;
    case 0x1CFB: goto L1CFB;
    case 0x1CFD: goto L1CFD;
    case 0x1CFE: goto L1CFE;
    case 0x1CFF: goto L1CFF;
    case 0x1D00: goto L1D00;
    case 0x1D02: goto L1D02;
    case 0x1D04: goto L1D04;
    case 0x1D06: goto L1D06;
    case 0x1D08: goto L1D08;
    case 0x1D0A: goto L1D0A;
    case 0x1D0C: goto L1D0C;
    case 0x1D10: goto L1D10;
    case 0x1D14: goto L1D14;
    case 0x1D17: goto L1D17;
    case 0x1D18: goto L1D18;
    case 0x1D1D: goto L1D1D;
    case 0x1D1F: goto L1D1F;
    case 0x1D21: goto L1D21;
    case 0x1D22: goto L1D22;
    case 0x1D23: goto L1D23;
    case 0x1D24: goto L1D24;
    case 0x1D26: goto L1D26;
    case 0x1D28: goto L1D28;
    case 0x1D2A: goto L1D2A;
    case 0x1D2C: goto L1D2C;
    case 0x1D2E: goto L1D2E;
    case 0x1D30: goto L1D30;
    case 0x1D32: goto L1D32;
    case 0x1D35: goto L1D35;
    case 0x1D37: goto L1D37;
    case 0x1D38: goto L1D38;
    case 0x1D3B: goto L1D3B;
    case 0x1D3F: goto L1D3F;
    case 0x1D40: goto L1D40;
    case 0x1D42: goto L1D42;
    case 0x1D43: goto L1D43;
    case 0x1D45: goto L1D45;
    case 0x1D47: goto L1D47;
    case 0x1D4B: goto L1D4B;
    case 0x1D4C: goto L1D4C;
    case 0x1D4E: goto L1D4E;
    case 0x1D52: goto L1D52;
    case 0x1D53: goto L1D53;
    case 0x1D55: goto L1D55;
    case 0x1D59: goto L1D59;
    case 0x1D5A: goto L1D5A;
    case 0x1D5C: goto L1D5C;
    case 0x1D5D: goto L1D5D;
    case 0x1D5E: goto L1D5E;
    case 0x1D5F: goto L1D5F;
    case 0x1D61: goto L1D61;
    case 0x1D63: goto L1D63;
    case 0x1D65: goto L1D65;
    case 0x1D67: goto L1D67;
    case 0x1D69: goto L1D69;
    case 0x1D6B: goto L1D6B;
    case 0x1D6F: goto L1D6F;
    case 0x1D73: goto L1D73;
    case 0x1D76: goto L1D76;
    case 0x1D77: goto L1D77;
    case 0x1D7C: goto L1D7C;
    case 0x1D7E: goto L1D7E;
    case 0x1D80: goto L1D80;
    case 0x1D81: goto L1D81;
    case 0x1D82: goto L1D82;
    case 0x1D83: goto L1D83;
    case 0x1D85: goto L1D85;
    case 0x1D87: goto L1D87;
    case 0x1D89: goto L1D89;
    case 0x1D8B: goto L1D8B;
    case 0x1D8D: goto L1D8D;
    case 0x1D8F: goto L1D8F;
    case 0x1D91: goto L1D91;
    case 0x1D94: goto L1D94;
    case 0x1D96: goto L1D96;
    case 0x1D97: goto L1D97;
    case 0x1D9A: goto L1D9A;
    case 0x1D9E: goto L1D9E;
    case 0x1D9F: goto L1D9F;
    case 0x1DA1: goto L1DA1;
    case 0x1DA2: goto L1DA2;
    case 0x1DA4: goto L1DA4;
    case 0x1DA6: goto L1DA6;
    case 0x1DAA: goto L1DAA;
    case 0x1DAB: goto L1DAB;
    case 0x1DAD: goto L1DAD;
    case 0x1DB1: goto L1DB1;
    case 0x1DB2: goto L1DB2;
    case 0x1DB4: goto L1DB4;
    case 0x1DB8: goto L1DB8;
    case 0x1DB9: goto L1DB9;
    case 0x1DBB: goto L1DBB;
    case 0x1DBC: goto L1DBC;
    case 0x1DBD: goto L1DBD;
    case 0x1DBE: goto L1DBE;
    case 0x1DC0: goto L1DC0;
    case 0x1DC2: goto L1DC2;
    case 0x1DC4: goto L1DC4;
    case 0x1DC6: goto L1DC6;
    case 0x1DC8: goto L1DC8;
    case 0x1DCA: goto L1DCA;
    case 0x1DCE: goto L1DCE;
    case 0x1DD2: goto L1DD2;
    case 0x1DD5: goto L1DD5;
    case 0x1DD6: goto L1DD6;
    case 0x1DDB: goto L1DDB;
    case 0x1DDD: goto L1DDD;
    case 0x1DDF: goto L1DDF;
    case 0x1DE0: goto L1DE0;
    case 0x1DE1: goto L1DE1;
    case 0x1DE2: goto L1DE2;
    case 0x1DE4: goto L1DE4;
    case 0x1DE6: goto L1DE6;
    case 0x1DE8: goto L1DE8;
    case 0x1DEA: goto L1DEA;
    case 0x1DEC: goto L1DEC;
    case 0x1DEE: goto L1DEE;
    case 0x1DF0: goto L1DF0;
    case 0x1DF3: goto L1DF3;
    case 0x1DF5: goto L1DF5;
    case 0x1DF6: goto L1DF6;
    case 0x1DF9: goto L1DF9;
    case 0x1DFD: goto L1DFD;
    case 0x1DFE: goto L1DFE;
    case 0x1E00: goto L1E00;
    case 0x1E01: goto L1E01;
    case 0x1E03: goto L1E03;
    case 0x1E05: goto L1E05;
    case 0x1E09: goto L1E09;
    case 0x1E0A: goto L1E0A;
    case 0x1E0C: goto L1E0C;
    case 0x1E10: goto L1E10;
    case 0x1E11: goto L1E11;
    case 0x1E13: goto L1E13;
    case 0x1E17: goto L1E17;
    case 0x1E18: goto L1E18;
    case 0x1E1A: goto L1E1A;
    case 0x1E1B: goto L1E1B;
    case 0x1E1C: goto L1E1C;
    case 0x1E1D: goto L1E1D;
    case 0x1E1F: goto L1E1F;
    case 0x1E21: goto L1E21;
    case 0x1E23: goto L1E23;
    case 0x1E25: goto L1E25;
    case 0x1E27: goto L1E27;
    case 0x1E29: goto L1E29;
    case 0x1E2D: goto L1E2D;
    case 0x1E31: goto L1E31;
    case 0x1E34: goto L1E34;
    case 0x1E35: goto L1E35;
    case 0x1E3A: goto L1E3A;
    case 0x1E3C: goto L1E3C;
    case 0x1E3E: goto L1E3E;
    case 0x1E3F: goto L1E3F;
    case 0x1E40: goto L1E40;
    case 0x1E41: goto L1E41;
    case 0x1E43: goto L1E43;
    case 0x1E45: goto L1E45;
    case 0x1E47: goto L1E47;
    case 0x1E49: goto L1E49;
    case 0x1E4B: goto L1E4B;
    case 0x1E4D: goto L1E4D;
    case 0x1E4F: goto L1E4F;
    case 0x1E52: goto L1E52;
    case 0x1E54: goto L1E54;
    case 0x1E55: goto L1E55;
    case 0x1E58: goto L1E58;
    case 0x1E5C: goto L1E5C;
    case 0x1E5D: goto L1E5D;
    case 0x1E5F: goto L1E5F;
    case 0x1E60: goto L1E60;
    case 0x1E62: goto L1E62;
    case 0x1E64: goto L1E64;
    case 0x1E68: goto L1E68;
    case 0x1E69: goto L1E69;
    case 0x1E6B: goto L1E6B;
    case 0x1E6F: goto L1E6F;
    case 0x1E70: goto L1E70;
    case 0x1E72: goto L1E72;
    case 0x1E76: goto L1E76;
    case 0x1E77: goto L1E77;
    case 0x1E79: goto L1E79;
    case 0x1E7A: goto L1E7A;
    case 0x1E7B: goto L1E7B;
    case 0x1E7C: goto L1E7C;
    case 0x1E7E: goto L1E7E;
    case 0x1E80: goto L1E80;
    case 0x1E82: goto L1E82;
    case 0x1E84: goto L1E84;
    case 0x1E86: goto L1E86;
    case 0x1E88: goto L1E88;
    case 0x1E8C: goto L1E8C;
    case 0x1E90: goto L1E90;
    case 0x1E93: goto L1E93;
    case 0x1E94: goto L1E94;
    case 0x1E99: goto L1E99;
    case 0x1E9B: goto L1E9B;
    case 0x1E9D: goto L1E9D;
    case 0x1E9E: goto L1E9E;
    case 0x1E9F: goto L1E9F;
    case 0x1EA0: goto L1EA0;
    case 0x1EA2: goto L1EA2;
    case 0x1EA4: goto L1EA4;
    case 0x1EA6: goto L1EA6;
    case 0x1EA8: goto L1EA8;
    case 0x1EAA: goto L1EAA;
    case 0x1EAC: goto L1EAC;
    case 0x1EAE: goto L1EAE;
    case 0x1EB1: goto L1EB1;
    case 0x1EB3: goto L1EB3;
    case 0x1EB4: goto L1EB4;
    case 0x1EB7: goto L1EB7;
    case 0x1EBB: goto L1EBB;
    case 0x1EBC: goto L1EBC;
    case 0x1EBE: goto L1EBE;
    case 0x1EBF: goto L1EBF;
    case 0x1EC1: goto L1EC1;
    case 0x1EC3: goto L1EC3;
    case 0x1EC7: goto L1EC7;
    case 0x1EC8: goto L1EC8;
    case 0x1ECA: goto L1ECA;
    case 0x1ECE: goto L1ECE;
    case 0x1ECF: goto L1ECF;
    case 0x1ED1: goto L1ED1;
    case 0x1ED5: goto L1ED5;
    case 0x1ED6: goto L1ED6;
    case 0x1ED8: goto L1ED8;
    case 0x1ED9: goto L1ED9;
    case 0x1EDA: goto L1EDA;
    case 0x1EDB: goto L1EDB;
    case 0x1EDD: goto L1EDD;
    case 0x1EDF: goto L1EDF;
    case 0x1EE1: goto L1EE1;
    case 0x1EE3: goto L1EE3;
    case 0x1EE5: goto L1EE5;
    case 0x1EE7: goto L1EE7;
    case 0x1EEB: goto L1EEB;
    case 0x1EEF: goto L1EEF;
    case 0x1EF2: goto L1EF2;
    case 0x1EF3: goto L1EF3;
    case 0x1EF8: goto L1EF8;
    case 0x1EFA: goto L1EFA;
    case 0x1EFC: goto L1EFC;
    case 0x1EFD: goto L1EFD;
    case 0x1EFE: goto L1EFE;
    case 0x1EFF: goto L1EFF;
    case 0x1F01: goto L1F01;
    case 0x1F03: goto L1F03;
    case 0x1F05: goto L1F05;
    case 0x1F07: goto L1F07;
    case 0x1F09: goto L1F09;
    case 0x1F0B: goto L1F0B;
    case 0x1F0D: goto L1F0D;
    case 0x1F10: goto L1F10;
    case 0x1F12: goto L1F12;
    case 0x1F13: goto L1F13;
    case 0x1F16: goto L1F16;
    case 0x1F1A: goto L1F1A;
    case 0x1F1B: goto L1F1B;
    case 0x1F1D: goto L1F1D;
    case 0x1F1E: goto L1F1E;
    case 0x1F20: goto L1F20;
    case 0x1F22: goto L1F22;
    case 0x1F26: goto L1F26;
    case 0x1F27: goto L1F27;
    case 0x1F29: goto L1F29;
    case 0x1F2D: goto L1F2D;
    case 0x1F2E: goto L1F2E;
    case 0x1F30: goto L1F30;
    case 0x1F34: goto L1F34;
    case 0x1F35: goto L1F35;
    case 0x1F37: goto L1F37;
    case 0x1F38: goto L1F38;
    case 0x1F39: goto L1F39;
    case 0x1F3A: goto L1F3A;
    case 0x1F3C: goto L1F3C;
    case 0x1F3E: goto L1F3E;
    case 0x1F40: goto L1F40;
    case 0x1F42: goto L1F42;
    case 0x1F44: goto L1F44;
    case 0x1F46: goto L1F46;
    case 0x1F4A: goto L1F4A;
    case 0x1F4E: goto L1F4E;
    case 0x1F51: goto L1F51;
    case 0x1F52: goto L1F52;
    case 0x1F57: goto L1F57;
    case 0x1F59: goto L1F59;
    case 0x1F5B: goto L1F5B;
    case 0x1F5C: goto L1F5C;
    case 0x1F5D: goto L1F5D;
    case 0x1F5E: goto L1F5E;
    case 0x1F60: goto L1F60;
    case 0x1F62: goto L1F62;
    case 0x1F64: goto L1F64;
    case 0x1F66: goto L1F66;
    case 0x1F68: goto L1F68;
    case 0x1F6A: goto L1F6A;
    case 0x1F6C: goto L1F6C;
    case 0x1F6F: goto L1F6F;
    case 0x1F71: goto L1F71;
    case 0x1F72: goto L1F72;
    case 0x1F75: goto L1F75;
    case 0x1F79: goto L1F79;
    case 0x1F7A: goto L1F7A;
    case 0x1F7C: goto L1F7C;
    case 0x1F7D: goto L1F7D;
    case 0x1F7F: goto L1F7F;
    case 0x1F81: goto L1F81;
    case 0x1F85: goto L1F85;
    case 0x1F86: goto L1F86;
    case 0x1F88: goto L1F88;
    case 0x1F8C: goto L1F8C;
    case 0x1F8D: goto L1F8D;
    case 0x1F8F: goto L1F8F;
    case 0x1F93: goto L1F93;
    case 0x1F94: goto L1F94;
    case 0x1F96: goto L1F96;
    case 0x1F97: goto L1F97;
    case 0x1F98: goto L1F98;
    case 0x1F99: goto L1F99;
    case 0x1F9B: goto L1F9B;
    case 0x1F9D: goto L1F9D;
    case 0x1F9F: goto L1F9F;
    case 0x1FA1: goto L1FA1;
    case 0x1FA3: goto L1FA3;
    case 0x1FA5: goto L1FA5;
    case 0x1FA9: goto L1FA9;
    case 0x1FAD: goto L1FAD;
    case 0x1FB0: goto L1FB0;
    case 0x1FB1: goto L1FB1;
    case 0x1FB6: goto L1FB6;
    case 0x1FB8: goto L1FB8;
    case 0x1FBA: goto L1FBA;
    case 0x1FBB: goto L1FBB;
    case 0x1FBC: goto L1FBC;
    case 0x1FBD: goto L1FBD;
    case 0x1FBF: goto L1FBF;
    case 0x1FC1: goto L1FC1;
    case 0x1FC3: goto L1FC3;
    case 0x1FC5: goto L1FC5;
    case 0x1FC7: goto L1FC7;
    case 0x1FC9: goto L1FC9;
    case 0x1FCB: goto L1FCB;
    case 0x1FCE: goto L1FCE;
    case 0x1FD0: goto L1FD0;
    case 0x1FD1: goto L1FD1;
    case 0x1FD4: goto L1FD4;
    case 0x1FD8: goto L1FD8;
    case 0x1FD9: goto L1FD9;
    case 0x1FDB: goto L1FDB;
    case 0x1FDC: goto L1FDC;
    case 0x1FDE: goto L1FDE;
    case 0x1FE0: goto L1FE0;
    case 0x1FE4: goto L1FE4;
    case 0x1FE5: goto L1FE5;
    case 0x1FE7: goto L1FE7;
    case 0x1FEB: goto L1FEB;
    case 0x1FEC: goto L1FEC;
    case 0x1FEE: goto L1FEE;
    case 0x1FF2: goto L1FF2;
    case 0x1FF3: goto L1FF3;
    case 0x1FF5: goto L1FF5;
    case 0x1FF6: goto L1FF6;
    case 0x1FF7: goto L1FF7;
    case 0x1FF8: goto L1FF8;
    case 0x1FFA: goto L1FFA;
    case 0x1FFC: goto L1FFC;
    case 0x1FFE: goto L1FFE;
    case 0x2000: goto L2000;
    case 0x2002: goto L2002;
    case 0x2004: goto L2004;
    case 0x2008: goto L2008;
    case 0x200C: goto L200C;
    case 0x200F: goto L200F;
    case 0x2010: goto L2010;
    case 0x2015: goto L2015;
    case 0x2017: goto L2017;
    case 0x2019: goto L2019;
    case 0x201A: goto L201A;
    case 0x201B: goto L201B;
    case 0x201C: goto L201C;
    case 0x201E: goto L201E;
    case 0x2020: goto L2020;
    case 0x2022: goto L2022;
    case 0x2024: goto L2024;
    case 0x2026: goto L2026;
    case 0x2028: goto L2028;
    case 0x202A: goto L202A;
    case 0x202D: goto L202D;
    case 0x202F: goto L202F;
    case 0x2030: goto L2030;
    case 0x2033: goto L2033;
    case 0x2037: goto L2037;
    case 0x2038: goto L2038;
    case 0x203A: goto L203A;
    case 0x203B: goto L203B;
    case 0x203D: goto L203D;
    case 0x203F: goto L203F;
    case 0x2043: goto L2043;
    case 0x2044: goto L2044;
    case 0x2046: goto L2046;
    case 0x204A: goto L204A;
    case 0x204B: goto L204B;
    case 0x204D: goto L204D;
    case 0x2051: goto L2051;
    case 0x2052: goto L2052;
    case 0x2054: goto L2054;
    case 0x2055: goto L2055;
    case 0x2056: goto L2056;
    case 0x2057: goto L2057;
    case 0x2059: goto L2059;
    case 0x205B: goto L205B;
    case 0x205D: goto L205D;
    case 0x205F: goto L205F;
    case 0x2061: goto L2061;
    case 0x2063: goto L2063;
    case 0x2067: goto L2067;
    case 0x206B: goto L206B;
    case 0x206E: goto L206E;
    case 0x206F: goto L206F;
    case 0x2074: goto L2074;
    case 0x2076: goto L2076;
    case 0x2078: goto L2078;
    case 0x2079: goto L2079;
    case 0x207A: goto L207A;
    case 0x207B: goto L207B;
    case 0x207D: goto L207D;
    case 0x207F: goto L207F;
    case 0x2081: goto L2081;
    case 0x2083: goto L2083;
    case 0x2085: goto L2085;
    case 0x2087: goto L2087;
    case 0x2089: goto L2089;
    case 0x208C: goto L208C;
    case 0x208E: goto L208E;
    case 0x208F: goto L208F;
    case 0x2092: goto L2092;
    case 0x2096: goto L2096;
    case 0x2097: goto L2097;
    case 0x2099: goto L2099;
    case 0x209A: goto L209A;
    case 0x209C: goto L209C;
    case 0x209E: goto L209E;
    case 0x20A2: goto L20A2;
    case 0x20A3: goto L20A3;
    case 0x20A5: goto L20A5;
    case 0x20A9: goto L20A9;
    case 0x20AA: goto L20AA;
    case 0x20AC: goto L20AC;
    case 0x20B0: goto L20B0;
    case 0x20B1: goto L20B1;
    case 0x20B3: goto L20B3;
    case 0x20B4: goto L20B4;
    case 0x20B5: goto L20B5;
    case 0x20B6: goto L20B6;
    case 0x20B8: goto L20B8;
    case 0x20BA: goto L20BA;
    case 0x20BC: goto L20BC;
    case 0x20BE: goto L20BE;
    case 0x20C0: goto L20C0;
    case 0x20C2: goto L20C2;
    case 0x20C6: goto L20C6;
    case 0x20C8: goto L20C8;
    case 0x20CA: goto L20CA;
    case 0x20CC: goto L20CC;
    case 0x20CE: goto L20CE;
    case 0x20D0: goto L20D0;
    case 0x20D3: goto L20D3;
    case 0x20D5: goto L20D5;
    case 0x20D6: goto L20D6;
    case 0x20D9: goto L20D9;
    case 0x20DD: goto L20DD;
    case 0x20DE: goto L20DE;
    case 0x20E0: goto L20E0;
    case 0x20E1: goto L20E1;
    case 0x20E3: goto L20E3;
    case 0x20E5: goto L20E5;
    case 0x20E9: goto L20E9;
    case 0x20EA: goto L20EA;
    case 0x20EC: goto L20EC;
    case 0x20F0: goto L20F0;
    case 0x20F1: goto L20F1;
    case 0x20F3: goto L20F3;
    case 0x20F7: goto L20F7;
    case 0x20F8: goto L20F8;
    case 0x20FA: goto L20FA;
    case 0x20FF: goto L20FF;
    case 0x2101: goto L2101;
    case 0x2106: goto L2106;
    case 0x210B: goto L210B;
    case 0x210D: goto L210D;
    case 0x210F: goto L210F;
    case 0x2113: goto L2113;
    case 0x2115: goto L2115;
    case 0x2117: goto L2117;
    case 0x211B: goto L211B;
    case 0x211F: goto L211F;
    case 0x2124: goto L2124;
    case 0x2126: goto L2126;
    case 0x2128: goto L2128;
    case 0x212A: goto L212A;
    case 0x212C: goto L212C;
    case 0x212E: goto L212E;
    case 0x2130: goto L2130;
    case 0x2132: goto L2132;
    case 0x2134: goto L2134;
    case 0x2136: goto L2136;
    case 0x2139: goto L2139;
    case 0x213C: goto L213C;
    case 0x213F: goto L213F;
    case 0x2140: goto L2140;
    case 0x2141: goto L2141;
    case 0x2142: goto L2142;
    case 0x2146: goto L2146;
    case 0x2148: goto L2148;
    case 0x214A: goto L214A;
    case 0x214D: goto L214D;
    case 0x214E: goto L214E;
    case 0x2151: goto L2151;
    case 0x2153: goto L2153;
    case 0x2154: goto L2154;
    case 0x2157: goto L2157;
    case 0x215A: goto L215A;
    case 0x215B: goto L215B;
    case 0x215C: goto L215C;
    case 0x215E: goto L215E;
    case 0x2160: goto L2160;
    case 0x2162: goto L2162;
    case 0x2163: goto L2163;
    case 0x2165: goto L2165;
    case 0x2167: goto L2167;
    case 0x2168: goto L2168;
    case 0x216B: goto L216B;
    case 0x216C: goto L216C;
    case 0x216D: goto L216D;
    case 0x2171: goto L2171;
    case 0x2173: goto L2173;
    case 0x2175: goto L2175;
    case 0x2178: goto L2178;
    case 0x2179: goto L2179;
    case 0x217C: goto L217C;
    case 0x217E: goto L217E;
    case 0x217F: goto L217F;
    case 0x2182: goto L2182;
    case 0x2185: goto L2185;
    case 0x2186: goto L2186;
    case 0x2187: goto L2187;
    case 0x2189: goto L2189;
    case 0x218B: goto L218B;
    case 0x218D: goto L218D;
    case 0x218E: goto L218E;
    case 0x2190: goto L2190;
    case 0x2192: goto L2192;
    case 0x2193: goto L2193;
    case 0x2196: goto L2196;
    case 0x2197: goto L2197;
    case 0x2198: goto L2198;
    case 0x219C: goto L219C;
    case 0x219E: goto L219E;
    case 0x21A0: goto L21A0;
    case 0x21A3: goto L21A3;
    case 0x21A4: goto L21A4;
    case 0x21A7: goto L21A7;
    case 0x21A9: goto L21A9;
    case 0x21AA: goto L21AA;
    case 0x21AD: goto L21AD;
    case 0x21B0: goto L21B0;
    case 0x21B1: goto L21B1;
    case 0x21B2: goto L21B2;
    case 0x21B4: goto L21B4;
    case 0x21B6: goto L21B6;
    case 0x21B8: goto L21B8;
    case 0x21B9: goto L21B9;
    case 0x21BB: goto L21BB;
    case 0x21BD: goto L21BD;
    case 0x21BE: goto L21BE;
    case 0x21C1: goto L21C1;
    case 0x21C2: goto L21C2;
    case 0x21C3: goto L21C3;
    case 0x21C7: goto L21C7;
    case 0x21C9: goto L21C9;
    case 0x21CB: goto L21CB;
    case 0x21CE: goto L21CE;
    case 0x21CF: goto L21CF;
    case 0x21D2: goto L21D2;
    case 0x21D4: goto L21D4;
    case 0x21D5: goto L21D5;
    case 0x21D8: goto L21D8;
    case 0x21DB: goto L21DB;
    case 0x21DC: goto L21DC;
    case 0x21DD: goto L21DD;
    case 0x21DF: goto L21DF;
    case 0x21E1: goto L21E1;
    case 0x21E3: goto L21E3;
    case 0x21E4: goto L21E4;
    case 0x21E6: goto L21E6;
    case 0x21E8: goto L21E8;
    case 0x21E9: goto L21E9;
    case 0x21EC: goto L21EC;
    case 0x21ED: goto L21ED;
    case 0x21EE: goto L21EE;
    case 0x21F2: goto L21F2;
    case 0x21F4: goto L21F4;
    case 0x21F6: goto L21F6;
    case 0x21F9: goto L21F9;
    case 0x21FA: goto L21FA;
    case 0x21FD: goto L21FD;
    case 0x21FF: goto L21FF;
    case 0x2200: goto L2200;
    case 0x2203: goto L2203;
    case 0x2206: goto L2206;
    case 0x2207: goto L2207;
    case 0x2208: goto L2208;
    case 0x220A: goto L220A;
    case 0x220C: goto L220C;
    case 0x220E: goto L220E;
    case 0x220F: goto L220F;
    case 0x2211: goto L2211;
    case 0x2213: goto L2213;
    case 0x2214: goto L2214;
    case 0x2217: goto L2217;
    case 0x2218: goto L2218;
    case 0x2219: goto L2219;
    case 0x221D: goto L221D;
    case 0x221F: goto L221F;
    case 0x2221: goto L2221;
    case 0x2224: goto L2224;
    case 0x2225: goto L2225;
    case 0x2228: goto L2228;
    case 0x222A: goto L222A;
    case 0x222B: goto L222B;
    case 0x222E: goto L222E;
    case 0x2231: goto L2231;
    case 0x2232: goto L2232;
    case 0x2233: goto L2233;
    case 0x2235: goto L2235;
    case 0x2237: goto L2237;
    case 0x2239: goto L2239;
    case 0x223A: goto L223A;
    case 0x223C: goto L223C;
    case 0x223E: goto L223E;
    case 0x223F: goto L223F;
    case 0x2242: goto L2242;
    case 0x2243: goto L2243;
    case 0x2244: goto L2244;
    case 0x2248: goto L2248;
    case 0x224A: goto L224A;
    case 0x224C: goto L224C;
    case 0x224F: goto L224F;
    case 0x2250: goto L2250;
    case 0x2253: goto L2253;
    case 0x2255: goto L2255;
    case 0x2256: goto L2256;
    case 0x2259: goto L2259;
    case 0x225C: goto L225C;
    case 0x225D: goto L225D;
    case 0x225E: goto L225E;
    case 0x2260: goto L2260;
    case 0x2262: goto L2262;
    case 0x2264: goto L2264;
    case 0x2265: goto L2265;
    case 0x2267: goto L2267;
    case 0x2269: goto L2269;
    case 0x226A: goto L226A;
    case 0x226D: goto L226D;
    case 0x226E: goto L226E;
    case 0x226F: goto L226F;
    case 0x2273: goto L2273;
    case 0x2275: goto L2275;
    case 0x2277: goto L2277;
    case 0x227A: goto L227A;
    case 0x227B: goto L227B;
    case 0x227E: goto L227E;
    case 0x2280: goto L2280;
    case 0x2281: goto L2281;
    case 0x2284: goto L2284;
    case 0x2287: goto L2287;
    case 0x2288: goto L2288;
    case 0x2289: goto L2289;
    case 0x228B: goto L228B;
    case 0x228D: goto L228D;
    case 0x228F: goto L228F;
    case 0x2290: goto L2290;
    case 0x2292: goto L2292;
    case 0x2294: goto L2294;
    case 0x2295: goto L2295;
    case 0x2298: goto L2298;
    case 0x2299: goto L2299;
    case 0x229A: goto L229A;
    case 0x229E: goto L229E;
    case 0x22A0: goto L22A0;
    case 0x22A2: goto L22A2;
    case 0x22A5: goto L22A5;
    case 0x22A6: goto L22A6;
    case 0x22A9: goto L22A9;
    case 0x22AB: goto L22AB;
    case 0x22AC: goto L22AC;
    case 0x22AF: goto L22AF;
    case 0x22B2: goto L22B2;
    case 0x22B3: goto L22B3;
    case 0x22B4: goto L22B4;
    case 0x22B6: goto L22B6;
    case 0x22B8: goto L22B8;
    case 0x22BA: goto L22BA;
    case 0x22BB: goto L22BB;
    case 0x22BD: goto L22BD;
    case 0x22BF: goto L22BF;
    case 0x22C0: goto L22C0;
    case 0x22C3: goto L22C3;
    case 0x22C4: goto L22C4;
    case 0x22C5: goto L22C5;
    case 0x22C9: goto L22C9;
    case 0x22CB: goto L22CB;
    case 0x22CD: goto L22CD;
    case 0x22D0: goto L22D0;
    case 0x22D1: goto L22D1;
    case 0x22D4: goto L22D4;
    case 0x22D6: goto L22D6;
    case 0x22D7: goto L22D7;
    case 0x22DA: goto L22DA;
    case 0x22DD: goto L22DD;
    case 0x22DE: goto L22DE;
    case 0x22DF: goto L22DF;
    case 0x22E1: goto L22E1;
    case 0x22E3: goto L22E3;
    case 0x22E5: goto L22E5;
    case 0x22E6: goto L22E6;
    case 0x22E8: goto L22E8;
    case 0x22EA: goto L22EA;
    case 0x22EB: goto L22EB;
    case 0x22EE: goto L22EE;
    case 0x22EF: goto L22EF;
    case 0x22F0: goto L22F0;
    case 0x22F4: goto L22F4;
    case 0x22F6: goto L22F6;
    case 0x22F8: goto L22F8;
    case 0x22FB: goto L22FB;
    case 0x22FC: goto L22FC;
    case 0x22FF: goto L22FF;
    case 0x2301: goto L2301;
    case 0x2302: goto L2302;
    case 0x2305: goto L2305;
    case 0x2308: goto L2308;
    case 0x2309: goto L2309;
    case 0x230A: goto L230A;
    case 0x230C: goto L230C;
    case 0x230E: goto L230E;
    case 0x2310: goto L2310;
    case 0x2311: goto L2311;
    case 0x2313: goto L2313;
    case 0x2315: goto L2315;
    case 0x2316: goto L2316;
    case 0x2319: goto L2319;
    case 0x231A: goto L231A;
    case 0x231B: goto L231B;
    case 0x231F: goto L231F;
    case 0x2321: goto L2321;
    case 0x2323: goto L2323;
    case 0x2326: goto L2326;
    case 0x2327: goto L2327;
    case 0x232A: goto L232A;
    case 0x232C: goto L232C;
    case 0x232D: goto L232D;
    case 0x2330: goto L2330;
    case 0x2333: goto L2333;
    case 0x2334: goto L2334;
    case 0x2335: goto L2335;
    case 0x2337: goto L2337;
    case 0x2339: goto L2339;
    case 0x233B: goto L233B;
    case 0x233C: goto L233C;
    case 0x233E: goto L233E;
    case 0x2340: goto L2340;
    case 0x2341: goto L2341;
    case 0x2344: goto L2344;
    case 0x2345: goto L2345;
    case 0x2346: goto L2346;
    case 0x234A: goto L234A;
    case 0x234C: goto L234C;
    case 0x234E: goto L234E;
    case 0x2351: goto L2351;
    case 0x2352: goto L2352;
    case 0x2355: goto L2355;
    case 0x2357: goto L2357;
    case 0x2358: goto L2358;
    case 0x235B: goto L235B;
    case 0x235E: goto L235E;
    case 0x235F: goto L235F;
    case 0x2360: goto L2360;
    case 0x2362: goto L2362;
    case 0x2364: goto L2364;
    case 0x2366: goto L2366;
    case 0x2367: goto L2367;
    case 0x2369: goto L2369;
    case 0x236B: goto L236B;
    case 0x236C: goto L236C;
    case 0x236F: goto L236F;
    case 0x2370: goto L2370;
    case 0x2371: goto L2371;
    case 0x2375: goto L2375;
    case 0x2377: goto L2377;
    case 0x2379: goto L2379;
    case 0x237C: goto L237C;
    case 0x237D: goto L237D;
    case 0x2380: goto L2380;
    case 0x2382: goto L2382;
    case 0x2383: goto L2383;
    case 0x2386: goto L2386;
    case 0x2389: goto L2389;
    case 0x238A: goto L238A;
    case 0x238B: goto L238B;
    case 0x238D: goto L238D;
    case 0x238F: goto L238F;
    case 0x2391: goto L2391;
    case 0x2392: goto L2392;
    case 0x2394: goto L2394;
    case 0x2396: goto L2396;
    case 0x2397: goto L2397;
    case 0x239A: goto L239A;
    case 0x239B: goto L239B;
    case 0x239C: goto L239C;
    case 0x23A0: goto L23A0;
    case 0x23A2: goto L23A2;
    case 0x23A4: goto L23A4;
    case 0x23A7: goto L23A7;
    case 0x23A8: goto L23A8;
    case 0x23AB: goto L23AB;
    case 0x23AD: goto L23AD;
    case 0x23AE: goto L23AE;
    case 0x23B1: goto L23B1;
    case 0x23B4: goto L23B4;
    case 0x23B5: goto L23B5;
    case 0x23B6: goto L23B6;
    case 0x23B8: goto L23B8;
    case 0x23BA: goto L23BA;
    case 0x23BC: goto L23BC;
    case 0x23BD: goto L23BD;
    case 0x23BF: goto L23BF;
    case 0x23C1: goto L23C1;
    case 0x23C2: goto L23C2;
    case 0x23C5: goto L23C5;
    case 0x23C6: goto L23C6;
    case 0x23C7: goto L23C7;
    case 0x23CB: goto L23CB;
    case 0x23CD: goto L23CD;
    case 0x23CF: goto L23CF;
    case 0x23D2: goto L23D2;
    case 0x23D3: goto L23D3;
    case 0x23D6: goto L23D6;
    case 0x23D8: goto L23D8;
    case 0x23D9: goto L23D9;
    case 0x23DC: goto L23DC;
    case 0x23DF: goto L23DF;
    case 0x23E0: goto L23E0;
    case 0x23E1: goto L23E1;
    case 0x23E3: goto L23E3;
    case 0x23E5: goto L23E5;
    case 0x23E7: goto L23E7;
    case 0x23E8: goto L23E8;
    case 0x23EA: goto L23EA;
    case 0x23EC: goto L23EC;
    case 0x23ED: goto L23ED;
    case 0x23F0: goto L23F0;
    case 0x23F1: goto L23F1;
    case 0x23F2: goto L23F2;
    case 0x23F6: goto L23F6;
    case 0x23F8: goto L23F8;
    case 0x23FA: goto L23FA;
    case 0x23FD: goto L23FD;
    case 0x23FE: goto L23FE;
    case 0x2401: goto L2401;
    case 0x2403: goto L2403;
    case 0x2404: goto L2404;
    case 0x2407: goto L2407;
    case 0x240A: goto L240A;
    case 0x240B: goto L240B;
    case 0x240C: goto L240C;
    case 0x240E: goto L240E;
    case 0x2410: goto L2410;
    case 0x2412: goto L2412;
    case 0x2413: goto L2413;
    case 0x2415: goto L2415;
    case 0x2417: goto L2417;
    case 0x2418: goto L2418;
    case 0x241B: goto L241B;
    case 0x241C: goto L241C;
    case 0x241D: goto L241D;
    case 0x2421: goto L2421;
    case 0x2423: goto L2423;
    case 0x2425: goto L2425;
    case 0x2428: goto L2428;
    case 0x2429: goto L2429;
    case 0x242C: goto L242C;
    case 0x242E: goto L242E;
    case 0x242F: goto L242F;
    case 0x2432: goto L2432;
    case 0x2435: goto L2435;
    case 0x2436: goto L2436;
    case 0x2437: goto L2437;
    case 0x2439: goto L2439;
    case 0x243B: goto L243B;
    case 0x243D: goto L243D;
    case 0x243E: goto L243E;
    case 0x2440: goto L2440;
    case 0x2442: goto L2442;
    case 0x2443: goto L2443;
    case 0x2446: goto L2446;
    case 0x2447: goto L2447;
    case 0x2448: goto L2448;
    case 0x244C: goto L244C;
    case 0x244E: goto L244E;
    case 0x2450: goto L2450;
    case 0x2453: goto L2453;
    case 0x2454: goto L2454;
    case 0x2457: goto L2457;
    case 0x2459: goto L2459;
    case 0x245A: goto L245A;
    case 0x245D: goto L245D;
    case 0x2460: goto L2460;
    case 0x2461: goto L2461;
    case 0x2462: goto L2462;
    case 0x2464: goto L2464;
    case 0x2466: goto L2466;
    case 0x2468: goto L2468;
    case 0x2469: goto L2469;
    case 0x246B: goto L246B;
    case 0x246D: goto L246D;
    case 0x246E: goto L246E;
    case 0x2471: goto L2471;
    case 0x2472: goto L2472;
    case 0x2473: goto L2473;
    case 0x2477: goto L2477;
    case 0x2479: goto L2479;
    case 0x247B: goto L247B;
    case 0x247E: goto L247E;
    case 0x247F: goto L247F;
    case 0x2482: goto L2482;
    case 0x2484: goto L2484;
    case 0x2485: goto L2485;
    case 0x2488: goto L2488;
    case 0x248B: goto L248B;
    case 0x248C: goto L248C;
    case 0x248D: goto L248D;
    case 0x248F: goto L248F;
    case 0x2491: goto L2491;
    case 0x2493: goto L2493;
    case 0x2494: goto L2494;
    case 0x2496: goto L2496;
    case 0x2498: goto L2498;
    case 0x2499: goto L2499;
    case 0x249C: goto L249C;
    case 0x249D: goto L249D;
    case 0x249E: goto L249E;
    case 0x24A2: goto L24A2;
    case 0x24A4: goto L24A4;
    case 0x24A6: goto L24A6;
    case 0x24A9: goto L24A9;
    case 0x24AA: goto L24AA;
    case 0x24AD: goto L24AD;
    case 0x24AF: goto L24AF;
    case 0x24B0: goto L24B0;
    case 0x24B3: goto L24B3;
    case 0x24B6: goto L24B6;
    case 0x24B7: goto L24B7;
    case 0x24B8: goto L24B8;
    case 0x24BA: goto L24BA;
    case 0x24BC: goto L24BC;
    case 0x24BE: goto L24BE;
    case 0x24BF: goto L24BF;
    case 0x24C1: goto L24C1;
    case 0x24C3: goto L24C3;
    case 0x24C4: goto L24C4;
    case 0x24C7: goto L24C7;
    case 0x24C8: goto L24C8;
    case 0x24C9: goto L24C9;
    case 0x24CD: goto L24CD;
    case 0x24CF: goto L24CF;
    case 0x24D1: goto L24D1;
    case 0x24D4: goto L24D4;
    case 0x24D5: goto L24D5;
    case 0x24D8: goto L24D8;
    case 0x24DA: goto L24DA;
    case 0x24DB: goto L24DB;
    case 0x24DE: goto L24DE;
    case 0x24E1: goto L24E1;
    case 0x24E2: goto L24E2;
    case 0x24E3: goto L24E3;
    case 0x24E5: goto L24E5;
    case 0x24E7: goto L24E7;
    case 0x24E9: goto L24E9;
    case 0x24EA: goto L24EA;
    case 0x24EC: goto L24EC;
    case 0x24EE: goto L24EE;
    case 0x24EF: goto L24EF;
    case 0x24F2: goto L24F2;
    case 0x24F3: goto L24F3;
    case 0x24F4: goto L24F4;
    case 0x24F8: goto L24F8;
    case 0x24FA: goto L24FA;
    case 0x24FC: goto L24FC;
    case 0x24FF: goto L24FF;
    case 0x2500: goto L2500;
    case 0x2503: goto L2503;
    case 0x2505: goto L2505;
    case 0x2506: goto L2506;
    case 0x2509: goto L2509;
    case 0x250C: goto L250C;
    case 0x250D: goto L250D;
    case 0x250E: goto L250E;
    case 0x2510: goto L2510;
    case 0x2512: goto L2512;
    case 0x2514: goto L2514;
    case 0x2515: goto L2515;
    case 0x2517: goto L2517;
    case 0x2519: goto L2519;
    case 0x251A: goto L251A;
    case 0x251D: goto L251D;
    case 0x251E: goto L251E;
    case 0x251F: goto L251F;
    case 0x2523: goto L2523;
    case 0x2525: goto L2525;
    case 0x2527: goto L2527;
    case 0x252A: goto L252A;
    case 0x252B: goto L252B;
    case 0x252E: goto L252E;
    case 0x2530: goto L2530;
    case 0x2531: goto L2531;
    case 0x2534: goto L2534;
    case 0x2537: goto L2537;
    case 0x2538: goto L2538;
    case 0x2539: goto L2539;
    case 0x253B: goto L253B;
    case 0x253D: goto L253D;
    case 0x253F: goto L253F;
    case 0x2540: goto L2540;
    case 0x2542: goto L2542;
    case 0x2544: goto L2544;
    case 0x2545: goto L2545;
    case 0x2548: goto L2548;
    case 0x2549: goto L2549;
    case 0x254A: goto L254A;
    case 0x254E: goto L254E;
    case 0x2550: goto L2550;
    case 0x2552: goto L2552;
    case 0x2555: goto L2555;
    case 0x2556: goto L2556;
    case 0x2559: goto L2559;
    case 0x255B: goto L255B;
    case 0x255C: goto L255C;
    case 0x255F: goto L255F;
    case 0x2562: goto L2562;
    case 0x2563: goto L2563;
    case 0x2564: goto L2564;
    case 0x2566: goto L2566;
    case 0x2568: goto L2568;
    case 0x256A: goto L256A;
    case 0x256B: goto L256B;
    case 0x256D: goto L256D;
    case 0x256F: goto L256F;
    case 0x2570: goto L2570;
    case 0x2573: goto L2573;
    case 0x2574: goto L2574;
    case 0x2575: goto L2575;
    case 0x2579: goto L2579;
    case 0x257B: goto L257B;
    case 0x257D: goto L257D;
    case 0x2580: goto L2580;
    case 0x2581: goto L2581;
    case 0x2584: goto L2584;
    case 0x2586: goto L2586;
    case 0x2587: goto L2587;
    case 0x258A: goto L258A;
    case 0x258D: goto L258D;
    case 0x258E: goto L258E;
    case 0x258F: goto L258F;
    case 0x2591: goto L2591;
    case 0x2593: goto L2593;
    case 0x2595: goto L2595;
    case 0x2596: goto L2596;
    case 0x2598: goto L2598;
    case 0x259A: goto L259A;
    case 0x259B: goto L259B;
    case 0x259E: goto L259E;
    case 0x259F: goto L259F;
    case 0x25A0: goto L25A0;
    case 0x25A4: goto L25A4;
    case 0x25A6: goto L25A6;
    case 0x25A8: goto L25A8;
    case 0x25AB: goto L25AB;
    case 0x25AC: goto L25AC;
    case 0x25AF: goto L25AF;
    case 0x25B1: goto L25B1;
    case 0x25B2: goto L25B2;
    case 0x25B5: goto L25B5;
    case 0x25B8: goto L25B8;
    case 0x25B9: goto L25B9;
    case 0x25BA: goto L25BA;
    case 0x25BC: goto L25BC;
    case 0x25BE: goto L25BE;
    case 0x25C0: goto L25C0;
    case 0x25C1: goto L25C1;
    case 0x25C3: goto L25C3;
    case 0x25C5: goto L25C5;
    case 0x25C6: goto L25C6;
    case 0x25C9: goto L25C9;
    case 0x25CA: goto L25CA;
    case 0x25CB: goto L25CB;
    case 0x25D0: goto L25D0;
    case 0x25D2: goto L25D2;
    case 0x25D7: goto L25D7;
    case 0x25DC: goto L25DC;
    case 0x25DE: goto L25DE;
    case 0x25E1: goto L25E1;
    case 0x25E4: goto L25E4;
    case 0x25E6: goto L25E6;
    case 0x25E9: goto L25E9;
    case 0x25EB: goto L25EB;
    case 0x25EE: goto L25EE;
    case 0x25F1: goto L25F1;
    case 0x25F4: goto L25F4;
    case 0x25F6: goto L25F6;
    case 0x25F9: goto L25F9;
    case 0x25FB: goto L25FB;
    case 0x25FE: goto L25FE;
    case 0x2600: goto L2600;
    case 0x2603: goto L2603;
    case 0x2606: goto L2606;
    case 0x2609: goto L2609;
    case 0x260B: goto L260B;
    case 0x260D: goto L260D;
    case 0x260F: goto L260F;
    case 0x2612: goto L2612;
    case 0x2614: goto L2614;
    case 0x2616: goto L2616;
    case 0x2618: goto L2618;
    case 0x261A: goto L261A;
    case 0x261D: goto L261D;
    case 0x261F: goto L261F;
    case 0x2621: goto L2621;
    case 0x2623: goto L2623;
    case 0x2625: goto L2625;
    case 0x2627: goto L2627;
    case 0x2629: goto L2629;
    case 0x262C: goto L262C;
    case 0x262E: goto L262E;
    case 0x2630: goto L2630;
    case 0x2632: goto L2632;
    case 0x2634: goto L2634;
    case 0x2638: goto L2638;
    case 0x263A: goto L263A;
    case 0x263C: goto L263C;
    case 0x263E: goto L263E;
    case 0x2640: goto L2640;
    case 0x2642: goto L2642;
    case 0x2646: goto L2646;
    case 0x2648: goto L2648;
    case 0x264A: goto L264A;
    case 0x264C: goto L264C;
    case 0x264E: goto L264E;
    case 0x2650: goto L2650;
    case 0x2654: goto L2654;
    case 0x2656: goto L2656;
    case 0x2658: goto L2658;
    case 0x265A: goto L265A;
    case 0x265C: goto L265C;
    case 0x265E: goto L265E;
    case 0x2662: goto L2662;
    case 0x2664: goto L2664;
    case 0x2666: goto L2666;
    case 0x2667: goto L2667;
    case 0x2669: goto L2669;
    case 0x266A: goto L266A;
    case 0x266B: goto L266B;
    case 0x266C: goto L266C;
    case 0x266D: goto L266D;
    case 0x266E: goto L266E;
    case 0x266F: goto L266F;
    case 0x2670: goto L2670;
    case 0x2671: goto L2671;
    case 0x2674: goto L2674;
    case 0x2677: goto L2677;
    case 0x2679: goto L2679;
    case 0x267B: goto L267B;
    case 0x267D: goto L267D;
    case 0x267F: goto L267F;
    case 0x2681: goto L2681;
    case 0x2683: goto L2683;
    case 0x2686: goto L2686;
    case 0x2689: goto L2689;
    case 0x268B: goto L268B;
    case 0x268D: goto L268D;
    case 0x268F: goto L268F;
    case 0x2691: goto L2691;
    case 0x2693: goto L2693;
    case 0x2695: goto L2695;
    case 0x2697: goto L2697;
    case 0x269A: goto L269A;
    case 0x269C: goto L269C;
    case 0x269F: goto L269F;
    case 0x26A1: goto L26A1;
    case 0x26A4: goto L26A4;
    case 0x26A5: goto L26A5;
    case 0x26A6: goto L26A6;
    case 0x26A7: goto L26A7;
    case 0x26A9: goto L26A9;
    case 0x26AC: goto L26AC;
    case 0x26AF: goto L26AF;
    case 0x26B2: goto L26B2;
    case 0x26B4: goto L26B4;
    case 0x26B6: goto L26B6;
    case 0x26B8: goto L26B8;
    case 0x26BA: goto L26BA;
    case 0x26BC: goto L26BC;
    case 0x26BE: goto L26BE;
    case 0x26C0: goto L26C0;
    case 0x26C2: goto L26C2;
    case 0x26C4: goto L26C4;
    case 0x26C6: goto L26C6;
    case 0x26C8: goto L26C8;
    case 0x26CA: goto L26CA;
    case 0x26CC: goto L26CC;
    case 0x26CE: goto L26CE;
    case 0x26D0: goto L26D0;
    case 0x26D2: goto L26D2;
    case 0x26D4: goto L26D4;
    case 0x26D6: goto L26D6;
    case 0x26D8: goto L26D8;
    case 0x26DA: goto L26DA;
    case 0x26DC: goto L26DC;
    case 0x26DE: goto L26DE;
    case 0x26E0: goto L26E0;
    case 0x26E2: goto L26E2;
    case 0x26E4: goto L26E4;
    case 0x26E6: goto L26E6;
    case 0x26E8: goto L26E8;
    case 0x26EA: goto L26EA;
    case 0x26EC: goto L26EC;
    case 0x26EE: goto L26EE;
    case 0x26F0: goto L26F0;
    case 0x26F2: goto L26F2;
    case 0x26F4: goto L26F4;
    case 0x26F6: goto L26F6;
    case 0x26F8: goto L26F8;
    case 0x26FA: goto L26FA;
    case 0x26FB: goto L26FB;
    case 0x26FD: goto L26FD;
    case 0x26FF: goto L26FF;
    case 0x2700: goto L2700;
    case 0x2702: goto L2702;
    case 0x2704: goto L2704;
    case 0x2706: goto L2706;
    case 0x2708: goto L2708;
    case 0x270A: goto L270A;
    case 0x270C: goto L270C;
    case 0x270E: goto L270E;
    case 0x2710: goto L2710;
    case 0x2712: goto L2712;
    case 0x2714: goto L2714;
    case 0x2716: goto L2716;
    case 0x2718: goto L2718;
    case 0x271A: goto L271A;
    case 0x271C: goto L271C;
    case 0x271E: goto L271E;
    case 0x2720: goto L2720;
    case 0x2722: goto L2722;
    case 0x2724: goto L2724;
    case 0x2726: goto L2726;
    case 0x2728: goto L2728;
    case 0x272A: goto L272A;
    case 0x272C: goto L272C;
    case 0x272E: goto L272E;
    case 0x2730: goto L2730;
    case 0x2732: goto L2732;
    case 0x2734: goto L2734;
    case 0x2736: goto L2736;
    case 0x2738: goto L2738;
    case 0x273A: goto L273A;
    case 0x273C: goto L273C;
    case 0x273E: goto L273E;
    case 0x2740: goto L2740;
    case 0x2741: goto L2741;
    case 0x2743: goto L2743;
    case 0x2746: goto L2746;
    case 0x2747: goto L2747;
    case 0x2749: goto L2749;
    case 0x274B: goto L274B;
    case 0x274D: goto L274D;
    case 0x274F: goto L274F;
    case 0x2751: goto L2751;
    case 0x2753: goto L2753;
    case 0x2755: goto L2755;
    case 0x2757: goto L2757;
    case 0x2759: goto L2759;
    case 0x275B: goto L275B;
    case 0x275D: goto L275D;
    case 0x275F: goto L275F;
    case 0x2761: goto L2761;
    case 0x2763: goto L2763;
    case 0x2765: goto L2765;
    case 0x2767: goto L2767;
    case 0x2769: goto L2769;
    case 0x276B: goto L276B;
    case 0x276D: goto L276D;
    case 0x276F: goto L276F;
    case 0x2771: goto L2771;
    case 0x2773: goto L2773;
    case 0x2775: goto L2775;
    case 0x2777: goto L2777;
    case 0x2779: goto L2779;
    case 0x277B: goto L277B;
    case 0x277D: goto L277D;
    case 0x277F: goto L277F;
    case 0x2781: goto L2781;
    case 0x2783: goto L2783;
    case 0x2785: goto L2785;
    case 0x2787: goto L2787;
    case 0x2788: goto L2788;
    case 0x278A: goto L278A;
    case 0x278D: goto L278D;
    case 0x278E: goto L278E;
    case 0x2790: goto L2790;
    case 0x2792: goto L2792;
    case 0x2794: goto L2794;
    case 0x2796: goto L2796;
    case 0x2798: goto L2798;
    case 0x279A: goto L279A;
    case 0x279C: goto L279C;
    case 0x279E: goto L279E;
    case 0x27A0: goto L27A0;
    case 0x27A2: goto L27A2;
    case 0x27A4: goto L27A4;
    case 0x27A6: goto L27A6;
    case 0x27A8: goto L27A8;
    case 0x27AA: goto L27AA;
    case 0x27AC: goto L27AC;
    case 0x27AE: goto L27AE;
    case 0x27B0: goto L27B0;
    case 0x27B2: goto L27B2;
    case 0x27B4: goto L27B4;
    case 0x27B6: goto L27B6;
    case 0x27B8: goto L27B8;
    case 0x27BA: goto L27BA;
    case 0x27BC: goto L27BC;
    case 0x27BE: goto L27BE;
    case 0x27C0: goto L27C0;
    case 0x27C2: goto L27C2;
    case 0x27C4: goto L27C4;
    case 0x27C6: goto L27C6;
    case 0x27C8: goto L27C8;
    case 0x27CA: goto L27CA;
    case 0x27CC: goto L27CC;
    case 0x27CE: goto L27CE;
    case 0x27CF: goto L27CF;
    case 0x27D1: goto L27D1;
    case 0x27D4: goto L27D4;
    case 0x27D5: goto L27D5;
    case 0x27D6: goto L27D6;
    case 0x27D7: goto L27D7;
    case 0x27D8: goto L27D8;
    case 0x27DB: goto L27DB;
    case 0x27DC: goto L27DC;
    case 0x27DE: goto L27DE;
    case 0x27E0: goto L27E0;
    case 0x27E1: goto L27E1;
    case 0x27E2: goto L27E2;
    case 0x27E3: goto L27E3;
    case 0x27E4: goto L27E4;
    case 0x27E5: goto L27E5;
    case 0x27E6: goto L27E6;
    case 0x27E7: goto L27E7;
    case 0x27E8: goto L27E8;
    case 0x27EB: goto L27EB;
    case 0x27EE: goto L27EE;
    case 0x27F0: goto L27F0;
    case 0x27F2: goto L27F2;
    case 0x27F5: goto L27F5;
    case 0x27F7: goto L27F7;
    case 0x27FA: goto L27FA;
    case 0x27FD: goto L27FD;
    case 0x27FF: goto L27FF;
    case 0x2801: goto L2801;
    case 0x2803: goto L2803;
    case 0x2805: goto L2805;
    case 0x2807: goto L2807;
    case 0x2809: goto L2809;
    case 0x280B: goto L280B;
    case 0x280D: goto L280D;
    case 0x2811: goto L2811;
    case 0x2813: goto L2813;
    case 0x2815: goto L2815;
    case 0x2817: goto L2817;
    case 0x2819: goto L2819;
    case 0x281C: goto L281C;
    case 0x2820: goto L2820;
    case 0x2823: goto L2823;
    case 0x2825: goto L2825;
    case 0x2827: goto L2827;
    case 0x2829: goto L2829;
    case 0x282B: goto L282B;
    case 0x282D: goto L282D;
    case 0x2831: goto L2831;
    case 0x2834: goto L2834;
    case 0x2837: goto L2837;
    case 0x283A: goto L283A;
    case 0x283C: goto L283C;
    case 0x283D: goto L283D;
    case 0x2840: goto L2840;
    case 0x2842: goto L2842;
    case 0x2845: goto L2845;
    case 0x2848: goto L2848;
    case 0x284B: goto L284B;
    case 0x284D: goto L284D;
    case 0x2850: goto L2850;
    case 0x2852: goto L2852;
    case 0x2856: goto L2856;
    case 0x285A: goto L285A;
    case 0x285D: goto L285D;
    case 0x2861: goto L2861;
    case 0x2864: goto L2864;
    case 0x2866: goto L2866;
    case 0x286A: goto L286A;
    case 0x286B: goto L286B;
    case 0x286E: goto L286E;
    case 0x2870: goto L2870;
    case 0x2872: goto L2872;
    case 0x2875: goto L2875;
    case 0x2876: goto L2876;
    case 0x287A: goto L287A;
    case 0x287C: goto L287C;
    case 0x2880: goto L2880;
    case 0x2882: goto L2882;
    case 0x2884: goto L2884;
    case 0x2886: goto L2886;
    case 0x2889: goto L2889;
    case 0x288A: goto L288A;
    case 0x288E: goto L288E;
    case 0x288F: goto L288F;
    case 0x2892: goto L2892;
    case 0x2894: goto L2894;
    case 0x2896: goto L2896;
    case 0x2898: goto L2898;
    case 0x2899: goto L2899;
    case 0x289B: goto L289B;
    case 0x289E: goto L289E;
    case 0x28A1: goto L28A1;
    case 0x28A5: goto L28A5;
    case 0x28A7: goto L28A7;
    case 0x28A9: goto L28A9;
    case 0x28AC: goto L28AC;
    case 0x28B0: goto L28B0;
    case 0x28B2: goto L28B2;
    case 0x28B5: goto L28B5;
    case 0x28B7: goto L28B7;
    case 0x28B9: goto L28B9;
    case 0x28BE: goto L28BE;
    case 0x28C0: goto L28C0;
    case 0x28C3: goto L28C3;
    case 0x28C7: goto L28C7;
    case 0x28CB: goto L28CB;
    case 0x28CE: goto L28CE;
    case 0x28D2: goto L28D2;
    case 0x28D4: goto L28D4;
    case 0x28D6: goto L28D6;
    case 0x28DA: goto L28DA;
    case 0x28DC: goto L28DC;
    case 0x28DE: goto L28DE;
    case 0x28E2: goto L28E2;
    case 0x28E5: goto L28E5;
    case 0x28E7: goto L28E7;
    case 0x28E9: goto L28E9;
    case 0x28ED: goto L28ED;
    case 0x28F0: goto L28F0;
    case 0x28F2: goto L28F2;
    case 0x28F4: goto L28F4;
    case 0x28F6: goto L28F6;
    case 0x28FA: goto L28FA;
    case 0x28FC: goto L28FC;
    case 0x28FE: goto L28FE;
    case 0x2900: goto L2900;
    case 0x2903: goto L2903;
    case 0x2905: goto L2905;
    case 0x2907: goto L2907;
    case 0x290A: goto L290A;
    case 0x290C: goto L290C;
    case 0x2910: goto L2910;
    case 0x2912: goto L2912;
    case 0x2914: goto L2914;
    case 0x2917: goto L2917;
    case 0x2919: goto L2919;
    case 0x291B: goto L291B;
    case 0x291C: goto L291C;
    case 0x291D: goto L291D;
    case 0x2920: goto L2920;
    case 0x2921: goto L2921;
    case 0x2922: goto L2922;
    case 0x2925: goto L2925;
    case 0x2926: goto L2926;
    case 0x2927: goto L2927;
    case 0x292A: goto L292A;
    case 0x292D: goto L292D;
    case 0x292E: goto L292E;
    case 0x292F: goto L292F;
    case 0x2934: goto L2934;
    case 0x2936: goto L2936;
    case 0x2939: goto L2939;
    case 0x293D: goto L293D;
    case 0x293F: goto L293F;
    case 0x2943: goto L2943;
    case 0x2945: goto L2945;
    case 0x2949: goto L2949;
    case 0x294B: goto L294B;
    case 0x294F: goto L294F;
    case 0x2952: goto L2952;
    case 0x2954: goto L2954;
    case 0x2958: goto L2958;
    case 0x295A: goto L295A;
    case 0x295B: goto L295B;
    case 0x295C: goto L295C;
    case 0x295D: goto L295D;
    case 0x2961: goto L2961;
    case 0x2963: goto L2963;
    case 0x2966: goto L2966;
    case 0x296A: goto L296A;
    case 0x296C: goto L296C;
    case 0x296F: goto L296F;
    case 0x2973: goto L2973;
    case 0x2975: goto L2975;
    case 0x297A: goto L297A;
    case 0x2980: goto L2980;
    case 0x2983: goto L2983;
    case 0x2987: goto L2987;
    case 0x2989: goto L2989;
    case 0x298B: goto L298B;
    case 0x298E: goto L298E;
    case 0x2990: goto L2990;
    case 0x2993: goto L2993;
    case 0x2995: goto L2995;
    case 0x2997: goto L2997;
    case 0x299C: goto L299C;
    case 0x299F: goto L299F;
    case 0x29A3: goto L29A3;
    case 0x29A5: goto L29A5;
    case 0x29A9: goto L29A9;
    case 0x29AB: goto L29AB;
    case 0x29AC: goto L29AC;
    case 0x29AE: goto L29AE;
    case 0x29B0: goto L29B0;
    case 0x29B4: goto L29B4;
    case 0x29B6: goto L29B6;
    case 0x29BA: goto L29BA;
    case 0x29BC: goto L29BC;
    case 0x29BE: goto L29BE;
    case 0x29C1: goto L29C1;
    case 0x29C3: goto L29C3;
    case 0x29C5: goto L29C5;
    case 0x29C6: goto L29C6;
    case 0x29C9: goto L29C9;
    case 0x29CB: goto L29CB;
    case 0x29CF: goto L29CF;
    case 0x29D3: goto L29D3;
    case 0x29D8: goto L29D8;
    case 0x29DB: goto L29DB;
    case 0x29E1: goto L29E1;
    case 0x29E4: goto L29E4;
    case 0x29E8: goto L29E8;
    case 0x29EA: goto L29EA;
    case 0x29EC: goto L29EC;
    case 0x29EF: goto L29EF;
    case 0x29F1: goto L29F1;
    case 0x29F4: goto L29F4;
    case 0x29F7: goto L29F7;
    case 0x29FB: goto L29FB;
    case 0x29FD: goto L29FD;
    case 0x2A01: goto L2A01;
    case 0x2A03: goto L2A03;
    case 0x2A06: goto L2A06;
    case 0x2A08: goto L2A08;
    case 0x2A0C: goto L2A0C;
    case 0x2A0E: goto L2A0E;
    case 0x2A11: goto L2A11;
    case 0x2A13: goto L2A13;
    case 0x2A17: goto L2A17;
    case 0x2A1B: goto L2A1B;
    case 0x2A1E: goto L2A1E;
    case 0x2A21: goto L2A21;
    case 0x2A25: goto L2A25;
    case 0x2A27: goto L2A27;
    case 0x2A29: goto L2A29;
    case 0x2A2B: goto L2A2B;
    case 0x2A2D: goto L2A2D;
    case 0x2A30: goto L2A30;
    case 0x2A34: goto L2A34;
    case 0x2A38: goto L2A38;
    case 0x2A3B: goto L2A3B;
    case 0x2A3E: goto L2A3E;
    case 0x2A40: goto L2A40;
    case 0x2A42: goto L2A42;
    case 0x2A44: goto L2A44;
    case 0x2A47: goto L2A47;
    case 0x2A49: goto L2A49;
    case 0x2A4B: goto L2A4B;
    case 0x2A4D: goto L2A4D;
    case 0x2A50: goto L2A50;
    case 0x2A52: goto L2A52;
    case 0x2A55: goto L2A55;
    case 0x2A56: goto L2A56;
    case 0x2A59: goto L2A59;
    case 0x2A5C: goto L2A5C;
    case 0x2A5F: goto L2A5F;
    case 0x2A61: goto L2A61;
    case 0x2A63: goto L2A63;
    case 0x2A67: goto L2A67;
    case 0x2A69: goto L2A69;
    case 0x2A6B: goto L2A6B;
    case 0x2A6F: goto L2A6F;
    case 0x2A72: goto L2A72;
    case 0x2A75: goto L2A75;
    case 0x2A79: goto L2A79;
    case 0x2A7B: goto L2A7B;
    case 0x2A7D: goto L2A7D;
    case 0x2A7F: goto L2A7F;
    case 0x2A81: goto L2A81;
    case 0x2A83: goto L2A83;
    case 0x2A88: goto L2A88;
    case 0x2A8A: goto L2A8A;
    case 0x2A8D: goto L2A8D;
    case 0x2A8F: goto L2A8F;
    case 0x2A91: goto L2A91;
    case 0x2A95: goto L2A95;
    case 0x2A97: goto L2A97;
    case 0x2A9B: goto L2A9B;
    case 0x2A9F: goto L2A9F;
    case 0x2AA2: goto L2AA2;
    case 0x2AA5: goto L2AA5;
    case 0x2AA9: goto L2AA9;
    case 0x2AAB: goto L2AAB;
    case 0x2AAD: goto L2AAD;
    case 0x2AAF: goto L2AAF;
    case 0x2AB1: goto L2AB1;
    case 0x2AB6: goto L2AB6;
    case 0x2AB7: goto L2AB7;
    case 0x2AB8: goto L2AB8;
    case 0x2ABC: goto L2ABC;
    case 0x2ABF: goto L2ABF;
    case 0x2AC2: goto L2AC2;
    case 0x2AC6: goto L2AC6;
    case 0x2ACA: goto L2ACA;
    case 0x2ACC: goto L2ACC;
    case 0x2ACF: goto L2ACF;
    case 0x2AD3: goto L2AD3;
    case 0x2AD7: goto L2AD7;
    case 0x2ADA: goto L2ADA;
    case 0x2ADD: goto L2ADD;
    case 0x2AE3: goto L2AE3;
    case 0x2AE7: goto L2AE7;
    case 0x2AEA: goto L2AEA;
    case 0x2AED: goto L2AED;
    case 0x2AEE: goto L2AEE;
    case 0x2AEF: goto L2AEF;
    case 0x2AF0: goto L2AF0;
    case 0x2AF1: goto L2AF1;
    case 0x2AF4: goto L2AF4;
    case 0x2AF8: goto L2AF8;
    case 0x2AFB: goto L2AFB;
    case 0x2AFF: goto L2AFF;
    case 0x2B02: goto L2B02;
    case 0x2B03: goto L2B03;
    case 0x2B07: goto L2B07;
    case 0x2B09: goto L2B09;
    case 0x2B0C: goto L2B0C;
    case 0x2B0F: goto L2B0F;
    case 0x2B12: goto L2B12;
    case 0x2B14: goto L2B14;
    case 0x2B18: goto L2B18;
    case 0x2B1B: goto L2B1B;
    case 0x2B1D: goto L2B1D;
    case 0x2B20: goto L2B20;
    case 0x2B22: goto L2B22;
    case 0x2B24: goto L2B24;
    case 0x2B26: goto L2B26;
    case 0x2B28: goto L2B28;
    case 0x2B2A: goto L2B2A;
    case 0x2B2C: goto L2B2C;
    case 0x2B2E: goto L2B2E;
    case 0x2B31: goto L2B31;
    case 0x2B33: goto L2B33;
    case 0x2B37: goto L2B37;
    case 0x2B3A: goto L2B3A;
    case 0x2B3E: goto L2B3E;
    case 0x2B42: goto L2B42;
    case 0x2B44: goto L2B44;
    case 0x2B47: goto L2B47;
    case 0x2B4C: goto L2B4C;
    case 0x2B4E: goto L2B4E;
    case 0x2B50: goto L2B50;
    case 0x2B52: goto L2B52;
    case 0x2B57: goto L2B57;
    case 0x2B5C: goto L2B5C;
    case 0x2B5E: goto L2B5E;
    case 0x2B5F: goto L2B5F;
    case 0x2B61: goto L2B61;
    case 0x2B63: goto L2B63;
    case 0x2B67: goto L2B67;
    case 0x2B68: goto L2B68;
    case 0x2B6A: goto L2B6A;
    case 0x2B6D: goto L2B6D;
    case 0x2B6F: goto L2B6F;
    case 0x2B71: goto L2B71;
    case 0x2B73: goto L2B73;
    case 0x2B74: goto L2B74;
    case 0x2B76: goto L2B76;
    case 0x2B78: goto L2B78;
    case 0x2B79: goto L2B79;
    case 0x2B7B: goto L2B7B;
    case 0x2B7F: goto L2B7F;
    case 0x2B80: goto L2B80;
    case 0x2B85: goto L2B85;
    case 0x2B87: goto L2B87;
    case 0x2B89: goto L2B89;
    case 0x2B8B: goto L2B8B;
    case 0x2B8D: goto L2B8D;
    case 0x2B8F: goto L2B8F;
    case 0x2B91: goto L2B91;
    case 0x2B94: goto L2B94;
    case 0x2B96: goto L2B96;
    case 0x2B98: goto L2B98;
    case 0x2B99: goto L2B99;
    case 0x2B9B: goto L2B9B;
    case 0x2B9D: goto L2B9D;
    case 0x2B9F: goto L2B9F;
    case 0x2BA1: goto L2BA1;
    case 0x2BA3: goto L2BA3;
    case 0x2BA5: goto L2BA5;
    case 0x2BA6: goto L2BA6;
    case 0x2BAA: goto L2BAA;
    case 0x2BAC: goto L2BAC;
    case 0x2BAE: goto L2BAE;
    case 0x2BB3: goto L2BB3;
    case 0x2BB5: goto L2BB5;
    case 0x2BBA: goto L2BBA;
    case 0x2BBF: goto L2BBF;
    case 0x2BC4: goto L2BC4;
    case 0x2BC7: goto L2BC7;
    case 0x2BC9: goto L2BC9;
    case 0x2BCD: goto L2BCD;
    case 0x2BCF: goto L2BCF;
    case 0x2BD1: goto L2BD1;
    case 0x2BD5: goto L2BD5;
    case 0x2BD7: goto L2BD7;
    case 0x2BD9: goto L2BD9;
    case 0x2BDB: goto L2BDB;
    case 0x2BDD: goto L2BDD;
    case 0x2BDF: goto L2BDF;
    case 0x2BE0: goto L2BE0;
    case 0x2BE1: goto L2BE1;
    case 0x2BE3: goto L2BE3;
    case 0x2BE6: goto L2BE6;
    case 0x2CE8: goto L2CE8;
    case 0x2CE9: goto L2CE9;
    case 0x2CEA: goto L2CEA;
    case 0x2CEB: goto L2CEB;
    case 0x2CEC: goto L2CEC;
    case 0x2CED: goto L2CED;
    case 0x2CEE: goto L2CEE;
    case 0x2CEF: goto L2CEF;
    case 0x2CF0: goto L2CF0;
    case 0x2CF1: goto L2CF1;
    case 0x2CF2: goto L2CF2;
    case 0x2CF5: goto L2CF5;
    case 0x2CF9: goto L2CF9;
    case 0x2CFB: goto L2CFB;
    case 0x2CFE: goto L2CFE;
    case 0x2D01: goto L2D01;
    case 0x2D03: goto L2D03;
    case 0x2D04: goto L2D04;
    case 0x2D05: goto L2D05;
    case 0x2D06: goto L2D06;
    case 0x2D07: goto L2D07;
    case 0x2D08: goto L2D08;
    case 0x2D15: goto L2D15;
    case 0x2D16: goto L2D16;
    case 0x2D17: goto L2D17;
    case 0x2D18: goto L2D18;
    case 0x2D19: goto L2D19;
    case 0x2D1A: goto L2D1A;
    case 0x2D1D: goto L2D1D;
    case 0x2D1F: goto L2D1F;
    case 0x2D21: goto L2D21;
    case 0x2D23: goto L2D23;
    case 0x2D26: goto L2D26;
    case 0x2D2A: goto L2D2A;
    case 0x2D2C: goto L2D2C;
    case 0x2D2F: goto L2D2F;
    case 0x2D31: goto L2D31;
    case 0x2D32: goto L2D32;
    case 0x2D33: goto L2D33;
    case 0x2D34: goto L2D34;
    case 0x2D35: goto L2D35;
    case 0x2D36: goto L2D36;
    case 0x2D43: goto L2D43;
    case 0x2D44: goto L2D44;
    case 0x2D45: goto L2D45;
    case 0x2D46: goto L2D46;
    case 0x2D47: goto L2D47;
    case 0x2D48: goto L2D48;
    case 0x2D4B: goto L2D4B;
    case 0x2D4D: goto L2D4D;
    case 0x2D50: goto L2D50;
    case 0x2D54: goto L2D54;
    case 0x2D56: goto L2D56;
    case 0x2D59: goto L2D59;
    case 0x2D5B: goto L2D5B;
    case 0x2D5C: goto L2D5C;
    case 0x2D5D: goto L2D5D;
    case 0x2D5E: goto L2D5E;
    case 0x2D5F: goto L2D5F;
    case 0x2D60: goto L2D60;
    case 0x2D6D: goto L2D6D;
    case 0x2D6E: goto L2D6E;
    case 0x2D6F: goto L2D6F;
    case 0x2D70: goto L2D70;
    case 0x2D71: goto L2D71;
    case 0x2D72: goto L2D72;
    case 0x2D75: goto L2D75;
    case 0x2D77: goto L2D77;
    case 0x2D78: goto L2D78;
    case 0x2D7C: goto L2D7C;
    case 0x2D7E: goto L2D7E;
    case 0x2D80: goto L2D80;
    case 0x2D81: goto L2D81;
    case 0x2D85: goto L2D85;
    case 0x2D88: goto L2D88;
    case 0x2D8B: goto L2D8B;
    case 0x2D8F: goto L2D8F;
    case 0x2D91: goto L2D91;
    case 0x2D94: goto L2D94;
    case 0x2D96: goto L2D96;
    case 0x2D97: goto L2D97;
    case 0x2D98: goto L2D98;
    case 0x2D99: goto L2D99;
    case 0x2D9A: goto L2D9A;
    case 0x2D9B: goto L2D9B;
    case 0x2DA8: goto L2DA8;
    case 0x2DA9: goto L2DA9;
    case 0x2DAA: goto L2DAA;
    case 0x2DAB: goto L2DAB;
    case 0x2DAC: goto L2DAC;
    case 0x2DAD: goto L2DAD;
    case 0x2DB0: goto L2DB0;
    case 0x2DB2: goto L2DB2;
    case 0x2DB5: goto L2DB5;
    case 0x2DB9: goto L2DB9;
    case 0x2DBB: goto L2DBB;
    case 0x2DBE: goto L2DBE;
    case 0x2DC0: goto L2DC0;
    case 0x2DC1: goto L2DC1;
    case 0x2DC2: goto L2DC2;
    case 0x2DC3: goto L2DC3;
    case 0x2DC4: goto L2DC4;
    case 0x2DC5: goto L2DC5;
    case 0x2DD2: goto L2DD2;
    case 0x2DD3: goto L2DD3;
    case 0x2DD6: goto L2DD6;
    case 0x2DD8: goto L2DD8;
    case 0x2DDB: goto L2DDB;
    case 0x2DDD: goto L2DDD;
    case 0x2DDF: goto L2DDF;
    case 0x2DE2: goto L2DE2;
    case 0x2DE5: goto L2DE5;
    case 0x2DE8: goto L2DE8;
    case 0x2DEB: goto L2DEB;
    case 0x2DEC: goto L2DEC;
    case 0x2DED: goto L2DED;
    case 0x2DEE: goto L2DEE;
    case 0x2DEF: goto L2DEF;
    case 0x2DF0: goto L2DF0;
    case 0x2DF1: goto L2DF1;
    case 0x2DF2: goto L2DF2;
    case 0x2DF5: goto L2DF5;
    case 0x2DF7: goto L2DF7;
    case 0x2DFA: goto L2DFA;
    case 0x2E00: goto L2E00;
    case 0x2E01: goto L2E01;
    case 0x2E04: goto L2E04;
    case 0x2E06: goto L2E06;
    case 0x2E08: goto L2E08;
    case 0x2E0A: goto L2E0A;
    case 0x2E0B: goto L2E0B;
    case 0x2E0C: goto L2E0C;
    case 0x2E0D: goto L2E0D;
    case 0x2E0E: goto L2E0E;
    case 0x2E0F: goto L2E0F;
    case 0x2E10: goto L2E10;
    case 0x2E11: goto L2E11;
    case 0x2E15: goto L2E15;
    case 0x2E17: goto L2E17;
    case 0x2E19: goto L2E19;
    case 0x2E1C: goto L2E1C;
    case 0x2E1E: goto L2E1E;
    case 0x2E22: goto L2E22;
    case 0x2E24: goto L2E24;
    case 0x2E26: goto L2E26;
    case 0x2E2A: goto L2E2A;
    case 0x2E2C: goto L2E2C;
    case 0x2E30: goto L2E30;
    case 0x2E32: goto L2E32;
    case 0x2E34: goto L2E34;
    case 0x2E3A: goto L2E3A;
    case 0x2E3D: goto L2E3D;
    case 0x2E41: goto L2E41;
    case 0x2E44: goto L2E44;
    case 0x2E48: goto L2E48;
    case 0x2E4B: goto L2E4B;
    case 0x2E4F: goto L2E4F;
    case 0x2E52: goto L2E52;
    case 0x2E56: goto L2E56;
    case 0x2E59: goto L2E59;
    case 0x2E5D: goto L2E5D;
    case 0x2E60: goto L2E60;
    case 0x2E62: goto L2E62;
    case 0x2E65: goto L2E65;
    case 0x2E69: goto L2E69;
    case 0x2E6B: goto L2E6B;
    case 0x2E6D: goto L2E6D;
    case 0x2E6E: goto L2E6E;
    case 0x2E6F: goto L2E6F;
    case 0x2E70: goto L2E70;
    case 0x2E71: goto L2E71;
    case 0x2E72: goto L2E72;
    case 0x2E74: goto L2E74;
    case 0x2E77: goto L2E77;
    case 0x2E7A: goto L2E7A;
    case 0x2E7B: goto L2E7B;
    case 0x2E7C: goto L2E7C;
    case 0x2E7D: goto L2E7D;
    case 0x2E7E: goto L2E7E;
    case 0x2E7F: goto L2E7F;
    case 0x2E80: goto L2E80;
    case 0x2E81: goto L2E81;
    case 0x2E82: goto L2E82;
    case 0x2E83: goto L2E83;
    case 0x2E84: goto L2E84;
    case 0x2E85: goto L2E85;
    case 0x2E86: goto L2E86;
    case 0x2E87: goto L2E87;
    case 0x2E88: goto L2E88;
    case 0x2E89: goto L2E89;
    case 0x2E8B: goto L2E8B;
    case 0x2E8C: goto L2E8C;
    case 0x2E8D: goto L2E8D;
    case 0x2E8E: goto L2E8E;
    case 0x2E8F: goto L2E8F;
    case 0x2E90: goto L2E90;
    case 0x2E93: goto L2E93;
    case 0x2E97: goto L2E97;
    case 0x2E99: goto L2E99;
    case 0x2E9B: goto L2E9B;
    case 0x2E9E: goto L2E9E;
    case 0x2E9F: goto L2E9F;
    case 0x2EA2: goto L2EA2;
    case 0x2EA4: goto L2EA4;
    case 0x2EA6: goto L2EA6;
    case 0x2EA9: goto L2EA9;
    case 0x2EAA: goto L2EAA;
    case 0x2EAB: goto L2EAB;
    case 0x2EAF: goto L2EAF;
    case 0x2EB3: goto L2EB3;
    case 0x2EB5: goto L2EB5;
    case 0x2EB8: goto L2EB8;
    case 0x2EBA: goto L2EBA;
    case 0x2EBD: goto L2EBD;
    case 0x2EC1: goto L2EC1;
    case 0x2EC4: goto L2EC4;
    case 0x2EC8: goto L2EC8;
    case 0x2ECA: goto L2ECA;
    case 0x2ECD: goto L2ECD;
    case 0x2ECF: goto L2ECF;
    case 0x2ED1: goto L2ED1;
    case 0x2ED4: goto L2ED4;
    case 0x2ED6: goto L2ED6;
    case 0x2ED8: goto L2ED8;
    case 0x2EDB: goto L2EDB;
    case 0x2EDD: goto L2EDD;
    case 0x2EDF: goto L2EDF;
    case 0x2EE1: goto L2EE1;
    case 0x2EE4: goto L2EE4;
    case 0x2EE6: goto L2EE6;
    case 0x2EE9: goto L2EE9;
    case 0x2EEC: goto L2EEC;
    case 0x2EEE: goto L2EEE;
    case 0x2EF0: goto L2EF0;
    case 0x2EF2: goto L2EF2;
    case 0x2EF5: goto L2EF5;
    case 0x2EF8: goto L2EF8;
    case 0x2EF9: goto L2EF9;
    case 0x2EFB: goto L2EFB;
    case 0x2EFD: goto L2EFD;
    case 0x2EFF: goto L2EFF;
    case 0x2F01: goto L2F01;
    case 0x2F03: goto L2F03;
    case 0x2F05: goto L2F05;
    case 0x2F07: goto L2F07;
    case 0x2F08: goto L2F08;
    case 0x2F0A: goto L2F0A;
    case 0x2F0B: goto L2F0B;
    case 0x2F0C: goto L2F0C;
    case 0x2F0E: goto L2F0E;
    case 0x2F10: goto L2F10;
    case 0x2F13: goto L2F13;
    case 0x2F15: goto L2F15;
    case 0x2F17: goto L2F17;
    case 0x2F1A: goto L2F1A;
    case 0x2F1C: goto L2F1C;
    case 0x2F1F: goto L2F1F;
    case 0x2F20: goto L2F20;
    case 0x2F22: goto L2F22;
    case 0x2F24: goto L2F24;
    case 0x2F27: goto L2F27;
    case 0x2F29: goto L2F29;
    case 0x2F2B: goto L2F2B;
    case 0x2F2E: goto L2F2E;
    case 0x2F30: goto L2F30;
    case 0x2F33: goto L2F33;
    case 0x2F34: goto L2F34;
    case 0x2F35: goto L2F35;
    case 0x2F37: goto L2F37;
    case 0x2F3A: goto L2F3A;
    case 0x2F3C: goto L2F3C;
    case 0x2F3E: goto L2F3E;
    case 0x2F41: goto L2F41;
    case 0x2F43: goto L2F43;
    case 0x2F46: goto L2F46;
    case 0x2F47: goto L2F47;
    case 0x2F49: goto L2F49;
    case 0x2F4B: goto L2F4B;
    case 0x2F4E: goto L2F4E;
    case 0x2F50: goto L2F50;
    case 0x2F52: goto L2F52;
    case 0x2F55: goto L2F55;
    case 0x2F57: goto L2F57;
    case 0x2F5A: goto L2F5A;
    case 0x2F5B: goto L2F5B;
    case 0x2F5C: goto L2F5C;
    case 0x2F5E: goto L2F5E;
    case 0x2F61: goto L2F61;
    case 0x2F63: goto L2F63;
    case 0x2F65: goto L2F65;
    case 0x2F68: goto L2F68;
    case 0x2F6A: goto L2F6A;
    case 0x2F6D: goto L2F6D;
    case 0x2F6E: goto L2F6E;
    case 0x2F70: goto L2F70;
    case 0x2F72: goto L2F72;
    case 0x2F75: goto L2F75;
    case 0x2F77: goto L2F77;
    case 0x2F79: goto L2F79;
    case 0x2F7C: goto L2F7C;
    case 0x2F7E: goto L2F7E;
    case 0x2F81: goto L2F81;
    case 0x2F82: goto L2F82;
    case 0x2F83: goto L2F83;
    case 0x2F85: goto L2F85;
    case 0x2F88: goto L2F88;
    case 0x2F8A: goto L2F8A;
    case 0x2F8C: goto L2F8C;
    case 0x2F8F: goto L2F8F;
    case 0x2F91: goto L2F91;
    case 0x2F94: goto L2F94;
    case 0x2F95: goto L2F95;
    case 0x2F97: goto L2F97;
    case 0x2F99: goto L2F99;
    case 0x2F9C: goto L2F9C;
    case 0x2F9E: goto L2F9E;
    case 0x2FA0: goto L2FA0;
    case 0x2FA3: goto L2FA3;
    case 0x2FA5: goto L2FA5;
    case 0x2FA8: goto L2FA8;
    case 0x2FAB: goto L2FAB;
    case 0x2FAC: goto L2FAC;
    case 0x2FAD: goto L2FAD;
    case 0x2FAF: goto L2FAF;
    case 0x2FB3: goto L2FB3;
    case 0x2FB6: goto L2FB6;
    case 0x2FB8: goto L2FB8;
    case 0x2FBC: goto L2FBC;
    case 0x2FBE: goto L2FBE;
    case 0x2FC2: goto L2FC2;
    case 0x2FC6: goto L2FC6;
    case 0x2FC8: goto L2FC8;
    case 0x2FCC: goto L2FCC;
    case 0x2FCE: goto L2FCE;
    case 0x2FD0: goto L2FD0;
    case 0x2FD2: goto L2FD2;
    case 0x2FD3: goto L2FD3;
    case 0x2FD5: goto L2FD5;
    case 0x2FD6: goto L2FD6;
    case 0x2FD8: goto L2FD8;
    case 0x2FD9: goto L2FD9;
    case 0x2FDB: goto L2FDB;
    case 0x2FDC: goto L2FDC;
    case 0x2FDF: goto L2FDF;
    case 0x2FE0: goto L2FE0;
    case 0x2FE1: goto L2FE1;
    case 0x2FE2: goto L2FE2;
    case 0x2FE4: goto L2FE4;
    case 0x2FE6: goto L2FE6;
    case 0x2FE9: goto L2FE9;
    case 0x2FEA: goto L2FEA;
    case 0x2FEB: goto L2FEB;
    case 0x2FED: goto L2FED;
    case 0x2FEF: goto L2FEF;
    case 0x2FF2: goto L2FF2;
    case 0x2FF4: goto L2FF4;
    case 0x2FF6: goto L2FF6;
    case 0x2FF9: goto L2FF9;
    case 0x2FFE: goto L2FFE;
    case 0x2FFF: goto L2FFF;
    case 0x3000: goto L3000;
    case 0x3003: goto L3003;
    case 0x3004: goto L3004;
    case 0x3006: goto L3006;
    case 0x3007: goto L3007;
    case 0x3009: goto L3009;
    case 0x300B: goto L300B;
    case 0x300D: goto L300D;
    case 0x300F: goto L300F;
    case 0x3010: goto L3010;
    case 0x3011: goto L3011;
    case 0x3013: goto L3013;
    case 0x3015: goto L3015;
    case 0x3017: goto L3017;
    case 0x3018: goto L3018;
    case 0x301A: goto L301A;
    case 0x301C: goto L301C;
    case 0x301E: goto L301E;
    case 0x3020: goto L3020;
    case 0x3021: goto L3021;
    case 0x3022: goto L3022;
    case 0x3024: goto L3024;
    case 0x3026: goto L3026;
    case 0x3028: goto L3028;
    case 0x302A: goto L302A;
    case 0x302B: goto L302B;
    case 0x302D: goto L302D;
    case 0x302F: goto L302F;
    case 0x3031: goto L3031;
    case 0x3033: goto L3033;
    case 0x3034: goto L3034;
    case 0x3035: goto L3035;
    case 0x3037: goto L3037;
    case 0x3039: goto L3039;
    case 0x303B: goto L303B;
    case 0x303D: goto L303D;
    case 0x303E: goto L303E;
    case 0x3040: goto L3040;
    case 0x3042: goto L3042;
    case 0x3044: goto L3044;
    case 0x3046: goto L3046;
    case 0x3047: goto L3047;
    case 0x3048: goto L3048;
    case 0x304A: goto L304A;
    case 0x304B: goto L304B;
    case 0x304D: goto L304D;
    case 0x304E: goto L304E;
    case 0x3050: goto L3050;
    case 0x3051: goto L3051;
    case 0x3053: goto L3053;
    case 0x3055: goto L3055;
    case 0x3057: goto L3057;
    case 0x3059: goto L3059;
    case 0x305A: goto L305A;
    case 0x305B: goto L305B;
    case 0x305C: goto L305C;
    case 0x305E: goto L305E;
    case 0x3063: goto L3063;
    case 0x3064: goto L3064;
    case 0x3065: goto L3065;
    case 0x3068: goto L3068;
    case 0x306B: goto L306B;
    case 0x306C: goto L306C;
    case 0x306D: goto L306D;
    case 0x3071: goto L3071;
    case 0x3073: goto L3073;
    case 0x3076: goto L3076;
    case 0x3078: goto L3078;
    case 0x307B: goto L307B;
    case 0x307F: goto L307F;
    case 0x3082: goto L3082;
    case 0x3086: goto L3086;
    case 0x3088: goto L3088;
    case 0x308B: goto L308B;
    case 0x308D: goto L308D;
    case 0x3090: goto L3090;
    case 0x3092: goto L3092;
    case 0x3094: goto L3094;
    case 0x3096: goto L3096;
    case 0x3099: goto L3099;
    case 0x309C: goto L309C;
    case 0x309E: goto L309E;
    case 0x30A0: goto L30A0;
    case 0x30A2: goto L30A2;
    case 0x30A4: goto L30A4;
    case 0x30A7: goto L30A7;
    case 0x30A8: goto L30A8;
    case 0x30AA: goto L30AA;
    case 0x30AC: goto L30AC;
    case 0x30AE: goto L30AE;
    case 0x30B0: goto L30B0;
    case 0x30B2: goto L30B2;
    case 0x30B4: goto L30B4;
    case 0x30B6: goto L30B6;
    case 0x30B7: goto L30B7;
    case 0x30BA: goto L30BA;
    case 0x30BB: goto L30BB;
    case 0x30BC: goto L30BC;
    case 0x30BE: goto L30BE;
    case 0x30C1: goto L30C1;
    case 0x30C2: goto L30C2;
    case 0x30C3: goto L30C3;
    case 0x30C5: goto L30C5;
    case 0x30C8: goto L30C8;
    case 0x30C9: goto L30C9;
    case 0x30CA: goto L30CA;
    case 0x30CC: goto L30CC;
    case 0x30CF: goto L30CF;
    case 0x30D0: goto L30D0;
    case 0x30D1: goto L30D1;
    case 0x30D3: goto L30D3;
    case 0x30D6: goto L30D6;
    case 0x30D7: goto L30D7;
    case 0x30D8: goto L30D8;
    case 0x30DA: goto L30DA;
    case 0x30DB: goto L30DB;
    case 0x30DE: goto L30DE;
    case 0x30DF: goto L30DF;
    case 0x30E0: goto L30E0;
    case 0x30E2: goto L30E2;
    case 0x30E3: goto L30E3;
    case 0x30E6: goto L30E6;
    case 0x30E7: goto L30E7;
    case 0x30E8: goto L30E8;
    case 0x30EA: goto L30EA;
    case 0x30EB: goto L30EB;
    case 0x30EE: goto L30EE;
    case 0x30EF: goto L30EF;
    case 0x30F0: goto L30F0;
    case 0x30F2: goto L30F2;
    case 0x30F3: goto L30F3;
    case 0x30F7: goto L30F7;
    case 0x30FA: goto L30FA;
    case 0x30FC: goto L30FC;
    case 0x30FF: goto L30FF;
    case 0x3101: goto L3101;
    case 0x3104: goto L3104;
    case 0x3107: goto L3107;
    case 0x3109: goto L3109;
    case 0x310C: goto L310C;
    case 0x310E: goto L310E;
    case 0x3110: goto L3110;
    case 0x3112: goto L3112;
    case 0x3115: goto L3115;
    case 0x3118: goto L3118;
    case 0x3119: goto L3119;
    case 0x311B: goto L311B;
    case 0x311C: goto L311C;
    case 0x311E: goto L311E;
    case 0x3120: goto L3120;
    case 0x3122: goto L3122;
    case 0x3124: goto L3124;
    case 0x3126: goto L3126;
    case 0x3128: goto L3128;
    case 0x312A: goto L312A;
    case 0x312D: goto L312D;
    case 0x3132: goto L3132;
    case 0x3133: goto L3133;
    case 0x3134: goto L3134;
    case 0x3137: goto L3137;
    case 0x3138: goto L3138;
    case 0x3139: goto L3139;
    case 0x313A: goto L313A;
    case 0x313B: goto L313B;
    case 0x313C: goto L313C;
    case 0x313F: goto L313F;
    case 0x3141: goto L3141;
    case 0x3144: goto L3144;
    case 0x3147: goto L3147;
    case 0x314A: goto L314A;
    case 0x314D: goto L314D;
    case 0x314F: goto L314F;
    case 0x3151: goto L3151;
    case 0x3153: goto L3153;
    case 0x3155: goto L3155;
    case 0x3157: goto L3157;
    case 0x3159: goto L3159;
    case 0x315B: goto L315B;
    case 0x315D: goto L315D;
    case 0x315F: goto L315F;
    case 0x3161: goto L3161;
    case 0x3163: goto L3163;
    case 0x3165: goto L3165;
    case 0x3167: goto L3167;
    case 0x3169: goto L3169;
    case 0x316B: goto L316B;
    case 0x316D: goto L316D;
    case 0x316F: goto L316F;
    case 0x3171: goto L3171;
    case 0x3173: goto L3173;
    case 0x3175: goto L3175;
    case 0x3177: goto L3177;
    case 0x3179: goto L3179;
    case 0x317B: goto L317B;
    case 0x317C: goto L317C;
    case 0x317D: goto L317D;
    case 0x3181: goto L3181;
    case 0x3183: goto L3183;
    case 0x3185: goto L3185;
    case 0x3187: goto L3187;
    case 0x3189: goto L3189;
    case 0x318B: goto L318B;
    case 0x318D: goto L318D;
    case 0x318F: goto L318F;
    case 0x3191: goto L3191;
    case 0x3193: goto L3193;
    case 0x3195: goto L3195;
    case 0x3197: goto L3197;
    case 0x3199: goto L3199;
    case 0x319B: goto L319B;
    case 0x319D: goto L319D;
    case 0x319F: goto L319F;
    case 0x31A1: goto L31A1;
    case 0x31A3: goto L31A3;
    case 0x31A5: goto L31A5;
    case 0x31A7: goto L31A7;
    case 0x31A9: goto L31A9;
    case 0x31AA: goto L31AA;
    case 0x31AB: goto L31AB;
    case 0x31AF: goto L31AF;
    case 0x31B1: goto L31B1;
    case 0x31B2: goto L31B2;
    case 0x31B3: goto L31B3;
    case 0x31B4: goto L31B4;
    case 0x31B5: goto L31B5;
    case 0x31B6: goto L31B6;
    case 0x31B7: goto L31B7;
    case 0x31B8: goto L31B8;
    case 0x31B9: goto L31B9;
    case 0x31BA: goto L31BA;
    case 0x31BB: goto L31BB;
    case 0x31BC: goto L31BC;
    case 0x31BF: goto L31BF;
    case 0x31C1: goto L31C1;
    case 0x31C4: goto L31C4;
    case 0x31C7: goto L31C7;
    case 0x31CA: goto L31CA;
    case 0x31CE: goto L31CE;
    case 0x31D0: goto L31D0;
    case 0x31D2: goto L31D2;
    case 0x31D6: goto L31D6;
    case 0x31DA: goto L31DA;
    case 0x31DC: goto L31DC;
    case 0x31DF: goto L31DF;
    case 0x31E0: goto L31E0;
    case 0x31E3: goto L31E3;
    case 0x31E4: goto L31E4;
    case 0x31E5: goto L31E5;
    case 0x31E7: goto L31E7;
    case 0x31EA: goto L31EA;
    case 0x31EB: goto L31EB;
    case 0x31EE: goto L31EE;
    case 0x31EF: goto L31EF;
    case 0x31F1: goto L31F1;
    case 0x31F3: goto L31F3;
    case 0x31F6: goto L31F6;
    case 0x31F7: goto L31F7;
    case 0x31FA: goto L31FA;
    case 0x31FB: goto L31FB;
    case 0x31FC: goto L31FC;
    case 0x31FE: goto L31FE;
    case 0x3201: goto L3201;
    case 0x3202: goto L3202;
    case 0x3205: goto L3205;
    case 0x3206: goto L3206;
    case 0x3208: goto L3208;
    case 0x3209: goto L3209;
    case 0x320A: goto L320A;
    case 0x320B: goto L320B;
    case 0x320C: goto L320C;
    case 0x320D: goto L320D;
    default: asm_bad_entry("SPRITES.ASM", entry);
    }

    /* ---- CGA (video mode 0): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
       _cga_rect_show (called near): copies a rectangle (x [bp+4..6], y [bp+8..10]) of the draw
       page to video memory at B800h, even and odd rows interleaved. cga_bank_fixup, cga_clip_rect_set and cga_list_draw below
       are the CGA sprite bank fixup, clip setup and list walker (reached through bank_fixup_jt..clip_rect_set_jt).
       stack arguments of rect_show: the code takes the width from a_x1 - a_x0 and the rows from a_y1 - a_y0 */
L0000: /* _cga_rect_show */
    /* 0000  mov	cx,[bp+a_x1] */
    CX = rw(pSS, BP + 0x6);
L0003:
    /* 0003  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0005:
    /* 0005  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L0007:
    /* 0007  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L000A:
    /* 000A  and	cx,-2 */
    CX = (uint16_t)(CX & 0xFFFE);
L000D:
    /* 000D  mov	di,[bp+a_x0] */
    DI = rw(pSS, BP + 0x4);
L0010:
    /* 0010  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L0012:
    /* 0012  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L0014:
    /* 0014  and	di,-2 */
    DI = (uint16_t)(DI & 0xFFFE);
L0017:
    /* 0017  sub	cx,di */
    CX = (uint16_t)(CX - DI);
L0019:
    /* 0019  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L001C:
    /* 001C  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L001E:
    /* 001E  mov	bx,[bp+a_y0] */
    BX = rw(pSS, BP + 0x8);
L0021:
    /* 0021  and	bx,-2 */
    BX = (uint16_t)(BX & 0xFFFE);
L0024:
    /* 0024  mov	dx,[bp+a_y1] */
    DX = rw(pSS, BP + 0xA);
L0027:
    /* 0027  sub	dx,bx */
    DX = (uint16_t)(DX - BX);
L0029:
    /* 0029  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L002B:
    /* 002B  mov	ax,SEG_COLOR_VIDEO */
    AX = 0xB800;
L002E:
    /* 002E  mov	es,ax */
    SET_ES(AX);
L0030:
    /* 0030  mov	al,28h */
    AL = 0x28;
L0032:
    /* 0032  mul	bl */
    mul8(BL);
L0034:
    /* 0034  mov	bx,cx */
    BX = CX;
L0036:
    /* 0036  mov	si,offset _draw_base_off */
    SI = 0x56E2;
L0039:
    /* 0039  add	si,di */
    SI = (uint16_t)(SI + DI);
L003B:
    /* 003B  add	di,ax */
    DI = (uint16_t)(DI + AX);
L003D:
    /* 003D  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L003F:
    /* 003F  add	si,ax */
    SI = (uint16_t)(SI + AX);
L0041:
    /* 0041  mov	ax,bx */
    AX = BX;
L0043:
    /* 0043  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L0045:
    /* 0045  mov	bp,CGA_ROW_BYTES */
    BP = 0x50;
L0048: /* cga_show_row_pair */
    /* 0048  mov	cx,bx */
    CX = BX;
L004A:
    /* 004A  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L004C:
    /* 004C  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L004E:
    /* 004E  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L0050:
    /* 0050  add	di,1000h */
    DI = (uint16_t)(DI + 0x1000);
L0054:
    /* 0054  add	si,bp */
    SI = (uint16_t)(SI + BP);
L0056:
    /* 0056  mov	cx,bx */
    CX = BX;
L0058:
    /* 0058  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L005A:
    /* 005A  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L005C:
    /* 005C  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L005E:
    /* 005E  sub	di,1000h */
    DI = (uint16_t)(DI - 0x1000);
L0062:
    /* 0062  add	di,bp */
    DI = (uint16_t)(DI + BP);
L0064:
    /* 0064  add	si,bp */
    SI = add16(SI, BP, 0);
L0066:
    /* 0066  dec	dx */
    DX = dec16(DX);
L0067:
    /* 0067  jne	cga_show_row_pair */
    if (!ZF) goto L0048;
L0069:
    /* 0069  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* cga_bank_fixup (es:di -> sprite bank): CGA sprite_bank_fixup: turns each entry's big-endian 32-bit
       offset into a far pointer relative to es; stops at a zero entry. */
L006A: /* cga_bank_fixup */
    /* 006A  mov	ax,es */
    AX = asm_es;
L006C:
    /* 006C  mov	bx,es:[di] */
    BX = rw(pES, DI);
L006F:
    /* 006F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0071:
    /* 0071  ror	bx,1 */
    BX = ror16(BX, 1);
L0073:
    /* 0073  ror	bx,1 */
    BX = ror16(BX, 1);
L0075:
    /* 0075  ror	bx,1 */
    BX = ror16(BX, 1);
L0077:
    /* 0077  ror	bx,1 */
    BX = ror16(BX, 1);
L0079:
    /* 0079  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L007B:
    /* 007B  mov	cx,bx */
    CX = BX;
L007D:
    /* 007D  mov	bx,es:[di+2] */
    BX = rw(pES, DI + 0x2);
L0081:
    /* 0081  or	cx,bx */
    CX = logic16((uint16_t)(CX | BX));
L0083:
    /* 0083  je	short cga_bank_done */
    if (ZF) goto L00A9;
L0085:
    /* 0085  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0087:
    /* 0087  mov	cx,bx */
    CX = BX;
L0089:
    /* 0089  and	cx,15 */
    CX = (uint16_t)(CX & 0xF);
L008C:
    /* 008C  add	cx,800h */
    CX = (uint16_t)(CX + 0x800);
L0090:
    /* 0090  and	bx,-16 */
    BX = (uint16_t)(BX & 0xFFF0);
L0093:
    /* 0093  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0095:
    /* 0095  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0097:
    /* 0097  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0099:
    /* 0099  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L009B:
    /* 009B  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L009D:
    /* 009D  mov	es:[di+2],ax */
    ww(pES, DI + 0x2, AX);
L00A1:
    /* 00A1  mov	es:[di],cx */
    ww(pES, DI, CX);
L00A4:
    /* 00A4  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L00A7:
    /* 00A7  jmp	cga_bank_fixup */
    goto L006A;
L00A9: /* cga_bank_done */
    /* 00A9  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L00AA:
    /* 00AA  push	bp */
    push16(BP);
L00AB:
    /* 00AB  mov	bp,sp */
    BP = SP;
L00AD:
    /* 00AD  push	di */
    push16(DI);
L00AE:
    /* 00AE  push	si */
    push16(SI);
L00AF:
    /* 00AF  push	bp */
    push16(BP);
L00B0:
    /* 00B0  push	ds */
    push16(asm_ds);
L00B1:
    /* 00B1  push	es */
    push16(asm_es);
L00B2:
    /* 00B2  lds	si,[bp+a_src] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    SI = o_;
    SET_DS(s_); }
L00B5:
    /* 00B5  les	di,[bp+a_dst] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    DI = o_;
    SET_ES(s_); }
L00B8:
    /* 00B8  mov	ax,[si+IMGH_WIDTH] */
    AX = rw(pDS, SI + 0xFFFC);
L00BB:
    /* 00BB  mov	bx,[si+IMGH_HEIGHT] */
    BX = rw(pDS, SI + 0xFFFE);
L00BE:
    /* 00BE  mul	bx */
    mul16(BX);
L00C0:
    /* 00C0  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L00C2:
    /* 00C2  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L00C4:
    /* 00C4  mov	cx,ax */
    CX = AX;
L00C6: /* dead_c2p_group */
    /* 00C6  push	cx */
    push16(CX);
L00C7:
    /* 00C7  mov	al,es:[di] */
    AL = rb(pES, DI);
L00CA:
    /* 00CA  mov	ah,es:[di+2] */
    AH = rb(pES, DI + 0x2);
L00CE:
    /* 00CE  mov	bl,es:[di+4] */
    BL = rb(pES, DI + 0x4);
L00D2:
    /* 00D2  mov	bh,es:[di+6] */
    BH = rb(pES, DI + 0x6);
L00D6:
    /* 00D6  mov	cx,8 */
    CX = 0x8;
L00D9:
    /* 00D9  xor	si,si */
    SI = (uint16_t)(SI ^ SI);
L00DB:
    /* 00DB  xor	dx,dx */
    DX = (uint16_t)(DX ^ DX);
L00DD: /* dead_c2p_bit_hi */
    /* 00DD  xor	bp,bp */
    BP = (uint16_t)(BP ^ BP);
L00DF:
    /* 00DF  shl	bh,1 */
    BH = shl8(BH, 1);
L00E1:
    /* 00E1  rcl	bp,1 */
    BP = rcl16(BP, 1);
L00E3:
    /* 00E3  shl	bl,1 */
    BL = shl8(BL, 1);
L00E5:
    /* 00E5  rcl	bp,1 */
    BP = rcl16(BP, 1);
L00E7:
    /* 00E7  shl	ah,1 */
    AH = shl8(AH, 1);
L00E9:
    /* 00E9  rcl	bp,1 */
    BP = rcl16(BP, 1);
L00EB:
    /* 00EB  shl	al,1 */
    AL = shl8(AL, 1);
L00ED:
    /* 00ED  rcl	bp,1 */
    BP = rcl16(BP, 1);
L00EF:
    /* 00EF  add	bp,offset _cga_color_map */
    BP = (uint16_t)(BP + 0x67F9);
L00F3:
    /* 00F3  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L00F5:
    /* 00F5  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L00F7:
    /* 00F7  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L00F9:
    /* 00F9  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L00FB:
    /* 00FB  cmp	bp,offset _cga_color_map */
    sub16(BP, 0x67F9, 0);
L00FF:
    /* 00FF  mov	bp,[bp] */
    BP = rw(pSS, BP);
L0102:
    /* 0102  je	short dead_c2p_zero_hi */
    if (ZF) goto L010B;
L0104:
    /* 0104  and	bp,3 */
    BP = (uint16_t)(BP & 0x3);
L0107:
    /* 0107  or	si,bp */
    SI = (uint16_t)(SI | BP);
L0109:
    /* 0109  jmp	short dead_c2p_bit_hi_nx */
    goto L0110;
L010B: /* dead_c2p_zero_hi */
    /* 010B  and	bp,3 */
    BP = (uint16_t)(BP & 0x3);
L010E:
    /* 010E  or	dx,bp */
    DX = (uint16_t)(DX | BP);
L0110: /* dead_c2p_bit_hi_nx */
    /* 0110  loop	dead_c2p_bit_hi */
    if (--CX) goto L00DD;
L0112:
    /* 0112  mov	al,es:[di+1] */
    AL = rb(pES, DI + 0x1);
L0116:
    /* 0116  mov	ah,es:[di+3] */
    AH = rb(pES, DI + 0x3);
L011A:
    /* 011A  mov	bl,es:[di+5] */
    BL = rb(pES, DI + 0x5);
L011E:
    /* 011E  mov	bh,es:[di+7] */
    BH = rb(pES, DI + 0x7);
L0122:
    /* 0122  mov	es:[di],si */
    ww(pES, DI, SI);
L0125:
    /* 0125  not	dx */
    DX = (uint16_t)~DX;
L0127:
    /* 0127  mov	es:[di+2],dx */
    ww(pES, DI + 0x2, DX);
L012B:
    /* 012B  mov	cx,8 */
    CX = 0x8;
L012E:
    /* 012E  xor	si,si */
    SI = (uint16_t)(SI ^ SI);
L0130:
    /* 0130  xor	dx,dx */
    DX = (uint16_t)(DX ^ DX);
L0132: /* dead_c2p_bit_lo */
    /* 0132  xor	bp,bp */
    BP = (uint16_t)(BP ^ BP);
L0134:
    /* 0134  shl	bh,1 */
    BH = shl8(BH, 1);
L0136:
    /* 0136  rcl	bp,1 */
    BP = rcl16(BP, 1);
L0138:
    /* 0138  shl	bl,1 */
    BL = shl8(BL, 1);
L013A:
    /* 013A  rcl	bp,1 */
    BP = rcl16(BP, 1);
L013C:
    /* 013C  shl	ah,1 */
    AH = shl8(AH, 1);
L013E:
    /* 013E  rcl	bp,1 */
    BP = rcl16(BP, 1);
L0140:
    /* 0140  shl	al,1 */
    AL = shl8(AL, 1);
L0142:
    /* 0142  rcl	bp,1 */
    BP = rcl16(BP, 1);
L0144:
    /* 0144  add	bp,offset _cga_color_map */
    BP = (uint16_t)(BP + 0x67F9);
L0148:
    /* 0148  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L014A:
    /* 014A  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L014C:
    /* 014C  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L014E:
    /* 014E  shl	dx,1 */
    DX = (uint16_t)(DX << 1);
L0150:
    /* 0150  cmp	bp,offset _cga_color_map */
    sub16(BP, 0x67F9, 0);
L0154:
    /* 0154  mov	bp,[bp] */
    BP = rw(pSS, BP);
L0157:
    /* 0157  je	short dead_c2p_zero_lo */
    if (ZF) goto L0160;
L0159:
    /* 0159  and	bp,3 */
    BP = (uint16_t)(BP & 0x3);
L015C:
    /* 015C  or	si,bp */
    SI = (uint16_t)(SI | BP);
L015E:
    /* 015E  jmp	short dead_c2p_bit_lo_nx */
    goto L0165;
L0160: /* dead_c2p_zero_lo */
    /* 0160  and	bp,3 */
    BP = (uint16_t)(BP & 0x3);
L0163:
    /* 0163  or	dx,bp */
    DX = (uint16_t)(DX | BP);
L0165: /* dead_c2p_bit_lo_nx */
    /* 0165  loop	dead_c2p_bit_lo */
    if (--CX) goto L0132;
L0167:
    /* 0167  mov	es:[di+4],si */
    ww(pES, DI + 0x4, SI);
L016B:
    /* 016B  not	dx */
    DX = (uint16_t)~DX;
L016D:
    /* 016D  mov	es:[di+6],dx */
    ww(pES, DI + 0x6, DX);
L0171:
    /* 0171  add	di,8 */
    DI = add16(DI, 0x8, 0);
L0174:
    /* 0174  pop	cx */
    CX = pop16();
L0175:
    /* 0175  dec	cx */
    CX = dec16(CX);
L0176:
    /* 0176  je	short dead_c2p_done */
    if (ZF) goto L017B;
L0178:
    /* 0178  jmp	dead_c2p_group */
    goto L00C6;
L017B: /* dead_c2p_done */
    /* 017B  pop	es */
    SET_ES(pop16());
L017C:
    /* 017C  pop	ds */
    SET_DS(pop16());
L017D:
    /* 017D  pop	bp */
    BP = pop16();
L017E:
    /* 017E  pop	si */
    SI = pop16();
L017F:
    /* 017F  pop	di */
    DI = pop16();
L0180:
    /* 0180  pop	bp */
    BP = pop16();
L0181:
    /* 0181  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0182:
    /* 0182  push	bp */
    push16(BP);
L0183:
    /* 0183  mov	bp,sp */
    BP = SP;
L0185:
    /* 0185  push	di */
    push16(DI);
L0186:
    /* 0186  push	si */
    push16(SI);
L0187:
    /* 0187  push	bp */
    push16(BP);
L0188:
    /* 0188  push	ds */
    push16(asm_ds);
L0189:
    /* 0189  push	es */
    push16(asm_es);
L018A:
    /* 018A  lds	si,[bp+a_src] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    SI = o_;
    SET_DS(s_); }
L018D:
    /* 018D  les	di,[bp+a_dst] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    DI = o_;
    SET_ES(s_); }
L0190:
    /* 0190  mov	bx,si */
    BX = SI;
L0192:
    /* 0192  mov	al,[si+IMGH_WIDTH] */
    AL = rb(pDS, SI + 0xFFFC);
L0195:
    /* 0195  mov	ah,[si+IMGH_HEIGHT] */
    AH = rb(pDS, SI + 0xFFFE);
L0198:
    /* 0198  mul	ah */
    mul8(AH);
L019A:
    /* 019A  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L019C:
    /* 019C  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L019E:
    /* 019E  add	si,ax */
    SI = (uint16_t)(SI + AX);
L01A0:
    /* 01A0  mov	cx,ax */
    CX = AX;
L01A2: /* dead_expand_group */
    /* 01A2  push	cx */
    push16(CX);
L01A3:
    /* 01A3  mov	ah,[bx] */
    AH = rb(pDS, BX);
L01A5:
    /* 01A5  inc	bx */
    BX = (uint16_t)(BX + 1);
L01A6:
    /* 01A6  mov	cx,8 */
    CX = 0x8;
L01A9: /* dead_expand_bit */
    /* 01A9  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L01AB:
    /* 01AB  shl	ah,1 */
    AH = shl8(AH, 1);
L01AD:
    /* 01AD  jae	short dead_expand_store */
    if (!CF) goto L01B0;
L01AF:
    /* 01AF  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L01B0: /* dead_expand_store */
    /* 01B0  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L01B1:
    /* 01B1  loop	dead_expand_bit */
    if (--CX) goto L01A9;
L01B3:
    /* 01B3  pop	cx */
    CX = pop16();
L01B4:
    /* 01B4  loop	dead_expand_group */
    if (--CX) goto L01A2;
L01B6:
    /* 01B6  pop	es */
    SET_ES(pop16());
L01B7:
    /* 01B7  pop	ds */
    SET_DS(pop16());
L01B8:
    /* 01B8  pop	bp */
    BP = pop16();
L01B9:
    /* 01B9  pop	si */
    SI = pop16();
L01BA:
    /* 01BA  pop	di */
    DI = pop16();
L01BB:
    /* 01BB  pop	bp */
    BP = pop16();
L01BC:
    /* 01BC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L01BD:
    /* 01BD  push	bp */
    push16(BP);
L01BE:
    /* 01BE  mov	bp,sp */
    BP = SP;
L01C0:
    /* 01C0  push	di */
    push16(DI);
L01C1:
    /* 01C1  push	si */
    push16(SI);
L01C2:
    /* 01C2  push	bp */
    push16(BP);
L01C3:
    /* 01C3  push	ds */
    push16(asm_ds);
L01C4:
    /* 01C4  push	es */
    push16(asm_es);
L01C5:
    /* 01C5  les	di,[bp+a_dst] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    DI = o_;
    SET_ES(s_); }
L01C8:
    /* 01C8  lds	si,[bp+a_src] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    SI = o_;
    SET_DS(s_); }
L01CB:
    /* 01CB  mov	bx,di */
    BX = DI;
L01CD:
    /* 01CD  mov	al,es:[di+IMGH_WIDTH] */
    AL = rb(pES, DI + 0xFFFC);
L01D1:
    /* 01D1  mov	ah,es:[di+IMGH_HEIGHT] */
    AH = rb(pES, DI + 0xFFFE);
L01D5:
    /* 01D5  mul	ah */
    mul8(AH);
L01D7:
    /* 01D7  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L01D9:
    /* 01D9  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L01DB:
    /* 01DB  add	di,ax */
    DI = (uint16_t)(DI + AX);
L01DD:
    /* 01DD  mov	cx,ax */
    CX = AX;
L01DF: /* dead_pack_group */
    /* 01DF  push	cx */
    push16(CX);
L01E0:
    /* 01E0  push	bx */
    push16(BX);
L01E1:
    /* 01E1  mov	ax,[si] */
    AX = rw(pDS, SI);
L01E3:
    /* 01E3  mov	bx,[si+2] */
    BX = rw(pDS, SI + 0x2);
L01E6:
    /* 01E6  mov	cx,[si+4] */
    CX = rw(pDS, SI + 0x4);
L01E9:
    /* 01E9  mov	dx,[si+6] */
    DX = rw(pDS, SI + 0x6);
L01EC:
    /* 01EC  mov	[si+1],cl */
    wb(pDS, SI + 0x1, CL);
L01EF:
    /* 01EF  mov	[si+2],ah */
    wb(pDS, SI + 0x2, AH);
L01F2:
    /* 01F2  mov	[si+3],ch */
    wb(pDS, SI + 0x3, CH);
L01F5:
    /* 01F5  mov	[si+4],bl */
    wb(pDS, SI + 0x4, BL);
L01F8:
    /* 01F8  mov	[si+5],dl */
    wb(pDS, SI + 0x5, DL);
L01FB:
    /* 01FB  mov	[si+6],bh */
    wb(pDS, SI + 0x6, BH);
L01FE:
    /* 01FE  pop	bx */
    BX = pop16();
L01FF:
    /* 01FF  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0201:
    /* 0201  mov	cx,8 */
    CX = 0x8;
L0204: /* dead_pack_byte */
    /* 0204  shl	ah,1 */
    AH = (uint8_t)(AH << 1);
L0206:
    /* 0206  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L0207:
    /* 0207  or	al,al */
    AL = logic8((uint8_t)(AL | AL));
L0209:
    /* 0209  je	short dead_pack_byte_nx */
    if (ZF) goto L020F;
L020B:
    /* 020B  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L020C:
    /* 020C  or	ah,1 */
    AH = (uint8_t)(AH | 0x1);
L020F: /* dead_pack_byte_nx */
    /* 020F  loop	dead_pack_byte */
    if (--CX) goto L0204;
L0211:
    /* 0211  mov	es:[bx],ah */
    wb(pES, BX, AH);
L0214:
    /* 0214  inc	bx */
    BX = (uint16_t)(BX + 1);
L0215:
    /* 0215  pop	cx */
    CX = pop16();
L0216:
    /* 0216  loop	dead_pack_group */
    if (--CX) goto L01DF;
L0218:
    /* 0218  mov	si,[bp+4] */
    SI = rw(pSS, BP + 0x4);
L021B:
    /* 021B  sub	di,si */
    DI = (uint16_t)(DI - SI);
L021D:
    /* 021D  mov	ax,di */
    AX = DI;
L021F:
    /* 021F  xor	dx,dx */
    DX = logic16((uint16_t)(DX ^ DX));
L0221:
    /* 0221  pop	es */
    SET_ES(pop16());
L0222:
    /* 0222  pop	ds */
    SET_DS(pop16());
L0223:
    /* 0223  pop	bp */
    BP = pop16();
L0224:
    /* 0224  pop	si */
    SI = pop16();
L0225:
    /* 0225  pop	di */
    DI = pop16();
L0226:
    /* 0226  pop	bp */
    BP = pop16();
L0227:
    /* 0227  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* cga_clip_rect_set: CGA clip_rect_set. It reads the arguments as left, right, top, bottom, as the Tandy
       tdy_clip_rect_set does (EGA's ega_clip_rect_set reads left, top, right, bottom).
       stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
       them. This handler takes the second for the right edge and the third for the top (see above). */
L0228: /* cga_clip_rect_set */
    /* 0228  mov	cx,[bp+a_top] */
    CX = rw(pSS, BP + 0x6);
L022B:
    /* 022B  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L022D:
    /* 022D  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L022F:
    /* 022F  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L0232:
    /* 0232  and	cx,-2 */
    CX = (uint16_t)(CX & 0xFFFE);
L0235:
    /* 0235  mov	di,[bp+a_left] */
    DI = rw(pSS, BP + 0x4);
L0238:
    /* 0238  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L023A:
    /* 023A  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L023C:
    /* 023C  and	di,-2 */
    DI = (uint16_t)(DI & 0xFFFE);
L023F:
    /* 023F  mov	_clip_w_or_x2,cx */
    ww(pDS, 0x6815, CX);
L0243:
    /* 0243  sub	cx,di */
    CX = (uint16_t)(CX - DI);
L0245:
    /* 0245  mov	_clip_left,di */
    ww(pDS, 0x680D, DI);
L0249:
    /* 0249  mov	_clip_x2_or_w,cx */
    ww(pDS, 0x680F, CX);
L024D:
    /* 024D  mov	di,[bp+a_right] */
    DI = rw(pSS, BP + 0x8);
L0250:
    /* 0250  mov	_clip_top,di */
    ww(pDS, 0x6811, DI);
L0254:
    /* 0254  mov	cx,[bp+a_bottom] */
    CX = rw(pSS, BP + 0xA);
L0257:
    /* 0257  mov	_clip_h_or_y2,cx */
    ww(pDS, 0x6817, CX);
L025B:
    /* 025B  sub	cx,di */
    CX = sub16(CX, DI, 0);
L025D:
    /* 025D  mov	_clip_y2_or_h,cx */
    ww(pDS, 0x6813, CX);
L0261:
    /* 0261  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* cga_list_draw: CGA sprite_list_draw (list pointer at [bp+4]). original's bug (latent: the menu only selects EGA/VGA):
       it ends in retf though _sprite_list_draw_far calls it near (the EGA twin ega_list_draw ends in retn).
       Seen with _video_mode forced to 0 after the menu: the title picture shows (no sprite list), then
       the first sprite_draw of menu_run never returns. The retf pops the near return IP and, as CS, the es
       that _sprite_list_draw_far pushed, so execution leaves the code segment. Only the timer's counters
       still change; no key is read. CGA is not just unoffered: it cannot pass the main menu.
       Confirmed with breaks (tools/walker_ret.py): held at cga_list_draw the stack holds 2D96h (the return
       address in _sprite_list_draw_far) and above it the pushed es (DGROUP); let go, the game is next held at
       DGROUP:2D96h, in the data, and never after the call. The EGA/VGA twin comes back to the caller.
       stack argument of sprite_list_draw */
L0262: /* cga_list_draw */
    /* 0262  les	bx,[bp+a_list] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    BX = o_;
    SET_ES(s_); }
L0265:
    /* 0265  or	bx,bx */
    BX = logic16((uint16_t)(BX | BX));
L0267:
    /* 0267  je	short cga_list_draw_ret */
    if (ZF) goto L026C;
L0269:
    /* 0269  call	near ptr _cga_spr_list_set */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x026D), 0x026C)) != 0) return c;
L026C: /* cga_list_draw_ret */
    /* 026C  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _cga_spr_list_set (called near, es:bx = object list): stores it in _sprite_list and draws it. */
L026D: /* _cga_spr_list_set */
    /* 026D  mov	word ptr _sprite_list,bx */
    ww(pDS, 0x6809, BX);
L0271:
    /* 0271  mov	si,es */
    SI = asm_es;
L0273:
    /* 0273  mov	word ptr _sprite_list_seg,si */
    ww(pDS, 0x680B, SI);
L0277:
    /* 0277  mov	ax,bx */
    AX = BX;
L0279:
    /* 0279  or	ax,si */
    AX = logic16((uint16_t)(AX | SI));
L027B:
    /* 027B  je	short cga_list_set_ret */
    if (ZF) goto L0280;
L027D:
    /* 027D  call	near ptr _cga_spr_list_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0281), 0x0280)) != 0) return c;
L0280: /* cga_list_set_ret */
    /* 0280  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _cga_spr_list_draw (called near): walks the object list at _sprite_list, clips and draws each object. */
L0281: /* _cga_spr_list_draw */
    /* 0281  les	bx,dword ptr _sprite_list */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x6809)), s_ = rw(pDS, (uint16_t)(0x6809 + 2));
    BX = o_;
    SET_ES(s_); }
L0285: /* cga_walk_obj */
    /* 0285  push	es */
    push16(asm_es);
L0286:
    /* 0286  les	di,es:[bx] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX)), s_ = rw(pES, (uint16_t)(BX + 2));
    DI = o_;
    SET_ES(s_); }
L0289:
    /* 0289  mov	ax,es */
    AX = asm_es;
L028B:
    /* 028B  or	ax,di */
    AX = logic16((uint16_t)(AX | DI));
L028D:
    /* 028D  je	short cga_walk_end_j */
    if (ZF) goto L0295;
L028F:
    /* 028F  push	bx */
    push16(BX);
L0290:
    /* 0290  mov	si,offset _draw_base_off */
    SI = 0x56E2;
L0293:
    /* 0293  jmp	short cga_walk_test */
    goto L029B;
L0295: /* cga_walk_end_j */
    /* 0295  jmp	cga_walk_done */
    goto L0313;
L0297: /* cga_walk_next_j */
    /* 0297  nop */
    ;
L0298:
    /* 0298  jmp	cga_walk_next */
    goto L030B;
L029A: /* cga_walk_test */
    /* 029A  nop */
    ;
L029B:
    /* 029B  mov	al,es:[di+SPR_FLAGS] */
    AL = rb(pES, DI + 0xA);
L029F:
    /* 029F  test	al,SPRF_DRAW */
    logic8((uint8_t)(AL & 0x80));
L02A1:
    /* 02A1  je	cga_walk_next_j */
    if (ZF) goto L0298;
L02A3:
    /* 02A3  mov	ax,es:[di+SPR_X] */
    AX = rw(pES, DI);
L02A6:
    /* 02A6  sub	ax,es:[di+SPR_ORIGIN_X] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x14));
L02AA:
    /* 02AA  mov	bx,ax */
    BX = AX;
L02AC:
    /* 02AC  and	bx,3 */
    BX = (uint16_t)(BX & 0x3);
L02AF:
    /* 02AF  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L02B1:
    /* 02B1  mov	byte ptr _blit_shift,bl */
    wb(pDS, 0x683B, BL);
L02B5:
    /* 02B5  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L02B7:
    /* 02B7  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L02B9:
    /* 02B9  mov	word ptr _spr_col,ax */
    ww(pDS, 0x6821, AX);
L02BC:
    /* 02BC  mov	ax,es:[di+SPR_Y] */
    AX = rw(pES, DI + 0x2);
L02C0:
    /* 02C0  sub	ax,es:[di+SPR_ORIGIN_Y] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x16));
L02C4:
    /* 02C4  mov	word ptr _spr_row,ax */
    ww(pDS, 0x6823, AX);
L02C7:
    /* 02C7  mov	dx,word ptr _clip_h_or_y2 */
    DX = rw(pDS, 0x6817);
L02CB:
    /* 02CB  mov	ax,word ptr _spr_row */
    AX = rw(pDS, 0x6823);
L02CE:
    /* 02CE  cmp	dx,ax */
    sub16(DX, AX, 0);
L02D0:
    /* 02D0  jle	short cga_walk_culled_j */
    if (ZF || SF != OF) goto L0309;
L02D2:
    /* 02D2  mov	dx,word ptr _clip_w_or_x2 */
    DX = rw(pDS, 0x6815);
L02D6:
    /* 02D6  mov	ax,word ptr _spr_col */
    AX = rw(pDS, 0x6821);
L02D9:
    /* 02D9  cmp	dx,ax */
    sub16(DX, AX, 0);
L02DB:
    /* 02DB  jle	short cga_walk_culled_j */
    if (ZF || SF != OF) goto L0309;
L02DD:
    /* 02DD  mov	dx,ax */
    DX = AX;
L02DF:
    /* 02DF  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L02E3:
    /* 02E3  add	dx,ax */
    DX = add16(DX, AX, 0);
L02E5:
    /* 02E5  js	cga_walk_next_j */
    if (SF) goto L0298;
L02E7:
    /* 02E7  mov	ax,word ptr _clip_left */
    AX = rw(pDS, 0x680D);
L02EA:
    /* 02EA  cmp	dx,ax */
    sub16(DX, AX, 0);
L02EC:
    /* 02EC  jle	short cga_walk_culled_j */
    if (ZF || SF != OF) goto L0309;
L02EE:
    /* 02EE  mov	ax,word ptr _spr_row */
    AX = rw(pDS, 0x6823);
L02F1:
    /* 02F1  mov	dx,ax */
    DX = AX;
L02F3:
    /* 02F3  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L02F7:
    /* 02F7  add	dx,ax */
    DX = add16(DX, AX, 0);
L02F9:
    /* 02F9  js	short cga_walk_culled_j */
    if (SF) goto L0309;
L02FB:
    /* 02FB  mov	ax,word ptr _clip_top */
    AX = rw(pDS, 0x6811);
L02FE:
    /* 02FE  cmp	dx,ax */
    sub16(DX, AX, 0);
L0300:
    /* 0300  jle	short cga_walk_culled_j */
    if (ZF || SF != OF) goto L0309;
L0302:
    /* 0302  push	bx */
    push16(BX);
L0303:
    /* 0303  push	di */
    push16(DI);
L0304:
    /* 0304  call	near ptr _cga_spr_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0426), 0x0307)) != 0) return c;
L0307:
    /* 0307  pop	di */
    DI = pop16();
L0308:
    /* 0308  pop	bx */
    BX = pop16();
L0309: /* cga_walk_culled_j */
    /* 0309  jmp	cga_walk_next_j */
    goto L0298;
L030B: /* cga_walk_next */
    /* 030B  pop	bx */
    BX = pop16();
L030C:
    /* 030C  pop	es */
    SET_ES(pop16());
L030D:
    /* 030D  add	bx,4 */
    BX = (uint16_t)(BX + 0x4);
L0310:
    /* 0310  jmp	cga_walk_obj */
    goto L0285;
L0313: /* cga_walk_done */
    /* 0313  pop	es */
    SET_ES(pop16());
L0314:
    /* 0314  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0315:
    /* 0315  test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW */
    logic8((uint8_t)(rb(pES, DI + 0xA) & 0x80));
L031A:
    /* 031A  jne	short cga_dead_cull_test */
    if (!ZF) goto L031F;
L031C: /* cga_dead_cull_out_j */
    /* 031C  jmp	cga_clip_reject */
    goto L0395;
L031E: /* cga_dead_cull_test */
    /* 031E  nop */
    ;
L031F:
    /* 031F  mov	ax,word ptr _spr_col */
    AX = rw(pDS, 0x6821);
L0322:
    /* 0322  add	ax,es:[di+SPR_WIDTH] */
    AX = add16(AX, rw(pES, DI + 0x10), 0);
L0326:
    /* 0326  js	cga_dead_cull_out_j */
    if (SF) goto L031C;
L0328:
    /* 0328  cmp	ax,word ptr _clip_left */
    sub16(AX, rw(pDS, 0x680D), 0);
L032C:
    /* 032C  jle	cga_dead_cull_out_j */
    if (ZF || SF != OF) goto L031C;
L032E:
    /* 032E  mov	ax,word ptr _spr_row */
    AX = rw(pDS, 0x6823);
L0331:
    /* 0331  add	ax,es:[di+SPR_HEIGHT] */
    AX = add16(AX, rw(pES, DI + 0x12), 0);
L0335:
    /* 0335  js	short cga_clip_reject */
    if (SF) goto L0395;
L0337:
    /* 0337  cmp	ax,word ptr _clip_top */
    sub16(AX, rw(pDS, 0x6811), 0);
L033B:
    /* 033B  jle	short cga_clip_reject */
    if (ZF || SF != OF) goto L0395;
L033D:
    /* 033D  cmp	ax,word ptr _spr_col */
    sub16(AX, rw(pDS, 0x6821), 0);
L0341:
    /* 0341  jle	short cga_clip_reject */
    if (ZF || SF != OF) goto L0395;
L0343:
    /* 0343  mov	ax,word ptr _clip_h_or_y2 */
    AX = rw(pDS, 0x6817);
L0346:
    /* 0346  cmp	ax,word ptr _spr_row */
    sub16(AX, rw(pDS, 0x6823), 0);
L034A:
    /* 034A  jle	short cga_clip_reject */
    if (ZF || SF != OF) goto L0395;

    /* _cga_spr_clip (called near): computes the clipped source/destination window of one object. */
L034C: /* _cga_spr_clip */
    /* 034C  mov	byte ptr _blit_clip_flags,0 */
    wb(pDS, 0x683C, 0x0);
L0351:
    /* 0351  mov	word ptr _spr_dst_col,0 */
    ww(pDS, 0x6819, 0x0);
L0357:
    /* 0357  mov	ax,word ptr _clip_left */
    AX = rw(pDS, 0x680D);
L035A:
    /* 035A  sub	ax,word ptr _spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L035E:
    /* 035E  jns	short cga_clip_skipc_set */
    if (!SF) goto L0367;
L0360:
    /* 0360  neg	ax */
    AX = (uint16_t)-AX;
L0362:
    /* 0362  mov	word ptr _spr_dst_col,ax */
    ww(pDS, 0x6819, AX);
L0365:
    /* 0365  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0367: /* cga_clip_skipc_set */
    /* 0367  mov	word ptr _spr_skip_cols,ax */
    ww(pDS, 0x681F, AX);
L036A:
    /* 036A  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L036C:
    /* 036C  je	short cga_clip_right */
    if (ZF) goto L0373;
L036E:
    /* 036E  or	byte ptr _blit_clip_flags,2 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x2));
L0373: /* cga_clip_right */
    /* 0373  mov	ax,word ptr _clip_w_or_x2 */
    AX = rw(pDS, 0x6815);
L0376:
    /* 0376  sub	ax,word ptr _spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L037A:
    /* 037A  js	short cga_clip_right_cut */
    if (SF) goto L0398;
L037C:
    /* 037C  sub	ax,es:[di+SPR_WIDTH] */
    AX = sub16(AX, rw(pES, DI + 0x10), 0);
L0380:
    /* 0380  js	short cga_clip_right_cut */
    if (SF) goto L0398;
L0382:
    /* 0382  or	byte ptr _blit_clip_flags,1 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x1));
L0387:
    /* 0387  mov	ax,word ptr _spr_skip_cols */
    AX = rw(pDS, 0x681F);
L038A:
    /* 038A  neg	ax */
    AX = (uint16_t)-AX;
L038C:
    /* 038C  add	ax,es:[di+SPR_WIDTH] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x10));
L0390:
    /* 0390  mov	word ptr _blit_width,ax */
    ww(pDS, 0x6835, AX);
L0393:
    /* 0393  jmp	short cga_clip_width_set */
    goto L03AA;
L0395: /* cga_clip_reject */
    /* 0395  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L0397:
    /* 0397  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0398: /* cga_clip_right_cut */
    /* 0398  or	byte ptr _blit_clip_flags,1 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x1));
L039D:
    /* 039D  mov	ax,word ptr _spr_skip_cols */
    AX = rw(pDS, 0x681F);
L03A0:
    /* 03A0  neg	ax */
    AX = (uint16_t)-AX;
L03A2:
    /* 03A2  add	ax,word ptr _clip_w_or_x2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6815));
L03A6:
    /* 03A6  sub	ax,word ptr _spr_col */
    AX = (uint16_t)(AX - rw(pDS, 0x6821));
L03AA: /* cga_clip_width_set */
    /* 03AA  mov	word ptr _blit_width,ax */
    ww(pDS, 0x6835, AX);
L03AD:
    /* 03AD  mov	word ptr _spr_dst_row,0 */
    ww(pDS, 0x681B, 0x0);
L03B3:
    /* 03B3  mov	ax,word ptr _clip_top */
    AX = rw(pDS, 0x6811);
L03B6:
    /* 03B6  sub	ax,word ptr _spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L03BA:
    /* 03BA  jns	short cga_clip_skipr_set */
    if (!SF) goto L03C3;
L03BC:
    /* 03BC  neg	ax */
    AX = (uint16_t)-AX;
L03BE:
    /* 03BE  mov	word ptr _spr_dst_row,ax */
    ww(pDS, 0x681B, AX);
L03C1:
    /* 03C1  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L03C3: /* cga_clip_skipr_set */
    /* 03C3  mov	word ptr _spr_skip_rows,ax */
    ww(pDS, 0x681D, AX);
L03C6:
    /* 03C6  mov	ax,word ptr _clip_h_or_y2 */
    AX = rw(pDS, 0x6817);
L03C9:
    /* 03C9  sub	ax,word ptr _spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L03CD:
    /* 03CD  js	short cga_clip_bottom_cut */
    if (SF) goto L03E0;
L03CF:
    /* 03CF  sub	ax,es:[di+SPR_HEIGHT] */
    AX = sub16(AX, rw(pES, DI + 0x12), 0);
L03D3:
    /* 03D3  js	short cga_clip_bottom_cut */
    if (SF) goto L03E0;
L03D5:
    /* 03D5  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L03D8:
    /* 03D8  neg	ax */
    AX = (uint16_t)-AX;
L03DA:
    /* 03DA  add	ax,es:[di+SPR_HEIGHT] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x12));
L03DE:
    /* 03DE  jmp	short cga_clip_rows_set */
    goto L03ED;
L03E0: /* cga_clip_bottom_cut */
    /* 03E0  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L03E3:
    /* 03E3  neg	ax */
    AX = (uint16_t)-AX;
L03E5:
    /* 03E5  add	ax,word ptr _clip_h_or_y2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6817));
L03E9:
    /* 03E9  sub	ax,word ptr _spr_row */
    AX = (uint16_t)(AX - rw(pDS, 0x6823));
L03ED: /* cga_clip_rows_set */
    /* 03ED  mov	word ptr _blit_rows,ax */
    ww(pDS, 0x6837, AX);
L03F0:
    /* 03F0  mov	ax,word ptr _spr_dst_row */
    AX = rw(pDS, 0x681B);
L03F3:
    /* 03F3  add	ax,word ptr _clip_top */
    AX = (uint16_t)(AX + rw(pDS, 0x6811));
L03F7:
    /* 03F7  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L03F9:
    /* 03F9  je	short cga_clip_dst_off */
    if (ZF) goto L03FF;
L03FB:
    /* 03FB  mov	bl,CGA_ROW_BYTES */
    BL = 0x50;
L03FD:
    /* 03FD  mul	bl */
    mul8(BL);
L03FF: /* cga_clip_dst_off */
    /* 03FF  add	ax,si */
    AX = (uint16_t)(AX + SI);
L0401:
    /* 0401  add	ax,word ptr _spr_dst_col */
    AX = (uint16_t)(AX + rw(pDS, 0x6819));
L0405:
    /* 0405  add	ax,word ptr _clip_left */
    AX = (uint16_t)(AX + rw(pDS, 0x680D));
L0409:
    /* 0409  mov	word ptr _spr_dst_off,ax */
    ww(pDS, 0x56E8, AX);
L040C:
    /* 040C  cmp	word ptr _blit_width,0FFFFh */
    sub16(rw(pDS, 0x6835), 0xFFFF, 0);
L0411:
    /* 0411  je	short cga_clip_reject_j */
    if (ZF) goto L0423;
L0413:
    /* 0413  js	short cga_clip_reject_j */
    if (SF) goto L0423;
L0415:
    /* 0415  test	word ptr _blit_rows,0FFFFh */
    logic16((uint16_t)(rw(pDS, 0x6837) & 0xFFFF));
L041B:
    /* 041B  je	short cga_clip_reject_j */
    if (ZF) goto L0423;
L041D:
    /* 041D  js	short cga_clip_reject_j */
    if (SF) goto L0423;
L041F:
    /* 041F  or	ax,1 */
    AX = logic16((uint16_t)(AX | 0x1));
L0422:
    /* 0422  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0423: /* cga_clip_reject_j */
    /* 0423  jmp	cga_clip_reject */
    goto L0395;

    /* _cga_spr_draw (called near): sets up the clip window and the blit descriptor at _blit_desc, then
       cga_blit blits it: patches the row entry (cblt_and_entry_patch/cblt_or_entry_patch) and the shift handlers
       (cblt_and_words_patch/cblt_or_words_patch, from cblt_and_by_words/cblt_or_by_words) by the row's byte count (an odd count enters at the single-byte step;
       the count of words picks the handler: cblt_and_by_words is the AND pass, cblt_or_by_words the OR pass), and loops blt_rows_left rows.
       spr_mode_abort aborts to DOS (text mode, print dl, int 20h). */
L0426: /* _cga_spr_draw */
    /* 0426  call	near ptr _cga_spr_clip */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x034C), 0x0429)) != 0) return c;
L0429:
    /* 0429  mov	ax,_spr_skip_rows */
    AX = rw(pDS, 0x681D);
L042C:
    /* 042C  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L042E:
    /* 042E  je	short cga_draw_src_off */
    if (ZF) goto L0436;
L0430:
    /* 0430  mov	bl,byte ptr es:[di+SPR_WIDTH] */
    BL = rb(pES, DI + 0x10);
L0434:
    /* 0434  mul	bl */
    mul8(BL);
L0436: /* cga_draw_src_off */
    /* 0436  add	ax,_spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L043A:
    /* 043A  mov	_spr_src_off,ax */
    ww(pDS, 0x56E6, AX);
L043D:
    /* 043D  mov	ax,_blit_rows */
    AX = rw(pDS, 0x6837);
L0440:
    /* 0440  mov	_blit_rows,ax */
    ww(pDS, 0x6837, AX);
L0443:
    /* 0443  mov	ax,_blit_width */
    AX = rw(pDS, 0x6835);
L0446:
    /* 0446  mov	dx,es:[di+SPR_WIDTH] */
    DX = rw(pES, DI + 0x10);
L044A:
    /* 044A  mov	_blit_src_stride,dx */
    ww(pDS, 0x6831, DX);
L044E:
    /* 044E  mov	cx,CGA_ROW_BYTES */
    CX = 0x50;
L0451:
    /* 0451  mov	_blit_dst_stride,cx */
    ww(pDS, 0x6833, CX);
L0455:
    /* 0455  mov	_blit_width,ax */
    ww(pDS, 0x6835, AX);
L0458:
    /* 0458  les	di,[di+SPR_IMAGE] */
    { uint16_t o_ = rw(pDS, (uint16_t)(DI + 0xC)), s_ = rw(pDS, (uint16_t)(DI + 0xC + 2));
    DI = o_;
    SET_ES(s_); }
L045B:
    /* 045B  mov	ax,es */
    AX = asm_es;
L045D:
    /* 045D  mov	_blit_src_seg,ax */
    ww(pDS, 0x6827, AX);
L0460:
    /* 0460  sub	ax,[di+8] */
    AX = (uint16_t)(AX - rw(pDS, DI + 0x8));
L0463:
    /* 0463  add	ax,_cga_mask_seg_add */
    AX = (uint16_t)(AX + rw(pDS, 0x56EC));
L0467:
    /* 0467  mov	_blit_mask_seg,ax */
    ww(pDS, 0x682B, AX);
L046A:
    /* 046A  add	di,_spr_src_off */
    DI = (uint16_t)(DI + rw(pDS, 0x56E6));
L046E:
    /* 046E  mov	_blit_desc,di */
    ww(pDS, 0x6825, DI);
L0472:
    /* 0472  mov	_blit_mask_off,di */
    ww(pDS, 0x6829, DI);
L0476:
    /* 0476  mov	si,_spr_dst_off */
    SI = rw(pDS, 0x56E8);
L047A:
    /* 047A  mov	_blit_dst_off,si */
    ww(pDS, 0x682D, SI);
L047E:
    /* 047E  mov	ax,ds */
    AX = asm_ds;
L0480:
    /* 0480  mov	_blit_dst_seg,ax */
    ww(pDS, 0x682F, AX);
L0483:
    /* 0483  mov	si,offset _blit_desc */
    SI = 0x6825;
L0486:
    /* 0486  push	es */
    push16(asm_es);
L0487:
    /* 0487  push	di */
    push16(DI);
L0488:
    /* 0488  call	cga_blit */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x048E), 0x048B)) != 0) return c;
L048B:
    /* 048B  pop	di */
    DI = pop16();
L048C:
    /* 048C  pop	es */
    SET_ES(pop16());
L048D:
    /* 048D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L048E: /* cga_blit */
    /* 048E  mov	ax,[si+BLITD_ROWS] */
    AX = rw(pDS, SI + 0x12);
L0491:
    /* 0491  dec	ax */
    AX = (uint16_t)(AX - 1);
L0492:
    /* 0492  mov	cs:blt_rows_left,ax */
    ww(CODE_SPRITES, 0x3213, AX);
L0496:
    /* 0496  mov	al,[si+BLITD_CLIP_FLAGS] */
    AL = rb(pDS, SI + 0x17);
L0499:
    /* 0499  mov	cs:blt_clip_bits,al */
    wb(CODE_SPRITES, 0x3215, AL);
L049D:
    /* 049D  mov	bx,[si+BLITD_SRC_STRIDE] */
    BX = rw(pDS, SI + 0xC);
L04A0:
    /* 04A0  mov	ax,[si+BLITD_WIDTH] */
    AX = rw(pDS, SI + 0x10);
L04A3:
    /* 04A3  sub	bx,ax */
    BX = (uint16_t)(BX - AX);
L04A5:
    /* 04A5  mov	cs:blt_src_row_step,bx */
    ww(CODE_SPRITES, 0x3211, BX);
L04AA:
    /* 04AA  mov	bx,[si+BLITD_DST_STRIDE] */
    BX = rw(pDS, SI + 0xE);
L04AD:
    /* 04AD  sub	bx,ax */
    BX = (uint16_t)(BX - AX);
L04AF:
    /* 04AF  mov	cs:blt_dst_row_step,bx */
    ww(CODE_SPRITES, 0x320F, BX);
L04B4:
    /* 04B4  test	ax,1 */
    logic16((uint16_t)(AX & 0x1));
L04B7:
    /* 04B7  mov	bx,offset cblt_and_odd_byte */
    BX = 0x522;
L04BA:
    /* 04BA  jne	short cblt_and_entry_set */
    if (!ZF) goto L04BF;
L04BC:
    /* 04BC  mov	bx,offset cblt_and_words_patch */
    BX = 0x53E;
L04BF: /* cblt_and_entry_set */
    /* 04BF  mov	word ptr cs:cblt_and_entry_patch+1,bx */
    ww(CODE_SPRITES, 0x51E, BX);
L04C4:
    /* 04C4  test	ax,1 */
    logic16((uint16_t)(AX & 0x1));
L04C7:
    /* 04C7  mov	bx,offset cblt_or_odd_byte */
    BX = 0x8BA;
L04CA:
    /* 04CA  jne	short cblt_or_entry_set */
    if (!ZF) goto L04CF;
L04CC:
    /* 04CC  mov	bx,offset cblt_or_words_patch */
    BX = 0x8D6;
L04CF: /* cblt_or_entry_set */
    /* 04CF  mov	word ptr cs:cblt_or_entry_patch+1,bx */
    ww(CODE_SPRITES, 0x8B6, BX);
L04D4:
    /* 04D4  xchg	bx,ax */
    { uint16_t t_ = BX;
    BX = AX;
    AX = t_; }
L04D5:
    /* 04D5  and	bx,-2 */
    BX = (uint16_t)(BX & 0xFFFE);
L04D8:
    /* 04D8  mov	ax,word ptr cs:cblt_and_by_words[bx] */
    AX = rw(CODE_SPRITES, BX + 0x3217);
L04DD:
    /* 04DD  mov	word ptr cs:cblt_and_words_patch+1,ax */
    ww(CODE_SPRITES, 0x53F, AX);
L04E1:
    /* 04E1  mov	ax,word ptr cs:cblt_or_by_words[bx] */
    AX = rw(CODE_SPRITES, BX + 0x324F);
L04E6:
    /* 04E6  mov	word ptr cs:cblt_or_words_patch+1,ax */
    ww(CODE_SPRITES, 0x8D7, AX);
L04EA:
    /* 04EA  push	word ptr cs:blt_rows_left */
    push16(rw(CODE_SPRITES, 0x3213));
L04EF:
    /* 04EF  push	ds */
    push16(asm_ds);
L04F0:
    /* 04F0  push	si */
    push16(SI);
L04F1:
    /* 04F1  les	bp,[si+BLITD_MASK] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI + 0x4)), s_ = rw(pDS, (uint16_t)(SI + 0x4 + 2));
    BP = o_;
    SET_ES(s_); }
L04F4:
    /* 04F4  mov	bl,[si+BLITD_SHIFT] */
    BL = rb(pDS, SI + 0x16);
L04F7:
    /* 04F7  mov	cl,bl */
    CL = BL;
L04F9:
    /* 04F9  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L04FB:
    /* 04FB  mov	di,word ptr cs:cblt_edge_masks[bx] */
    DI = rw(CODE_SPRITES, BX + 0x3287);
L0500:
    /* 0500  lds	si,[si+BLITD_DST] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI + 0x8)), s_ = rw(pDS, (uint16_t)(SI + 0x8 + 2));
    SI = o_;
    SET_DS(s_); }
L0503: /* cblt_and_row */
    /* 0503  mov	dx,di */
    DX = DI;
L0505:
    /* 0505  not	dx */
    DX = (uint16_t)~DX;
L0507:
    /* 0507  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L050B:
    /* 050B  test	al,2 */
    logic8((uint8_t)(AL & 0x2));
L050D:
    /* 050D  je	short cblt_and_entry_patch */
    if (ZF) goto L051D;
L050F:
    /* 050F  mov	dl,es:[bp-1] */
    DL = rb(pES, BP + 0xFFFF);
L0513:
    /* 0513  mov	dh,0FFh */
    DH = 0xFF;
L0515:
    /* 0515  ror	dx,cl */
    DX = ror16(DX, CL);
L0517:
    /* 0517  not	di */
    DI = (uint16_t)~DI;
L0519:
    /* 0519  and	dx,di */
    DX = logic16((uint16_t)(DX & DI));
L051B:
    /* 051B  not	di */
    DI = (uint16_t)~DI;
L051D: /* cblt_and_entry_patch */
    /* 051D  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x051E);
L0520:
    /* 0520  jmp	ax */
    return ASM_JMP(0x0CEC, AX);
L0522: /* cblt_and_odd_byte */
    /* 0522  mov	ah,es:[bp] */
    AH = rb(pES, BP);
L0526:
    /* 0526  mov	al,0FFh */
    AL = 0xFF;
L0528:
    /* 0528  ror	ax,cl */
    AX = ror16(AX, CL);
L052A:
    /* 052A  mov	bx,ax */
    BX = AX;
L052C:
    /* 052C  and	ax,di */
    AX = (uint16_t)(AX & DI);
L052E:
    /* 052E  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0530:
    /* 0530  and	[si],ah */
    wb(pDS, SI, (uint8_t)(rb(pDS, SI) & AH));
L0532:
    /* 0532  inc	si */
    SI = (uint16_t)(SI + 1);
L0533:
    /* 0533  inc	bp */
    BP = (uint16_t)(BP + 1);
L0534:
    /* 0534  not	di */
    DI = (uint16_t)~DI;
L0536:
    /* 0536  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0538:
    /* 0538  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L053A:
    /* 053A  mov	dx,bx */
    DX = BX;
L053C:
    /* 053C  not	di */
    DI = (uint16_t)~DI;
L053E: /* cblt_and_words_patch */
    /* 053E  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x053F);
L0541:
    /* 0541  jmp	ax */
    return ASM_JMP(0x0CEC, AX);
L0543: /* cblt_and_w27 */
    /* 0543  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0547:
    /* 0547  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0549:
    /* 0549  ror	ax,cl */
    AX = ror16(AX, CL);
L054B:
    /* 054B  mov	bx,ax */
    BX = AX;
L054D:
    /* 054D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L054F:
    /* 054F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0551:
    /* 0551  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0553:
    /* 0553  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0555:
    /* 0555  inc	si */
    SI = (uint16_t)(SI + 1);
L0556:
    /* 0556  inc	si */
    SI = (uint16_t)(SI + 1);
L0557:
    /* 0557  inc	bp */
    BP = (uint16_t)(BP + 1);
L0558:
    /* 0558  inc	bp */
    BP = (uint16_t)(BP + 1);
L0559:
    /* 0559  not	di */
    DI = (uint16_t)~DI;
L055B:
    /* 055B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L055D:
    /* 055D  mov	dx,bx */
    DX = BX;
L055F:
    /* 055F  not	di */
    DI = (uint16_t)~DI;
L0561: /* cblt_and_w26 */
    /* 0561  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0565:
    /* 0565  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0567:
    /* 0567  ror	ax,cl */
    AX = ror16(AX, CL);
L0569:
    /* 0569  mov	bx,ax */
    BX = AX;
L056B:
    /* 056B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L056D:
    /* 056D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L056F:
    /* 056F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0571:
    /* 0571  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0573:
    /* 0573  inc	si */
    SI = (uint16_t)(SI + 1);
L0574:
    /* 0574  inc	si */
    SI = (uint16_t)(SI + 1);
L0575:
    /* 0575  inc	bp */
    BP = (uint16_t)(BP + 1);
L0576:
    /* 0576  inc	bp */
    BP = (uint16_t)(BP + 1);
L0577:
    /* 0577  not	di */
    DI = (uint16_t)~DI;
L0579:
    /* 0579  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L057B:
    /* 057B  mov	dx,bx */
    DX = BX;
L057D:
    /* 057D  not	di */
    DI = (uint16_t)~DI;
L057F: /* cblt_and_w25 */
    /* 057F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0583:
    /* 0583  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0585:
    /* 0585  ror	ax,cl */
    AX = ror16(AX, CL);
L0587:
    /* 0587  mov	bx,ax */
    BX = AX;
L0589:
    /* 0589  and	ax,di */
    AX = (uint16_t)(AX & DI);
L058B:
    /* 058B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L058D:
    /* 058D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L058F:
    /* 058F  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0591:
    /* 0591  inc	si */
    SI = (uint16_t)(SI + 1);
L0592:
    /* 0592  inc	si */
    SI = (uint16_t)(SI + 1);
L0593:
    /* 0593  inc	bp */
    BP = (uint16_t)(BP + 1);
L0594:
    /* 0594  inc	bp */
    BP = (uint16_t)(BP + 1);
L0595:
    /* 0595  not	di */
    DI = (uint16_t)~DI;
L0597:
    /* 0597  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0599:
    /* 0599  mov	dx,bx */
    DX = BX;
L059B:
    /* 059B  not	di */
    DI = (uint16_t)~DI;
L059D: /* cblt_and_w24 */
    /* 059D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L05A1:
    /* 05A1  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05A3:
    /* 05A3  ror	ax,cl */
    AX = ror16(AX, CL);
L05A5:
    /* 05A5  mov	bx,ax */
    BX = AX;
L05A7:
    /* 05A7  and	ax,di */
    AX = (uint16_t)(AX & DI);
L05A9:
    /* 05A9  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L05AB:
    /* 05AB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05AD:
    /* 05AD  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L05AF:
    /* 05AF  inc	si */
    SI = (uint16_t)(SI + 1);
L05B0:
    /* 05B0  inc	si */
    SI = (uint16_t)(SI + 1);
L05B1:
    /* 05B1  inc	bp */
    BP = (uint16_t)(BP + 1);
L05B2:
    /* 05B2  inc	bp */
    BP = (uint16_t)(BP + 1);
L05B3:
    /* 05B3  not	di */
    DI = (uint16_t)~DI;
L05B5:
    /* 05B5  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L05B7:
    /* 05B7  mov	dx,bx */
    DX = BX;
L05B9:
    /* 05B9  not	di */
    DI = (uint16_t)~DI;
L05BB: /* cblt_and_w23 */
    /* 05BB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L05BF:
    /* 05BF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05C1:
    /* 05C1  ror	ax,cl */
    AX = ror16(AX, CL);
L05C3:
    /* 05C3  mov	bx,ax */
    BX = AX;
L05C5:
    /* 05C5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L05C7:
    /* 05C7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L05C9:
    /* 05C9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05CB:
    /* 05CB  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L05CD:
    /* 05CD  inc	si */
    SI = (uint16_t)(SI + 1);
L05CE:
    /* 05CE  inc	si */
    SI = (uint16_t)(SI + 1);
L05CF:
    /* 05CF  inc	bp */
    BP = (uint16_t)(BP + 1);
L05D0:
    /* 05D0  inc	bp */
    BP = (uint16_t)(BP + 1);
L05D1:
    /* 05D1  not	di */
    DI = (uint16_t)~DI;
L05D3:
    /* 05D3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L05D5:
    /* 05D5  mov	dx,bx */
    DX = BX;
L05D7:
    /* 05D7  not	di */
    DI = (uint16_t)~DI;
L05D9: /* cblt_and_w22 */
    /* 05D9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L05DD:
    /* 05DD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05DF:
    /* 05DF  ror	ax,cl */
    AX = ror16(AX, CL);
L05E1:
    /* 05E1  mov	bx,ax */
    BX = AX;
L05E3:
    /* 05E3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L05E5:
    /* 05E5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L05E7:
    /* 05E7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05E9:
    /* 05E9  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L05EB:
    /* 05EB  inc	si */
    SI = (uint16_t)(SI + 1);
L05EC:
    /* 05EC  inc	si */
    SI = (uint16_t)(SI + 1);
L05ED:
    /* 05ED  inc	bp */
    BP = (uint16_t)(BP + 1);
L05EE:
    /* 05EE  inc	bp */
    BP = (uint16_t)(BP + 1);
L05EF:
    /* 05EF  not	di */
    DI = (uint16_t)~DI;
L05F1:
    /* 05F1  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L05F3:
    /* 05F3  mov	dx,bx */
    DX = BX;
L05F5:
    /* 05F5  not	di */
    DI = (uint16_t)~DI;
L05F7: /* cblt_and_w21 */
    /* 05F7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L05FB:
    /* 05FB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L05FD:
    /* 05FD  ror	ax,cl */
    AX = ror16(AX, CL);
L05FF:
    /* 05FF  mov	bx,ax */
    BX = AX;
L0601:
    /* 0601  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0603:
    /* 0603  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0605:
    /* 0605  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0607:
    /* 0607  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0609:
    /* 0609  inc	si */
    SI = (uint16_t)(SI + 1);
L060A:
    /* 060A  inc	si */
    SI = (uint16_t)(SI + 1);
L060B:
    /* 060B  inc	bp */
    BP = (uint16_t)(BP + 1);
L060C:
    /* 060C  inc	bp */
    BP = (uint16_t)(BP + 1);
L060D:
    /* 060D  not	di */
    DI = (uint16_t)~DI;
L060F:
    /* 060F  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0611:
    /* 0611  mov	dx,bx */
    DX = BX;
L0613:
    /* 0613  not	di */
    DI = (uint16_t)~DI;
L0615: /* cblt_and_w20 */
    /* 0615  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0619:
    /* 0619  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L061B:
    /* 061B  ror	ax,cl */
    AX = ror16(AX, CL);
L061D:
    /* 061D  mov	bx,ax */
    BX = AX;
L061F:
    /* 061F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0621:
    /* 0621  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0623:
    /* 0623  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0625:
    /* 0625  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0627:
    /* 0627  inc	si */
    SI = (uint16_t)(SI + 1);
L0628:
    /* 0628  inc	si */
    SI = (uint16_t)(SI + 1);
L0629:
    /* 0629  inc	bp */
    BP = (uint16_t)(BP + 1);
L062A:
    /* 062A  inc	bp */
    BP = (uint16_t)(BP + 1);
L062B:
    /* 062B  not	di */
    DI = (uint16_t)~DI;
L062D:
    /* 062D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L062F:
    /* 062F  mov	dx,bx */
    DX = BX;
L0631:
    /* 0631  not	di */
    DI = (uint16_t)~DI;
L0633: /* cblt_and_w19 */
    /* 0633  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0637:
    /* 0637  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0639:
    /* 0639  ror	ax,cl */
    AX = ror16(AX, CL);
L063B:
    /* 063B  mov	bx,ax */
    BX = AX;
L063D:
    /* 063D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L063F:
    /* 063F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0641:
    /* 0641  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0643:
    /* 0643  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0645:
    /* 0645  inc	si */
    SI = (uint16_t)(SI + 1);
L0646:
    /* 0646  inc	si */
    SI = (uint16_t)(SI + 1);
L0647:
    /* 0647  inc	bp */
    BP = (uint16_t)(BP + 1);
L0648:
    /* 0648  inc	bp */
    BP = (uint16_t)(BP + 1);
L0649:
    /* 0649  not	di */
    DI = (uint16_t)~DI;
L064B:
    /* 064B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L064D:
    /* 064D  mov	dx,bx */
    DX = BX;
L064F:
    /* 064F  not	di */
    DI = (uint16_t)~DI;
L0651: /* cblt_and_w18 */
    /* 0651  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0655:
    /* 0655  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0657:
    /* 0657  ror	ax,cl */
    AX = ror16(AX, CL);
L0659:
    /* 0659  mov	bx,ax */
    BX = AX;
L065B:
    /* 065B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L065D:
    /* 065D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L065F:
    /* 065F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0661:
    /* 0661  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0663:
    /* 0663  inc	si */
    SI = (uint16_t)(SI + 1);
L0664:
    /* 0664  inc	si */
    SI = (uint16_t)(SI + 1);
L0665:
    /* 0665  inc	bp */
    BP = (uint16_t)(BP + 1);
L0666:
    /* 0666  inc	bp */
    BP = (uint16_t)(BP + 1);
L0667:
    /* 0667  not	di */
    DI = (uint16_t)~DI;
L0669:
    /* 0669  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L066B:
    /* 066B  mov	dx,bx */
    DX = BX;
L066D:
    /* 066D  not	di */
    DI = (uint16_t)~DI;
L066F: /* cblt_and_w17 */
    /* 066F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0673:
    /* 0673  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0675:
    /* 0675  ror	ax,cl */
    AX = ror16(AX, CL);
L0677:
    /* 0677  mov	bx,ax */
    BX = AX;
L0679:
    /* 0679  and	ax,di */
    AX = (uint16_t)(AX & DI);
L067B:
    /* 067B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L067D:
    /* 067D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L067F:
    /* 067F  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0681:
    /* 0681  inc	si */
    SI = (uint16_t)(SI + 1);
L0682:
    /* 0682  inc	si */
    SI = (uint16_t)(SI + 1);
L0683:
    /* 0683  inc	bp */
    BP = (uint16_t)(BP + 1);
L0684:
    /* 0684  inc	bp */
    BP = (uint16_t)(BP + 1);
L0685:
    /* 0685  not	di */
    DI = (uint16_t)~DI;
L0687:
    /* 0687  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0689:
    /* 0689  mov	dx,bx */
    DX = BX;
L068B:
    /* 068B  not	di */
    DI = (uint16_t)~DI;
L068D: /* cblt_and_w16 */
    /* 068D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0691:
    /* 0691  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0693:
    /* 0693  ror	ax,cl */
    AX = ror16(AX, CL);
L0695:
    /* 0695  mov	bx,ax */
    BX = AX;
L0697:
    /* 0697  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0699:
    /* 0699  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L069B:
    /* 069B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L069D:
    /* 069D  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L069F:
    /* 069F  inc	si */
    SI = (uint16_t)(SI + 1);
L06A0:
    /* 06A0  inc	si */
    SI = (uint16_t)(SI + 1);
L06A1:
    /* 06A1  inc	bp */
    BP = (uint16_t)(BP + 1);
L06A2:
    /* 06A2  inc	bp */
    BP = (uint16_t)(BP + 1);
L06A3:
    /* 06A3  not	di */
    DI = (uint16_t)~DI;
L06A5:
    /* 06A5  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L06A7:
    /* 06A7  mov	dx,bx */
    DX = BX;
L06A9:
    /* 06A9  not	di */
    DI = (uint16_t)~DI;
L06AB: /* cblt_and_w15 */
    /* 06AB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L06AF:
    /* 06AF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06B1:
    /* 06B1  ror	ax,cl */
    AX = ror16(AX, CL);
L06B3:
    /* 06B3  mov	bx,ax */
    BX = AX;
L06B5:
    /* 06B5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L06B7:
    /* 06B7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L06B9:
    /* 06B9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06BB:
    /* 06BB  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L06BD:
    /* 06BD  inc	si */
    SI = (uint16_t)(SI + 1);
L06BE:
    /* 06BE  inc	si */
    SI = (uint16_t)(SI + 1);
L06BF:
    /* 06BF  inc	bp */
    BP = (uint16_t)(BP + 1);
L06C0:
    /* 06C0  inc	bp */
    BP = (uint16_t)(BP + 1);
L06C1:
    /* 06C1  not	di */
    DI = (uint16_t)~DI;
L06C3:
    /* 06C3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L06C5:
    /* 06C5  mov	dx,bx */
    DX = BX;
L06C7:
    /* 06C7  not	di */
    DI = (uint16_t)~DI;
L06C9: /* cblt_and_w14 */
    /* 06C9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L06CD:
    /* 06CD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06CF:
    /* 06CF  ror	ax,cl */
    AX = ror16(AX, CL);
L06D1:
    /* 06D1  mov	bx,ax */
    BX = AX;
L06D3:
    /* 06D3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L06D5:
    /* 06D5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L06D7:
    /* 06D7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06D9:
    /* 06D9  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L06DB:
    /* 06DB  inc	si */
    SI = (uint16_t)(SI + 1);
L06DC:
    /* 06DC  inc	si */
    SI = (uint16_t)(SI + 1);
L06DD:
    /* 06DD  inc	bp */
    BP = (uint16_t)(BP + 1);
L06DE:
    /* 06DE  inc	bp */
    BP = (uint16_t)(BP + 1);
L06DF:
    /* 06DF  not	di */
    DI = (uint16_t)~DI;
L06E1:
    /* 06E1  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L06E3:
    /* 06E3  mov	dx,bx */
    DX = BX;
L06E5:
    /* 06E5  not	di */
    DI = (uint16_t)~DI;
L06E7: /* cblt_and_w13 */
    /* 06E7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L06EB:
    /* 06EB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06ED:
    /* 06ED  ror	ax,cl */
    AX = ror16(AX, CL);
L06EF:
    /* 06EF  mov	bx,ax */
    BX = AX;
L06F1:
    /* 06F1  and	ax,di */
    AX = (uint16_t)(AX & DI);
L06F3:
    /* 06F3  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L06F5:
    /* 06F5  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L06F7:
    /* 06F7  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L06F9:
    /* 06F9  inc	si */
    SI = (uint16_t)(SI + 1);
L06FA:
    /* 06FA  inc	si */
    SI = (uint16_t)(SI + 1);
L06FB:
    /* 06FB  inc	bp */
    BP = (uint16_t)(BP + 1);
L06FC:
    /* 06FC  inc	bp */
    BP = (uint16_t)(BP + 1);
L06FD:
    /* 06FD  not	di */
    DI = (uint16_t)~DI;
L06FF:
    /* 06FF  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0701:
    /* 0701  mov	dx,bx */
    DX = BX;
L0703:
    /* 0703  not	di */
    DI = (uint16_t)~DI;
L0705: /* cblt_and_w12 */
    /* 0705  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0709:
    /* 0709  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L070B:
    /* 070B  ror	ax,cl */
    AX = ror16(AX, CL);
L070D:
    /* 070D  mov	bx,ax */
    BX = AX;
L070F:
    /* 070F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0711:
    /* 0711  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0713:
    /* 0713  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0715:
    /* 0715  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0717:
    /* 0717  inc	si */
    SI = (uint16_t)(SI + 1);
L0718:
    /* 0718  inc	si */
    SI = (uint16_t)(SI + 1);
L0719:
    /* 0719  inc	bp */
    BP = (uint16_t)(BP + 1);
L071A:
    /* 071A  inc	bp */
    BP = (uint16_t)(BP + 1);
L071B:
    /* 071B  not	di */
    DI = (uint16_t)~DI;
L071D:
    /* 071D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L071F:
    /* 071F  mov	dx,bx */
    DX = BX;
L0721:
    /* 0721  not	di */
    DI = (uint16_t)~DI;
L0723: /* cblt_and_w11 */
    /* 0723  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0727:
    /* 0727  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0729:
    /* 0729  ror	ax,cl */
    AX = ror16(AX, CL);
L072B:
    /* 072B  mov	bx,ax */
    BX = AX;
L072D:
    /* 072D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L072F:
    /* 072F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0731:
    /* 0731  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0733:
    /* 0733  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0735:
    /* 0735  inc	si */
    SI = (uint16_t)(SI + 1);
L0736:
    /* 0736  inc	si */
    SI = (uint16_t)(SI + 1);
L0737:
    /* 0737  inc	bp */
    BP = (uint16_t)(BP + 1);
L0738:
    /* 0738  inc	bp */
    BP = (uint16_t)(BP + 1);
L0739:
    /* 0739  not	di */
    DI = (uint16_t)~DI;
L073B:
    /* 073B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L073D:
    /* 073D  mov	dx,bx */
    DX = BX;
L073F:
    /* 073F  not	di */
    DI = (uint16_t)~DI;
L0741: /* cblt_and_w10 */
    /* 0741  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0745:
    /* 0745  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0747:
    /* 0747  ror	ax,cl */
    AX = ror16(AX, CL);
L0749:
    /* 0749  mov	bx,ax */
    BX = AX;
L074B:
    /* 074B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L074D:
    /* 074D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L074F:
    /* 074F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0751:
    /* 0751  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0753:
    /* 0753  inc	si */
    SI = (uint16_t)(SI + 1);
L0754:
    /* 0754  inc	si */
    SI = (uint16_t)(SI + 1);
L0755:
    /* 0755  inc	bp */
    BP = (uint16_t)(BP + 1);
L0756:
    /* 0756  inc	bp */
    BP = (uint16_t)(BP + 1);
L0757:
    /* 0757  not	di */
    DI = (uint16_t)~DI;
L0759:
    /* 0759  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L075B:
    /* 075B  mov	dx,bx */
    DX = BX;
L075D:
    /* 075D  not	di */
    DI = (uint16_t)~DI;
L075F: /* cblt_and_w9 */
    /* 075F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0763:
    /* 0763  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0765:
    /* 0765  ror	ax,cl */
    AX = ror16(AX, CL);
L0767:
    /* 0767  mov	bx,ax */
    BX = AX;
L0769:
    /* 0769  and	ax,di */
    AX = (uint16_t)(AX & DI);
L076B:
    /* 076B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L076D:
    /* 076D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L076F:
    /* 076F  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0771:
    /* 0771  inc	si */
    SI = (uint16_t)(SI + 1);
L0772:
    /* 0772  inc	si */
    SI = (uint16_t)(SI + 1);
L0773:
    /* 0773  inc	bp */
    BP = (uint16_t)(BP + 1);
L0774:
    /* 0774  inc	bp */
    BP = (uint16_t)(BP + 1);
L0775:
    /* 0775  not	di */
    DI = (uint16_t)~DI;
L0777:
    /* 0777  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0779:
    /* 0779  mov	dx,bx */
    DX = BX;
L077B:
    /* 077B  not	di */
    DI = (uint16_t)~DI;
L077D: /* cblt_and_w8 */
    /* 077D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0781:
    /* 0781  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0783:
    /* 0783  ror	ax,cl */
    AX = ror16(AX, CL);
L0785:
    /* 0785  mov	bx,ax */
    BX = AX;
L0787:
    /* 0787  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0789:
    /* 0789  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L078B:
    /* 078B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L078D:
    /* 078D  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L078F:
    /* 078F  inc	si */
    SI = (uint16_t)(SI + 1);
L0790:
    /* 0790  inc	si */
    SI = (uint16_t)(SI + 1);
L0791:
    /* 0791  inc	bp */
    BP = (uint16_t)(BP + 1);
L0792:
    /* 0792  inc	bp */
    BP = (uint16_t)(BP + 1);
L0793:
    /* 0793  not	di */
    DI = (uint16_t)~DI;
L0795:
    /* 0795  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0797:
    /* 0797  mov	dx,bx */
    DX = BX;
L0799:
    /* 0799  not	di */
    DI = (uint16_t)~DI;
L079B: /* cblt_and_w7 */
    /* 079B  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L079F:
    /* 079F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07A1:
    /* 07A1  ror	ax,cl */
    AX = ror16(AX, CL);
L07A3:
    /* 07A3  mov	bx,ax */
    BX = AX;
L07A5:
    /* 07A5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L07A7:
    /* 07A7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L07A9:
    /* 07A9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07AB:
    /* 07AB  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L07AD:
    /* 07AD  inc	si */
    SI = (uint16_t)(SI + 1);
L07AE:
    /* 07AE  inc	si */
    SI = (uint16_t)(SI + 1);
L07AF:
    /* 07AF  inc	bp */
    BP = (uint16_t)(BP + 1);
L07B0:
    /* 07B0  inc	bp */
    BP = (uint16_t)(BP + 1);
L07B1:
    /* 07B1  not	di */
    DI = (uint16_t)~DI;
L07B3:
    /* 07B3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L07B5:
    /* 07B5  mov	dx,bx */
    DX = BX;
L07B7:
    /* 07B7  not	di */
    DI = (uint16_t)~DI;
L07B9: /* cblt_and_w6 */
    /* 07B9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L07BD:
    /* 07BD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07BF:
    /* 07BF  ror	ax,cl */
    AX = ror16(AX, CL);
L07C1:
    /* 07C1  mov	bx,ax */
    BX = AX;
L07C3:
    /* 07C3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L07C5:
    /* 07C5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L07C7:
    /* 07C7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07C9:
    /* 07C9  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L07CB:
    /* 07CB  inc	si */
    SI = (uint16_t)(SI + 1);
L07CC:
    /* 07CC  inc	si */
    SI = (uint16_t)(SI + 1);
L07CD:
    /* 07CD  inc	bp */
    BP = (uint16_t)(BP + 1);
L07CE:
    /* 07CE  inc	bp */
    BP = (uint16_t)(BP + 1);
L07CF:
    /* 07CF  not	di */
    DI = (uint16_t)~DI;
L07D1:
    /* 07D1  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L07D3:
    /* 07D3  mov	dx,bx */
    DX = BX;
L07D5:
    /* 07D5  not	di */
    DI = (uint16_t)~DI;
L07D7: /* cblt_and_w5 */
    /* 07D7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L07DB:
    /* 07DB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07DD:
    /* 07DD  ror	ax,cl */
    AX = ror16(AX, CL);
L07DF:
    /* 07DF  mov	bx,ax */
    BX = AX;
L07E1:
    /* 07E1  and	ax,di */
    AX = (uint16_t)(AX & DI);
L07E3:
    /* 07E3  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L07E5:
    /* 07E5  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07E7:
    /* 07E7  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L07E9:
    /* 07E9  inc	si */
    SI = (uint16_t)(SI + 1);
L07EA:
    /* 07EA  inc	si */
    SI = (uint16_t)(SI + 1);
L07EB:
    /* 07EB  inc	bp */
    BP = (uint16_t)(BP + 1);
L07EC:
    /* 07EC  inc	bp */
    BP = (uint16_t)(BP + 1);
L07ED:
    /* 07ED  not	di */
    DI = (uint16_t)~DI;
L07EF:
    /* 07EF  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L07F1:
    /* 07F1  mov	dx,bx */
    DX = BX;
L07F3:
    /* 07F3  not	di */
    DI = (uint16_t)~DI;
L07F5: /* cblt_and_w4 */
    /* 07F5  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L07F9:
    /* 07F9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L07FB:
    /* 07FB  ror	ax,cl */
    AX = ror16(AX, CL);
L07FD:
    /* 07FD  mov	bx,ax */
    BX = AX;
L07FF:
    /* 07FF  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0801:
    /* 0801  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0803:
    /* 0803  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0805:
    /* 0805  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0807:
    /* 0807  inc	si */
    SI = (uint16_t)(SI + 1);
L0808:
    /* 0808  inc	si */
    SI = (uint16_t)(SI + 1);
L0809:
    /* 0809  inc	bp */
    BP = (uint16_t)(BP + 1);
L080A:
    /* 080A  inc	bp */
    BP = (uint16_t)(BP + 1);
L080B:
    /* 080B  not	di */
    DI = (uint16_t)~DI;
L080D:
    /* 080D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L080F:
    /* 080F  mov	dx,bx */
    DX = BX;
L0811:
    /* 0811  not	di */
    DI = (uint16_t)~DI;
L0813: /* cblt_and_w3 */
    /* 0813  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0817:
    /* 0817  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0819:
    /* 0819  ror	ax,cl */
    AX = ror16(AX, CL);
L081B:
    /* 081B  mov	bx,ax */
    BX = AX;
L081D:
    /* 081D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L081F:
    /* 081F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0821:
    /* 0821  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0823:
    /* 0823  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0825:
    /* 0825  inc	si */
    SI = (uint16_t)(SI + 1);
L0826:
    /* 0826  inc	si */
    SI = (uint16_t)(SI + 1);
L0827:
    /* 0827  inc	bp */
    BP = (uint16_t)(BP + 1);
L0828:
    /* 0828  inc	bp */
    BP = (uint16_t)(BP + 1);
L0829:
    /* 0829  not	di */
    DI = (uint16_t)~DI;
L082B:
    /* 082B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L082D:
    /* 082D  mov	dx,bx */
    DX = BX;
L082F:
    /* 082F  not	di */
    DI = (uint16_t)~DI;
L0831: /* cblt_and_w2 */
    /* 0831  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0835:
    /* 0835  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0837:
    /* 0837  ror	ax,cl */
    AX = ror16(AX, CL);
L0839:
    /* 0839  mov	bx,ax */
    BX = AX;
L083B:
    /* 083B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L083D:
    /* 083D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L083F:
    /* 083F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0841:
    /* 0841  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0843:
    /* 0843  inc	si */
    SI = (uint16_t)(SI + 1);
L0844:
    /* 0844  inc	si */
    SI = (uint16_t)(SI + 1);
L0845:
    /* 0845  inc	bp */
    BP = (uint16_t)(BP + 1);
L0846:
    /* 0846  inc	bp */
    BP = (uint16_t)(BP + 1);
L0847:
    /* 0847  not	di */
    DI = (uint16_t)~DI;
L0849:
    /* 0849  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L084B:
    /* 084B  mov	dx,bx */
    DX = BX;
L084D:
    /* 084D  not	di */
    DI = (uint16_t)~DI;
L084F: /* cblt_and_w1 */
    /* 084F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0853:
    /* 0853  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0855:
    /* 0855  ror	ax,cl */
    AX = ror16(AX, CL);
L0857:
    /* 0857  mov	bx,ax */
    BX = AX;
L0859:
    /* 0859  and	ax,di */
    AX = (uint16_t)(AX & DI);
L085B:
    /* 085B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L085D:
    /* 085D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L085F:
    /* 085F  and	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) & AX));
L0861:
    /* 0861  inc	si */
    SI = (uint16_t)(SI + 1);
L0862:
    /* 0862  inc	si */
    SI = (uint16_t)(SI + 1);
L0863:
    /* 0863  inc	bp */
    BP = (uint16_t)(BP + 1);
L0864:
    /* 0864  inc	bp */
    BP = (uint16_t)(BP + 1);
L0865:
    /* 0865  not	di */
    DI = (uint16_t)~DI;
L0867:
    /* 0867  and	bx,di */
    BX = (uint16_t)(BX & DI);
L0869:
    /* 0869  mov	dx,bx */
    DX = BX;
L086B:
    /* 086B  not	di */
    DI = (uint16_t)~DI;
L086D:
    /* 086D  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L0871:
    /* 0871  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L0873:
    /* 0873  jne	short cblt_and_row_next */
    if (!ZF) goto L0879;
L0875:
    /* 0875  or	dx,di */
    DX = (uint16_t)(DX | DI);
L0877:
    /* 0877  and	[si],dh */
    wb(pDS, SI, (uint8_t)(rb(pDS, SI) & DH));
L0879: /* cblt_and_row_next */
    /* 0879  dec	word ptr cs:blt_rows_left */
    ww(CODE_SPRITES, 0x3213, dec16(rw(CODE_SPRITES, 0x3213)));
L087E:
    /* 087E  js	short cblt_or_setup */
    if (SF) goto L088D;
L0880:
    /* 0880  add	bp,cs:blt_src_row_step */
    BP = (uint16_t)(BP + rw(CODE_SPRITES, 0x3211));
L0885:
    /* 0885  add	si,cs:blt_dst_row_step */
    SI = (uint16_t)(SI + rw(CODE_SPRITES, 0x320F));
L088A:
    /* 088A  jmp	cblt_and_row */
    goto L0503;
L088D: /* cblt_or_setup */
    /* 088D  pop	si */
    SI = pop16();
L088E:
    /* 088E  pop	ds */
    SET_DS(pop16());
L088F:
    /* 088F  pop	word ptr cs:blt_rows_left */
    { uint16_t t_ = pop16(); ww(CODE_SPRITES, 0x3213, t_); }
L0894:
    /* 0894  mov	cl,[si+BLITD_SHIFT] */
    CL = rb(pDS, SI + 0x16);
L0897:
    /* 0897  les	bp,[si+BLITD_SRC] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    BP = o_;
    SET_ES(s_); }
L0899:
    /* 0899  lds	si,[si+BLITD_DST] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI + 0x8)), s_ = rw(pDS, (uint16_t)(SI + 0x8 + 2));
    SI = o_;
    SET_DS(s_); }
L089C: /* cblt_or_row */
    /* 089C  mov	dx,0 */
    DX = 0x0;
L089F:
    /* 089F  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L08A3:
    /* 08A3  test	al,2 */
    logic8((uint8_t)(AL & 0x2));
L08A5:
    /* 08A5  je	short cblt_or_entry_patch */
    if (ZF) goto L08B5;
L08A7:
    /* 08A7  mov	dl,es:[bp-1] */
    DL = rb(pES, BP + 0xFFFF);
L08AB:
    /* 08AB  xor	dh,dh */
    DH = logic8((uint8_t)(DH ^ DH));
L08AD:
    /* 08AD  ror	dx,cl */
    DX = ror16(DX, CL);
L08AF:
    /* 08AF  not	di */
    DI = (uint16_t)~DI;
L08B1:
    /* 08B1  and	dx,di */
    DX = logic16((uint16_t)(DX & DI));
L08B3:
    /* 08B3  not	di */
    DI = (uint16_t)~DI;
L08B5: /* cblt_or_entry_patch */
    /* 08B5  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x08B6);
L08B8:
    /* 08B8  jmp	ax */
    return ASM_JMP(0x0CEC, AX);
L08BA: /* cblt_or_odd_byte */
    /* 08BA  mov	ah,es:[bp] */
    AH = rb(pES, BP);
L08BE:
    /* 08BE  xor	al,al */
    AL = logic8((uint8_t)(AL ^ AL));
L08C0:
    /* 08C0  ror	ax,cl */
    AX = ror16(AX, CL);
L08C2:
    /* 08C2  mov	bx,ax */
    BX = AX;
L08C4:
    /* 08C4  and	ax,di */
    AX = (uint16_t)(AX & DI);
L08C6:
    /* 08C6  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L08C8:
    /* 08C8  or	[si],ah */
    wb(pDS, SI, (uint8_t)(rb(pDS, SI) | AH));
L08CA:
    /* 08CA  inc	si */
    SI = (uint16_t)(SI + 1);
L08CB:
    /* 08CB  inc	bp */
    BP = (uint16_t)(BP + 1);
L08CC:
    /* 08CC  not	di */
    DI = (uint16_t)~DI;
L08CE:
    /* 08CE  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L08D0:
    /* 08D0  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L08D2:
    /* 08D2  mov	dx,bx */
    DX = BX;
L08D4:
    /* 08D4  not	di */
    DI = (uint16_t)~DI;
L08D6: /* cblt_or_words_patch */
    /* 08D6  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x08D7);
L08D9:
    /* 08D9  jmp	ax */
    return ASM_JMP(0x0CEC, AX);
L08DB: /* cblt_or_w27 */
    /* 08DB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L08DF:
    /* 08DF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L08E1:
    /* 08E1  ror	ax,cl */
    AX = ror16(AX, CL);
L08E3:
    /* 08E3  mov	bx,ax */
    BX = AX;
L08E5:
    /* 08E5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L08E7:
    /* 08E7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L08E9:
    /* 08E9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L08EB:
    /* 08EB  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L08ED:
    /* 08ED  inc	si */
    SI = (uint16_t)(SI + 1);
L08EE:
    /* 08EE  inc	si */
    SI = (uint16_t)(SI + 1);
L08EF:
    /* 08EF  inc	bp */
    BP = (uint16_t)(BP + 1);
L08F0:
    /* 08F0  inc	bp */
    BP = (uint16_t)(BP + 1);
L08F1:
    /* 08F1  not	di */
    DI = (uint16_t)~DI;
L08F3:
    /* 08F3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L08F5:
    /* 08F5  mov	dx,bx */
    DX = BX;
L08F7:
    /* 08F7  not	di */
    DI = (uint16_t)~DI;
L08F9: /* cblt_or_w26 */
    /* 08F9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L08FD:
    /* 08FD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L08FF:
    /* 08FF  ror	ax,cl */
    AX = ror16(AX, CL);
L0901:
    /* 0901  mov	bx,ax */
    BX = AX;
L0903:
    /* 0903  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0905:
    /* 0905  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0907:
    /* 0907  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0909:
    /* 0909  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L090B:
    /* 090B  inc	si */
    SI = (uint16_t)(SI + 1);
L090C:
    /* 090C  inc	si */
    SI = (uint16_t)(SI + 1);
L090D:
    /* 090D  inc	bp */
    BP = (uint16_t)(BP + 1);
L090E:
    /* 090E  inc	bp */
    BP = (uint16_t)(BP + 1);
L090F:
    /* 090F  not	di */
    DI = (uint16_t)~DI;
L0911:
    /* 0911  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0913:
    /* 0913  mov	dx,bx */
    DX = BX;
L0915:
    /* 0915  not	di */
    DI = (uint16_t)~DI;
L0917: /* cblt_or_w25 */
    /* 0917  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L091B:
    /* 091B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L091D:
    /* 091D  ror	ax,cl */
    AX = ror16(AX, CL);
L091F:
    /* 091F  mov	bx,ax */
    BX = AX;
L0921:
    /* 0921  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0923:
    /* 0923  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0925:
    /* 0925  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0927:
    /* 0927  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0929:
    /* 0929  inc	si */
    SI = (uint16_t)(SI + 1);
L092A:
    /* 092A  inc	si */
    SI = (uint16_t)(SI + 1);
L092B:
    /* 092B  inc	bp */
    BP = (uint16_t)(BP + 1);
L092C:
    /* 092C  inc	bp */
    BP = (uint16_t)(BP + 1);
L092D:
    /* 092D  not	di */
    DI = (uint16_t)~DI;
L092F:
    /* 092F  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0931:
    /* 0931  mov	dx,bx */
    DX = BX;
L0933:
    /* 0933  not	di */
    DI = (uint16_t)~DI;
L0935: /* cblt_or_w24 */
    /* 0935  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0939:
    /* 0939  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L093B:
    /* 093B  ror	ax,cl */
    AX = ror16(AX, CL);
L093D:
    /* 093D  mov	bx,ax */
    BX = AX;
L093F:
    /* 093F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0941:
    /* 0941  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0943:
    /* 0943  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0945:
    /* 0945  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0947:
    /* 0947  inc	si */
    SI = (uint16_t)(SI + 1);
L0948:
    /* 0948  inc	si */
    SI = (uint16_t)(SI + 1);
L0949:
    /* 0949  inc	bp */
    BP = (uint16_t)(BP + 1);
L094A:
    /* 094A  inc	bp */
    BP = (uint16_t)(BP + 1);
L094B:
    /* 094B  not	di */
    DI = (uint16_t)~DI;
L094D:
    /* 094D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L094F:
    /* 094F  mov	dx,bx */
    DX = BX;
L0951:
    /* 0951  not	di */
    DI = (uint16_t)~DI;
L0953: /* cblt_or_w23 */
    /* 0953  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0957:
    /* 0957  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0959:
    /* 0959  ror	ax,cl */
    AX = ror16(AX, CL);
L095B:
    /* 095B  mov	bx,ax */
    BX = AX;
L095D:
    /* 095D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L095F:
    /* 095F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0961:
    /* 0961  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0963:
    /* 0963  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0965:
    /* 0965  inc	si */
    SI = (uint16_t)(SI + 1);
L0966:
    /* 0966  inc	si */
    SI = (uint16_t)(SI + 1);
L0967:
    /* 0967  inc	bp */
    BP = (uint16_t)(BP + 1);
L0968:
    /* 0968  inc	bp */
    BP = (uint16_t)(BP + 1);
L0969:
    /* 0969  not	di */
    DI = (uint16_t)~DI;
L096B:
    /* 096B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L096D:
    /* 096D  mov	dx,bx */
    DX = BX;
L096F:
    /* 096F  not	di */
    DI = (uint16_t)~DI;
L0971: /* cblt_or_w22 */
    /* 0971  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0975:
    /* 0975  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0977:
    /* 0977  ror	ax,cl */
    AX = ror16(AX, CL);
L0979:
    /* 0979  mov	bx,ax */
    BX = AX;
L097B:
    /* 097B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L097D:
    /* 097D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L097F:
    /* 097F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0981:
    /* 0981  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0983:
    /* 0983  inc	si */
    SI = (uint16_t)(SI + 1);
L0984:
    /* 0984  inc	si */
    SI = (uint16_t)(SI + 1);
L0985:
    /* 0985  inc	bp */
    BP = (uint16_t)(BP + 1);
L0986:
    /* 0986  inc	bp */
    BP = (uint16_t)(BP + 1);
L0987:
    /* 0987  not	di */
    DI = (uint16_t)~DI;
L0989:
    /* 0989  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L098B:
    /* 098B  mov	dx,bx */
    DX = BX;
L098D:
    /* 098D  not	di */
    DI = (uint16_t)~DI;
L098F: /* cblt_or_w21 */
    /* 098F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0993:
    /* 0993  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0995:
    /* 0995  ror	ax,cl */
    AX = ror16(AX, CL);
L0997:
    /* 0997  mov	bx,ax */
    BX = AX;
L0999:
    /* 0999  and	ax,di */
    AX = (uint16_t)(AX & DI);
L099B:
    /* 099B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L099D:
    /* 099D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L099F:
    /* 099F  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L09A1:
    /* 09A1  inc	si */
    SI = (uint16_t)(SI + 1);
L09A2:
    /* 09A2  inc	si */
    SI = (uint16_t)(SI + 1);
L09A3:
    /* 09A3  inc	bp */
    BP = (uint16_t)(BP + 1);
L09A4:
    /* 09A4  inc	bp */
    BP = (uint16_t)(BP + 1);
L09A5:
    /* 09A5  not	di */
    DI = (uint16_t)~DI;
L09A7:
    /* 09A7  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L09A9:
    /* 09A9  mov	dx,bx */
    DX = BX;
L09AB:
    /* 09AB  not	di */
    DI = (uint16_t)~DI;
L09AD: /* cblt_or_w20 */
    /* 09AD  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L09B1:
    /* 09B1  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09B3:
    /* 09B3  ror	ax,cl */
    AX = ror16(AX, CL);
L09B5:
    /* 09B5  mov	bx,ax */
    BX = AX;
L09B7:
    /* 09B7  and	ax,di */
    AX = (uint16_t)(AX & DI);
L09B9:
    /* 09B9  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L09BB:
    /* 09BB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09BD:
    /* 09BD  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L09BF:
    /* 09BF  inc	si */
    SI = (uint16_t)(SI + 1);
L09C0:
    /* 09C0  inc	si */
    SI = (uint16_t)(SI + 1);
L09C1:
    /* 09C1  inc	bp */
    BP = (uint16_t)(BP + 1);
L09C2:
    /* 09C2  inc	bp */
    BP = (uint16_t)(BP + 1);
L09C3:
    /* 09C3  not	di */
    DI = (uint16_t)~DI;
L09C5:
    /* 09C5  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L09C7:
    /* 09C7  mov	dx,bx */
    DX = BX;
L09C9:
    /* 09C9  not	di */
    DI = (uint16_t)~DI;
L09CB: /* cblt_or_w19 */
    /* 09CB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L09CF:
    /* 09CF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09D1:
    /* 09D1  ror	ax,cl */
    AX = ror16(AX, CL);
L09D3:
    /* 09D3  mov	bx,ax */
    BX = AX;
L09D5:
    /* 09D5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L09D7:
    /* 09D7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L09D9:
    /* 09D9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09DB:
    /* 09DB  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L09DD:
    /* 09DD  inc	si */
    SI = (uint16_t)(SI + 1);
L09DE:
    /* 09DE  inc	si */
    SI = (uint16_t)(SI + 1);
L09DF:
    /* 09DF  inc	bp */
    BP = (uint16_t)(BP + 1);
L09E0:
    /* 09E0  inc	bp */
    BP = (uint16_t)(BP + 1);
L09E1:
    /* 09E1  not	di */
    DI = (uint16_t)~DI;
L09E3:
    /* 09E3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L09E5:
    /* 09E5  mov	dx,bx */
    DX = BX;
L09E7:
    /* 09E7  not	di */
    DI = (uint16_t)~DI;
L09E9: /* cblt_or_w18 */
    /* 09E9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L09ED:
    /* 09ED  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09EF:
    /* 09EF  ror	ax,cl */
    AX = ror16(AX, CL);
L09F1:
    /* 09F1  mov	bx,ax */
    BX = AX;
L09F3:
    /* 09F3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L09F5:
    /* 09F5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L09F7:
    /* 09F7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L09F9:
    /* 09F9  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L09FB:
    /* 09FB  inc	si */
    SI = (uint16_t)(SI + 1);
L09FC:
    /* 09FC  inc	si */
    SI = (uint16_t)(SI + 1);
L09FD:
    /* 09FD  inc	bp */
    BP = (uint16_t)(BP + 1);
L09FE:
    /* 09FE  inc	bp */
    BP = (uint16_t)(BP + 1);
L09FF:
    /* 09FF  not	di */
    DI = (uint16_t)~DI;
L0A01:
    /* 0A01  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A03:
    /* 0A03  mov	dx,bx */
    DX = BX;
L0A05:
    /* 0A05  not	di */
    DI = (uint16_t)~DI;
L0A07: /* cblt_or_w17 */
    /* 0A07  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0A0B:
    /* 0A0B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A0D:
    /* 0A0D  ror	ax,cl */
    AX = ror16(AX, CL);
L0A0F:
    /* 0A0F  mov	bx,ax */
    BX = AX;
L0A11:
    /* 0A11  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0A13:
    /* 0A13  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0A15:
    /* 0A15  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A17:
    /* 0A17  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0A19:
    /* 0A19  inc	si */
    SI = (uint16_t)(SI + 1);
L0A1A:
    /* 0A1A  inc	si */
    SI = (uint16_t)(SI + 1);
L0A1B:
    /* 0A1B  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A1C:
    /* 0A1C  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A1D:
    /* 0A1D  not	di */
    DI = (uint16_t)~DI;
L0A1F:
    /* 0A1F  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A21:
    /* 0A21  mov	dx,bx */
    DX = BX;
L0A23:
    /* 0A23  not	di */
    DI = (uint16_t)~DI;
L0A25: /* cblt_or_w16 */
    /* 0A25  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0A29:
    /* 0A29  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A2B:
    /* 0A2B  ror	ax,cl */
    AX = ror16(AX, CL);
L0A2D:
    /* 0A2D  mov	bx,ax */
    BX = AX;
L0A2F:
    /* 0A2F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0A31:
    /* 0A31  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0A33:
    /* 0A33  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A35:
    /* 0A35  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0A37:
    /* 0A37  inc	si */
    SI = (uint16_t)(SI + 1);
L0A38:
    /* 0A38  inc	si */
    SI = (uint16_t)(SI + 1);
L0A39:
    /* 0A39  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A3A:
    /* 0A3A  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A3B:
    /* 0A3B  not	di */
    DI = (uint16_t)~DI;
L0A3D:
    /* 0A3D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A3F:
    /* 0A3F  mov	dx,bx */
    DX = BX;
L0A41:
    /* 0A41  not	di */
    DI = (uint16_t)~DI;
L0A43: /* cblt_or_w15 */
    /* 0A43  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0A47:
    /* 0A47  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A49:
    /* 0A49  ror	ax,cl */
    AX = ror16(AX, CL);
L0A4B:
    /* 0A4B  mov	bx,ax */
    BX = AX;
L0A4D:
    /* 0A4D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0A4F:
    /* 0A4F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0A51:
    /* 0A51  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A53:
    /* 0A53  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0A55:
    /* 0A55  inc	si */
    SI = (uint16_t)(SI + 1);
L0A56:
    /* 0A56  inc	si */
    SI = (uint16_t)(SI + 1);
L0A57:
    /* 0A57  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A58:
    /* 0A58  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A59:
    /* 0A59  not	di */
    DI = (uint16_t)~DI;
L0A5B:
    /* 0A5B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A5D:
    /* 0A5D  mov	dx,bx */
    DX = BX;
L0A5F:
    /* 0A5F  not	di */
    DI = (uint16_t)~DI;
L0A61: /* cblt_or_w14 */
    /* 0A61  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0A65:
    /* 0A65  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A67:
    /* 0A67  ror	ax,cl */
    AX = ror16(AX, CL);
L0A69:
    /* 0A69  mov	bx,ax */
    BX = AX;
L0A6B:
    /* 0A6B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0A6D:
    /* 0A6D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0A6F:
    /* 0A6F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A71:
    /* 0A71  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0A73:
    /* 0A73  inc	si */
    SI = (uint16_t)(SI + 1);
L0A74:
    /* 0A74  inc	si */
    SI = (uint16_t)(SI + 1);
L0A75:
    /* 0A75  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A76:
    /* 0A76  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A77:
    /* 0A77  not	di */
    DI = (uint16_t)~DI;
L0A79:
    /* 0A79  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A7B:
    /* 0A7B  mov	dx,bx */
    DX = BX;
L0A7D:
    /* 0A7D  not	di */
    DI = (uint16_t)~DI;
L0A7F: /* cblt_or_w13 */
    /* 0A7F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0A83:
    /* 0A83  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A85:
    /* 0A85  ror	ax,cl */
    AX = ror16(AX, CL);
L0A87:
    /* 0A87  mov	bx,ax */
    BX = AX;
L0A89:
    /* 0A89  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0A8B:
    /* 0A8B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0A8D:
    /* 0A8D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0A8F:
    /* 0A8F  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0A91:
    /* 0A91  inc	si */
    SI = (uint16_t)(SI + 1);
L0A92:
    /* 0A92  inc	si */
    SI = (uint16_t)(SI + 1);
L0A93:
    /* 0A93  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A94:
    /* 0A94  inc	bp */
    BP = (uint16_t)(BP + 1);
L0A95:
    /* 0A95  not	di */
    DI = (uint16_t)~DI;
L0A97:
    /* 0A97  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0A99:
    /* 0A99  mov	dx,bx */
    DX = BX;
L0A9B:
    /* 0A9B  not	di */
    DI = (uint16_t)~DI;
L0A9D: /* cblt_or_w12 */
    /* 0A9D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0AA1:
    /* 0AA1  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0AA3:
    /* 0AA3  ror	ax,cl */
    AX = ror16(AX, CL);
L0AA5:
    /* 0AA5  mov	bx,ax */
    BX = AX;
L0AA7:
    /* 0AA7  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0AA9:
    /* 0AA9  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0AAB:
    /* 0AAB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0AAD:
    /* 0AAD  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0AAF:
    /* 0AAF  inc	si */
    SI = (uint16_t)(SI + 1);
L0AB0:
    /* 0AB0  inc	si */
    SI = (uint16_t)(SI + 1);
L0AB1:
    /* 0AB1  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AB2:
    /* 0AB2  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AB3:
    /* 0AB3  not	di */
    DI = (uint16_t)~DI;
L0AB5:
    /* 0AB5  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0AB7:
    /* 0AB7  mov	dx,bx */
    DX = BX;
L0AB9:
    /* 0AB9  not	di */
    DI = (uint16_t)~DI;
L0ABB: /* cblt_or_w11 */
    /* 0ABB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0ABF:
    /* 0ABF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0AC1:
    /* 0AC1  ror	ax,cl */
    AX = ror16(AX, CL);
L0AC3:
    /* 0AC3  mov	bx,ax */
    BX = AX;
L0AC5:
    /* 0AC5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0AC7:
    /* 0AC7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0AC9:
    /* 0AC9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0ACB:
    /* 0ACB  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0ACD:
    /* 0ACD  inc	si */
    SI = (uint16_t)(SI + 1);
L0ACE:
    /* 0ACE  inc	si */
    SI = (uint16_t)(SI + 1);
L0ACF:
    /* 0ACF  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AD0:
    /* 0AD0  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AD1:
    /* 0AD1  not	di */
    DI = (uint16_t)~DI;
L0AD3:
    /* 0AD3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0AD5:
    /* 0AD5  mov	dx,bx */
    DX = BX;
L0AD7:
    /* 0AD7  not	di */
    DI = (uint16_t)~DI;
L0AD9: /* cblt_or_w10 */
    /* 0AD9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0ADD:
    /* 0ADD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0ADF:
    /* 0ADF  ror	ax,cl */
    AX = ror16(AX, CL);
L0AE1:
    /* 0AE1  mov	bx,ax */
    BX = AX;
L0AE3:
    /* 0AE3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0AE5:
    /* 0AE5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0AE7:
    /* 0AE7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0AE9:
    /* 0AE9  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0AEB:
    /* 0AEB  inc	si */
    SI = (uint16_t)(SI + 1);
L0AEC:
    /* 0AEC  inc	si */
    SI = (uint16_t)(SI + 1);
L0AED:
    /* 0AED  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AEE:
    /* 0AEE  inc	bp */
    BP = (uint16_t)(BP + 1);
L0AEF:
    /* 0AEF  not	di */
    DI = (uint16_t)~DI;
L0AF1:
    /* 0AF1  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0AF3:
    /* 0AF3  mov	dx,bx */
    DX = BX;
L0AF5:
    /* 0AF5  not	di */
    DI = (uint16_t)~DI;
L0AF7: /* cblt_or_w9 */
    /* 0AF7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0AFB:
    /* 0AFB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0AFD:
    /* 0AFD  ror	ax,cl */
    AX = ror16(AX, CL);
L0AFF:
    /* 0AFF  mov	bx,ax */
    BX = AX;
L0B01:
    /* 0B01  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B03:
    /* 0B03  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B05:
    /* 0B05  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B07:
    /* 0B07  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B09:
    /* 0B09  inc	si */
    SI = (uint16_t)(SI + 1);
L0B0A:
    /* 0B0A  inc	si */
    SI = (uint16_t)(SI + 1);
L0B0B:
    /* 0B0B  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B0C:
    /* 0B0C  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B0D:
    /* 0B0D  not	di */
    DI = (uint16_t)~DI;
L0B0F:
    /* 0B0F  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0B11:
    /* 0B11  mov	dx,bx */
    DX = BX;
L0B13:
    /* 0B13  not	di */
    DI = (uint16_t)~DI;
L0B15: /* cblt_or_w8 */
    /* 0B15  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0B19:
    /* 0B19  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B1B:
    /* 0B1B  ror	ax,cl */
    AX = ror16(AX, CL);
L0B1D:
    /* 0B1D  mov	bx,ax */
    BX = AX;
L0B1F:
    /* 0B1F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B21:
    /* 0B21  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B23:
    /* 0B23  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B25:
    /* 0B25  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B27:
    /* 0B27  inc	si */
    SI = (uint16_t)(SI + 1);
L0B28:
    /* 0B28  inc	si */
    SI = (uint16_t)(SI + 1);
L0B29:
    /* 0B29  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B2A:
    /* 0B2A  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B2B:
    /* 0B2B  not	di */
    DI = (uint16_t)~DI;
L0B2D:
    /* 0B2D  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0B2F:
    /* 0B2F  mov	dx,bx */
    DX = BX;
L0B31:
    /* 0B31  not	di */
    DI = (uint16_t)~DI;
L0B33: /* cblt_or_w7 */
    /* 0B33  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0B37:
    /* 0B37  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B39:
    /* 0B39  ror	ax,cl */
    AX = ror16(AX, CL);
L0B3B:
    /* 0B3B  mov	bx,ax */
    BX = AX;
L0B3D:
    /* 0B3D  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B3F:
    /* 0B3F  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B41:
    /* 0B41  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B43:
    /* 0B43  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B45:
    /* 0B45  inc	si */
    SI = (uint16_t)(SI + 1);
L0B46:
    /* 0B46  inc	si */
    SI = (uint16_t)(SI + 1);
L0B47:
    /* 0B47  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B48:
    /* 0B48  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B49:
    /* 0B49  not	di */
    DI = (uint16_t)~DI;
L0B4B:
    /* 0B4B  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0B4D:
    /* 0B4D  mov	dx,bx */
    DX = BX;
L0B4F:
    /* 0B4F  not	di */
    DI = (uint16_t)~DI;
L0B51: /* cblt_or_w6 */
    /* 0B51  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0B55:
    /* 0B55  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B57:
    /* 0B57  ror	ax,cl */
    AX = ror16(AX, CL);
L0B59:
    /* 0B59  mov	bx,ax */
    BX = AX;
L0B5B:
    /* 0B5B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B5D:
    /* 0B5D  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B5F:
    /* 0B5F  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B61:
    /* 0B61  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B63:
    /* 0B63  inc	si */
    SI = (uint16_t)(SI + 1);
L0B64:
    /* 0B64  inc	si */
    SI = (uint16_t)(SI + 1);
L0B65:
    /* 0B65  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B66:
    /* 0B66  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B67:
    /* 0B67  not	di */
    DI = (uint16_t)~DI;
L0B69:
    /* 0B69  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0B6B:
    /* 0B6B  mov	dx,bx */
    DX = BX;
L0B6D:
    /* 0B6D  not	di */
    DI = (uint16_t)~DI;
L0B6F: /* cblt_or_w5 */
    /* 0B6F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0B73:
    /* 0B73  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B75:
    /* 0B75  ror	ax,cl */
    AX = ror16(AX, CL);
L0B77:
    /* 0B77  mov	bx,ax */
    BX = AX;
L0B79:
    /* 0B79  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B7B:
    /* 0B7B  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B7D:
    /* 0B7D  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B7F:
    /* 0B7F  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B81:
    /* 0B81  inc	si */
    SI = (uint16_t)(SI + 1);
L0B82:
    /* 0B82  inc	si */
    SI = (uint16_t)(SI + 1);
L0B83:
    /* 0B83  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B84:
    /* 0B84  inc	bp */
    BP = (uint16_t)(BP + 1);
L0B85:
    /* 0B85  not	di */
    DI = (uint16_t)~DI;
L0B87:
    /* 0B87  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0B89:
    /* 0B89  mov	dx,bx */
    DX = BX;
L0B8B:
    /* 0B8B  not	di */
    DI = (uint16_t)~DI;
L0B8D: /* cblt_or_w4 */
    /* 0B8D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0B91:
    /* 0B91  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B93:
    /* 0B93  ror	ax,cl */
    AX = ror16(AX, CL);
L0B95:
    /* 0B95  mov	bx,ax */
    BX = AX;
L0B97:
    /* 0B97  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0B99:
    /* 0B99  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0B9B:
    /* 0B9B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0B9D:
    /* 0B9D  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0B9F:
    /* 0B9F  inc	si */
    SI = (uint16_t)(SI + 1);
L0BA0:
    /* 0BA0  inc	si */
    SI = (uint16_t)(SI + 1);
L0BA1:
    /* 0BA1  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BA2:
    /* 0BA2  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BA3:
    /* 0BA3  not	di */
    DI = (uint16_t)~DI;
L0BA5:
    /* 0BA5  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0BA7:
    /* 0BA7  mov	dx,bx */
    DX = BX;
L0BA9:
    /* 0BA9  not	di */
    DI = (uint16_t)~DI;
L0BAB: /* cblt_or_w3 */
    /* 0BAB  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0BAF:
    /* 0BAF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BB1:
    /* 0BB1  ror	ax,cl */
    AX = ror16(AX, CL);
L0BB3:
    /* 0BB3  mov	bx,ax */
    BX = AX;
L0BB5:
    /* 0BB5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0BB7:
    /* 0BB7  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0BB9:
    /* 0BB9  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BBB:
    /* 0BBB  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0BBD:
    /* 0BBD  inc	si */
    SI = (uint16_t)(SI + 1);
L0BBE:
    /* 0BBE  inc	si */
    SI = (uint16_t)(SI + 1);
L0BBF:
    /* 0BBF  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BC0:
    /* 0BC0  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BC1:
    /* 0BC1  not	di */
    DI = (uint16_t)~DI;
L0BC3:
    /* 0BC3  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0BC5:
    /* 0BC5  mov	dx,bx */
    DX = BX;
L0BC7:
    /* 0BC7  not	di */
    DI = (uint16_t)~DI;
L0BC9: /* cblt_or_w2 */
    /* 0BC9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0BCD:
    /* 0BCD  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BCF:
    /* 0BCF  ror	ax,cl */
    AX = ror16(AX, CL);
L0BD1:
    /* 0BD1  mov	bx,ax */
    BX = AX;
L0BD3:
    /* 0BD3  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0BD5:
    /* 0BD5  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0BD7:
    /* 0BD7  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BD9:
    /* 0BD9  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0BDB:
    /* 0BDB  inc	si */
    SI = (uint16_t)(SI + 1);
L0BDC:
    /* 0BDC  inc	si */
    SI = (uint16_t)(SI + 1);
L0BDD:
    /* 0BDD  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BDE:
    /* 0BDE  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BDF:
    /* 0BDF  not	di */
    DI = (uint16_t)~DI;
L0BE1:
    /* 0BE1  and	bx,di */
    BX = logic16((uint16_t)(BX & DI));
L0BE3:
    /* 0BE3  mov	dx,bx */
    DX = BX;
L0BE5:
    /* 0BE5  not	di */
    DI = (uint16_t)~DI;
L0BE7: /* cblt_or_w1 */
    /* 0BE7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L0BEB:
    /* 0BEB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BED:
    /* 0BED  ror	ax,cl */
    AX = ror16(AX, CL);
L0BEF:
    /* 0BEF  mov	bx,ax */
    BX = AX;
L0BF1:
    /* 0BF1  and	ax,di */
    AX = (uint16_t)(AX & DI);
L0BF3:
    /* 0BF3  or	ax,dx */
    AX = (uint16_t)(AX | DX);
L0BF5:
    /* 0BF5  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0BF7:
    /* 0BF7  or	[si],ax */
    ww(pDS, SI, (uint16_t)(rw(pDS, SI) | AX));
L0BF9:
    /* 0BF9  inc	si */
    SI = (uint16_t)(SI + 1);
L0BFA:
    /* 0BFA  inc	si */
    SI = (uint16_t)(SI + 1);
L0BFB:
    /* 0BFB  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BFC:
    /* 0BFC  inc	bp */
    BP = (uint16_t)(BP + 1);
L0BFD:
    /* 0BFD  not	di */
    DI = (uint16_t)~DI;
L0BFF:
    /* 0BFF  and	bx,di */
    BX = (uint16_t)(BX & DI);
L0C01:
    /* 0C01  mov	dx,bx */
    DX = BX;
L0C03:
    /* 0C03  not	di */
    DI = (uint16_t)~DI;
L0C05:
    /* 0C05  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L0C09:
    /* 0C09  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L0C0B:
    /* 0C0B  jne	short cblt_or_row_next */
    if (!ZF) goto L0C0F;
L0C0D:
    /* 0C0D  or	[si],dh */
    wb(pDS, SI, logic8((uint8_t)(rb(pDS, SI) | DH)));
L0C0F: /* cblt_or_row_next */
    /* 0C0F  dec	word ptr cs:blt_rows_left */
    ww(CODE_SPRITES, 0x3213, dec16(rw(CODE_SPRITES, 0x3213)));
L0C14:
    /* 0C14  js	short cblt_done */
    if (SF) goto L0C23;
L0C16:
    /* 0C16  add	bp,cs:blt_src_row_step */
    BP = (uint16_t)(BP + rw(CODE_SPRITES, 0x3211));
L0C1B:
    /* 0C1B  add	si,cs:blt_dst_row_step */
    SI = (uint16_t)(SI + rw(CODE_SPRITES, 0x320F));
L0C20:
    /* 0C20  jmp	cblt_or_row */
    goto L089C;
L0C23: /* cblt_done */
    /* 0C23  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* spr_mode_abort: abort (video_mode 4 in every table): text mode 3, print the character in al, int 20h.
       Also reached from _ega_blit (eblt_bad_step, a step that is not 2 or 4) with AH = 1 and AL as it was: the
       character printed is then whatever AL held.
       spr_mode_abort (al = a character): the handler of video mode 4 in every table below, and where _ega_blit
       goes on a step it does not know: text mode 3, prints al through DOS, and ends the program (int 20h). */
L0C24: /* spr_mode_abort */
    /* 0C24  push	ax */
    push16(AX);
L0C25:
    /* 0C25  mov	ax,VID_SET_TEXT_MODE3 */
    AX = 0x3;
L0C28:
    /* 0C28  int	INT_VIDEO */
    asm_int(0x10);
L0C2A:
    /* 0C2A  pop	ax */
    AX = pop16();
L0C2B:
    /* 0C2B  mov	dl,al */
    DL = AL;
L0C2D:
    /* 0C2D  mov	ah,DOS_PRINT_CHAR */
    AH = 0x2;
L0C2F:
    /* 0C2F  int	INT_DOS */
    asm_int(0x21);
L0C31:
    /* 0C31  int	INT_DOS_TERMINATE */
    asm_int(0x20);

    /* ega_rect_show_ret: EGA/VGA rect_show: nothing to do. */
L0C33: /* ega_rect_show_ret */
    /* 0C33  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* ega_bank_fixup (es:di -> sprite bank): EGA/VGA sprite_bank_fixup: as cga_bank_fixup, with _ega_spr_image_fixup on each entry. */
L0C34: /* ega_bank_fixup */
    /* 0C34  mov	ax,es */
    AX = asm_es;
L0C36:
    /* 0C36  mov	bx,es:[di] */
    BX = rw(pES, DI);
L0C39:
    /* 0C39  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0C3B:
    /* 0C3B  ror	bx,1 */
    BX = ror16(BX, 1);
L0C3D:
    /* 0C3D  ror	bx,1 */
    BX = ror16(BX, 1);
L0C3F:
    /* 0C3F  ror	bx,1 */
    BX = ror16(BX, 1);
L0C41:
    /* 0C41  ror	bx,1 */
    BX = ror16(BX, 1);
L0C43:
    /* 0C43  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L0C45:
    /* 0C45  mov	cx,bx */
    CX = BX;
L0C47:
    /* 0C47  mov	bx,es:[di+2] */
    BX = rw(pES, DI + 0x2);
L0C4B:
    /* 0C4B  or	cx,bx */
    CX = logic16((uint16_t)(CX | BX));
L0C4D:
    /* 0C4D  je	short ega_bank_done */
    if (ZF) goto L0C76;
L0C4F:
    /* 0C4F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0C51:
    /* 0C51  mov	cx,bx */
    CX = BX;
L0C53:
    /* 0C53  and	cx,15 */
    CX = (uint16_t)(CX & 0xF);
L0C56:
    /* 0C56  add	cx,800h */
    CX = (uint16_t)(CX + 0x800);
L0C5A:
    /* 0C5A  and	bx,-16 */
    BX = (uint16_t)(BX & 0xFFF0);
L0C5D:
    /* 0C5D  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0C5F:
    /* 0C5F  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0C61:
    /* 0C61  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0C63:
    /* 0C63  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0C65:
    /* 0C65  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L0C67:
    /* 0C67  mov	es:[di+2],ax */
    ww(pES, DI + 0x2, AX);
L0C6B:
    /* 0C6B  mov	es:[di],cx */
    ww(pES, DI, CX);
L0C6E:
    /* 0C6E  call	near ptr _ega_spr_image_fixup */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0C77), 0x0C71)) != 0) return c;
L0C71:
    /* 0C71  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L0C74:
    /* 0C74  jmp	ega_bank_fixup */
    goto L0C34;

    /* the entry with both words 0 ends the bank */
L0C76: /* ega_bank_done */
    /* 0C76  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _ega_spr_image_fixup (called near): reorders the bytes of an image's 8-byte groups in place for the
       video mode in _video_mode (saved in spr_video_mode_save). Its only caller is the EGA/VGA ega_bank_fixup, so the
       video_mode 0 branch (efix_dead_cga_row) is never reached: the CGA driver's fixup cga_bank_fixup does not call it. */
L0C77: /* _ega_spr_image_fixup */
    /* 0C77  push	ds */
    push16(asm_ds);
L0C78:
    /* 0C78  push	di */
    push16(DI);
L0C79:
    /* 0C79  push	si */
    push16(SI);
L0C7A:
    /* 0C7A  push	ax */
    push16(AX);
L0C7B:
    /* 0C7B  push	cx */
    push16(CX);
L0C7C:
    /* 0C7C  mov	ax,word ptr _video_mode */
    AX = rw(pDS, 0x541D);
L0C7F:
    /* 0C7F  mov	cs:spr_video_mode_save,ax */
    ww(CODE_SPRITES, 0xDED, AX);
L0C83:
    /* 0C83  lds	di,es:[di] */
    { uint16_t o_ = rw(pES, (uint16_t)(DI)), s_ = rw(pES, (uint16_t)(DI + 2));
    DI = o_;
    SET_DS(s_); }
L0C86:
    /* 0C86  mov	cx,[di+IMGH_HEIGHT] */
    CX = rw(pDS, DI + 0xFFFE);
L0C89:
    /* 0C89  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L0C8B:
    /* 0C8B  mov	[di+IMGH_HEIGHT],cx */
    ww(pDS, DI + 0xFFFE, CX);
L0C8E:
    /* 0C8E  and	cx,cx */
    CX = logic16((uint16_t)(CX & CX));
L0C90:
    /* 0C90  js	short efix_exit_j */
    if (SF) goto L0C96;
L0C92:
    /* 0C92  je	short efix_exit_j */
    if (ZF) goto L0C96;
L0C94:
    /* 0C94  jmp	short efix_header */
    goto L0C99;

    /* a height of 0 or less: nothing to do */
L0C96: /* efix_exit_j */
    /* 0C96  jmp	efix_exit */
    goto L0DE7;

    /* The header words are stored high byte first in the file: each is byte-swapped in place (height above,
       then width, origin x, origin y, the record count, the format word). A packed or special image
       (IMGF_FORMAT_MASK) is left as it is. */
L0C99: /* efix_header */
    /* 0C99  mov	ax,[di+IMGH_WIDTH] */
    AX = rw(pDS, DI + 0xFFFC);
L0C9C:
    /* 0C9C  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0C9E:
    /* 0C9E  mov	[di+IMGH_WIDTH],ax */
    ww(pDS, DI + 0xFFFC, AX);
L0CA1:
    /* 0CA1  mov	ax,[di+IMGH_ORIGIN_X] */
    AX = rw(pDS, DI + 0xFFFA);
L0CA4:
    /* 0CA4  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0CA6:
    /* 0CA6  mov	[di+IMGH_ORIGIN_X],ax */
    ww(pDS, DI + 0xFFFA, AX);
L0CA9:
    /* 0CA9  mov	ax,[di+IMGH_ORIGIN_Y] */
    AX = rw(pDS, DI + 0xFFF8);
L0CAC:
    /* 0CAC  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0CAE:
    /* 0CAE  mov	[di+IMGH_ORIGIN_Y],ax */
    ww(pDS, DI + 0xFFF8, AX);
L0CB1:
    /* 0CB1  mov	ax,[di+IMGH_REC_COUNT] */
    AX = rw(pDS, DI + 0xFFF4);
L0CB4:
    /* 0CB4  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0CB6:
    /* 0CB6  mov	[di+IMGH_REC_COUNT],ax */
    ww(pDS, DI + 0xFFF4, AX);
L0CB9:
    /* 0CB9  mov	ax,[di+IMGH_FLAGS] */
    AX = rw(pDS, DI + 0xFFF6);
L0CBC:
    /* 0CBC  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L0CBE:
    /* 0CBE  mov	[di+IMGH_FLAGS],ax */
    ww(pDS, DI + 0xFFF6, AX);
L0CC1:
    /* 0CC1  and	al,IMGF_FORMAT_MASK */
    AL = logic8((uint8_t)(AL & 0xC0));
L0CC3:
    /* 0CC3  jne	efix_exit_j */
    if (!ZF) goto L0C96;
L0CC5:
    /* 0CC5  mov	si,di */
    SI = DI;
L0CC7:
    /* 0CC7  mov	ax,cs:spr_video_mode_save */
    AX = rw(CODE_SPRITES, 0xDED);
L0CCB:
    /* 0CCB  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L0CCE:
    /* 0CCE  je $+5 */
    if (ZF) goto L0CD3;
L0CD0:
    /* 0CD0  jmp	efix_row */
    goto L0DAC;
L0CD3: /* efix_dead_cga_row */
    /* 0CD3  mov	ax,[di+IMGH_WIDTH] */
    AX = rw(pDS, DI + 0xFFFC);
L0CD6:
    /* 0CD6  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0CD8:
    /* 0CD8  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0CDA:
    /* 0CDA  mov	dx,ax */
    DX = AX;
L0CDC:
    /* 0CDC  and	dx,dx */
    DX = logic16((uint16_t)(DX & DX));
L0CDE:
    /* 0CDE  js	efix_exit_j */
    if (SF) goto L0C96;
L0CE0:
    /* 0CE0  je	efix_exit_j */
    if (ZF) goto L0C96;
L0CE2: /* efix_dead_cga_group */
    /* 0CE2  mov	al,[si+2] */
    AL = rb(pDS, SI + 0x2);
L0CE5:
    /* 0CE5  mov	ah,[si+1] */
    AH = rb(pDS, SI + 0x1);
L0CE8:
    /* 0CE8  mov	[si+1],al */
    wb(pDS, SI + 0x1, AL);
L0CEB:
    /* 0CEB  mov	al,[si+4] */
    AL = rb(pDS, SI + 0x4);
L0CEE:
    /* 0CEE  mov	[si+4],ah */
    wb(pDS, SI + 0x4, AH);
L0CF1:
    /* 0CF1  mov	[si+2],al */
    wb(pDS, SI + 0x2, AL);
L0CF4:
    /* 0CF4  mov	al,[si+6] */
    AL = rb(pDS, SI + 0x6);
L0CF7:
    /* 0CF7  mov	ah,[si+3] */
    AH = rb(pDS, SI + 0x3);
L0CFA:
    /* 0CFA  mov	[si+3],al */
    wb(pDS, SI + 0x3, AL);
L0CFD:
    /* 0CFD  mov	al,[si+5] */
    AL = rb(pDS, SI + 0x5);
L0D00:
    /* 0D00  mov	[si+5],ah */
    wb(pDS, SI + 0x5, AH);
L0D03:
    /* 0D03  mov	[si+6],al */
    wb(pDS, SI + 0x6, AL);
L0D06:
    /* 0D06  mov	ax,[si] */
    AX = rw(pDS, SI);
L0D08:
    /* 0D08  shl	al,1 */
    AL = shl8(AL, 1);
L0D0A:
    /* 0D0A  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D0C:
    /* 0D0C  shl	ah,1 */
    AH = shl8(AH, 1);
L0D0E:
    /* 0D0E  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D10:
    /* 0D10  shl	al,1 */
    AL = shl8(AL, 1);
L0D12:
    /* 0D12  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D14:
    /* 0D14  shl	ah,1 */
    AH = shl8(AH, 1);
L0D16:
    /* 0D16  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D18:
    /* 0D18  shl	al,1 */
    AL = shl8(AL, 1);
L0D1A:
    /* 0D1A  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D1C:
    /* 0D1C  shl	ah,1 */
    AH = shl8(AH, 1);
L0D1E:
    /* 0D1E  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D20:
    /* 0D20  shl	al,1 */
    AL = shl8(AL, 1);
L0D22:
    /* 0D22  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D24:
    /* 0D24  shl	ah,1 */
    AH = shl8(AH, 1);
L0D26:
    /* 0D26  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D28:
    /* 0D28  shl	al,1 */
    AL = shl8(AL, 1);
L0D2A:
    /* 0D2A  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D2C:
    /* 0D2C  shl	ah,1 */
    AH = shl8(AH, 1);
L0D2E:
    /* 0D2E  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D30:
    /* 0D30  shl	al,1 */
    AL = shl8(AL, 1);
L0D32:
    /* 0D32  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D34:
    /* 0D34  shl	ah,1 */
    AH = shl8(AH, 1);
L0D36:
    /* 0D36  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D38:
    /* 0D38  shl	al,1 */
    AL = shl8(AL, 1);
L0D3A:
    /* 0D3A  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D3C:
    /* 0D3C  shl	ah,1 */
    AH = shl8(AH, 1);
L0D3E:
    /* 0D3E  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D40:
    /* 0D40  shl	al,1 */
    AL = shl8(AL, 1);
L0D42:
    /* 0D42  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D44:
    /* 0D44  shl	ah,1 */
    AH = shl8(AH, 1);
L0D46:
    /* 0D46  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D48:
    /* 0D48  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0D4A:
    /* 0D4A  mov	[si],bx */
    ww(pDS, SI, BX);
L0D4C:
    /* 0D4C  mov	ax,[si+4] */
    AX = rw(pDS, SI + 0x4);
L0D4F:
    /* 0D4F  shl	al,1 */
    AL = shl8(AL, 1);
L0D51:
    /* 0D51  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D53:
    /* 0D53  shl	ah,1 */
    AH = shl8(AH, 1);
L0D55:
    /* 0D55  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D57:
    /* 0D57  shl	al,1 */
    AL = shl8(AL, 1);
L0D59:
    /* 0D59  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D5B:
    /* 0D5B  shl	ah,1 */
    AH = shl8(AH, 1);
L0D5D:
    /* 0D5D  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D5F:
    /* 0D5F  shl	al,1 */
    AL = shl8(AL, 1);
L0D61:
    /* 0D61  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D63:
    /* 0D63  shl	ah,1 */
    AH = shl8(AH, 1);
L0D65:
    /* 0D65  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D67:
    /* 0D67  shl	al,1 */
    AL = shl8(AL, 1);
L0D69:
    /* 0D69  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D6B:
    /* 0D6B  shl	ah,1 */
    AH = shl8(AH, 1);
L0D6D:
    /* 0D6D  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D6F:
    /* 0D6F  shl	al,1 */
    AL = shl8(AL, 1);
L0D71:
    /* 0D71  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D73:
    /* 0D73  shl	ah,1 */
    AH = shl8(AH, 1);
L0D75:
    /* 0D75  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D77:
    /* 0D77  shl	al,1 */
    AL = shl8(AL, 1);
L0D79:
    /* 0D79  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D7B:
    /* 0D7B  shl	ah,1 */
    AH = shl8(AH, 1);
L0D7D:
    /* 0D7D  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D7F:
    /* 0D7F  shl	al,1 */
    AL = shl8(AL, 1);
L0D81:
    /* 0D81  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D83:
    /* 0D83  shl	ah,1 */
    AH = shl8(AH, 1);
L0D85:
    /* 0D85  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D87:
    /* 0D87  shl	al,1 */
    AL = shl8(AL, 1);
L0D89:
    /* 0D89  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D8B:
    /* 0D8B  shl	ah,1 */
    AH = shl8(AH, 1);
L0D8D:
    /* 0D8D  rcl	bx,1 */
    BX = rcl16(BX, 1);
L0D8F:
    /* 0D8F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0D91:
    /* 0D91  mov	[si+4],bx */
    ww(pDS, SI + 0x4, BX);
L0D94:
    /* 0D94  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0D96:
    /* 0D96  mov	[si+2],ax */
    ww(pDS, SI + 0x2, AX);
L0D99:
    /* 0D99  mov	[si+6],ax */
    ww(pDS, SI + 0x6, AX);
L0D9C:
    /* 0D9C  add	si,8 */
    SI = add16(SI, 0x8, 0);
L0D9F:
    /* 0D9F  dec	dx */
    DX = dec16(DX);
L0DA0:
    /* 0DA0  jne	short efix_dead_group_j */
    if (!ZF) goto L0DA6;
L0DA2:
    /* 0DA2  loop	short efix_dead_row_j */
    if (--CX) goto L0DA9;
L0DA4:
    /* 0DA4  jmp	short efix_exit */
    goto L0DE7;
L0DA6: /* efix_dead_group_j */
    /* 0DA6  jmp	efix_dead_cga_group */
    goto L0CE2;
L0DA9: /* efix_dead_row_j */
    /* 0DA9  jmp	efix_dead_cga_row */
    goto L0CD3;

    /* EGA/VGA: for each of the height's rows (cx), width/4 groups of 8 bytes; in each group bytes 1..6 are
       permuted in place (1<-2, 2<-4, 4<-1; 3<-6, 6<-5, 5<-3), bytes 0 and 7 stay. */
L0DAC: /* efix_row */
    /* 0DAC  mov	ax,[di+IMGH_WIDTH] */
    AX = rw(pDS, DI + 0xFFFC);
L0DAF:
    /* 0DAF  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0DB1:
    /* 0DB1  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0DB3:
    /* 0DB3  mov	dx,ax */
    DX = AX;
L0DB5:
    /* 0DB5  and	dx,dx */
    DX = logic16((uint16_t)(DX & DX));
L0DB7:
    /* 0DB7  js	short efix_exit */
    if (SF) goto L0DE7;
L0DB9:
    /* 0DB9  je	short efix_exit */
    if (ZF) goto L0DE7;
L0DBB: /* efix_group */
    /* 0DBB  mov	al,[si+2] */
    AL = rb(pDS, SI + 0x2);
L0DBE:
    /* 0DBE  mov	ah,[si+1] */
    AH = rb(pDS, SI + 0x1);
L0DC1:
    /* 0DC1  mov	[si+1],al */
    wb(pDS, SI + 0x1, AL);
L0DC4:
    /* 0DC4  mov	al,[si+4] */
    AL = rb(pDS, SI + 0x4);
L0DC7:
    /* 0DC7  mov	[si+4],ah */
    wb(pDS, SI + 0x4, AH);
L0DCA:
    /* 0DCA  mov	[si+2],al */
    wb(pDS, SI + 0x2, AL);
L0DCD:
    /* 0DCD  mov	al,[si+6] */
    AL = rb(pDS, SI + 0x6);
L0DD0:
    /* 0DD0  mov	ah,[si+3] */
    AH = rb(pDS, SI + 0x3);
L0DD3:
    /* 0DD3  mov	[si+3],al */
    wb(pDS, SI + 0x3, AL);
L0DD6:
    /* 0DD6  mov	al,[si+5] */
    AL = rb(pDS, SI + 0x5);
L0DD9:
    /* 0DD9  mov	[si+5],ah */
    wb(pDS, SI + 0x5, AH);
L0DDC:
    /* 0DDC  mov	[si+6],al */
    wb(pDS, SI + 0x6, AL);
L0DDF:
    /* 0DDF  add	si,8 */
    SI = add16(SI, 0x8, 0);
L0DE2:
    /* 0DE2  dec	dx */
    DX = dec16(DX);
L0DE3:
    /* 0DE3  jne	efix_group */
    if (!ZF) goto L0DBB;
L0DE5:
    /* 0DE5  loop	efix_row */
    if (--CX) goto L0DAC;

    /* restore and return */
L0DE7: /* efix_exit */
    /* 0DE7  pop	cx */
    CX = pop16();
L0DE8:
    /* 0DE8  pop	ax */
    AX = pop16();
L0DE9:
    /* 0DE9  pop	si */
    SI = pop16();
L0DEA:
    /* 0DEA  pop	di */
    DI = pop16();
L0DEB:
    /* 0DEB  pop	ds */
    SET_DS(pop16());
L0DEC:
    /* 0DEC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* ega_clip_rect_set: EGA/VGA clip_rect_set (left, top, right, bottom at [bp+4..0Ah]).
       stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
       them. This is the live handler: left, top, right, bottom. */
L0DEF: /* ega_clip_rect_set */
    /* 0DEF  mov	ax,[bp+a_left] */
    AX = rw(pSS, BP + 0x4);
L0DF2:
    /* 0DF2  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0DF4:
    /* 0DF4  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0DF6:
    /* 0DF6  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0DF8:
    /* 0DF8  and	ax,0FFFEh */
    AX = (uint16_t)(AX & 0xFFFE);
L0DFB:
    /* 0DFB  mov	word ptr _clip_left,ax */
    ww(pDS, 0x680D, AX);
L0DFE:
    /* 0DFE  mov	dx,[bp+a_right] */
    DX = rw(pSS, BP + 0x8);
L0E01:
    /* 0E01  inc	dx */
    DX = (uint16_t)(DX + 1);
L0E02:
    /* 0E02  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L0E04:
    /* 0E04  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L0E06:
    /* 0E06  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L0E08:
    /* 0E08  and	dx,-2 */
    DX = (uint16_t)(DX & 0xFFFE);
L0E0B:
    /* 0E0B  mov	word ptr _clip_x2_or_w,dx */
    ww(pDS, 0x680F, DX);
L0E0F:
    /* 0E0F  sub	dx,ax */
    DX = (uint16_t)(DX - AX);
L0E11:
    /* 0E11  mov	word ptr _clip_w_or_x2,dx */
    ww(pDS, 0x6815, DX);
L0E15:
    /* 0E15  mov	ax,[bp+a_top] */
    AX = rw(pSS, BP + 0x6);
L0E18:
    /* 0E18  mov	word ptr _clip_top,ax */
    ww(pDS, 0x6811, AX);
L0E1B:
    /* 0E1B  mov	dx,[bp+a_bottom] */
    DX = rw(pSS, BP + 0xA);
L0E1E:
    /* 0E1E  mov	word ptr _clip_y2_or_h,dx */
    ww(pDS, 0x6813, DX);
L0E22:
    /* 0E22  sub	dx,ax */
    DX = sub16(DX, AX, 0);
L0E24:
    /* 0E24  mov	word ptr _clip_h_or_y2,dx */
    ww(pDS, 0x6817, DX);
L0E28:
    /* 0E28  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* ega_list_draw: EGA/VGA sprite_list_draw (list pointer at [bp+4]).
       stack argument of sprite_list_draw */
L0E29: /* ega_list_draw */
    /* 0E29  les	bx,[bp+a_list] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    BX = o_;
    SET_ES(s_); }
L0E2C:
    /* 0E2C  or	bx,bx */
    BX = logic16((uint16_t)(BX | BX));
L0E2E:
    /* 0E2E  je	short ega_list_draw_ret */
    if (ZF) goto L0E33;
L0E30:
    /* 0E30  call	near ptr _ega_spr_list_set */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0E34), 0x0E33)) != 0) return c;

    /* a null list pointer: nothing */
L0E33: /* ega_list_draw_ret */
    /* 0E33  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _ega_spr_list_set (called near, es:bx = object list): the 16-colour twin of _cga_spr_list_set. */
L0E34: /* _ega_spr_list_set */
    /* 0E34  mov	word ptr _sprite_list,bx */
    ww(pDS, 0x6809, BX);
L0E38:
    /* 0E38  mov	si,es */
    SI = asm_es;
L0E3A:
    /* 0E3A  mov	word ptr _sprite_list_seg,si */
    ww(pDS, 0x680B, SI);
L0E3E:
    /* 0E3E  mov	ax,bx */
    AX = BX;
L0E40:
    /* 0E40  or	ax,si */
    AX = logic16((uint16_t)(AX | SI));
L0E42:
    /* 0E42  je	short ega_list_set_ret */
    if (ZF) goto L0E47;
L0E44:
    /* 0E44  call	near ptr _ega_spr_list_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0E48), 0x0E47)) != 0) return c;

    /* null: nothing */
L0E47: /* ega_list_set_ret */
    /* 0E47  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _ega_spr_list_draw (called near): walks the object list at _sprite_list and clips each against the view. */
L0E48: /* _ega_spr_list_draw */
    /* 0E48  les	bx,_sprite_list */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x6809)), s_ = rw(pDS, (uint16_t)(0x6809 + 2));
    BX = o_;
    SET_ES(s_); }

    /* The list is far pointers to sprite objects, ended by a null pointer. es:bx = the list entry, es:di =
       the object (the list's es is kept on the stack while an object is handled). */
L0E4C: /* ega_walk_obj */
    /* 0E4C  push	es */
    push16(asm_es);
L0E4D:
    /* 0E4D  les	di,es:[bx] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX)), s_ = rw(pES, (uint16_t)(BX + 2));
    DI = o_;
    SET_ES(s_); }
L0E50:
    /* 0E50  mov	ax,es */
    AX = asm_es;
L0E52:
    /* 0E52  or	ax,di */
    AX = logic16((uint16_t)(AX | DI));
L0E54:
    /* 0E54  je	short ega_walk_end_j */
    if (ZF) goto L0E59;
L0E56:
    /* 0E56  push	bx */
    push16(BX);
L0E57:
    /* 0E57  jmp	short ega_walk_test */
    goto L0E5F;

    /* jump islands: the conditional jumps below are out of short range */
L0E59: /* ega_walk_end_j */
    /* 0E59  jmp	ega_walk_done */
    goto L0EFF;
L0E5C: /* ega_walk_next_j */
    /* 0E5C  jmp	ega_walk_next */
    goto L0EF7;

    /* Skip an object without SPRF_DRAW. Left edge: x - origin x, or for a flipped object x - 4 * width +
       origin x (width counts 4 pixels a unit here). */
L0E5F: /* ega_walk_test */
    /* 0E5F  mov	al,es:[di+SPR_FLAGS] */
    AL = rb(pES, DI + 0xA);
L0E63:
    /* 0E63  test	al,SPRF_DRAW */
    logic8((uint8_t)(AL & 0x80));
L0E65:
    /* 0E65  je	ega_walk_next_j */
    if (ZF) goto L0E5C;
L0E67:
    /* 0E67  mov	ax,es:[di+SPR_X] */
    AX = rw(pES, DI);
L0E6A:
    /* 0E6A  test	byte ptr es:[di+SPR_FLAGS],SPRF_FLIP */
    logic8((uint8_t)(rb(pES, DI + 0xA) & 0x20));
L0E6F:
    /* 0E6F  je	short ega_walk_x_noflip */
    if (ZF) goto L0E81;
L0E71:
    /* 0E71  mov	bx,es:[di+SPR_WIDTH] */
    BX = rw(pES, DI + 0x10);
L0E75:
    /* 0E75  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0E77:
    /* 0E77  shl	bx,1 */
    BX = (uint16_t)(BX << 1);
L0E79:
    /* 0E79  sub	ax,bx */
    AX = (uint16_t)(AX - BX);
L0E7B:
    /* 0E7B  add	ax,es:[di+SPR_ORIGIN_X] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x14));
L0E7F:
    /* 0E7F  jmp	short ega_walk_x_snap */
    goto L0E85;
L0E81: /* ega_walk_x_noflip */
    /* 0E81  sub	ax,es:[di+SPR_ORIGIN_X] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x14));

    /* flag bit 0: snap the left edge to the nearest multiple of 8 pixels */
L0E85: /* ega_walk_x_snap */
    /* 0E85  test	byte ptr es:[di+SPR_FLAGS],1 */
    logic8((uint8_t)(rb(pES, DI + 0xA) & 0x1));
L0E8A:
    /* 0E8A  je	short ega_walk_cull */
    if (ZF) goto L0E92;
L0E8C:
    /* 0E8C  add	ax,4 */
    AX = (uint16_t)(AX + 0x4);
L0E8F:
    /* 0E8F  and	ax,0FFF8h */
    AX = (uint16_t)(AX & 0xFFF8);

    /* The shift within the byte (x & 7) goes to blt_x_shift, the byte column (x / 8) to _spr_col, the top row
       (y - origin y) to _spr_row. Then the object is skipped if it is wholly outside: top at or below
       _clip_y2_or_h, left at or right of _clip_x2_or_w, right edge (column + width/2) negative or left of
       _clip_left, bottom row (row + height) negative or above _clip_top. Otherwise _ega_spr_draw. */
L0E92: /* ega_walk_cull */
    /* 0E92  mov	bx,ax */
    BX = AX;
L0E94:
    /* 0E94  and	bx,7 */
    BX = (uint16_t)(BX & 0x7);
L0E97:
    /* 0E97  mov	cs:blt_x_shift,bl */
    wb(CODE_SPRITES, 0x3216, BL);
L0E9C:
    /* 0E9C  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L0E9E:
    /* 0E9E  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L0EA0:
    /* 0EA0  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L0EA2:
    /* 0EA2  mov	_spr_col,ax */
    ww(pDS, 0x6821, AX);
L0EA5:
    /* 0EA5  mov	ax,es:[di+SPR_Y] */
    AX = rw(pES, DI + 0x2);
L0EA9:
    /* 0EA9  sub	ax,es:[di+SPR_ORIGIN_Y] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x16));
L0EAD:
    /* 0EAD  mov	_spr_row,ax */
    ww(pDS, 0x6823, AX);
L0EB0:
    /* 0EB0  mov	dx,_clip_y2_or_h */
    DX = rw(pDS, 0x6813);
L0EB4:
    /* 0EB4  mov	ax,_spr_row */
    AX = rw(pDS, 0x6823);
L0EB7:
    /* 0EB7  cmp	dx,ax */
    sub16(DX, AX, 0);
L0EB9:
    /* 0EB9  jle	ega_walk_next_j */
    if (ZF || SF != OF) goto L0E5C;
L0EBB:
    /* 0EBB  mov	dx,_clip_x2_or_w */
    DX = rw(pDS, 0x680F);
L0EBF:
    /* 0EBF  mov	ax,_spr_col */
    AX = rw(pDS, 0x6821);
L0EC2:
    /* 0EC2  cmp	dx,ax */
    sub16(DX, AX, 0);
L0EC4:
    /* 0EC4  jle	ega_walk_next_j */
    if (ZF || SF != OF) goto L0E5C;
L0EC6:
    /* 0EC6  mov	dx,ax */
    DX = AX;
L0EC8:
    /* 0EC8  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L0ECC:
    /* 0ECC  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0ECE:
    /* 0ECE  add	dx,ax */
    DX = add16(DX, AX, 0);
L0ED0:
    /* 0ED0  js	ega_walk_next_j */
    if (SF) goto L0E5C;
L0ED2:
    /* 0ED2  mov	ax,_clip_left */
    AX = rw(pDS, 0x680D);
L0ED5:
    /* 0ED5  cmp	dx,ax */
    sub16(DX, AX, 0);
L0ED7:
    /* 0ED7  jl	ega_walk_next_j */
    if (SF != OF) goto L0E5C;
L0ED9:
    /* 0ED9  mov	ax,_spr_row */
    AX = rw(pDS, 0x6823);
L0EDC:
    /* 0EDC  mov	dx,ax */
    DX = AX;
L0EDE:
    /* 0EDE  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L0EE2:
    /* 0EE2  add	dx,ax */
    DX = add16(DX, AX, 0);
L0EE4:
    /* 0EE4  js	short ega_walk_next */
    if (SF) goto L0EF7;
L0EE6:
    /* 0EE6  mov	ax,_clip_top */
    AX = rw(pDS, 0x6811);
L0EE9:
    /* 0EE9  cmp	dx,ax */
    sub16(DX, AX, 0);
L0EEB:
    /* 0EEB  jl	short ega_walk_next */
    if (SF != OF) goto L0EF7;
L0EED:
    /* 0EED  push	bx */
    push16(BX);
L0EEE:
    /* 0EEE  push	di */
    push16(DI);
L0EEF:
    /* 0EEF  call	near ptr _ega_spr_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x103D), 0x0EF2)) != 0) return c;
L0EF2:
    /* 0EF2  pop	di */
    DI = pop16();
L0EF3:
    /* 0EF3  pop	bx */
    BX = pop16();
L0EF4:
    /* 0EF4  jmp	ega_walk_next_j */
    goto L0E5C;

    /* next list entry (4 bytes) */
L0EF7: /* ega_walk_next */
    /* 0EF7  pop	bx */
    BX = pop16();
L0EF8:
    /* 0EF8  pop	es */
    SET_ES(pop16());
L0EF9:
    /* 0EF9  add	bx,4 */
    BX = (uint16_t)(BX + 0x4);
L0EFC:
    /* 0EFC  jmp	ega_walk_obj */
    goto L0E4C;

    /* the null entry: drop the saved es and return */
L0EFF: /* ega_walk_done */
    /* 0EFF  pop	es */
    SET_ES(pop16());
L0F00:
    /* 0F00  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0F01:
    /* 0F01  test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW */
    logic8((uint8_t)(rb(pES, DI + 0xA) & 0x80));
L0F06:
    /* 0F06  jne	short ega_dead_cull_test */
    if (!ZF) goto L0F0B;
L0F08: /* ega_dead_cull_out_j */
    /* 0F08  jmp	ega_clip_reject */
    goto L0F9E;
L0F0B: /* ega_dead_cull_test */
    /* 0F0B  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L0F0F:
    /* 0F0F  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0F11:
    /* 0F11  add	ax,_spr_col */
    AX = add16(AX, rw(pDS, 0x6821), 0);
L0F15:
    /* 0F15  js	ega_dead_cull_out_j */
    if (SF) goto L0F08;
L0F17:
    /* 0F17  cmp	ax,_clip_left */
    sub16(AX, rw(pDS, 0x680D), 0);
L0F1B:
    /* 0F1B  jle	ega_dead_cull_out_j */
    if (ZF || SF != OF) goto L0F08;
L0F1D:
    /* 0F1D  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L0F21:
    /* 0F21  cmp	ax,SPR_ROWS_LIMIT */
    sub16(AX, 0x64, 0);
L0F24:
    /* 0F24  jge	ega_dead_cull_out_j */
    if (SF == OF) goto L0F08;
L0F26:
    /* 0F26  add	ax,_spr_row */
    AX = add16(AX, rw(pDS, 0x6823), 0);
L0F2A:
    /* 0F2A  js	ega_clip_reject */
    if (SF) goto L0F9E;
L0F2C:
    /* 0F2C  nop */
    ;
L0F2D:
    /* 0F2D  nop */
    ;
L0F2E:
    /* 0F2E  nop */
    ;
L0F2F:
    /* 0F2F  cmp	ax,_clip_top */
    sub16(AX, rw(pDS, 0x6811), 0);
L0F33:
    /* 0F33  jle	ega_clip_reject */
    if (ZF || SF != OF) goto L0F9E;
L0F35:
    /* 0F35  nop */
    ;
L0F36:
    /* 0F36  nop */
    ;
L0F37:
    /* 0F37  nop */
    ;
L0F38:
    /* 0F38  mov	ax,_clip_x2_or_w */
    AX = rw(pDS, 0x680F);
L0F3B:
    /* 0F3B  cmp	ax,_spr_col */
    sub16(AX, rw(pDS, 0x6821), 0);
L0F3F:
    /* 0F3F  jle	short ega_clip_reject */
    if (ZF || SF != OF) goto L0F9E;
L0F41:
    /* 0F41  mov	ax,_clip_top */
    AX = rw(pDS, 0x6811);
L0F44:
    /* 0F44  add	ax,_clip_y2_or_h */
    AX = add16(AX, rw(pDS, 0x6813), 0);
L0F48:
    /* 0F48  js	short ega_clip_reject */
    if (SF) goto L0F9E;
L0F4A:
    /* 0F4A  cmp	ax,_spr_row */
    sub16(AX, rw(pDS, 0x6823), 0);
L0F4E:
    /* 0F4E  jle	short ega_clip_reject */
    if (ZF || SF != OF) goto L0F9E;

    /* _ega_spr_clip (called near): the 16-colour twin of _cga_spr_clip (clip window). */
L0F50: /* _ega_spr_clip */
    /* 0F50  mov	byte ptr _blit_clip_flags,0 */
    wb(pDS, 0x683C, 0x0);
L0F55:
    /* 0F55  mov	word ptr _spr_dst_col,0 */
    ww(pDS, 0x6819, 0x0);
L0F5B:
    /* 0F5B  mov	ax,word ptr _clip_left */
    AX = rw(pDS, 0x680D);
L0F5E:
    /* 0F5E  sub	ax,word ptr _spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L0F62:
    /* 0F62  jns	short ega_clip_skipc_set */
    if (!SF) goto L0F6B;
L0F64:
    /* 0F64  neg	ax */
    AX = (uint16_t)-AX;
L0F66:
    /* 0F66  mov	word ptr _spr_dst_col,ax */
    ww(pDS, 0x6819, AX);
L0F69:
    /* 0F69  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);

    /* _spr_skip_cols = columns left of the clip (0 if none; then _spr_dst_col = the distance into the clip) */
L0F6B: /* ega_clip_skipc_set */
    /* 0F6B  mov	word ptr _spr_skip_cols,ax */
    ww(pDS, 0x681F, AX);
L0F6E:
    /* 0F6E  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L0F70:
    /* 0F70  je	short ega_clip_right */
    if (ZF) goto L0F77;
L0F72:
    /* 0F72  or	byte ptr _blit_clip_flags,2 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x2));

    /* does the right edge (column + width/2 + 1: one more byte for the shifted bits) pass _clip_x2_or_w? */
L0F77: /* ega_clip_right */
    /* 0F77  mov	ax,word ptr _clip_x2_or_w */
    AX = rw(pDS, 0x680F);
L0F7A:
    /* 0F7A  sub	ax,word ptr _spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L0F7E:
    /* 0F7E  js	short ega_clip_right_cut */
    if (SF) goto L0FA1;
L0F80:
    /* 0F80  mov	bx,es:[di+SPR_WIDTH] */
    BX = rw(pES, DI + 0x10);
L0F84:
    /* 0F84  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L0F86:
    /* 0F86  inc	bx */
    BX = (uint16_t)(BX + 1);
L0F87:
    /* 0F87  sub	ax,bx */
    AX = sub16(AX, BX, 0);
L0F89:
    /* 0F89  js	short ega_clip_right_cut */
    if (SF) goto L0FA1;
L0F8B:
    /* 0F8B  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L0F8F:
    /* 0F8F  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L0F91:
    /* 0F91  sub	ax,word ptr _spr_skip_cols */
    AX = sub16(AX, rw(pDS, 0x681F), 0);
L0F95:
    /* 0F95  jns	short ega_clip_width_pos */
    if (!SF) goto L0F99;
L0F97:
    /* 0F97  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);

    /* no cut at the right: the width is width/2 - skipped columns */
L0F99: /* ega_clip_width_pos */
    /* 0F99  mov	word ptr _blit_width,ax */
    ww(pDS, 0x6835, AX);
L0F9C:
    /* 0F9C  jmp	short ega_clip_width_set */
    goto L0FB3;

    /* ax = 0: nothing to draw */
L0F9E: /* ega_clip_reject */
    /* 0F9E  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L0FA0:
    /* 0FA0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* cut at the right: the width is _clip_x2_or_w - column - skipped columns */
L0FA1: /* ega_clip_right_cut */
    /* 0FA1  mov	ax,word ptr _spr_skip_cols */
    AX = rw(pDS, 0x681F);
L0FA4:
    /* 0FA4  neg	ax */
    AX = (uint16_t)-AX;
L0FA6:
    /* 0FA6  add	ax,word ptr _clip_x2_or_w */
    AX = (uint16_t)(AX + rw(pDS, 0x680F));
L0FAA:
    /* 0FAA  sub	ax,word ptr _spr_col */
    AX = (uint16_t)(AX - rw(pDS, 0x6821));
L0FAE:
    /* 0FAE  or	byte ptr _blit_clip_flags,1 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x1));

    /* the same for the rows: _spr_skip_rows = rows above the clip, else _spr_dst_row = rows into it */
L0FB3: /* ega_clip_width_set */
    /* 0FB3  mov	word ptr _blit_width,ax */
    ww(pDS, 0x6835, AX);
L0FB6:
    /* 0FB6  mov	word ptr _spr_dst_row,0 */
    ww(pDS, 0x681B, 0x0);
L0FBC:
    /* 0FBC  mov	ax,word ptr _clip_top */
    AX = rw(pDS, 0x6811);
L0FBF:
    /* 0FBF  sub	ax,word ptr _spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L0FC3:
    /* 0FC3  jns	short ega_clip_skipr_set */
    if (!SF) goto L0FCC;
L0FC5:
    /* 0FC5  neg	ax */
    AX = (uint16_t)-AX;
L0FC7:
    /* 0FC7  mov	word ptr _spr_dst_row,ax */
    ww(pDS, 0x681B, AX);
L0FCA:
    /* 0FCA  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L0FCC: /* ega_clip_skipr_set */
    /* 0FCC  mov	word ptr _spr_skip_rows,ax */
    ww(pDS, 0x681D, AX);
L0FCF:
    /* 0FCF  mov	ax,word ptr _clip_top */
    AX = rw(pDS, 0x6811);
L0FD2:
    /* 0FD2  add	ax,word ptr _clip_h_or_y2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6817));
L0FD6:
    /* 0FD6  sub	ax,word ptr _spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L0FDA:
    /* 0FDA  js	short ega_clip_bottom_cut */
    if (SF) goto L0FED;
L0FDC:
    /* 0FDC  sub	ax,es:[di+SPR_HEIGHT] */
    AX = sub16(AX, rw(pES, DI + 0x12), 0);
L0FE0:
    /* 0FE0  js	short ega_clip_bottom_cut */
    if (SF) goto L0FED;
L0FE2:
    /* 0FE2  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L0FE5:
    /* 0FE5  neg	ax */
    AX = (uint16_t)-AX;
L0FE7:
    /* 0FE7  add	ax,es:[di+SPR_HEIGHT] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x12));
L0FEB:
    /* 0FEB  jmp	short ega_clip_rows_set */
    goto L0FFE;

    /* cut at the bottom: rows = top + _clip_h_or_y2 - row - skipped rows */
L0FED: /* ega_clip_bottom_cut */
    /* 0FED  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L0FF0:
    /* 0FF0  neg	ax */
    AX = (uint16_t)-AX;
L0FF2:
    /* 0FF2  add	ax,word ptr _clip_top */
    AX = (uint16_t)(AX + rw(pDS, 0x6811));
L0FF6:
    /* 0FF6  add	ax,word ptr _clip_h_or_y2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6817));
L0FFA:
    /* 0FFA  sub	ax,word ptr _spr_row */
    AX = (uint16_t)(AX - rw(pDS, 0x6823));

    /* destination offset = (_spr_dst_row + _clip_top) * 40 + page base + _spr_dst_col + _clip_left */
L0FFE: /* ega_clip_rows_set */
    /* 0FFE  mov	word ptr _blit_rows,ax */
    ww(pDS, 0x6837, AX);
L1001:
    /* 1001  mov	ax,word ptr _spr_dst_row */
    AX = rw(pDS, 0x681B);
L1004:
    /* 1004  add	ax,word ptr _clip_top */
    AX = (uint16_t)(AX + rw(pDS, 0x6811));
L1008:
    /* 1008  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L100A:
    /* 100A  je	short ega_clip_dst_off */
    if (ZF) goto L1010;
L100C:
    /* 100C  mov	bl,EGA_ROW_BYTES */
    BL = 0x28;
L100E:
    /* 100E  mul	bl */
    mul8(BL);

    /* add the page base and the columns; then reject an empty or negative width or row count, and 100
       rows or more (SPR_ROWS_LIMIT) */
L1010: /* ega_clip_dst_off */
    /* 1010  add	ax,word ptr _draw_base_off */
    AX = (uint16_t)(AX + rw(pDS, 0x56E2));
L1014:
    /* 1014  add	ax,word ptr _spr_dst_col */
    AX = (uint16_t)(AX + rw(pDS, 0x6819));
L1018:
    /* 1018  add	ax,word ptr _clip_left */
    AX = (uint16_t)(AX + rw(pDS, 0x680D));
L101C:
    /* 101C  mov	word ptr _spr_dst_off,ax */
    ww(pDS, 0x56E8, AX);
L101F:
    /* 101F  mov	ax,word ptr _blit_width */
    AX = rw(pDS, 0x6835);
L1022:
    /* 1022  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L1024:
    /* 1024  je	short ega_clip_reject_j */
    if (ZF) goto L103A;
L1026:
    /* 1026  js	short ega_clip_reject_j */
    if (SF) goto L103A;
L1028:
    /* 1028  mov	ax,word ptr _blit_rows */
    AX = rw(pDS, 0x6837);
L102B:
    /* 102B  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L102D:
    /* 102D  je	short ega_clip_reject_j */
    if (ZF) goto L103A;
L102F:
    /* 102F  js	short ega_clip_reject_j */
    if (SF) goto L103A;
L1031:
    /* 1031  cmp	ax,SPR_ROWS_LIMIT */
    sub16(AX, 0x64, 0);
L1034:
    /* 1034  jge	short ega_clip_reject_j */
    if (SF == OF) goto L103A;
L1036:
    /* 1036  or	ax,1 */
    AX = logic16((uint16_t)(AX | 0x1));
L1039:
    /* 1039  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L103A: /* ega_clip_reject_j */
    /* 103A  jmp	ega_clip_reject */
    goto L0F9E;

    /* _ega_spr_draw (called near): sets up the blit descriptor at _blit_desc and calls _ega_blit. */
L103D: /* _ega_spr_draw */
    /* 103D  call	near ptr _ega_spr_clip */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x0F50), 0x1040)) != 0) return c;
L1040:
    /* 1040  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L1043:
    /* 1043  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L1045:
    /* 1045  je	short ega_draw_src_off */
    if (ZF) goto L104F;
L1047:
    /* 1047  mov	bl,byte ptr es:[di+SPR_WIDTH] */
    BL = rb(pES, DI + 0x10);
L104B:
    /* 104B  add	bl,bl */
    BL = (uint8_t)(BL + BL);
L104D:
    /* 104D  mul	bl */
    mul8(BL);
L104F: /* ega_draw_src_off */
    /* 104F  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L1053:
    /* 1053  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L1057:
    /* 1057  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L105B:
    /* 105B  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L105F:
    /* 105F  mov	word ptr _spr_src_off,ax */
    ww(pDS, 0x56E6, AX);
L1062:
    /* 1062  mov	ax,word ptr _blit_width */
    AX = rw(pDS, 0x6835);
L1065:
    /* 1065  mov	dx,es:[di+SPR_WIDTH] */
    DX = rw(pES, DI + 0x10);
L1069:
    /* 1069  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L106B:
    /* 106B  mov	cl,EGA_ROW_BYTES */
    CL = 0x28;
L106D:
    /* 106D  sub	cl,al */
    CL = (uint8_t)(CL - AL);
L106F:
    /* 106F  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L1071:
    /* 1071  mov	dh,ch */
    DH = CH;
L1073:
    /* 1073  mov	byte ptr _blit_mode,0 */
    wb(pDS, 0x683A, 0x0);
L1078:
    /* 1078  jmp	short ega_draw_desc */
    goto L10A6;
L107A:
    /* 107A  mov	ax,word ptr _spr_skip_rows */
    AX = rw(pDS, 0x681D);
L107D:
    /* 107D  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L107F:
    /* 107F  je	short ega_dead_m1_src_off */
    if (ZF) goto L1087;
L1081:
    /* 1081  mov	bl,byte ptr es:[di+SPR_WIDTH] */
    BL = rb(pES, DI + 0x10);
L1085:
    /* 1085  mul	bl */
    mul8(BL);
L1087: /* ega_dead_m1_src_off */
    /* 1087  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L108B:
    /* 108B  add	ax,word ptr _spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L108F:
    /* 108F  mov	word ptr _spr_src_off,ax */
    ww(pDS, 0x56E6, AX);
L1092:
    /* 1092  mov	ax,word ptr _blit_width */
    AX = rw(pDS, 0x6835);
L1095:
    /* 1095  mov	dx,es:[di+SPR_WIDTH] */
    DX = rw(pES, DI + 0x10);
L1099:
    /* 1099  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L109B:
    /* 109B  mov	cl,EGA_ROW_BYTES */
    CL = 0x28;
L109D:
    /* 109D  sub	cl,al */
    CL = (uint8_t)(CL - AL);
L109F:
    /* 109F  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L10A1:
    /* 10A1  mov	byte ptr _blit_mode,1 */
    wb(pDS, 0x683A, 0x1);

    /* Fill the descriptor: shift, source = image + offset, destination = page + _spr_dst_off, destination
       stride 40, source stride = width/2 (dx), and draw. */
L10A6: /* ega_draw_desc */
    /* 10A6  push	es */
    push16(asm_es);
L10A7:
    /* 10A7  push	di */
    push16(DI);
L10A8:
    /* 10A8  mov	al,cs:blt_x_shift */
    AL = rb(CODE_SPRITES, 0x3216);
L10AC:
    /* 10AC  mov	byte ptr _blit_shift,al */
    wb(pDS, 0x683B, AL);
L10AF:
    /* 10AF  les	bp,es:[di+SPR_IMAGE] */
    { uint16_t o_ = rw(pES, (uint16_t)(DI + 0xC)), s_ = rw(pES, (uint16_t)(DI + 0xC + 2));
    BP = o_;
    SET_ES(s_); }
L10B3:
    /* 10B3  add	bp,word ptr _spr_src_off */
    BP = (uint16_t)(BP + rw(pDS, 0x56E6));
L10B7:
    /* 10B7  mov	word ptr _blit_desc,bp */
    ww(pDS, 0x6825, BP);
L10BB:
    /* 10BB  mov	ax,es */
    AX = asm_es;
L10BD:
    /* 10BD  mov	word ptr _blit_src_seg,ax */
    ww(pDS, 0x6827, AX);
L10C0:
    /* 10C0  mov	si,word ptr _spr_dst_off */
    SI = rw(pDS, 0x56E8);
L10C4:
    /* 10C4  mov	word ptr _blit_dst_off,si */
    ww(pDS, 0x682D, SI);
L10C8:
    /* 10C8  mov	ax,word ptr _draw_base_seg */
    AX = rw(pDS, 0x56E4);
L10CB:
    /* 10CB  mov	word ptr _blit_dst_seg,ax */
    ww(pDS, 0x682F, AX);
L10CE:
    /* 10CE  mov	word ptr _blit_dst_stride,EGA_ROW_BYTES */
    ww(pDS, 0x6833, 0x28);
L10D4:
    /* 10D4  mov	word ptr _blit_src_stride,dx */
    ww(pDS, 0x6831, DX);
L10D8:
    /* 10D8  mov	si,offset _blit_desc */
    SI = 0x6825;
L10DB:
    /* 10DB  call	near ptr _ega_blit */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x10E1), 0x10DE)) != 0) return c;
L10DE:
    /* 10DE  pop	di */
    DI = pop16();
L10DF:
    /* 10DF  pop	es */
    SET_ES(pop16());
L10E0:
    /* 10E0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _ega_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): EGA planar blit; programs the
       graphics controller, picks a row handler from eblt_step_modes by mode, patches eblt_handler_patch and
       the plane pattern words below, then runs the row handlers (eblt_col_40 on). */
L10E1: /* _ega_blit */
    /* 10E1  push	ds */
    push16(asm_ds);
L10E2:
    /* 10E2  mov	al,[si+BLITD_CLIP_FLAGS] */
    AL = rb(pDS, SI + 0x17);
L10E5:
    /* 10E5  mov	cs:blt_clip_bits,al */
    wb(CODE_SPRITES, 0x3215, AL);
L10E9:
    /* 10E9  mov	al,[si+BLITD_SHIFT] */
    AL = rb(pDS, SI + 0x16);
L10EC:
    /* 10EC  mov	cs:blt_x_shift,al */
    wb(CODE_SPRITES, 0x3216, AL);
L10F0:
    /* 10F0  mov	ax,[si+BLITD_ROWS] */
    AX = rw(pDS, SI + 0x12);
L10F3:
    /* 10F3  dec	ax */
    AX = dec16(AX);
L10F4:
    /* 10F4  mov	cs:blt_rows_left,ax */
    ww(CODE_SPRITES, 0x3213, AX);
L10F8:
    /* 10F8  jns $+5 */
    if (!SF) goto L10FD;
L10FA:
    /* 10FA  jmp	eblt_done */
    goto L2139;

    /* (a row count of 0 or less: return at once) */
L10FD: /* eblt_setup */
    /* 10FD  mov	bx,[si+BLITD_WIDTH] */
    BX = rw(pDS, SI + 0x10);
L1100:
    /* 1100  mov	ax,[si+BLITD_DST_STRIDE] */
    AX = rw(pDS, SI + 0xE);
L1103:
    /* 1103  sub	ax,bx */
    AX = (uint16_t)(AX - BX);
L1105:
    /* 1105  mov	cs:blt_dst_row_step,ax */
    ww(CODE_SPRITES, 0x320F, AX);
L1109:
    /* 1109  mov	cx,[si+BLITD_SRC_STRIDE] */
    CX = rw(pDS, SI + 0xC);
L110C:
    /* 110C  sub	cx,bx */
    CX = (uint16_t)(CX - BX);
L110E:
    /* 110E  mov	al,[si+BLITD_MODE] */
    AL = rb(pDS, SI + 0x15);
L1111:
    /* 1111  push	dx */
    push16(DX);
L1112:
    /* 1112  push	ax */
    push16(AX);
L1113:
    /* 1113  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1116:
    /* 1116  mov	al,GC_IX_MODE */
    AL = 0x5;
L1118:
    /* 1118  out	dx,al */
    asm_out8(DX, AL);
L1119:
    /* 1119  jmp	short eblt_gc5_delay */
    goto L111B;
L111B: /* eblt_gc5_delay */
    /* 111B  jmp	short eblt_gc5_data */
    goto L111D;
L111D: /* eblt_gc5_data */
    /* 111D  inc	dx */
    DX = (uint16_t)(DX + 1);
L111E:
    /* 111E  mov	al,0 */
    AL = 0x0;
L1120:
    /* 1120  out	dx,al */
    asm_out8(DX, AL);
L1121:
    /* 1121  pop	ax */
    AX = pop16();
L1122:
    /* 1122  pop	dx */
    DX = pop16();
L1123:
    /* 1123  push	dx */
    push16(DX);
L1124:
    /* 1124  push	ax */
    push16(AX);
L1125:
    /* 1125  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1128:
    /* 1128  mov	al,GC_IX_DATA_ROTATE */
    AL = 0x3;
L112A:
    /* 112A  out	dx,al */
    asm_out8(DX, AL);
L112B:
    /* 112B  jmp	short eblt_gc3_delay */
    goto L112D;
L112D: /* eblt_gc3_delay */
    /* 112D  jmp	short eblt_gc3_data */
    goto L112F;
L112F: /* eblt_gc3_data */
    /* 112F  inc	dx */
    DX = (uint16_t)(DX + 1);
L1130:
    /* 1130  mov	al,0 */
    AL = 0x0;
L1132:
    /* 1132  out	dx,al */
    asm_out8(DX, AL);
L1133:
    /* 1133  pop	ax */
    AX = pop16();
L1134:
    /* 1134  pop	dx */
    DX = pop16();
L1135:
    /* 1135  push	dx */
    push16(DX);
L1136:
    /* 1136  push	ax */
    push16(AX);
L1137:
    /* 1137  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L113A:
    /* 113A  mov	al,SEQ_IX_MAP_MASK */
    AL = 0x2;
L113C:
    /* 113C  out	dx,al */
    asm_out8(DX, AL);
L113D:
    /* 113D  jmp	short eblt_seq2_delay */
    goto L113F;
L113F: /* eblt_seq2_delay */
    /* 113F  jmp	short eblt_seq2_data */
    goto L1141;
L1141: /* eblt_seq2_data */
    /* 1141  inc	dx */
    DX = (uint16_t)(DX + 1);
L1142:
    /* 1142  mov	al,MAPMASK_ALL_PLANES */
    AL = 0xF;
L1144:
    /* 1144  out	dx,al */
    asm_out8(DX, AL);
L1145:
    /* 1145  pop	ax */
    AX = pop16();
L1146:
    /* 1146  pop	dx */
    DX = pop16();
L1147:
    /* 1147  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L1149:
    /* 1149  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L114B:
    /* 114B  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L114D:
    /* 114D  mov	dx,ax */
    DX = AX;
L114F:
    /* 114F  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L1151:
    /* 1151  add	ax,dx */
    AX = (uint16_t)(AX + DX);
L1153:
    /* 1153  mov	bp,offset eblt_step_modes */
    BP = 0x328F;
L1156:
    /* 1156  add	bp,ax */
    BP = (uint16_t)(BP + AX);
L1158:
    /* 1158  mov	dx,cs:[bp+4] */
    DX = rw(CODE_SPRITES, BP + 0x4);
L115C:
    /* 115C  mov	di,cs:[bp] */
    DI = rw(CODE_SPRITES, BP);
L1160:
    /* 1160  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L1163:
    /* 1163  mov	word ptr cs:eblt_handler_patch+1,ax */
    ww(CODE_SPRITES, 0x25E2, AX);
L1167:
    /* 1167  mov	ax,cs:[bp+2] */
    AX = rw(CODE_SPRITES, BP + 0x2);
L116B:
    /* 116B  push	ax */
    push16(AX);
L116C:
    /* 116C  push	bx */
    push16(BX);
L116D:
    /* 116D  mov	al,cs:spr_mode_byte */
    AL = rb(CODE_SPRITES, 0x320E);
L1171:
    /* 1171  mov	bx,offset ega_plane_seq */
    BX = 0x11DA;
L1174:
    /* 1174  and	al,40h */
    AL = logic8((uint8_t)(AL & 0x40));
L1176:
    /* 1176  je	short eblt_planes_copy */
    if (ZF) goto L117B;
L1178:
    /* 1178  mov	bx,offset ega_plane_seq_alt */
    BX = 0x11E2;

    /* copy the four map mask values (plane order) the column code uses into its cs: variables */
L117B: /* eblt_planes_copy */
    /* 117B  mov	ax,cs:[bx] */
    AX = rw(CODE_SPRITES, BX);
L117E:
    /* 117E  mov	cs:eblt_mapmask_first,ax */
    ww(CODE_SPRITES, 0x11D5, AX);
L1182:
    /* 1182  mov	al,cs:[bx+2] */
    AL = rb(CODE_SPRITES, BX + 0x2);
L1186:
    /* 1186  mov	cs:eblt_mapmask_2,al */
    wb(CODE_SPRITES, 0x11D7, AL);
L118A:
    /* 118A  mov	al,cs:[bx+4] */
    AL = rb(CODE_SPRITES, BX + 0x4);
L118E:
    /* 118E  mov	cs:eblt_mapmask_3,al */
    wb(CODE_SPRITES, 0x11D8, AL);
L1192:
    /* 1192  mov	al,cs:[bx+6] */
    AL = rb(CODE_SPRITES, BX + 0x6);
L1196:
    /* 1196  mov	cs:eblt_mapmask_4,al */
    wb(CODE_SPRITES, 0x11D9, AL);
L119A:
    /* 119A  pop	bx */
    BX = pop16();
L119B:
    /* 119B  pop	ax */
    AX = pop16();
L119C:
    /* 119C  les	bp,[si+BLITD_SRC] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    BP = o_;
    SET_ES(s_); }
L119E:
    /* 119E  lds	si,[si+BLITD_DST] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI + 0x8)), s_ = rw(pDS, (uint16_t)(SI + 0x8 + 2));
    SI = o_;
    SET_DS(s_); }
L11A1:
    /* 11A1  mov	bl,cs:blt_x_shift */
    BL = rb(CODE_SPRITES, 0x3216);
L11A6:
    /* 11A6  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L11A8:
    /* 11A8  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L11AA:
    /* 11AA  mov	di,word ptr cs:eblt_edge_masks[bx] */
    DI = rw(CODE_SPRITES, BX + 0x3325);
L11AF:
    /* 11AF  cmp	dx,4 */
    sub16(DX, 0x4, 0);
L11B2:
    /* 11B2  je	short eblt_step4 */
    if (ZF) goto L11CA;
L11B4:
    /* 11B4  cmp	dx,2 */
    sub16(DX, 0x2, 0);
L11B7:
    /* 11B7  je	short eblt_step2 */
    if (ZF) goto L11CC;
L11B9:
    /* 11B9  cmp	dx,1 */
    sub16(DX, 0x1, 0);
L11BC:
    /* 11BC  je	short eblt_bad_step_j */
    if (ZF) goto L11C8;
L11BE:
    /* 11BE  cmp	dx,3 */
    sub16(DX, 0x3, 0);
L11C1:
    /* 11C1  je	short eblt_bad_step_j */
    if (ZF) goto L11C8;

    /* a step other than 2 or 4: abort (the tables hold only 4 and 2) */
L11C3: /* eblt_bad_step */
    /* 11C3  mov	ah,1 */
    AH = 0x1;
L11C5:
    /* 11C5  jmp	spr_mode_abort */
    goto L0C24;
L11C8: /* eblt_bad_step_j */
    /* 11C8  jmp	eblt_bad_step */
    goto L11C3;

    /* blt_src_row_step = (source stride - width) * bytes per column; es:bp = source, ds:si = destination, di = the edge mask for the shift; then the row entry */
L11CA: /* eblt_step4 */
    /* 11CA  add	cx,cx */
    CX = (uint16_t)(CX + CX);
L11CC: /* eblt_step2 */
    /* 11CC  add	cx,cx */
    CX = add16(CX, CX, 0);
L11CE:
    /* 11CE  mov	cs:blt_src_row_step,cx */
    ww(CODE_SPRITES, 0x3211, CX);
L11D3:
    /* 11D3  jmp	ax */
    return ASM_JMP(0x0CEC, AX);

    /* One 8-pixel column of a mode 0 image: four source bytes, one per plane (ax = planes a,b; dx = c,d).
       Both words are rotated right by the shift; the mask di keeps, in each byte, the bits that stay in this
       column, and they are joined with the bits carried from the column before (bx, cx). The OR of the four
       plane bytes goes to the bit mask register: only pixels with a colour other than 0 are written. The
       read of [si] loads the latches; then each plane byte is written with the map mask on its plane
       (eblt_mapmask_first..4). Last, the rotated words are taken back and the bits the rotation moved out
       (the other mask) become the carry for the next column, with the bytes of each word swapped back. */
L11EA: /* eblt_col_40 */
    /* 11EA  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L11EE:
    /* 11EE  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L11F2:
    /* 11F2  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L11F5:
    /* 11F5  push	cx */
    push16(CX);
L11F6:
    /* 11F6  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L11FB:
    /* 11FB  ror	ax,cl */
    AX = ror16(AX, CL);
L11FD:
    /* 11FD  ror	dx,cl */
    DX = ror16(DX, CL);
L11FF:
    /* 11FF  pop	cx */
    CX = pop16();
L1200:
    /* 1200  push	ax */
    push16(AX);
L1201:
    /* 1201  push	dx */
    push16(DX);
L1202:
    /* 1202  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1204:
    /* 1204  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1206:
    /* 1206  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1208:
    /* 1208  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L120A:
    /* 120A  mov	ax,bx */
    AX = BX;
L120C:
    /* 120C  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L120E:
    /* 120E  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1210:
    /* 1210  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1213:
    /* 1213  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1215:
    /* 1215  out	dx,ax */
    asm_out16(DX, AX);
L1216:
    /* 1216  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1219:
    /* 1219  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L121D:
    /* 121D  out	dx,ax */
    asm_out16(DX, AX);
L121E:
    /* 121E  mov	al,ah */
    AL = AH;
L1220:
    /* 1220  inc	dx */
    DX = (uint16_t)(DX + 1);
L1221:
    /* 1221  mov	ah,[si] */
    AH = rb(pDS, SI);
L1223:
    /* 1223  mov	[si],bl */
    wb(pDS, SI, BL);
L1225:
    /* 1225  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1229:
    /* 1229  out	dx,al */
    asm_out8(DX, AL);
L122A:
    /* 122A  mov	[si],bh */
    wb(pDS, SI, BH);
L122C:
    /* 122C  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1230:
    /* 1230  out	dx,al */
    asm_out8(DX, AL);
L1231:
    /* 1231  mov	[si],cl */
    wb(pDS, SI, CL);
L1233:
    /* 1233  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1237:
    /* 1237  out	dx,al */
    asm_out8(DX, AL);
L1238:
    /* 1238  mov	[si],ch */
    wb(pDS, SI, CH);
L123A:
    /* 123A  inc	si */
    SI = (uint16_t)(SI + 1);
L123B:
    /* 123B  pop	cx */
    CX = pop16();
L123C:
    /* 123C  pop	bx */
    BX = pop16();
L123D:
    /* 123D  not	di */
    DI = (uint16_t)~DI;
L123F:
    /* 123F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1241:
    /* 1241  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1243:
    /* 1243  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1245:
    /* 1245  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1247:
    /* 1247  not	di */
    DI = (uint16_t)~DI;
L1249: /* eblt_col_39 */
    /* 1249  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L124D:
    /* 124D  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1251:
    /* 1251  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1254:
    /* 1254  push	cx */
    push16(CX);
L1255:
    /* 1255  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L125A:
    /* 125A  ror	ax,cl */
    AX = ror16(AX, CL);
L125C:
    /* 125C  ror	dx,cl */
    DX = ror16(DX, CL);
L125E:
    /* 125E  pop	cx */
    CX = pop16();
L125F:
    /* 125F  push	ax */
    push16(AX);
L1260:
    /* 1260  push	dx */
    push16(DX);
L1261:
    /* 1261  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1263:
    /* 1263  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1265:
    /* 1265  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1267:
    /* 1267  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1269:
    /* 1269  mov	ax,bx */
    AX = BX;
L126B:
    /* 126B  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L126D:
    /* 126D  or	ah,al */
    AH = (uint8_t)(AH | AL);
L126F:
    /* 126F  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1272:
    /* 1272  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1274:
    /* 1274  out	dx,ax */
    asm_out16(DX, AX);
L1275:
    /* 1275  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1278:
    /* 1278  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L127C:
    /* 127C  out	dx,ax */
    asm_out16(DX, AX);
L127D:
    /* 127D  mov	al,ah */
    AL = AH;
L127F:
    /* 127F  inc	dx */
    DX = (uint16_t)(DX + 1);
L1280:
    /* 1280  mov	ah,[si] */
    AH = rb(pDS, SI);
L1282:
    /* 1282  mov	[si],bl */
    wb(pDS, SI, BL);
L1284:
    /* 1284  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1288:
    /* 1288  out	dx,al */
    asm_out8(DX, AL);
L1289:
    /* 1289  mov	[si],bh */
    wb(pDS, SI, BH);
L128B:
    /* 128B  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L128F:
    /* 128F  out	dx,al */
    asm_out8(DX, AL);
L1290:
    /* 1290  mov	[si],cl */
    wb(pDS, SI, CL);
L1292:
    /* 1292  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1296:
    /* 1296  out	dx,al */
    asm_out8(DX, AL);
L1297:
    /* 1297  mov	[si],ch */
    wb(pDS, SI, CH);
L1299:
    /* 1299  inc	si */
    SI = (uint16_t)(SI + 1);
L129A:
    /* 129A  pop	cx */
    CX = pop16();
L129B:
    /* 129B  pop	bx */
    BX = pop16();
L129C:
    /* 129C  not	di */
    DI = (uint16_t)~DI;
L129E:
    /* 129E  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L12A0:
    /* 12A0  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L12A2:
    /* 12A2  and	bx,di */
    BX = (uint16_t)(BX & DI);
L12A4:
    /* 12A4  and	cx,di */
    CX = (uint16_t)(CX & DI);
L12A6:
    /* 12A6  not	di */
    DI = (uint16_t)~DI;
L12A8: /* eblt_col_38 */
    /* 12A8  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L12AC:
    /* 12AC  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L12B0:
    /* 12B0  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L12B3:
    /* 12B3  push	cx */
    push16(CX);
L12B4:
    /* 12B4  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L12B9:
    /* 12B9  ror	ax,cl */
    AX = ror16(AX, CL);
L12BB:
    /* 12BB  ror	dx,cl */
    DX = ror16(DX, CL);
L12BD:
    /* 12BD  pop	cx */
    CX = pop16();
L12BE:
    /* 12BE  push	ax */
    push16(AX);
L12BF:
    /* 12BF  push	dx */
    push16(DX);
L12C0:
    /* 12C0  and	ax,di */
    AX = (uint16_t)(AX & DI);
L12C2:
    /* 12C2  and	dx,di */
    DX = (uint16_t)(DX & DI);
L12C4:
    /* 12C4  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L12C6:
    /* 12C6  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L12C8:
    /* 12C8  mov	ax,bx */
    AX = BX;
L12CA:
    /* 12CA  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L12CC:
    /* 12CC  or	ah,al */
    AH = (uint8_t)(AH | AL);
L12CE:
    /* 12CE  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L12D1:
    /* 12D1  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L12D3:
    /* 12D3  out	dx,ax */
    asm_out16(DX, AX);
L12D4:
    /* 12D4  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L12D7:
    /* 12D7  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L12DB:
    /* 12DB  out	dx,ax */
    asm_out16(DX, AX);
L12DC:
    /* 12DC  mov	al,ah */
    AL = AH;
L12DE:
    /* 12DE  inc	dx */
    DX = (uint16_t)(DX + 1);
L12DF:
    /* 12DF  mov	ah,[si] */
    AH = rb(pDS, SI);
L12E1:
    /* 12E1  mov	[si],bl */
    wb(pDS, SI, BL);
L12E3:
    /* 12E3  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L12E7:
    /* 12E7  out	dx,al */
    asm_out8(DX, AL);
L12E8:
    /* 12E8  mov	[si],bh */
    wb(pDS, SI, BH);
L12EA:
    /* 12EA  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L12EE:
    /* 12EE  out	dx,al */
    asm_out8(DX, AL);
L12EF:
    /* 12EF  mov	[si],cl */
    wb(pDS, SI, CL);
L12F1:
    /* 12F1  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L12F5:
    /* 12F5  out	dx,al */
    asm_out8(DX, AL);
L12F6:
    /* 12F6  mov	[si],ch */
    wb(pDS, SI, CH);
L12F8:
    /* 12F8  inc	si */
    SI = (uint16_t)(SI + 1);
L12F9:
    /* 12F9  pop	cx */
    CX = pop16();
L12FA:
    /* 12FA  pop	bx */
    BX = pop16();
L12FB:
    /* 12FB  not	di */
    DI = (uint16_t)~DI;
L12FD:
    /* 12FD  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L12FF:
    /* 12FF  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1301:
    /* 1301  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1303:
    /* 1303  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1305:
    /* 1305  not	di */
    DI = (uint16_t)~DI;
L1307: /* eblt_col_37 */
    /* 1307  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L130B:
    /* 130B  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L130F:
    /* 130F  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1312:
    /* 1312  push	cx */
    push16(CX);
L1313:
    /* 1313  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1318:
    /* 1318  ror	ax,cl */
    AX = ror16(AX, CL);
L131A:
    /* 131A  ror	dx,cl */
    DX = ror16(DX, CL);
L131C:
    /* 131C  pop	cx */
    CX = pop16();
L131D:
    /* 131D  push	ax */
    push16(AX);
L131E:
    /* 131E  push	dx */
    push16(DX);
L131F:
    /* 131F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1321:
    /* 1321  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1323:
    /* 1323  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1325:
    /* 1325  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1327:
    /* 1327  mov	ax,bx */
    AX = BX;
L1329:
    /* 1329  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L132B:
    /* 132B  or	ah,al */
    AH = (uint8_t)(AH | AL);
L132D:
    /* 132D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1330:
    /* 1330  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1332:
    /* 1332  out	dx,ax */
    asm_out16(DX, AX);
L1333:
    /* 1333  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1336:
    /* 1336  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L133A:
    /* 133A  out	dx,ax */
    asm_out16(DX, AX);
L133B:
    /* 133B  mov	al,ah */
    AL = AH;
L133D:
    /* 133D  inc	dx */
    DX = (uint16_t)(DX + 1);
L133E:
    /* 133E  mov	ah,[si] */
    AH = rb(pDS, SI);
L1340:
    /* 1340  mov	[si],bl */
    wb(pDS, SI, BL);
L1342:
    /* 1342  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1346:
    /* 1346  out	dx,al */
    asm_out8(DX, AL);
L1347:
    /* 1347  mov	[si],bh */
    wb(pDS, SI, BH);
L1349:
    /* 1349  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L134D:
    /* 134D  out	dx,al */
    asm_out8(DX, AL);
L134E:
    /* 134E  mov	[si],cl */
    wb(pDS, SI, CL);
L1350:
    /* 1350  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1354:
    /* 1354  out	dx,al */
    asm_out8(DX, AL);
L1355:
    /* 1355  mov	[si],ch */
    wb(pDS, SI, CH);
L1357:
    /* 1357  inc	si */
    SI = (uint16_t)(SI + 1);
L1358:
    /* 1358  pop	cx */
    CX = pop16();
L1359:
    /* 1359  pop	bx */
    BX = pop16();
L135A:
    /* 135A  not	di */
    DI = (uint16_t)~DI;
L135C:
    /* 135C  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L135E:
    /* 135E  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1360:
    /* 1360  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1362:
    /* 1362  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1364:
    /* 1364  not	di */
    DI = (uint16_t)~DI;
L1366: /* eblt_col_36 */
    /* 1366  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L136A:
    /* 136A  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L136E:
    /* 136E  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1371:
    /* 1371  push	cx */
    push16(CX);
L1372:
    /* 1372  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1377:
    /* 1377  ror	ax,cl */
    AX = ror16(AX, CL);
L1379:
    /* 1379  ror	dx,cl */
    DX = ror16(DX, CL);
L137B:
    /* 137B  pop	cx */
    CX = pop16();
L137C:
    /* 137C  push	ax */
    push16(AX);
L137D:
    /* 137D  push	dx */
    push16(DX);
L137E:
    /* 137E  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1380:
    /* 1380  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1382:
    /* 1382  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1384:
    /* 1384  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1386:
    /* 1386  mov	ax,bx */
    AX = BX;
L1388:
    /* 1388  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L138A:
    /* 138A  or	ah,al */
    AH = (uint8_t)(AH | AL);
L138C:
    /* 138C  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L138F:
    /* 138F  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1391:
    /* 1391  out	dx,ax */
    asm_out16(DX, AX);
L1392:
    /* 1392  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1395:
    /* 1395  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1399:
    /* 1399  out	dx,ax */
    asm_out16(DX, AX);
L139A:
    /* 139A  mov	al,ah */
    AL = AH;
L139C:
    /* 139C  inc	dx */
    DX = (uint16_t)(DX + 1);
L139D:
    /* 139D  mov	ah,[si] */
    AH = rb(pDS, SI);
L139F:
    /* 139F  mov	[si],bl */
    wb(pDS, SI, BL);
L13A1:
    /* 13A1  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L13A5:
    /* 13A5  out	dx,al */
    asm_out8(DX, AL);
L13A6:
    /* 13A6  mov	[si],bh */
    wb(pDS, SI, BH);
L13A8:
    /* 13A8  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L13AC:
    /* 13AC  out	dx,al */
    asm_out8(DX, AL);
L13AD:
    /* 13AD  mov	[si],cl */
    wb(pDS, SI, CL);
L13AF:
    /* 13AF  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L13B3:
    /* 13B3  out	dx,al */
    asm_out8(DX, AL);
L13B4:
    /* 13B4  mov	[si],ch */
    wb(pDS, SI, CH);
L13B6:
    /* 13B6  inc	si */
    SI = (uint16_t)(SI + 1);
L13B7:
    /* 13B7  pop	cx */
    CX = pop16();
L13B8:
    /* 13B8  pop	bx */
    BX = pop16();
L13B9:
    /* 13B9  not	di */
    DI = (uint16_t)~DI;
L13BB:
    /* 13BB  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L13BD:
    /* 13BD  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L13BF:
    /* 13BF  and	bx,di */
    BX = (uint16_t)(BX & DI);
L13C1:
    /* 13C1  and	cx,di */
    CX = (uint16_t)(CX & DI);
L13C3:
    /* 13C3  not	di */
    DI = (uint16_t)~DI;
L13C5: /* eblt_col_35 */
    /* 13C5  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L13C9:
    /* 13C9  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L13CD:
    /* 13CD  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L13D0:
    /* 13D0  push	cx */
    push16(CX);
L13D1:
    /* 13D1  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L13D6:
    /* 13D6  ror	ax,cl */
    AX = ror16(AX, CL);
L13D8:
    /* 13D8  ror	dx,cl */
    DX = ror16(DX, CL);
L13DA:
    /* 13DA  pop	cx */
    CX = pop16();
L13DB:
    /* 13DB  push	ax */
    push16(AX);
L13DC:
    /* 13DC  push	dx */
    push16(DX);
L13DD:
    /* 13DD  and	ax,di */
    AX = (uint16_t)(AX & DI);
L13DF:
    /* 13DF  and	dx,di */
    DX = (uint16_t)(DX & DI);
L13E1:
    /* 13E1  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L13E3:
    /* 13E3  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L13E5:
    /* 13E5  mov	ax,bx */
    AX = BX;
L13E7:
    /* 13E7  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L13E9:
    /* 13E9  or	ah,al */
    AH = (uint8_t)(AH | AL);
L13EB:
    /* 13EB  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L13EE:
    /* 13EE  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L13F0:
    /* 13F0  out	dx,ax */
    asm_out16(DX, AX);
L13F1:
    /* 13F1  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L13F4:
    /* 13F4  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L13F8:
    /* 13F8  out	dx,ax */
    asm_out16(DX, AX);
L13F9:
    /* 13F9  mov	al,ah */
    AL = AH;
L13FB:
    /* 13FB  inc	dx */
    DX = (uint16_t)(DX + 1);
L13FC:
    /* 13FC  mov	ah,[si] */
    AH = rb(pDS, SI);
L13FE:
    /* 13FE  mov	[si],bl */
    wb(pDS, SI, BL);
L1400:
    /* 1400  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1404:
    /* 1404  out	dx,al */
    asm_out8(DX, AL);
L1405:
    /* 1405  mov	[si],bh */
    wb(pDS, SI, BH);
L1407:
    /* 1407  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L140B:
    /* 140B  out	dx,al */
    asm_out8(DX, AL);
L140C:
    /* 140C  mov	[si],cl */
    wb(pDS, SI, CL);
L140E:
    /* 140E  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1412:
    /* 1412  out	dx,al */
    asm_out8(DX, AL);
L1413:
    /* 1413  mov	[si],ch */
    wb(pDS, SI, CH);
L1415:
    /* 1415  inc	si */
    SI = (uint16_t)(SI + 1);
L1416:
    /* 1416  pop	cx */
    CX = pop16();
L1417:
    /* 1417  pop	bx */
    BX = pop16();
L1418:
    /* 1418  not	di */
    DI = (uint16_t)~DI;
L141A:
    /* 141A  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L141C:
    /* 141C  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L141E:
    /* 141E  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1420:
    /* 1420  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1422:
    /* 1422  not	di */
    DI = (uint16_t)~DI;
L1424: /* eblt_col_34 */
    /* 1424  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1428:
    /* 1428  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L142C:
    /* 142C  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L142F:
    /* 142F  push	cx */
    push16(CX);
L1430:
    /* 1430  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1435:
    /* 1435  ror	ax,cl */
    AX = ror16(AX, CL);
L1437:
    /* 1437  ror	dx,cl */
    DX = ror16(DX, CL);
L1439:
    /* 1439  pop	cx */
    CX = pop16();
L143A:
    /* 143A  push	ax */
    push16(AX);
L143B:
    /* 143B  push	dx */
    push16(DX);
L143C:
    /* 143C  and	ax,di */
    AX = (uint16_t)(AX & DI);
L143E:
    /* 143E  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1440:
    /* 1440  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1442:
    /* 1442  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1444:
    /* 1444  mov	ax,bx */
    AX = BX;
L1446:
    /* 1446  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1448:
    /* 1448  or	ah,al */
    AH = (uint8_t)(AH | AL);
L144A:
    /* 144A  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L144D:
    /* 144D  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L144F:
    /* 144F  out	dx,ax */
    asm_out16(DX, AX);
L1450:
    /* 1450  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1453:
    /* 1453  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1457:
    /* 1457  out	dx,ax */
    asm_out16(DX, AX);
L1458:
    /* 1458  mov	al,ah */
    AL = AH;
L145A:
    /* 145A  inc	dx */
    DX = (uint16_t)(DX + 1);
L145B:
    /* 145B  mov	ah,[si] */
    AH = rb(pDS, SI);
L145D:
    /* 145D  mov	[si],bl */
    wb(pDS, SI, BL);
L145F:
    /* 145F  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1463:
    /* 1463  out	dx,al */
    asm_out8(DX, AL);
L1464:
    /* 1464  mov	[si],bh */
    wb(pDS, SI, BH);
L1466:
    /* 1466  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L146A:
    /* 146A  out	dx,al */
    asm_out8(DX, AL);
L146B:
    /* 146B  mov	[si],cl */
    wb(pDS, SI, CL);
L146D:
    /* 146D  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1471:
    /* 1471  out	dx,al */
    asm_out8(DX, AL);
L1472:
    /* 1472  mov	[si],ch */
    wb(pDS, SI, CH);
L1474:
    /* 1474  inc	si */
    SI = (uint16_t)(SI + 1);
L1475:
    /* 1475  pop	cx */
    CX = pop16();
L1476:
    /* 1476  pop	bx */
    BX = pop16();
L1477:
    /* 1477  not	di */
    DI = (uint16_t)~DI;
L1479:
    /* 1479  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L147B:
    /* 147B  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L147D:
    /* 147D  and	bx,di */
    BX = (uint16_t)(BX & DI);
L147F:
    /* 147F  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1481:
    /* 1481  not	di */
    DI = (uint16_t)~DI;
L1483: /* eblt_col_33 */
    /* 1483  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1487:
    /* 1487  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L148B:
    /* 148B  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L148E:
    /* 148E  push	cx */
    push16(CX);
L148F:
    /* 148F  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1494:
    /* 1494  ror	ax,cl */
    AX = ror16(AX, CL);
L1496:
    /* 1496  ror	dx,cl */
    DX = ror16(DX, CL);
L1498:
    /* 1498  pop	cx */
    CX = pop16();
L1499:
    /* 1499  push	ax */
    push16(AX);
L149A:
    /* 149A  push	dx */
    push16(DX);
L149B:
    /* 149B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L149D:
    /* 149D  and	dx,di */
    DX = (uint16_t)(DX & DI);
L149F:
    /* 149F  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L14A1:
    /* 14A1  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L14A3:
    /* 14A3  mov	ax,bx */
    AX = BX;
L14A5:
    /* 14A5  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L14A7:
    /* 14A7  or	ah,al */
    AH = (uint8_t)(AH | AL);
L14A9:
    /* 14A9  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L14AC:
    /* 14AC  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L14AE:
    /* 14AE  out	dx,ax */
    asm_out16(DX, AX);
L14AF:
    /* 14AF  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L14B2:
    /* 14B2  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L14B6:
    /* 14B6  out	dx,ax */
    asm_out16(DX, AX);
L14B7:
    /* 14B7  mov	al,ah */
    AL = AH;
L14B9:
    /* 14B9  inc	dx */
    DX = (uint16_t)(DX + 1);
L14BA:
    /* 14BA  mov	ah,[si] */
    AH = rb(pDS, SI);
L14BC:
    /* 14BC  mov	[si],bl */
    wb(pDS, SI, BL);
L14BE:
    /* 14BE  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L14C2:
    /* 14C2  out	dx,al */
    asm_out8(DX, AL);
L14C3:
    /* 14C3  mov	[si],bh */
    wb(pDS, SI, BH);
L14C5:
    /* 14C5  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L14C9:
    /* 14C9  out	dx,al */
    asm_out8(DX, AL);
L14CA:
    /* 14CA  mov	[si],cl */
    wb(pDS, SI, CL);
L14CC:
    /* 14CC  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L14D0:
    /* 14D0  out	dx,al */
    asm_out8(DX, AL);
L14D1:
    /* 14D1  mov	[si],ch */
    wb(pDS, SI, CH);
L14D3:
    /* 14D3  inc	si */
    SI = (uint16_t)(SI + 1);
L14D4:
    /* 14D4  pop	cx */
    CX = pop16();
L14D5:
    /* 14D5  pop	bx */
    BX = pop16();
L14D6:
    /* 14D6  not	di */
    DI = (uint16_t)~DI;
L14D8:
    /* 14D8  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L14DA:
    /* 14DA  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L14DC:
    /* 14DC  and	bx,di */
    BX = (uint16_t)(BX & DI);
L14DE:
    /* 14DE  and	cx,di */
    CX = (uint16_t)(CX & DI);
L14E0:
    /* 14E0  not	di */
    DI = (uint16_t)~DI;
L14E2: /* eblt_col_32 */
    /* 14E2  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L14E6:
    /* 14E6  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L14EA:
    /* 14EA  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L14ED:
    /* 14ED  push	cx */
    push16(CX);
L14EE:
    /* 14EE  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L14F3:
    /* 14F3  ror	ax,cl */
    AX = ror16(AX, CL);
L14F5:
    /* 14F5  ror	dx,cl */
    DX = ror16(DX, CL);
L14F7:
    /* 14F7  pop	cx */
    CX = pop16();
L14F8:
    /* 14F8  push	ax */
    push16(AX);
L14F9:
    /* 14F9  push	dx */
    push16(DX);
L14FA:
    /* 14FA  and	ax,di */
    AX = (uint16_t)(AX & DI);
L14FC:
    /* 14FC  and	dx,di */
    DX = (uint16_t)(DX & DI);
L14FE:
    /* 14FE  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1500:
    /* 1500  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1502:
    /* 1502  mov	ax,bx */
    AX = BX;
L1504:
    /* 1504  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1506:
    /* 1506  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1508:
    /* 1508  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L150B:
    /* 150B  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L150D:
    /* 150D  out	dx,ax */
    asm_out16(DX, AX);
L150E:
    /* 150E  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1511:
    /* 1511  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1515:
    /* 1515  out	dx,ax */
    asm_out16(DX, AX);
L1516:
    /* 1516  mov	al,ah */
    AL = AH;
L1518:
    /* 1518  inc	dx */
    DX = (uint16_t)(DX + 1);
L1519:
    /* 1519  mov	ah,[si] */
    AH = rb(pDS, SI);
L151B:
    /* 151B  mov	[si],bl */
    wb(pDS, SI, BL);
L151D:
    /* 151D  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1521:
    /* 1521  out	dx,al */
    asm_out8(DX, AL);
L1522:
    /* 1522  mov	[si],bh */
    wb(pDS, SI, BH);
L1524:
    /* 1524  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1528:
    /* 1528  out	dx,al */
    asm_out8(DX, AL);
L1529:
    /* 1529  mov	[si],cl */
    wb(pDS, SI, CL);
L152B:
    /* 152B  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L152F:
    /* 152F  out	dx,al */
    asm_out8(DX, AL);
L1530:
    /* 1530  mov	[si],ch */
    wb(pDS, SI, CH);
L1532:
    /* 1532  inc	si */
    SI = (uint16_t)(SI + 1);
L1533:
    /* 1533  pop	cx */
    CX = pop16();
L1534:
    /* 1534  pop	bx */
    BX = pop16();
L1535:
    /* 1535  not	di */
    DI = (uint16_t)~DI;
L1537:
    /* 1537  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1539:
    /* 1539  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L153B:
    /* 153B  and	bx,di */
    BX = (uint16_t)(BX & DI);
L153D:
    /* 153D  and	cx,di */
    CX = (uint16_t)(CX & DI);
L153F:
    /* 153F  not	di */
    DI = (uint16_t)~DI;
L1541: /* eblt_col_31 */
    /* 1541  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1545:
    /* 1545  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1549:
    /* 1549  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L154C:
    /* 154C  push	cx */
    push16(CX);
L154D:
    /* 154D  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1552:
    /* 1552  ror	ax,cl */
    AX = ror16(AX, CL);
L1554:
    /* 1554  ror	dx,cl */
    DX = ror16(DX, CL);
L1556:
    /* 1556  pop	cx */
    CX = pop16();
L1557:
    /* 1557  push	ax */
    push16(AX);
L1558:
    /* 1558  push	dx */
    push16(DX);
L1559:
    /* 1559  and	ax,di */
    AX = (uint16_t)(AX & DI);
L155B:
    /* 155B  and	dx,di */
    DX = (uint16_t)(DX & DI);
L155D:
    /* 155D  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L155F:
    /* 155F  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1561:
    /* 1561  mov	ax,bx */
    AX = BX;
L1563:
    /* 1563  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1565:
    /* 1565  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1567:
    /* 1567  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L156A:
    /* 156A  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L156C:
    /* 156C  out	dx,ax */
    asm_out16(DX, AX);
L156D:
    /* 156D  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1570:
    /* 1570  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1574:
    /* 1574  out	dx,ax */
    asm_out16(DX, AX);
L1575:
    /* 1575  mov	al,ah */
    AL = AH;
L1577:
    /* 1577  inc	dx */
    DX = (uint16_t)(DX + 1);
L1578:
    /* 1578  mov	ah,[si] */
    AH = rb(pDS, SI);
L157A:
    /* 157A  mov	[si],bl */
    wb(pDS, SI, BL);
L157C:
    /* 157C  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1580:
    /* 1580  out	dx,al */
    asm_out8(DX, AL);
L1581:
    /* 1581  mov	[si],bh */
    wb(pDS, SI, BH);
L1583:
    /* 1583  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1587:
    /* 1587  out	dx,al */
    asm_out8(DX, AL);
L1588:
    /* 1588  mov	[si],cl */
    wb(pDS, SI, CL);
L158A:
    /* 158A  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L158E:
    /* 158E  out	dx,al */
    asm_out8(DX, AL);
L158F:
    /* 158F  mov	[si],ch */
    wb(pDS, SI, CH);
L1591:
    /* 1591  inc	si */
    SI = (uint16_t)(SI + 1);
L1592:
    /* 1592  pop	cx */
    CX = pop16();
L1593:
    /* 1593  pop	bx */
    BX = pop16();
L1594:
    /* 1594  not	di */
    DI = (uint16_t)~DI;
L1596:
    /* 1596  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1598:
    /* 1598  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L159A:
    /* 159A  and	bx,di */
    BX = (uint16_t)(BX & DI);
L159C:
    /* 159C  and	cx,di */
    CX = (uint16_t)(CX & DI);
L159E:
    /* 159E  not	di */
    DI = (uint16_t)~DI;
L15A0: /* eblt_col_30 */
    /* 15A0  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L15A4:
    /* 15A4  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L15A8:
    /* 15A8  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L15AB:
    /* 15AB  push	cx */
    push16(CX);
L15AC:
    /* 15AC  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L15B1:
    /* 15B1  ror	ax,cl */
    AX = ror16(AX, CL);
L15B3:
    /* 15B3  ror	dx,cl */
    DX = ror16(DX, CL);
L15B5:
    /* 15B5  pop	cx */
    CX = pop16();
L15B6:
    /* 15B6  push	ax */
    push16(AX);
L15B7:
    /* 15B7  push	dx */
    push16(DX);
L15B8:
    /* 15B8  and	ax,di */
    AX = (uint16_t)(AX & DI);
L15BA:
    /* 15BA  and	dx,di */
    DX = (uint16_t)(DX & DI);
L15BC:
    /* 15BC  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L15BE:
    /* 15BE  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L15C0:
    /* 15C0  mov	ax,bx */
    AX = BX;
L15C2:
    /* 15C2  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L15C4:
    /* 15C4  or	ah,al */
    AH = (uint8_t)(AH | AL);
L15C6:
    /* 15C6  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L15C9:
    /* 15C9  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L15CB:
    /* 15CB  out	dx,ax */
    asm_out16(DX, AX);
L15CC:
    /* 15CC  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L15CF:
    /* 15CF  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L15D3:
    /* 15D3  out	dx,ax */
    asm_out16(DX, AX);
L15D4:
    /* 15D4  mov	al,ah */
    AL = AH;
L15D6:
    /* 15D6  inc	dx */
    DX = (uint16_t)(DX + 1);
L15D7:
    /* 15D7  mov	ah,[si] */
    AH = rb(pDS, SI);
L15D9:
    /* 15D9  mov	[si],bl */
    wb(pDS, SI, BL);
L15DB:
    /* 15DB  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L15DF:
    /* 15DF  out	dx,al */
    asm_out8(DX, AL);
L15E0:
    /* 15E0  mov	[si],bh */
    wb(pDS, SI, BH);
L15E2:
    /* 15E2  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L15E6:
    /* 15E6  out	dx,al */
    asm_out8(DX, AL);
L15E7:
    /* 15E7  mov	[si],cl */
    wb(pDS, SI, CL);
L15E9:
    /* 15E9  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L15ED:
    /* 15ED  out	dx,al */
    asm_out8(DX, AL);
L15EE:
    /* 15EE  mov	[si],ch */
    wb(pDS, SI, CH);
L15F0:
    /* 15F0  inc	si */
    SI = (uint16_t)(SI + 1);
L15F1:
    /* 15F1  pop	cx */
    CX = pop16();
L15F2:
    /* 15F2  pop	bx */
    BX = pop16();
L15F3:
    /* 15F3  not	di */
    DI = (uint16_t)~DI;
L15F5:
    /* 15F5  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L15F7:
    /* 15F7  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L15F9:
    /* 15F9  and	bx,di */
    BX = (uint16_t)(BX & DI);
L15FB:
    /* 15FB  and	cx,di */
    CX = (uint16_t)(CX & DI);
L15FD:
    /* 15FD  not	di */
    DI = (uint16_t)~DI;
L15FF: /* eblt_col_29 */
    /* 15FF  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1603:
    /* 1603  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1607:
    /* 1607  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L160A:
    /* 160A  push	cx */
    push16(CX);
L160B:
    /* 160B  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1610:
    /* 1610  ror	ax,cl */
    AX = ror16(AX, CL);
L1612:
    /* 1612  ror	dx,cl */
    DX = ror16(DX, CL);
L1614:
    /* 1614  pop	cx */
    CX = pop16();
L1615:
    /* 1615  push	ax */
    push16(AX);
L1616:
    /* 1616  push	dx */
    push16(DX);
L1617:
    /* 1617  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1619:
    /* 1619  and	dx,di */
    DX = (uint16_t)(DX & DI);
L161B:
    /* 161B  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L161D:
    /* 161D  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L161F:
    /* 161F  mov	ax,bx */
    AX = BX;
L1621:
    /* 1621  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1623:
    /* 1623  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1625:
    /* 1625  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1628:
    /* 1628  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L162A:
    /* 162A  out	dx,ax */
    asm_out16(DX, AX);
L162B:
    /* 162B  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L162E:
    /* 162E  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1632:
    /* 1632  out	dx,ax */
    asm_out16(DX, AX);
L1633:
    /* 1633  mov	al,ah */
    AL = AH;
L1635:
    /* 1635  inc	dx */
    DX = (uint16_t)(DX + 1);
L1636:
    /* 1636  mov	ah,[si] */
    AH = rb(pDS, SI);
L1638:
    /* 1638  mov	[si],bl */
    wb(pDS, SI, BL);
L163A:
    /* 163A  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L163E:
    /* 163E  out	dx,al */
    asm_out8(DX, AL);
L163F:
    /* 163F  mov	[si],bh */
    wb(pDS, SI, BH);
L1641:
    /* 1641  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1645:
    /* 1645  out	dx,al */
    asm_out8(DX, AL);
L1646:
    /* 1646  mov	[si],cl */
    wb(pDS, SI, CL);
L1648:
    /* 1648  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L164C:
    /* 164C  out	dx,al */
    asm_out8(DX, AL);
L164D:
    /* 164D  mov	[si],ch */
    wb(pDS, SI, CH);
L164F:
    /* 164F  inc	si */
    SI = (uint16_t)(SI + 1);
L1650:
    /* 1650  pop	cx */
    CX = pop16();
L1651:
    /* 1651  pop	bx */
    BX = pop16();
L1652:
    /* 1652  not	di */
    DI = (uint16_t)~DI;
L1654:
    /* 1654  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1656:
    /* 1656  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1658:
    /* 1658  and	bx,di */
    BX = (uint16_t)(BX & DI);
L165A:
    /* 165A  and	cx,di */
    CX = (uint16_t)(CX & DI);
L165C:
    /* 165C  not	di */
    DI = (uint16_t)~DI;
L165E: /* eblt_col_28 */
    /* 165E  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1662:
    /* 1662  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1666:
    /* 1666  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1669:
    /* 1669  push	cx */
    push16(CX);
L166A:
    /* 166A  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L166F:
    /* 166F  ror	ax,cl */
    AX = ror16(AX, CL);
L1671:
    /* 1671  ror	dx,cl */
    DX = ror16(DX, CL);
L1673:
    /* 1673  pop	cx */
    CX = pop16();
L1674:
    /* 1674  push	ax */
    push16(AX);
L1675:
    /* 1675  push	dx */
    push16(DX);
L1676:
    /* 1676  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1678:
    /* 1678  and	dx,di */
    DX = (uint16_t)(DX & DI);
L167A:
    /* 167A  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L167C:
    /* 167C  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L167E:
    /* 167E  mov	ax,bx */
    AX = BX;
L1680:
    /* 1680  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1682:
    /* 1682  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1684:
    /* 1684  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1687:
    /* 1687  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1689:
    /* 1689  out	dx,ax */
    asm_out16(DX, AX);
L168A:
    /* 168A  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L168D:
    /* 168D  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1691:
    /* 1691  out	dx,ax */
    asm_out16(DX, AX);
L1692:
    /* 1692  mov	al,ah */
    AL = AH;
L1694:
    /* 1694  inc	dx */
    DX = (uint16_t)(DX + 1);
L1695:
    /* 1695  mov	ah,[si] */
    AH = rb(pDS, SI);
L1697:
    /* 1697  mov	[si],bl */
    wb(pDS, SI, BL);
L1699:
    /* 1699  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L169D:
    /* 169D  out	dx,al */
    asm_out8(DX, AL);
L169E:
    /* 169E  mov	[si],bh */
    wb(pDS, SI, BH);
L16A0:
    /* 16A0  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L16A4:
    /* 16A4  out	dx,al */
    asm_out8(DX, AL);
L16A5:
    /* 16A5  mov	[si],cl */
    wb(pDS, SI, CL);
L16A7:
    /* 16A7  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L16AB:
    /* 16AB  out	dx,al */
    asm_out8(DX, AL);
L16AC:
    /* 16AC  mov	[si],ch */
    wb(pDS, SI, CH);
L16AE:
    /* 16AE  inc	si */
    SI = (uint16_t)(SI + 1);
L16AF:
    /* 16AF  pop	cx */
    CX = pop16();
L16B0:
    /* 16B0  pop	bx */
    BX = pop16();
L16B1:
    /* 16B1  not	di */
    DI = (uint16_t)~DI;
L16B3:
    /* 16B3  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L16B5:
    /* 16B5  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L16B7:
    /* 16B7  and	bx,di */
    BX = (uint16_t)(BX & DI);
L16B9:
    /* 16B9  and	cx,di */
    CX = (uint16_t)(CX & DI);
L16BB:
    /* 16BB  not	di */
    DI = (uint16_t)~DI;
L16BD: /* eblt_col_27 */
    /* 16BD  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L16C1:
    /* 16C1  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L16C5:
    /* 16C5  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L16C8:
    /* 16C8  push	cx */
    push16(CX);
L16C9:
    /* 16C9  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L16CE:
    /* 16CE  ror	ax,cl */
    AX = ror16(AX, CL);
L16D0:
    /* 16D0  ror	dx,cl */
    DX = ror16(DX, CL);
L16D2:
    /* 16D2  pop	cx */
    CX = pop16();
L16D3:
    /* 16D3  push	ax */
    push16(AX);
L16D4:
    /* 16D4  push	dx */
    push16(DX);
L16D5:
    /* 16D5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L16D7:
    /* 16D7  and	dx,di */
    DX = (uint16_t)(DX & DI);
L16D9:
    /* 16D9  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L16DB:
    /* 16DB  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L16DD:
    /* 16DD  mov	ax,bx */
    AX = BX;
L16DF:
    /* 16DF  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L16E1:
    /* 16E1  or	ah,al */
    AH = (uint8_t)(AH | AL);
L16E3:
    /* 16E3  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L16E6:
    /* 16E6  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L16E8:
    /* 16E8  out	dx,ax */
    asm_out16(DX, AX);
L16E9:
    /* 16E9  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L16EC:
    /* 16EC  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L16F0:
    /* 16F0  out	dx,ax */
    asm_out16(DX, AX);
L16F1:
    /* 16F1  mov	al,ah */
    AL = AH;
L16F3:
    /* 16F3  inc	dx */
    DX = (uint16_t)(DX + 1);
L16F4:
    /* 16F4  mov	ah,[si] */
    AH = rb(pDS, SI);
L16F6:
    /* 16F6  mov	[si],bl */
    wb(pDS, SI, BL);
L16F8:
    /* 16F8  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L16FC:
    /* 16FC  out	dx,al */
    asm_out8(DX, AL);
L16FD:
    /* 16FD  mov	[si],bh */
    wb(pDS, SI, BH);
L16FF:
    /* 16FF  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1703:
    /* 1703  out	dx,al */
    asm_out8(DX, AL);
L1704:
    /* 1704  mov	[si],cl */
    wb(pDS, SI, CL);
L1706:
    /* 1706  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L170A:
    /* 170A  out	dx,al */
    asm_out8(DX, AL);
L170B:
    /* 170B  mov	[si],ch */
    wb(pDS, SI, CH);
L170D:
    /* 170D  inc	si */
    SI = (uint16_t)(SI + 1);
L170E:
    /* 170E  pop	cx */
    CX = pop16();
L170F:
    /* 170F  pop	bx */
    BX = pop16();
L1710:
    /* 1710  not	di */
    DI = (uint16_t)~DI;
L1712:
    /* 1712  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1714:
    /* 1714  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1716:
    /* 1716  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1718:
    /* 1718  and	cx,di */
    CX = (uint16_t)(CX & DI);
L171A:
    /* 171A  not	di */
    DI = (uint16_t)~DI;
L171C: /* eblt_col_26 */
    /* 171C  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1720:
    /* 1720  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1724:
    /* 1724  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1727:
    /* 1727  push	cx */
    push16(CX);
L1728:
    /* 1728  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L172D:
    /* 172D  ror	ax,cl */
    AX = ror16(AX, CL);
L172F:
    /* 172F  ror	dx,cl */
    DX = ror16(DX, CL);
L1731:
    /* 1731  pop	cx */
    CX = pop16();
L1732:
    /* 1732  push	ax */
    push16(AX);
L1733:
    /* 1733  push	dx */
    push16(DX);
L1734:
    /* 1734  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1736:
    /* 1736  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1738:
    /* 1738  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L173A:
    /* 173A  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L173C:
    /* 173C  mov	ax,bx */
    AX = BX;
L173E:
    /* 173E  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1740:
    /* 1740  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1742:
    /* 1742  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1745:
    /* 1745  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1747:
    /* 1747  out	dx,ax */
    asm_out16(DX, AX);
L1748:
    /* 1748  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L174B:
    /* 174B  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L174F:
    /* 174F  out	dx,ax */
    asm_out16(DX, AX);
L1750:
    /* 1750  mov	al,ah */
    AL = AH;
L1752:
    /* 1752  inc	dx */
    DX = (uint16_t)(DX + 1);
L1753:
    /* 1753  mov	ah,[si] */
    AH = rb(pDS, SI);
L1755:
    /* 1755  mov	[si],bl */
    wb(pDS, SI, BL);
L1757:
    /* 1757  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L175B:
    /* 175B  out	dx,al */
    asm_out8(DX, AL);
L175C:
    /* 175C  mov	[si],bh */
    wb(pDS, SI, BH);
L175E:
    /* 175E  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1762:
    /* 1762  out	dx,al */
    asm_out8(DX, AL);
L1763:
    /* 1763  mov	[si],cl */
    wb(pDS, SI, CL);
L1765:
    /* 1765  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1769:
    /* 1769  out	dx,al */
    asm_out8(DX, AL);
L176A:
    /* 176A  mov	[si],ch */
    wb(pDS, SI, CH);
L176C:
    /* 176C  inc	si */
    SI = (uint16_t)(SI + 1);
L176D:
    /* 176D  pop	cx */
    CX = pop16();
L176E:
    /* 176E  pop	bx */
    BX = pop16();
L176F:
    /* 176F  not	di */
    DI = (uint16_t)~DI;
L1771:
    /* 1771  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1773:
    /* 1773  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1775:
    /* 1775  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1777:
    /* 1777  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1779:
    /* 1779  not	di */
    DI = (uint16_t)~DI;
L177B: /* eblt_col_25 */
    /* 177B  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L177F:
    /* 177F  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1783:
    /* 1783  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1786:
    /* 1786  push	cx */
    push16(CX);
L1787:
    /* 1787  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L178C:
    /* 178C  ror	ax,cl */
    AX = ror16(AX, CL);
L178E:
    /* 178E  ror	dx,cl */
    DX = ror16(DX, CL);
L1790:
    /* 1790  pop	cx */
    CX = pop16();
L1791:
    /* 1791  push	ax */
    push16(AX);
L1792:
    /* 1792  push	dx */
    push16(DX);
L1793:
    /* 1793  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1795:
    /* 1795  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1797:
    /* 1797  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1799:
    /* 1799  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L179B:
    /* 179B  mov	ax,bx */
    AX = BX;
L179D:
    /* 179D  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L179F:
    /* 179F  or	ah,al */
    AH = (uint8_t)(AH | AL);
L17A1:
    /* 17A1  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L17A4:
    /* 17A4  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L17A6:
    /* 17A6  out	dx,ax */
    asm_out16(DX, AX);
L17A7:
    /* 17A7  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L17AA:
    /* 17AA  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L17AE:
    /* 17AE  out	dx,ax */
    asm_out16(DX, AX);
L17AF:
    /* 17AF  mov	al,ah */
    AL = AH;
L17B1:
    /* 17B1  inc	dx */
    DX = (uint16_t)(DX + 1);
L17B2:
    /* 17B2  mov	ah,[si] */
    AH = rb(pDS, SI);
L17B4:
    /* 17B4  mov	[si],bl */
    wb(pDS, SI, BL);
L17B6:
    /* 17B6  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L17BA:
    /* 17BA  out	dx,al */
    asm_out8(DX, AL);
L17BB:
    /* 17BB  mov	[si],bh */
    wb(pDS, SI, BH);
L17BD:
    /* 17BD  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L17C1:
    /* 17C1  out	dx,al */
    asm_out8(DX, AL);
L17C2:
    /* 17C2  mov	[si],cl */
    wb(pDS, SI, CL);
L17C4:
    /* 17C4  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L17C8:
    /* 17C8  out	dx,al */
    asm_out8(DX, AL);
L17C9:
    /* 17C9  mov	[si],ch */
    wb(pDS, SI, CH);
L17CB:
    /* 17CB  inc	si */
    SI = (uint16_t)(SI + 1);
L17CC:
    /* 17CC  pop	cx */
    CX = pop16();
L17CD:
    /* 17CD  pop	bx */
    BX = pop16();
L17CE:
    /* 17CE  not	di */
    DI = (uint16_t)~DI;
L17D0:
    /* 17D0  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L17D2:
    /* 17D2  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L17D4:
    /* 17D4  and	bx,di */
    BX = (uint16_t)(BX & DI);
L17D6:
    /* 17D6  and	cx,di */
    CX = (uint16_t)(CX & DI);
L17D8:
    /* 17D8  not	di */
    DI = (uint16_t)~DI;
L17DA: /* eblt_col_24 */
    /* 17DA  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L17DE:
    /* 17DE  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L17E2:
    /* 17E2  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L17E5:
    /* 17E5  push	cx */
    push16(CX);
L17E6:
    /* 17E6  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L17EB:
    /* 17EB  ror	ax,cl */
    AX = ror16(AX, CL);
L17ED:
    /* 17ED  ror	dx,cl */
    DX = ror16(DX, CL);
L17EF:
    /* 17EF  pop	cx */
    CX = pop16();
L17F0:
    /* 17F0  push	ax */
    push16(AX);
L17F1:
    /* 17F1  push	dx */
    push16(DX);
L17F2:
    /* 17F2  and	ax,di */
    AX = (uint16_t)(AX & DI);
L17F4:
    /* 17F4  and	dx,di */
    DX = (uint16_t)(DX & DI);
L17F6:
    /* 17F6  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L17F8:
    /* 17F8  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L17FA:
    /* 17FA  mov	ax,bx */
    AX = BX;
L17FC:
    /* 17FC  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L17FE:
    /* 17FE  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1800:
    /* 1800  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1803:
    /* 1803  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1805:
    /* 1805  out	dx,ax */
    asm_out16(DX, AX);
L1806:
    /* 1806  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1809:
    /* 1809  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L180D:
    /* 180D  out	dx,ax */
    asm_out16(DX, AX);
L180E:
    /* 180E  mov	al,ah */
    AL = AH;
L1810:
    /* 1810  inc	dx */
    DX = (uint16_t)(DX + 1);
L1811:
    /* 1811  mov	ah,[si] */
    AH = rb(pDS, SI);
L1813:
    /* 1813  mov	[si],bl */
    wb(pDS, SI, BL);
L1815:
    /* 1815  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1819:
    /* 1819  out	dx,al */
    asm_out8(DX, AL);
L181A:
    /* 181A  mov	[si],bh */
    wb(pDS, SI, BH);
L181C:
    /* 181C  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1820:
    /* 1820  out	dx,al */
    asm_out8(DX, AL);
L1821:
    /* 1821  mov	[si],cl */
    wb(pDS, SI, CL);
L1823:
    /* 1823  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1827:
    /* 1827  out	dx,al */
    asm_out8(DX, AL);
L1828:
    /* 1828  mov	[si],ch */
    wb(pDS, SI, CH);
L182A:
    /* 182A  inc	si */
    SI = (uint16_t)(SI + 1);
L182B:
    /* 182B  pop	cx */
    CX = pop16();
L182C:
    /* 182C  pop	bx */
    BX = pop16();
L182D:
    /* 182D  not	di */
    DI = (uint16_t)~DI;
L182F:
    /* 182F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1831:
    /* 1831  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1833:
    /* 1833  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1835:
    /* 1835  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1837:
    /* 1837  not	di */
    DI = (uint16_t)~DI;
L1839: /* eblt_col_23 */
    /* 1839  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L183D:
    /* 183D  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1841:
    /* 1841  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1844:
    /* 1844  push	cx */
    push16(CX);
L1845:
    /* 1845  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L184A:
    /* 184A  ror	ax,cl */
    AX = ror16(AX, CL);
L184C:
    /* 184C  ror	dx,cl */
    DX = ror16(DX, CL);
L184E:
    /* 184E  pop	cx */
    CX = pop16();
L184F:
    /* 184F  push	ax */
    push16(AX);
L1850:
    /* 1850  push	dx */
    push16(DX);
L1851:
    /* 1851  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1853:
    /* 1853  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1855:
    /* 1855  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1857:
    /* 1857  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1859:
    /* 1859  mov	ax,bx */
    AX = BX;
L185B:
    /* 185B  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L185D:
    /* 185D  or	ah,al */
    AH = (uint8_t)(AH | AL);
L185F:
    /* 185F  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1862:
    /* 1862  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1864:
    /* 1864  out	dx,ax */
    asm_out16(DX, AX);
L1865:
    /* 1865  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1868:
    /* 1868  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L186C:
    /* 186C  out	dx,ax */
    asm_out16(DX, AX);
L186D:
    /* 186D  mov	al,ah */
    AL = AH;
L186F:
    /* 186F  inc	dx */
    DX = (uint16_t)(DX + 1);
L1870:
    /* 1870  mov	ah,[si] */
    AH = rb(pDS, SI);
L1872:
    /* 1872  mov	[si],bl */
    wb(pDS, SI, BL);
L1874:
    /* 1874  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1878:
    /* 1878  out	dx,al */
    asm_out8(DX, AL);
L1879:
    /* 1879  mov	[si],bh */
    wb(pDS, SI, BH);
L187B:
    /* 187B  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L187F:
    /* 187F  out	dx,al */
    asm_out8(DX, AL);
L1880:
    /* 1880  mov	[si],cl */
    wb(pDS, SI, CL);
L1882:
    /* 1882  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1886:
    /* 1886  out	dx,al */
    asm_out8(DX, AL);
L1887:
    /* 1887  mov	[si],ch */
    wb(pDS, SI, CH);
L1889:
    /* 1889  inc	si */
    SI = (uint16_t)(SI + 1);
L188A:
    /* 188A  pop	cx */
    CX = pop16();
L188B:
    /* 188B  pop	bx */
    BX = pop16();
L188C:
    /* 188C  not	di */
    DI = (uint16_t)~DI;
L188E:
    /* 188E  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1890:
    /* 1890  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1892:
    /* 1892  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1894:
    /* 1894  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1896:
    /* 1896  not	di */
    DI = (uint16_t)~DI;
L1898: /* eblt_col_22 */
    /* 1898  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L189C:
    /* 189C  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L18A0:
    /* 18A0  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L18A3:
    /* 18A3  push	cx */
    push16(CX);
L18A4:
    /* 18A4  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L18A9:
    /* 18A9  ror	ax,cl */
    AX = ror16(AX, CL);
L18AB:
    /* 18AB  ror	dx,cl */
    DX = ror16(DX, CL);
L18AD:
    /* 18AD  pop	cx */
    CX = pop16();
L18AE:
    /* 18AE  push	ax */
    push16(AX);
L18AF:
    /* 18AF  push	dx */
    push16(DX);
L18B0:
    /* 18B0  and	ax,di */
    AX = (uint16_t)(AX & DI);
L18B2:
    /* 18B2  and	dx,di */
    DX = (uint16_t)(DX & DI);
L18B4:
    /* 18B4  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L18B6:
    /* 18B6  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L18B8:
    /* 18B8  mov	ax,bx */
    AX = BX;
L18BA:
    /* 18BA  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L18BC:
    /* 18BC  or	ah,al */
    AH = (uint8_t)(AH | AL);
L18BE:
    /* 18BE  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L18C1:
    /* 18C1  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L18C3:
    /* 18C3  out	dx,ax */
    asm_out16(DX, AX);
L18C4:
    /* 18C4  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L18C7:
    /* 18C7  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L18CB:
    /* 18CB  out	dx,ax */
    asm_out16(DX, AX);
L18CC:
    /* 18CC  mov	al,ah */
    AL = AH;
L18CE:
    /* 18CE  inc	dx */
    DX = (uint16_t)(DX + 1);
L18CF:
    /* 18CF  mov	ah,[si] */
    AH = rb(pDS, SI);
L18D1:
    /* 18D1  mov	[si],bl */
    wb(pDS, SI, BL);
L18D3:
    /* 18D3  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L18D7:
    /* 18D7  out	dx,al */
    asm_out8(DX, AL);
L18D8:
    /* 18D8  mov	[si],bh */
    wb(pDS, SI, BH);
L18DA:
    /* 18DA  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L18DE:
    /* 18DE  out	dx,al */
    asm_out8(DX, AL);
L18DF:
    /* 18DF  mov	[si],cl */
    wb(pDS, SI, CL);
L18E1:
    /* 18E1  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L18E5:
    /* 18E5  out	dx,al */
    asm_out8(DX, AL);
L18E6:
    /* 18E6  mov	[si],ch */
    wb(pDS, SI, CH);
L18E8:
    /* 18E8  inc	si */
    SI = (uint16_t)(SI + 1);
L18E9:
    /* 18E9  pop	cx */
    CX = pop16();
L18EA:
    /* 18EA  pop	bx */
    BX = pop16();
L18EB:
    /* 18EB  not	di */
    DI = (uint16_t)~DI;
L18ED:
    /* 18ED  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L18EF:
    /* 18EF  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L18F1:
    /* 18F1  and	bx,di */
    BX = (uint16_t)(BX & DI);
L18F3:
    /* 18F3  and	cx,di */
    CX = (uint16_t)(CX & DI);
L18F5:
    /* 18F5  not	di */
    DI = (uint16_t)~DI;
L18F7: /* eblt_col_21 */
    /* 18F7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L18FB:
    /* 18FB  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L18FF:
    /* 18FF  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1902:
    /* 1902  push	cx */
    push16(CX);
L1903:
    /* 1903  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1908:
    /* 1908  ror	ax,cl */
    AX = ror16(AX, CL);
L190A:
    /* 190A  ror	dx,cl */
    DX = ror16(DX, CL);
L190C:
    /* 190C  pop	cx */
    CX = pop16();
L190D:
    /* 190D  push	ax */
    push16(AX);
L190E:
    /* 190E  push	dx */
    push16(DX);
L190F:
    /* 190F  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1911:
    /* 1911  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1913:
    /* 1913  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1915:
    /* 1915  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1917:
    /* 1917  mov	ax,bx */
    AX = BX;
L1919:
    /* 1919  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L191B:
    /* 191B  or	ah,al */
    AH = (uint8_t)(AH | AL);
L191D:
    /* 191D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1920:
    /* 1920  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1922:
    /* 1922  out	dx,ax */
    asm_out16(DX, AX);
L1923:
    /* 1923  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1926:
    /* 1926  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L192A:
    /* 192A  out	dx,ax */
    asm_out16(DX, AX);
L192B:
    /* 192B  mov	al,ah */
    AL = AH;
L192D:
    /* 192D  inc	dx */
    DX = (uint16_t)(DX + 1);
L192E:
    /* 192E  mov	ah,[si] */
    AH = rb(pDS, SI);
L1930:
    /* 1930  mov	[si],bl */
    wb(pDS, SI, BL);
L1932:
    /* 1932  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1936:
    /* 1936  out	dx,al */
    asm_out8(DX, AL);
L1937:
    /* 1937  mov	[si],bh */
    wb(pDS, SI, BH);
L1939:
    /* 1939  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L193D:
    /* 193D  out	dx,al */
    asm_out8(DX, AL);
L193E:
    /* 193E  mov	[si],cl */
    wb(pDS, SI, CL);
L1940:
    /* 1940  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1944:
    /* 1944  out	dx,al */
    asm_out8(DX, AL);
L1945:
    /* 1945  mov	[si],ch */
    wb(pDS, SI, CH);
L1947:
    /* 1947  inc	si */
    SI = (uint16_t)(SI + 1);
L1948:
    /* 1948  pop	cx */
    CX = pop16();
L1949:
    /* 1949  pop	bx */
    BX = pop16();
L194A:
    /* 194A  not	di */
    DI = (uint16_t)~DI;
L194C:
    /* 194C  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L194E:
    /* 194E  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1950:
    /* 1950  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1952:
    /* 1952  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1954:
    /* 1954  not	di */
    DI = (uint16_t)~DI;
L1956: /* eblt_col_20 */
    /* 1956  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L195A:
    /* 195A  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L195E:
    /* 195E  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1961:
    /* 1961  push	cx */
    push16(CX);
L1962:
    /* 1962  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1967:
    /* 1967  ror	ax,cl */
    AX = ror16(AX, CL);
L1969:
    /* 1969  ror	dx,cl */
    DX = ror16(DX, CL);
L196B:
    /* 196B  pop	cx */
    CX = pop16();
L196C:
    /* 196C  push	ax */
    push16(AX);
L196D:
    /* 196D  push	dx */
    push16(DX);
L196E:
    /* 196E  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1970:
    /* 1970  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1972:
    /* 1972  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1974:
    /* 1974  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1976:
    /* 1976  mov	ax,bx */
    AX = BX;
L1978:
    /* 1978  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L197A:
    /* 197A  or	ah,al */
    AH = (uint8_t)(AH | AL);
L197C:
    /* 197C  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L197F:
    /* 197F  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1981:
    /* 1981  out	dx,ax */
    asm_out16(DX, AX);
L1982:
    /* 1982  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1985:
    /* 1985  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1989:
    /* 1989  out	dx,ax */
    asm_out16(DX, AX);
L198A:
    /* 198A  mov	al,ah */
    AL = AH;
L198C:
    /* 198C  inc	dx */
    DX = (uint16_t)(DX + 1);
L198D:
    /* 198D  mov	ah,[si] */
    AH = rb(pDS, SI);
L198F:
    /* 198F  mov	[si],bl */
    wb(pDS, SI, BL);
L1991:
    /* 1991  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1995:
    /* 1995  out	dx,al */
    asm_out8(DX, AL);
L1996:
    /* 1996  mov	[si],bh */
    wb(pDS, SI, BH);
L1998:
    /* 1998  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L199C:
    /* 199C  out	dx,al */
    asm_out8(DX, AL);
L199D:
    /* 199D  mov	[si],cl */
    wb(pDS, SI, CL);
L199F:
    /* 199F  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L19A3:
    /* 19A3  out	dx,al */
    asm_out8(DX, AL);
L19A4:
    /* 19A4  mov	[si],ch */
    wb(pDS, SI, CH);
L19A6:
    /* 19A6  inc	si */
    SI = (uint16_t)(SI + 1);
L19A7:
    /* 19A7  pop	cx */
    CX = pop16();
L19A8:
    /* 19A8  pop	bx */
    BX = pop16();
L19A9:
    /* 19A9  not	di */
    DI = (uint16_t)~DI;
L19AB:
    /* 19AB  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L19AD:
    /* 19AD  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L19AF:
    /* 19AF  and	bx,di */
    BX = (uint16_t)(BX & DI);
L19B1:
    /* 19B1  and	cx,di */
    CX = (uint16_t)(CX & DI);
L19B3:
    /* 19B3  not	di */
    DI = (uint16_t)~DI;
L19B5: /* eblt_col_19 */
    /* 19B5  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L19B9:
    /* 19B9  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L19BD:
    /* 19BD  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L19C0:
    /* 19C0  push	cx */
    push16(CX);
L19C1:
    /* 19C1  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L19C6:
    /* 19C6  ror	ax,cl */
    AX = ror16(AX, CL);
L19C8:
    /* 19C8  ror	dx,cl */
    DX = ror16(DX, CL);
L19CA:
    /* 19CA  pop	cx */
    CX = pop16();
L19CB:
    /* 19CB  push	ax */
    push16(AX);
L19CC:
    /* 19CC  push	dx */
    push16(DX);
L19CD:
    /* 19CD  and	ax,di */
    AX = (uint16_t)(AX & DI);
L19CF:
    /* 19CF  and	dx,di */
    DX = (uint16_t)(DX & DI);
L19D1:
    /* 19D1  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L19D3:
    /* 19D3  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L19D5:
    /* 19D5  mov	ax,bx */
    AX = BX;
L19D7:
    /* 19D7  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L19D9:
    /* 19D9  or	ah,al */
    AH = (uint8_t)(AH | AL);
L19DB:
    /* 19DB  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L19DE:
    /* 19DE  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L19E0:
    /* 19E0  out	dx,ax */
    asm_out16(DX, AX);
L19E1:
    /* 19E1  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L19E4:
    /* 19E4  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L19E8:
    /* 19E8  out	dx,ax */
    asm_out16(DX, AX);
L19E9:
    /* 19E9  mov	al,ah */
    AL = AH;
L19EB:
    /* 19EB  inc	dx */
    DX = (uint16_t)(DX + 1);
L19EC:
    /* 19EC  mov	ah,[si] */
    AH = rb(pDS, SI);
L19EE:
    /* 19EE  mov	[si],bl */
    wb(pDS, SI, BL);
L19F0:
    /* 19F0  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L19F4:
    /* 19F4  out	dx,al */
    asm_out8(DX, AL);
L19F5:
    /* 19F5  mov	[si],bh */
    wb(pDS, SI, BH);
L19F7:
    /* 19F7  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L19FB:
    /* 19FB  out	dx,al */
    asm_out8(DX, AL);
L19FC:
    /* 19FC  mov	[si],cl */
    wb(pDS, SI, CL);
L19FE:
    /* 19FE  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1A02:
    /* 1A02  out	dx,al */
    asm_out8(DX, AL);
L1A03:
    /* 1A03  mov	[si],ch */
    wb(pDS, SI, CH);
L1A05:
    /* 1A05  inc	si */
    SI = (uint16_t)(SI + 1);
L1A06:
    /* 1A06  pop	cx */
    CX = pop16();
L1A07:
    /* 1A07  pop	bx */
    BX = pop16();
L1A08:
    /* 1A08  not	di */
    DI = (uint16_t)~DI;
L1A0A:
    /* 1A0A  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1A0C:
    /* 1A0C  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1A0E:
    /* 1A0E  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1A10:
    /* 1A10  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1A12:
    /* 1A12  not	di */
    DI = (uint16_t)~DI;
L1A14: /* eblt_col_18 */
    /* 1A14  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1A18:
    /* 1A18  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1A1C:
    /* 1A1C  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1A1F:
    /* 1A1F  push	cx */
    push16(CX);
L1A20:
    /* 1A20  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1A25:
    /* 1A25  ror	ax,cl */
    AX = ror16(AX, CL);
L1A27:
    /* 1A27  ror	dx,cl */
    DX = ror16(DX, CL);
L1A29:
    /* 1A29  pop	cx */
    CX = pop16();
L1A2A:
    /* 1A2A  push	ax */
    push16(AX);
L1A2B:
    /* 1A2B  push	dx */
    push16(DX);
L1A2C:
    /* 1A2C  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1A2E:
    /* 1A2E  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1A30:
    /* 1A30  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1A32:
    /* 1A32  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1A34:
    /* 1A34  mov	ax,bx */
    AX = BX;
L1A36:
    /* 1A36  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1A38:
    /* 1A38  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1A3A:
    /* 1A3A  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1A3D:
    /* 1A3D  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1A3F:
    /* 1A3F  out	dx,ax */
    asm_out16(DX, AX);
L1A40:
    /* 1A40  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1A43:
    /* 1A43  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1A47:
    /* 1A47  out	dx,ax */
    asm_out16(DX, AX);
L1A48:
    /* 1A48  mov	al,ah */
    AL = AH;
L1A4A:
    /* 1A4A  inc	dx */
    DX = (uint16_t)(DX + 1);
L1A4B:
    /* 1A4B  mov	ah,[si] */
    AH = rb(pDS, SI);
L1A4D:
    /* 1A4D  mov	[si],bl */
    wb(pDS, SI, BL);
L1A4F:
    /* 1A4F  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1A53:
    /* 1A53  out	dx,al */
    asm_out8(DX, AL);
L1A54:
    /* 1A54  mov	[si],bh */
    wb(pDS, SI, BH);
L1A56:
    /* 1A56  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1A5A:
    /* 1A5A  out	dx,al */
    asm_out8(DX, AL);
L1A5B:
    /* 1A5B  mov	[si],cl */
    wb(pDS, SI, CL);
L1A5D:
    /* 1A5D  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1A61:
    /* 1A61  out	dx,al */
    asm_out8(DX, AL);
L1A62:
    /* 1A62  mov	[si],ch */
    wb(pDS, SI, CH);
L1A64:
    /* 1A64  inc	si */
    SI = (uint16_t)(SI + 1);
L1A65:
    /* 1A65  pop	cx */
    CX = pop16();
L1A66:
    /* 1A66  pop	bx */
    BX = pop16();
L1A67:
    /* 1A67  not	di */
    DI = (uint16_t)~DI;
L1A69:
    /* 1A69  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1A6B:
    /* 1A6B  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1A6D:
    /* 1A6D  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1A6F:
    /* 1A6F  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1A71:
    /* 1A71  not	di */
    DI = (uint16_t)~DI;
L1A73: /* eblt_col_17 */
    /* 1A73  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1A77:
    /* 1A77  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1A7B:
    /* 1A7B  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1A7E:
    /* 1A7E  push	cx */
    push16(CX);
L1A7F:
    /* 1A7F  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1A84:
    /* 1A84  ror	ax,cl */
    AX = ror16(AX, CL);
L1A86:
    /* 1A86  ror	dx,cl */
    DX = ror16(DX, CL);
L1A88:
    /* 1A88  pop	cx */
    CX = pop16();
L1A89:
    /* 1A89  push	ax */
    push16(AX);
L1A8A:
    /* 1A8A  push	dx */
    push16(DX);
L1A8B:
    /* 1A8B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1A8D:
    /* 1A8D  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1A8F:
    /* 1A8F  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1A91:
    /* 1A91  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1A93:
    /* 1A93  mov	ax,bx */
    AX = BX;
L1A95:
    /* 1A95  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1A97:
    /* 1A97  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1A99:
    /* 1A99  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1A9C:
    /* 1A9C  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1A9E:
    /* 1A9E  out	dx,ax */
    asm_out16(DX, AX);
L1A9F:
    /* 1A9F  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1AA2:
    /* 1AA2  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1AA6:
    /* 1AA6  out	dx,ax */
    asm_out16(DX, AX);
L1AA7:
    /* 1AA7  mov	al,ah */
    AL = AH;
L1AA9:
    /* 1AA9  inc	dx */
    DX = (uint16_t)(DX + 1);
L1AAA:
    /* 1AAA  mov	ah,[si] */
    AH = rb(pDS, SI);
L1AAC:
    /* 1AAC  mov	[si],bl */
    wb(pDS, SI, BL);
L1AAE:
    /* 1AAE  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1AB2:
    /* 1AB2  out	dx,al */
    asm_out8(DX, AL);
L1AB3:
    /* 1AB3  mov	[si],bh */
    wb(pDS, SI, BH);
L1AB5:
    /* 1AB5  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1AB9:
    /* 1AB9  out	dx,al */
    asm_out8(DX, AL);
L1ABA:
    /* 1ABA  mov	[si],cl */
    wb(pDS, SI, CL);
L1ABC:
    /* 1ABC  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1AC0:
    /* 1AC0  out	dx,al */
    asm_out8(DX, AL);
L1AC1:
    /* 1AC1  mov	[si],ch */
    wb(pDS, SI, CH);
L1AC3:
    /* 1AC3  inc	si */
    SI = (uint16_t)(SI + 1);
L1AC4:
    /* 1AC4  pop	cx */
    CX = pop16();
L1AC5:
    /* 1AC5  pop	bx */
    BX = pop16();
L1AC6:
    /* 1AC6  not	di */
    DI = (uint16_t)~DI;
L1AC8:
    /* 1AC8  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1ACA:
    /* 1ACA  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1ACC:
    /* 1ACC  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1ACE:
    /* 1ACE  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1AD0:
    /* 1AD0  not	di */
    DI = (uint16_t)~DI;
L1AD2: /* eblt_col_16 */
    /* 1AD2  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1AD6:
    /* 1AD6  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1ADA:
    /* 1ADA  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1ADD:
    /* 1ADD  push	cx */
    push16(CX);
L1ADE:
    /* 1ADE  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1AE3:
    /* 1AE3  ror	ax,cl */
    AX = ror16(AX, CL);
L1AE5:
    /* 1AE5  ror	dx,cl */
    DX = ror16(DX, CL);
L1AE7:
    /* 1AE7  pop	cx */
    CX = pop16();
L1AE8:
    /* 1AE8  push	ax */
    push16(AX);
L1AE9:
    /* 1AE9  push	dx */
    push16(DX);
L1AEA:
    /* 1AEA  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1AEC:
    /* 1AEC  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1AEE:
    /* 1AEE  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1AF0:
    /* 1AF0  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1AF2:
    /* 1AF2  mov	ax,bx */
    AX = BX;
L1AF4:
    /* 1AF4  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1AF6:
    /* 1AF6  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1AF8:
    /* 1AF8  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1AFB:
    /* 1AFB  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1AFD:
    /* 1AFD  out	dx,ax */
    asm_out16(DX, AX);
L1AFE:
    /* 1AFE  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1B01:
    /* 1B01  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1B05:
    /* 1B05  out	dx,ax */
    asm_out16(DX, AX);
L1B06:
    /* 1B06  mov	al,ah */
    AL = AH;
L1B08:
    /* 1B08  inc	dx */
    DX = (uint16_t)(DX + 1);
L1B09:
    /* 1B09  mov	ah,[si] */
    AH = rb(pDS, SI);
L1B0B:
    /* 1B0B  mov	[si],bl */
    wb(pDS, SI, BL);
L1B0D:
    /* 1B0D  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1B11:
    /* 1B11  out	dx,al */
    asm_out8(DX, AL);
L1B12:
    /* 1B12  mov	[si],bh */
    wb(pDS, SI, BH);
L1B14:
    /* 1B14  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1B18:
    /* 1B18  out	dx,al */
    asm_out8(DX, AL);
L1B19:
    /* 1B19  mov	[si],cl */
    wb(pDS, SI, CL);
L1B1B:
    /* 1B1B  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1B1F:
    /* 1B1F  out	dx,al */
    asm_out8(DX, AL);
L1B20:
    /* 1B20  mov	[si],ch */
    wb(pDS, SI, CH);
L1B22:
    /* 1B22  inc	si */
    SI = (uint16_t)(SI + 1);
L1B23:
    /* 1B23  pop	cx */
    CX = pop16();
L1B24:
    /* 1B24  pop	bx */
    BX = pop16();
L1B25:
    /* 1B25  not	di */
    DI = (uint16_t)~DI;
L1B27:
    /* 1B27  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1B29:
    /* 1B29  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1B2B:
    /* 1B2B  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1B2D:
    /* 1B2D  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1B2F:
    /* 1B2F  not	di */
    DI = (uint16_t)~DI;
L1B31: /* eblt_col_15 */
    /* 1B31  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1B35:
    /* 1B35  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1B39:
    /* 1B39  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1B3C:
    /* 1B3C  push	cx */
    push16(CX);
L1B3D:
    /* 1B3D  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1B42:
    /* 1B42  ror	ax,cl */
    AX = ror16(AX, CL);
L1B44:
    /* 1B44  ror	dx,cl */
    DX = ror16(DX, CL);
L1B46:
    /* 1B46  pop	cx */
    CX = pop16();
L1B47:
    /* 1B47  push	ax */
    push16(AX);
L1B48:
    /* 1B48  push	dx */
    push16(DX);
L1B49:
    /* 1B49  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1B4B:
    /* 1B4B  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1B4D:
    /* 1B4D  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1B4F:
    /* 1B4F  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1B51:
    /* 1B51  mov	ax,bx */
    AX = BX;
L1B53:
    /* 1B53  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1B55:
    /* 1B55  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1B57:
    /* 1B57  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1B5A:
    /* 1B5A  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1B5C:
    /* 1B5C  out	dx,ax */
    asm_out16(DX, AX);
L1B5D:
    /* 1B5D  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1B60:
    /* 1B60  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1B64:
    /* 1B64  out	dx,ax */
    asm_out16(DX, AX);
L1B65:
    /* 1B65  mov	al,ah */
    AL = AH;
L1B67:
    /* 1B67  inc	dx */
    DX = (uint16_t)(DX + 1);
L1B68:
    /* 1B68  mov	ah,[si] */
    AH = rb(pDS, SI);
L1B6A:
    /* 1B6A  mov	[si],bl */
    wb(pDS, SI, BL);
L1B6C:
    /* 1B6C  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1B70:
    /* 1B70  out	dx,al */
    asm_out8(DX, AL);
L1B71:
    /* 1B71  mov	[si],bh */
    wb(pDS, SI, BH);
L1B73:
    /* 1B73  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1B77:
    /* 1B77  out	dx,al */
    asm_out8(DX, AL);
L1B78:
    /* 1B78  mov	[si],cl */
    wb(pDS, SI, CL);
L1B7A:
    /* 1B7A  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1B7E:
    /* 1B7E  out	dx,al */
    asm_out8(DX, AL);
L1B7F:
    /* 1B7F  mov	[si],ch */
    wb(pDS, SI, CH);
L1B81:
    /* 1B81  inc	si */
    SI = (uint16_t)(SI + 1);
L1B82:
    /* 1B82  pop	cx */
    CX = pop16();
L1B83:
    /* 1B83  pop	bx */
    BX = pop16();
L1B84:
    /* 1B84  not	di */
    DI = (uint16_t)~DI;
L1B86:
    /* 1B86  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1B88:
    /* 1B88  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1B8A:
    /* 1B8A  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1B8C:
    /* 1B8C  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1B8E:
    /* 1B8E  not	di */
    DI = (uint16_t)~DI;
L1B90: /* eblt_col_14 */
    /* 1B90  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1B94:
    /* 1B94  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1B98:
    /* 1B98  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1B9B:
    /* 1B9B  push	cx */
    push16(CX);
L1B9C:
    /* 1B9C  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1BA1:
    /* 1BA1  ror	ax,cl */
    AX = ror16(AX, CL);
L1BA3:
    /* 1BA3  ror	dx,cl */
    DX = ror16(DX, CL);
L1BA5:
    /* 1BA5  pop	cx */
    CX = pop16();
L1BA6:
    /* 1BA6  push	ax */
    push16(AX);
L1BA7:
    /* 1BA7  push	dx */
    push16(DX);
L1BA8:
    /* 1BA8  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1BAA:
    /* 1BAA  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1BAC:
    /* 1BAC  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1BAE:
    /* 1BAE  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1BB0:
    /* 1BB0  mov	ax,bx */
    AX = BX;
L1BB2:
    /* 1BB2  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1BB4:
    /* 1BB4  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1BB6:
    /* 1BB6  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1BB9:
    /* 1BB9  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1BBB:
    /* 1BBB  out	dx,ax */
    asm_out16(DX, AX);
L1BBC:
    /* 1BBC  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1BBF:
    /* 1BBF  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1BC3:
    /* 1BC3  out	dx,ax */
    asm_out16(DX, AX);
L1BC4:
    /* 1BC4  mov	al,ah */
    AL = AH;
L1BC6:
    /* 1BC6  inc	dx */
    DX = (uint16_t)(DX + 1);
L1BC7:
    /* 1BC7  mov	ah,[si] */
    AH = rb(pDS, SI);
L1BC9:
    /* 1BC9  mov	[si],bl */
    wb(pDS, SI, BL);
L1BCB:
    /* 1BCB  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1BCF:
    /* 1BCF  out	dx,al */
    asm_out8(DX, AL);
L1BD0:
    /* 1BD0  mov	[si],bh */
    wb(pDS, SI, BH);
L1BD2:
    /* 1BD2  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1BD6:
    /* 1BD6  out	dx,al */
    asm_out8(DX, AL);
L1BD7:
    /* 1BD7  mov	[si],cl */
    wb(pDS, SI, CL);
L1BD9:
    /* 1BD9  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1BDD:
    /* 1BDD  out	dx,al */
    asm_out8(DX, AL);
L1BDE:
    /* 1BDE  mov	[si],ch */
    wb(pDS, SI, CH);
L1BE0:
    /* 1BE0  inc	si */
    SI = (uint16_t)(SI + 1);
L1BE1:
    /* 1BE1  pop	cx */
    CX = pop16();
L1BE2:
    /* 1BE2  pop	bx */
    BX = pop16();
L1BE3:
    /* 1BE3  not	di */
    DI = (uint16_t)~DI;
L1BE5:
    /* 1BE5  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1BE7:
    /* 1BE7  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1BE9:
    /* 1BE9  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1BEB:
    /* 1BEB  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1BED:
    /* 1BED  not	di */
    DI = (uint16_t)~DI;
L1BEF: /* eblt_col_13 */
    /* 1BEF  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1BF3:
    /* 1BF3  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1BF7:
    /* 1BF7  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1BFA:
    /* 1BFA  push	cx */
    push16(CX);
L1BFB:
    /* 1BFB  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1C00:
    /* 1C00  ror	ax,cl */
    AX = ror16(AX, CL);
L1C02:
    /* 1C02  ror	dx,cl */
    DX = ror16(DX, CL);
L1C04:
    /* 1C04  pop	cx */
    CX = pop16();
L1C05:
    /* 1C05  push	ax */
    push16(AX);
L1C06:
    /* 1C06  push	dx */
    push16(DX);
L1C07:
    /* 1C07  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1C09:
    /* 1C09  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1C0B:
    /* 1C0B  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1C0D:
    /* 1C0D  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1C0F:
    /* 1C0F  mov	ax,bx */
    AX = BX;
L1C11:
    /* 1C11  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1C13:
    /* 1C13  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1C15:
    /* 1C15  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1C18:
    /* 1C18  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1C1A:
    /* 1C1A  out	dx,ax */
    asm_out16(DX, AX);
L1C1B:
    /* 1C1B  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1C1E:
    /* 1C1E  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1C22:
    /* 1C22  out	dx,ax */
    asm_out16(DX, AX);
L1C23:
    /* 1C23  mov	al,ah */
    AL = AH;
L1C25:
    /* 1C25  inc	dx */
    DX = (uint16_t)(DX + 1);
L1C26:
    /* 1C26  mov	ah,[si] */
    AH = rb(pDS, SI);
L1C28:
    /* 1C28  mov	[si],bl */
    wb(pDS, SI, BL);
L1C2A:
    /* 1C2A  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1C2E:
    /* 1C2E  out	dx,al */
    asm_out8(DX, AL);
L1C2F:
    /* 1C2F  mov	[si],bh */
    wb(pDS, SI, BH);
L1C31:
    /* 1C31  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1C35:
    /* 1C35  out	dx,al */
    asm_out8(DX, AL);
L1C36:
    /* 1C36  mov	[si],cl */
    wb(pDS, SI, CL);
L1C38:
    /* 1C38  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1C3C:
    /* 1C3C  out	dx,al */
    asm_out8(DX, AL);
L1C3D:
    /* 1C3D  mov	[si],ch */
    wb(pDS, SI, CH);
L1C3F:
    /* 1C3F  inc	si */
    SI = (uint16_t)(SI + 1);
L1C40:
    /* 1C40  pop	cx */
    CX = pop16();
L1C41:
    /* 1C41  pop	bx */
    BX = pop16();
L1C42:
    /* 1C42  not	di */
    DI = (uint16_t)~DI;
L1C44:
    /* 1C44  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1C46:
    /* 1C46  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1C48:
    /* 1C48  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1C4A:
    /* 1C4A  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1C4C:
    /* 1C4C  not	di */
    DI = (uint16_t)~DI;
L1C4E: /* eblt_col_12 */
    /* 1C4E  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1C52:
    /* 1C52  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1C56:
    /* 1C56  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1C59:
    /* 1C59  push	cx */
    push16(CX);
L1C5A:
    /* 1C5A  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1C5F:
    /* 1C5F  ror	ax,cl */
    AX = ror16(AX, CL);
L1C61:
    /* 1C61  ror	dx,cl */
    DX = ror16(DX, CL);
L1C63:
    /* 1C63  pop	cx */
    CX = pop16();
L1C64:
    /* 1C64  push	ax */
    push16(AX);
L1C65:
    /* 1C65  push	dx */
    push16(DX);
L1C66:
    /* 1C66  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1C68:
    /* 1C68  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1C6A:
    /* 1C6A  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1C6C:
    /* 1C6C  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1C6E:
    /* 1C6E  mov	ax,bx */
    AX = BX;
L1C70:
    /* 1C70  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1C72:
    /* 1C72  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1C74:
    /* 1C74  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1C77:
    /* 1C77  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1C79:
    /* 1C79  out	dx,ax */
    asm_out16(DX, AX);
L1C7A:
    /* 1C7A  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1C7D:
    /* 1C7D  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1C81:
    /* 1C81  out	dx,ax */
    asm_out16(DX, AX);
L1C82:
    /* 1C82  mov	al,ah */
    AL = AH;
L1C84:
    /* 1C84  inc	dx */
    DX = (uint16_t)(DX + 1);
L1C85:
    /* 1C85  mov	ah,[si] */
    AH = rb(pDS, SI);
L1C87:
    /* 1C87  mov	[si],bl */
    wb(pDS, SI, BL);
L1C89:
    /* 1C89  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1C8D:
    /* 1C8D  out	dx,al */
    asm_out8(DX, AL);
L1C8E:
    /* 1C8E  mov	[si],bh */
    wb(pDS, SI, BH);
L1C90:
    /* 1C90  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1C94:
    /* 1C94  out	dx,al */
    asm_out8(DX, AL);
L1C95:
    /* 1C95  mov	[si],cl */
    wb(pDS, SI, CL);
L1C97:
    /* 1C97  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1C9B:
    /* 1C9B  out	dx,al */
    asm_out8(DX, AL);
L1C9C:
    /* 1C9C  mov	[si],ch */
    wb(pDS, SI, CH);
L1C9E:
    /* 1C9E  inc	si */
    SI = (uint16_t)(SI + 1);
L1C9F:
    /* 1C9F  pop	cx */
    CX = pop16();
L1CA0:
    /* 1CA0  pop	bx */
    BX = pop16();
L1CA1:
    /* 1CA1  not	di */
    DI = (uint16_t)~DI;
L1CA3:
    /* 1CA3  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1CA5:
    /* 1CA5  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1CA7:
    /* 1CA7  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1CA9:
    /* 1CA9  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1CAB:
    /* 1CAB  not	di */
    DI = (uint16_t)~DI;
L1CAD: /* eblt_col_11 */
    /* 1CAD  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1CB1:
    /* 1CB1  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1CB5:
    /* 1CB5  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1CB8:
    /* 1CB8  push	cx */
    push16(CX);
L1CB9:
    /* 1CB9  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1CBE:
    /* 1CBE  ror	ax,cl */
    AX = ror16(AX, CL);
L1CC0:
    /* 1CC0  ror	dx,cl */
    DX = ror16(DX, CL);
L1CC2:
    /* 1CC2  pop	cx */
    CX = pop16();
L1CC3:
    /* 1CC3  push	ax */
    push16(AX);
L1CC4:
    /* 1CC4  push	dx */
    push16(DX);
L1CC5:
    /* 1CC5  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1CC7:
    /* 1CC7  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1CC9:
    /* 1CC9  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1CCB:
    /* 1CCB  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1CCD:
    /* 1CCD  mov	ax,bx */
    AX = BX;
L1CCF:
    /* 1CCF  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1CD1:
    /* 1CD1  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1CD3:
    /* 1CD3  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1CD6:
    /* 1CD6  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1CD8:
    /* 1CD8  out	dx,ax */
    asm_out16(DX, AX);
L1CD9:
    /* 1CD9  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1CDC:
    /* 1CDC  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1CE0:
    /* 1CE0  out	dx,ax */
    asm_out16(DX, AX);
L1CE1:
    /* 1CE1  mov	al,ah */
    AL = AH;
L1CE3:
    /* 1CE3  inc	dx */
    DX = (uint16_t)(DX + 1);
L1CE4:
    /* 1CE4  mov	ah,[si] */
    AH = rb(pDS, SI);
L1CE6:
    /* 1CE6  mov	[si],bl */
    wb(pDS, SI, BL);
L1CE8:
    /* 1CE8  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1CEC:
    /* 1CEC  out	dx,al */
    asm_out8(DX, AL);
L1CED:
    /* 1CED  mov	[si],bh */
    wb(pDS, SI, BH);
L1CEF:
    /* 1CEF  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1CF3:
    /* 1CF3  out	dx,al */
    asm_out8(DX, AL);
L1CF4:
    /* 1CF4  mov	[si],cl */
    wb(pDS, SI, CL);
L1CF6:
    /* 1CF6  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1CFA:
    /* 1CFA  out	dx,al */
    asm_out8(DX, AL);
L1CFB:
    /* 1CFB  mov	[si],ch */
    wb(pDS, SI, CH);
L1CFD:
    /* 1CFD  inc	si */
    SI = (uint16_t)(SI + 1);
L1CFE:
    /* 1CFE  pop	cx */
    CX = pop16();
L1CFF:
    /* 1CFF  pop	bx */
    BX = pop16();
L1D00:
    /* 1D00  not	di */
    DI = (uint16_t)~DI;
L1D02:
    /* 1D02  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1D04:
    /* 1D04  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1D06:
    /* 1D06  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1D08:
    /* 1D08  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1D0A:
    /* 1D0A  not	di */
    DI = (uint16_t)~DI;
L1D0C: /* eblt_col_10 */
    /* 1D0C  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1D10:
    /* 1D10  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1D14:
    /* 1D14  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1D17:
    /* 1D17  push	cx */
    push16(CX);
L1D18:
    /* 1D18  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1D1D:
    /* 1D1D  ror	ax,cl */
    AX = ror16(AX, CL);
L1D1F:
    /* 1D1F  ror	dx,cl */
    DX = ror16(DX, CL);
L1D21:
    /* 1D21  pop	cx */
    CX = pop16();
L1D22:
    /* 1D22  push	ax */
    push16(AX);
L1D23:
    /* 1D23  push	dx */
    push16(DX);
L1D24:
    /* 1D24  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1D26:
    /* 1D26  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1D28:
    /* 1D28  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1D2A:
    /* 1D2A  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1D2C:
    /* 1D2C  mov	ax,bx */
    AX = BX;
L1D2E:
    /* 1D2E  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1D30:
    /* 1D30  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1D32:
    /* 1D32  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1D35:
    /* 1D35  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1D37:
    /* 1D37  out	dx,ax */
    asm_out16(DX, AX);
L1D38:
    /* 1D38  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1D3B:
    /* 1D3B  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1D3F:
    /* 1D3F  out	dx,ax */
    asm_out16(DX, AX);
L1D40:
    /* 1D40  mov	al,ah */
    AL = AH;
L1D42:
    /* 1D42  inc	dx */
    DX = (uint16_t)(DX + 1);
L1D43:
    /* 1D43  mov	ah,[si] */
    AH = rb(pDS, SI);
L1D45:
    /* 1D45  mov	[si],bl */
    wb(pDS, SI, BL);
L1D47:
    /* 1D47  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1D4B:
    /* 1D4B  out	dx,al */
    asm_out8(DX, AL);
L1D4C:
    /* 1D4C  mov	[si],bh */
    wb(pDS, SI, BH);
L1D4E:
    /* 1D4E  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1D52:
    /* 1D52  out	dx,al */
    asm_out8(DX, AL);
L1D53:
    /* 1D53  mov	[si],cl */
    wb(pDS, SI, CL);
L1D55:
    /* 1D55  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1D59:
    /* 1D59  out	dx,al */
    asm_out8(DX, AL);
L1D5A:
    /* 1D5A  mov	[si],ch */
    wb(pDS, SI, CH);
L1D5C:
    /* 1D5C  inc	si */
    SI = (uint16_t)(SI + 1);
L1D5D:
    /* 1D5D  pop	cx */
    CX = pop16();
L1D5E:
    /* 1D5E  pop	bx */
    BX = pop16();
L1D5F:
    /* 1D5F  not	di */
    DI = (uint16_t)~DI;
L1D61:
    /* 1D61  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1D63:
    /* 1D63  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1D65:
    /* 1D65  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1D67:
    /* 1D67  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1D69:
    /* 1D69  not	di */
    DI = (uint16_t)~DI;
L1D6B: /* eblt_col_9 */
    /* 1D6B  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1D6F:
    /* 1D6F  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1D73:
    /* 1D73  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1D76:
    /* 1D76  push	cx */
    push16(CX);
L1D77:
    /* 1D77  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1D7C:
    /* 1D7C  ror	ax,cl */
    AX = ror16(AX, CL);
L1D7E:
    /* 1D7E  ror	dx,cl */
    DX = ror16(DX, CL);
L1D80:
    /* 1D80  pop	cx */
    CX = pop16();
L1D81:
    /* 1D81  push	ax */
    push16(AX);
L1D82:
    /* 1D82  push	dx */
    push16(DX);
L1D83:
    /* 1D83  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1D85:
    /* 1D85  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1D87:
    /* 1D87  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1D89:
    /* 1D89  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1D8B:
    /* 1D8B  mov	ax,bx */
    AX = BX;
L1D8D:
    /* 1D8D  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1D8F:
    /* 1D8F  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1D91:
    /* 1D91  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1D94:
    /* 1D94  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1D96:
    /* 1D96  out	dx,ax */
    asm_out16(DX, AX);
L1D97:
    /* 1D97  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1D9A:
    /* 1D9A  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1D9E:
    /* 1D9E  out	dx,ax */
    asm_out16(DX, AX);
L1D9F:
    /* 1D9F  mov	al,ah */
    AL = AH;
L1DA1:
    /* 1DA1  inc	dx */
    DX = (uint16_t)(DX + 1);
L1DA2:
    /* 1DA2  mov	ah,[si] */
    AH = rb(pDS, SI);
L1DA4:
    /* 1DA4  mov	[si],bl */
    wb(pDS, SI, BL);
L1DA6:
    /* 1DA6  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1DAA:
    /* 1DAA  out	dx,al */
    asm_out8(DX, AL);
L1DAB:
    /* 1DAB  mov	[si],bh */
    wb(pDS, SI, BH);
L1DAD:
    /* 1DAD  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1DB1:
    /* 1DB1  out	dx,al */
    asm_out8(DX, AL);
L1DB2:
    /* 1DB2  mov	[si],cl */
    wb(pDS, SI, CL);
L1DB4:
    /* 1DB4  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1DB8:
    /* 1DB8  out	dx,al */
    asm_out8(DX, AL);
L1DB9:
    /* 1DB9  mov	[si],ch */
    wb(pDS, SI, CH);
L1DBB:
    /* 1DBB  inc	si */
    SI = (uint16_t)(SI + 1);
L1DBC:
    /* 1DBC  pop	cx */
    CX = pop16();
L1DBD:
    /* 1DBD  pop	bx */
    BX = pop16();
L1DBE:
    /* 1DBE  not	di */
    DI = (uint16_t)~DI;
L1DC0:
    /* 1DC0  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1DC2:
    /* 1DC2  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1DC4:
    /* 1DC4  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1DC6:
    /* 1DC6  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1DC8:
    /* 1DC8  not	di */
    DI = (uint16_t)~DI;
L1DCA: /* eblt_col_8 */
    /* 1DCA  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1DCE:
    /* 1DCE  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1DD2:
    /* 1DD2  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1DD5:
    /* 1DD5  push	cx */
    push16(CX);
L1DD6:
    /* 1DD6  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1DDB:
    /* 1DDB  ror	ax,cl */
    AX = ror16(AX, CL);
L1DDD:
    /* 1DDD  ror	dx,cl */
    DX = ror16(DX, CL);
L1DDF:
    /* 1DDF  pop	cx */
    CX = pop16();
L1DE0:
    /* 1DE0  push	ax */
    push16(AX);
L1DE1:
    /* 1DE1  push	dx */
    push16(DX);
L1DE2:
    /* 1DE2  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1DE4:
    /* 1DE4  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1DE6:
    /* 1DE6  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1DE8:
    /* 1DE8  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1DEA:
    /* 1DEA  mov	ax,bx */
    AX = BX;
L1DEC:
    /* 1DEC  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1DEE:
    /* 1DEE  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1DF0:
    /* 1DF0  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1DF3:
    /* 1DF3  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1DF5:
    /* 1DF5  out	dx,ax */
    asm_out16(DX, AX);
L1DF6:
    /* 1DF6  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1DF9:
    /* 1DF9  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1DFD:
    /* 1DFD  out	dx,ax */
    asm_out16(DX, AX);
L1DFE:
    /* 1DFE  mov	al,ah */
    AL = AH;
L1E00:
    /* 1E00  inc	dx */
    DX = (uint16_t)(DX + 1);
L1E01:
    /* 1E01  mov	ah,[si] */
    AH = rb(pDS, SI);
L1E03:
    /* 1E03  mov	[si],bl */
    wb(pDS, SI, BL);
L1E05:
    /* 1E05  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1E09:
    /* 1E09  out	dx,al */
    asm_out8(DX, AL);
L1E0A:
    /* 1E0A  mov	[si],bh */
    wb(pDS, SI, BH);
L1E0C:
    /* 1E0C  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1E10:
    /* 1E10  out	dx,al */
    asm_out8(DX, AL);
L1E11:
    /* 1E11  mov	[si],cl */
    wb(pDS, SI, CL);
L1E13:
    /* 1E13  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1E17:
    /* 1E17  out	dx,al */
    asm_out8(DX, AL);
L1E18:
    /* 1E18  mov	[si],ch */
    wb(pDS, SI, CH);
L1E1A:
    /* 1E1A  inc	si */
    SI = (uint16_t)(SI + 1);
L1E1B:
    /* 1E1B  pop	cx */
    CX = pop16();
L1E1C:
    /* 1E1C  pop	bx */
    BX = pop16();
L1E1D:
    /* 1E1D  not	di */
    DI = (uint16_t)~DI;
L1E1F:
    /* 1E1F  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1E21:
    /* 1E21  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1E23:
    /* 1E23  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1E25:
    /* 1E25  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1E27:
    /* 1E27  not	di */
    DI = (uint16_t)~DI;
L1E29: /* eblt_col_7 */
    /* 1E29  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1E2D:
    /* 1E2D  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1E31:
    /* 1E31  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1E34:
    /* 1E34  push	cx */
    push16(CX);
L1E35:
    /* 1E35  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1E3A:
    /* 1E3A  ror	ax,cl */
    AX = ror16(AX, CL);
L1E3C:
    /* 1E3C  ror	dx,cl */
    DX = ror16(DX, CL);
L1E3E:
    /* 1E3E  pop	cx */
    CX = pop16();
L1E3F:
    /* 1E3F  push	ax */
    push16(AX);
L1E40:
    /* 1E40  push	dx */
    push16(DX);
L1E41:
    /* 1E41  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1E43:
    /* 1E43  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1E45:
    /* 1E45  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1E47:
    /* 1E47  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1E49:
    /* 1E49  mov	ax,bx */
    AX = BX;
L1E4B:
    /* 1E4B  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1E4D:
    /* 1E4D  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1E4F:
    /* 1E4F  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1E52:
    /* 1E52  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1E54:
    /* 1E54  out	dx,ax */
    asm_out16(DX, AX);
L1E55:
    /* 1E55  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1E58:
    /* 1E58  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1E5C:
    /* 1E5C  out	dx,ax */
    asm_out16(DX, AX);
L1E5D:
    /* 1E5D  mov	al,ah */
    AL = AH;
L1E5F:
    /* 1E5F  inc	dx */
    DX = (uint16_t)(DX + 1);
L1E60:
    /* 1E60  mov	ah,[si] */
    AH = rb(pDS, SI);
L1E62:
    /* 1E62  mov	[si],bl */
    wb(pDS, SI, BL);
L1E64:
    /* 1E64  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1E68:
    /* 1E68  out	dx,al */
    asm_out8(DX, AL);
L1E69:
    /* 1E69  mov	[si],bh */
    wb(pDS, SI, BH);
L1E6B:
    /* 1E6B  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1E6F:
    /* 1E6F  out	dx,al */
    asm_out8(DX, AL);
L1E70:
    /* 1E70  mov	[si],cl */
    wb(pDS, SI, CL);
L1E72:
    /* 1E72  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1E76:
    /* 1E76  out	dx,al */
    asm_out8(DX, AL);
L1E77:
    /* 1E77  mov	[si],ch */
    wb(pDS, SI, CH);
L1E79:
    /* 1E79  inc	si */
    SI = (uint16_t)(SI + 1);
L1E7A:
    /* 1E7A  pop	cx */
    CX = pop16();
L1E7B:
    /* 1E7B  pop	bx */
    BX = pop16();
L1E7C:
    /* 1E7C  not	di */
    DI = (uint16_t)~DI;
L1E7E:
    /* 1E7E  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1E80:
    /* 1E80  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1E82:
    /* 1E82  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1E84:
    /* 1E84  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1E86:
    /* 1E86  not	di */
    DI = (uint16_t)~DI;
L1E88: /* eblt_col_6 */
    /* 1E88  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1E8C:
    /* 1E8C  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1E90:
    /* 1E90  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1E93:
    /* 1E93  push	cx */
    push16(CX);
L1E94:
    /* 1E94  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1E99:
    /* 1E99  ror	ax,cl */
    AX = ror16(AX, CL);
L1E9B:
    /* 1E9B  ror	dx,cl */
    DX = ror16(DX, CL);
L1E9D:
    /* 1E9D  pop	cx */
    CX = pop16();
L1E9E:
    /* 1E9E  push	ax */
    push16(AX);
L1E9F:
    /* 1E9F  push	dx */
    push16(DX);
L1EA0:
    /* 1EA0  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1EA2:
    /* 1EA2  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1EA4:
    /* 1EA4  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1EA6:
    /* 1EA6  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1EA8:
    /* 1EA8  mov	ax,bx */
    AX = BX;
L1EAA:
    /* 1EAA  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1EAC:
    /* 1EAC  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1EAE:
    /* 1EAE  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1EB1:
    /* 1EB1  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1EB3:
    /* 1EB3  out	dx,ax */
    asm_out16(DX, AX);
L1EB4:
    /* 1EB4  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1EB7:
    /* 1EB7  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1EBB:
    /* 1EBB  out	dx,ax */
    asm_out16(DX, AX);
L1EBC:
    /* 1EBC  mov	al,ah */
    AL = AH;
L1EBE:
    /* 1EBE  inc	dx */
    DX = (uint16_t)(DX + 1);
L1EBF:
    /* 1EBF  mov	ah,[si] */
    AH = rb(pDS, SI);
L1EC1:
    /* 1EC1  mov	[si],bl */
    wb(pDS, SI, BL);
L1EC3:
    /* 1EC3  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1EC7:
    /* 1EC7  out	dx,al */
    asm_out8(DX, AL);
L1EC8:
    /* 1EC8  mov	[si],bh */
    wb(pDS, SI, BH);
L1ECA:
    /* 1ECA  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1ECE:
    /* 1ECE  out	dx,al */
    asm_out8(DX, AL);
L1ECF:
    /* 1ECF  mov	[si],cl */
    wb(pDS, SI, CL);
L1ED1:
    /* 1ED1  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1ED5:
    /* 1ED5  out	dx,al */
    asm_out8(DX, AL);
L1ED6:
    /* 1ED6  mov	[si],ch */
    wb(pDS, SI, CH);
L1ED8:
    /* 1ED8  inc	si */
    SI = (uint16_t)(SI + 1);
L1ED9:
    /* 1ED9  pop	cx */
    CX = pop16();
L1EDA:
    /* 1EDA  pop	bx */
    BX = pop16();
L1EDB:
    /* 1EDB  not	di */
    DI = (uint16_t)~DI;
L1EDD:
    /* 1EDD  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1EDF:
    /* 1EDF  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1EE1:
    /* 1EE1  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1EE3:
    /* 1EE3  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1EE5:
    /* 1EE5  not	di */
    DI = (uint16_t)~DI;
L1EE7: /* eblt_col_5 */
    /* 1EE7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1EEB:
    /* 1EEB  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1EEF:
    /* 1EEF  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1EF2:
    /* 1EF2  push	cx */
    push16(CX);
L1EF3:
    /* 1EF3  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1EF8:
    /* 1EF8  ror	ax,cl */
    AX = ror16(AX, CL);
L1EFA:
    /* 1EFA  ror	dx,cl */
    DX = ror16(DX, CL);
L1EFC:
    /* 1EFC  pop	cx */
    CX = pop16();
L1EFD:
    /* 1EFD  push	ax */
    push16(AX);
L1EFE:
    /* 1EFE  push	dx */
    push16(DX);
L1EFF:
    /* 1EFF  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1F01:
    /* 1F01  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1F03:
    /* 1F03  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1F05:
    /* 1F05  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1F07:
    /* 1F07  mov	ax,bx */
    AX = BX;
L1F09:
    /* 1F09  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1F0B:
    /* 1F0B  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1F0D:
    /* 1F0D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1F10:
    /* 1F10  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1F12:
    /* 1F12  out	dx,ax */
    asm_out16(DX, AX);
L1F13:
    /* 1F13  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1F16:
    /* 1F16  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1F1A:
    /* 1F1A  out	dx,ax */
    asm_out16(DX, AX);
L1F1B:
    /* 1F1B  mov	al,ah */
    AL = AH;
L1F1D:
    /* 1F1D  inc	dx */
    DX = (uint16_t)(DX + 1);
L1F1E:
    /* 1F1E  mov	ah,[si] */
    AH = rb(pDS, SI);
L1F20:
    /* 1F20  mov	[si],bl */
    wb(pDS, SI, BL);
L1F22:
    /* 1F22  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1F26:
    /* 1F26  out	dx,al */
    asm_out8(DX, AL);
L1F27:
    /* 1F27  mov	[si],bh */
    wb(pDS, SI, BH);
L1F29:
    /* 1F29  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1F2D:
    /* 1F2D  out	dx,al */
    asm_out8(DX, AL);
L1F2E:
    /* 1F2E  mov	[si],cl */
    wb(pDS, SI, CL);
L1F30:
    /* 1F30  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1F34:
    /* 1F34  out	dx,al */
    asm_out8(DX, AL);
L1F35:
    /* 1F35  mov	[si],ch */
    wb(pDS, SI, CH);
L1F37:
    /* 1F37  inc	si */
    SI = (uint16_t)(SI + 1);
L1F38:
    /* 1F38  pop	cx */
    CX = pop16();
L1F39:
    /* 1F39  pop	bx */
    BX = pop16();
L1F3A:
    /* 1F3A  not	di */
    DI = (uint16_t)~DI;
L1F3C:
    /* 1F3C  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1F3E:
    /* 1F3E  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1F40:
    /* 1F40  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1F42:
    /* 1F42  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1F44:
    /* 1F44  not	di */
    DI = (uint16_t)~DI;
L1F46: /* eblt_col_4 */
    /* 1F46  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1F4A:
    /* 1F4A  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1F4E:
    /* 1F4E  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1F51:
    /* 1F51  push	cx */
    push16(CX);
L1F52:
    /* 1F52  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1F57:
    /* 1F57  ror	ax,cl */
    AX = ror16(AX, CL);
L1F59:
    /* 1F59  ror	dx,cl */
    DX = ror16(DX, CL);
L1F5B:
    /* 1F5B  pop	cx */
    CX = pop16();
L1F5C:
    /* 1F5C  push	ax */
    push16(AX);
L1F5D:
    /* 1F5D  push	dx */
    push16(DX);
L1F5E:
    /* 1F5E  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1F60:
    /* 1F60  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1F62:
    /* 1F62  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1F64:
    /* 1F64  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1F66:
    /* 1F66  mov	ax,bx */
    AX = BX;
L1F68:
    /* 1F68  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1F6A:
    /* 1F6A  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1F6C:
    /* 1F6C  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1F6F:
    /* 1F6F  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1F71:
    /* 1F71  out	dx,ax */
    asm_out16(DX, AX);
L1F72:
    /* 1F72  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1F75:
    /* 1F75  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1F79:
    /* 1F79  out	dx,ax */
    asm_out16(DX, AX);
L1F7A:
    /* 1F7A  mov	al,ah */
    AL = AH;
L1F7C:
    /* 1F7C  inc	dx */
    DX = (uint16_t)(DX + 1);
L1F7D:
    /* 1F7D  mov	ah,[si] */
    AH = rb(pDS, SI);
L1F7F:
    /* 1F7F  mov	[si],bl */
    wb(pDS, SI, BL);
L1F81:
    /* 1F81  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1F85:
    /* 1F85  out	dx,al */
    asm_out8(DX, AL);
L1F86:
    /* 1F86  mov	[si],bh */
    wb(pDS, SI, BH);
L1F88:
    /* 1F88  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1F8C:
    /* 1F8C  out	dx,al */
    asm_out8(DX, AL);
L1F8D:
    /* 1F8D  mov	[si],cl */
    wb(pDS, SI, CL);
L1F8F:
    /* 1F8F  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1F93:
    /* 1F93  out	dx,al */
    asm_out8(DX, AL);
L1F94:
    /* 1F94  mov	[si],ch */
    wb(pDS, SI, CH);
L1F96:
    /* 1F96  inc	si */
    SI = (uint16_t)(SI + 1);
L1F97:
    /* 1F97  pop	cx */
    CX = pop16();
L1F98:
    /* 1F98  pop	bx */
    BX = pop16();
L1F99:
    /* 1F99  not	di */
    DI = (uint16_t)~DI;
L1F9B:
    /* 1F9B  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1F9D:
    /* 1F9D  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1F9F:
    /* 1F9F  and	bx,di */
    BX = (uint16_t)(BX & DI);
L1FA1:
    /* 1FA1  and	cx,di */
    CX = (uint16_t)(CX & DI);
L1FA3:
    /* 1FA3  not	di */
    DI = (uint16_t)~DI;
L1FA5: /* eblt_col_3 */
    /* 1FA5  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L1FA9:
    /* 1FA9  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L1FAD:
    /* 1FAD  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L1FB0:
    /* 1FB0  push	cx */
    push16(CX);
L1FB1:
    /* 1FB1  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L1FB6:
    /* 1FB6  ror	ax,cl */
    AX = ror16(AX, CL);
L1FB8:
    /* 1FB8  ror	dx,cl */
    DX = ror16(DX, CL);
L1FBA:
    /* 1FBA  pop	cx */
    CX = pop16();
L1FBB:
    /* 1FBB  push	ax */
    push16(AX);
L1FBC:
    /* 1FBC  push	dx */
    push16(DX);
L1FBD:
    /* 1FBD  and	ax,di */
    AX = (uint16_t)(AX & DI);
L1FBF:
    /* 1FBF  and	dx,di */
    DX = (uint16_t)(DX & DI);
L1FC1:
    /* 1FC1  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L1FC3:
    /* 1FC3  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L1FC5:
    /* 1FC5  mov	ax,bx */
    AX = BX;
L1FC7:
    /* 1FC7  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L1FC9:
    /* 1FC9  or	ah,al */
    AH = (uint8_t)(AH | AL);
L1FCB:
    /* 1FCB  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L1FCE:
    /* 1FCE  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L1FD0:
    /* 1FD0  out	dx,ax */
    asm_out16(DX, AX);
L1FD1:
    /* 1FD1  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L1FD4:
    /* 1FD4  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L1FD8:
    /* 1FD8  out	dx,ax */
    asm_out16(DX, AX);
L1FD9:
    /* 1FD9  mov	al,ah */
    AL = AH;
L1FDB:
    /* 1FDB  inc	dx */
    DX = (uint16_t)(DX + 1);
L1FDC:
    /* 1FDC  mov	ah,[si] */
    AH = rb(pDS, SI);
L1FDE:
    /* 1FDE  mov	[si],bl */
    wb(pDS, SI, BL);
L1FE0:
    /* 1FE0  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L1FE4:
    /* 1FE4  out	dx,al */
    asm_out8(DX, AL);
L1FE5:
    /* 1FE5  mov	[si],bh */
    wb(pDS, SI, BH);
L1FE7:
    /* 1FE7  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L1FEB:
    /* 1FEB  out	dx,al */
    asm_out8(DX, AL);
L1FEC:
    /* 1FEC  mov	[si],cl */
    wb(pDS, SI, CL);
L1FEE:
    /* 1FEE  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L1FF2:
    /* 1FF2  out	dx,al */
    asm_out8(DX, AL);
L1FF3:
    /* 1FF3  mov	[si],ch */
    wb(pDS, SI, CH);
L1FF5:
    /* 1FF5  inc	si */
    SI = (uint16_t)(SI + 1);
L1FF6:
    /* 1FF6  pop	cx */
    CX = pop16();
L1FF7:
    /* 1FF7  pop	bx */
    BX = pop16();
L1FF8:
    /* 1FF8  not	di */
    DI = (uint16_t)~DI;
L1FFA:
    /* 1FFA  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L1FFC:
    /* 1FFC  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L1FFE:
    /* 1FFE  and	bx,di */
    BX = (uint16_t)(BX & DI);
L2000:
    /* 2000  and	cx,di */
    CX = (uint16_t)(CX & DI);
L2002:
    /* 2002  not	di */
    DI = (uint16_t)~DI;
L2004: /* eblt_col_2 */
    /* 2004  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2008:
    /* 2008  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L200C:
    /* 200C  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L200F:
    /* 200F  push	cx */
    push16(CX);
L2010:
    /* 2010  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L2015:
    /* 2015  ror	ax,cl */
    AX = ror16(AX, CL);
L2017:
    /* 2017  ror	dx,cl */
    DX = ror16(DX, CL);
L2019:
    /* 2019  pop	cx */
    CX = pop16();
L201A:
    /* 201A  push	ax */
    push16(AX);
L201B:
    /* 201B  push	dx */
    push16(DX);
L201C:
    /* 201C  and	ax,di */
    AX = (uint16_t)(AX & DI);
L201E:
    /* 201E  and	dx,di */
    DX = (uint16_t)(DX & DI);
L2020:
    /* 2020  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L2022:
    /* 2022  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L2024:
    /* 2024  mov	ax,bx */
    AX = BX;
L2026:
    /* 2026  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L2028:
    /* 2028  or	ah,al */
    AH = (uint8_t)(AH | AL);
L202A:
    /* 202A  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L202D:
    /* 202D  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L202F:
    /* 202F  out	dx,ax */
    asm_out16(DX, AX);
L2030:
    /* 2030  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2033:
    /* 2033  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L2037:
    /* 2037  out	dx,ax */
    asm_out16(DX, AX);
L2038:
    /* 2038  mov	al,ah */
    AL = AH;
L203A:
    /* 203A  inc	dx */
    DX = (uint16_t)(DX + 1);
L203B:
    /* 203B  mov	ah,[si] */
    AH = rb(pDS, SI);
L203D:
    /* 203D  mov	[si],bl */
    wb(pDS, SI, BL);
L203F:
    /* 203F  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L2043:
    /* 2043  out	dx,al */
    asm_out8(DX, AL);
L2044:
    /* 2044  mov	[si],bh */
    wb(pDS, SI, BH);
L2046:
    /* 2046  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L204A:
    /* 204A  out	dx,al */
    asm_out8(DX, AL);
L204B:
    /* 204B  mov	[si],cl */
    wb(pDS, SI, CL);
L204D:
    /* 204D  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L2051:
    /* 2051  out	dx,al */
    asm_out8(DX, AL);
L2052:
    /* 2052  mov	[si],ch */
    wb(pDS, SI, CH);
L2054:
    /* 2054  inc	si */
    SI = (uint16_t)(SI + 1);
L2055:
    /* 2055  pop	cx */
    CX = pop16();
L2056:
    /* 2056  pop	bx */
    BX = pop16();
L2057:
    /* 2057  not	di */
    DI = (uint16_t)~DI;
L2059:
    /* 2059  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L205B:
    /* 205B  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L205D:
    /* 205D  and	bx,di */
    BX = (uint16_t)(BX & DI);
L205F:
    /* 205F  and	cx,di */
    CX = (uint16_t)(CX & DI);
L2061:
    /* 2061  not	di */
    DI = (uint16_t)~DI;
L2063: /* eblt_col_1 */
    /* 2063  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2067:
    /* 2067  mov	dx,es:[bp+2] */
    DX = rw(pES, BP + 0x2);
L206B:
    /* 206B  add	bp,4 */
    BP = add16(BP, 0x4, 0);
L206E:
    /* 206E  push	cx */
    push16(CX);
L206F:
    /* 206F  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L2074:
    /* 2074  ror	ax,cl */
    AX = ror16(AX, CL);
L2076:
    /* 2076  ror	dx,cl */
    DX = ror16(DX, CL);
L2078:
    /* 2078  pop	cx */
    CX = pop16();
L2079:
    /* 2079  push	ax */
    push16(AX);
L207A:
    /* 207A  push	dx */
    push16(DX);
L207B:
    /* 207B  and	ax,di */
    AX = (uint16_t)(AX & DI);
L207D:
    /* 207D  and	dx,di */
    DX = (uint16_t)(DX & DI);
L207F:
    /* 207F  or	bx,ax */
    BX = (uint16_t)(BX | AX);
L2081:
    /* 2081  or	cx,dx */
    CX = (uint16_t)(CX | DX);
L2083:
    /* 2083  mov	ax,bx */
    AX = BX;
L2085:
    /* 2085  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L2087:
    /* 2087  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2089:
    /* 2089  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L208C:
    /* 208C  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L208E:
    /* 208E  out	dx,ax */
    asm_out16(DX, AX);
L208F:
    /* 208F  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2092:
    /* 2092  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L2096:
    /* 2096  out	dx,ax */
    asm_out16(DX, AX);
L2097:
    /* 2097  mov	al,ah */
    AL = AH;
L2099:
    /* 2099  inc	dx */
    DX = (uint16_t)(DX + 1);
L209A:
    /* 209A  mov	ah,[si] */
    AH = rb(pDS, SI);
L209C:
    /* 209C  mov	[si],bl */
    wb(pDS, SI, BL);
L209E:
    /* 209E  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L20A2:
    /* 20A2  out	dx,al */
    asm_out8(DX, AL);
L20A3:
    /* 20A3  mov	[si],bh */
    wb(pDS, SI, BH);
L20A5:
    /* 20A5  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L20A9:
    /* 20A9  out	dx,al */
    asm_out8(DX, AL);
L20AA:
    /* 20AA  mov	[si],cl */
    wb(pDS, SI, CL);
L20AC:
    /* 20AC  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L20B0:
    /* 20B0  out	dx,al */
    asm_out8(DX, AL);
L20B1:
    /* 20B1  mov	[si],ch */
    wb(pDS, SI, CH);
L20B3:
    /* 20B3  inc	si */
    SI = (uint16_t)(SI + 1);
L20B4:
    /* 20B4  pop	cx */
    CX = pop16();
L20B5:
    /* 20B5  pop	bx */
    BX = pop16();
L20B6:
    /* 20B6  not	di */
    DI = (uint16_t)~DI;
L20B8:
    /* 20B8  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L20BA:
    /* 20BA  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L20BC:
    /* 20BC  and	bx,di */
    BX = (uint16_t)(BX & DI);
L20BE:
    /* 20BE  and	cx,di */
    CX = (uint16_t)(CX & DI);
L20C0:
    /* 20C0  not	di */
    DI = (uint16_t)~DI;
L20C2:
    /* 20C2  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L20C6:
    /* 20C6  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L20C8:
    /* 20C8  jne	short eblt_row_next */
    if (!ZF) goto L20FA;
L20CA:
    /* 20CA  mov	ax,bx */
    AX = BX;
L20CC:
    /* 20CC  or	ax,cx */
    AX = (uint16_t)(AX | CX);
L20CE:
    /* 20CE  or	ah,al */
    AH = logic8((uint8_t)(AH | AL));
L20D0:
    /* 20D0  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L20D3:
    /* 20D3  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L20D5:
    /* 20D5  out	dx,ax */
    asm_out16(DX, AX);
L20D6:
    /* 20D6  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L20D9:
    /* 20D9  mov	ax,cs:eblt_mapmask_first */
    AX = rw(CODE_SPRITES, 0x11D5);
L20DD:
    /* 20DD  out	dx,ax */
    asm_out16(DX, AX);
L20DE:
    /* 20DE  mov	al,ah */
    AL = AH;
L20E0:
    /* 20E0  inc	dx */
    DX = inc16(DX);
L20E1:
    /* 20E1  mov	ah,[si] */
    AH = rb(pDS, SI);
L20E3:
    /* 20E3  mov	[si],bl */
    wb(pDS, SI, BL);
L20E5:
    /* 20E5  mov	al,cs:eblt_mapmask_2 */
    AL = rb(CODE_SPRITES, 0x11D7);
L20E9:
    /* 20E9  out	dx,al */
    asm_out8(DX, AL);
L20EA:
    /* 20EA  mov	[si],bh */
    wb(pDS, SI, BH);
L20EC:
    /* 20EC  mov	al,cs:eblt_mapmask_3 */
    AL = rb(CODE_SPRITES, 0x11D8);
L20F0:
    /* 20F0  out	dx,al */
    asm_out8(DX, AL);
L20F1:
    /* 20F1  mov	[si],cl */
    wb(pDS, SI, CL);
L20F3:
    /* 20F3  mov	al,cs:eblt_mapmask_4 */
    AL = rb(CODE_SPRITES, 0x11D9);
L20F7:
    /* 20F7  out	dx,al */
    asm_out8(DX, AL);
L20F8:
    /* 20F8  mov	[si],ch */
    wb(pDS, SI, CH);

    /* After the last column: unless the row is cut at the right (clip bit 0), the carried bits are written
       into one more byte, the same way. Then the next row: both pointers go on by their row steps. */
L20FA: /* eblt_row_next */
    /* 20FA  dec	word ptr cs:blt_rows_left */
    ww(CODE_SPRITES, 0x3213, dec16(rw(CODE_SPRITES, 0x3213)));
L20FF:
    /* 20FF  js	short eblt_done */
    if (SF) goto L2139;
L2101:
    /* 2101  add	bp,cs:blt_src_row_step */
    BP = (uint16_t)(BP + rw(CODE_SPRITES, 0x3211));
L2106:
    /* 2106  add	si,cs:blt_dst_row_step */
    SI = (uint16_t)(SI + rw(CODE_SPRITES, 0x320F));

    /* Row entry: no carry; but if the row is cut at the left (clip bit 1), the carry is made from the
       column just before the first one drawn ([bp-4], [bp-2]). */
L210B: /* eblt_row_start */
    /* 210B  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L210D:
    /* 210D  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L210F:
    /* 210F  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L2113:
    /* 2113  and	al,2 */
    AL = logic8((uint8_t)(AL & 0x2));
L2115:
    /* 2115  je	short eblt_row_go */
    if (ZF) goto L2136;
L2117:
    /* 2117  mov	bx,es:[bp-4] */
    BX = rw(pES, BP + 0xFFFC);
L211B:
    /* 211B  mov	ax,es:[bp-2] */
    AX = rw(pES, BP + 0xFFFE);
L211F:
    /* 211F  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L2124:
    /* 2124  ror	bx,cl */
    BX = ror16(BX, CL);
L2126:
    /* 2126  ror	ax,cl */
    AX = ror16(AX, CL);
L2128:
    /* 2128  mov	cx,ax */
    CX = AX;
L212A:
    /* 212A  not	di */
    DI = (uint16_t)~DI;
L212C:
    /* 212C  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L212E:
    /* 212E  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L2130:
    /* 2130  and	bx,di */
    BX = (uint16_t)(BX & DI);
L2132:
    /* 2132  and	cx,di */
    CX = logic16((uint16_t)(CX & DI));
L2134:
    /* 2134  not	di */
    DI = (uint16_t)~DI;
L2136: /* eblt_row_go */
    /* 2136  jmp	eblt_handler_patch */
    goto L25E1;

    /* bit mask back to all bits, and return */
L2139: /* eblt_done */
    /* 2139  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L213C:
    /* 213C  mov	ax,GC_BITMASK_ALL */
    AX = 0xFF08;
L213F:
    /* 213F  out	dx,ax */
    asm_out16(DX, AX);
L2140:
    /* 2140  pop	ds */
    SET_DS(pop16());
L2141:
    /* 2141  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* One column of a mode 1 image: two source bytes. Their OR is the bit mask; the first byte is written
       to plane 2, the second to plane 3, and 0 to planes 0 and 1. No shift and no carry in this mode. */
L2142: /* eblt_m1_col_27 */
    /* 2142  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2146:
    /* 2146  mov	bx,ax */
    BX = AX;
L2148:
    /* 2148  or	ah,al */
    AH = (uint8_t)(AH | AL);
L214A:
    /* 214A  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L214D:
    /* 214D  push	dx */
    push16(DX);
L214E:
    /* 214E  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2151:
    /* 2151  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2153:
    /* 2153  out	dx,ax */
    asm_out16(DX, AX);
L2154:
    /* 2154  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2157:
    /* 2157  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L215A:
    /* 215A  out	dx,ax */
    asm_out16(DX, AX);
L215B:
    /* 215B  inc	dx */
    DX = (uint16_t)(DX + 1);
L215C:
    /* 215C  mov	ah,[si] */
    AH = rb(pDS, SI);
L215E:
    /* 215E  mov	[si],bl */
    wb(pDS, SI, BL);
L2160:
    /* 2160  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2162:
    /* 2162  out	dx,al */
    asm_out8(DX, AL);
L2163:
    /* 2163  mov	[si],bh */
    wb(pDS, SI, BH);
L2165:
    /* 2165  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2167:
    /* 2167  out	dx,al */
    asm_out8(DX, AL);
L2168:
    /* 2168  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L216B:
    /* 216B  inc	si */
    SI = (uint16_t)(SI + 1);
L216C:
    /* 216C  pop	dx */
    DX = pop16();
L216D: /* eblt_m1_col_26 */
    /* 216D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2171:
    /* 2171  mov	bx,ax */
    BX = AX;
L2173:
    /* 2173  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2175:
    /* 2175  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2178:
    /* 2178  push	dx */
    push16(DX);
L2179:
    /* 2179  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L217C:
    /* 217C  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L217E:
    /* 217E  out	dx,ax */
    asm_out16(DX, AX);
L217F:
    /* 217F  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2182:
    /* 2182  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2185:
    /* 2185  out	dx,ax */
    asm_out16(DX, AX);
L2186:
    /* 2186  inc	dx */
    DX = (uint16_t)(DX + 1);
L2187:
    /* 2187  mov	ah,[si] */
    AH = rb(pDS, SI);
L2189:
    /* 2189  mov	[si],bl */
    wb(pDS, SI, BL);
L218B:
    /* 218B  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L218D:
    /* 218D  out	dx,al */
    asm_out8(DX, AL);
L218E:
    /* 218E  mov	[si],bh */
    wb(pDS, SI, BH);
L2190:
    /* 2190  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2192:
    /* 2192  out	dx,al */
    asm_out8(DX, AL);
L2193:
    /* 2193  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2196:
    /* 2196  inc	si */
    SI = (uint16_t)(SI + 1);
L2197:
    /* 2197  pop	dx */
    DX = pop16();
L2198: /* eblt_m1_col_25 */
    /* 2198  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L219C:
    /* 219C  mov	bx,ax */
    BX = AX;
L219E:
    /* 219E  or	ah,al */
    AH = (uint8_t)(AH | AL);
L21A0:
    /* 21A0  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L21A3:
    /* 21A3  push	dx */
    push16(DX);
L21A4:
    /* 21A4  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L21A7:
    /* 21A7  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L21A9:
    /* 21A9  out	dx,ax */
    asm_out16(DX, AX);
L21AA:
    /* 21AA  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L21AD:
    /* 21AD  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L21B0:
    /* 21B0  out	dx,ax */
    asm_out16(DX, AX);
L21B1:
    /* 21B1  inc	dx */
    DX = (uint16_t)(DX + 1);
L21B2:
    /* 21B2  mov	ah,[si] */
    AH = rb(pDS, SI);
L21B4:
    /* 21B4  mov	[si],bl */
    wb(pDS, SI, BL);
L21B6:
    /* 21B6  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L21B8:
    /* 21B8  out	dx,al */
    asm_out8(DX, AL);
L21B9:
    /* 21B9  mov	[si],bh */
    wb(pDS, SI, BH);
L21BB:
    /* 21BB  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L21BD:
    /* 21BD  out	dx,al */
    asm_out8(DX, AL);
L21BE:
    /* 21BE  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L21C1:
    /* 21C1  inc	si */
    SI = (uint16_t)(SI + 1);
L21C2:
    /* 21C2  pop	dx */
    DX = pop16();
L21C3: /* eblt_m1_col_24 */
    /* 21C3  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L21C7:
    /* 21C7  mov	bx,ax */
    BX = AX;
L21C9:
    /* 21C9  or	ah,al */
    AH = (uint8_t)(AH | AL);
L21CB:
    /* 21CB  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L21CE:
    /* 21CE  push	dx */
    push16(DX);
L21CF:
    /* 21CF  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L21D2:
    /* 21D2  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L21D4:
    /* 21D4  out	dx,ax */
    asm_out16(DX, AX);
L21D5:
    /* 21D5  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L21D8:
    /* 21D8  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L21DB:
    /* 21DB  out	dx,ax */
    asm_out16(DX, AX);
L21DC:
    /* 21DC  inc	dx */
    DX = (uint16_t)(DX + 1);
L21DD:
    /* 21DD  mov	ah,[si] */
    AH = rb(pDS, SI);
L21DF:
    /* 21DF  mov	[si],bl */
    wb(pDS, SI, BL);
L21E1:
    /* 21E1  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L21E3:
    /* 21E3  out	dx,al */
    asm_out8(DX, AL);
L21E4:
    /* 21E4  mov	[si],bh */
    wb(pDS, SI, BH);
L21E6:
    /* 21E6  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L21E8:
    /* 21E8  out	dx,al */
    asm_out8(DX, AL);
L21E9:
    /* 21E9  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L21EC:
    /* 21EC  inc	si */
    SI = (uint16_t)(SI + 1);
L21ED:
    /* 21ED  pop	dx */
    DX = pop16();
L21EE: /* eblt_m1_col_23 */
    /* 21EE  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L21F2:
    /* 21F2  mov	bx,ax */
    BX = AX;
L21F4:
    /* 21F4  or	ah,al */
    AH = (uint8_t)(AH | AL);
L21F6:
    /* 21F6  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L21F9:
    /* 21F9  push	dx */
    push16(DX);
L21FA:
    /* 21FA  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L21FD:
    /* 21FD  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L21FF:
    /* 21FF  out	dx,ax */
    asm_out16(DX, AX);
L2200:
    /* 2200  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2203:
    /* 2203  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2206:
    /* 2206  out	dx,ax */
    asm_out16(DX, AX);
L2207:
    /* 2207  inc	dx */
    DX = (uint16_t)(DX + 1);
L2208:
    /* 2208  mov	ah,[si] */
    AH = rb(pDS, SI);
L220A:
    /* 220A  mov	[si],bl */
    wb(pDS, SI, BL);
L220C:
    /* 220C  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L220E:
    /* 220E  out	dx,al */
    asm_out8(DX, AL);
L220F:
    /* 220F  mov	[si],bh */
    wb(pDS, SI, BH);
L2211:
    /* 2211  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2213:
    /* 2213  out	dx,al */
    asm_out8(DX, AL);
L2214:
    /* 2214  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2217:
    /* 2217  inc	si */
    SI = (uint16_t)(SI + 1);
L2218:
    /* 2218  pop	dx */
    DX = pop16();
L2219: /* eblt_m1_col_22 */
    /* 2219  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L221D:
    /* 221D  mov	bx,ax */
    BX = AX;
L221F:
    /* 221F  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2221:
    /* 2221  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2224:
    /* 2224  push	dx */
    push16(DX);
L2225:
    /* 2225  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2228:
    /* 2228  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L222A:
    /* 222A  out	dx,ax */
    asm_out16(DX, AX);
L222B:
    /* 222B  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L222E:
    /* 222E  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2231:
    /* 2231  out	dx,ax */
    asm_out16(DX, AX);
L2232:
    /* 2232  inc	dx */
    DX = (uint16_t)(DX + 1);
L2233:
    /* 2233  mov	ah,[si] */
    AH = rb(pDS, SI);
L2235:
    /* 2235  mov	[si],bl */
    wb(pDS, SI, BL);
L2237:
    /* 2237  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2239:
    /* 2239  out	dx,al */
    asm_out8(DX, AL);
L223A:
    /* 223A  mov	[si],bh */
    wb(pDS, SI, BH);
L223C:
    /* 223C  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L223E:
    /* 223E  out	dx,al */
    asm_out8(DX, AL);
L223F:
    /* 223F  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2242:
    /* 2242  inc	si */
    SI = (uint16_t)(SI + 1);
L2243:
    /* 2243  pop	dx */
    DX = pop16();
L2244: /* eblt_m1_col_21 */
    /* 2244  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2248:
    /* 2248  mov	bx,ax */
    BX = AX;
L224A:
    /* 224A  or	ah,al */
    AH = (uint8_t)(AH | AL);
L224C:
    /* 224C  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L224F:
    /* 224F  push	dx */
    push16(DX);
L2250:
    /* 2250  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2253:
    /* 2253  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2255:
    /* 2255  out	dx,ax */
    asm_out16(DX, AX);
L2256:
    /* 2256  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2259:
    /* 2259  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L225C:
    /* 225C  out	dx,ax */
    asm_out16(DX, AX);
L225D:
    /* 225D  inc	dx */
    DX = (uint16_t)(DX + 1);
L225E:
    /* 225E  mov	ah,[si] */
    AH = rb(pDS, SI);
L2260:
    /* 2260  mov	[si],bl */
    wb(pDS, SI, BL);
L2262:
    /* 2262  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2264:
    /* 2264  out	dx,al */
    asm_out8(DX, AL);
L2265:
    /* 2265  mov	[si],bh */
    wb(pDS, SI, BH);
L2267:
    /* 2267  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2269:
    /* 2269  out	dx,al */
    asm_out8(DX, AL);
L226A:
    /* 226A  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L226D:
    /* 226D  inc	si */
    SI = (uint16_t)(SI + 1);
L226E:
    /* 226E  pop	dx */
    DX = pop16();
L226F: /* eblt_m1_col_20 */
    /* 226F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2273:
    /* 2273  mov	bx,ax */
    BX = AX;
L2275:
    /* 2275  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2277:
    /* 2277  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L227A:
    /* 227A  push	dx */
    push16(DX);
L227B:
    /* 227B  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L227E:
    /* 227E  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2280:
    /* 2280  out	dx,ax */
    asm_out16(DX, AX);
L2281:
    /* 2281  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2284:
    /* 2284  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2287:
    /* 2287  out	dx,ax */
    asm_out16(DX, AX);
L2288:
    /* 2288  inc	dx */
    DX = (uint16_t)(DX + 1);
L2289:
    /* 2289  mov	ah,[si] */
    AH = rb(pDS, SI);
L228B:
    /* 228B  mov	[si],bl */
    wb(pDS, SI, BL);
L228D:
    /* 228D  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L228F:
    /* 228F  out	dx,al */
    asm_out8(DX, AL);
L2290:
    /* 2290  mov	[si],bh */
    wb(pDS, SI, BH);
L2292:
    /* 2292  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2294:
    /* 2294  out	dx,al */
    asm_out8(DX, AL);
L2295:
    /* 2295  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2298:
    /* 2298  inc	si */
    SI = (uint16_t)(SI + 1);
L2299:
    /* 2299  pop	dx */
    DX = pop16();
L229A: /* eblt_m1_col_19 */
    /* 229A  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L229E:
    /* 229E  mov	bx,ax */
    BX = AX;
L22A0:
    /* 22A0  or	ah,al */
    AH = (uint8_t)(AH | AL);
L22A2:
    /* 22A2  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L22A5:
    /* 22A5  push	dx */
    push16(DX);
L22A6:
    /* 22A6  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L22A9:
    /* 22A9  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L22AB:
    /* 22AB  out	dx,ax */
    asm_out16(DX, AX);
L22AC:
    /* 22AC  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L22AF:
    /* 22AF  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L22B2:
    /* 22B2  out	dx,ax */
    asm_out16(DX, AX);
L22B3:
    /* 22B3  inc	dx */
    DX = (uint16_t)(DX + 1);
L22B4:
    /* 22B4  mov	ah,[si] */
    AH = rb(pDS, SI);
L22B6:
    /* 22B6  mov	[si],bl */
    wb(pDS, SI, BL);
L22B8:
    /* 22B8  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L22BA:
    /* 22BA  out	dx,al */
    asm_out8(DX, AL);
L22BB:
    /* 22BB  mov	[si],bh */
    wb(pDS, SI, BH);
L22BD:
    /* 22BD  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L22BF:
    /* 22BF  out	dx,al */
    asm_out8(DX, AL);
L22C0:
    /* 22C0  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L22C3:
    /* 22C3  inc	si */
    SI = (uint16_t)(SI + 1);
L22C4:
    /* 22C4  pop	dx */
    DX = pop16();
L22C5: /* eblt_m1_col_18 */
    /* 22C5  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L22C9:
    /* 22C9  mov	bx,ax */
    BX = AX;
L22CB:
    /* 22CB  or	ah,al */
    AH = (uint8_t)(AH | AL);
L22CD:
    /* 22CD  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L22D0:
    /* 22D0  push	dx */
    push16(DX);
L22D1:
    /* 22D1  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L22D4:
    /* 22D4  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L22D6:
    /* 22D6  out	dx,ax */
    asm_out16(DX, AX);
L22D7:
    /* 22D7  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L22DA:
    /* 22DA  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L22DD:
    /* 22DD  out	dx,ax */
    asm_out16(DX, AX);
L22DE:
    /* 22DE  inc	dx */
    DX = (uint16_t)(DX + 1);
L22DF:
    /* 22DF  mov	ah,[si] */
    AH = rb(pDS, SI);
L22E1:
    /* 22E1  mov	[si],bl */
    wb(pDS, SI, BL);
L22E3:
    /* 22E3  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L22E5:
    /* 22E5  out	dx,al */
    asm_out8(DX, AL);
L22E6:
    /* 22E6  mov	[si],bh */
    wb(pDS, SI, BH);
L22E8:
    /* 22E8  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L22EA:
    /* 22EA  out	dx,al */
    asm_out8(DX, AL);
L22EB:
    /* 22EB  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L22EE:
    /* 22EE  inc	si */
    SI = (uint16_t)(SI + 1);
L22EF:
    /* 22EF  pop	dx */
    DX = pop16();
L22F0: /* eblt_m1_col_17 */
    /* 22F0  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L22F4:
    /* 22F4  mov	bx,ax */
    BX = AX;
L22F6:
    /* 22F6  or	ah,al */
    AH = (uint8_t)(AH | AL);
L22F8:
    /* 22F8  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L22FB:
    /* 22FB  push	dx */
    push16(DX);
L22FC:
    /* 22FC  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L22FF:
    /* 22FF  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2301:
    /* 2301  out	dx,ax */
    asm_out16(DX, AX);
L2302:
    /* 2302  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2305:
    /* 2305  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2308:
    /* 2308  out	dx,ax */
    asm_out16(DX, AX);
L2309:
    /* 2309  inc	dx */
    DX = (uint16_t)(DX + 1);
L230A:
    /* 230A  mov	ah,[si] */
    AH = rb(pDS, SI);
L230C:
    /* 230C  mov	[si],bl */
    wb(pDS, SI, BL);
L230E:
    /* 230E  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2310:
    /* 2310  out	dx,al */
    asm_out8(DX, AL);
L2311:
    /* 2311  mov	[si],bh */
    wb(pDS, SI, BH);
L2313:
    /* 2313  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2315:
    /* 2315  out	dx,al */
    asm_out8(DX, AL);
L2316:
    /* 2316  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2319:
    /* 2319  inc	si */
    SI = (uint16_t)(SI + 1);
L231A:
    /* 231A  pop	dx */
    DX = pop16();
L231B: /* eblt_m1_col_16 */
    /* 231B  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L231F:
    /* 231F  mov	bx,ax */
    BX = AX;
L2321:
    /* 2321  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2323:
    /* 2323  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2326:
    /* 2326  push	dx */
    push16(DX);
L2327:
    /* 2327  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L232A:
    /* 232A  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L232C:
    /* 232C  out	dx,ax */
    asm_out16(DX, AX);
L232D:
    /* 232D  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2330:
    /* 2330  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2333:
    /* 2333  out	dx,ax */
    asm_out16(DX, AX);
L2334:
    /* 2334  inc	dx */
    DX = (uint16_t)(DX + 1);
L2335:
    /* 2335  mov	ah,[si] */
    AH = rb(pDS, SI);
L2337:
    /* 2337  mov	[si],bl */
    wb(pDS, SI, BL);
L2339:
    /* 2339  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L233B:
    /* 233B  out	dx,al */
    asm_out8(DX, AL);
L233C:
    /* 233C  mov	[si],bh */
    wb(pDS, SI, BH);
L233E:
    /* 233E  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2340:
    /* 2340  out	dx,al */
    asm_out8(DX, AL);
L2341:
    /* 2341  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2344:
    /* 2344  inc	si */
    SI = (uint16_t)(SI + 1);
L2345:
    /* 2345  pop	dx */
    DX = pop16();
L2346: /* eblt_m1_col_15 */
    /* 2346  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L234A:
    /* 234A  mov	bx,ax */
    BX = AX;
L234C:
    /* 234C  or	ah,al */
    AH = (uint8_t)(AH | AL);
L234E:
    /* 234E  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2351:
    /* 2351  push	dx */
    push16(DX);
L2352:
    /* 2352  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2355:
    /* 2355  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2357:
    /* 2357  out	dx,ax */
    asm_out16(DX, AX);
L2358:
    /* 2358  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L235B:
    /* 235B  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L235E:
    /* 235E  out	dx,ax */
    asm_out16(DX, AX);
L235F:
    /* 235F  inc	dx */
    DX = (uint16_t)(DX + 1);
L2360:
    /* 2360  mov	ah,[si] */
    AH = rb(pDS, SI);
L2362:
    /* 2362  mov	[si],bl */
    wb(pDS, SI, BL);
L2364:
    /* 2364  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2366:
    /* 2366  out	dx,al */
    asm_out8(DX, AL);
L2367:
    /* 2367  mov	[si],bh */
    wb(pDS, SI, BH);
L2369:
    /* 2369  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L236B:
    /* 236B  out	dx,al */
    asm_out8(DX, AL);
L236C:
    /* 236C  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L236F:
    /* 236F  inc	si */
    SI = (uint16_t)(SI + 1);
L2370:
    /* 2370  pop	dx */
    DX = pop16();
L2371: /* eblt_m1_col_14 */
    /* 2371  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2375:
    /* 2375  mov	bx,ax */
    BX = AX;
L2377:
    /* 2377  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2379:
    /* 2379  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L237C:
    /* 237C  push	dx */
    push16(DX);
L237D:
    /* 237D  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2380:
    /* 2380  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2382:
    /* 2382  out	dx,ax */
    asm_out16(DX, AX);
L2383:
    /* 2383  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2386:
    /* 2386  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2389:
    /* 2389  out	dx,ax */
    asm_out16(DX, AX);
L238A:
    /* 238A  inc	dx */
    DX = (uint16_t)(DX + 1);
L238B:
    /* 238B  mov	ah,[si] */
    AH = rb(pDS, SI);
L238D:
    /* 238D  mov	[si],bl */
    wb(pDS, SI, BL);
L238F:
    /* 238F  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2391:
    /* 2391  out	dx,al */
    asm_out8(DX, AL);
L2392:
    /* 2392  mov	[si],bh */
    wb(pDS, SI, BH);
L2394:
    /* 2394  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2396:
    /* 2396  out	dx,al */
    asm_out8(DX, AL);
L2397:
    /* 2397  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L239A:
    /* 239A  inc	si */
    SI = (uint16_t)(SI + 1);
L239B:
    /* 239B  pop	dx */
    DX = pop16();
L239C: /* eblt_m1_col_13 */
    /* 239C  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L23A0:
    /* 23A0  mov	bx,ax */
    BX = AX;
L23A2:
    /* 23A2  or	ah,al */
    AH = (uint8_t)(AH | AL);
L23A4:
    /* 23A4  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L23A7:
    /* 23A7  push	dx */
    push16(DX);
L23A8:
    /* 23A8  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L23AB:
    /* 23AB  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L23AD:
    /* 23AD  out	dx,ax */
    asm_out16(DX, AX);
L23AE:
    /* 23AE  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L23B1:
    /* 23B1  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L23B4:
    /* 23B4  out	dx,ax */
    asm_out16(DX, AX);
L23B5:
    /* 23B5  inc	dx */
    DX = (uint16_t)(DX + 1);
L23B6:
    /* 23B6  mov	ah,[si] */
    AH = rb(pDS, SI);
L23B8:
    /* 23B8  mov	[si],bl */
    wb(pDS, SI, BL);
L23BA:
    /* 23BA  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L23BC:
    /* 23BC  out	dx,al */
    asm_out8(DX, AL);
L23BD:
    /* 23BD  mov	[si],bh */
    wb(pDS, SI, BH);
L23BF:
    /* 23BF  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L23C1:
    /* 23C1  out	dx,al */
    asm_out8(DX, AL);
L23C2:
    /* 23C2  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L23C5:
    /* 23C5  inc	si */
    SI = (uint16_t)(SI + 1);
L23C6:
    /* 23C6  pop	dx */
    DX = pop16();
L23C7: /* eblt_m1_col_12 */
    /* 23C7  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L23CB:
    /* 23CB  mov	bx,ax */
    BX = AX;
L23CD:
    /* 23CD  or	ah,al */
    AH = (uint8_t)(AH | AL);
L23CF:
    /* 23CF  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L23D2:
    /* 23D2  push	dx */
    push16(DX);
L23D3:
    /* 23D3  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L23D6:
    /* 23D6  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L23D8:
    /* 23D8  out	dx,ax */
    asm_out16(DX, AX);
L23D9:
    /* 23D9  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L23DC:
    /* 23DC  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L23DF:
    /* 23DF  out	dx,ax */
    asm_out16(DX, AX);
L23E0:
    /* 23E0  inc	dx */
    DX = (uint16_t)(DX + 1);
L23E1:
    /* 23E1  mov	ah,[si] */
    AH = rb(pDS, SI);
L23E3:
    /* 23E3  mov	[si],bl */
    wb(pDS, SI, BL);
L23E5:
    /* 23E5  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L23E7:
    /* 23E7  out	dx,al */
    asm_out8(DX, AL);
L23E8:
    /* 23E8  mov	[si],bh */
    wb(pDS, SI, BH);
L23EA:
    /* 23EA  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L23EC:
    /* 23EC  out	dx,al */
    asm_out8(DX, AL);
L23ED:
    /* 23ED  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L23F0:
    /* 23F0  inc	si */
    SI = (uint16_t)(SI + 1);
L23F1:
    /* 23F1  pop	dx */
    DX = pop16();
L23F2: /* eblt_m1_col_11 */
    /* 23F2  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L23F6:
    /* 23F6  mov	bx,ax */
    BX = AX;
L23F8:
    /* 23F8  or	ah,al */
    AH = (uint8_t)(AH | AL);
L23FA:
    /* 23FA  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L23FD:
    /* 23FD  push	dx */
    push16(DX);
L23FE:
    /* 23FE  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2401:
    /* 2401  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2403:
    /* 2403  out	dx,ax */
    asm_out16(DX, AX);
L2404:
    /* 2404  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2407:
    /* 2407  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L240A:
    /* 240A  out	dx,ax */
    asm_out16(DX, AX);
L240B:
    /* 240B  inc	dx */
    DX = (uint16_t)(DX + 1);
L240C:
    /* 240C  mov	ah,[si] */
    AH = rb(pDS, SI);
L240E:
    /* 240E  mov	[si],bl */
    wb(pDS, SI, BL);
L2410:
    /* 2410  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2412:
    /* 2412  out	dx,al */
    asm_out8(DX, AL);
L2413:
    /* 2413  mov	[si],bh */
    wb(pDS, SI, BH);
L2415:
    /* 2415  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2417:
    /* 2417  out	dx,al */
    asm_out8(DX, AL);
L2418:
    /* 2418  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L241B:
    /* 241B  inc	si */
    SI = (uint16_t)(SI + 1);
L241C:
    /* 241C  pop	dx */
    DX = pop16();
L241D: /* eblt_m1_col_10 */
    /* 241D  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2421:
    /* 2421  mov	bx,ax */
    BX = AX;
L2423:
    /* 2423  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2425:
    /* 2425  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2428:
    /* 2428  push	dx */
    push16(DX);
L2429:
    /* 2429  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L242C:
    /* 242C  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L242E:
    /* 242E  out	dx,ax */
    asm_out16(DX, AX);
L242F:
    /* 242F  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2432:
    /* 2432  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2435:
    /* 2435  out	dx,ax */
    asm_out16(DX, AX);
L2436:
    /* 2436  inc	dx */
    DX = (uint16_t)(DX + 1);
L2437:
    /* 2437  mov	ah,[si] */
    AH = rb(pDS, SI);
L2439:
    /* 2439  mov	[si],bl */
    wb(pDS, SI, BL);
L243B:
    /* 243B  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L243D:
    /* 243D  out	dx,al */
    asm_out8(DX, AL);
L243E:
    /* 243E  mov	[si],bh */
    wb(pDS, SI, BH);
L2440:
    /* 2440  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2442:
    /* 2442  out	dx,al */
    asm_out8(DX, AL);
L2443:
    /* 2443  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2446:
    /* 2446  inc	si */
    SI = (uint16_t)(SI + 1);
L2447:
    /* 2447  pop	dx */
    DX = pop16();
L2448: /* eblt_m1_col_9 */
    /* 2448  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L244C:
    /* 244C  mov	bx,ax */
    BX = AX;
L244E:
    /* 244E  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2450:
    /* 2450  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2453:
    /* 2453  push	dx */
    push16(DX);
L2454:
    /* 2454  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2457:
    /* 2457  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2459:
    /* 2459  out	dx,ax */
    asm_out16(DX, AX);
L245A:
    /* 245A  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L245D:
    /* 245D  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2460:
    /* 2460  out	dx,ax */
    asm_out16(DX, AX);
L2461:
    /* 2461  inc	dx */
    DX = (uint16_t)(DX + 1);
L2462:
    /* 2462  mov	ah,[si] */
    AH = rb(pDS, SI);
L2464:
    /* 2464  mov	[si],bl */
    wb(pDS, SI, BL);
L2466:
    /* 2466  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2468:
    /* 2468  out	dx,al */
    asm_out8(DX, AL);
L2469:
    /* 2469  mov	[si],bh */
    wb(pDS, SI, BH);
L246B:
    /* 246B  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L246D:
    /* 246D  out	dx,al */
    asm_out8(DX, AL);
L246E:
    /* 246E  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2471:
    /* 2471  inc	si */
    SI = (uint16_t)(SI + 1);
L2472:
    /* 2472  pop	dx */
    DX = pop16();
L2473: /* eblt_m1_col_8 */
    /* 2473  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2477:
    /* 2477  mov	bx,ax */
    BX = AX;
L2479:
    /* 2479  or	ah,al */
    AH = (uint8_t)(AH | AL);
L247B:
    /* 247B  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L247E:
    /* 247E  push	dx */
    push16(DX);
L247F:
    /* 247F  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2482:
    /* 2482  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2484:
    /* 2484  out	dx,ax */
    asm_out16(DX, AX);
L2485:
    /* 2485  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2488:
    /* 2488  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L248B:
    /* 248B  out	dx,ax */
    asm_out16(DX, AX);
L248C:
    /* 248C  inc	dx */
    DX = (uint16_t)(DX + 1);
L248D:
    /* 248D  mov	ah,[si] */
    AH = rb(pDS, SI);
L248F:
    /* 248F  mov	[si],bl */
    wb(pDS, SI, BL);
L2491:
    /* 2491  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2493:
    /* 2493  out	dx,al */
    asm_out8(DX, AL);
L2494:
    /* 2494  mov	[si],bh */
    wb(pDS, SI, BH);
L2496:
    /* 2496  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2498:
    /* 2498  out	dx,al */
    asm_out8(DX, AL);
L2499:
    /* 2499  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L249C:
    /* 249C  inc	si */
    SI = (uint16_t)(SI + 1);
L249D:
    /* 249D  pop	dx */
    DX = pop16();
L249E: /* eblt_m1_col_7 */
    /* 249E  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L24A2:
    /* 24A2  mov	bx,ax */
    BX = AX;
L24A4:
    /* 24A4  or	ah,al */
    AH = (uint8_t)(AH | AL);
L24A6:
    /* 24A6  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L24A9:
    /* 24A9  push	dx */
    push16(DX);
L24AA:
    /* 24AA  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L24AD:
    /* 24AD  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L24AF:
    /* 24AF  out	dx,ax */
    asm_out16(DX, AX);
L24B0:
    /* 24B0  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L24B3:
    /* 24B3  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L24B6:
    /* 24B6  out	dx,ax */
    asm_out16(DX, AX);
L24B7:
    /* 24B7  inc	dx */
    DX = (uint16_t)(DX + 1);
L24B8:
    /* 24B8  mov	ah,[si] */
    AH = rb(pDS, SI);
L24BA:
    /* 24BA  mov	[si],bl */
    wb(pDS, SI, BL);
L24BC:
    /* 24BC  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L24BE:
    /* 24BE  out	dx,al */
    asm_out8(DX, AL);
L24BF:
    /* 24BF  mov	[si],bh */
    wb(pDS, SI, BH);
L24C1:
    /* 24C1  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L24C3:
    /* 24C3  out	dx,al */
    asm_out8(DX, AL);
L24C4:
    /* 24C4  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L24C7:
    /* 24C7  inc	si */
    SI = (uint16_t)(SI + 1);
L24C8:
    /* 24C8  pop	dx */
    DX = pop16();
L24C9: /* eblt_m1_col_6 */
    /* 24C9  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L24CD:
    /* 24CD  mov	bx,ax */
    BX = AX;
L24CF:
    /* 24CF  or	ah,al */
    AH = (uint8_t)(AH | AL);
L24D1:
    /* 24D1  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L24D4:
    /* 24D4  push	dx */
    push16(DX);
L24D5:
    /* 24D5  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L24D8:
    /* 24D8  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L24DA:
    /* 24DA  out	dx,ax */
    asm_out16(DX, AX);
L24DB:
    /* 24DB  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L24DE:
    /* 24DE  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L24E1:
    /* 24E1  out	dx,ax */
    asm_out16(DX, AX);
L24E2:
    /* 24E2  inc	dx */
    DX = (uint16_t)(DX + 1);
L24E3:
    /* 24E3  mov	ah,[si] */
    AH = rb(pDS, SI);
L24E5:
    /* 24E5  mov	[si],bl */
    wb(pDS, SI, BL);
L24E7:
    /* 24E7  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L24E9:
    /* 24E9  out	dx,al */
    asm_out8(DX, AL);
L24EA:
    /* 24EA  mov	[si],bh */
    wb(pDS, SI, BH);
L24EC:
    /* 24EC  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L24EE:
    /* 24EE  out	dx,al */
    asm_out8(DX, AL);
L24EF:
    /* 24EF  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L24F2:
    /* 24F2  inc	si */
    SI = (uint16_t)(SI + 1);
L24F3:
    /* 24F3  pop	dx */
    DX = pop16();
L24F4: /* eblt_m1_col_5 */
    /* 24F4  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L24F8:
    /* 24F8  mov	bx,ax */
    BX = AX;
L24FA:
    /* 24FA  or	ah,al */
    AH = (uint8_t)(AH | AL);
L24FC:
    /* 24FC  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L24FF:
    /* 24FF  push	dx */
    push16(DX);
L2500:
    /* 2500  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2503:
    /* 2503  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2505:
    /* 2505  out	dx,ax */
    asm_out16(DX, AX);
L2506:
    /* 2506  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2509:
    /* 2509  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L250C:
    /* 250C  out	dx,ax */
    asm_out16(DX, AX);
L250D:
    /* 250D  inc	dx */
    DX = (uint16_t)(DX + 1);
L250E:
    /* 250E  mov	ah,[si] */
    AH = rb(pDS, SI);
L2510:
    /* 2510  mov	[si],bl */
    wb(pDS, SI, BL);
L2512:
    /* 2512  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2514:
    /* 2514  out	dx,al */
    asm_out8(DX, AL);
L2515:
    /* 2515  mov	[si],bh */
    wb(pDS, SI, BH);
L2517:
    /* 2517  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2519:
    /* 2519  out	dx,al */
    asm_out8(DX, AL);
L251A:
    /* 251A  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L251D:
    /* 251D  inc	si */
    SI = (uint16_t)(SI + 1);
L251E:
    /* 251E  pop	dx */
    DX = pop16();
L251F: /* eblt_m1_col_4 */
    /* 251F  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2523:
    /* 2523  mov	bx,ax */
    BX = AX;
L2525:
    /* 2525  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2527:
    /* 2527  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L252A:
    /* 252A  push	dx */
    push16(DX);
L252B:
    /* 252B  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L252E:
    /* 252E  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2530:
    /* 2530  out	dx,ax */
    asm_out16(DX, AX);
L2531:
    /* 2531  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L2534:
    /* 2534  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2537:
    /* 2537  out	dx,ax */
    asm_out16(DX, AX);
L2538:
    /* 2538  inc	dx */
    DX = (uint16_t)(DX + 1);
L2539:
    /* 2539  mov	ah,[si] */
    AH = rb(pDS, SI);
L253B:
    /* 253B  mov	[si],bl */
    wb(pDS, SI, BL);
L253D:
    /* 253D  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L253F:
    /* 253F  out	dx,al */
    asm_out8(DX, AL);
L2540:
    /* 2540  mov	[si],bh */
    wb(pDS, SI, BH);
L2542:
    /* 2542  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L2544:
    /* 2544  out	dx,al */
    asm_out8(DX, AL);
L2545:
    /* 2545  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2548:
    /* 2548  inc	si */
    SI = (uint16_t)(SI + 1);
L2549:
    /* 2549  pop	dx */
    DX = pop16();
L254A: /* eblt_m1_col_3 */
    /* 254A  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L254E:
    /* 254E  mov	bx,ax */
    BX = AX;
L2550:
    /* 2550  or	ah,al */
    AH = (uint8_t)(AH | AL);
L2552:
    /* 2552  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2555:
    /* 2555  push	dx */
    push16(DX);
L2556:
    /* 2556  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2559:
    /* 2559  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L255B:
    /* 255B  out	dx,ax */
    asm_out16(DX, AX);
L255C:
    /* 255C  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L255F:
    /* 255F  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L2562:
    /* 2562  out	dx,ax */
    asm_out16(DX, AX);
L2563:
    /* 2563  inc	dx */
    DX = (uint16_t)(DX + 1);
L2564:
    /* 2564  mov	ah,[si] */
    AH = rb(pDS, SI);
L2566:
    /* 2566  mov	[si],bl */
    wb(pDS, SI, BL);
L2568:
    /* 2568  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L256A:
    /* 256A  out	dx,al */
    asm_out8(DX, AL);
L256B:
    /* 256B  mov	[si],bh */
    wb(pDS, SI, BH);
L256D:
    /* 256D  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L256F:
    /* 256F  out	dx,al */
    asm_out8(DX, AL);
L2570:
    /* 2570  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L2573:
    /* 2573  inc	si */
    SI = (uint16_t)(SI + 1);
L2574:
    /* 2574  pop	dx */
    DX = pop16();
L2575: /* eblt_m1_col_2 */
    /* 2575  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L2579:
    /* 2579  mov	bx,ax */
    BX = AX;
L257B:
    /* 257B  or	ah,al */
    AH = (uint8_t)(AH | AL);
L257D:
    /* 257D  add	bp,2 */
    BP = (uint16_t)(BP + 0x2);
L2580:
    /* 2580  push	dx */
    push16(DX);
L2581:
    /* 2581  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L2584:
    /* 2584  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L2586:
    /* 2586  out	dx,ax */
    asm_out16(DX, AX);
L2587:
    /* 2587  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L258A:
    /* 258A  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L258D:
    /* 258D  out	dx,ax */
    asm_out16(DX, AX);
L258E:
    /* 258E  inc	dx */
    DX = (uint16_t)(DX + 1);
L258F:
    /* 258F  mov	ah,[si] */
    AH = rb(pDS, SI);
L2591:
    /* 2591  mov	[si],bl */
    wb(pDS, SI, BL);
L2593:
    /* 2593  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L2595:
    /* 2595  out	dx,al */
    asm_out8(DX, AL);
L2596:
    /* 2596  mov	[si],bh */
    wb(pDS, SI, BH);
L2598:
    /* 2598  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L259A:
    /* 259A  out	dx,al */
    asm_out8(DX, AL);
L259B:
    /* 259B  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L259E:
    /* 259E  inc	si */
    SI = (uint16_t)(SI + 1);
L259F:
    /* 259F  pop	dx */
    DX = pop16();
L25A0: /* eblt_m1_col_1 */
    /* 25A0  mov	ax,es:[bp] */
    AX = rw(pES, BP);
L25A4:
    /* 25A4  mov	bx,ax */
    BX = AX;
L25A6:
    /* 25A6  or	ah,al */
    AH = (uint8_t)(AH | AL);
L25A8:
    /* 25A8  add	bp,2 */
    BP = add16(BP, 0x2, 0);
L25AB:
    /* 25AB  push	dx */
    push16(DX);
L25AC:
    /* 25AC  mov	dx,PORT_GC_INDEX */
    DX = 0x3CE;
L25AF:
    /* 25AF  mov	al,GC_IX_BIT_MASK */
    AL = 0x8;
L25B1:
    /* 25B1  out	dx,ax */
    asm_out16(DX, AX);
L25B2:
    /* 25B2  mov	dx,PORT_SEQ_INDEX */
    DX = 0x3C4;
L25B5:
    /* 25B5  mov	ax,SEQ_MAPMASK_PLANE2 */
    AX = 0x402;
L25B8:
    /* 25B8  out	dx,ax */
    asm_out16(DX, AX);
L25B9:
    /* 25B9  inc	dx */
    DX = inc16(DX);
L25BA:
    /* 25BA  mov	ah,[si] */
    AH = rb(pDS, SI);
L25BC:
    /* 25BC  mov	[si],bl */
    wb(pDS, SI, BL);
L25BE:
    /* 25BE  mov	al,MAPMASK_PLANE3 */
    AL = 0x8;
L25C0:
    /* 25C0  out	dx,al */
    asm_out8(DX, AL);
L25C1:
    /* 25C1  mov	[si],bh */
    wb(pDS, SI, BH);
L25C3:
    /* 25C3  mov	al,MAPMASK_PLANES_0_1 */
    AL = 0x3;
L25C5:
    /* 25C5  out	dx,al */
    asm_out8(DX, AL);
L25C6:
    /* 25C6  mov	byte ptr [si],0 */
    wb(pDS, SI, 0x0);
L25C9:
    /* 25C9  inc	si */
    SI = inc16(SI);
L25CA:
    /* 25CA  pop	dx */
    DX = pop16();

    /* next row of a mode 1 image */
L25CB: /* eblt_m1_row_next */
    /* 25CB  dec	word ptr cs:blt_rows_left */
    ww(CODE_SPRITES, 0x3213, dec16(rw(CODE_SPRITES, 0x3213)));
L25D0:
    /* 25D0  js	short eblt_m1_done_j */
    if (SF) goto L25DE;
L25D2:
    /* 25D2  add	bp,cs:blt_src_row_step */
    BP = (uint16_t)(BP + rw(CODE_SPRITES, 0x3211));
L25D7:
    /* 25D7  add	si,cs:blt_dst_row_step */
    SI = add16(SI, rw(CODE_SPRITES, 0x320F), 0);
L25DC: /* eblt_m1_row_start */
    /* 25DC  jmp	short eblt_handler_patch */
    goto L25E1;
L25DE: /* eblt_m1_done_j */
    /* 25DE  jmp	eblt_done */
    goto L2139;

    /* the jump to the row's first column: the operand of this mov is patched by _ega_blit's setup */
L25E1: /* eblt_handler_patch */
    /* 25E1  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x25E2);
L25E4:
    /* 25E4  jmp	ax */
    return ASM_JMP(0x0CEC, AX);

    /* ---- Tandy (video mode 3): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
       tdy_rect_show: the Tandy (mode 3) rectangle copy; tdy_image_fixup converts planar words;
       tdy_bank_fixup/tdy_clip_rect_set/tdy_list_draw: the Tandy (mode 3) variants of cga_bank_fixup, cga_clip_rect_set, cga_list_draw and _ega_spr_list_draw.
       stack arguments of rect_show: the code takes the width from a_x1 - a_x0 and the rows from a_y1 - a_y0 */
L25E6: /* tdy_rect_show */
    /* 25E6  mov	cx,[bp+a_x1] */
    CX = rw(pSS, BP + 0x6);
L25E9:
    /* 25E9  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L25EB:
    /* 25EB  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L25EE:
    /* 25EE  and	cx,-2 */
    CX = (uint16_t)(CX & 0xFFFE);
L25F1:
    /* 25F1  mov	di,[bp+a_x0] */
    DI = rw(pSS, BP + 0x4);
L25F4:
    /* 25F4  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L25F6:
    /* 25F6  and	di,-2 */
    DI = (uint16_t)(DI & 0xFFFE);
L25F9:
    /* 25F9  sub	cx,di */
    CX = (uint16_t)(CX - DI);
L25FB:
    /* 25FB  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L25FE:
    /* 25FE  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L2600:
    /* 2600  mov	bx,[bp+a_y0] */
    BX = rw(pSS, BP + 0x8);
L2603:
    /* 2603  and	bx,-4 */
    BX = (uint16_t)(BX & 0xFFFC);
L2606:
    /* 2606  mov	dx,[bp+a_y1] */
    DX = rw(pSS, BP + 0xA);
L2609:
    /* 2609  sub	dx,bx */
    DX = (uint16_t)(DX - BX);
L260B:
    /* 260B  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L260D:
    /* 260D  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L260F:
    /* 260F  mov	ax,SEG_COLOR_VIDEO */
    AX = 0xB800;
L2612:
    /* 2612  mov	es,ax */
    SET_ES(AX);
L2614:
    /* 2614  mov	al,28h */
    AL = 0x28;
L2616:
    /* 2616  mul	bl */
    mul8(BL);
L2618:
    /* 2618  mov	bx,cx */
    BX = CX;
L261A:
    /* 261A  mov	si,offset _draw_base_off */
    SI = 0x56E2;
L261D:
    /* 261D  add	si,di */
    SI = (uint16_t)(SI + DI);
L261F:
    /* 261F  add	di,ax */
    DI = (uint16_t)(DI + AX);
L2621:
    /* 2621  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L2623:
    /* 2623  add	si,ax */
    SI = (uint16_t)(SI + AX);
L2625:
    /* 2625  mov	ax,bx */
    AX = BX;
L2627:
    /* 2627  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L2629:
    /* 2629  mov	bp,TDY_ROW_BYTES */
    BP = 0xA0;
L262C: /* tdy_show_row_quad */
    /* 262C  mov	cx,bx */
    CX = BX;
L262E:
    /* 262E  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L2630:
    /* 2630  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L2632:
    /* 2632  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L2634:
    /* 2634  add	di,TDY_BANK_STEP */
    DI = (uint16_t)(DI + 0x2000);
L2638:
    /* 2638  add	si,bp */
    SI = (uint16_t)(SI + BP);
L263A:
    /* 263A  mov	cx,bx */
    CX = BX;
L263C:
    /* 263C  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L263E:
    /* 263E  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L2640:
    /* 2640  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L2642:
    /* 2642  add	di,TDY_BANK_STEP */
    DI = (uint16_t)(DI + 0x2000);
L2646:
    /* 2646  add	si,bp */
    SI = (uint16_t)(SI + BP);
L2648:
    /* 2648  mov	cx,bx */
    CX = BX;
L264A:
    /* 264A  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L264C:
    /* 264C  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L264E:
    /* 264E  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L2650:
    /* 2650  add	di,TDY_BANK_STEP */
    DI = (uint16_t)(DI + 0x2000);
L2654:
    /* 2654  add	si,bp */
    SI = (uint16_t)(SI + BP);
L2656:
    /* 2656  mov	cx,bx */
    CX = BX;
L2658:
    /* 2658  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L265A:
    /* 265A  sub	si,ax */
    SI = (uint16_t)(SI - AX);
L265C:
    /* 265C  sub	di,ax */
    DI = (uint16_t)(DI - AX);
L265E:
    /* 265E  sub	di,3*TDY_BANK_STEP */
    DI = (uint16_t)(DI - 0x6000);
L2662:
    /* 2662  add	di,bp */
    DI = (uint16_t)(DI + BP);
L2664:
    /* 2664  add	si,bp */
    SI = add16(SI, BP, 0);
L2666:
    /* 2666  dec	dx */
    DX = dec16(DX);
L2667:
    /* 2667  jne	tdy_show_row_quad */
    if (!ZF) goto L262C;
L2669:
    /* 2669  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L266A: /* tdy_image_fixup */
    /* 266A  push	ds */
    push16(asm_ds);
L266B:
    /* 266B  push	di */
    push16(DI);
L266C:
    /* 266C  push	si */
    push16(SI);
L266D:
    /* 266D  push	ax */
    push16(AX);
L266E:
    /* 266E  push	bx */
    push16(BX);
L266F:
    /* 266F  push	cx */
    push16(CX);
L2670:
    /* 2670  push	dx */
    push16(DX);
L2671:
    /* 2671  lds	di,es:[di] */
    { uint16_t o_ = rw(pES, (uint16_t)(DI)), s_ = rw(pES, (uint16_t)(DI + 2));
    DI = o_;
    SET_DS(s_); }
L2674:
    /* 2674  mov	cx,[di-24h] */
    CX = rw(pDS, DI + 0xFFDC);
L2677:
    /* 2677  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L2679:
    /* 2679  and	cx,cx */
    CX = logic16((uint16_t)(CX & CX));
L267B:
    /* 267B  js	short tfix_exit_j */
    if (SF) goto L2683;
L267D:
    /* 267D  je	short tfix_exit_j */
    if (ZF) goto L2683;
L267F:
    /* 267F  mov	si,di */
    SI = DI;
L2681:
    /* 2681  jmp	short tfix_row */
    goto L2686;
L2683: /* tfix_exit_j */
    /* 2683  jmp	tfix_empty_j */
    goto L27EE;
L2686: /* tfix_row */
    /* 2686  mov	ax,[di-22h] */
    AX = rw(pDS, DI + 0xFFDE);
L2689:
    /* 2689  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L268B:
    /* 268B  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L268D:
    /* 268D  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L268F:
    /* 268F  mov	dx,ax */
    DX = AX;
L2691:
    /* 2691  and	dx,dx */
    DX = logic16((uint16_t)(DX & DX));
L2693:
    /* 2693  js	tfix_exit_j */
    if (SF) goto L2683;
L2695:
    /* 2695  je	tfix_exit_j */
    if (ZF) goto L2683;
L2697:
    /* 2697  mov	ax,[di-16h] */
    AX = rw(pDS, DI + 0xFFEA);
L269A:
    /* 269A  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L269C:
    /* 269C  cmp	ax,3 */
    sub16(AX, 0x3, 0);
L269F:
    /* 269F  je $+5 */
    if (ZF) goto L26A4;
L26A1:
    /* 26A1  jmp	tfix_not3_j */
    goto L27F0;
L26A4: /* tfix_group */
    /* 26A4  push	cx */
    push16(CX);
L26A5:
    /* 26A5  push	dx */
    push16(DX);
L26A6:
    /* 26A6  push	di */
    push16(DI);
L26A7:
    /* 26A7  mov	ax,[si] */
    AX = rw(pDS, SI);
L26A9:
    /* 26A9  mov	bx,[si+2] */
    BX = rw(pDS, SI + 0x2);
L26AC:
    /* 26AC  mov	cx,[si+4] */
    CX = rw(pDS, SI + 0x4);
L26AF:
    /* 26AF  mov	dx,[si+6] */
    DX = rw(pDS, SI + 0x6);
L26B2:
    /* 26B2  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L26B4:
    /* 26B4  xchg	bl,bh */
    { uint8_t t_ = BH;
    BH = BL;
    BL = t_; }
L26B6:
    /* 26B6  xchg	cl,ch */
    { uint8_t t_ = CH;
    CH = CL;
    CL = t_; }
L26B8:
    /* 26B8  xchg	dl,dh */
    { uint8_t t_ = DH;
    DH = DL;
    DL = t_; }
L26BA:
    /* 26BA  rcl	dx,1 */
    DX = rcl16(DX, 1);
L26BC:
    /* 26BC  rcl	di,1 */
    DI = rcl16(DI, 1);
L26BE:
    /* 26BE  rcl	cx,1 */
    CX = rcl16(CX, 1);
L26C0:
    /* 26C0  rcl	di,1 */
    DI = rcl16(DI, 1);
L26C2:
    /* 26C2  rcl	bx,1 */
    BX = rcl16(BX, 1);
L26C4:
    /* 26C4  rcl	di,1 */
    DI = rcl16(DI, 1);
L26C6:
    /* 26C6  rcl	ax,1 */
    AX = rcl16(AX, 1);
L26C8:
    /* 26C8  rcl	di,1 */
    DI = rcl16(DI, 1);
L26CA:
    /* 26CA  rcl	dx,1 */
    DX = rcl16(DX, 1);
L26CC:
    /* 26CC  rcl	di,1 */
    DI = rcl16(DI, 1);
L26CE:
    /* 26CE  rcl	cx,1 */
    CX = rcl16(CX, 1);
L26D0:
    /* 26D0  rcl	di,1 */
    DI = rcl16(DI, 1);
L26D2:
    /* 26D2  rcl	bx,1 */
    BX = rcl16(BX, 1);
L26D4:
    /* 26D4  rcl	di,1 */
    DI = rcl16(DI, 1);
L26D6:
    /* 26D6  rcl	ax,1 */
    AX = rcl16(AX, 1);
L26D8:
    /* 26D8  rcl	di,1 */
    DI = rcl16(DI, 1);
L26DA:
    /* 26DA  rcl	dx,1 */
    DX = rcl16(DX, 1);
L26DC:
    /* 26DC  rcl	di,1 */
    DI = rcl16(DI, 1);
L26DE:
    /* 26DE  rcl	cx,1 */
    CX = rcl16(CX, 1);
L26E0:
    /* 26E0  rcl	di,1 */
    DI = rcl16(DI, 1);
L26E2:
    /* 26E2  rcl	bx,1 */
    BX = rcl16(BX, 1);
L26E4:
    /* 26E4  rcl	di,1 */
    DI = rcl16(DI, 1);
L26E6:
    /* 26E6  rcl	ax,1 */
    AX = rcl16(AX, 1);
L26E8:
    /* 26E8  rcl	di,1 */
    DI = rcl16(DI, 1);
L26EA:
    /* 26EA  rcl	dx,1 */
    DX = rcl16(DX, 1);
L26EC:
    /* 26EC  rcl	di,1 */
    DI = rcl16(DI, 1);
L26EE:
    /* 26EE  rcl	cx,1 */
    CX = rcl16(CX, 1);
L26F0:
    /* 26F0  rcl	di,1 */
    DI = rcl16(DI, 1);
L26F2:
    /* 26F2  rcl	bx,1 */
    BX = rcl16(BX, 1);
L26F4:
    /* 26F4  rcl	di,1 */
    DI = rcl16(DI, 1);
L26F6:
    /* 26F6  rcl	ax,1 */
    AX = rcl16(AX, 1);
L26F8:
    /* 26F8  rcl	di,1 */
    DI = rcl16(DI, 1);
L26FA:
    /* 26FA  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L26FB:
    /* 26FB  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L26FD:
    /* 26FD  mov	[si],ax */
    ww(pDS, SI, AX);
L26FF:
    /* 26FF  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L2700:
    /* 2700  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2702:
    /* 2702  rcl	di,1 */
    DI = rcl16(DI, 1);
L2704:
    /* 2704  rcl	cx,1 */
    CX = rcl16(CX, 1);
L2706:
    /* 2706  rcl	di,1 */
    DI = rcl16(DI, 1);
L2708:
    /* 2708  rcl	bx,1 */
    BX = rcl16(BX, 1);
L270A:
    /* 270A  rcl	di,1 */
    DI = rcl16(DI, 1);
L270C:
    /* 270C  rcl	ax,1 */
    AX = rcl16(AX, 1);
L270E:
    /* 270E  rcl	di,1 */
    DI = rcl16(DI, 1);
L2710:
    /* 2710  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2712:
    /* 2712  rcl	di,1 */
    DI = rcl16(DI, 1);
L2714:
    /* 2714  rcl	cx,1 */
    CX = rcl16(CX, 1);
L2716:
    /* 2716  rcl	di,1 */
    DI = rcl16(DI, 1);
L2718:
    /* 2718  rcl	bx,1 */
    BX = rcl16(BX, 1);
L271A:
    /* 271A  rcl	di,1 */
    DI = rcl16(DI, 1);
L271C:
    /* 271C  rcl	ax,1 */
    AX = rcl16(AX, 1);
L271E:
    /* 271E  rcl	di,1 */
    DI = rcl16(DI, 1);
L2720:
    /* 2720  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2722:
    /* 2722  rcl	di,1 */
    DI = rcl16(DI, 1);
L2724:
    /* 2724  rcl	cx,1 */
    CX = rcl16(CX, 1);
L2726:
    /* 2726  rcl	di,1 */
    DI = rcl16(DI, 1);
L2728:
    /* 2728  rcl	bx,1 */
    BX = rcl16(BX, 1);
L272A:
    /* 272A  rcl	di,1 */
    DI = rcl16(DI, 1);
L272C:
    /* 272C  rcl	ax,1 */
    AX = rcl16(AX, 1);
L272E:
    /* 272E  rcl	di,1 */
    DI = rcl16(DI, 1);
L2730:
    /* 2730  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2732:
    /* 2732  rcl	di,1 */
    DI = rcl16(DI, 1);
L2734:
    /* 2734  rcl	cx,1 */
    CX = rcl16(CX, 1);
L2736:
    /* 2736  rcl	di,1 */
    DI = rcl16(DI, 1);
L2738:
    /* 2738  rcl	bx,1 */
    BX = rcl16(BX, 1);
L273A:
    /* 273A  rcl	di,1 */
    DI = rcl16(DI, 1);
L273C:
    /* 273C  rcl	ax,1 */
    AX = rcl16(AX, 1);
L273E:
    /* 273E  rcl	di,1 */
    DI = rcl16(DI, 1);
L2740:
    /* 2740  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L2741:
    /* 2741  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L2743:
    /* 2743  mov	[si+2],ax */
    ww(pDS, SI + 0x2, AX);
L2746:
    /* 2746  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L2747:
    /* 2747  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2749:
    /* 2749  rcl	di,1 */
    DI = rcl16(DI, 1);
L274B:
    /* 274B  rcl	cx,1 */
    CX = rcl16(CX, 1);
L274D:
    /* 274D  rcl	di,1 */
    DI = rcl16(DI, 1);
L274F:
    /* 274F  rcl	bx,1 */
    BX = rcl16(BX, 1);
L2751:
    /* 2751  rcl	di,1 */
    DI = rcl16(DI, 1);
L2753:
    /* 2753  rcl	ax,1 */
    AX = rcl16(AX, 1);
L2755:
    /* 2755  rcl	di,1 */
    DI = rcl16(DI, 1);
L2757:
    /* 2757  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2759:
    /* 2759  rcl	di,1 */
    DI = rcl16(DI, 1);
L275B:
    /* 275B  rcl	cx,1 */
    CX = rcl16(CX, 1);
L275D:
    /* 275D  rcl	di,1 */
    DI = rcl16(DI, 1);
L275F:
    /* 275F  rcl	bx,1 */
    BX = rcl16(BX, 1);
L2761:
    /* 2761  rcl	di,1 */
    DI = rcl16(DI, 1);
L2763:
    /* 2763  rcl	ax,1 */
    AX = rcl16(AX, 1);
L2765:
    /* 2765  rcl	di,1 */
    DI = rcl16(DI, 1);
L2767:
    /* 2767  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2769:
    /* 2769  rcl	di,1 */
    DI = rcl16(DI, 1);
L276B:
    /* 276B  rcl	cx,1 */
    CX = rcl16(CX, 1);
L276D:
    /* 276D  rcl	di,1 */
    DI = rcl16(DI, 1);
L276F:
    /* 276F  rcl	bx,1 */
    BX = rcl16(BX, 1);
L2771:
    /* 2771  rcl	di,1 */
    DI = rcl16(DI, 1);
L2773:
    /* 2773  rcl	ax,1 */
    AX = rcl16(AX, 1);
L2775:
    /* 2775  rcl	di,1 */
    DI = rcl16(DI, 1);
L2777:
    /* 2777  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2779:
    /* 2779  rcl	di,1 */
    DI = rcl16(DI, 1);
L277B:
    /* 277B  rcl	cx,1 */
    CX = rcl16(CX, 1);
L277D:
    /* 277D  rcl	di,1 */
    DI = rcl16(DI, 1);
L277F:
    /* 277F  rcl	bx,1 */
    BX = rcl16(BX, 1);
L2781:
    /* 2781  rcl	di,1 */
    DI = rcl16(DI, 1);
L2783:
    /* 2783  rcl	ax,1 */
    AX = rcl16(AX, 1);
L2785:
    /* 2785  rcl	di,1 */
    DI = rcl16(DI, 1);
L2787:
    /* 2787  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L2788:
    /* 2788  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L278A:
    /* 278A  mov	[si+4],ax */
    ww(pDS, SI + 0x4, AX);
L278D:
    /* 278D  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L278E:
    /* 278E  rcl	dx,1 */
    DX = rcl16(DX, 1);
L2790:
    /* 2790  rcl	di,1 */
    DI = rcl16(DI, 1);
L2792:
    /* 2792  rcl	cx,1 */
    CX = rcl16(CX, 1);
L2794:
    /* 2794  rcl	di,1 */
    DI = rcl16(DI, 1);
L2796:
    /* 2796  rcl	bx,1 */
    BX = rcl16(BX, 1);
L2798:
    /* 2798  rcl	di,1 */
    DI = rcl16(DI, 1);
L279A:
    /* 279A  rcl	ax,1 */
    AX = rcl16(AX, 1);
L279C:
    /* 279C  rcl	di,1 */
    DI = rcl16(DI, 1);
L279E:
    /* 279E  rcl	dx,1 */
    DX = rcl16(DX, 1);
L27A0:
    /* 27A0  rcl	di,1 */
    DI = rcl16(DI, 1);
L27A2:
    /* 27A2  rcl	cx,1 */
    CX = rcl16(CX, 1);
L27A4:
    /* 27A4  rcl	di,1 */
    DI = rcl16(DI, 1);
L27A6:
    /* 27A6  rcl	bx,1 */
    BX = rcl16(BX, 1);
L27A8:
    /* 27A8  rcl	di,1 */
    DI = rcl16(DI, 1);
L27AA:
    /* 27AA  rcl	ax,1 */
    AX = rcl16(AX, 1);
L27AC:
    /* 27AC  rcl	di,1 */
    DI = rcl16(DI, 1);
L27AE:
    /* 27AE  rcl	dx,1 */
    DX = rcl16(DX, 1);
L27B0:
    /* 27B0  rcl	di,1 */
    DI = rcl16(DI, 1);
L27B2:
    /* 27B2  rcl	cx,1 */
    CX = rcl16(CX, 1);
L27B4:
    /* 27B4  rcl	di,1 */
    DI = rcl16(DI, 1);
L27B6:
    /* 27B6  rcl	bx,1 */
    BX = rcl16(BX, 1);
L27B8:
    /* 27B8  rcl	di,1 */
    DI = rcl16(DI, 1);
L27BA:
    /* 27BA  rcl	ax,1 */
    AX = rcl16(AX, 1);
L27BC:
    /* 27BC  rcl	di,1 */
    DI = rcl16(DI, 1);
L27BE:
    /* 27BE  rcl	dx,1 */
    DX = rcl16(DX, 1);
L27C0:
    /* 27C0  rcl	di,1 */
    DI = rcl16(DI, 1);
L27C2:
    /* 27C2  rcl	cx,1 */
    CX = rcl16(CX, 1);
L27C4:
    /* 27C4  rcl	di,1 */
    DI = rcl16(DI, 1);
L27C6:
    /* 27C6  rcl	bx,1 */
    BX = rcl16(BX, 1);
L27C8:
    /* 27C8  rcl	di,1 */
    DI = rcl16(DI, 1);
L27CA:
    /* 27CA  rcl	ax,1 */
    AX = rcl16(AX, 1);
L27CC:
    /* 27CC  rcl	di,1 */
    DI = rcl16(DI, 1);
L27CE:
    /* 27CE  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L27CF:
    /* 27CF  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L27D1:
    /* 27D1  mov	[si+6],ax */
    ww(pDS, SI + 0x6, AX);
L27D4:
    /* 27D4  xchg	di,ax */
    { uint16_t t_ = DI;
    DI = AX;
    AX = t_; }
L27D5:
    /* 27D5  pop	di */
    DI = pop16();
L27D6:
    /* 27D6  pop	dx */
    DX = pop16();
L27D7:
    /* 27D7  pop	cx */
    CX = pop16();
L27D8:
    /* 27D8  add	si,8 */
    SI = add16(SI, 0x8, 0);
L27DB:
    /* 27DB  dec	dx */
    DX = dec16(DX);
L27DC:
    /* 27DC  jne	short tfix_group_j */
    if (!ZF) goto L27EB;
L27DE:
    /* 27DE  loop	short tfix_row_j */
    if (--CX) goto L27E8;
L27E0: /* tfix_exit */
    /* 27E0  pop	dx */
    DX = pop16();
L27E1:
    /* 27E1  pop	cx */
    CX = pop16();
L27E2:
    /* 27E2  pop	bx */
    BX = pop16();
L27E3:
    /* 27E3  pop	ax */
    AX = pop16();
L27E4:
    /* 27E4  pop	si */
    SI = pop16();
L27E5:
    /* 27E5  pop	di */
    DI = pop16();
L27E6:
    /* 27E6  pop	ds */
    SET_DS(pop16());
L27E7:
    /* 27E7  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L27E8: /* tfix_row_j */
    /* 27E8  jmp	tfix_row */
    goto L2686;
L27EB: /* tfix_group_j */
    /* 27EB  jmp	tfix_group */
    goto L26A4;
L27EE: /* tfix_empty_j */
    /* 27EE  jmp	tfix_exit */
    goto L27E0;
L27F0: /* tfix_not3_j */
    /* 27F0  jmp	tfix_exit */
    goto L27E0;
L27F2: /* tdy_bank_fixup */
    /* 27F2  les	di,[bp+a_ptr] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    DI = o_;
    SET_ES(s_); }
L27F5: /* tdy_bank_entry */
    /* 27F5  mov	ax,es */
    AX = asm_es;
L27F7:
    /* 27F7  mov	bx,es:[di] */
    BX = rw(pES, DI);
L27FA:
    /* 27FA  cmp	bx,-1 */
    sub16(BX, 0xFFFF, 0);
L27FD:
    /* 27FD  je	short tdy_bank_next */
    if (ZF) goto L2837;
L27FF:
    /* 27FF  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L2801:
    /* 2801  ror	bx,1 */
    BX = ror16(BX, 1);
L2803:
    /* 2803  ror	bx,1 */
    BX = ror16(BX, 1);
L2805:
    /* 2805  ror	bx,1 */
    BX = ror16(BX, 1);
L2807:
    /* 2807  ror	bx,1 */
    BX = ror16(BX, 1);
L2809:
    /* 2809  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L280B:
    /* 280B  mov	cx,bx */
    CX = BX;
L280D:
    /* 280D  mov	bx,es:[di+2] */
    BX = rw(pES, DI + 0x2);
L2811:
    /* 2811  or	cx,bx */
    CX = logic16((uint16_t)(CX | BX));
L2813:
    /* 2813  je	short tdy_bank_done */
    if (ZF) goto L283C;
L2815:
    /* 2815  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L2817:
    /* 2817  mov	cx,bx */
    CX = BX;
L2819:
    /* 2819  and	cx,15 */
    CX = (uint16_t)(CX & 0xF);
L281C:
    /* 281C  add	cx,800h */
    CX = (uint16_t)(CX + 0x800);
L2820:
    /* 2820  and	bx,-16 */
    BX = (uint16_t)(BX & 0xFFF0);
L2823:
    /* 2823  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L2825:
    /* 2825  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L2827:
    /* 2827  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L2829:
    /* 2829  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L282B:
    /* 282B  add	ax,bx */
    AX = (uint16_t)(AX + BX);
L282D:
    /* 282D  mov	es:[di+2],ax */
    ww(pES, DI + 0x2, AX);
L2831:
    /* 2831  mov	es:[di],cx */
    ww(pES, DI, CX);
L2834:
    /* 2834  call	tdy_image_fixup */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x266A), 0x2837)) != 0) return c;
L2837: /* tdy_bank_next */
    /* 2837  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L283A:
    /* 283A  jmp	tdy_bank_entry */
    goto L27F5;
L283C: /* tdy_bank_done */
    /* 283C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* tdy_clip_rect_set: the Tandy driver's clip setup (video_mode 3). A latent bug in the original: it
       reads clip_rect_set's arguments as left, right, top, bottom (they are left, top, right, bottom) and
       writes only _clip_x2_or_w/_clip_y2_or_h, while its clipper reads _clip_w_or_x2/_clip_h_or_y2 (left at
       EGA's 28h, C8h). Never seen: only EGA and VGA can be chosen (GFXMODE's _mode_avail, keys F2/F3).
       stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
       them. This handler takes the second for the right edge and the third for the top, as the CGA one. */
L283D: /* tdy_clip_rect_set */
    /* 283D  mov	cx,[bp+a_top] */
    CX = rw(pSS, BP + 0x6);
L2840:
    /* 2840  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L2842:
    /* 2842  add	cx,1 */
    CX = (uint16_t)(CX + 0x1);
L2845:
    /* 2845  and	cx,-2 */
    CX = (uint16_t)(CX & 0xFFFE);
L2848:
    /* 2848  mov	di,[bp+a_left] */
    DI = rw(pSS, BP + 0x4);
L284B:
    /* 284B  shr	di,1 */
    DI = (uint16_t)(DI >> 1);
L284D:
    /* 284D  and	di,-2 */
    DI = (uint16_t)(DI & 0xFFFE);
L2850:
    /* 2850  sub	cx,di */
    CX = (uint16_t)(CX - DI);
L2852:
    /* 2852  mov	_clip_left,di */
    ww(pDS, 0x680D, DI);
L2856:
    /* 2856  mov	_clip_x2_or_w,cx */
    ww(pDS, 0x680F, CX);
L285A:
    /* 285A  mov	di,[bp+a_right] */
    DI = rw(pSS, BP + 0x8);
L285D:
    /* 285D  mov	_clip_top,di */
    ww(pDS, 0x6811, DI);
L2861:
    /* 2861  mov	cx,[bp+a_bottom] */
    CX = rw(pSS, BP + 0xA);
L2864:
    /* 2864  sub	cx,di */
    CX = sub16(CX, DI, 0);
L2866:
    /* 2866  mov	_clip_y2_or_h,cx */
    ww(pDS, 0x6813, CX);
L286A:
    /* 286A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack argument of sprite_list_draw */
L286B: /* tdy_list_draw */
    /* 286B  les	bx,[bp+a_list] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    BX = o_;
    SET_ES(s_); }
L286E:
    /* 286E  or	bx,bx */
    BX = logic16((uint16_t)(BX | BX));
L2870:
    /* 2870  je	short tdy_list_draw_ret */
    if (ZF) goto L2875;
L2872:
    /* 2872  call	tdy_spr_list_set */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x2876), 0x2875)) != 0) return c;
L2875: /* tdy_list_draw_ret */
    /* 2875  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2876: /* tdy_spr_list_set */
    /* 2876  mov	word ptr _sprite_list,bx */
    ww(pDS, 0x6809, BX);
L287A:
    /* 287A  mov	si,es */
    SI = asm_es;
L287C:
    /* 287C  mov	_sprite_list_seg,si */
    ww(pDS, 0x680B, SI);
L2880:
    /* 2880  mov	ax,bx */
    AX = BX;
L2882:
    /* 2882  or	ax,si */
    AX = logic16((uint16_t)(AX | SI));
L2884:
    /* 2884  je	short tdy_list_set_ret */
    if (ZF) goto L2889;
L2886:
    /* 2886  call	tdy_spr_list_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x288A), 0x2889)) != 0) return c;
L2889: /* tdy_list_set_ret */
    /* 2889  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L288A: /* tdy_spr_list_draw */
    /* 288A  les	bx,_sprite_list */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x6809)), s_ = rw(pDS, (uint16_t)(0x6809 + 2));
    BX = o_;
    SET_ES(s_); }
L288E: /* tdy_walk_obj */
    /* 288E  push	es */
    push16(asm_es);
L288F:
    /* 288F  les	di,es:[bx] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX)), s_ = rw(pES, (uint16_t)(BX + 2));
    DI = o_;
    SET_ES(s_); }
L2892:
    /* 2892  mov	ax,es */
    AX = asm_es;
L2894:
    /* 2894  or	ax,di */
    AX = logic16((uint16_t)(AX | DI));
L2896:
    /* 2896  je	short tdy_walk_end_j */
    if (ZF) goto L289B;
L2898:
    /* 2898  push	bx */
    push16(BX);
L2899:
    /* 2899  jmp	short tdy_walk_test */
    goto L28A1;
L289B: /* tdy_walk_end_j */
    /* 289B  jmp	tdy_walk_done */
    goto L292D;
L289E: /* tdy_walk_next_j */
    /* 289E  jmp	tdy_walk_next */
    goto L2925;
L28A1: /* tdy_walk_test */
    /* 28A1  mov	al,es:[di+SPR_FLAGS] */
    AL = rb(pES, DI + 0xA);
L28A5:
    /* 28A5  test	al,SPRF_DRAW */
    logic8((uint8_t)(AL & 0x80));
L28A7:
    /* 28A7  je	tdy_walk_next_j */
    if (ZF) goto L289E;
L28A9:
    /* 28A9  mov	ax,es:[di+SPR_X] */
    AX = rw(pES, DI);
L28AC:
    /* 28AC  sub	ax,es:[di+SPR_ORIGIN_X] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x14));
L28B0:
    /* 28B0  mov	bx,ax */
    BX = AX;
L28B2:
    /* 28B2  and	bl,1 */
    BL = (uint8_t)(BL & 0x1);
L28B5:
    /* 28B5  add	bl,bl */
    BL = (uint8_t)(BL + BL);
L28B7:
    /* 28B7  add	bl,bl */
    BL = (uint8_t)(BL + BL);
L28B9:
    /* 28B9  mov	cs:blt_x_shift,bl */
    wb(CODE_SPRITES, 0x3216, BL);
L28BE:
    /* 28BE  sar	ax,1 */
    AX = (uint16_t)((int16_t)AX >> 1);
L28C0:
    /* 28C0  mov	_spr_col,ax */
    ww(pDS, 0x6821, AX);
L28C3:
    /* 28C3  mov	ax,es:[di+SPR_Y] */
    AX = rw(pES, DI + 0x2);
L28C7:
    /* 28C7  sub	ax,es:[di+SPR_ORIGIN_Y] */
    AX = (uint16_t)(AX - rw(pES, DI + 0x16));
L28CB:
    /* 28CB  mov	_spr_row,ax */
    ww(pDS, 0x6823, AX);
L28CE:
    /* 28CE  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L28D2:
    /* 28D2  shr	ax,1 */
    AX = shr16(AX, 1);
L28D4:
    /* 28D4  je	tdy_walk_next_j */
    if (ZF) goto L289E;
L28D6:
    /* 28D6  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L28DA:
    /* 28DA  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L28DC:
    /* 28DC  je	tdy_walk_next_j */
    if (ZF) goto L289E;
L28DE:
    /* 28DE  mov	dx,_clip_h_or_y2 */
    DX = rw(pDS, 0x6817);
L28E2:
    /* 28E2  mov	ax,_spr_row */
    AX = rw(pDS, 0x6823);
L28E5:
    /* 28E5  cmp	dx,ax */
    sub16(DX, AX, 0);
L28E7:
    /* 28E7  jle	tdy_walk_next_j */
    if (ZF || SF != OF) goto L289E;
L28E9:
    /* 28E9  mov	dx,_clip_w_or_x2 */
    DX = rw(pDS, 0x6815);
L28ED:
    /* 28ED  mov	ax,_spr_col */
    AX = rw(pDS, 0x6821);
L28F0:
    /* 28F0  cmp	dx,ax */
    sub16(DX, AX, 0);
L28F2:
    /* 28F2  jle	tdy_walk_next_j */
    if (ZF || SF != OF) goto L289E;
L28F4:
    /* 28F4  mov	dx,ax */
    DX = AX;
L28F6:
    /* 28F6  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L28FA:
    /* 28FA  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L28FC:
    /* 28FC  add	dx,ax */
    DX = add16(DX, AX, 0);
L28FE:
    /* 28FE  js	tdy_walk_next_j */
    if (SF) goto L289E;
L2900:
    /* 2900  mov	ax,_clip_left */
    AX = rw(pDS, 0x680D);
L2903:
    /* 2903  cmp	dx,ax */
    sub16(DX, AX, 0);
L2905:
    /* 2905  jle	tdy_walk_next_j */
    if (ZF || SF != OF) goto L289E;
L2907:
    /* 2907  mov	ax,_spr_row */
    AX = rw(pDS, 0x6823);
L290A:
    /* 290A  mov	dx,ax */
    DX = AX;
L290C:
    /* 290C  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L2910:
    /* 2910  add	dx,ax */
    DX = add16(DX, AX, 0);
L2912:
    /* 2912  js	short tdy_walk_next */
    if (SF) goto L2925;
L2914:
    /* 2914  mov	ax,_clip_top */
    AX = rw(pDS, 0x6811);
L2917:
    /* 2917  cmp	dx,ax */
    sub16(DX, AX, 0);
L2919:
    /* 2919  jle	short tdy_walk_next */
    if (ZF || SF != OF) goto L2925;
L291B:
    /* 291B  push	bx */
    push16(BX);
L291C:
    /* 291C  push	di */
    push16(DI);
L291D:
    /* 291D  call	tdy_spr_draw */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x2A59), 0x2920)) != 0) return c;
L2920:
    /* 2920  pop	di */
    DI = pop16();
L2921:
    /* 2921  pop	bx */
    BX = pop16();
L2922:
    /* 2922  jmp	tdy_walk_next_j */
    goto L289E;
L2925: /* tdy_walk_next */
    /* 2925  pop	bx */
    BX = pop16();
L2926:
    /* 2926  pop	es */
    SET_ES(pop16());
L2927:
    /* 2927  add	bx,4 */
    BX = (uint16_t)(BX + 0x4);
L292A:
    /* 292A  jmp	tdy_walk_obj */
    goto L288E;
L292D: /* tdy_walk_done */
    /* 292D  pop	es */
    SET_ES(pop16());
L292E:
    /* 292E  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L292F:
    /* 292F  test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW */
    logic8((uint8_t)(rb(pES, DI + 0xA) & 0x80));
L2934:
    /* 2934  jne	short tdy_dead_cull_test */
    if (!ZF) goto L2939;
L2936: /* tdy_dead_cull_out_j */
    /* 2936  jmp	tdy_clip_reject */
    goto L29C3;
L2939: /* tdy_dead_cull_test */
    /* 2939  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L293D:
    /* 293D  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L293F:
    /* 293F  add	ax,_spr_col */
    AX = add16(AX, rw(pDS, 0x6821), 0);
L2943:
    /* 2943  js	tdy_dead_cull_out_j */
    if (SF) goto L2936;
L2945:
    /* 2945  cmp	ax,_clip_left */
    sub16(AX, rw(pDS, 0x680D), 0);
L2949:
    /* 2949  jle	tdy_dead_cull_out_j */
    if (ZF || SF != OF) goto L2936;
L294B:
    /* 294B  mov	ax,es:[di+SPR_HEIGHT] */
    AX = rw(pES, DI + 0x12);
L294F:
    /* 294F  cmp	ax,SPR_ROWS_LIMIT */
    sub16(AX, 0x64, 0);
L2952:
    /* 2952  jge	tdy_dead_cull_out_j */
    if (SF == OF) goto L2936;
L2954:
    /* 2954  add	ax,_spr_row */
    AX = add16(AX, rw(pDS, 0x6823), 0);
L2958:
    /* 2958  js	tdy_clip_reject */
    if (SF) goto L29C3;
L295A:
    /* 295A  nop */
    ;
L295B:
    /* 295B  nop */
    ;
L295C:
    /* 295C  nop */
    ;
L295D:
    /* 295D  cmp	ax,_clip_top */
    sub16(AX, rw(pDS, 0x6811), 0);
L2961:
    /* 2961  jle	short tdy_clip_reject */
    if (ZF || SF != OF) goto L29C3;
L2963:
    /* 2963  mov	ax,_clip_w_or_x2 */
    AX = rw(pDS, 0x6815);
L2966:
    /* 2966  cmp	ax,_spr_col */
    sub16(AX, rw(pDS, 0x6821), 0);
L296A:
    /* 296A  jle	short tdy_clip_reject */
    if (ZF || SF != OF) goto L29C3;
L296C:
    /* 296C  mov	ax,_clip_h_or_y2 */
    AX = rw(pDS, 0x6817);
L296F:
    /* 296F  cmp	ax,_spr_row */
    sub16(AX, rw(pDS, 0x6823), 0);
L2973:
    /* 2973  jle	short tdy_clip_reject */
    if (ZF || SF != OF) goto L29C3;
L2975: /* tdy_spr_clip */
    /* 2975  mov	byte ptr _blit_clip_flags,0 */
    wb(pDS, 0x683C, 0x0);
L297A:
    /* 297A  mov	word ptr _spr_dst_col,0 */
    ww(pDS, 0x6819, 0x0);
L2980:
    /* 2980  mov	ax,_clip_left */
    AX = rw(pDS, 0x680D);
L2983:
    /* 2983  sub	ax,_spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L2987:
    /* 2987  jns	short tdy_clip_skipc_set */
    if (!SF) goto L2990;
L2989:
    /* 2989  neg	ax */
    AX = (uint16_t)-AX;
L298B:
    /* 298B  mov	_spr_dst_col,ax */
    ww(pDS, 0x6819, AX);
L298E:
    /* 298E  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L2990: /* tdy_clip_skipc_set */
    /* 2990  mov	_spr_skip_cols,ax */
    ww(pDS, 0x681F, AX);
L2993:
    /* 2993  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L2995:
    /* 2995  je	short tdy_clip_right */
    if (ZF) goto L299C;
L2997:
    /* 2997  or	byte ptr _blit_clip_flags,2 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x2));
L299C: /* tdy_clip_right */
    /* 299C  mov	ax,_clip_w_or_x2 */
    AX = rw(pDS, 0x6815);
L299F:
    /* 299F  sub	ax,_spr_col */
    AX = sub16(AX, rw(pDS, 0x6821), 0);
L29A3:
    /* 29A3  js	short tdy_clip_right_cut */
    if (SF) goto L29C6;
L29A5:
    /* 29A5  mov	bx,es:[di+SPR_WIDTH] */
    BX = rw(pES, DI + 0x10);
L29A9:
    /* 29A9  shr	bx,1 */
    BX = (uint16_t)(BX >> 1);
L29AB:
    /* 29AB  inc	bx */
    BX = (uint16_t)(BX + 1);
L29AC:
    /* 29AC  sub	ax,bx */
    AX = sub16(AX, BX, 0);
L29AE:
    /* 29AE  js	short tdy_clip_right_cut */
    if (SF) goto L29C6;
L29B0:
    /* 29B0  mov	ax,es:[di+SPR_WIDTH] */
    AX = rw(pES, DI + 0x10);
L29B4:
    /* 29B4  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L29B6:
    /* 29B6  sub	ax,_spr_skip_cols */
    AX = sub16(AX, rw(pDS, 0x681F), 0);
L29BA:
    /* 29BA  jns	short tdy_clip_width_pos */
    if (!SF) goto L29BE;
L29BC:
    /* 29BC  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L29BE: /* tdy_clip_width_pos */
    /* 29BE  mov	_blit_width,ax */
    ww(pDS, 0x6835, AX);
L29C1:
    /* 29C1  jmp	short tdy_clip_width_set */
    goto L29D8;
L29C3: /* tdy_clip_reject */
    /* 29C3  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L29C5:
    /* 29C5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L29C6: /* tdy_clip_right_cut */
    /* 29C6  mov	ax,_spr_skip_cols */
    AX = rw(pDS, 0x681F);
L29C9:
    /* 29C9  neg	ax */
    AX = (uint16_t)-AX;
L29CB:
    /* 29CB  add	ax,_clip_w_or_x2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6815));
L29CF:
    /* 29CF  sub	ax,_spr_col */
    AX = (uint16_t)(AX - rw(pDS, 0x6821));
L29D3:
    /* 29D3  or	byte ptr _blit_clip_flags,1 */
    wb(pDS, 0x683C, (uint8_t)(rb(pDS, 0x683C) | 0x1));
L29D8: /* tdy_clip_width_set */
    /* 29D8  mov	_blit_width,ax */
    ww(pDS, 0x6835, AX);
L29DB:
    /* 29DB  mov	word ptr _spr_dst_row,0 */
    ww(pDS, 0x681B, 0x0);
L29E1:
    /* 29E1  mov	ax,_clip_top */
    AX = rw(pDS, 0x6811);
L29E4:
    /* 29E4  sub	ax,_spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L29E8:
    /* 29E8  jns	short tdy_clip_skipr_set */
    if (!SF) goto L29F1;
L29EA:
    /* 29EA  neg	ax */
    AX = (uint16_t)-AX;
L29EC:
    /* 29EC  mov	_spr_dst_row,ax */
    ww(pDS, 0x681B, AX);
L29EF:
    /* 29EF  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L29F1: /* tdy_clip_skipr_set */
    /* 29F1  mov	_spr_skip_rows,ax */
    ww(pDS, 0x681D, AX);
L29F4:
    /* 29F4  mov	ax,_clip_h_or_y2 */
    AX = rw(pDS, 0x6817);
L29F7:
    /* 29F7  sub	ax,_spr_row */
    AX = sub16(AX, rw(pDS, 0x6823), 0);
L29FB:
    /* 29FB  js	short tdy_clip_bottom_cut */
    if (SF) goto L2A0E;
L29FD:
    /* 29FD  sub	ax,es:[di+SPR_HEIGHT] */
    AX = sub16(AX, rw(pES, DI + 0x12), 0);
L2A01:
    /* 2A01  js	short tdy_clip_bottom_cut */
    if (SF) goto L2A0E;
L2A03:
    /* 2A03  mov	ax,_spr_skip_rows */
    AX = rw(pDS, 0x681D);
L2A06:
    /* 2A06  neg	ax */
    AX = (uint16_t)-AX;
L2A08:
    /* 2A08  add	ax,es:[di+SPR_HEIGHT] */
    AX = (uint16_t)(AX + rw(pES, DI + 0x12));
L2A0C:
    /* 2A0C  jmp	short tdy_clip_rows_set */
    goto L2A1B;
L2A0E: /* tdy_clip_bottom_cut */
    /* 2A0E  mov	ax,_spr_skip_rows */
    AX = rw(pDS, 0x681D);
L2A11:
    /* 2A11  neg	ax */
    AX = (uint16_t)-AX;
L2A13:
    /* 2A13  add	ax,_clip_h_or_y2 */
    AX = (uint16_t)(AX + rw(pDS, 0x6817));
L2A17:
    /* 2A17  sub	ax,_spr_row */
    AX = (uint16_t)(AX - rw(pDS, 0x6823));
L2A1B: /* tdy_clip_rows_set */
    /* 2A1B  mov	_blit_rows,ax */
    ww(pDS, 0x6837, AX);
L2A1E:
    /* 2A1E  mov	ax,_spr_dst_row */
    AX = rw(pDS, 0x681B);
L2A21:
    /* 2A21  add	ax,_clip_top */
    AX = (uint16_t)(AX + rw(pDS, 0x6811));
L2A25:
    /* 2A25  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L2A27:
    /* 2A27  je	short tdy_clip_dst_off */
    if (ZF) goto L2A2D;
L2A29:
    /* 2A29  mov	bl,TDY_ROW_BYTES */
    BL = 0xA0;
L2A2B:
    /* 2A2B  mul	bl */
    mul8(BL);
L2A2D: /* tdy_clip_dst_off */
    /* 2A2D  add	ax,offset _draw_base_off */
    AX = (uint16_t)(AX + 0x56E2);
L2A30:
    /* 2A30  add	ax,_spr_dst_col */
    AX = (uint16_t)(AX + rw(pDS, 0x6819));
L2A34:
    /* 2A34  add	ax,_clip_left */
    AX = (uint16_t)(AX + rw(pDS, 0x680D));
L2A38:
    /* 2A38  mov	_spr_dst_off,ax */
    ww(pDS, 0x56E8, AX);
L2A3B:
    /* 2A3B  mov	ax,_blit_width */
    AX = rw(pDS, 0x6835);
L2A3E:
    /* 2A3E  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L2A40:
    /* 2A40  je	short tdy_clip_reject_j */
    if (ZF) goto L2A56;
L2A42:
    /* 2A42  js	short tdy_clip_reject_j */
    if (SF) goto L2A56;
L2A44:
    /* 2A44  mov	ax,_blit_rows */
    AX = rw(pDS, 0x6837);
L2A47:
    /* 2A47  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L2A49:
    /* 2A49  je	short tdy_clip_reject_j */
    if (ZF) goto L2A56;
L2A4B:
    /* 2A4B  js	short tdy_clip_reject_j */
    if (SF) goto L2A56;
L2A4D:
    /* 2A4D  cmp	ax,SPR_ROWS_LIMIT */
    sub16(AX, 0x64, 0);
L2A50:
    /* 2A50  jge	short tdy_clip_reject_j */
    if (SF == OF) goto L2A56;
L2A52:
    /* 2A52  or	ax,1 */
    AX = logic16((uint16_t)(AX | 0x1));
L2A55:
    /* 2A55  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2A56: /* tdy_clip_reject_j */
    /* 2A56  jmp	tdy_clip_reject */
    goto L29C3;
L2A59: /* tdy_spr_draw */
    /* 2A59  call	tdy_spr_clip */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x2975), 0x2A5C)) != 0) return c;
L2A5C:
    /* 2A5C  mov	ax,_spr_skip_rows */
    AX = rw(pDS, 0x681D);
L2A5F:
    /* 2A5F  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L2A61:
    /* 2A61  je	short tdy_draw_src_off */
    if (ZF) goto L2A6B;
L2A63:
    /* 2A63  mov	bl,byte ptr es:[di+SPR_WIDTH] */
    BL = rb(pES, DI + 0x10);
L2A67:
    /* 2A67  shr	bl,1 */
    BL = (uint8_t)(BL >> 1);
L2A69:
    /* 2A69  mul	bl */
    mul8(BL);
L2A6B: /* tdy_draw_src_off */
    /* 2A6B  add	ax,_spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L2A6F:
    /* 2A6F  mov	_spr_src_off,ax */
    ww(pDS, 0x56E6, AX);
L2A72:
    /* 2A72  mov	ax,_blit_width */
    AX = rw(pDS, 0x6835);
L2A75:
    /* 2A75  mov	dx,es:[di+SPR_WIDTH] */
    DX = rw(pES, DI + 0x10);
L2A79:
    /* 2A79  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L2A7B:
    /* 2A7B  mov	cl,TDY_ROW_BYTES */
    CL = 0xA0;
L2A7D:
    /* 2A7D  sub	cl,al */
    CL = (uint8_t)(CL - AL);
L2A7F:
    /* 2A7F  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L2A81:
    /* 2A81  mov	dh,ch */
    DH = CH;
L2A83:
    /* 2A83  mov	byte ptr _blit_mode,0 */
    wb(pDS, 0x683A, 0x0);
L2A88:
    /* 2A88  jmp	short tdy_draw_desc */
    goto L2AB6;
L2A8A:
    /* 2A8A  mov	ax,_spr_skip_rows */
    AX = rw(pDS, 0x681D);
L2A8D:
    /* 2A8D  test	ax,ax */
    logic16((uint16_t)(AX & AX));
L2A8F:
    /* 2A8F  je	short tdy_dead_m1_src_off */
    if (ZF) goto L2A97;
L2A91:
    /* 2A91  mov	bl,byte ptr es:[di+SPR_WIDTH] */
    BL = rb(pES, DI + 0x10);
L2A95:
    /* 2A95  mul	bl */
    mul8(BL);
L2A97: /* tdy_dead_m1_src_off */
    /* 2A97  add	ax,_spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L2A9B:
    /* 2A9B  add	ax,_spr_skip_cols */
    AX = (uint16_t)(AX + rw(pDS, 0x681F));
L2A9F:
    /* 2A9F  mov	_spr_src_off,ax */
    ww(pDS, 0x56E6, AX);
L2AA2:
    /* 2AA2  mov	ax,_blit_width */
    AX = rw(pDS, 0x6835);
L2AA5:
    /* 2AA5  mov	dx,es:[di+SPR_WIDTH] */
    DX = rw(pES, DI + 0x10);
L2AA9:
    /* 2AA9  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L2AAB:
    /* 2AAB  mov	cl,TDY_ROW_BYTES */
    CL = 0xA0;
L2AAD:
    /* 2AAD  sub	cl,al */
    CL = (uint8_t)(CL - AL);
L2AAF:
    /* 2AAF  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L2AB1:
    /* 2AB1  mov	byte ptr _blit_mode,1 */
    wb(pDS, 0x683A, 0x1);
L2AB6: /* tdy_draw_desc */
    /* 2AB6  push	es */
    push16(asm_es);
L2AB7:
    /* 2AB7  push	di */
    push16(DI);
L2AB8:
    /* 2AB8  mov	al,cs:blt_x_shift */
    AL = rb(CODE_SPRITES, 0x3216);
L2ABC:
    /* 2ABC  mov	byte ptr _blit_shift,al */
    wb(pDS, 0x683B, AL);
L2ABF:
    /* 2ABF  les	bp,[di+SPR_IMAGE] */
    { uint16_t o_ = rw(pDS, (uint16_t)(DI + 0xC)), s_ = rw(pDS, (uint16_t)(DI + 0xC + 2));
    BP = o_;
    SET_ES(s_); }
L2AC2:
    /* 2AC2  add	bp,_spr_src_off */
    BP = (uint16_t)(BP + rw(pDS, 0x56E6));
L2AC6:
    /* 2AC6  mov	_blit_desc,bp */
    ww(pDS, 0x6825, BP);
L2ACA:
    /* 2ACA  mov	ax,es */
    AX = asm_es;
L2ACC:
    /* 2ACC  mov	_blit_src_seg,ax */
    ww(pDS, 0x6827, AX);
L2ACF:
    /* 2ACF  mov	si,_spr_dst_off */
    SI = rw(pDS, 0x56E8);
L2AD3:
    /* 2AD3  mov	_blit_dst_off,si */
    ww(pDS, 0x682D, SI);
L2AD7:
    /* 2AD7  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2ADA:
    /* 2ADA  mov	_blit_dst_seg,ax */
    ww(pDS, 0x682F, AX);
L2ADD:
    /* 2ADD  mov	word ptr _blit_dst_stride,TDY_ROW_BYTES */
    ww(pDS, 0x6833, 0xA0);
L2AE3:
    /* 2AE3  mov	_blit_src_stride,dx */
    ww(pDS, 0x6831, DX);
L2AE7:
    /* 2AE7  mov	si,offset _blit_desc */
    SI = 0x6825;
L2AEA:
    /* 2AEA  call	near ptr _tdy_blit */
    if ((c = asm_call(ASM_JMP(0x0CEC, 0x2AF0), 0x2AED)) != 0) return c;
L2AED:
    /* 2AED  pop	di */
    DI = pop16();
L2AEE:
    /* 2AEE  pop	es */
    SET_ES(pop16());
L2AEF:
    /* 2AEF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* _tdy_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): draws a byte-plane image row by row;
       selects a row routine from tblt_step_mode by mode [si+15h], patches the mov ax at tblt_handler_patch
       with the per-row handler, and loops blt_rows_left rows. */
L2AF0: /* _tdy_blit */
    /* 2AF0  push	ds */
    push16(asm_ds);
L2AF1:
    /* 2AF1  mov	al,[si+BLITD_CLIP_FLAGS] */
    AL = rb(pDS, SI + 0x17);
L2AF4:
    /* 2AF4  mov	cs:blt_clip_bits,al */
    wb(CODE_SPRITES, 0x3215, AL);
L2AF8:
    /* 2AF8  mov	al,[si+BLITD_SHIFT] */
    AL = rb(pDS, SI + 0x16);
L2AFB:
    /* 2AFB  mov	cs:blt_x_shift,al */
    wb(CODE_SPRITES, 0x3216, AL);
L2AFF:
    /* 2AFF  mov	ax,[si+BLITD_ROWS] */
    AX = rw(pDS, SI + 0x12);
L2B02:
    /* 2B02  dec	ax */
    AX = dec16(AX);
L2B03:
    /* 2B03  mov	cs:blt_rows_left,ax */
    ww(CODE_SPRITES, 0x3213, AX);
L2B07:
    /* 2B07  jns $+5 */
    if (!SF) goto L2B0C;
L2B09:
    /* 2B09  jmp	tblt_done */
    goto L2BDF;
L2B0C: /* tblt_setup */
    /* 2B0C  mov	bx,[si+BLITD_WIDTH] */
    BX = rw(pDS, SI + 0x10);
L2B0F:
    /* 2B0F  mov	ax,[si+BLITD_DST_STRIDE] */
    AX = rw(pDS, SI + 0xE);
L2B12:
    /* 2B12  sub	ax,bx */
    AX = (uint16_t)(AX - BX);
L2B14:
    /* 2B14  mov	cs:blt_dst_row_step,ax */
    ww(CODE_SPRITES, 0x320F, AX);
L2B18:
    /* 2B18  mov	cx,[si+BLITD_SRC_STRIDE] */
    CX = rw(pDS, SI + 0xC);
L2B1B:
    /* 2B1B  sub	cx,bx */
    CX = (uint16_t)(CX - BX);
L2B1D:
    /* 2B1D  mov	al,[si+BLITD_MODE] */
    AL = rb(pDS, SI + 0x15);
L2B20:
    /* 2B20  mov	dh,bl */
    DH = BL;
L2B22:
    /* 2B22  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L2B24:
    /* 2B24  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L2B26:
    /* 2B26  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L2B28:
    /* 2B28  mov	di,ax */
    DI = AX;
L2B2A:
    /* 2B2A  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L2B2C:
    /* 2B2C  add	ax,di */
    AX = (uint16_t)(AX + DI);
L2B2E:
    /* 2B2E  mov	bp,offset tblt_step_mode */
    BP = 0x3335;
L2B31:
    /* 2B31  add	bp,ax */
    BP = (uint16_t)(BP + AX);
L2B33:
    /* 2B33  mov	di,cs:[bp] */
    DI = rw(CODE_SPRITES, BP);
L2B37:
    /* 2B37  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2B3A:
    /* 2B3A  mov	word ptr cs:tblt_handler_patch+1,ax */
    ww(CODE_SPRITES, 0x2BE4, AX);
L2B3E:
    /* 2B3E  mov	ax,cs:[bp+2] */
    AX = rw(CODE_SPRITES, BP + 0x2);
L2B42:
    /* 2B42  les	bp,[si+BLITD_SRC] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    BP = o_;
    SET_ES(s_); }
L2B44:
    /* 2B44  lds	si,[si+BLITD_DST] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI + 0x8)), s_ = rw(pDS, (uint16_t)(SI + 0x8 + 2));
    SI = o_;
    SET_DS(s_); }
L2B47:
    /* 2B47  mov	bl,cs:blt_x_shift */
    BL = rb(CODE_SPRITES, 0x3216);
L2B4C:
    /* 2B4C  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L2B4E:
    /* 2B4E  sar	bx,1 */
    BX = (uint16_t)((int16_t)BX >> 1);
L2B50:
    /* 2B50  sar	bx,1 */
    BX = sar16(BX, 1);
L2B52:
    /* 2B52  mov	dl,byte ptr cs:tblt_edge_mask[bx] */
    DL = rb(CODE_SPRITES, BX + 0x33FB);
L2B57:
    /* 2B57  mov	cs:blt_src_row_step,cx */
    ww(CODE_SPRITES, 0x3211, CX);
L2B5C:
    /* 2B5C  jmp	ax */
    return ASM_JMP(0x0CEC, AX);
L2B5E: /* tblt_row */
    /* 2B5E  push	dx */
    push16(DX);
L2B5F:
    /* 2B5F  and	cl,cl */
    CL = logic8((uint8_t)(CL & CL));
L2B61:
    /* 2B61  jne	short tblt_byte_shift */
    if (!ZF) goto L2B7B;
L2B63: /* tblt_byte_plain */
    /* 2B63  mov	bl,es:[bp] */
    BL = rb(pES, BP);
L2B67:
    /* 2B67  inc	bp */
    BP = (uint16_t)(BP + 1);
L2B68:
    /* 2B68  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L2B6A:
    /* 2B6A  mov	al,cs:[bx+di] */
    AL = rb(CODE_SPRITES, BX + DI);
L2B6D:
    /* 2B6D  and	al,[si] */
    AL = (uint8_t)(AL & rb(pDS, SI));
L2B6F:
    /* 2B6F  or	al,bl */
    AL = logic8((uint8_t)(AL | BL));
L2B71:
    /* 2B71  mov	[si],al */
    wb(pDS, SI, AL);
L2B73:
    /* 2B73  inc	si */
    SI = inc16(SI);
L2B74:
    /* 2B74  dec	dh */
    DH = dec8(DH);
L2B76:
    /* 2B76  jne	tblt_byte_plain */
    if (!ZF) goto L2B63;
L2B78:
    /* 2B78  pop	dx */
    DX = pop16();
L2B79:
    /* 2B79  jmp	short tblt_row_next */
    goto L2BAE;
L2B7B: /* tblt_byte_shift */
    /* 2B7B  mov	al,es:[bp] */
    AL = rb(pES, BP);
L2B7F:
    /* 2B7F  inc	bp */
    BP = inc16(BP);
L2B80:
    /* 2B80  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L2B85:
    /* 2B85  ror	al,cl */
    AL = ror8(AL, CL);
L2B87:
    /* 2B87  mov	ah,al */
    AH = AL;
L2B89:
    /* 2B89  and	al,dl */
    AL = (uint8_t)(AL & DL);
L2B8B:
    /* 2B8B  or	bl,al */
    BL = (uint8_t)(BL | AL);
L2B8D:
    /* 2B8D  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L2B8F:
    /* 2B8F  mov	al,[si] */
    AL = rb(pDS, SI);
L2B91:
    /* 2B91  and	al,cs:[bx+di] */
    AL = (uint8_t)(AL & rb(CODE_SPRITES, BX + DI));
L2B94:
    /* 2B94  or	al,bl */
    AL = (uint8_t)(AL | BL);
L2B96:
    /* 2B96  mov	[si],al */
    wb(pDS, SI, AL);
L2B98:
    /* 2B98  inc	si */
    SI = (uint16_t)(SI + 1);
L2B99:
    /* 2B99  mov	bl,ah */
    BL = AH;
L2B9B:
    /* 2B9B  not	dl */
    DL = (uint8_t)~DL;
L2B9D:
    /* 2B9D  and	bl,dl */
    BL = logic8((uint8_t)(BL & DL));
L2B9F:
    /* 2B9F  not	dl */
    DL = (uint8_t)~DL;
L2BA1:
    /* 2BA1  dec	dh */
    DH = dec8(DH);
L2BA3:
    /* 2BA3  jne	tblt_byte_shift */
    if (!ZF) goto L2B7B;
L2BA5:
    /* 2BA5  pop	dx */
    DX = pop16();
L2BA6:
    /* 2BA6  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L2BAA:
    /* 2BAA  and	al,1 */
    AL = logic8((uint8_t)(AL & 0x1));
L2BAC:
    /* 2BAC  jne	short tblt_row_next */
    if (!ZF) goto L2BAE;
L2BAE: /* tblt_row_next */
    /* 2BAE  dec	word ptr cs:blt_rows_left */
    ww(CODE_SPRITES, 0x3213, dec16(rw(CODE_SPRITES, 0x3213)));
L2BB3:
    /* 2BB3  js	short tblt_done */
    if (SF) goto L2BDF;
L2BB5:
    /* 2BB5  add	bp,cs:blt_src_row_step */
    BP = (uint16_t)(BP + rw(CODE_SPRITES, 0x3211));
L2BBA:
    /* 2BBA  add	si,cs:blt_dst_row_step */
    SI = (uint16_t)(SI + rw(CODE_SPRITES, 0x320F));
L2BBF: /* tblt_row_start */
    /* 2BBF  mov	cl,cs:blt_x_shift */
    CL = rb(CODE_SPRITES, 0x3216);
L2BC4:
    /* 2BC4  mov	di,offset tdy_nibble_masks */
    DI = 0x2BE8;
L2BC7:
    /* 2BC7  xor	bl,bl */
    BL = (uint8_t)(BL ^ BL);
L2BC9:
    /* 2BC9  mov	al,cs:blt_clip_bits */
    AL = rb(CODE_SPRITES, 0x3215);
L2BCD:
    /* 2BCD  and	al,2 */
    AL = logic8((uint8_t)(AL & 0x2));
L2BCF:
    /* 2BCF  je	short tblt_row_go */
    if (ZF) goto L2BDD;
L2BD1:
    /* 2BD1  mov	bl,es:[bp-1] */
    BL = rb(pES, BP + 0xFFFF);
L2BD5:
    /* 2BD5  ror	bl,cl */
    BL = ror8(BL, CL);
L2BD7:
    /* 2BD7  not	dl */
    DL = (uint8_t)~DL;
L2BD9:
    /* 2BD9  and	bl,dl */
    BL = logic8((uint8_t)(BL & DL));
L2BDB:
    /* 2BDB  not	dl */
    DL = (uint8_t)~DL;
L2BDD: /* tblt_row_go */
    /* 2BDD  jmp	short tblt_handler_patch */
    goto L2BE3;
L2BDF: /* tblt_done */
    /* 2BDF  pop	ds */
    SET_DS(pop16());
L2BE0:
    /* 2BE0  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2BE1:
    /* 2BE1  jmp	tblt_done */
    goto L2BDF;
L2BE3: /* tblt_handler_patch */
    /* 2BE3  mov	ax,0 */
    AX = rw(CODE_SPRITES, 0x2BE4);
L2BE6:
    /* 2BE6  jmp	ax */
    return ASM_JMP(0x0CEC, AX);

    /* the handlers of video mode 5 in the five tables below: each a bare retn */
L2CE8: /* bank_fixup_m5_ret */
    /* 2CE8  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2CE9: /* blit_desc_m5_ret */
    /* 2CE9  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2CEA: /* rect_show_m5_ret */
    /* 2CEA  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2CEB: /* list_draw_m5_ret */
    /* 2CEB  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L2CEC: /* clip_set_m5_ret */
    /* 2CEC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* The far entries that dispatch by _video_mode: each table holds the handlers of modes 0 (CGA),
       1 (EGA), 2 (VGA), 3 (Tandy), 4 (spr_mode_abort: abort) and 5 (a bare retn); handlers are called near.
       _sprite_bank_fixup_far: es:di = the far pointer at the caller's [bp+4], then the mode's bank fixup. */
L2CED: /* _sprite_bank_fixup_far */
    /* 2CED  push	di */
    push16(DI);
L2CEE:
    /* 2CEE  push	si */
    push16(SI);
L2CEF:
    /* 2CEF  push	bp */
    push16(BP);
L2CF0:
    /* 2CF0  push	ds */
    push16(asm_ds);
L2CF1:
    /* 2CF1  push	es */
    push16(asm_es);
L2CF2:
    /* 2CF2  mov	bx,offset bank_fixup_jt */
    BX = 0x2D09;
L2CF5:
    /* 2CF5  mov	di,word ptr _video_mode */
    DI = rw(pDS, 0x541D);
L2CF9:
    /* 2CF9  add	di,di */
    DI = (uint16_t)(DI + DI);
L2CFB:
    /* 2CFB  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2CFE:
    /* 2CFE  les	di,[bp+a_ptr] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    DI = o_;
    SET_ES(s_); }
L2D01:
    /* 2D01  call	ax */
    if ((c = asm_call(ASM_JMP(0x0CEC, AX), 0x2D03)) != 0) return c;
L2D03:
    /* 2D03  pop	es */
    SET_ES(pop16());
L2D04:
    /* 2D04  pop	ds */
    SET_DS(pop16());
L2D05:
    /* 2D05  pop	bp */
    BP = pop16();
L2D06:
    /* 2D06  pop	si */
    SI = pop16();
L2D07:
    /* 2D07  pop	di */
    DI = pop16();
L2D08:
    /* 2D08  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _blit_desc_draw_far (dx:ax = blit descriptor): the mode's blitter with ds:si = the descriptor. */
L2D15: /* _blit_desc_draw_far */
    /* 2D15  push	di */
    push16(DI);
L2D16:
    /* 2D16  push	si */
    push16(SI);
L2D17:
    /* 2D17  push	bp */
    push16(BP);
L2D18:
    /* 2D18  push	ds */
    push16(asm_ds);
L2D19:
    /* 2D19  push	es */
    push16(asm_es);
L2D1A:
    /* 2D1A  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2D1D:
    /* 2D1D  mov	ds,bx */
    SET_DS(BX);
L2D1F:
    /* 2D1F  mov	ds,dx */
    SET_DS(DX);
L2D21:
    /* 2D21  mov	si,ax */
    SI = AX;
L2D23:
    /* 2D23  mov	bx,offset blit_desc_jt */
    BX = 0x2D37;
L2D26:
    /* 2D26  mov	di,word ptr _video_mode */
    DI = rw(pDS, 0x541D);
L2D2A:
    /* 2D2A  add	di,di */
    DI = (uint16_t)(DI + DI);
L2D2C:
    /* 2D2C  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2D2F:
    /* 2D2F  call	ax */
    if ((c = asm_call(ASM_JMP(0x0CEC, AX), 0x2D31)) != 0) return c;
L2D31:
    /* 2D31  pop	es */
    SET_ES(pop16());
L2D32:
    /* 2D32  pop	ds */
    SET_DS(pop16());
L2D33:
    /* 2D33  pop	bp */
    BP = pop16();
L2D34:
    /* 2D34  pop	si */
    SI = pop16();
L2D35:
    /* 2D35  pop	di */
    DI = pop16();
L2D36:
    /* 2D36  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _rect_show_far (arguments at the caller's [bp+4..0Ah]): the mode's rectangle copy to the screen. */
L2D43: /* _rect_show_far */
    /* 2D43  push	di */
    push16(DI);
L2D44:
    /* 2D44  push	si */
    push16(SI);
L2D45:
    /* 2D45  push	bp */
    push16(BP);
L2D46:
    /* 2D46  push	ds */
    push16(asm_ds);
L2D47:
    /* 2D47  push	es */
    push16(asm_es);
L2D48:
    /* 2D48  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2D4B:
    /* 2D4B  mov	ds,ax */
    SET_DS(AX);
L2D4D:
    /* 2D4D  mov	bx,offset rect_show_jt */
    BX = 0x2D61;
L2D50:
    /* 2D50  mov	di,word ptr _video_mode */
    DI = rw(pDS, 0x541D);
L2D54:
    /* 2D54  add	di,di */
    DI = (uint16_t)(DI + DI);
L2D56:
    /* 2D56  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2D59:
    /* 2D59  call	ax */
    if ((c = asm_call(ASM_JMP(0x0CEC, AX), 0x2D5B)) != 0) return c;
L2D5B:
    /* 2D5B  pop	es */
    SET_ES(pop16());
L2D5C:
    /* 2D5C  pop	ds */
    SET_DS(pop16());
L2D5D:
    /* 2D5D  pop	bp */
    BP = pop16();
L2D5E:
    /* 2D5E  pop	si */
    SI = pop16();
L2D5F:
    /* 2D5F  pop	di */
    DI = pop16();
L2D60:
    /* 2D60  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _sprite_list_draw_far (list pointer at the caller's [bp+4]): loads _draw_base_off/_seg from the
       current draw page, then the mode's list walker. */
L2D6D: /* _sprite_list_draw_far */
    /* 2D6D  push	di */
    push16(DI);
L2D6E:
    /* 2D6E  push	si */
    push16(SI);
L2D6F:
    /* 2D6F  push	bp */
    push16(BP);
L2D70:
    /* 2D70  push	ds */
    push16(asm_ds);
L2D71:
    /* 2D71  push	es */
    push16(asm_es);
L2D72:
    /* 2D72  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2D75:
    /* 2D75  mov	ds,ax */
    SET_DS(AX);
L2D77:
    /* 2D77  push	ds */
    push16(asm_ds);
L2D78:
    /* 2D78  lds	si,dword ptr _draw_page_ptr */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x56DE)), s_ = rw(pDS, (uint16_t)(0x56DE + 2));
    SI = o_;
    SET_DS(s_); }
L2D7C:
    /* 2D7C  lds	si,[si] */
    { uint16_t o_ = rw(pDS, (uint16_t)(SI)), s_ = rw(pDS, (uint16_t)(SI + 2));
    SI = o_;
    SET_DS(s_); }
L2D7E:
    /* 2D7E  mov	ax,ds */
    AX = asm_ds;
L2D80:
    /* 2D80  pop	ds */
    SET_DS(pop16());
L2D81:
    /* 2D81  mov	word ptr _draw_base_off,si */
    ww(pDS, 0x56E2, SI);
L2D85:
    /* 2D85  mov	word ptr _draw_base_seg,ax */
    ww(pDS, 0x56E4, AX);
L2D88:
    /* 2D88  mov	bx,offset list_draw_jt */
    BX = 0x2D9C;
L2D8B:
    /* 2D8B  mov	di,word ptr _video_mode */
    DI = rw(pDS, 0x541D);
L2D8F:
    /* 2D8F  add	di,di */
    DI = (uint16_t)(DI + DI);
L2D91:
    /* 2D91  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2D94:
    /* 2D94  call	ax */
    if ((c = asm_call(ASM_JMP(0x0CEC, AX), 0x2D96)) != 0) return c;
L2D96:
    /* 2D96  pop	es */
    SET_ES(pop16());
L2D97:
    /* 2D97  pop	ds */
    SET_DS(pop16());
L2D98:
    /* 2D98  pop	bp */
    BP = pop16();
L2D99:
    /* 2D99  pop	si */
    SI = pop16();
L2D9A:
    /* 2D9A  pop	di */
    DI = pop16();
L2D9B:
    /* 2D9B  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _clip_rect_set_far (arguments at the caller's [bp+4..0Ah]): the mode's clip setup. */
L2DA8: /* _clip_rect_set_far */
    /* 2DA8  push	di */
    push16(DI);
L2DA9:
    /* 2DA9  push	si */
    push16(SI);
L2DAA:
    /* 2DAA  push	bp */
    push16(BP);
L2DAB:
    /* 2DAB  push	ds */
    push16(asm_ds);
L2DAC:
    /* 2DAC  push	es */
    push16(asm_es);
L2DAD:
    /* 2DAD  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2DB0:
    /* 2DB0  mov	ds,ax */
    SET_DS(AX);
L2DB2:
    /* 2DB2  mov	bx,offset clip_rect_set_jt */
    BX = 0x2DC6;
L2DB5:
    /* 2DB5  mov	di,word ptr _video_mode */
    DI = rw(pDS, 0x541D);
L2DB9:
    /* 2DB9  add	di,di */
    DI = (uint16_t)(DI + DI);
L2DBB:
    /* 2DBB  mov	ax,cs:[bx+di] */
    AX = rw(CODE_SPRITES, BX + DI);
L2DBE:
    /* 2DBE  call	ax */
    if ((c = asm_call(ASM_JMP(0x0CEC, AX), 0x2DC0)) != 0) return c;
L2DC0:
    /* 2DC0  pop	es */
    SET_ES(pop16());
L2DC1:
    /* 2DC1  pop	ds */
    SET_DS(pop16());
L2DC2:
    /* 2DC2  pop	bp */
    BP = pop16();
L2DC3:
    /* 2DC3  pop	si */
    SI = pop16();
L2DC4:
    /* 2DC4  pop	di */
    DI = pop16();
L2DC5:
    /* 2DC5  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _draw_page_set_far (page index at the caller's [bp+4]): points _draw_page_ptr at that entry of _screen_pages. */
L2DD2: /* _draw_page_set_far */
    /* 2DD2  push	ds */
    push16(asm_ds);
L2DD3:
    /* 2DD3  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2DD6:
    /* 2DD6  mov	ds,ax */
    SET_DS(AX);
L2DD8:
    /* 2DD8  mov	ax,[bp+a_page] */
    AX = rw(pSS, BP + 0x4);
L2DDB:
    /* 2DDB  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L2DDD:
    /* 2DDD  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L2DDF:
    /* 2DDF  add	ax,offset _screen_pages */
    AX = add16(AX, 0x5415, 0);
L2DE2:
    /* 2DE2  mov	word ptr _draw_page_ptr,ax */
    ww(pDS, 0x56DE, AX);
L2DE5:
    /* 2DE5  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2DE8:
    /* 2DE8  mov	word ptr _draw_page_ptr_seg,ax */
    ww(pDS, 0x56E0, AX);
L2DEB:
    /* 2DEB  pop	ds */
    SET_DS(pop16());
L2DEC:
    /* 2DEC  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _sprite_list_prep_far (far ptr at [bp+4]): points _spr_work_ptr at the buffer _spr_work_buf and
       resolves and unpacks every sprite of a list (called by _sprite_draw_far).
       Its labels are named, not numbered (they were L2E00..L3068): prep_sprite (the list loop: one
       record), prep_next (the next record), prep_packed (the format byte has bit 40h or 80h), unpack_packed
       (bit 40h: the header is copied to the work buffer), unpack_flip / unpack_flip_row / unpack_flip_group /
       unpack_flip_end (the record's flip: the mirror image, right), unpack_noflip_group (no flip: the loop that
       tests the wrong byte), prep_plain_skip (bit 80h only: nothing; the mirror path after it is dead).
       The inner labels too. unpack_flip_b1..b7 and unpack_noflip_b1..b7: where the group's byte 1..7
       is taken if its control bit is set (byte 0 is taken at the group label itself); unpack_flip_order: all
       eight are read, the CGA byte order if cs:spr_video_mode_save is 0; unpack_flip_store: the four held bytes are stored;
       unpack_flip_row_end; unpack_noflip_last: byte 7 is stored. dead_mirror_plain / dead_mirror_row /
       dead_mirror_group / dead_mirror_store: the unreachable mirror path for plain images. */
L2DED: /* _sprite_list_prep_far */
    /* 2DED  push	di */
    push16(DI);
L2DEE:
    /* 2DEE  push	si */
    push16(SI);
L2DEF:
    /* 2DEF  push	bp */
    push16(BP);
L2DF0:
    /* 2DF0  push	ds */
    push16(asm_ds);
L2DF1:
    /* 2DF1  push	es */
    push16(asm_es);
L2DF2:
    /* 2DF2  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2DF5:
    /* 2DF5  mov	ds,ax */
    SET_DS(AX);
L2DF7:
    /* 2DF7  les	si,[bp+a_list] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    SI = o_;
    SET_ES(s_); }
L2DFA:
    /* 2DFA  mov	word ptr _spr_work_ptr,offset _spr_work_buf */
    ww(pDS, 0x56EE, 0x56F0);

    /* es:si = the list entry; a null pointer ends the list */
L2E00: /* prep_sprite */
    /* 2E00  push	es */
    push16(asm_es);
L2E01:
    /* 2E01  les	bx,es:[si] */
    { uint16_t o_ = rw(pES, (uint16_t)(SI)), s_ = rw(pES, (uint16_t)(SI + 2));
    BX = o_;
    SET_ES(s_); }
L2E04:
    /* 2E04  mov	ax,es */
    AX = asm_es;
L2E06:
    /* 2E06  or	ax,bx */
    AX = logic16((uint16_t)(AX | BX));
L2E08:
    /* 2E08  jne	short prep_have_obj */
    if (!ZF) goto L2E11;
L2E0A:
    /* 2E0A  pop	es */
    SET_ES(pop16());
L2E0B:
    /* 2E0B  pop	es */
    SET_ES(pop16());
L2E0C:
    /* 2E0C  pop	ds */
    SET_DS(pop16());
L2E0D:
    /* 2E0D  pop	bp */
    BP = pop16();
L2E0E:
    /* 2E0E  pop	si */
    SI = pop16();
L2E0F:
    /* 2E0F  pop	di */
    DI = pop16();
L2E10:
    /* 2E10  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* SPR_IMAGE = entry SPR_IMG_NO of the far-pointer table SPR_IMG_TABLE. A null image clears the object's
       flags (the walker then skips it); the header is read all the same. */
L2E11: /* prep_have_obj */
    /* 2E11  mov	ax,es:[bx+SPR_IMG_NO] */
    AX = rw(pES, BX + 0x4);
L2E15:
    /* 2E15  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L2E17:
    /* 2E17  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L2E19:
    /* 2E19  mov	di,DGROUP */
    DI = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2E1C:
    /* 2E1C  mov	ds,di */
    SET_DS(DI);
L2E1E:
    /* 2E1E  lds	di,es:[bx+SPR_IMG_TABLE] */
    { uint16_t o_ = rw(pES, (uint16_t)(BX + 0x6)), s_ = rw(pES, (uint16_t)(BX + 0x6 + 2));
    DI = o_;
    SET_DS(s_); }
L2E22:
    /* 2E22  add	di,ax */
    DI = (uint16_t)(DI + AX);
L2E24:
    /* 2E24  lds	di,[di] */
    { uint16_t o_ = rw(pDS, (uint16_t)(DI)), s_ = rw(pDS, (uint16_t)(DI + 2));
    DI = o_;
    SET_DS(s_); }
L2E26:
    /* 2E26  mov	word ptr es:[bx+SPR_IMAGE],di */
    ww(pES, BX + 0xC, DI);
L2E2A:
    /* 2E2A  mov	ax,ds */
    AX = asm_ds;
L2E2C:
    /* 2E2C  mov	word ptr es:[bx+SPR_IMAGE_SEG],ax */
    ww(pES, BX + 0xE, AX);
L2E30:
    /* 2E30  or	ax,di */
    AX = logic16((uint16_t)(AX | DI));
L2E32:
    /* 2E32  jne	short prep_copy_header */
    if (!ZF) goto L2E3A;
L2E34:
    /* 2E34  mov	word ptr es:[bx+SPR_FLAGS],0 */
    ww(pES, BX + 0xA, 0x0);

    /* copy height, width and the two origins from the image header into the object */
L2E3A: /* prep_copy_header */
    /* 2E3A  mov	ax,[di+IMGH_HEIGHT] */
    AX = rw(pDS, DI + 0xFFFE);
L2E3D:
    /* 2E3D  mov	es:[bx+SPR_HEIGHT],ax */
    ww(pES, BX + 0x12, AX);
L2E41:
    /* 2E41  mov	ax,[di+IMGH_WIDTH] */
    AX = rw(pDS, DI + 0xFFFC);
L2E44:
    /* 2E44  mov	es:[bx+SPR_WIDTH],ax */
    ww(pES, BX + 0x10, AX);
L2E48:
    /* 2E48  mov	ax,[di+IMGH_ORIGIN_X] */
    AX = rw(pDS, DI + 0xFFFA);
L2E4B:
    /* 2E4B  mov	es:[bx+SPR_ORIGIN_X],ax */
    ww(pES, BX + 0x14, AX);
L2E4F:
    /* 2E4F  mov	ax,[di+IMGH_ORIGIN_Y] */
    AX = rw(pDS, DI + 0xFFF8);
L2E52:
    /* 2E52  mov	es:[bx+SPR_ORIGIN_Y],ax */
    ww(pES, BX + 0x16, AX);
L2E56:
    /* 2E56  mov	ax,[di+IMGH_REC_COUNT] */
    AX = rw(pDS, DI + 0xFFF4);
L2E59:
    /* 2E59  mov	es:[bx+SPR_REC_COUNT],ax */
    ww(pES, BX + 0x18, AX);
L2E5D:
    /* 2E5D  cmp	ax,3 */
    sub16(AX, 0x3, 0);
L2E60:
    /* 2E60  jb	short prep_recs_clamped */
    if (CF) goto L2E65;
L2E62:
    /* 2E62  mov	ax,3 */
    AX = 0x3;

    /* at most three records */
L2E65: /* prep_recs_clamped */
    /* 2E65  mov	es:[bx+SPR_REC_COUNT],ax */
    ww(pES, BX + 0x18, AX);
L2E69:
    /* 2E69  or	ax,ax */
    AX = logic16((uint16_t)(AX | AX));
L2E6B:
    /* 2E6B  je	short prep_flags */
    if (ZF) goto L2E90;
L2E6D:
    /* 2E6D  push	ds */
    push16(asm_ds);
L2E6E:
    /* 2E6E  push	di */
    push16(DI);
L2E6F:
    /* 2E6F  push	es */
    push16(asm_es);
L2E70:
    /* 2E70  push	si */
    push16(SI);
L2E71:
    /* 2E71  push	cx */
    push16(CX);
L2E72:
    /* 2E72  mov	cx,ax */
    CX = AX;
L2E74:
    /* 2E74  lea	si,[di+IMGH_REC_COUNT] */
    SI = (uint16_t)(DI + 0xFFF4);
L2E77:
    /* 2E77  lea	di,[bx+SPR_RECS] */
    DI = (uint16_t)(BX + 0x1A);

    /* the records lie below the header; their words are copied in descending address order (after each
       movsw si steps back two words) */
L2E7A: /* prep_rec_copy */
    /* 2E7A  dec	si */
    SI = (uint16_t)(SI - 1);
L2E7B:
    /* 2E7B  dec	si */
    SI = (uint16_t)(SI - 1);
L2E7C:
    /* 2E7C  movsw */
    ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2));
L2E7D:
    /* 2E7D  dec	si */
    SI = (uint16_t)(SI - 1);
L2E7E:
    /* 2E7E  dec	si */
    SI = (uint16_t)(SI - 1);
L2E7F:
    /* 2E7F  dec	si */
    SI = (uint16_t)(SI - 1);
L2E80:
    /* 2E80  dec	si */
    SI = (uint16_t)(SI - 1);
L2E81:
    /* 2E81  movsw */
    ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2));
L2E82:
    /* 2E82  dec	si */
    SI = (uint16_t)(SI - 1);
L2E83:
    /* 2E83  dec	si */
    SI = (uint16_t)(SI - 1);
L2E84:
    /* 2E84  dec	si */
    SI = (uint16_t)(SI - 1);
L2E85:
    /* 2E85  dec	si */
    SI = (uint16_t)(SI - 1);
L2E86:
    /* 2E86  movsw */
    ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2));
L2E87:
    /* 2E87  dec	si */
    SI = (uint16_t)(SI - 1);
L2E88:
    /* 2E88  dec	si */
    SI = (uint16_t)(SI - 1);
L2E89:
    /* 2E89  loop	prep_rec_copy */
    if (--CX) goto L2E7A;
L2E8B:
    /* 2E8B  pop	cx */
    CX = pop16();
L2E8C:
    /* 2E8C  pop	si */
    SI = pop16();
L2E8D:
    /* 2E8D  pop	es */
    SET_ES(pop16());
L2E8E:
    /* 2E8E  pop	di */
    DI = pop16();
L2E8F:
    /* 2E8F  pop	ds */
    SET_DS(pop16());

    /* keep the format byte; a plain image needs nothing more */
L2E90: /* prep_flags */
    /* 2E90  mov	al,[di+IMGH_FLAGS] */
    AL = rb(pDS, DI + 0xFFF6);
L2E93:
    /* 2E93  mov	es:[bx+SPR_IMG_FLAGS],al */
    wb(pES, BX + 0xB, AL);
L2E97:
    /* 2E97  and	al,IMGF_FORMAT_MASK */
    AL = logic8((uint8_t)(AL & 0xC0));
L2E99:
    /* 2E99  jne	short prep_packed */
    if (!ZF) goto L2EA2;

    /* next list entry */
L2E9B: /* prep_next */
    /* 2E9B  add	si,4 */
    SI = (uint16_t)(SI + 0x4);
L2E9E:
    /* 2E9E  pop	es */
    SET_ES(pop16());
L2E9F:
    /* 2E9F  jmp	prep_sprite */
    goto L2E00;

    /* packed (bit 40h): unpack; bit 80h alone: nothing */
L2EA2: /* prep_packed */
    /* 2EA2  test	al,IMGF_PACKED */
    logic8((uint8_t)(AL & 0x40));
L2EA4:
    /* 2EA4  jne $+5 */
    if (!ZF) goto L2EA9;
L2EA6:
    /* 2EA6  jmp	prep_plain_skip */
    goto L3068;

    /* Copy the 12-byte header to the work buffer (at _spr_work_ptr, in DGROUP) and point the object's image
       just past the copy. The packed body: first one control byte for each 8-byte group (bx walks them;
       there are (width/4) x height groups, counted in 8-bit arithmetic), then the data bytes (si). Byte k of
       a group is present in the data if bit 7-k of its control byte is set; otherwise it is 0. */
L2EA9: /* unpack_packed */
    /* 2EA9  push	si */
    push16(SI);
L2EAA:
    /* 2EAA  push	di */
    push16(DI);
L2EAB:
    /* 2EAB  mov	dh,es:[bx+SPR_FLAGS] */
    DH = rb(pES, BX + 0xA);
L2EAF:
    /* 2EAF  mov	ax,es:_spr_work_ptr */
    AX = rw(pES, 0x56EE);
L2EB3:
    /* 2EB3  mov	si,di */
    SI = DI;
L2EB5:
    /* 2EB5  sub	si,12 */
    SI = (uint16_t)(SI - 0xC);
L2EB8:
    /* 2EB8  mov	di,ax */
    DI = AX;
L2EBA:
    /* 2EBA  add	ax,IMG_HEADER_SIZE */
    AX = (uint16_t)(AX + 0xC);
L2EBD:
    /* 2EBD  mov	word ptr es:[bx+SPR_IMAGE],ax */
    ww(pES, BX + 0xC, AX);
L2EC1:
    /* 2EC1  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L2EC4:
    /* 2EC4  mov	word ptr es:[bx+SPR_IMAGE_SEG],ax */
    ww(pES, BX + 0xE, AX);
L2EC8:
    /* 2EC8  mov	es,ax */
    SET_ES(AX);
L2ECA:
    /* 2ECA  mov	cx,6 */
    CX = 0x6;
L2ECD:
    /* 2ECD  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L2ECF:
    /* 2ECF  mov	bx,si */
    BX = SI;
L2ED1:
    /* 2ED1  mov	al,[si+IMGH_WIDTH] */
    AL = rb(pDS, SI + 0xFFFC);
L2ED4:
    /* 2ED4  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L2ED6:
    /* 2ED6  shr	al,1 */
    AL = (uint8_t)(AL >> 1);
L2ED8:
    /* 2ED8  mov	ah,[si+IMGH_HEIGHT] */
    AH = rb(pDS, SI + 0xFFFE);
L2EDB:
    /* 2EDB  mul	ah */
    mul8(AH);
L2EDD:
    /* 2EDD  add	si,ax */
    SI = (uint16_t)(SI + AX);
L2EDF:
    /* 2EDF  mov	cx,ax */
    CX = AX;
L2EE1:
    /* 2EE1  test	dh,SPRF_FLIP */
    logic8((uint8_t)(DH & 0x20));
L2EE4:
    /* 2EE4  jne $+5 */
    if (!ZF) goto L2EE9;
L2EE6:
    /* 2EE6  jmp	unpack_noflip_group */
    goto L3003;

    /* A flipped object: bp = width; for each row di is moved to the row's last group and the groups are stored
       from there leftwards (di goes back 16 after the 8 bytes of a group), each data byte through _flip_table. */
L2EE9: /* unpack_flip */
    /* 2EE9  mov	cx,[bx+IMGH_WIDTH] */
    CX = rw(pDS, BX + 0xFFFC);
L2EEC:
    /* 2EEC  mov	bp,cx */
    BP = CX;
L2EEE:
    /* 2EEE  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L2EF0:
    /* 2EF0  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L2EF2:
    /* 2EF2  sub	di,8 */
    DI = (uint16_t)(DI - 0x8);
L2EF5:
    /* 2EF5  mov	cx,[bx+IMGH_HEIGHT] */
    CX = rw(pDS, BX + 0xFFFE);

    /* one row: cx = width/4 groups */
L2EF8: /* unpack_flip_row */
    /* 2EF8  push	cx */
    push16(CX);
L2EF9:
    /* 2EF9  mov	cx,bp */
    CX = BP;
L2EFB:
    /* 2EFB  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L2EFD:
    /* 2EFD  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L2EFF:
    /* 2EFF  add	di,cx */
    DI = (uint16_t)(DI + CX);
L2F01:
    /* 2F01  mov	cx,bp */
    CX = BP;
L2F03:
    /* 2F03  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L2F05:
    /* 2F05  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);

    /* one group: cl = its control byte; bytes 1, 3, 5 and 7 are stored at once, 0, 2, 4 and 6 are held in ch, dl, dh and ah */
L2F07: /* unpack_flip_group */
    /* 2F07  push	cx */
    push16(CX);
L2F08:
    /* 2F08  mov	cl,[bx] */
    CL = rb(pDS, BX);
L2F0A:
    /* 2F0A  inc	bx */
    BX = (uint16_t)(BX + 1);
L2F0B:
    /* 2F0B  push	bx */
    push16(BX);
L2F0C:
    /* 2F0C  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L2F0E:
    /* 2F0E  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F10:
    /* 2F10  test	cl,80h */
    logic8((uint8_t)(CL & 0x80));
L2F13:
    /* 2F13  je	short unpack_flip_b1 */
    if (ZF) goto L2F20;
L2F15:
    /* 2F15  mov	al,[si] */
    AL = rb(pDS, SI);
L2F17:
    /* 2F17  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F1A:
    /* 2F1A  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F1C:
    /* 2F1C  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F1F:
    /* 2F1F  inc	si */
    SI = (uint16_t)(SI + 1);
L2F20: /* unpack_flip_b1 */
    /* 2F20  mov	ch,al */
    CH = AL;
L2F22:
    /* 2F22  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F24:
    /* 2F24  test	cl,40h */
    logic8((uint8_t)(CL & 0x40));
L2F27:
    /* 2F27  je	short unpack_flip_b2 */
    if (ZF) goto L2F34;
L2F29:
    /* 2F29  mov	al,[si] */
    AL = rb(pDS, SI);
L2F2B:
    /* 2F2B  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F2E:
    /* 2F2E  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F30:
    /* 2F30  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F33:
    /* 2F33  inc	si */
    SI = (uint16_t)(SI + 1);
L2F34: /* unpack_flip_b2 */
    /* 2F34  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2F35:
    /* 2F35  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F37:
    /* 2F37  test	cl,20h */
    logic8((uint8_t)(CL & 0x20));
L2F3A:
    /* 2F3A  je	short unpack_flip_b3 */
    if (ZF) goto L2F47;
L2F3C:
    /* 2F3C  mov	al,[si] */
    AL = rb(pDS, SI);
L2F3E:
    /* 2F3E  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F41:
    /* 2F41  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F43:
    /* 2F43  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F46:
    /* 2F46  inc	si */
    SI = (uint16_t)(SI + 1);
L2F47: /* unpack_flip_b3 */
    /* 2F47  mov	dl,al */
    DL = AL;
L2F49:
    /* 2F49  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F4B:
    /* 2F4B  test	cl,10h */
    logic8((uint8_t)(CL & 0x10));
L2F4E:
    /* 2F4E  je	short unpack_flip_b4 */
    if (ZF) goto L2F5B;
L2F50:
    /* 2F50  mov	al,[si] */
    AL = rb(pDS, SI);
L2F52:
    /* 2F52  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F55:
    /* 2F55  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F57:
    /* 2F57  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F5A:
    /* 2F5A  inc	si */
    SI = (uint16_t)(SI + 1);
L2F5B: /* unpack_flip_b4 */
    /* 2F5B  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2F5C:
    /* 2F5C  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F5E:
    /* 2F5E  test	cl,8 */
    logic8((uint8_t)(CL & 0x8));
L2F61:
    /* 2F61  je	short unpack_flip_b5 */
    if (ZF) goto L2F6E;
L2F63:
    /* 2F63  mov	al,[si] */
    AL = rb(pDS, SI);
L2F65:
    /* 2F65  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F68:
    /* 2F68  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F6A:
    /* 2F6A  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F6D:
    /* 2F6D  inc	si */
    SI = (uint16_t)(SI + 1);
L2F6E: /* unpack_flip_b5 */
    /* 2F6E  mov	dh,al */
    DH = AL;
L2F70:
    /* 2F70  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F72:
    /* 2F72  test	cl,4 */
    logic8((uint8_t)(CL & 0x4));
L2F75:
    /* 2F75  je	short unpack_flip_b6 */
    if (ZF) goto L2F82;
L2F77:
    /* 2F77  mov	al,[si] */
    AL = rb(pDS, SI);
L2F79:
    /* 2F79  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F7C:
    /* 2F7C  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F7E:
    /* 2F7E  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F81:
    /* 2F81  inc	si */
    SI = (uint16_t)(SI + 1);
L2F82: /* unpack_flip_b6 */
    /* 2F82  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2F83:
    /* 2F83  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F85:
    /* 2F85  test	cl,2 */
    logic8((uint8_t)(CL & 0x2));
L2F88:
    /* 2F88  je	short unpack_flip_b7 */
    if (ZF) goto L2F95;
L2F8A:
    /* 2F8A  mov	al,[si] */
    AL = rb(pDS, SI);
L2F8C:
    /* 2F8C  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2F8F:
    /* 2F8F  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L2F91:
    /* 2F91  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2F94:
    /* 2F94  inc	si */
    SI = (uint16_t)(SI + 1);
L2F95: /* unpack_flip_b7 */
    /* 2F95  mov	ah,al */
    AH = AL;
L2F97:
    /* 2F97  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L2F99:
    /* 2F99  test	cl,1 */
    logic8((uint8_t)(CL & 0x1));
L2F9C:
    /* 2F9C  je	short unpack_flip_order */
    if (ZF) goto L2FAC;
L2F9E:
    /* 2F9E  mov	al,[si] */
    AL = rb(pDS, SI);
L2FA0:
    /* 2FA0  mov	bx,offset _flip_table */
    BX = 0x66F0;
L2FA3:
    /* 2FA3  add	bl,al */
    BL = add8(BL, AL, 0);
L2FA5:
    /* 2FA5  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L2FA8:
    /* 2FA8  mov	al,es:[bx] */
    AL = rb(pES, BX);
L2FAB:
    /* 2FAB  inc	si */
    SI = (uint16_t)(SI + 1);
L2FAC: /* unpack_flip_order */
    /* 2FAC  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2FAD:
    /* 2FAD  mov	cl,ah */
    CL = AH;
L2FAF:
    /* 2FAF  mov	ax,cs:spr_video_mode_save */
    AX = rw(CODE_SPRITES, 0xDED);
L2FB3:
    /* 2FB3  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L2FB6:
    /* 2FB6  jne	short unpack_flip_store */
    if (!ZF) goto L2FD0;
L2FB8:
    /* 2FB8  mov	ax,es:[di+IMGH_HEIGHT] */
    AX = rw(pES, DI + 0xFFFE);
L2FBC:
    /* 2FBC  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L2FBE:
    /* 2FBE  mov	es:[di+IMGH_HEIGHT],ax */
    ww(pES, DI + 0xFFFE, AX);
L2FC2:
    /* 2FC2  mov	ax,es:[di+IMGH_WIDTH] */
    AX = rw(pES, DI + 0xFFFC);
L2FC6:
    /* 2FC6  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L2FC8:
    /* 2FC8  mov	es:[di+IMGH_WIDTH],ax */
    ww(pES, DI + 0xFFFC, AX);
L2FCC:
    /* 2FCC  xchg	ch,dl */
    { uint8_t t_ = DL;
    DL = CH;
    CH = t_; }
L2FCE:
    /* 2FCE  xchg	dh,cl */
    { uint8_t t_ = CL;
    CL = DH;
    DH = t_; }

    /* the four held bytes follow the four stored on the way */
L2FD0: /* unpack_flip_store */
    /* 2FD0  mov	al,ch */
    AL = CH;
L2FD2:
    /* 2FD2  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2FD3:
    /* 2FD3  mov	al,dl */
    AL = DL;
L2FD5:
    /* 2FD5  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2FD6:
    /* 2FD6  mov	al,dh */
    AL = DH;
L2FD8:
    /* 2FD8  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2FD9:
    /* 2FD9  mov	al,cl */
    AL = CL;
L2FDB:
    /* 2FDB  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L2FDC:
    /* 2FDC  sub	di,16 */
    DI = (uint16_t)(DI - 0x10);
L2FDF:
    /* 2FDF  pop	bx */
    BX = pop16();
L2FE0:
    /* 2FE0  pop	cx */
    CX = pop16();
L2FE1:
    /* 2FE1  dec	cx */
    CX = (uint16_t)(CX - 1);
L2FE2:
    /* 2FE2  or	cx,cx */
    CX = logic16((uint16_t)(CX | CX));
L2FE4:
    /* 2FE4  je	short unpack_flip_row_end */
    if (ZF) goto L2FE9;
L2FE6:
    /* 2FE6  jmp	unpack_flip_group */
    goto L2F07;

    /* next row */
L2FE9: /* unpack_flip_row_end */
    /* 2FE9  pop	cx */
    CX = pop16();
L2FEA:
    /* 2FEA  dec	cx */
    CX = (uint16_t)(CX - 1);
L2FEB:
    /* 2FEB  or	cx,cx */
    CX = logic16((uint16_t)(CX | CX));
L2FED:
    /* 2FED  je	short unpack_flip_end */
    if (ZF) goto L2FF2;
L2FEF:
    /* 2FEF  jmp	unpack_flip_row */
    goto L2EF8;

    /* _spr_work_ptr = the end of what was written: the next packed image is unpacked after this one */
L2FF2: /* unpack_flip_end */
    /* 2FF2  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L2FF4:
    /* 2FF4  add	di,bp */
    DI = (uint16_t)(DI + BP);
L2FF6:
    /* 2FF6  add	di,8 */
    DI = (uint16_t)(DI + 0x8);
L2FF9:
    /* 2FF9  mov	es:_spr_work_ptr,di */
    ww(pES, 0x56EE, DI);
L2FFE:
    /* 2FFE  pop	di */
    DI = pop16();
L2FFF:
    /* 2FFF  pop	si */
    SI = pop16();
L3000:
    /* 3000  jmp	prep_next */
    goto L2E9B;

    /* Likely an original bug: the control byte goes to CL but the eight `shl cx,1` below test CH's
       bits, the high byte of the group count (0 for a sprite of less than 256 groups): no image byte is ever
       read. An earlier pass (tools/packed_sprite.py reads the buffer back): each group unpacks to 00 00 00 00 00 0F 00 00
       for a control byte FFh; the 0Fh is the control's bits 4..1, shifted into CH after the `xor ch,ch` and
       stored by `mov al,ch` (on screen: a block 4 pixels wide). The flip path (unpack_flip) tests CL and unpacks
       right: the buffer is the exact mirror image. sprite_list_prep_far is not dispatched by video mode: CGA
       and Tandy unpack through this same loop. The game ships no packed sprite. */
L3003: /* unpack_noflip_group */
    /* 3003  push	cx */
    push16(CX);
L3004:
    /* 3004  mov	cl,[bx] */
    CL = rb(pDS, BX);
L3006:
    /* 3006  inc	bx */
    BX = (uint16_t)(BX + 1);
L3007:
    /* 3007  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L3009:
    /* 3009  shl	cx,1 */
    CX = shl16(CX, 1);
L300B:
    /* 300B  jae	short unpack_noflip_b1 */
    if (!CF) goto L3010;
L300D:
    /* 300D  mov	al,[si] */
    AL = rb(pDS, SI);
L300F:
    /* 300F  inc	si */
    SI = (uint16_t)(SI + 1);
L3010: /* unpack_noflip_b1 */
    /* 3010  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L3011:
    /* 3011  shl	cx,1 */
    CX = shl16(CX, 1);
L3013:
    /* 3013  jae	short unpack_noflip_b2 */
    if (!CF) goto L3018;
L3015:
    /* 3015  mov	ah,[si] */
    AH = rb(pDS, SI);
L3017:
    /* 3017  inc	si */
    SI = (uint16_t)(SI + 1);
L3018: /* unpack_noflip_b2 */
    /* 3018  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L301A:
    /* 301A  shl	cx,1 */
    CX = shl16(CX, 1);
L301C:
    /* 301C  jae	short unpack_noflip_b3 */
    if (!CF) goto L3021;
L301E:
    /* 301E  mov	al,[si] */
    AL = rb(pDS, SI);
L3020:
    /* 3020  inc	si */
    SI = (uint16_t)(SI + 1);
L3021: /* unpack_noflip_b3 */
    /* 3021  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L3022:
    /* 3022  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L3024:
    /* 3024  shl	cx,1 */
    CX = shl16(CX, 1);
L3026:
    /* 3026  jae	short unpack_noflip_b4 */
    if (!CF) goto L302B;
L3028:
    /* 3028  mov	ch,[si] */
    CH = rb(pDS, SI);
L302A:
    /* 302A  inc	si */
    SI = (uint16_t)(SI + 1);
L302B: /* unpack_noflip_b4 */
    /* 302B  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L302D:
    /* 302D  shl	cx,1 */
    CX = shl16(CX, 1);
L302F:
    /* 302F  jae	short unpack_noflip_b5 */
    if (!CF) goto L3034;
L3031:
    /* 3031  mov	al,[si] */
    AL = rb(pDS, SI);
L3033:
    /* 3033  inc	si */
    SI = (uint16_t)(SI + 1);
L3034: /* unpack_noflip_b5 */
    /* 3034  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L3035:
    /* 3035  xor	dl,dl */
    DL = (uint8_t)(DL ^ DL);
L3037:
    /* 3037  shl	cx,1 */
    CX = shl16(CX, 1);
L3039:
    /* 3039  jae	short unpack_noflip_b6 */
    if (!CF) goto L303E;
L303B:
    /* 303B  mov	dl,[si] */
    DL = rb(pDS, SI);
L303D:
    /* 303D  inc	si */
    SI = (uint16_t)(SI + 1);
L303E: /* unpack_noflip_b6 */
    /* 303E  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L3040:
    /* 3040  shl	cx,1 */
    CX = shl16(CX, 1);
L3042:
    /* 3042  jae	short unpack_noflip_b7 */
    if (!CF) goto L3047;
L3044:
    /* 3044  mov	al,[si] */
    AL = rb(pDS, SI);
L3046:
    /* 3046  inc	si */
    SI = (uint16_t)(SI + 1);
L3047: /* unpack_noflip_b7 */
    /* 3047  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L3048:
    /* 3048  mov	al,ah */
    AL = AH;
L304A:
    /* 304A  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L304B:
    /* 304B  mov	al,ch */
    AL = CH;
L304D:
    /* 304D  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L304E:
    /* 304E  mov	al,dl */
    AL = DL;
L3050:
    /* 3050  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L3051:
    /* 3051  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L3053:
    /* 3053  shl	cx,1 */
    CX = shl16(CX, 1);
L3055:
    /* 3055  jae	short unpack_noflip_last */
    if (!CF) goto L305A;
L3057:
    /* 3057  mov	al,[si] */
    AL = rb(pDS, SI);
L3059:
    /* 3059  inc	si */
    SI = (uint16_t)(SI + 1);
L305A: /* unpack_noflip_last */
    /* 305A  stosb */
    wb(pES, DI, AL); DI = (uint16_t)(DI + STEP(1));
L305B:
    /* 305B  pop	cx */
    CX = pop16();
L305C:
    /* 305C  loop	unpack_noflip_group */
    if (--CX) goto L3003;
L305E:
    /* 305E  mov	es:_spr_work_ptr,di */
    ww(pES, 0x56EE, DI);
L3063:
    /* 3063  pop	di */
    DI = pop16();
L3064:
    /* 3064  pop	si */
    SI = pop16();
L3065:
    /* 3065  jmp	prep_next */
    goto L2E9B;

    /* format bit 80h without bit 40h: nothing is done */
L3068: /* prep_plain_skip */
    /* 3068  jmp	prep_next */
    goto L2E9B;

    /* dead code: nothing reaches this (to _flip_table_init_far): a mirror path for unpacked images. */
L306B: /* dead_mirror_plain */
    /* 306B  push	si */
    push16(SI);
L306C:
    /* 306C  push	di */
    push16(DI);
L306D:
    /* 306D  mov	ax,es:_spr_work_ptr */
    AX = rw(pES, 0x56EE);
L3071:
    /* 3071  mov	si,di */
    SI = DI;
L3073:
    /* 3073  sub	si,12 */
    SI = (uint16_t)(SI - 0xC);
L3076:
    /* 3076  mov	di,ax */
    DI = AX;
L3078:
    /* 3078  add	ax,IMG_HEADER_SIZE */
    AX = (uint16_t)(AX + 0xC);
L307B:
    /* 307B  mov	word ptr es:[bx+SPR_IMAGE],ax */
    ww(pES, BX + 0xC, AX);
L307F:
    /* 307F  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L3082:
    /* 3082  mov	word ptr es:[bx+SPR_IMAGE_SEG],ax */
    ww(pES, BX + 0xE, AX);
L3086:
    /* 3086  mov	es,ax */
    SET_ES(AX);
L3088:
    /* 3088  mov	cx,6 */
    CX = 0x6;
L308B:
    /* 308B  rep	movsw */
    while (CX) { ww(pES, DI, rw(pDS, SI)); SI = (uint16_t)(SI + STEP(2)); DI = (uint16_t)(DI + STEP(2)); CX--; }
L308D:
    /* 308D  mov	cx,[si+IMGH_WIDTH] */
    CX = rw(pDS, SI + 0xFFFC);
L3090:
    /* 3090  mov	bp,cx */
    BP = CX;
L3092:
    /* 3092  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L3094:
    /* 3094  sub	di,cx */
    DI = (uint16_t)(DI - CX);
L3096:
    /* 3096  sub	di,8 */
    DI = (uint16_t)(DI - 0x8);
L3099:
    /* 3099  mov	cx,[si+IMGH_HEIGHT] */
    CX = rw(pDS, SI + 0xFFFE);
L309C:
    /* 309C  mov	ax,es */
    AX = asm_es;
L309E:
    /* 309E  mov	dx,ds */
    DX = asm_ds;
L30A0:
    /* 30A0  mov	es,dx */
    SET_ES(DX);
L30A2:
    /* 30A2  mov	ds,ax */
    SET_DS(AX);
L30A4:
    /* 30A4  mov	bx,offset _flip_table */
    BX = 0x66F0;
L30A7: /* dead_mirror_row */
    /* 30A7  push	cx */
    push16(CX);
L30A8:
    /* 30A8  mov	cx,bp */
    CX = BP;
L30AA:
    /* 30AA  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L30AC:
    /* 30AC  shl	cx,1 */
    CX = (uint16_t)(CX << 1);
L30AE:
    /* 30AE  add	di,cx */
    DI = (uint16_t)(DI + CX);
L30B0:
    /* 30B0  mov	cx,bp */
    CX = BP;
L30B2:
    /* 30B2  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L30B4:
    /* 30B4  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L30B6: /* dead_mirror_group */
    /* 30B6  push	cx */
    push16(CX);
L30B7:
    /* 30B7  mov	al,es:[si] */
    AL = rb(pES, SI);
L30BA:
    /* 30BA  inc	si */
    SI = (uint16_t)(SI + 1);
L30BB:
    /* 30BB  xlatb */
    AL = rb(pDS, BX + AL);
L30BC:
    /* 30BC  mov	cl,al */
    CL = AL;
L30BE:
    /* 30BE  mov	al,es:[si] */
    AL = rb(pES, SI);
L30C1:
    /* 30C1  inc	si */
    SI = (uint16_t)(SI + 1);
L30C2:
    /* 30C2  xlatb */
    AL = rb(pDS, BX + AL);
L30C3:
    /* 30C3  mov	ch,al */
    CH = AL;
L30C5:
    /* 30C5  mov	al,es:[si] */
    AL = rb(pES, SI);
L30C8:
    /* 30C8  inc	si */
    SI = (uint16_t)(SI + 1);
L30C9:
    /* 30C9  xlatb */
    AL = rb(pDS, BX + AL);
L30CA:
    /* 30CA  mov	dl,al */
    DL = AL;
L30CC:
    /* 30CC  mov	al,es:[si] */
    AL = rb(pES, SI);
L30CF:
    /* 30CF  inc	si */
    SI = (uint16_t)(SI + 1);
L30D0:
    /* 30D0  xlatb */
    AL = rb(pDS, BX + AL);
L30D1:
    /* 30D1  mov	dh,al */
    DH = AL;
L30D3:
    /* 30D3  mov	al,es:[si] */
    AL = rb(pES, SI);
L30D6:
    /* 30D6  inc	si */
    SI = (uint16_t)(SI + 1);
L30D7:
    /* 30D7  xlatb */
    AL = rb(pDS, BX + AL);
L30D8:
    /* 30D8  mov	[di],al */
    wb(pDS, DI, AL);
L30DA:
    /* 30DA  inc	di */
    DI = (uint16_t)(DI + 1);
L30DB:
    /* 30DB  mov	al,es:[si] */
    AL = rb(pES, SI);
L30DE:
    /* 30DE  inc	si */
    SI = (uint16_t)(SI + 1);
L30DF:
    /* 30DF  xlatb */
    AL = rb(pDS, BX + AL);
L30E0:
    /* 30E0  mov	[di],al */
    wb(pDS, DI, AL);
L30E2:
    /* 30E2  inc	di */
    DI = (uint16_t)(DI + 1);
L30E3:
    /* 30E3  mov	al,es:[si] */
    AL = rb(pES, SI);
L30E6:
    /* 30E6  inc	si */
    SI = (uint16_t)(SI + 1);
L30E7:
    /* 30E7  xlatb */
    AL = rb(pDS, BX + AL);
L30E8:
    /* 30E8  mov	[di],al */
    wb(pDS, DI, AL);
L30EA:
    /* 30EA  inc	di */
    DI = (uint16_t)(DI + 1);
L30EB:
    /* 30EB  mov	al,es:[si] */
    AL = rb(pES, SI);
L30EE:
    /* 30EE  inc	si */
    SI = (uint16_t)(SI + 1);
L30EF:
    /* 30EF  xlatb */
    AL = rb(pDS, BX + AL);
L30F0:
    /* 30F0  mov	[di],al */
    wb(pDS, DI, AL);
L30F2:
    /* 30F2  inc	di */
    DI = (uint16_t)(DI + 1);
L30F3:
    /* 30F3  mov	ax,cs:spr_video_mode_save */
    AX = rw(CODE_SPRITES, 0xDED);
L30F7:
    /* 30F7  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L30FA:
    /* 30FA  jne	short dead_mirror_store */
    if (!ZF) goto L3110;
L30FC:
    /* 30FC  mov	ax,[di+IMGH_HEIGHT] */
    AX = rw(pDS, DI + 0xFFFE);
L30FF:
    /* 30FF  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L3101:
    /* 3101  mov	[di+IMGH_HEIGHT],ax */
    ww(pDS, DI + 0xFFFE, AX);
L3104:
    /* 3104  mov	ax,[di+IMGH_WIDTH] */
    AX = rw(pDS, DI + 0xFFFC);
L3107:
    /* 3107  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L3109:
    /* 3109  mov	[di+IMGH_WIDTH],ax */
    ww(pDS, DI + 0xFFFC, AX);
L310C:
    /* 310C  xchg	dh,dl */
    { uint8_t t_ = DL;
    DL = DH;
    DH = t_; }
L310E:
    /* 310E  xchg	ch,cl */
    { uint8_t t_ = CL;
    CL = CH;
    CH = t_; }
L3110: /* dead_mirror_store */
    /* 3110  mov	[di],cx */
    ww(pDS, DI, CX);
L3112:
    /* 3112  mov	[di+2],dx */
    ww(pDS, DI + 0x2, DX);
L3115:
    /* 3115  sub	di,12 */
    DI = (uint16_t)(DI - 0xC);
L3118:
    /* 3118  pop	cx */
    CX = pop16();
L3119:
    /* 3119  loop	dead_mirror_group */
    if (--CX) goto L30B6;
L311B:
    /* 311B  pop	cx */
    CX = pop16();
L311C:
    /* 311C  loop	dead_mirror_row */
    if (--CX) goto L30A7;
L311E:
    /* 311E  mov	ax,es */
    AX = asm_es;
L3120:
    /* 3120  mov	dx,ds */
    DX = asm_ds;
L3122:
    /* 3122  mov	es,dx */
    SET_ES(DX);
L3124:
    /* 3124  mov	ds,ax */
    SET_DS(AX);
L3126:
    /* 3126  shl	bp,1 */
    BP = (uint16_t)(BP << 1);
L3128:
    /* 3128  add	di,bp */
    DI = (uint16_t)(DI + BP);
L312A:
    /* 312A  add	di,8 */
    DI = (uint16_t)(DI + 0x8);
L312D:
    /* 312D  mov	es:_spr_work_ptr,di */
    ww(pES, 0x56EE, DI);
L3132:
    /* 3132  pop	di */
    DI = pop16();
L3133:
    /* 3133  pop	si */
    SI = pop16();
L3134:
    /* 3134  jmp	prep_next */
    goto L2E9B;

    /* _flip_table_init_far: builds _flip_table (the CGA branch reverses 2-bit pairs). */
L3137: /* _flip_table_init_far */
    /* 3137  push	di */
    push16(DI);
L3138:
    /* 3138  push	si */
    push16(SI);
L3139:
    /* 3139  push	bp */
    push16(BP);
L313A:
    /* 313A  push	ds */
    push16(asm_ds);
L313B:
    /* 313B  push	es */
    push16(asm_es);
L313C:
    /* 313C  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L313F:
    /* 313F  mov	ds,ax */
    SET_DS(AX);
L3141:
    /* 3141  mov	bx,offset _flip_table */
    BX = 0x66F0;
L3144:
    /* 3144  mov	cx,0 */
    CX = 0x0;
L3147:
    /* 3147  mov	ax,word ptr _video_mode */
    AX = rw(pDS, 0x541D);
L314A:
    /* 314A  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L314D:
    /* 314D  jne	short flip_ega_byte */
    if (!ZF) goto L3185;

    /* mode 0: entry i = byte i with its four 2-bit pixels in reverse order */
L314F: /* flip_cga_byte */
    /* 314F  mov	dl,cl */
    DL = CL;
L3151:
    /* 3151  shr	dl,1 */
    DL = shr8(DL, 1);
L3153:
    /* 3153  rcr	al,1 */
    AL = rcr8(AL, 1);
L3155:
    /* 3155  shr	dl,1 */
    DL = shr8(DL, 1);
L3157:
    /* 3157  rcl	ah,1 */
    AH = rcl8(AH, 1);
L3159:
    /* 3159  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L315B:
    /* 315B  shr	dl,1 */
    DL = shr8(DL, 1);
L315D:
    /* 315D  rcr	al,1 */
    AL = rcr8(AL, 1);
L315F:
    /* 315F  shr	dl,1 */
    DL = shr8(DL, 1);
L3161:
    /* 3161  rcl	ah,1 */
    AH = rcl8(AH, 1);
L3163:
    /* 3163  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L3165:
    /* 3165  shr	dl,1 */
    DL = shr8(DL, 1);
L3167:
    /* 3167  rcr	al,1 */
    AL = rcr8(AL, 1);
L3169:
    /* 3169  shr	dl,1 */
    DL = shr8(DL, 1);
L316B:
    /* 316B  rcl	ah,1 */
    AH = rcl8(AH, 1);
L316D:
    /* 316D  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L316F:
    /* 316F  shr	dl,1 */
    DL = shr8(DL, 1);
L3171:
    /* 3171  rcr	al,1 */
    AL = rcr8(AL, 1);
L3173:
    /* 3173  shr	dl,1 */
    DL = shr8(DL, 1);
L3175:
    /* 3175  rcl	ah,1 */
    AH = rcl8(AH, 1);
L3177:
    /* 3177  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L3179:
    /* 3179  mov	[bx],ah */
    wb(pDS, BX, AH);
L317B:
    /* 317B  inc	bx */
    BX = (uint16_t)(BX + 1);
L317C:
    /* 317C  inc	cx */
    CX = (uint16_t)(CX + 1);
L317D:
    /* 317D  cmp	cx,0FFh */
    sub16(CX, 0xFF, 0);
L3181:
    /* 3181  jle	flip_cga_byte */
    if (ZF || SF != OF) goto L314F;
L3183:
    /* 3183  jmp	short flip_init_done */
    goto L31B1;

    /* other modes: entry i = byte i with its eight bits in reverse order */
L3185: /* flip_ega_byte */
    /* 3185  mov	ah,cl */
    AH = CL;
L3187:
    /* 3187  shr	ah,1 */
    AH = shr8(AH, 1);
L3189:
    /* 3189  rcl	al,1 */
    AL = rcl8(AL, 1);
L318B:
    /* 318B  shr	ah,1 */
    AH = shr8(AH, 1);
L318D:
    /* 318D  rcl	al,1 */
    AL = rcl8(AL, 1);
L318F:
    /* 318F  shr	ah,1 */
    AH = shr8(AH, 1);
L3191:
    /* 3191  rcl	al,1 */
    AL = rcl8(AL, 1);
L3193:
    /* 3193  shr	ah,1 */
    AH = shr8(AH, 1);
L3195:
    /* 3195  rcl	al,1 */
    AL = rcl8(AL, 1);
L3197:
    /* 3197  shr	ah,1 */
    AH = shr8(AH, 1);
L3199:
    /* 3199  rcl	al,1 */
    AL = rcl8(AL, 1);
L319B:
    /* 319B  shr	ah,1 */
    AH = shr8(AH, 1);
L319D:
    /* 319D  rcl	al,1 */
    AL = rcl8(AL, 1);
L319F:
    /* 319F  shr	ah,1 */
    AH = shr8(AH, 1);
L31A1:
    /* 31A1  rcl	al,1 */
    AL = rcl8(AL, 1);
L31A3:
    /* 31A3  shr	ah,1 */
    AH = shr8(AH, 1);
L31A5:
    /* 31A5  rcl	al,1 */
    AL = rcl8(AL, 1);
L31A7:
    /* 31A7  mov	[bx],al */
    wb(pDS, BX, AL);
L31A9:
    /* 31A9  inc	bx */
    BX = (uint16_t)(BX + 1);
L31AA:
    /* 31AA  inc	cx */
    CX = (uint16_t)(CX + 1);
L31AB:
    /* 31AB  cmp	cx,0FFh */
    sub16(CX, 0xFF, 0);
L31AF:
    /* 31AF  jle	flip_ega_byte */
    if (ZF || SF != OF) goto L3185;

    /* restore and return */
L31B1: /* flip_init_done */
    /* 31B1  pop	es */
    SET_ES(pop16());
L31B2:
    /* 31B2  pop	ds */
    SET_DS(pop16());
L31B3:
    /* 31B3  pop	bp */
    BP = pop16();
L31B4:
    /* 31B4  pop	si */
    SI = pop16();
L31B5:
    /* 31B5  pop	di */
    DI = pop16();
L31B6:
    /* 31B6  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* _sprite_draw_far(far ptr p): saves p in _spr_one_list, its mode byte p[10] in spr_mode_byte,
       then calls _sprite_list_prep_far and _sprite_list_draw_far with &_spr_one_list. */
L31B7: /* _sprite_draw_far */
    /* 31B7  push	di */
    push16(DI);
L31B8:
    /* 31B8  push	si */
    push16(SI);
L31B9:
    /* 31B9  push	bp */
    push16(BP);
L31BA:
    /* 31BA  push	ds */
    push16(asm_ds);
L31BB:
    /* 31BB  push	es */
    push16(asm_es);
L31BC:
    /* 31BC  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L31BF:
    /* 31BF  mov	ds,ax */
    SET_DS(AX);
L31C1:
    /* 31C1  mov	ax,[bp+a_p] */
    AX = rw(pSS, BP + 0x4);
L31C4:
    /* 31C4  mov	_spr_one_list,ax */
    ww(pDS, 0x67F0, AX);
L31C7:
    /* 31C7  mov	dx,[bp+a_p+2] */
    DX = rw(pSS, BP + 0x6);
L31CA:
    /* 31CA  mov	_spr_one_list_seg,dx */
    ww(pDS, 0x67F2, DX);
L31CE:
    /* 31CE  mov	es,dx */
    SET_ES(DX);
L31D0:
    /* 31D0  mov	di,ax */
    DI = AX;
L31D2:
    /* 31D2  mov	al,es:[di+SPR_FLAGS] */
    AL = rb(pES, DI + 0xA);
L31D6:
    /* 31D6  mov	cs:spr_mode_byte,al */
    wb(CODE_SPRITES, 0x320E, AL);
L31DA:
    /* 31DA  mov	bp,sp */
    BP = SP;
L31DC:
    /* 31DC  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L31DF:
    /* 31DF  push	ax */
    push16(AX);
L31E0:
    /* 31E0  mov	ax,offset _spr_one_list */
    AX = 0x67F0;
L31E3:
    /* 31E3  push	ax */
    push16(AX);
L31E4:
    /* 31E4  push	bp */
    push16(BP);
L31E5:
    /* 31E5  mov	bp,sp */
    BP = SP;
L31E7:
    /* 31E7  sub	bp,2 */
    BP = (uint16_t)(BP - 0x2);
L31EA:
    /* 31EA  push cs */
    push16((uint16_t)(0x0CEC + PORT_LOAD_SEG));
L31EB:
    /* 31EB  call	far ptr _sprite_list_prep_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2DED), 0x0CEC + PORT_LOAD_SEG, 0x31EE)) != 0) return c;
L31EE:
    /* 31EE  pop	bp */
    BP = pop16();
L31EF:
    /* 31EF  mov	sp,bp */
    SP = BP;
L31F1:
    /* 31F1  mov	bp,sp */
    BP = SP;
L31F3:
    /* 31F3  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L31F6:
    /* 31F6  push	ax */
    push16(AX);
L31F7:
    /* 31F7  mov	ax,offset _spr_one_list */
    AX = 0x67F0;
L31FA:
    /* 31FA  push	ax */
    push16(AX);
L31FB:
    /* 31FB  push	bp */
    push16(BP);
L31FC:
    /* 31FC  mov	bp,sp */
    BP = SP;
L31FE:
    /* 31FE  sub	bp,2 */
    BP = (uint16_t)(BP - 0x2);
L3201:
    /* 3201  push cs */
    push16((uint16_t)(0x0CEC + PORT_LOAD_SEG));
L3202:
    /* 3202  call	far ptr _sprite_list_draw_far */
    SP = (uint16_t)(SP + 2);   /* the push cs before: a far call by hand */
    if ((c = asm_callf(ASM_JMP(0x0CEC, 0x2D6D), 0x0CEC + PORT_LOAD_SEG, 0x3205)) != 0) return c;
L3205:
    /* 3205  pop	bp */
    BP = pop16();
L3206:
    /* 3206  mov	sp,bp */
    SP = BP;
L3208:
    /* 3208  pop	es */
    SET_ES(pop16());
L3209:
    /* 3209  pop	ds */
    SET_DS(pop16());
L320A:
    /* 320A  pop	bp */
    BP = pop16();
L320B:
    /* 320B  pop	si */
    SI = pop16();
L320C:
    /* 320C  pop	di */
    DI = pop16();
L320D:
    /* 320D  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
}
