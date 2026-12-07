/* unpack.c: replaces src/sys/UNPACK.ASM (UNPACK, 0000..0AD0 of its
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

uint32_t asm_mod_UNPACK(uint16_t entry)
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
    case 0x000E: goto L000E;
    case 0x0012: goto L0012;
    case 0x0016: goto L0016;
    case 0x001A: goto L001A;
    case 0x001C: goto L001C;
    case 0x001E: goto L001E;
    case 0x0022: goto L0022;
    case 0x0026: goto L0026;
    case 0x0029: goto L0029;
    case 0x002C: goto L002C;
    case 0x002E: goto L002E;
    case 0x0030: goto L0030;
    case 0x0035: goto L0035;
    case 0x0039: goto L0039;
    case 0x003C: goto L003C;
    case 0x003F: goto L003F;
    case 0x0041: goto L0041;
    case 0x0044: goto L0044;
    case 0x0046: goto L0046;
    case 0x0047: goto L0047;
    case 0x0048: goto L0048;
    case 0x004B: goto L004B;
    case 0x004D: goto L004D;
    case 0x0051: goto L0051;
    case 0x0055: goto L0055;
    case 0x0056: goto L0056;
    case 0x0058: goto L0058;
    case 0x005C: goto L005C;
    case 0x005D: goto L005D;
    case 0x005E: goto L005E;
    case 0x0060: goto L0060;
    case 0x0063: goto L0063;
    case 0x0065: goto L0065;
    case 0x0068: goto L0068;
    case 0x006B: goto L006B;
    case 0x006E: goto L006E;
    case 0x0071: goto L0071;
    case 0x0076: goto L0076;
    case 0x0078: goto L0078;
    case 0x0079: goto L0079;
    case 0x007A: goto L007A;
    case 0x007B: goto L007B;
    case 0x007C: goto L007C;
    case 0x007D: goto L007D;
    case 0x007E: goto L007E;
    case 0x0082: goto L0082;
    case 0x0086: goto L0086;
    case 0x0089: goto L0089;
    case 0x008C: goto L008C;
    case 0x0091: goto L0091;
    case 0x0095: goto L0095;
    case 0x0097: goto L0097;
    case 0x009B: goto L009B;
    case 0x009D: goto L009D;
    case 0x00A2: goto L00A2;
    case 0x00A4: goto L00A4;
    case 0x00A8: goto L00A8;
    case 0x00AB: goto L00AB;
    case 0x00AE: goto L00AE;
    case 0x00B1: goto L00B1;
    case 0x00B4: goto L00B4;
    case 0x00B7: goto L00B7;
    case 0x00B9: goto L00B9;
    case 0x00BD: goto L00BD;
    case 0x00C1: goto L00C1;
    case 0x00C4: goto L00C4;
    case 0x00C9: goto L00C9;
    case 0x00CB: goto L00CB;
    case 0x00CF: goto L00CF;
    case 0x00D2: goto L00D2;
    case 0x00D4: goto L00D4;
    case 0x00D6: goto L00D6;
    case 0x00DA: goto L00DA;
    case 0x00DD: goto L00DD;
    case 0x00E2: goto L00E2;
    case 0x00E6: goto L00E6;
    case 0x00E9: goto L00E9;
    case 0x00EC: goto L00EC;
    case 0x00EE: goto L00EE;
    case 0x00F2: goto L00F2;
    case 0x00F6: goto L00F6;
    case 0x00F9: goto L00F9;
    case 0x00FE: goto L00FE;
    case 0x0102: goto L0102;
    case 0x0105: goto L0105;
    case 0x0107: goto L0107;
    case 0x0109: goto L0109;
    case 0x010B: goto L010B;
    case 0x010E: goto L010E;
    case 0x0113: goto L0113;
    case 0x0117: goto L0117;
    case 0x011A: goto L011A;
    case 0x011E: goto L011E;
    case 0x0120: goto L0120;
    case 0x0122: goto L0122;
    case 0x0126: goto L0126;
    case 0x0128: goto L0128;
    case 0x012E: goto L012E;
    case 0x0134: goto L0134;
    case 0x0135: goto L0135;
    case 0x0139: goto L0139;
    case 0x013D: goto L013D;
    case 0x0140: goto L0140;
    case 0x0142: goto L0142;
    case 0x0146: goto L0146;
    case 0x014A: goto L014A;
    case 0x014D: goto L014D;
    case 0x014F: goto L014F;
    case 0x0152: goto L0152;
    case 0x0154: goto L0154;
    case 0x0157: goto L0157;
    case 0x0159: goto L0159;
    case 0x015A: goto L015A;
    case 0x015C: goto L015C;
    case 0x015F: goto L015F;
    case 0x0161: goto L0161;
    case 0x0164: goto L0164;
    case 0x0166: goto L0166;
    case 0x0167: goto L0167;
    case 0x0169: goto L0169;
    case 0x016B: goto L016B;
    case 0x016E: goto L016E;
    case 0x0171: goto L0171;
    case 0x0173: goto L0173;
    case 0x0176: goto L0176;
    case 0x0177: goto L0177;
    case 0x017A: goto L017A;
    case 0x017C: goto L017C;
    case 0x017F: goto L017F;
    case 0x0181: goto L0181;
    case 0x0184: goto L0184;
    case 0x0186: goto L0186;
    case 0x018C: goto L018C;
    case 0x0192: goto L0192;
    case 0x0193: goto L0193;
    case 0x0194: goto L0194;
    case 0x0197: goto L0197;
    case 0x0199: goto L0199;
    case 0x019C: goto L019C;
    case 0x019E: goto L019E;
    case 0x01A2: goto L01A2;
    case 0x01A4: goto L01A4;
    case 0x01A7: goto L01A7;
    case 0x01AC: goto L01AC;
    case 0x01B0: goto L01B0;
    case 0x01B3: goto L01B3;
    case 0x01B5: goto L01B5;
    case 0x01B7: goto L01B7;
    case 0x01BA: goto L01BA;
    case 0x01BD: goto L01BD;
    case 0x01C1: goto L01C1;
    case 0x01C4: goto L01C4;
    case 0x01C6: goto L01C6;
    case 0x01CA: goto L01CA;
    case 0x01CE: goto L01CE;
    case 0x01D1: goto L01D1;
    case 0x01D6: goto L01D6;
    case 0x01DA: goto L01DA;
    case 0x01DD: goto L01DD;
    case 0x01E1: goto L01E1;
    case 0x01E4: goto L01E4;
    case 0x01E9: goto L01E9;
    case 0x01ED: goto L01ED;
    case 0x01F0: goto L01F0;
    case 0x01F3: goto L01F3;
    case 0x01F5: goto L01F5;
    case 0x01F8: goto L01F8;
    case 0x01FA: goto L01FA;
    case 0x01FD: goto L01FD;
    case 0x0202: goto L0202;
    case 0x0206: goto L0206;
    case 0x0209: goto L0209;
    case 0x020B: goto L020B;
    case 0x020D: goto L020D;
    case 0x0211: goto L0211;
    case 0x0214: goto L0214;
    case 0x0218: goto L0218;
    case 0x021B: goto L021B;
    case 0x021D: goto L021D;
    case 0x0220: goto L0220;
    case 0x0223: goto L0223;
    case 0x0225: goto L0225;
    case 0x0228: goto L0228;
    case 0x022A: goto L022A;
    case 0x022B: goto L022B;
    case 0x022D: goto L022D;
    case 0x0230: goto L0230;
    case 0x0232: goto L0232;
    case 0x0235: goto L0235;
    case 0x0237: goto L0237;
    case 0x0238: goto L0238;
    case 0x023A: goto L023A;
    case 0x023C: goto L023C;
    case 0x023F: goto L023F;
    case 0x0241: goto L0241;
    case 0x0243: goto L0243;
    case 0x0246: goto L0246;
    case 0x0248: goto L0248;
    case 0x024C: goto L024C;
    case 0x0250: goto L0250;
    case 0x0252: goto L0252;
    case 0x0254: goto L0254;
    case 0x0256: goto L0256;
    case 0x0258: goto L0258;
    case 0x025A: goto L025A;
    case 0x025C: goto L025C;
    case 0x025E: goto L025E;
    case 0x0260: goto L0260;
    case 0x0263: goto L0263;
    case 0x0265: goto L0265;
    case 0x0268: goto L0268;
    case 0x026B: goto L026B;
    case 0x026F: goto L026F;
    case 0x0273: goto L0273;
    case 0x0275: goto L0275;
    case 0x0277: goto L0277;
    case 0x027A: goto L027A;
    case 0x027C: goto L027C;
    case 0x027F: goto L027F;
    case 0x0281: goto L0281;
    case 0x0282: goto L0282;
    case 0x0284: goto L0284;
    case 0x0287: goto L0287;
    case 0x0289: goto L0289;
    case 0x028C: goto L028C;
    case 0x028E: goto L028E;
    case 0x028F: goto L028F;
    case 0x0291: goto L0291;
    case 0x0293: goto L0293;
    case 0x0296: goto L0296;
    case 0x0298: goto L0298;
    case 0x029B: goto L029B;
    case 0x029D: goto L029D;
    case 0x02A1: goto L02A1;
    case 0x02A5: goto L02A5;
    case 0x02A7: goto L02A7;
    case 0x02A9: goto L02A9;
    case 0x02AB: goto L02AB;
    case 0x02AD: goto L02AD;
    case 0x02AF: goto L02AF;
    case 0x02B2: goto L02B2;
    case 0x02B4: goto L02B4;
    case 0x02B7: goto L02B7;
    case 0x02BA: goto L02BA;
    case 0x02BD: goto L02BD;
    case 0x02C0: goto L02C0;
    case 0x02C2: goto L02C2;
    case 0x02C4: goto L02C4;
    case 0x02C6: goto L02C6;
    case 0x02C8: goto L02C8;
    case 0x02CA: goto L02CA;
    case 0x02CD: goto L02CD;
    case 0x02CF: goto L02CF;
    case 0x02D2: goto L02D2;
    case 0x02D4: goto L02D4;
    case 0x02D6: goto L02D6;
    case 0x02D9: goto L02D9;
    case 0x02DA: goto L02DA;
    case 0x02DB: goto L02DB;
    case 0x02DC: goto L02DC;
    case 0x02DE: goto L02DE;
    case 0x02E0: goto L02E0;
    case 0x02E2: goto L02E2;
    case 0x02E7: goto L02E7;
    case 0x02E9: goto L02E9;
    case 0x02EB: goto L02EB;
    case 0x02EC: goto L02EC;
    case 0x02ED: goto L02ED;
    case 0x02EE: goto L02EE;
    case 0x02F0: goto L02F0;
    case 0x02F2: goto L02F2;
    case 0x02F6: goto L02F6;
    case 0x02FA: goto L02FA;
    case 0x02FC: goto L02FC;
    case 0x02FE: goto L02FE;
    case 0x0300: goto L0300;
    case 0x0302: goto L0302;
    case 0x0304: goto L0304;
    case 0x0306: goto L0306;
    case 0x0309: goto L0309;
    case 0x030C: goto L030C;
    case 0x030F: goto L030F;
    case 0x0313: goto L0313;
    case 0x0315: goto L0315;
    case 0x0317: goto L0317;
    case 0x031A: goto L031A;
    case 0x031C: goto L031C;
    case 0x031F: goto L031F;
    case 0x0323: goto L0323;
    case 0x0325: goto L0325;
    case 0x0327: goto L0327;
    case 0x0329: goto L0329;
    case 0x032C: goto L032C;
    case 0x032E: goto L032E;
    case 0x0330: goto L0330;
    case 0x0333: goto L0333;
    case 0x0335: goto L0335;
    case 0x0337: goto L0337;
    case 0x033A: goto L033A;
    case 0x033B: goto L033B;
    case 0x033C: goto L033C;
    case 0x033D: goto L033D;
    case 0x033F: goto L033F;
    case 0x0341: goto L0341;
    case 0x0343: goto L0343;
    case 0x0348: goto L0348;
    case 0x034A: goto L034A;
    case 0x034C: goto L034C;
    case 0x034D: goto L034D;
    case 0x034E: goto L034E;
    case 0x034F: goto L034F;
    case 0x0351: goto L0351;
    case 0x0353: goto L0353;
    case 0x0357: goto L0357;
    case 0x035B: goto L035B;
    case 0x035D: goto L035D;
    case 0x035F: goto L035F;
    case 0x0361: goto L0361;
    case 0x0363: goto L0363;
    case 0x0365: goto L0365;
    case 0x0367: goto L0367;
    case 0x036A: goto L036A;
    case 0x036D: goto L036D;
    case 0x0370: goto L0370;
    case 0x0374: goto L0374;
    case 0x0376: goto L0376;
    case 0x0378: goto L0378;
    case 0x037B: goto L037B;
    case 0x037D: goto L037D;
    case 0x0380: goto L0380;
    case 0x0384: goto L0384;
    case 0x0386: goto L0386;
    case 0x0388: goto L0388;
    case 0x038A: goto L038A;
    case 0x038D: goto L038D;
    case 0x038F: goto L038F;
    case 0x0391: goto L0391;
    case 0x0394: goto L0394;
    case 0x0396: goto L0396;
    case 0x0398: goto L0398;
    case 0x039B: goto L039B;
    case 0x039C: goto L039C;
    case 0x039D: goto L039D;
    case 0x039E: goto L039E;
    case 0x03A0: goto L03A0;
    case 0x03A2: goto L03A2;
    case 0x03A4: goto L03A4;
    case 0x03A9: goto L03A9;
    case 0x03AB: goto L03AB;
    case 0x03AD: goto L03AD;
    case 0x03AE: goto L03AE;
    case 0x03AF: goto L03AF;
    case 0x03B0: goto L03B0;
    case 0x03B2: goto L03B2;
    case 0x03B4: goto L03B4;
    case 0x03B8: goto L03B8;
    case 0x03BC: goto L03BC;
    case 0x03BE: goto L03BE;
    case 0x03C0: goto L03C0;
    case 0x03C2: goto L03C2;
    case 0x03C4: goto L03C4;
    case 0x03C6: goto L03C6;
    case 0x03C8: goto L03C8;
    case 0x03CB: goto L03CB;
    case 0x03CE: goto L03CE;
    case 0x03D1: goto L03D1;
    case 0x03D5: goto L03D5;
    case 0x03D7: goto L03D7;
    case 0x03D9: goto L03D9;
    case 0x03DC: goto L03DC;
    case 0x03DE: goto L03DE;
    case 0x03E1: goto L03E1;
    case 0x03E3: goto L03E3;
    case 0x03E7: goto L03E7;
    case 0x03EA: goto L03EA;
    case 0x03ED: goto L03ED;
    case 0x03F0: goto L03F0;
    case 0x03F5: goto L03F5;
    case 0x03F7: goto L03F7;
    case 0x03F9: goto L03F9;
    case 0x03FD: goto L03FD;
    case 0x0400: goto L0400;
    case 0x0402: goto L0402;
    case 0x0404: goto L0404;
    case 0x0406: goto L0406;
    case 0x0408: goto L0408;
    case 0x040B: goto L040B;
    case 0x040F: goto L040F;
    case 0x0411: goto L0411;
    case 0x0413: goto L0413;
    case 0x0415: goto L0415;
    case 0x0417: goto L0417;
    case 0x041A: goto L041A;
    case 0x041C: goto L041C;
    case 0x041F: goto L041F;
    case 0x0421: goto L0421;
    case 0x0425: goto L0425;
    case 0x0428: goto L0428;
    case 0x042B: goto L042B;
    case 0x042E: goto L042E;
    case 0x0433: goto L0433;
    case 0x0435: goto L0435;
    case 0x0437: goto L0437;
    case 0x043B: goto L043B;
    case 0x043E: goto L043E;
    case 0x0440: goto L0440;
    case 0x0442: goto L0442;
    case 0x0444: goto L0444;
    case 0x0446: goto L0446;
    case 0x0448: goto L0448;
    case 0x044A: goto L044A;
    case 0x044C: goto L044C;
    case 0x044F: goto L044F;
    case 0x0451: goto L0451;
    case 0x0455: goto L0455;
    case 0x0459: goto L0459;
    case 0x045B: goto L045B;
    case 0x045D: goto L045D;
    case 0x045F: goto L045F;
    case 0x0462: goto L0462;
    case 0x0464: goto L0464;
    case 0x0466: goto L0466;
    case 0x0469: goto L0469;
    case 0x046C: goto L046C;
    case 0x046E: goto L046E;
    case 0x046F: goto L046F;
    case 0x0470: goto L0470;
    case 0x0473: goto L0473;
    case 0x0475: goto L0475;
    case 0x0479: goto L0479;
    case 0x047E: goto L047E;
    case 0x0482: goto L0482;
    case 0x0485: goto L0485;
    case 0x0486: goto L0486;
    case 0x0487: goto L0487;
    case 0x048A: goto L048A;
    case 0x048C: goto L048C;
    case 0x048E: goto L048E;
    case 0x0491: goto L0491;
    case 0x0493: goto L0493;
    case 0x0494: goto L0494;
    case 0x0496: goto L0496;
    case 0x049A: goto L049A;
    case 0x049C: goto L049C;
    case 0x049E: goto L049E;
    case 0x04A2: goto L04A2;
    case 0x04A4: goto L04A4;
    case 0x04A8: goto L04A8;
    case 0x04AA: goto L04AA;
    case 0x04AD: goto L04AD;
    case 0x04AE: goto L04AE;
    case 0x04AF: goto L04AF;
    case 0x04B0: goto L04B0;
    case 0x04B3: goto L04B3;
    case 0x04B5: goto L04B5;
    case 0x04B8: goto L04B8;
    case 0x04BA: goto L04BA;
    case 0x04BE: goto L04BE;
    case 0x04C2: goto L04C2;
    case 0x04C5: goto L04C5;
    case 0x04CA: goto L04CA;
    case 0x04CE: goto L04CE;
    case 0x04D0: goto L04D0;
    case 0x04D2: goto L04D2;
    case 0x04D6: goto L04D6;
    case 0x04D8: goto L04D8;
    case 0x04DB: goto L04DB;
    case 0x04DD: goto L04DD;
    case 0x04E1: goto L04E1;
    case 0x04E3: goto L04E3;
    case 0x04E6: goto L04E6;
    case 0x04EB: goto L04EB;
    case 0x04EF: goto L04EF;
    case 0x04F2: goto L04F2;
    case 0x04F4: goto L04F4;
    case 0x04F6: goto L04F6;
    case 0x04F9: goto L04F9;
    case 0x04FB: goto L04FB;
    case 0x04FE: goto L04FE;
    case 0x0503: goto L0503;
    case 0x0507: goto L0507;
    case 0x050B: goto L050B;
    case 0x050E: goto L050E;
    case 0x0511: goto L0511;
    case 0x0516: goto L0516;
    case 0x051A: goto L051A;
    case 0x051C: goto L051C;
    case 0x0520: goto L0520;
    case 0x0522: goto L0522;
    case 0x0526: goto L0526;
    case 0x0529: goto L0529;
    case 0x052C: goto L052C;
    case 0x052E: goto L052E;
    case 0x052F: goto L052F;
    case 0x0531: goto L0531;
    case 0x0533: goto L0533;
    case 0x0535: goto L0535;
    case 0x0537: goto L0537;
    case 0x0539: goto L0539;
    case 0x053B: goto L053B;
    case 0x053F: goto L053F;
    case 0x0542: goto L0542;
    case 0x0545: goto L0545;
    case 0x0548: goto L0548;
    case 0x054C: goto L054C;
    case 0x0550: goto L0550;
    case 0x0552: goto L0552;
    case 0x0556: goto L0556;
    case 0x0559: goto L0559;
    case 0x055E: goto L055E;
    case 0x0562: goto L0562;
    case 0x0565: goto L0565;
    case 0x056A: goto L056A;
    case 0x056E: goto L056E;
    case 0x0572: goto L0572;
    case 0x0575: goto L0575;
    case 0x0578: goto L0578;
    case 0x057C: goto L057C;
    case 0x057F: goto L057F;
    case 0x0581: goto L0581;
    case 0x0583: goto L0583;
    case 0x0586: goto L0586;
    case 0x0589: goto L0589;
    case 0x058C: goto L058C;
    case 0x058F: goto L058F;
    case 0x0593: goto L0593;
    case 0x0596: goto L0596;
    case 0x0598: goto L0598;
    case 0x059B: goto L059B;
    case 0x059F: goto L059F;
    case 0x05A1: goto L05A1;
    case 0x05A4: goto L05A4;
    case 0x05A7: goto L05A7;
    case 0x05A8: goto L05A8;
    case 0x05A9: goto L05A9;
    case 0x05AA: goto L05AA;
    case 0x05AC: goto L05AC;
    case 0x05AE: goto L05AE;
    case 0x05B0: goto L05B0;
    case 0x05B5: goto L05B5;
    case 0x05B7: goto L05B7;
    case 0x05B9: goto L05B9;
    case 0x05BA: goto L05BA;
    case 0x05BB: goto L05BB;
    case 0x05BC: goto L05BC;
    case 0x05BE: goto L05BE;
    case 0x05C1: goto L05C1;
    case 0x05C6: goto L05C6;
    case 0x05C8: goto L05C8;
    case 0x05CA: goto L05CA;
    case 0x05CD: goto L05CD;
    case 0x05CF: goto L05CF;
    case 0x05D0: goto L05D0;
    case 0x05D1: goto L05D1;
    case 0x05D4: goto L05D4;
    case 0x05D6: goto L05D6;
    case 0x05DA: goto L05DA;
    case 0x05DC: goto L05DC;
    case 0x05DF: goto L05DF;
    case 0x05E4: goto L05E4;
    case 0x05E5: goto L05E5;
    case 0x05E6: goto L05E6;
    case 0x05EA: goto L05EA;
    case 0x05ED: goto L05ED;
    case 0x05EF: goto L05EF;
    case 0x05F2: goto L05F2;
    case 0x05F4: goto L05F4;
    case 0x05F7: goto L05F7;
    case 0x05F9: goto L05F9;
    case 0x05FC: goto L05FC;
    case 0x05FE: goto L05FE;
    case 0x0602: goto L0602;
    case 0x0606: goto L0606;
    case 0x0608: goto L0608;
    case 0x060B: goto L060B;
    case 0x060F: goto L060F;
    case 0x0612: goto L0612;
    case 0x0613: goto L0613;
    case 0x0616: goto L0616;
    case 0x0617: goto L0617;
    case 0x061A: goto L061A;
    case 0x061B: goto L061B;
    case 0x061E: goto L061E;
    case 0x061F: goto L061F;
    case 0x0622: goto L0622;
    case 0x0623: goto L0623;
    case 0x0626: goto L0626;
    case 0x0627: goto L0627;
    case 0x062A: goto L062A;
    case 0x062D: goto L062D;
    case 0x0630: goto L0630;
    case 0x0633: goto L0633;
    case 0x0636: goto L0636;
    case 0x0639: goto L0639;
    case 0x063C: goto L063C;
    case 0x063F: goto L063F;
    case 0x0642: goto L0642;
    case 0x0643: goto L0643;
    case 0x0646: goto L0646;
    case 0x0647: goto L0647;
    case 0x064A: goto L064A;
    case 0x064B: goto L064B;
    case 0x064E: goto L064E;
    case 0x064F: goto L064F;
    case 0x0652: goto L0652;
    case 0x0653: goto L0653;
    case 0x0656: goto L0656;
    case 0x0657: goto L0657;
    case 0x065A: goto L065A;
    case 0x065F: goto L065F;
    case 0x0661: goto L0661;
    case 0x0666: goto L0666;
    case 0x0668: goto L0668;
    case 0x066B: goto L066B;
    case 0x066E: goto L066E;
    case 0x066F: goto L066F;
    case 0x0672: goto L0672;
    case 0x0673: goto L0673;
    case 0x0676: goto L0676;
    case 0x0677: goto L0677;
    case 0x067A: goto L067A;
    case 0x067B: goto L067B;
    case 0x067E: goto L067E;
    case 0x067F: goto L067F;
    case 0x0682: goto L0682;
    case 0x0683: goto L0683;
    case 0x0686: goto L0686;
    case 0x0688: goto L0688;
    case 0x068C: goto L068C;
    case 0x0690: goto L0690;
    case 0x0693: goto L0693;
    case 0x0698: goto L0698;
    case 0x069C: goto L069C;
    case 0x069F: goto L069F;
    case 0x06A3: goto L06A3;
    case 0x06A6: goto L06A6;
    case 0x06AB: goto L06AB;
    case 0x06AD: goto L06AD;
    case 0x06AF: goto L06AF;
    case 0x06B1: goto L06B1;
    case 0x06B4: goto L06B4;
    case 0x06B9: goto L06B9;
    case 0x06BD: goto L06BD;
    case 0x06C0: goto L06C0;
    case 0x06C3: goto L06C3;
    case 0x06C6: goto L06C6;
    case 0x06CA: goto L06CA;
    case 0x06CE: goto L06CE;
    case 0x06D0: goto L06D0;
    case 0x06D2: goto L06D2;
    case 0x06D5: goto L06D5;
    case 0x06DA: goto L06DA;
    case 0x06DE: goto L06DE;
    case 0x06E1: goto L06E1;
    case 0x06E4: goto L06E4;
    case 0x06E7: goto L06E7;
    case 0x06EA: goto L06EA;
    case 0x06ED: goto L06ED;
    case 0x06F0: goto L06F0;
    case 0x06F3: goto L06F3;
    case 0x06F6: goto L06F6;
    case 0x06F9: goto L06F9;
    case 0x06FF: goto L06FF;
    case 0x0705: goto L0705;
    case 0x070B: goto L070B;
    case 0x0711: goto L0711;
    case 0x0717: goto L0717;
    case 0x071D: goto L071D;
    case 0x0722: goto L0722;
    case 0x0727: goto L0727;
    case 0x0729: goto L0729;
    case 0x072B: goto L072B;
    case 0x072F: goto L072F;
    case 0x0732: goto L0732;
    case 0x0734: goto L0734;
    case 0x0737: goto L0737;
    case 0x0739: goto L0739;
    case 0x073B: goto L073B;
    case 0x073D: goto L073D;
    case 0x073E: goto L073E;
    case 0x073F: goto L073F;
    case 0x0742: goto L0742;
    case 0x0743: goto L0743;
    case 0x0744: goto L0744;
    case 0x0745: goto L0745;
    case 0x0747: goto L0747;
    case 0x0749: goto L0749;
    case 0x074B: goto L074B;
    case 0x0750: goto L0750;
    case 0x0752: goto L0752;
    case 0x0754: goto L0754;
    case 0x0755: goto L0755;
    case 0x0756: goto L0756;
    case 0x0757: goto L0757;
    case 0x0758: goto L0758;
    case 0x0759: goto L0759;
    case 0x075B: goto L075B;
    case 0x075D: goto L075D;
    case 0x0761: goto L0761;
    case 0x0765: goto L0765;
    case 0x076B: goto L076B;
    case 0x076E: goto L076E;
    case 0x0772: goto L0772;
    case 0x0776: goto L0776;
    case 0x0779: goto L0779;
    case 0x077B: goto L077B;
    case 0x077D: goto L077D;
    case 0x0781: goto L0781;
    case 0x0784: goto L0784;
    case 0x0786: goto L0786;
    case 0x0789: goto L0789;
    case 0x078C: goto L078C;
    case 0x078E: goto L078E;
    case 0x0792: goto L0792;
    case 0x0796: goto L0796;
    case 0x0799: goto L0799;
    case 0x079B: goto L079B;
    case 0x079D: goto L079D;
    case 0x07A0: goto L07A0;
    case 0x07A3: goto L07A3;
    case 0x07A4: goto L07A4;
    case 0x07A5: goto L07A5;
    case 0x07A6: goto L07A6;
    case 0x07A8: goto L07A8;
    case 0x07AA: goto L07AA;
    case 0x07AC: goto L07AC;
    case 0x07B1: goto L07B1;
    case 0x07B3: goto L07B3;
    case 0x07B5: goto L07B5;
    case 0x07B6: goto L07B6;
    case 0x07B7: goto L07B7;
    case 0x07B8: goto L07B8;
    case 0x07BA: goto L07BA;
    case 0x07BD: goto L07BD;
    case 0x07C2: goto L07C2;
    case 0x07C4: goto L07C4;
    case 0x07C6: goto L07C6;
    case 0x07C9: goto L07C9;
    case 0x07CB: goto L07CB;
    case 0x07CF: goto L07CF;
    case 0x07D3: goto L07D3;
    case 0x07D5: goto L07D5;
    case 0x07D8: goto L07D8;
    case 0x07DC: goto L07DC;
    case 0x07E1: goto L07E1;
    case 0x07E3: goto L07E3;
    case 0x07E7: goto L07E7;
    case 0x07EB: goto L07EB;
    case 0x07EE: goto L07EE;
    case 0x07F2: goto L07F2;
    case 0x07F4: goto L07F4;
    case 0x07F8: goto L07F8;
    case 0x07FA: goto L07FA;
    case 0x07FD: goto L07FD;
    case 0x0800: goto L0800;
    case 0x0803: goto L0803;
    case 0x0806: goto L0806;
    case 0x080C: goto L080C;
    case 0x0812: goto L0812;
    case 0x0816: goto L0816;
    case 0x0819: goto L0819;
    case 0x081D: goto L081D;
    case 0x081F: goto L081F;
    case 0x0823: goto L0823;
    case 0x0825: goto L0825;
    case 0x0828: goto L0828;
    case 0x082C: goto L082C;
    case 0x082F: goto L082F;
    case 0x0833: goto L0833;
    case 0x0835: goto L0835;
    case 0x0838: goto L0838;
    case 0x083A: goto L083A;
    case 0x083E: goto L083E;
    case 0x0840: goto L0840;
    case 0x0843: goto L0843;
    case 0x0848: goto L0848;
    case 0x084A: goto L084A;
    case 0x084D: goto L084D;
    case 0x0852: goto L0852;
    case 0x0854: goto L0854;
    case 0x0857: goto L0857;
    case 0x085A: goto L085A;
    case 0x085D: goto L085D;
    case 0x0860: goto L0860;
    case 0x0863: goto L0863;
    case 0x0867: goto L0867;
    case 0x086B: goto L086B;
    case 0x086E: goto L086E;
    case 0x0870: goto L0870;
    case 0x0874: goto L0874;
    case 0x0878: goto L0878;
    case 0x087B: goto L087B;
    case 0x087D: goto L087D;
    case 0x0880: goto L0880;
    case 0x0882: goto L0882;
    case 0x0885: goto L0885;
    case 0x0887: goto L0887;
    case 0x0888: goto L0888;
    case 0x088A: goto L088A;
    case 0x088D: goto L088D;
    case 0x088F: goto L088F;
    case 0x0892: goto L0892;
    case 0x0894: goto L0894;
    case 0x0895: goto L0895;
    case 0x0897: goto L0897;
    case 0x0899: goto L0899;
    case 0x089C: goto L089C;
    case 0x089E: goto L089E;
    case 0x08A0: goto L08A0;
    case 0x08A2: goto L08A2;
    case 0x08A4: goto L08A4;
    case 0x08A6: goto L08A6;
    case 0x08A9: goto L08A9;
    case 0x08AB: goto L08AB;
    case 0x08AF: goto L08AF;
    case 0x08B3: goto L08B3;
    case 0x08B5: goto L08B5;
    case 0x08B8: goto L08B8;
    case 0x08BC: goto L08BC;
    case 0x08BF: goto L08BF;
    case 0x08C2: goto L08C2;
    case 0x08C5: goto L08C5;
    case 0x08C8: goto L08C8;
    case 0x08CB: goto L08CB;
    case 0x08CE: goto L08CE;
    case 0x08D1: goto L08D1;
    case 0x08D4: goto L08D4;
    case 0x08D7: goto L08D7;
    case 0x08DA: goto L08DA;
    case 0x08DC: goto L08DC;
    case 0x08E0: goto L08E0;
    case 0x08E3: goto L08E3;
    case 0x08E6: goto L08E6;
    case 0x08E9: goto L08E9;
    case 0x08EE: goto L08EE;
    case 0x08F0: goto L08F0;
    case 0x08F2: goto L08F2;
    case 0x08F4: goto L08F4;
    case 0x08F7: goto L08F7;
    case 0x08FB: goto L08FB;
    case 0x0900: goto L0900;
    case 0x0902: goto L0902;
    case 0x0906: goto L0906;
    case 0x090A: goto L090A;
    case 0x090D: goto L090D;
    case 0x0911: goto L0911;
    case 0x0913: goto L0913;
    case 0x0917: goto L0917;
    case 0x0919: goto L0919;
    case 0x091C: goto L091C;
    case 0x091F: goto L091F;
    case 0x0922: goto L0922;
    case 0x0925: goto L0925;
    case 0x092B: goto L092B;
    case 0x0931: goto L0931;
    case 0x0934: goto L0934;
    case 0x0935: goto L0935;
    case 0x0938: goto L0938;
    case 0x0939: goto L0939;
    case 0x093C: goto L093C;
    case 0x093D: goto L093D;
    case 0x0940: goto L0940;
    case 0x0941: goto L0941;
    case 0x0944: goto L0944;
    case 0x0945: goto L0945;
    case 0x0948: goto L0948;
    case 0x0949: goto L0949;
    case 0x094C: goto L094C;
    case 0x094F: goto L094F;
    case 0x0952: goto L0952;
    case 0x0955: goto L0955;
    case 0x095A: goto L095A;
    case 0x095C: goto L095C;
    case 0x095E: goto L095E;
    case 0x0963: goto L0963;
    case 0x0965: goto L0965;
    case 0x0969: goto L0969;
    case 0x096D: goto L096D;
    case 0x0970: goto L0970;
    case 0x0974: goto L0974;
    case 0x0976: goto L0976;
    case 0x097A: goto L097A;
    case 0x097C: goto L097C;
    case 0x097F: goto L097F;
    case 0x0982: goto L0982;
    case 0x0985: goto L0985;
    case 0x0988: goto L0988;
    case 0x098E: goto L098E;
    case 0x0994: goto L0994;
    case 0x0998: goto L0998;
    case 0x099B: goto L099B;
    case 0x099F: goto L099F;
    case 0x09A1: goto L09A1;
    case 0x09A3: goto L09A3;
    case 0x09A7: goto L09A7;
    case 0x09A9: goto L09A9;
    case 0x09AC: goto L09AC;
    case 0x09AF: goto L09AF;
    case 0x09B2: goto L09B2;
    case 0x09B5: goto L09B5;
    case 0x09B8: goto L09B8;
    case 0x09BA: goto L09BA;
    case 0x09BC: goto L09BC;
    case 0x09BF: goto L09BF;
    case 0x09C1: goto L09C1;
    case 0x09C5: goto L09C5;
    case 0x09C9: goto L09C9;
    case 0x09CC: goto L09CC;
    case 0x09CE: goto L09CE;
    case 0x09D1: goto L09D1;
    case 0x09D5: goto L09D5;
    case 0x09D7: goto L09D7;
    case 0x09DA: goto L09DA;
    case 0x09DD: goto L09DD;
    case 0x09DE: goto L09DE;
    case 0x09DF: goto L09DF;
    case 0x09E0: goto L09E0;
    case 0x09E2: goto L09E2;
    case 0x09E4: goto L09E4;
    case 0x09E6: goto L09E6;
    case 0x09EB: goto L09EB;
    case 0x09ED: goto L09ED;
    case 0x09EF: goto L09EF;
    case 0x09F0: goto L09F0;
    case 0x09F1: goto L09F1;
    case 0x09F2: goto L09F2;
    case 0x09F5: goto L09F5;
    case 0x09FA: goto L09FA;
    case 0x09FC: goto L09FC;
    case 0x09FE: goto L09FE;
    case 0x0A00: goto L0A00;
    case 0x0A03: goto L0A03;
    case 0x0A05: goto L0A05;
    case 0x0A08: goto L0A08;
    case 0x0A09: goto L0A09;
    case 0x0A0C: goto L0A0C;
    case 0x0A0D: goto L0A0D;
    case 0x0A10: goto L0A10;
    case 0x0A11: goto L0A11;
    case 0x0A14: goto L0A14;
    case 0x0A15: goto L0A15;
    case 0x0A18: goto L0A18;
    case 0x0A19: goto L0A19;
    case 0x0A1C: goto L0A1C;
    case 0x0A1E: goto L0A1E;
    case 0x0A1F: goto L0A1F;
    case 0x0A22: goto L0A22;
    case 0x0A24: goto L0A24;
    case 0x0A25: goto L0A25;
    case 0x0A28: goto L0A28;
    case 0x0A2A: goto L0A2A;
    case 0x0A2E: goto L0A2E;
    case 0x0A30: goto L0A30;
    case 0x0A33: goto L0A33;
    case 0x0A37: goto L0A37;
    case 0x0A3A: goto L0A3A;
    case 0x0A3E: goto L0A3E;
    case 0x0A41: goto L0A41;
    case 0x0A43: goto L0A43;
    case 0x0A44: goto L0A44;
    case 0x0A45: goto L0A45;
    case 0x0A46: goto L0A46;
    case 0x0A49: goto L0A49;
    case 0x0A4B: goto L0A4B;
    case 0x0A4E: goto L0A4E;
    case 0x0A50: goto L0A50;
    case 0x0A54: goto L0A54;
    case 0x0A56: goto L0A56;
    case 0x0A5A: goto L0A5A;
    case 0x0A5C: goto L0A5C;
    case 0x0A5F: goto L0A5F;
    case 0x0A63: goto L0A63;
    case 0x0A67: goto L0A67;
    case 0x0A69: goto L0A69;
    case 0x0A6C: goto L0A6C;
    case 0x0A6E: goto L0A6E;
    case 0x0A71: goto L0A71;
    case 0x0A74: goto L0A74;
    case 0x0A76: goto L0A76;
    case 0x0A78: goto L0A78;
    case 0x0A7C: goto L0A7C;
    case 0x0A7E: goto L0A7E;
    case 0x0A81: goto L0A81;
    case 0x0A83: goto L0A83;
    case 0x0A85: goto L0A85;
    case 0x0A89: goto L0A89;
    case 0x0A8B: goto L0A8B;
    case 0x0A8F: goto L0A8F;
    case 0x0A92: goto L0A92;
    case 0x0A96: goto L0A96;
    case 0x0A98: goto L0A98;
    case 0x0A9A: goto L0A9A;
    case 0x0A9E: goto L0A9E;
    case 0x0AA1: goto L0AA1;
    case 0x0AA4: goto L0AA4;
    case 0x0AA8: goto L0AA8;
    case 0x0AAA: goto L0AAA;
    case 0x0AAC: goto L0AAC;
    case 0x0AB0: goto L0AB0;
    case 0x0AB2: goto L0AB2;
    case 0x0AB4: goto L0AB4;
    case 0x0AB6: goto L0AB6;
    case 0x0AB7: goto L0AB7;
    case 0x0AB8: goto L0AB8;
    case 0x0ABB: goto L0ABB;
    case 0x0ABC: goto L0ABC;
    case 0x0ABF: goto L0ABF;
    case 0x0AC0: goto L0AC0;
    case 0x0AC3: goto L0AC3;
    case 0x0AC4: goto L0AC4;
    case 0x0AC7: goto L0AC7;
    case 0x0AC8: goto L0AC8;
    case 0x0ACB: goto L0ACB;
    case 0x0ACC: goto L0ACC;
    case 0x0ACF: goto L0ACF;
    default: asm_bad_entry("UNPACK.ASM", entry);
    }
L0000: /* _unpack_chunks_far */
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
    /* 000A  mov	_upk_buf_seg,di */
    ww(pDS, 0x4E10, DI);
L000E:
    /* 000E  mov	_upk_limit_seg,di */
    ww(pDS, 0x4E0C, DI);
L0012:
    /* 0012  mov	_upk_buf_off,si */
    ww(pDS, 0x4E0E, SI);
L0016:
    /* 0016  mov	_upk_limit_off,si */
    ww(pDS, 0x4E0A, SI);
L001A:
    /* 001A  mov	es,di */
    SET_ES(DI);
L001C:
    /* 001C  mov	di,si */
    DI = SI;
L001E:
    /* 001E  mov	_upk_n_hi,bx */
    ww(pDS, 0x4E14, BX);
L0022:
    /* 0022  mov	_upk_inlen_hi,bx */
    ww(pDS, 0x4E2A, BX);
L0026:
    /* 0026  mov	_upk_n_lo,ax */
    ww(pDS, 0x4E12, AX);
L0029:
    /* 0029  mov	_upk_inlen_lo,ax */
    ww(pDS, 0x4E28, AX);
L002C:
    /* 002C  mov	bx,dx */
    BX = DX;
L002E:
    /* 002E  mov	ax,cx */
    AX = CX;
L0030:
    /* 0030  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x0035)) != 0) return c;
L0035:
    /* 0035  mov	_upk_limit_seg,dx */
    ww(pDS, 0x4E0C, DX);
L0039:
    /* 0039  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L003C: /* uc_pass_loop */
    /* 003C  call	_upk_check_header */
    if ((c = asm_call(ASM_JMP(0x0C28, 0x0A09), 0x003F)) != 0) return c;
L003F:
    /* 003F  jae	short uc_header_ok */
    if (!CF) goto L0046;
L0041:
    /* 0041  mov	ax,UPK_ERR_HEADER */
    AX = 0x3;
L0044:
    /* 0044  jmp	short uc_exit */
    goto L0078;
L0046: /* uc_header_ok */
    /* 0046  push	si */
    push16(SI);
L0047:
    /* 0047  push	ds */
    push16(asm_ds);
L0048:
    /* 0048  mov	bp,DGROUP */
    BP = (uint16_t)(0x103B + PORT_LOAD_SEG);
L004B:
    /* 004B  mov	ds,bp */
    SET_DS(BP);
L004D:
    /* 004D  mov	si,_upk_type */
    SI = rw(pDS, 0x4E31);
L0051:
    /* 0051  and	si,UPK_TYPE_MASK */
    SI = (uint16_t)(SI & 0x7FFF);
L0055:
    /* 0055  dec	si */
    SI = (uint16_t)(SI - 1);
L0056:
    /* 0056  shl	si,1 */
    SI = (uint16_t)(SI << 1);
L0058:
    /* 0058  mov	bp,_upk_handlers[si] */
    BP = rw(pDS, SI + 0x4E37);
L005C:
    /* 005C  pop	ds */
    SET_DS(pop16());
L005D:
    /* 005D  pop	si */
    SI = pop16();
L005E:
    /* 005E  call	bp */
    if ((c = asm_call(ASM_JMP(0x0C28, BP), 0x0060)) != 0) return c;
L0060:
    /* 0060  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0063:
    /* 0063  mov	ds,ax */
    SET_DS(AX);
L0065:
    /* 0065  mov	ax,_upk_outlen_hi */
    AX = rw(pDS, 0x4E35);
L0068:
    /* 0068  mov	_upk_inlen_hi,ax */
    ww(pDS, 0x4E2A, AX);
L006B:
    /* 006B  mov	ax,_upk_outlen_lo */
    AX = rw(pDS, 0x4E33);
L006E:
    /* 006E  mov	_upk_inlen_lo,ax */
    ww(pDS, 0x4E28, AX);
L0071:
    /* 0071  cmp	_upk_type,0 */
    sub16(rw(pDS, 0x4E31), 0x0, 0);
L0076:
    /* 0076  jg	uc_pass_loop */
    if (!ZF && SF == OF) goto L003C;
L0078: /* uc_exit */
    /* 0078  pop	es */
    SET_ES(pop16());
L0079:
    /* 0079  pop	ds */
    SET_DS(pop16());
L007A:
    /* 007A  pop	bp */
    BP = pop16();
L007B:
    /* 007B  pop	si */
    SI = pop16();
L007C:
    /* 007C  pop	di */
    DI = pop16();
L007D:
    /* 007D  ret */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L007E: /* _upk_move_to_top, mt_entry */
    /* 007E  mov	dx,_upk_size_hi */
    DX = rw(pDS, 0x4E26);
L0082:
    /* 0082  mov	_upk_n_hi,dx */
    ww(pDS, 0x4E14, DX);
L0086:
    /* 0086  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L0089:
    /* 0089  mov	_upk_n_lo,ax */
    ww(pDS, 0x4E12, AX);
L008C:
    /* 008C  and	byte ptr _upk_n_lo,0F0h */
    wb(pDS, 0x4E12, (uint8_t)(rb(pDS, 0x4E12) & 0xF0));
L0091:
    /* 0091  cmp	dx,_upk_n_hi */
    sub16(DX, rw(pDS, 0x4E14), 0);
L0095:
    /* 0095  jne	short mt_round_up */
    if (!ZF) goto L009D;
L0097:
    /* 0097  cmp	ax,_upk_n_lo */
    sub16(AX, rw(pDS, 0x4E12), 0);
L009B:
    /* 009B  je	short mt_rounded */
    if (ZF) goto L00A8;
L009D: /* mt_round_up */
    /* 009D  add	_upk_n_lo,16 */
    ww(pDS, 0x4E12, add16(rw(pDS, 0x4E12), 0x10, 0));
L00A2:
    /* 00A2  jae	short mt_rounded */
    if (!CF) goto L00A8;
L00A4:
    /* 00A4  inc	_upk_n_hi */
    ww(pDS, 0x4E14, (uint16_t)(rw(pDS, 0x4E14) + 1));
L00A8: /* mt_rounded */
    /* 00A8  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L00AB:
    /* 00AB  mov	_upk_tmp_hi,ax */
    ww(pDS, 0x4E18, AX);
L00AE:
    /* 00AE  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L00B1:
    /* 00B1  mov	_upk_tmp_lo,ax */
    ww(pDS, 0x4E16, AX);
L00B4:
    /* 00B4  mov	ax,_upk_tmp_hi */
    AX = rw(pDS, 0x4E18);
L00B7:
    /* 00B7  mov	es,ax */
    SET_ES(AX);
L00B9:
    /* 00B9  mov	di,_upk_tmp_lo */
    DI = rw(pDS, 0x4E16);
L00BD:
    /* 00BD  mov	bx,_upk_n_hi */
    BX = rw(pDS, 0x4E14);
L00C1:
    /* 00C1  mov	ax,_upk_n_lo */
    AX = rw(pDS, 0x4E12);
L00C4:
    /* 00C4  call	far ptr _farptr_sub_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0045), 0x0C28 + PORT_LOAD_SEG, 0x00C9)) != 0) return c;
L00C9:
    /* 00C9  and	al,0FEh */
    AL = (uint8_t)(AL & 0xFE);
L00CB:
    /* 00CB  mov	_upk_src_seg,dx */
    ww(pDS, 0x4E08, DX);
L00CF:
    /* 00CF  mov	_upk_src_off,ax */
    ww(pDS, 0x4E06, AX);
L00D2:
    /* 00D2  mov	es,dx */
    SET_ES(DX);
L00D4:
    /* 00D4  mov	di,ax */
    DI = AX;
L00D6:
    /* 00D6  mov	bx,_upk_n_hi */
    BX = rw(pDS, 0x4E14);
L00DA:
    /* 00DA  mov	ax,_upk_n_lo */
    AX = rw(pDS, 0x4E12);
L00DD:
    /* 00DD  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x00E2)) != 0) return c;
L00E2:
    /* 00E2  mov	_upk_ptr_b_seg,dx */
    ww(pDS, 0x4DFC, DX);
L00E6:
    /* 00E6  mov	_upk_ptr_b_off,ax */
    ww(pDS, 0x4DFA, AX);
L00E9:
    /* 00E9  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L00EC:
    /* 00EC  mov	es,ax */
    SET_ES(AX);
L00EE:
    /* 00EE  mov	di,_upk_buf_off */
    DI = rw(pDS, 0x4E0E);
L00F2:
    /* 00F2  mov	bx,_upk_n_hi */
    BX = rw(pDS, 0x4E14);
L00F6:
    /* 00F6  mov	ax,_upk_n_lo */
    AX = rw(pDS, 0x4E12);
L00F9:
    /* 00F9  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x00FE)) != 0) return c;
L00FE:
    /* 00FE  mov	_upk_ptr_a_seg,dx */
    ww(pDS, 0x4DF8, DX);
L0102:
    /* 0102  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L0105:
    /* 0105  mov	es,dx */
    SET_ES(DX);
L0107:
    /* 0107  mov	di,ax */
    DI = AX;
L0109:
    /* 0109  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L010B:
    /* 010B  mov	ax,10h */
    AX = 0x10;
L010E:
    /* 010E  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x0113)) != 0) return c;
L0113:
    /* 0113  mov	_upk_ptr_c_seg,dx */
    ww(pDS, 0x4E00, DX);
L0117:
    /* 0117  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L011A:
    /* 011A  cmp	dx,_upk_ptr_b_seg */
    sub16(DX, rw(pDS, 0x4DFC), 0);
L011E:
    /* 011E  jb	short mt_copy_setup */
    if (CF) goto L0135;
L0120:
    /* 0120  jne	short mt_no_room */
    if (!ZF) goto L0128;
L0122:
    /* 0122  cmp	ax,_upk_ptr_b_off */
    sub16(AX, rw(pDS, 0x4DFA), 0);
L0126:
    /* 0126  jbe	short mt_copy_setup */
    if (CF || ZF) goto L0135;
L0128: /* mt_no_room */
    /* 0128  mov	_upk_n_hi,0 */
    ww(pDS, 0x4E14, 0x0);
L012E:
    /* 012E  mov	_upk_n_lo,2 */
    ww(pDS, 0x4E12, 0x2);
L0134:
    /* 0134  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0135: /* mt_copy_setup */
    /* 0135  mov	cx,_upk_n_hi */
    CX = rw(pDS, 0x4E14);
L0139:
    /* 0139  mov	bx,_upk_n_lo */
    BX = rw(pDS, 0x4E12);
L013D:
    /* 013D  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L0140:
    /* 0140  mov	es,ax */
    SET_ES(AX);
L0142:
    /* 0142  mov	di,_upk_ptr_b_off */
    DI = rw(pDS, 0x4DFA);
L0146:
    /* 0146  mov	si,_upk_ptr_a_off */
    SI = rw(pDS, 0x4DF6);
L014A:
    /* 014A  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L014D:
    /* 014D  mov	ds,ax */
    SET_DS(AX);
L014F: /* mt_copy_loop */
    /* 014F  sub	si,2 */
    SI = sub16(SI, 0x2, 0);
L0152:
    /* 0152  jae	short mt_src_stepped */
    if (!CF) goto L015C;
L0154:
    /* 0154  add	si,16 */
    SI = (uint16_t)(SI + 0x10);
L0157:
    /* 0157  mov	ax,ds */
    AX = asm_ds;
L0159:
    /* 0159  dec	ax */
    AX = (uint16_t)(AX - 1);
L015A:
    /* 015A  mov	ds,ax */
    SET_DS(AX);
L015C: /* mt_src_stepped */
    /* 015C  sub	di,2 */
    DI = sub16(DI, 0x2, 0);
L015F:
    /* 015F  jae	short mt_copy_word */
    if (!CF) goto L0169;
L0161:
    /* 0161  add	di,16 */
    DI = (uint16_t)(DI + 0x10);
L0164:
    /* 0164  mov	ax,es */
    AX = asm_es;
L0166:
    /* 0166  dec	ax */
    AX = (uint16_t)(AX - 1);
L0167:
    /* 0167  mov	es,ax */
    SET_ES(AX);
L0169: /* mt_copy_word */
    /* 0169  mov	ax,[si] */
    AX = rw(pDS, SI);
L016B:
    /* 016B  mov	es:[di],ax */
    ww(pES, DI, AX);
L016E:
    /* 016E  sub	bx,2 */
    BX = sub16(BX, 0x2, 0);
L0171:
    /* 0171  jae	short mt_count_test */
    if (!CF) goto L0177;
L0173:
    /* 0173  add	bx,16 */
    BX = (uint16_t)(BX + 0x10);
L0176:
    /* 0176  dec	cx */
    CX = (uint16_t)(CX - 1);
L0177: /* mt_count_test */
    /* 0177  cmp	cx,0 */
    sub16(CX, 0x0, 0);
L017A:
    /* 017A  jne	mt_copy_loop */
    if (!ZF) goto L014F;
L017C:
    /* 017C  cmp	bx,0 */
    sub16(BX, 0x0, 0);
L017F:
    /* 017F  jne	mt_copy_loop */
    if (!ZF) goto L014F;
L0181:
    /* 0181  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0184:
    /* 0184  mov	ds,ax */
    SET_DS(AX);
L0186:
    /* 0186  mov	_upk_n_hi,0 */
    ww(pDS, 0x4E14, 0x0);
L018C:
    /* 018C  mov	_upk_n_lo,1 */
    ww(pDS, 0x4E12, 0x1);
L0192:
    /* 0192  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0193: /* _upk_type_nop */
    /* 0193  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0194: /* _upk_type4_rle */
    /* 0194  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0197:
    /* 0197  mov	ds,ax */
    SET_DS(AX);
L0199:
    /* 0199  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L019C:
    /* 019C  mov	es,ax */
    SET_ES(AX);
L019E:
    /* 019E  mov	di,_upk_buf_off */
    DI = rw(pDS, 0x4E0E);
L01A2:
    /* 01A2  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L01A4:
    /* 01A4  mov	ax,UPK_HEADER_SIZE */
    AX = 0xC;
L01A7:
    /* 01A7  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x01AC)) != 0) return c;
L01AC:
    /* 01AC  mov	_upk_src_seg,dx */
    ww(pDS, 0x4E08, DX);
L01B0:
    /* 01B0  mov	_upk_src_off,ax */
    ww(pDS, 0x4E06, AX);
L01B3:
    /* 01B3  mov	es,dx */
    SET_ES(DX);
L01B5:
    /* 01B5  mov	di,ax */
    DI = AX;
L01B7:
    /* 01B7  mov	al,es:[di] */
    AL = rb(pES, DI);
L01BA:
    /* 01BA  mov	byte ptr _upk_key,al */
    wb(pDS, 0x4E22, AL);
L01BD:
    /* 01BD  inc	_upk_src_off */
    ww(pDS, 0x4E06, (uint16_t)(rw(pDS, 0x4E06) + 1));
L01C1:
    /* 01C1  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L01C4:
    /* 01C4  mov	es,ax */
    SET_ES(AX);
L01C6:
    /* 01C6  mov	di,_upk_buf_off */
    DI = rw(pDS, 0x4E0E);
L01CA:
    /* 01CA  mov	bx,_upk_size_hi */
    BX = rw(pDS, 0x4E26);
L01CE:
    /* 01CE  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L01D1:
    /* 01D1  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x01D6)) != 0) return c;
L01D6:
    /* 01D6  mov	_upk_ptr_a_seg,dx */
    ww(pDS, 0x4DF8, DX);
L01DA:
    /* 01DA  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L01DD:
    /* 01DD  mov	bx,_upk_inlen_hi */
    BX = rw(pDS, 0x4E2A);
L01E1:
    /* 01E1  mov	ax,_upk_inlen_lo */
    AX = rw(pDS, 0x4E28);
L01E4:
    /* 01E4  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x01E9)) != 0) return c;
L01E9:
    /* 01E9  mov	_upk_ptr_b_seg,dx */
    ww(pDS, 0x4DFC, DX);
L01ED:
    /* 01ED  mov	_upk_ptr_b_off,ax */
    ww(pDS, 0x4DFA, AX);
L01F0:
    /* 01F0  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L01F3:
    /* 01F3  mov	es,ax */
    SET_ES(AX);
L01F5:
    /* 01F5  mov	di,offset DGROUP:_upk_tail_buf */
    DI = 0x4E97;
L01F8:
    /* 01F8  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L01FA:
    /* 01FA  mov	ax,UPK_TAIL_SIZE */
    AX = 0x400;
L01FD:
    /* 01FD  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x0202)) != 0) return c;
L0202:
    /* 0202  mov	_upk_srcend_seg,dx */
    ww(pDS, 0x4E04, DX);
L0206:
    /* 0206  mov	_upk_srcend_off,ax */
    ww(pDS, 0x4E02, AX);
L0209:
    /* 0209  mov	es,dx */
    SET_ES(DX);
L020B:
    /* 020B  mov	di,ax */
    DI = AX;
L020D:
    /* 020D  mov	_upk_stop_seg,dx */
    ww(pDS, 0x4E2F, DX);
L0211:
    /* 0211  mov	_upk_stop_off,ax */
    ww(pDS, 0x4E2D, AX);
L0214:
    /* 0214  mov	si,_upk_ptr_b_off */
    SI = rw(pDS, 0x4DFA);
L0218:
    /* 0218  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L021B:
    /* 021B  mov	ds,ax */
    SET_DS(AX);
L021D:
    /* 021D  mov	cx,UPK_TAIL_SIZE */
    CX = 0x400;
L0220: /* rle_tail_loop */
    /* 0220  sub	si,1 */
    SI = sub16(SI, 0x1, 0);
L0223:
    /* 0223  jae	short rle_tail_src_ok */
    if (!CF) goto L022D;
L0225:
    /* 0225  add	si,16 */
    SI = (uint16_t)(SI + 0x10);
L0228:
    /* 0228  mov	ax,ds */
    AX = asm_ds;
L022A:
    /* 022A  dec	ax */
    AX = (uint16_t)(AX - 1);
L022B:
    /* 022B  mov	ds,ax */
    SET_DS(AX);
L022D: /* rle_tail_src_ok */
    /* 022D  sub	di,1 */
    DI = sub16(DI, 0x1, 0);
L0230:
    /* 0230  jae	short rle_tail_store */
    if (!CF) goto L023A;
L0232:
    /* 0232  add	di,16 */
    DI = (uint16_t)(DI + 0x10);
L0235:
    /* 0235  mov	ax,es */
    AX = asm_es;
L0237:
    /* 0237  dec	ax */
    AX = (uint16_t)(AX - 1);
L0238:
    /* 0238  mov	es,ax */
    SET_ES(AX);
L023A: /* rle_tail_store */
    /* 023A  mov	al,[si] */
    AL = rb(pDS, SI);
L023C:
    /* 023C  mov	es:[di],al */
    wb(pES, DI, AL);
L023F:
    /* 023F  mov	ax,ds */
    AX = asm_ds;
L0241:
    /* 0241  mov	bp,cx */
    BP = CX;
L0243:
    /* 0243  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0246:
    /* 0246  mov	ds,bx */
    SET_DS(BX);
L0248:
    /* 0248  mov	dx,_upk_src_seg */
    DX = rw(pDS, 0x4E08);
L024C:
    /* 024C  mov	cx,_upk_src_off */
    CX = rw(pDS, 0x4E06);
L0250:
    /* 0250  mov	ds,ax */
    SET_DS(AX);
L0252:
    /* 0252  cmp	ax,dx */
    sub16(AX, DX, 0);
L0254:
    /* 0254  jne	short rle_tail_next */
    if (!ZF) goto L025A;
L0256:
    /* 0256  cmp	si,cx */
    sub16(SI, CX, 0);
L0258:
    /* 0258  je	short rle_decode_start */
    if (ZF) goto L02AF;
L025A: /* rle_tail_next */
    /* 025A  mov	cx,bp */
    CX = BP;
L025C:
    /* 025C  loop	rle_tail_loop */
    if (--CX) goto L0220;
L025E:
    /* 025E  mov	bp,ds */
    BP = asm_ds;
L0260:
    /* 0260  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0263:
    /* 0263  mov	ds,ax */
    SET_DS(AX);
L0265:
    /* 0265  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L0268:
    /* 0268  mov	_upk_srcend_seg,ax */
    ww(pDS, 0x4E04, AX);
L026B:
    /* 026B  mov	di,_upk_ptr_a_off */
    DI = rw(pDS, 0x4DF6);
L026F:
    /* 026F  mov	_upk_srcend_off,di */
    ww(pDS, 0x4E02, DI);
L0273:
    /* 0273  mov	es,ax */
    SET_ES(AX);
L0275:
    /* 0275  mov	ds,bp */
    SET_DS(BP);
L0277: /* rle_body_loop */
    /* 0277  sub	si,1 */
    SI = sub16(SI, 0x1, 0);
L027A:
    /* 027A  jae	short rle_body_src_ok */
    if (!CF) goto L0284;
L027C:
    /* 027C  add	si,16 */
    SI = (uint16_t)(SI + 0x10);
L027F:
    /* 027F  mov	ax,ds */
    AX = asm_ds;
L0281:
    /* 0281  dec	ax */
    AX = (uint16_t)(AX - 1);
L0282:
    /* 0282  mov	ds,ax */
    SET_DS(AX);
L0284: /* rle_body_src_ok */
    /* 0284  sub	di,1 */
    DI = sub16(DI, 0x1, 0);
L0287:
    /* 0287  jae	short rle_body_store */
    if (!CF) goto L0291;
L0289:
    /* 0289  add	di,16 */
    DI = (uint16_t)(DI + 0x10);
L028C:
    /* 028C  mov	ax,es */
    AX = asm_es;
L028E:
    /* 028E  dec	ax */
    AX = (uint16_t)(AX - 1);
L028F:
    /* 028F  mov	es,ax */
    SET_ES(AX);
L0291: /* rle_body_store */
    /* 0291  mov	al,[si] */
    AL = rb(pDS, SI);
L0293:
    /* 0293  mov	es:[di],al */
    wb(pES, DI, AL);
L0296:
    /* 0296  mov	ax,ds */
    AX = asm_ds;
L0298:
    /* 0298  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L029B:
    /* 029B  mov	ds,bx */
    SET_DS(BX);
L029D:
    /* 029D  mov	dx,_upk_src_seg */
    DX = rw(pDS, 0x4E08);
L02A1:
    /* 02A1  mov	cx,_upk_src_off */
    CX = rw(pDS, 0x4E06);
L02A5:
    /* 02A5  mov	ds,ax */
    SET_DS(AX);
L02A7:
    /* 02A7  cmp	ax,dx */
    sub16(AX, DX, 0);
L02A9:
    /* 02A9  jne	rle_body_loop */
    if (!ZF) goto L0277;
L02AB:
    /* 02AB  cmp	si,cx */
    sub16(SI, CX, 0);
L02AD:
    /* 02AD  jne	rle_body_loop */
    if (!ZF) goto L0277;
L02AF: /* rle_decode_start */
    /* 02AF  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L02B2:
    /* 02B2  mov	ds,ax */
    SET_DS(AX);
L02B4:
    /* 02B4  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L02B7:
    /* 02B7  mov	_upk_ptr_c_seg,ax */
    ww(pDS, 0x4E00, AX);
L02BA:
    /* 02BA  mov	ax,_upk_buf_off */
    AX = rw(pDS, 0x4E0E);
L02BD:
    /* 02BD  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L02C0:
    /* 02C0  mov	ax,es */
    AX = asm_es;
L02C2:
    /* 02C2  mov	ds,ax */
    SET_DS(AX);
L02C4:
    /* 02C4  mov	si,di */
    SI = DI;
L02C6: /* rle_next_byte */
    /* 02C6  mov	al,[si] */
    AL = rb(pDS, SI);
L02C8:
    /* 02C8  mov	bp,ds */
    BP = asm_ds;
L02CA:
    /* 02CA  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L02CD:
    /* 02CD  mov	ds,bx */
    SET_DS(BX);
L02CF:
    /* 02CF  mov	byte ptr _upk_cur_byte,al */
    wb(pDS, 0x4E2C, AL);
L02D2:
    /* 02D2  mov	ds,bp */
    SET_DS(BP);
L02D4:
    /* 02D4  mov	bp,bx */
    BP = BX;
L02D6:
    /* 02D6  add	si,1 */
    SI = (uint16_t)(SI + 0x1);
L02D9:
    /* 02D9  push	di */
    push16(DI);
L02DA:
    /* 02DA  push	bp */
    push16(BP);
L02DB:
    /* 02DB  push	es */
    push16(asm_es);
L02DC:
    /* 02DC  mov	ax,ds */
    AX = asm_ds;
L02DE:
    /* 02DE  mov	es,ax */
    SET_ES(AX);
L02E0:
    /* 02E0  mov	di,si */
    DI = SI;
L02E2:
    /* 02E2  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x02E7)) != 0) return c;
L02E7:
    /* 02E7  mov	ds,dx */
    SET_DS(DX);
L02E9:
    /* 02E9  mov	si,ax */
    SI = AX;
L02EB:
    /* 02EB  pop	es */
    SET_ES(pop16());
L02EC:
    /* 02EC  pop	bp */
    BP = pop16();
L02ED:
    /* 02ED  pop	di */
    DI = pop16();
L02EE:
    /* 02EE  mov	bx,ds */
    BX = asm_ds;
L02F0:
    /* 02F0  mov	ds,bp */
    SET_DS(BP);
L02F2:
    /* 02F2  mov	dx,_upk_ptr_a_seg */
    DX = rw(pDS, 0x4DF8);
L02F6:
    /* 02F6  mov	cx,_upk_ptr_a_off */
    CX = rw(pDS, 0x4DF6);
L02FA:
    /* 02FA  mov	ds,bx */
    SET_DS(BX);
L02FC:
    /* 02FC  cmp	bx,dx */
    sub16(BX, DX, 0);
L02FE:
    /* 02FE  jne	short rle_test_escape */
    if (!ZF) goto L0315;
L0300:
    /* 0300  cmp	si,cx */
    sub16(SI, CX, 0);
L0302:
    /* 0302  jne	short rle_test_escape */
    if (!ZF) goto L0315;
L0304:
    /* 0304  mov	ds,bp */
    SET_DS(BP);
L0306:
    /* 0306  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0309:
    /* 0309  mov	_upk_srcend_seg,ax */
    ww(pDS, 0x4E04, AX);
L030C:
    /* 030C  mov	si,offset DGROUP:_upk_tail_buf */
    SI = 0x4E97;
L030F:
    /* 030F  mov	_upk_srcend_off,si */
    ww(pDS, 0x4E02, SI);
L0313:
    /* 0313  mov	ds,ax */
    SET_DS(AX);
L0315: /* rle_test_escape */
    /* 0315  mov	bp,ds */
    BP = asm_ds;
L0317:
    /* 0317  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L031A:
    /* 031A  mov	ds,bx */
    SET_DS(BX);
L031C:
    /* 031C  mov	al,byte ptr _upk_key */
    AL = rb(pDS, 0x4E22);
L031F:
    /* 031F  mov	ah,byte ptr _upk_cur_byte */
    AH = rb(pDS, 0x4E2C);
L0323:
    /* 0323  mov	ds,bp */
    SET_DS(BP);
L0325:
    /* 0325  cmp	al,ah */
    sub8(AL, AH, 0);
L0327:
    /* 0327  je $+5 */
    if (ZF) goto L032C;
L0329:
    /* 0329  jmp	rle_put_literal */
    goto L0415;
L032C: /* rle_read_value */
    /* 032C  mov	al,[si] */
    AL = rb(pDS, SI);
L032E:
    /* 032E  mov	ds,bx */
    SET_DS(BX);
L0330:
    /* 0330  mov	byte ptr _upk_aux_lo,al */
    wb(pDS, 0x4E1E, AL);
L0333:
    /* 0333  mov	ds,bp */
    SET_DS(BP);
L0335:
    /* 0335  mov	bp,bx */
    BP = BX;
L0337:
    /* 0337  add	si,1 */
    SI = (uint16_t)(SI + 0x1);
L033A:
    /* 033A  push	di */
    push16(DI);
L033B:
    /* 033B  push	bp */
    push16(BP);
L033C:
    /* 033C  push	es */
    push16(asm_es);
L033D:
    /* 033D  mov	ax,ds */
    AX = asm_ds;
L033F:
    /* 033F  mov	es,ax */
    SET_ES(AX);
L0341:
    /* 0341  mov	di,si */
    DI = SI;
L0343:
    /* 0343  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x0348)) != 0) return c;
L0348:
    /* 0348  mov	ds,dx */
    SET_DS(DX);
L034A:
    /* 034A  mov	si,ax */
    SI = AX;
L034C:
    /* 034C  pop	es */
    SET_ES(pop16());
L034D:
    /* 034D  pop	bp */
    BP = pop16();
L034E:
    /* 034E  pop	di */
    DI = pop16();
L034F:
    /* 034F  mov	bx,ds */
    BX = asm_ds;
L0351:
    /* 0351  mov	ds,bp */
    SET_DS(BP);
L0353:
    /* 0353  mov	dx,_upk_ptr_a_seg */
    DX = rw(pDS, 0x4DF8);
L0357:
    /* 0357  mov	cx,_upk_ptr_a_off */
    CX = rw(pDS, 0x4DF6);
L035B:
    /* 035B  mov	ds,bx */
    SET_DS(BX);
L035D:
    /* 035D  cmp	bx,dx */
    sub16(BX, DX, 0);
L035F:
    /* 035F  jne	short rle_test_literal */
    if (!ZF) goto L0376;
L0361:
    /* 0361  cmp	si,cx */
    sub16(SI, CX, 0);
L0363:
    /* 0363  jne	short rle_test_literal */
    if (!ZF) goto L0376;
L0365:
    /* 0365  mov	ds,bp */
    SET_DS(BP);
L0367:
    /* 0367  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L036A:
    /* 036A  mov	_upk_srcend_seg,ax */
    ww(pDS, 0x4E04, AX);
L036D:
    /* 036D  mov	si,offset DGROUP:_upk_tail_buf */
    SI = 0x4E97;
L0370:
    /* 0370  mov	_upk_srcend_off,si */
    ww(pDS, 0x4E02, SI);
L0374:
    /* 0374  mov	ds,ax */
    SET_DS(AX);
L0376: /* rle_test_literal */
    /* 0376  mov	bp,ds */
    BP = asm_ds;
L0378:
    /* 0378  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L037B:
    /* 037B  mov	ds,bx */
    SET_DS(BX);
L037D:
    /* 037D  mov	al,byte ptr _upk_key */
    AL = rb(pDS, 0x4E22);
L0380:
    /* 0380  mov	ah,byte ptr _upk_aux_lo */
    AH = rb(pDS, 0x4E1E);
L0384:
    /* 0384  mov	ds,bp */
    SET_DS(BP);
L0386:
    /* 0386  cmp	al,ah */
    sub8(AL, AH, 0);
L0388:
    /* 0388  jne $+5 */
    if (!ZF) goto L038D;
L038A:
    /* 038A  jmp	rle_put_literal */
    goto L0415;
L038D: /* rle_read_count */
    /* 038D  mov	al,[si] */
    AL = rb(pDS, SI);
L038F:
    /* 038F  mov	ds,bx */
    SET_DS(BX);
L0391:
    /* 0391  mov	byte ptr _upk_tmp_lo,al */
    wb(pDS, 0x4E16, AL);
L0394:
    /* 0394  mov	ds,bp */
    SET_DS(BP);
L0396:
    /* 0396  mov	bp,bx */
    BP = BX;
L0398:
    /* 0398  add	si,1 */
    SI = (uint16_t)(SI + 0x1);
L039B:
    /* 039B  push	di */
    push16(DI);
L039C:
    /* 039C  push	bp */
    push16(BP);
L039D:
    /* 039D  push	es */
    push16(asm_es);
L039E:
    /* 039E  mov	ax,ds */
    AX = asm_ds;
L03A0:
    /* 03A0  mov	es,ax */
    SET_ES(AX);
L03A2:
    /* 03A2  mov	di,si */
    DI = SI;
L03A4:
    /* 03A4  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x03A9)) != 0) return c;
L03A9:
    /* 03A9  mov	ds,dx */
    SET_DS(DX);
L03AB:
    /* 03AB  mov	si,ax */
    SI = AX;
L03AD:
    /* 03AD  pop	es */
    SET_ES(pop16());
L03AE:
    /* 03AE  pop	bp */
    BP = pop16();
L03AF:
    /* 03AF  pop	di */
    DI = pop16();
L03B0:
    /* 03B0  mov	bx,ds */
    BX = asm_ds;
L03B2:
    /* 03B2  mov	ds,bp */
    SET_DS(BP);
L03B4:
    /* 03B4  mov	dx,_upk_ptr_a_seg */
    DX = rw(pDS, 0x4DF8);
L03B8:
    /* 03B8  mov	cx,_upk_ptr_a_off */
    CX = rw(pDS, 0x4DF6);
L03BC:
    /* 03BC  mov	ds,bx */
    SET_DS(BX);
L03BE:
    /* 03BE  cmp	bx,dx */
    sub16(BX, DX, 0);
L03C0:
    /* 03C0  jne	short rle_run_loop */
    if (!ZF) goto L03D7;
L03C2:
    /* 03C2  cmp	si,cx */
    sub16(SI, CX, 0);
L03C4:
    /* 03C4  jne	short rle_run_loop */
    if (!ZF) goto L03D7;
L03C6:
    /* 03C6  mov	ds,bp */
    SET_DS(BP);
L03C8:
    /* 03C8  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L03CB:
    /* 03CB  mov	_upk_srcend_seg,ax */
    ww(pDS, 0x4E04, AX);
L03CE:
    /* 03CE  mov	si,offset DGROUP:_upk_tail_buf */
    SI = 0x4E97;
L03D1:
    /* 03D1  mov	_upk_srcend_off,si */
    ww(pDS, 0x4E02, SI);
L03D5:
    /* 03D5  mov	ds,ax */
    SET_DS(AX);
L03D7: /* rle_run_loop */
    /* 03D7  mov	bp,ds */
    BP = asm_ds;
L03D9:
    /* 03D9  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L03DC:
    /* 03DC  mov	ds,bx */
    SET_DS(BX);
L03DE:
    /* 03DE  mov	ax,_upk_ptr_c_seg */
    AX = rw(pDS, 0x4E00);
L03E1:
    /* 03E1  mov	es,ax */
    SET_ES(AX);
L03E3:
    /* 03E3  mov	di,_upk_ptr_c_off */
    DI = rw(pDS, 0x4DFE);
L03E7:
    /* 03E7  mov	al,byte ptr _upk_aux_lo */
    AL = rb(pDS, 0x4E1E);
L03EA:
    /* 03EA  mov	es:[di],al */
    wb(pES, DI, AL);
L03ED:
    /* 03ED  add	di,1 */
    DI = (uint16_t)(DI + 0x1);
L03F0:
    /* 03F0  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x03F5)) != 0) return c;
L03F5:
    /* 03F5  mov	es,dx */
    SET_ES(DX);
L03F7:
    /* 03F7  mov	di,ax */
    DI = AX;
L03F9:
    /* 03F9  mov	_upk_ptr_c_seg,dx */
    ww(pDS, 0x4E00, DX);
L03FD:
    /* 03FD  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L0400:
    /* 0400  cmp	bp,dx */
    sub16(BP, DX, 0);
L0402:
    /* 0402  jne	short rle_run_dec */
    if (!ZF) goto L040B;
L0404:
    /* 0404  cmp	si,di */
    sub16(SI, DI, 0);
L0406:
    /* 0406  jne $+5 */
    if (!ZF) goto L040B;
L0408:
    /* 0408  jmp	rle_overrun_ret */
    goto L04AE;
L040B: /* rle_run_dec */
    /* 040B  dec	byte ptr _upk_tmp_lo */
    wb(pDS, 0x4E16, dec8(rb(pDS, 0x4E16)));
L040F:
    /* 040F  mov	ds,bp */
    SET_DS(BP);
L0411:
    /* 0411  jne	rle_run_loop */
    if (!ZF) goto L03D7;
L0413:
    /* 0413  jmp	short rle_test_overrun */
    goto L0440;
L0415: /* rle_put_literal */
    /* 0415  mov	bp,ds */
    BP = asm_ds;
L0417:
    /* 0417  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L041A:
    /* 041A  mov	ds,ax */
    SET_DS(AX);
L041C:
    /* 041C  mov	ax,_upk_ptr_c_seg */
    AX = rw(pDS, 0x4E00);
L041F:
    /* 041F  mov	es,ax */
    SET_ES(AX);
L0421:
    /* 0421  mov	di,_upk_ptr_c_off */
    DI = rw(pDS, 0x4DFE);
L0425:
    /* 0425  mov	al,byte ptr _upk_cur_byte */
    AL = rb(pDS, 0x4E2C);
L0428:
    /* 0428  mov	es:[di],al */
    wb(pES, DI, AL);
L042B:
    /* 042B  add	di,1 */
    DI = (uint16_t)(DI + 0x1);
L042E:
    /* 042E  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x0433)) != 0) return c;
L0433:
    /* 0433  mov	es,dx */
    SET_ES(DX);
L0435:
    /* 0435  mov	di,ax */
    DI = AX;
L0437:
    /* 0437  mov	_upk_ptr_c_seg,dx */
    ww(pDS, 0x4E00, DX);
L043B:
    /* 043B  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L043E:
    /* 043E  mov	ds,bp */
    SET_DS(BP);
L0440: /* rle_test_overrun */
    /* 0440  mov	bp,ds */
    BP = asm_ds;
L0442:
    /* 0442  mov	dx,es */
    DX = asm_es;
L0444:
    /* 0444  cmp	bp,dx */
    sub16(BP, DX, 0);
L0446:
    /* 0446  jne	short rle_test_stop */
    if (!ZF) goto L044C;
L0448:
    /* 0448  cmp	si,di */
    sub16(SI, DI, 0);
L044A:
    /* 044A  je	short rle_overrun_ret */
    if (ZF) goto L04AE;
L044C: /* rle_test_stop */
    /* 044C  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L044F:
    /* 044F  mov	ds,bx */
    SET_DS(BX);
L0451:
    /* 0451  mov	dx,_upk_stop_seg */
    DX = rw(pDS, 0x4E2F);
L0455:
    /* 0455  mov	cx,_upk_stop_off */
    CX = rw(pDS, 0x4E2D);
L0459:
    /* 0459  mov	ds,bp */
    SET_DS(BP);
L045B:
    /* 045B  cmp	bp,dx */
    sub16(BP, DX, 0);
L045D:
    /* 045D  je	short rle_test_stop_off */
    if (ZF) goto L0462;
L045F:
    /* 045F  jmp	rle_next_byte */
    goto L02C6;
L0462: /* rle_test_stop_off */
    /* 0462  cmp	si,cx */
    sub16(SI, CX, 0);
L0464:
    /* 0464  je	short rle_finished */
    if (ZF) goto L0469;
L0466:
    /* 0466  jmp	rle_next_byte */
    goto L02C6;
L0469: /* rle_finished */
    /* 0469  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L046C:
    /* 046C  mov	ds,ax */
    SET_DS(AX);
L046E:
    /* 046E  push	di */
    push16(DI);
L046F:
    /* 046F  push	es */
    push16(asm_es);
L0470:
    /* 0470  mov	ax,_upk_size_hi */
    AX = rw(pDS, 0x4E26);
L0473:
    /* 0473  mov	es,ax */
    SET_ES(AX);
L0475:
    /* 0475  mov	di,_upk_size_lo */
    DI = rw(pDS, 0x4E24);
L0479:
    /* 0479  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x047E)) != 0) return c;
L047E:
    /* 047E  mov	_upk_size_hi,dx */
    ww(pDS, 0x4E26, DX);
L0482:
    /* 0482  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L0485:
    /* 0485  pop	es */
    SET_ES(pop16());
L0486:
    /* 0486  pop	di */
    DI = pop16();
L0487:
    /* 0487  mov	ax,_upk_buf_off */
    AX = rw(pDS, 0x4E0E);
L048A:
    /* 048A  sub	di,ax */
    DI = sub16(DI, AX, 0);
L048C:
    /* 048C  jae	short rle_len_compare */
    if (!CF) goto L0496;
L048E:
    /* 048E  add	di,16 */
    DI = (uint16_t)(DI + 0x10);
L0491:
    /* 0491  mov	ax,es */
    AX = asm_es;
L0493:
    /* 0493  dec	ax */
    AX = (uint16_t)(AX - 1);
L0494:
    /* 0494  mov	es,ax */
    SET_ES(AX);
L0496: /* rle_len_compare */
    /* 0496  mov	bx,_upk_buf_seg */
    BX = rw(pDS, 0x4E10);
L049A:
    /* 049A  mov	ax,es */
    AX = asm_es;
L049C:
    /* 049C  sub	ax,bx */
    AX = (uint16_t)(AX - BX);
L049E:
    /* 049E  cmp	ax,_upk_size_hi */
    sub16(AX, rw(pDS, 0x4E26), 0);
L04A2:
    /* 04A2  jne	short rle_badlen_ret */
    if (!ZF) goto L04AF;
L04A4:
    /* 04A4  cmp	di,_upk_size_lo */
    sub16(DI, rw(pDS, 0x4E24), 0);
L04A8:
    /* 04A8  jne	short rle_badlen_ret */
    if (!ZF) goto L04AF;
L04AA:
    /* 04AA  mov	ax,1 */
    AX = 0x1;
L04AD:
    /* 04AD  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L04AE: /* rle_overrun_ret */
    /* 04AE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L04AF: /* rle_badlen_ret */
    /* 04AF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L04B0: /* _upk_type12_bitmask */
    /* 04B0  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L04B3:
    /* 04B3  mov	ds,ax */
    SET_DS(AX);
L04B5:
    /* 04B5  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L04B8:
    /* 04B8  mov	es,ax */
    SET_ES(AX);
L04BA:
    /* 04BA  mov	di,_upk_buf_off */
    DI = rw(pDS, 0x4E0E);
L04BE:
    /* 04BE  mov	bx,_upk_size_hi */
    BX = rw(pDS, 0x4E26);
L04C2:
    /* 04C2  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L04C5:
    /* 04C5  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x04CA)) != 0) return c;
L04CA:
    /* 04CA  cmp	dx,_upk_limit_seg */
    sub16(DX, rw(pDS, 0x4E0C), 0);
L04CE:
    /* 04CE  ja	rle_overrun_ret */
    if (!CF && !ZF) goto L04AE;
L04D0:
    /* 04D0  jne	short bm_fits */
    if (!ZF) goto L04D8;
L04D2:
    /* 04D2  cmp	ax,_upk_limit_off */
    sub16(AX, rw(pDS, 0x4E0A), 0);
L04D6:
    /* 04D6  ja	rle_overrun_ret */
    if (!CF && !ZF) goto L04AE;
L04D8: /* bm_fits */
    /* 04D8  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L04DB:
    /* 04DB  mov	es,ax */
    SET_ES(AX);
L04DD:
    /* 04DD  mov	di,_upk_buf_off */
    DI = rw(pDS, 0x4E0E);
L04E1:
    /* 04E1  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L04E3:
    /* 04E3  mov	ax,UPK_HEADER_SIZE */
    AX = 0xC;
L04E6:
    /* 04E6  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x04EB)) != 0) return c;
L04EB:
    /* 04EB  mov	_upk_ptr_a_seg,dx */
    ww(pDS, 0x4DF8, DX);
L04EF:
    /* 04EF  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L04F2:
    /* 04F2  mov	es,dx */
    SET_ES(DX);
L04F4:
    /* 04F4  mov	di,ax */
    DI = AX;
L04F6:
    /* 04F6  mov	ax,es:[di] */
    AX = rw(pES, DI);
L04F9:
    /* 04F9  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L04FB:
    /* 04FB  mov	_upk_key,ax */
    ww(pDS, 0x4E22, AX);
L04FE:
    /* 04FE  add	_upk_ptr_a_off,2 */
    ww(pDS, 0x4DF6, (uint16_t)(rw(pDS, 0x4DF6) + 0x2));
L0503:
    /* 0503  mov	dx,_upk_size_hi */
    DX = rw(pDS, 0x4E26);
L0507:
    /* 0507  mov	_upk_aux_hi,dx */
    ww(pDS, 0x4E20, DX);
L050B:
    /* 050B  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L050E:
    /* 050E  mov	_upk_aux_lo,ax */
    ww(pDS, 0x4E1E, AX);
L0511:
    /* 0511  and	byte ptr _upk_aux_lo,0E0h */
    wb(pDS, 0x4E1E, (uint8_t)(rb(pDS, 0x4E1E) & 0xE0));
L0516:
    /* 0516  cmp	dx,_upk_aux_hi */
    sub16(DX, rw(pDS, 0x4E20), 0);
L051A:
    /* 051A  jne	short bm_round_up */
    if (!ZF) goto L0529;
L051C:
    /* 051C  cmp	ax,_upk_aux_lo */
    sub16(AX, rw(pDS, 0x4E1E), 0);
L0520:
    /* 0520  je	short bm_rounded */
    if (ZF) goto L052F;
L0522:
    /* 0522  mov	dx,_upk_aux_hi */
    DX = rw(pDS, 0x4E20);
L0526:
    /* 0526  mov	ax,_upk_aux_lo */
    AX = rw(pDS, 0x4E1E);
L0529: /* bm_round_up */
    /* 0529  add	ax,20h */
    AX = add16(AX, 0x20, 0);
L052C:
    /* 052C  jae	short bm_rounded */
    if (!CF) goto L052F;
L052E:
    /* 052E  inc	dx */
    DX = (uint16_t)(DX + 1);
L052F: /* bm_rounded */
    /* 052F  shr	dx,1 */
    DX = shr16(DX, 1);
L0531:
    /* 0531  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0533:
    /* 0533  shr	dx,1 */
    DX = shr16(DX, 1);
L0535:
    /* 0535  rcr	ax,1 */
    AX = rcr16(AX, 1);
L0537:
    /* 0537  shr	dx,1 */
    DX = shr16(DX, 1);
L0539:
    /* 0539  rcr	ax,1 */
    AX = rcr16(AX, 1);
L053B:
    /* 053B  mov	_upk_aux_hi,dx */
    ww(pDS, 0x4E20, DX);
L053F:
    /* 053F  mov	_upk_aux_lo,ax */
    ww(pDS, 0x4E1E, AX);
L0542:
    /* 0542  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L0545:
    /* 0545  mov	_upk_tmp_hi,ax */
    ww(pDS, 0x4E18, AX);
L0548:
    /* 0548  mov	di,_upk_limit_off */
    DI = rw(pDS, 0x4E0A);
L054C:
    /* 054C  mov	_upk_tmp_lo,di */
    ww(pDS, 0x4E16, DI);
L0550:
    /* 0550  mov	es,ax */
    SET_ES(AX);
L0552:
    /* 0552  mov	bx,_upk_aux_hi */
    BX = rw(pDS, 0x4E20);
L0556:
    /* 0556  mov	ax,_upk_aux_lo */
    AX = rw(pDS, 0x4E1E);
L0559:
    /* 0559  call	far ptr _farptr_sub_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0045), 0x0C28 + PORT_LOAD_SEG, 0x055E)) != 0) return c;
L055E:
    /* 055E  mov	_upk_tmp_hi,dx */
    ww(pDS, 0x4E18, DX);
L0562:
    /* 0562  mov	_upk_tmp_lo,ax */
    ww(pDS, 0x4E16, AX);
L0565:
    /* 0565  and	byte ptr _upk_tmp_lo,0FEh */
    wb(pDS, 0x4E16, (uint8_t)(rb(pDS, 0x4E16) & 0xFE));
L056A:
    /* 056A  mov	dx,_upk_tmp_hi */
    DX = rw(pDS, 0x4E18);
L056E:
    /* 056E  mov	_upk_ptr_b_seg,dx */
    ww(pDS, 0x4DFC, DX);
L0572:
    /* 0572  mov	ax,_upk_tmp_lo */
    AX = rw(pDS, 0x4E16);
L0575:
    /* 0575  mov	_upk_ptr_b_off,ax */
    ww(pDS, 0x4DFA, AX);
L0578:
    /* 0578  mov	_upk_ptr_c_seg,dx */
    ww(pDS, 0x4E00, DX);
L057C:
    /* 057C  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L057F:
    /* 057F  mov	es,dx */
    SET_ES(DX);
L0581:
    /* 0581  mov	di,ax */
    DI = AX;
L0583:
    /* 0583  mov	ax,_upk_aux_hi */
    AX = rw(pDS, 0x4E20);
L0586:
    /* 0586  mov	_upk_tmp_hi,ax */
    ww(pDS, 0x4E18, AX);
L0589:
    /* 0589  mov	ax,_upk_aux_lo */
    AX = rw(pDS, 0x4E1E);
L058C:
    /* 058C  mov	_upk_tmp_lo,ax */
    ww(pDS, 0x4E16, AX);
L058F:
    /* 058F  mov	si,_upk_ptr_a_off */
    SI = rw(pDS, 0x4DF6);
L0593:
    /* 0593  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L0596:
    /* 0596  mov	ds,ax */
    SET_DS(AX);
L0598: /* bm_mask_loop */
    /* 0598  mov	ax,[si+2] */
    AX = rw(pDS, SI + 0x2);
L059B:
    /* 059B  mov	es:[di+2],ax */
    ww(pES, DI + 0x2, AX);
L059F:
    /* 059F  mov	ax,[si] */
    AX = rw(pDS, SI);
L05A1:
    /* 05A1  mov	es:[di],ax */
    ww(pES, DI, AX);
L05A4:
    /* 05A4  add	si,4 */
    SI = (uint16_t)(SI + 0x4);
L05A7:
    /* 05A7  push	di */
    push16(DI);
L05A8:
    /* 05A8  push	bp */
    push16(BP);
L05A9:
    /* 05A9  push	es */
    push16(asm_es);
L05AA:
    /* 05AA  mov	ax,ds */
    AX = asm_ds;
L05AC:
    /* 05AC  mov	es,ax */
    SET_ES(AX);
L05AE:
    /* 05AE  mov	di,si */
    DI = SI;
L05B0:
    /* 05B0  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x05B5)) != 0) return c;
L05B5:
    /* 05B5  mov	ds,dx */
    SET_DS(DX);
L05B7:
    /* 05B7  mov	si,ax */
    SI = AX;
L05B9:
    /* 05B9  pop	es */
    SET_ES(pop16());
L05BA:
    /* 05BA  pop	bp */
    BP = pop16();
L05BB:
    /* 05BB  pop	di */
    DI = pop16();
L05BC:
    /* 05BC  mov	bp,ds */
    BP = asm_ds;
L05BE:
    /* 05BE  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L05C1:
    /* 05C1  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x05C6)) != 0) return c;
L05C6:
    /* 05C6  mov	es,dx */
    SET_ES(DX);
L05C8:
    /* 05C8  mov	di,ax */
    DI = AX;
L05CA:
    /* 05CA  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L05CD:
    /* 05CD  mov	ds,ax */
    SET_DS(AX);
L05CF:
    /* 05CF  push	di */
    push16(DI);
L05D0:
    /* 05D0  push	es */
    push16(asm_es);
L05D1:
    /* 05D1  mov	ax,_upk_tmp_hi */
    AX = rw(pDS, 0x4E18);
L05D4:
    /* 05D4  mov	es,ax */
    SET_ES(AX);
L05D6:
    /* 05D6  mov	di,_upk_tmp_lo */
    DI = rw(pDS, 0x4E16);
L05DA:
    /* 05DA  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L05DC:
    /* 05DC  mov	ax,4 */
    AX = 0x4;
L05DF:
    /* 05DF  call	far ptr _farptr_sub_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0045), 0x0C28 + PORT_LOAD_SEG, 0x05E4)) != 0) return c;
L05E4:
    /* 05E4  pop	es */
    SET_ES(pop16());
L05E5:
    /* 05E5  pop	di */
    DI = pop16();
L05E6:
    /* 05E6  mov	_upk_tmp_hi,dx */
    ww(pDS, 0x4E18, DX);
L05EA:
    /* 05EA  mov	_upk_tmp_lo,ax */
    ww(pDS, 0x4E16, AX);
L05ED:
    /* 05ED  mov	ds,bp */
    SET_DS(BP);
L05EF:
    /* 05EF  cmp	dx,0 */
    sub16(DX, 0x0, 0);
L05F2:
    /* 05F2  jne	bm_mask_loop */
    if (!ZF) goto L0598;
L05F4:
    /* 05F4  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L05F7:
    /* 05F7  jne	bm_mask_loop */
    if (!ZF) goto L0598;
L05F9:
    /* 05F9  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L05FC:
    /* 05FC  mov	ds,ax */
    SET_DS(AX);
L05FE:
    /* 05FE  mov	_upk_ptr_a_seg,bp */
    ww(pDS, 0x4DF8, BP);
L0602:
    /* 0602  mov	_upk_ptr_a_off,si */
    ww(pDS, 0x4DF6, SI);
L0606:
    /* 0606  mov	ax,es */
    AX = asm_es;
L0608:
    /* 0608  mov	_upk_ptr_c_seg,ax */
    ww(pDS, 0x4E00, AX);
L060B:
    /* 060B  mov	_upk_ptr_c_off,di */
    ww(pDS, 0x4DFE, DI);
L060F:
    /* 060F  mov	ax,_upk_size_hi */
    AX = rw(pDS, 0x4E26);
L0612:
    /* 0612  push	ax */
    push16(AX);
L0613:
    /* 0613  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L0616:
    /* 0616  push	ax */
    push16(AX);
L0617:
    /* 0617  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L061A:
    /* 061A  push	ax */
    push16(AX);
L061B:
    /* 061B  mov	ax,_upk_ptr_b_off */
    AX = rw(pDS, 0x4DFA);
L061E:
    /* 061E  push	ax */
    push16(AX);
L061F:
    /* 061F  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L0622:
    /* 0622  push	ax */
    push16(AX);
L0623:
    /* 0623  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L0626:
    /* 0626  push	ax */
    push16(AX);
L0627:
    /* 0627  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L062A:
    /* 062A  mov	_upk_limit_seg,ax */
    ww(pDS, 0x4E0C, AX);
L062D:
    /* 062D  mov	ax,_upk_ptr_b_off */
    AX = rw(pDS, 0x4DFA);
L0630:
    /* 0630  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L0633:
    /* 0633  mov	ax,_upk_inlen_hi */
    AX = rw(pDS, 0x4E2A);
L0636:
    /* 0636  mov	_upk_size_hi,ax */
    ww(pDS, 0x4E26, AX);
L0639:
    /* 0639  mov	ax,_upk_inlen_lo */
    AX = rw(pDS, 0x4E28);
L063C:
    /* 063C  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L063F:
    /* 063F  call	mt_entry */
    if ((c = asm_call(ASM_JMP(0x0C28, 0x007E), 0x0642)) != 0) return c;
L0642:
    /* 0642  pop	ax */
    AX = pop16();
L0643:
    /* 0643  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L0646:
    /* 0646  pop	ax */
    AX = pop16();
L0647:
    /* 0647  mov	_upk_limit_seg,ax */
    ww(pDS, 0x4E0C, AX);
L064A:
    /* 064A  pop	ax */
    AX = pop16();
L064B:
    /* 064B  mov	_upk_ptr_b_off,ax */
    ww(pDS, 0x4DFA, AX);
L064E:
    /* 064E  pop	ax */
    AX = pop16();
L064F:
    /* 064F  mov	_upk_ptr_b_seg,ax */
    ww(pDS, 0x4DFC, AX);
L0652:
    /* 0652  pop	ax */
    AX = pop16();
L0653:
    /* 0653  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L0656:
    /* 0656  pop	ax */
    AX = pop16();
L0657:
    /* 0657  mov	_upk_size_hi,ax */
    ww(pDS, 0x4E26, AX);
L065A:
    /* 065A  cmp	_upk_n_hi,0 */
    sub16(rw(pDS, 0x4E14), 0x0, 0);
L065F:
    /* 065F  jne	short bm_moved_ok */
    if (!ZF) goto L066B;
L0661:
    /* 0661  cmp	_upk_n_lo,2 */
    sub16(rw(pDS, 0x4E12), 0x2, 0);
L0666:
    /* 0666  jne	short bm_moved_ok */
    if (!ZF) goto L066B;
L0668:
    /* 0668  jmp	rle_overrun_ret */
    goto L04AE;
L066B: /* bm_moved_ok */
    /* 066B  mov	ax,_upk_size_hi */
    AX = rw(pDS, 0x4E26);
L066E:
    /* 066E  push	ax */
    push16(AX);
L066F:
    /* 066F  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L0672:
    /* 0672  push	ax */
    push16(AX);
L0673:
    /* 0673  mov	ax,_upk_inlen_hi */
    AX = rw(pDS, 0x4E2A);
L0676:
    /* 0676  push	ax */
    push16(AX);
L0677:
    /* 0677  mov	ax,_upk_inlen_lo */
    AX = rw(pDS, 0x4E28);
L067A:
    /* 067A  push	ax */
    push16(AX);
L067B:
    /* 067B  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L067E:
    /* 067E  push	ax */
    push16(AX);
L067F:
    /* 067F  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L0682:
    /* 0682  push	ax */
    push16(AX);
L0683:
    /* 0683  mov	ax,_upk_src_seg */
    AX = rw(pDS, 0x4E08);
L0686:
    /* 0686  mov	es,ax */
    SET_ES(AX);
L0688:
    /* 0688  mov	di,_upk_src_off */
    DI = rw(pDS, 0x4E06);
L068C:
    /* 068C  mov	bx,_upk_inlen_hi */
    BX = rw(pDS, 0x4E2A);
L0690:
    /* 0690  mov	ax,_upk_inlen_lo */
    AX = rw(pDS, 0x4E28);
L0693:
    /* 0693  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x0698)) != 0) return c;
L0698:
    /* 0698  mov	_upk_srcend_seg,dx */
    ww(pDS, 0x4E04, DX);
L069C:
    /* 069C  mov	_upk_srcend_off,ax */
    ww(pDS, 0x4E02, AX);
L069F:
    /* 069F  mov	bx,_upk_aux_hi */
    BX = rw(pDS, 0x4E20);
L06A3:
    /* 06A3  mov	ax,_upk_aux_lo */
    AX = rw(pDS, 0x4E1E);
L06A6:
    /* 06A6  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x06AB)) != 0) return c;
L06AB:
    /* 06AB  mov	es,dx */
    SET_ES(DX);
L06AD:
    /* 06AD  mov	di,ax */
    DI = AX;
L06AF:
    /* 06AF  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L06B1:
    /* 06B1  mov	ax,0Eh */
    AX = 0xE;
L06B4:
    /* 06B4  call	far ptr _farptr_add_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0000), 0x0C28 + PORT_LOAD_SEG, 0x06B9)) != 0) return c;
L06B9:
    /* 06B9  mov	_upk_src_seg,dx */
    ww(pDS, 0x4E08, DX);
L06BD:
    /* 06BD  mov	_upk_src_off,ax */
    ww(pDS, 0x4E06, AX);
L06C0:
    /* 06C0  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L06C3:
    /* 06C3  mov	_upk_ptr_c_seg,ax */
    ww(pDS, 0x4E00, AX);
L06C6:
    /* 06C6  mov	di,_upk_limit_off */
    DI = rw(pDS, 0x4E0A);
L06CA:
    /* 06CA  mov	_upk_ptr_c_off,di */
    ww(pDS, 0x4DFE, DI);
L06CE:
    /* 06CE  mov	es,ax */
    SET_ES(AX);
L06D0:
    /* 06D0  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L06D2:
    /* 06D2  mov	ax,UPK_TAIL_SIZE */
    AX = 0x400;
L06D5:
    /* 06D5  call	far ptr _farptr_sub_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0045), 0x0C28 + PORT_LOAD_SEG, 0x06DA)) != 0) return c;
L06DA:
    /* 06DA  mov	_upk_ptr_c_seg,dx */
    ww(pDS, 0x4E00, DX);
L06DE:
    /* 06DE  mov	_upk_ptr_c_off,ax */
    ww(pDS, 0x4DFE, AX);
L06E1:
    /* 06E1  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L06E4:
    /* 06E4  mov	_upk_limit_seg,ax */
    ww(pDS, 0x4E0C, AX);
L06E7:
    /* 06E7  mov	ax,_upk_ptr_b_off */
    AX = rw(pDS, 0x4DFA);
L06EA:
    /* 06EA  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L06ED:
    /* 06ED  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L06F0:
    /* 06F0  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L06F3:
    /* 06F3  mov	ax,_upk_buf_off */
    AX = rw(pDS, 0x4E0E);
L06F6:
    /* 06F6  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L06F9:
    /* 06F9  mov	_upk_wrap_hi,0 */
    ww(pDS, 0x4E1C, 0x0);
L06FF:
    /* 06FF  mov	_upk_wrap_lo,0 */
    ww(pDS, 0x4E1A, 0x0);
L0705:
    /* 0705  mov	_upk_n_hi,0 */
    ww(pDS, 0x4E14, 0x0);
L070B:
    /* 070B  mov	_upk_n_lo,0 */
    ww(pDS, 0x4E12, 0x0);
L0711:
    /* 0711  mov	_upk_tmp_hi,0 */
    ww(pDS, 0x4E18, 0x0);
L0717:
    /* 0717  mov	_upk_tmp_lo,0 */
    ww(pDS, 0x4E16, 0x0);
L071D: /* bm_bit_loop */
    /* 071D  sub	_upk_tmp_lo,1 */
    ww(pDS, 0x4E16, (uint16_t)(rw(pDS, 0x4E16) - 0x1));
L0722:
    /* 0722  cmp	_upk_tmp_lo,0 */
    sub16(rw(pDS, 0x4E16), 0x0, 0);
L0727:
    /* 0727  jns	short bm_shift_bit */
    if (!SF) goto L0772;
L0729:
    /* 0729  mov	bp,ds */
    BP = asm_ds;
L072B:
    /* 072B  mov	si,_upk_limit_off */
    SI = rw(pDS, 0x4E0A);
L072F:
    /* 072F  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L0732:
    /* 0732  mov	ds,ax */
    SET_DS(AX);
L0734:
    /* 0734  mov	dx,[si+2] */
    DX = rw(pDS, SI + 0x2);
L0737:
    /* 0737  xchg	dh,dl */
    { uint8_t t_ = DL;
    DL = DH;
    DH = t_; }
L0739:
    /* 0739  mov	ax,[si] */
    AX = rw(pDS, SI);
L073B:
    /* 073B  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L073D:
    /* 073D  push	ax */
    push16(AX);
L073E:
    /* 073E  push	dx */
    push16(DX);
L073F:
    /* 073F  add	si,4 */
    SI = (uint16_t)(SI + 0x4);
L0742:
    /* 0742  push	di */
    push16(DI);
L0743:
    /* 0743  push	bp */
    push16(BP);
L0744:
    /* 0744  push	es */
    push16(asm_es);
L0745:
    /* 0745  mov	ax,ds */
    AX = asm_ds;
L0747:
    /* 0747  mov	es,ax */
    SET_ES(AX);
L0749:
    /* 0749  mov	di,si */
    DI = SI;
L074B:
    /* 074B  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x0750)) != 0) return c;
L0750:
    /* 0750  mov	ds,dx */
    SET_DS(DX);
L0752:
    /* 0752  mov	si,ax */
    SI = AX;
L0754:
    /* 0754  pop	es */
    SET_ES(pop16());
L0755:
    /* 0755  pop	bp */
    BP = pop16();
L0756:
    /* 0756  pop	di */
    DI = pop16();
L0757:
    /* 0757  pop	dx */
    DX = pop16();
L0758:
    /* 0758  pop	ax */
    AX = pop16();
L0759:
    /* 0759  mov	cx,ds */
    CX = asm_ds;
L075B:
    /* 075B  mov	ds,bp */
    SET_DS(BP);
L075D:
    /* 075D  mov	_upk_limit_seg,cx */
    ww(pDS, 0x4E0C, CX);
L0761:
    /* 0761  mov	_upk_limit_off,si */
    ww(pDS, 0x4E0A, SI);
L0765:
    /* 0765  mov	_upk_tmp_lo,1Fh */
    ww(pDS, 0x4E16, 0x1F);
L076B:
    /* 076B  mov	_upk_size_hi,ax */
    ww(pDS, 0x4E26, AX);
L076E:
    /* 076E  mov	_upk_size_lo,dx */
    ww(pDS, 0x4E24, DX);
L0772: /* bm_shift_bit */
    /* 0772  mov	dx,_upk_size_hi */
    DX = rw(pDS, 0x4E26);
L0776:
    /* 0776  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L0779:
    /* 0779  shl	ax,1 */
    AX = shl16(AX, 1);
L077B:
    /* 077B  rcl	dx,1 */
    DX = rcl16(DX, 1);
L077D:
    /* 077D  mov	_upk_size_hi,dx */
    ww(pDS, 0x4E26, DX);
L0781:
    /* 0781  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L0784:
    /* 0784  jae $+5 */
    if (!CF) goto L0789;
L0786:
    /* 0786  jmp	bm_put_fill */
    goto L08D7;
L0789: /* bm_put_literal */
    /* 0789  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L078C:
    /* 078C  mov	es,ax */
    SET_ES(AX);
L078E:
    /* 078E  mov	di,_upk_ptr_a_off */
    DI = rw(pDS, 0x4DF6);
L0792:
    /* 0792  mov	si,_upk_src_off */
    SI = rw(pDS, 0x4E06);
L0796:
    /* 0796  mov	ax,_upk_src_seg */
    AX = rw(pDS, 0x4E08);
L0799:
    /* 0799  mov	ds,ax */
    SET_DS(AX);
L079B:
    /* 079B  mov	al,[si] */
    AL = rb(pDS, SI);
L079D:
    /* 079D  mov	es:[di],al */
    wb(pES, DI, AL);
L07A0:
    /* 07A0  add	si,1 */
    SI = (uint16_t)(SI + 0x1);
L07A3:
    /* 07A3  push	di */
    push16(DI);
L07A4:
    /* 07A4  push	bp */
    push16(BP);
L07A5:
    /* 07A5  push	es */
    push16(asm_es);
L07A6:
    /* 07A6  mov	ax,ds */
    AX = asm_ds;
L07A8:
    /* 07A8  mov	es,ax */
    SET_ES(AX);
L07AA:
    /* 07AA  mov	di,si */
    DI = SI;
L07AC:
    /* 07AC  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x07B1)) != 0) return c;
L07B1:
    /* 07B1  mov	ds,dx */
    SET_DS(DX);
L07B3:
    /* 07B3  mov	si,ax */
    SI = AX;
L07B5:
    /* 07B5  pop	es */
    SET_ES(pop16());
L07B6:
    /* 07B6  pop	bp */
    BP = pop16();
L07B7:
    /* 07B7  pop	di */
    DI = pop16();
L07B8:
    /* 07B8  mov	bp,ds */
    BP = asm_ds;
L07BA:
    /* 07BA  add	di,1 */
    DI = (uint16_t)(DI + 0x1);
L07BD:
    /* 07BD  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x07C2)) != 0) return c;
L07C2:
    /* 07C2  mov	es,dx */
    SET_ES(DX);
L07C4:
    /* 07C4  mov	di,ax */
    DI = AX;
L07C6:
    /* 07C6  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L07C9:
    /* 07C9  mov	ds,ax */
    SET_DS(AX);
L07CB:
    /* 07CB  mov	_upk_src_seg,bp */
    ww(pDS, 0x4E08, BP);
L07CF:
    /* 07CF  mov	_upk_src_off,si */
    ww(pDS, 0x4E06, SI);
L07D3:
    /* 07D3  mov	ax,es */
    AX = asm_es;
L07D5:
    /* 07D5  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L07D8:
    /* 07D8  mov	_upk_ptr_a_off,di */
    ww(pDS, 0x4DF6, DI);
L07DC:
    /* 07DC  add	_upk_n_lo,1 */
    ww(pDS, 0x4E12, add16(rw(pDS, 0x4E12), 0x1, 0));
L07E1:
    /* 07E1  jae	short bm_lit_counted */
    if (!CF) goto L07E7;
L07E3:
    /* 07E3  inc	_upk_n_hi */
    ww(pDS, 0x4E14, (uint16_t)(rw(pDS, 0x4E14) + 1));
L07E7: /* bm_lit_counted */
    /* 07E7  mov	dx,_upk_ptr_c_seg */
    DX = rw(pDS, 0x4E00);
L07EB:
    /* 07EB  mov	ax,_upk_ptr_c_off */
    AX = rw(pDS, 0x4DFE);
L07EE:
    /* 07EE  cmp	dx,_upk_ptr_a_seg */
    sub16(DX, rw(pDS, 0x4DF8), 0);
L07F2:
    /* 07F2  jne	short bm_test_src_end */
    if (!ZF) goto L0812;
L07F4:
    /* 07F4  cmp	ax,_upk_ptr_a_off */
    sub16(AX, rw(pDS, 0x4DF6), 0);
L07F8:
    /* 07F8  jne	short bm_test_src_end */
    if (!ZF) goto L0812;
L07FA:
    /* 07FA  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L07FD:
    /* 07FD  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L0800:
    /* 0800  mov	ax,offset DGROUP:_upk_tail_buf */
    AX = 0x4E97;
L0803:
    /* 0803  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L0806:
    /* 0806  mov	_upk_wrap_hi,0 */
    ww(pDS, 0x4E1C, 0x0);
L080C:
    /* 080C  mov	_upk_wrap_lo,1 */
    ww(pDS, 0x4E1A, 0x1);
L0812: /* bm_test_src_end */
    /* 0812  mov	dx,_upk_src_seg */
    DX = rw(pDS, 0x4E08);
L0816:
    /* 0816  mov	ax,_upk_src_off */
    AX = rw(pDS, 0x4E06);
L0819:
    /* 0819  cmp	dx,_upk_srcend_seg */
    sub16(DX, rw(pDS, 0x4E04), 0);
L081D:
    /* 081D  jne	short bm_test_collide */
    if (!ZF) goto L0828;
L081F:
    /* 081F  cmp	ax,_upk_srcend_off */
    sub16(AX, rw(pDS, 0x4E02), 0);
L0823:
    /* 0823  jne $+5 */
    if (!ZF) goto L0828;
L0825:
    /* 0825  jmp	bm_src_done */
    goto L0934;
L0828: /* bm_test_collide */
    /* 0828  mov	dx,_upk_src_seg */
    DX = rw(pDS, 0x4E08);
L082C:
    /* 082C  mov	ax,_upk_src_off */
    AX = rw(pDS, 0x4E06);
L082F:
    /* 082F  cmp	dx,_upk_ptr_a_seg */
    sub16(DX, rw(pDS, 0x4DF8), 0);
L0833:
    /* 0833  jbe	short bm_collide_off */
    if (CF || ZF) goto L0838;
L0835:
    /* 0835  jmp	bm_bit_loop */
    goto L071D;
L0838: /* bm_collide_off */
    /* 0838  jne	short bm_test_wrap_hi */
    if (!ZF) goto L0843;
L083A:
    /* 083A  cmp	ax,_upk_ptr_a_off */
    sub16(AX, rw(pDS, 0x4DF6), 0);
L083E:
    /* 083E  jbe	short bm_test_wrap_hi */
    if (CF || ZF) goto L0843;
L0840:
    /* 0840  jmp	bm_bit_loop */
    goto L071D;
L0843: /* bm_test_wrap_hi */
    /* 0843  cmp	_upk_wrap_hi,0 */
    sub16(rw(pDS, 0x4E1C), 0x0, 0);
L0848:
    /* 0848  je	short bm_test_wrap_lo */
    if (ZF) goto L084D;
L084A:
    /* 084A  jmp	bm_bit_loop */
    goto L071D;
L084D: /* bm_test_wrap_lo */
    /* 084D  cmp	_upk_wrap_lo,0 */
    sub16(rw(pDS, 0x4E1A), 0x0, 0);
L0852:
    /* 0852  je	short bm_relocate */
    if (ZF) goto L0857;
L0854:
    /* 0854  jmp	bm_bit_loop */
    goto L071D;
L0857: /* bm_relocate */
    /* 0857  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L085A:
    /* 085A  mov	_upk_ptr_b_seg,ax */
    ww(pDS, 0x4DFC, AX);
L085D:
    /* 085D  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L0860:
    /* 0860  mov	_upk_ptr_b_off,ax */
    ww(pDS, 0x4DFA, AX);
L0863:
    /* 0863  mov	dx,_upk_src_seg */
    DX = rw(pDS, 0x4E08);
L0867:
    /* 0867  mov	cx,_upk_src_off */
    CX = rw(pDS, 0x4E06);
L086B:
    /* 086B  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L086E:
    /* 086E  mov	es,ax */
    SET_ES(AX);
L0870:
    /* 0870  mov	di,_upk_ptr_b_off */
    DI = rw(pDS, 0x4DFA);
L0874:
    /* 0874  mov	si,_upk_srcend_off */
    SI = rw(pDS, 0x4E02);
L0878:
    /* 0878  mov	ax,_upk_srcend_seg */
    AX = rw(pDS, 0x4E04);
L087B:
    /* 087B  mov	ds,ax */
    SET_DS(AX);
L087D: /* bm_reloc_loop */
    /* 087D  sub	si,1 */
    SI = sub16(SI, 0x1, 0);
L0880:
    /* 0880  jae	short bm_reloc_src_ok */
    if (!CF) goto L088A;
L0882:
    /* 0882  add	si,16 */
    SI = (uint16_t)(SI + 0x10);
L0885:
    /* 0885  mov	ax,ds */
    AX = asm_ds;
L0887:
    /* 0887  dec	ax */
    AX = (uint16_t)(AX - 1);
L0888:
    /* 0888  mov	ds,ax */
    SET_DS(AX);
L088A: /* bm_reloc_src_ok */
    /* 088A  sub	di,1 */
    DI = sub16(DI, 0x1, 0);
L088D:
    /* 088D  jae	short bm_reloc_store */
    if (!CF) goto L0897;
L088F:
    /* 088F  add	di,16 */
    DI = (uint16_t)(DI + 0x10);
L0892:
    /* 0892  mov	ax,es */
    AX = asm_es;
L0894:
    /* 0894  dec	ax */
    AX = (uint16_t)(AX - 1);
L0895:
    /* 0895  mov	es,ax */
    SET_ES(AX);
L0897: /* bm_reloc_store */
    /* 0897  mov	al,[si] */
    AL = rb(pDS, SI);
L0899:
    /* 0899  mov	es:[di],al */
    wb(pES, DI, AL);
L089C:
    /* 089C  mov	ax,ds */
    AX = asm_ds;
L089E:
    /* 089E  cmp	dx,ax */
    sub16(DX, AX, 0);
L08A0:
    /* 08A0  jne	bm_reloc_loop */
    if (!ZF) goto L087D;
L08A2:
    /* 08A2  cmp	cx,si */
    sub16(CX, SI, 0);
L08A4:
    /* 08A4  jne	bm_reloc_loop */
    if (!ZF) goto L087D;
L08A6:
    /* 08A6  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L08A9:
    /* 08A9  mov	ds,ax */
    SET_DS(AX);
L08AB:
    /* 08AB  mov	_upk_srcend_seg,bp */
    ww(pDS, 0x4E04, BP);
L08AF:
    /* 08AF  mov	_upk_srcend_off,si */
    ww(pDS, 0x4E02, SI);
L08B3:
    /* 08B3  mov	ax,es */
    AX = asm_es;
L08B5:
    /* 08B5  mov	_upk_ptr_b_seg,ax */
    ww(pDS, 0x4DFC, AX);
L08B8:
    /* 08B8  mov	_upk_ptr_b_off,di */
    ww(pDS, 0x4DFA, DI);
L08BC:
    /* 08BC  mov	ax,_upk_ptr_b_seg */
    AX = rw(pDS, 0x4DFC);
L08BF:
    /* 08BF  mov	_upk_src_seg,ax */
    ww(pDS, 0x4E08, AX);
L08C2:
    /* 08C2  mov	ax,_upk_ptr_b_off */
    AX = rw(pDS, 0x4DFA);
L08C5:
    /* 08C5  mov	_upk_src_off,ax */
    ww(pDS, 0x4E06, AX);
L08C8:
    /* 08C8  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L08CB:
    /* 08CB  mov	_upk_srcend_seg,ax */
    ww(pDS, 0x4E04, AX);
L08CE:
    /* 08CE  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L08D1:
    /* 08D1  mov	_upk_srcend_off,ax */
    ww(pDS, 0x4E02, AX);
L08D4:
    /* 08D4  jmp	bm_bit_loop */
    goto L071D;
L08D7: /* bm_put_fill */
    /* 08D7  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L08DA:
    /* 08DA  mov	es,ax */
    SET_ES(AX);
L08DC:
    /* 08DC  mov	di,_upk_ptr_a_off */
    DI = rw(pDS, 0x4DF6);
L08E0:
    /* 08E0  mov	al,byte ptr _upk_key */
    AL = rb(pDS, 0x4E22);
L08E3:
    /* 08E3  mov	es:[di],al */
    wb(pES, DI, AL);
L08E6:
    /* 08E6  add	di,1 */
    DI = (uint16_t)(DI + 0x1);
L08E9:
    /* 08E9  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x08EE)) != 0) return c;
L08EE:
    /* 08EE  mov	es,dx */
    SET_ES(DX);
L08F0:
    /* 08F0  mov	di,ax */
    DI = AX;
L08F2:
    /* 08F2  mov	ax,es */
    AX = asm_es;
L08F4:
    /* 08F4  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L08F7:
    /* 08F7  mov	_upk_ptr_a_off,di */
    ww(pDS, 0x4DF6, DI);
L08FB:
    /* 08FB  add	_upk_n_lo,1 */
    ww(pDS, 0x4E12, add16(rw(pDS, 0x4E12), 0x1, 0));
L0900:
    /* 0900  jae	short bm_fill_counted */
    if (!CF) goto L0906;
L0902:
    /* 0902  inc	_upk_n_hi */
    ww(pDS, 0x4E14, (uint16_t)(rw(pDS, 0x4E14) + 1));
L0906: /* bm_fill_counted */
    /* 0906  mov	dx,_upk_ptr_c_seg */
    DX = rw(pDS, 0x4E00);
L090A:
    /* 090A  mov	ax,_upk_ptr_c_off */
    AX = rw(pDS, 0x4DFE);
L090D:
    /* 090D  cmp	dx,_upk_ptr_a_seg */
    sub16(DX, rw(pDS, 0x4DF8), 0);
L0911:
    /* 0911  jne	short bm_fill_done */
    if (!ZF) goto L0931;
L0913:
    /* 0913  cmp	ax,_upk_ptr_a_off */
    sub16(AX, rw(pDS, 0x4DF6), 0);
L0917:
    /* 0917  jne	short bm_fill_done */
    if (!ZF) goto L0931;
L0919:
    /* 0919  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L091C:
    /* 091C  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L091F:
    /* 091F  mov	ax,offset DGROUP:_upk_tail_buf */
    AX = 0x4E97;
L0922:
    /* 0922  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L0925:
    /* 0925  mov	_upk_wrap_hi,0 */
    ww(pDS, 0x4E1C, 0x0);
L092B:
    /* 092B  mov	_upk_wrap_lo,1 */
    ww(pDS, 0x4E1A, 0x1);
L0931: /* bm_fill_done */
    /* 0931  jmp	bm_test_collide */
    goto L0828;
L0934: /* bm_src_done */
    /* 0934  pop	ax */
    AX = pop16();
L0935:
    /* 0935  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L0938:
    /* 0938  pop	ax */
    AX = pop16();
L0939:
    /* 0939  mov	_upk_limit_seg,ax */
    ww(pDS, 0x4E0C, AX);
L093C:
    /* 093C  pop	ax */
    AX = pop16();
L093D:
    /* 093D  mov	_upk_inlen_lo,ax */
    ww(pDS, 0x4E28, AX);
L0940:
    /* 0940  pop	ax */
    AX = pop16();
L0941:
    /* 0941  mov	_upk_inlen_hi,ax */
    ww(pDS, 0x4E2A, AX);
L0944:
    /* 0944  pop	ax */
    AX = pop16();
L0945:
    /* 0945  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L0948:
    /* 0948  pop	ax */
    AX = pop16();
L0949:
    /* 0949  mov	_upk_size_hi,ax */
    ww(pDS, 0x4E26, AX);
L094C: /* bm_pad_loop */
    /* 094C  mov	al,byte ptr _upk_key */
    AL = rb(pDS, 0x4E22);
L094F:
    /* 094F  mov	es:[di],al */
    wb(pES, DI, AL);
L0952:
    /* 0952  add	di,1 */
    DI = (uint16_t)(DI + 0x1);
L0955:
    /* 0955  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x095A)) != 0) return c;
L095A:
    /* 095A  mov	es,dx */
    SET_ES(DX);
L095C:
    /* 095C  mov	di,ax */
    DI = AX;
L095E:
    /* 095E  add	_upk_n_lo,1 */
    ww(pDS, 0x4E12, add16(rw(pDS, 0x4E12), 0x1, 0));
L0963:
    /* 0963  jae	short bm_pad_counted */
    if (!CF) goto L0969;
L0965:
    /* 0965  inc	_upk_n_hi */
    ww(pDS, 0x4E14, (uint16_t)(rw(pDS, 0x4E14) + 1));
L0969: /* bm_pad_counted */
    /* 0969  mov	dx,_upk_ptr_c_seg */
    DX = rw(pDS, 0x4E00);
L096D:
    /* 096D  mov	ax,_upk_ptr_c_off */
    AX = rw(pDS, 0x4DFE);
L0970:
    /* 0970  cmp	dx,_upk_ptr_a_seg */
    sub16(DX, rw(pDS, 0x4DF8), 0);
L0974:
    /* 0974  jne	short bm_pad_test */
    if (!ZF) goto L0994;
L0976:
    /* 0976  cmp	ax,_upk_ptr_a_off */
    sub16(AX, rw(pDS, 0x4DF6), 0);
L097A:
    /* 097A  jne	short bm_pad_test */
    if (!ZF) goto L0994;
L097C:
    /* 097C  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L097F:
    /* 097F  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L0982:
    /* 0982  mov	ax,offset DGROUP:_upk_tail_buf */
    AX = 0x4E97;
L0985:
    /* 0985  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L0988:
    /* 0988  mov	_upk_wrap_hi,0 */
    ww(pDS, 0x4E1C, 0x0);
L098E:
    /* 098E  mov	_upk_wrap_lo,1 */
    ww(pDS, 0x4E1A, 0x1);
L0994: /* bm_pad_test */
    /* 0994  mov	dx,_upk_size_hi */
    DX = rw(pDS, 0x4E26);
L0998:
    /* 0998  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L099B:
    /* 099B  cmp	dx,_upk_n_hi */
    sub16(DX, rw(pDS, 0x4E14), 0);
L099F:
    /* 099F  ja	bm_pad_loop */
    if (!CF && !ZF) goto L094C;
L09A1:
    /* 09A1  jne	short bm_tail_setup */
    if (!ZF) goto L09A9;
L09A3:
    /* 09A3  cmp	ax,_upk_n_lo */
    sub16(AX, rw(pDS, 0x4E12), 0);
L09A7:
    /* 09A7  ja	bm_pad_loop */
    if (!CF && !ZF) goto L094C;
L09A9: /* bm_tail_setup */
    /* 09A9  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L09AC:
    /* 09AC  mov	_upk_ptr_a_seg,ax */
    ww(pDS, 0x4DF8, AX);
L09AF:
    /* 09AF  mov	ax,offset DGROUP:_upk_tail_buf */
    AX = 0x4E97;
L09B2:
    /* 09B2  mov	_upk_ptr_a_off,ax */
    ww(pDS, 0x4DF6, AX);
L09B5:
    /* 09B5  mov	cx,UPK_TAIL_SIZE */
    CX = 0x400;
L09B8:
    /* 09B8  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L09BA:
    /* 09BA  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L09BC:
    /* 09BC  mov	ax,_upk_ptr_c_seg */
    AX = rw(pDS, 0x4E00);
L09BF:
    /* 09BF  mov	es,ax */
    SET_ES(AX);
L09C1:
    /* 09C1  mov	di,_upk_ptr_c_off */
    DI = rw(pDS, 0x4DFE);
L09C5:
    /* 09C5  mov	si,_upk_ptr_a_off */
    SI = rw(pDS, 0x4DF6);
L09C9:
    /* 09C9  mov	ax,_upk_ptr_a_seg */
    AX = rw(pDS, 0x4DF8);
L09CC:
    /* 09CC  mov	ds,ax */
    SET_DS(AX);
L09CE: /* bm_tail_loop */
    /* 09CE  mov	ax,[si+2] */
    AX = rw(pDS, SI + 0x2);
L09D1:
    /* 09D1  mov	es:[di+2],ax */
    ww(pES, DI + 0x2, AX);
L09D5:
    /* 09D5  mov	ax,[si] */
    AX = rw(pDS, SI);
L09D7:
    /* 09D7  mov	es:[di],ax */
    ww(pES, DI, AX);
L09DA:
    /* 09DA  add	si,4 */
    SI = (uint16_t)(SI + 0x4);
L09DD:
    /* 09DD  push	di */
    push16(DI);
L09DE:
    /* 09DE  push	bp */
    push16(BP);
L09DF:
    /* 09DF  push	es */
    push16(asm_es);
L09E0:
    /* 09E0  mov	ax,ds */
    AX = asm_ds;
L09E2:
    /* 09E2  mov	es,ax */
    SET_ES(AX);
L09E4:
    /* 09E4  mov	di,si */
    DI = SI;
L09E6:
    /* 09E6  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x09EB)) != 0) return c;
L09EB:
    /* 09EB  mov	ds,dx */
    SET_DS(DX);
L09ED:
    /* 09ED  mov	si,ax */
    SI = AX;
L09EF:
    /* 09EF  pop	es */
    SET_ES(pop16());
L09F0:
    /* 09F0  pop	bp */
    BP = pop16();
L09F1:
    /* 09F1  pop	di */
    DI = pop16();
L09F2:
    /* 09F2  add	di,4 */
    DI = (uint16_t)(DI + 0x4);
L09F5:
    /* 09F5  call	far ptr _farptr_norm_far */
    if ((c = asm_callf(ASM_JMP(0x0CDA, 0x0089), 0x0C28 + PORT_LOAD_SEG, 0x09FA)) != 0) return c;
L09FA:
    /* 09FA  mov	es,dx */
    SET_ES(DX);
L09FC:
    /* 09FC  mov	di,ax */
    DI = AX;
L09FE:
    /* 09FE  loop	bm_tail_loop */
    if (--CX) goto L09CE;
L0A00:
    /* 0A00  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L0A03:
    /* 0A03  mov	ds,ax */
    SET_DS(AX);
L0A05:
    /* 0A05  mov	ax,1 */
    AX = 0x1;
L0A08:
    /* 0A08  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L0A09: /* _upk_check_header */
    /* 0A09  mov	ax,_upk_inlen_hi */
    AX = rw(pDS, 0x4E2A);
L0A0C:
    /* 0A0C  push	ax */
    push16(AX);
L0A0D:
    /* 0A0D  mov	ax,_upk_inlen_lo */
    AX = rw(pDS, 0x4E28);
L0A10:
    /* 0A10  push	ax */
    push16(AX);
L0A11:
    /* 0A11  mov	ax,_upk_limit_seg */
    AX = rw(pDS, 0x4E0C);
L0A14:
    /* 0A14  push	ax */
    push16(AX);
L0A15:
    /* 0A15  mov	ax,_upk_limit_off */
    AX = rw(pDS, 0x4E0A);
L0A18:
    /* 0A18  push	ax */
    push16(AX);
L0A19:
    /* 0A19  mov	ax,_upk_buf_seg */
    AX = rw(pDS, 0x4E10);
L0A1C:
    /* 0A1C  mov	es,ax */
    SET_ES(AX);
L0A1E:
    /* 0A1E  push	ax */
    push16(AX);
L0A1F:
    /* 0A1F  mov	ax,_upk_buf_off */
    AX = rw(pDS, 0x4E0E);
L0A22:
    /* 0A22  mov	di,ax */
    DI = AX;
L0A24:
    /* 0A24  push	ax */
    push16(AX);
L0A25:
    /* 0A25  mov	ax,es:[di] */
    AX = rw(pES, DI);
L0A28:
    /* 0A28  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0A2A:
    /* 0A2A  mov	bx,es:[di+UPKHDR_SIZE_LO] */
    BX = rw(pES, DI + 0x2);
L0A2E:
    /* 0A2E  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0A30:
    /* 0A30  mov	_upk_size_hi,ax */
    ww(pDS, 0x4E26, AX);
L0A33:
    /* 0A33  mov	_upk_size_lo,bx */
    ww(pDS, 0x4E24, BX);
L0A37:
    /* 0A37  mov	_upk_outlen_hi,ax */
    ww(pDS, 0x4E35, AX);
L0A3A:
    /* 0A3A  mov	_upk_outlen_lo,bx */
    ww(pDS, 0x4E33, BX);
L0A3E:
    /* 0A3E  cmp	ax,UPK_SIZE_HI_MAX */
    sub16(AX, 0xF, 0);
L0A41:
    /* 0A41  ja	bad */
    if (!CF && !ZF) goto L0AB6;
L0A43:
    /* 0A43  nop */
    ;
L0A44:
    /* 0A44  nop */
    ;
L0A45:
    /* 0A45  nop */
    ;
L0A46:
    /* 0A46  cmp	ax,UPK_SIZE_HI_MAX */
    sub16(AX, 0xF, 0);
L0A49:
    /* 0A49  jne	short ok1 */
    if (!ZF) goto L0A50;
L0A4B:
    /* 0A4B  cmp	bx,-1 */
    sub16(BX, 0xFFFF, 0);
L0A4E:
    /* 0A4E  ja	short bad */
    if (!CF && !ZF) goto L0AB6;
L0A50: /* ok1 */
    /* 0A50  mov	ax,es:[di+UPKHDR_AUX_HI] */
    AX = rw(pES, DI + 0x6);
L0A54:
    /* 0A54  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0A56:
    /* 0A56  mov	bx,es:[di+UPKHDR_AUX_LO] */
    BX = rw(pES, DI + 0x4);
L0A5A:
    /* 0A5A  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0A5C:
    /* 0A5C  mov	_upk_aux_hi,ax */
    ww(pDS, 0x4E20, AX);
L0A5F:
    /* 0A5F  mov	_upk_aux_lo,bx */
    ww(pDS, 0x4E1E, BX);
L0A63:
    /* 0A63  mov	ax,es:[di+UPKHDR_TYPE] */
    AX = rw(pES, DI + 0x8);
L0A67:
    /* 0A67  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0A69:
    /* 0A69  mov	_upk_type,ax */
    ww(pDS, 0x4E31, AX);
L0A6C:
    /* 0A6C  mov	si,ax */
    SI = AX;
L0A6E:
    /* 0A6E  and	si,UPK_TYPE_INDEX_MASK */
    SI = (uint16_t)(SI & 0x3F);
L0A71:
    /* 0A71  cmp	si,1Eh */
    sub16(SI, 0x1E, 0);
L0A74:
    /* 0A74  ja	short bad */
    if (!CF && !ZF) goto L0AB6;
L0A76:
    /* 0A76  add	si,si */
    SI = (uint16_t)(SI + SI);
L0A78:
    /* 0A78  mov	bx,[si+_upk_type_ok] */
    BX = rw(pDS, SI + 0x4E5B);
L0A7C:
    /* 0A7C  xchg	bh,bl */
    { uint8_t t_ = BL;
    BL = BH;
    BH = t_; }
L0A7E:
    /* 0A7E  cmp	bx,0 */
    sub16(BX, 0x0, 0);
L0A81:
    /* 0A81  jl	short bad */
    if (SF != OF) goto L0AB6;
L0A83:
    /* 0A83  mov	si,ax */
    SI = AX;
L0A85:
    /* 0A85  and	si,UPK_TYPE_RESERVED */
    SI = logic16((uint16_t)(SI & 0x7F00));
L0A89:
    /* 0A89  jne	short bad */
    if (!ZF) goto L0AB6;
L0A8B:
    /* 0A8B  mov	bx,_upk_size_hi */
    BX = rw(pDS, 0x4E26);
L0A8F:
    /* 0A8F  mov	ax,_upk_size_lo */
    AX = rw(pDS, 0x4E24);
L0A92:
    /* 0A92  mov	si,_upk_type */
    SI = rw(pDS, 0x4E31);
L0A96:
    /* 0A96  xor	si,bx */
    SI = (uint16_t)(SI ^ BX);
L0A98:
    /* 0A98  xor	si,ax */
    SI = (uint16_t)(SI ^ AX);
L0A9A:
    /* 0A9A  mov	_upk_size_hi,bx */
    ww(pDS, 0x4E26, BX);
L0A9E:
    /* 0A9E  mov	_upk_size_lo,ax */
    ww(pDS, 0x4E24, AX);
L0AA1:
    /* 0AA1  mov	ax,_upk_aux_hi */
    AX = rw(pDS, 0x4E20);
L0AA4:
    /* 0AA4  mov	bx,_upk_aux_lo */
    BX = rw(pDS, 0x4E1E);
L0AA8:
    /* 0AA8  xor	si,bx */
    SI = (uint16_t)(SI ^ BX);
L0AAA:
    /* 0AAA  xor	si,ax */
    SI = (uint16_t)(SI ^ AX);
L0AAC:
    /* 0AAC  mov	ax,es:[di+UPKHDR_CHECK] */
    AX = rw(pES, DI + 0xA);
L0AB0:
    /* 0AB0  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L0AB2:
    /* 0AB2  cmp	si,ax */
    sub16(SI, AX, 0);
L0AB4:
    /* 0AB4  je	short done */
    if (ZF) goto L0AB7;
L0AB6: /* bad */
    /* 0AB6  stc */
    CF = 1;
L0AB7: /* done */
    /* 0AB7  pop	ax */
    AX = pop16();
L0AB8:
    /* 0AB8  mov	_upk_buf_off,ax */
    ww(pDS, 0x4E0E, AX);
L0ABB:
    /* 0ABB  pop	ax */
    AX = pop16();
L0ABC:
    /* 0ABC  mov	_upk_buf_seg,ax */
    ww(pDS, 0x4E10, AX);
L0ABF:
    /* 0ABF  pop	ax */
    AX = pop16();
L0AC0:
    /* 0AC0  mov	_upk_limit_off,ax */
    ww(pDS, 0x4E0A, AX);
L0AC3:
    /* 0AC3  pop	ax */
    AX = pop16();
L0AC4:
    /* 0AC4  mov	_upk_limit_seg,ax */
    ww(pDS, 0x4E0C, AX);
L0AC7:
    /* 0AC7  pop	ax */
    AX = pop16();
L0AC8:
    /* 0AC8  mov	_upk_inlen_lo,ax */
    ww(pDS, 0x4E28, AX);
L0ACB:
    /* 0ACB  pop	ax */
    AX = pop16();
L0ACC:
    /* 0ACC  mov	_upk_inlen_hi,ax */
    ww(pDS, 0x4E2A, AX);
L0ACF:
    /* 0ACF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
