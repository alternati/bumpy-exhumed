/* music.c: replaces src/sound/MUSIC.ASM (MUSIC, 80AC..927C of its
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

uint32_t asm_mod_MUSIC(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x80AC: goto L80AC;
    case 0x80AD: goto L80AD;
    case 0x80AF: goto L80AF;
    case 0x80B2: goto L80B2;
    case 0x80B5: goto L80B5;
    case 0x80B6: goto L80B6;
    case 0x80BB: goto L80BB;
    case 0x80BC: goto L80BC;
    case 0x80BD: goto L80BD;
    case 0x80BF: goto L80BF;
    case 0x80C2: goto L80C2;
    case 0x80C5: goto L80C5;
    case 0x80C6: goto L80C6;
    case 0x80CB: goto L80CB;
    case 0x85B5: goto L85B5;
    case 0x85B6: goto L85B6;
    case 0x85BB: goto L85BB;
    case 0x85BE: goto L85BE;
    case 0x85C0: goto L85C0;
    case 0x85C3: goto L85C3;
    case 0x85C5: goto L85C5;
    case 0x85C8: goto L85C8;
    case 0x85CA: goto L85CA;
    case 0x85CD: goto L85CD;
    case 0x85CF: goto L85CF;
    case 0x85D2: goto L85D2;
    case 0x85D4: goto L85D4;
    case 0x85D7: goto L85D7;
    case 0x85D9: goto L85D9;
    case 0x85DA: goto L85DA;
    case 0x85DB: goto L85DB;
    case 0x85DC: goto L85DC;
    case 0x85E0: goto L85E0;
    case 0x85E3: goto L85E3;
    case 0x85E5: goto L85E5;
    case 0x85E8: goto L85E8;
    case 0x85EA: goto L85EA;
    case 0x85ED: goto L85ED;
    case 0x85EF: goto L85EF;
    case 0x85F2: goto L85F2;
    case 0x85F4: goto L85F4;
    case 0x85F7: goto L85F7;
    case 0x85F9: goto L85F9;
    case 0x85FC: goto L85FC;
    case 0x85FE: goto L85FE;
    case 0x85FF: goto L85FF;
    case 0x8600: goto L8600;
    case 0x8601: goto L8601;
    case 0x8606: goto L8606;
    case 0x8609: goto L8609;
    case 0x860B: goto L860B;
    case 0x860E: goto L860E;
    case 0x8610: goto L8610;
    case 0x8613: goto L8613;
    case 0x8615: goto L8615;
    case 0x8618: goto L8618;
    case 0x861A: goto L861A;
    case 0x861D: goto L861D;
    case 0x861F: goto L861F;
    case 0x8622: goto L8622;
    case 0x8624: goto L8624;
    case 0x8625: goto L8625;
    case 0x8626: goto L8626;
    case 0x8627: goto L8627;
    case 0x862C: goto L862C;
    case 0x862F: goto L862F;
    case 0x8631: goto L8631;
    case 0x8634: goto L8634;
    case 0x8636: goto L8636;
    case 0x8639: goto L8639;
    case 0x863B: goto L863B;
    case 0x863E: goto L863E;
    case 0x8640: goto L8640;
    case 0x8643: goto L8643;
    case 0x8645: goto L8645;
    case 0x8648: goto L8648;
    case 0x864A: goto L864A;
    case 0x864B: goto L864B;
    case 0x864C: goto L864C;
    case 0x864D: goto L864D;
    case 0x864E: goto L864E;
    case 0x864F: goto L864F;
    case 0x8650: goto L8650;
    case 0x8651: goto L8651;
    case 0x8652: goto L8652;
    case 0x8657: goto L8657;
    case 0x8659: goto L8659;
    case 0x865C: goto L865C;
    case 0x865E: goto L865E;
    case 0x8660: goto L8660;
    case 0x8665: goto L8665;
    case 0x8667: goto L8667;
    case 0x866C: goto L866C;
    case 0x866D: goto L866D;
    case 0x866E: goto L866E;
    case 0x866F: goto L866F;
    case 0x8670: goto L8670;
    case 0x8671: goto L8671;
    case 0x8672: goto L8672;
    case 0x8673: goto L8673;
    case 0x8674: goto L8674;
    case 0x8675: goto L8675;
    case 0x8676: goto L8676;
    case 0x8679: goto L8679;
    case 0x867C: goto L867C;
    case 0x867D: goto L867D;
    case 0x867E: goto L867E;
    case 0x867F: goto L867F;
    case 0x8680: goto L8680;
    case 0x8681: goto L8681;
    case 0x8682: goto L8682;
    case 0x8683: goto L8683;
    case 0x8684: goto L8684;
    case 0x8685: goto L8685;
    case 0x868A: goto L868A;
    case 0x868C: goto L868C;
    case 0x868D: goto L868D;
    case 0x868E: goto L868E;
    case 0x8691: goto L8691;
    case 0x8693: goto L8693;
    case 0x8696: goto L8696;
    case 0x8699: goto L8699;
    case 0x869A: goto L869A;
    case 0x869C: goto L869C;
    case 0x869F: goto L869F;
    case 0x86A3: goto L86A3;
    case 0x86A7: goto L86A7;
    case 0x86AA: goto L86AA;
    case 0x86AC: goto L86AC;
    case 0x86AD: goto L86AD;
    case 0x86AE: goto L86AE;
    case 0x86AF: goto L86AF;
    case 0x86B0: goto L86B0;
    case 0x86B2: goto L86B2;
    case 0x86B3: goto L86B3;
    case 0x86B6: goto L86B6;
    case 0x86B8: goto L86B8;
    case 0x86BB: goto L86BB;
    case 0x86BD: goto L86BD;
    case 0x86BE: goto L86BE;
    case 0x86C0: goto L86C0;
    case 0x86C3: goto L86C3;
    case 0x86C5: goto L86C5;
    case 0x86C8: goto L86C8;
    case 0x86CB: goto L86CB;
    case 0x86CE: goto L86CE;
    case 0x86D0: goto L86D0;
    case 0x86D4: goto L86D4;
    case 0x86D8: goto L86D8;
    case 0x86DC: goto L86DC;
    case 0x86DD: goto L86DD;
    case 0x86DE: goto L86DE;
    case 0x86DF: goto L86DF;
    case 0x86E0: goto L86E0;
    case 0x86E2: goto L86E2;
    case 0x86E3: goto L86E3;
    case 0x86E4: goto L86E4;
    case 0x86E5: goto L86E5;
    case 0x86E6: goto L86E6;
    case 0x86E7: goto L86E7;
    case 0x86E8: goto L86E8;
    case 0x86E9: goto L86E9;
    case 0x86EA: goto L86EA;
    case 0x86EB: goto L86EB;
    case 0x86EC: goto L86EC;
    case 0x86ED: goto L86ED;
    case 0x86F1: goto L86F1;
    case 0x86F4: goto L86F4;
    case 0x86F6: goto L86F6;
    case 0x86FB: goto L86FB;
    case 0x8700: goto L8700;
    case 0x8702: goto L8702;
    case 0x8704: goto L8704;
    case 0x8706: goto L8706;
    case 0x8708: goto L8708;
    case 0x8709: goto L8709;
    case 0x870C: goto L870C;
    case 0x870E: goto L870E;
    case 0x8710: goto L8710;
    case 0x8713: goto L8713;
    case 0x8716: goto L8716;
    case 0x8719: goto L8719;
    case 0x871C: goto L871C;
    case 0x871D: goto L871D;
    case 0x871E: goto L871E;
    case 0x871F: goto L871F;
    case 0x8720: goto L8720;
    case 0x8721: goto L8721;
    case 0x8722: goto L8722;
    case 0x8723: goto L8723;
    case 0x8724: goto L8724;
    case 0x8725: goto L8725;
    case 0x8726: goto L8726;
    case 0x8729: goto L8729;
    case 0x872A: goto L872A;
    case 0x872B: goto L872B;
    case 0x872C: goto L872C;
    case 0x872D: goto L872D;
    case 0x872E: goto L872E;
    case 0x8730: goto L8730;
    case 0x8733: goto L8733;
    case 0x8734: goto L8734;
    case 0x8736: goto L8736;
    case 0x8739: goto L8739;
    case 0x873B: goto L873B;
    case 0x873C: goto L873C;
    case 0x873D: goto L873D;
    case 0x873E: goto L873E;
    case 0x8740: goto L8740;
    case 0x8742: goto L8742;
    case 0x8743: goto L8743;
    case 0x8745: goto L8745;
    case 0x8747: goto L8747;
    case 0x8749: goto L8749;
    case 0x874B: goto L874B;
    case 0x874D: goto L874D;
    case 0x874F: goto L874F;
    case 0x8751: goto L8751;
    case 0x8754: goto L8754;
    case 0x8756: goto L8756;
    case 0x8759: goto L8759;
    case 0x875B: goto L875B;
    case 0x875E: goto L875E;
    case 0x8760: goto L8760;
    case 0x8761: goto L8761;
    case 0x8763: goto L8763;
    case 0x8765: goto L8765;
    case 0x8766: goto L8766;
    case 0x876A: goto L876A;
    case 0x876B: goto L876B;
    case 0x876D: goto L876D;
    case 0x8771: goto L8771;
    case 0x8773: goto L8773;
    case 0x8775: goto L8775;
    case 0x8777: goto L8777;
    case 0x8778: goto L8778;
    case 0x877B: goto L877B;
    case 0x877D: goto L877D;
    case 0x8782: goto L8782;
    case 0x8784: goto L8784;
    case 0x8786: goto L8786;
    case 0x8788: goto L8788;
    case 0x8789: goto L8789;
    case 0x878E: goto L878E;
    case 0x8790: goto L8790;
    case 0x8792: goto L8792;
    case 0x8794: goto L8794;
    case 0x8796: goto L8796;
    case 0x8799: goto L8799;
    case 0x879B: goto L879B;
    case 0x879D: goto L879D;
    case 0x87A0: goto L87A0;
    case 0x87A1: goto L87A1;
    case 0x87A2: goto L87A2;
    case 0x87A7: goto L87A7;
    case 0x87AA: goto L87AA;
    case 0x87AD: goto L87AD;
    case 0x87B0: goto L87B0;
    case 0x87B2: goto L87B2;
    case 0x87B5: goto L87B5;
    case 0x87B9: goto L87B9;
    case 0x87BD: goto L87BD;
    case 0x87C0: goto L87C0;
    case 0x87C2: goto L87C2;
    case 0x87C6: goto L87C6;
    case 0x87C7: goto L87C7;
    case 0x87C8: goto L87C8;
    case 0x87C9: goto L87C9;
    case 0x87CA: goto L87CA;
    case 0x87CC: goto L87CC;
    case 0x87CD: goto L87CD;
    case 0x87CE: goto L87CE;
    case 0x87D0: goto L87D0;
    case 0x87D1: goto L87D1;
    case 0x87D2: goto L87D2;
    case 0x87D3: goto L87D3;
    case 0x87D4: goto L87D4;
    case 0x87D7: goto L87D7;
    case 0x87DB: goto L87DB;
    case 0x87DE: goto L87DE;
    case 0x87E2: goto L87E2;
    case 0x87E4: goto L87E4;
    case 0x87E8: goto L87E8;
    case 0x87EB: goto L87EB;
    case 0x87F0: goto L87F0;
    case 0x87F2: goto L87F2;
    case 0x87F6: goto L87F6;
    case 0x87F9: goto L87F9;
    case 0x87FB: goto L87FB;
    case 0x87FD: goto L87FD;
    case 0x8800: goto L8800;
    case 0x8803: goto L8803;
    case 0x8804: goto L8804;
    case 0x8805: goto L8805;
    case 0x8806: goto L8806;
    case 0x8807: goto L8807;
    case 0x8808: goto L8808;
    case 0x8809: goto L8809;
    case 0x880D: goto L880D;
    case 0x880F: goto L880F;
    case 0x8810: goto L8810;
    case 0x8811: goto L8811;
    case 0x8812: goto L8812;
    case 0x8813: goto L8813;
    case 0x8814: goto L8814;
    case 0x8818: goto L8818;
    case 0x881A: goto L881A;
    case 0x881B: goto L881B;
    case 0x881C: goto L881C;
    case 0x881D: goto L881D;
    case 0x881E: goto L881E;
    case 0x881F: goto L881F;
    case 0x8822: goto L8822;
    case 0x8824: goto L8824;
    case 0x8825: goto L8825;
    case 0x8826: goto L8826;
    case 0x8827: goto L8827;
    case 0x8828: goto L8828;
    case 0x8829: goto L8829;
    case 0x882D: goto L882D;
    case 0x882F: goto L882F;
    case 0x8830: goto L8830;
    case 0x8831: goto L8831;
    case 0x8835: goto L8835;
    case 0x8837: goto L8837;
    case 0x8838: goto L8838;
    case 0x8839: goto L8839;
    case 0x883A: goto L883A;
    case 0x883C: goto L883C;
    case 0x883F: goto L883F;
    case 0x8841: goto L8841;
    case 0x8844: goto L8844;
    case 0x8846: goto L8846;
    case 0x884A: goto L884A;
    case 0x884B: goto L884B;
    case 0x884D: goto L884D;
    case 0x8850: goto L8850;
    case 0x8852: goto L8852;
    case 0x8856: goto L8856;
    case 0x885B: goto L885B;
    case 0x885E: goto L885E;
    case 0x8861: goto L8861;
    case 0x8862: goto L8862;
    case 0x8865: goto L8865;
    case 0x8867: goto L8867;
    case 0x8868: goto L8868;
    case 0x886B: goto L886B;
    case 0x886D: goto L886D;
    case 0x886E: goto L886E;
    case 0x8871: goto L8871;
    case 0x8873: goto L8873;
    case 0x8874: goto L8874;
    case 0x8877: goto L8877;
    case 0x8878: goto L8878;
    case 0x8879: goto L8879;
    case 0x887C: goto L887C;
    case 0x887D: goto L887D;
    case 0x887E: goto L887E;
    case 0x8880: goto L8880;
    case 0x8882: goto L8882;
    case 0x8884: goto L8884;
    case 0x8886: goto L8886;
    case 0x8889: goto L8889;
    case 0x888C: goto L888C;
    case 0x888E: goto L888E;
    case 0x8890: goto L8890;
    case 0x8891: goto L8891;
    case 0x8893: goto L8893;
    case 0x8895: goto L8895;
    case 0x8896: goto L8896;
    case 0x8898: goto L8898;
    case 0x889A: goto L889A;
    case 0x889C: goto L889C;
    case 0x889D: goto L889D;
    case 0x889F: goto L889F;
    case 0x88A1: goto L88A1;
    case 0x88A4: goto L88A4;
    case 0x88A6: goto L88A6;
    case 0x88A8: goto L88A8;
    case 0x88AA: goto L88AA;
    case 0x88AB: goto L88AB;
    case 0x88AC: goto L88AC;
    case 0x88AE: goto L88AE;
    case 0x88B0: goto L88B0;
    case 0x88B2: goto L88B2;
    case 0x88B4: goto L88B4;
    case 0x88B8: goto L88B8;
    case 0x88BA: goto L88BA;
    case 0x88BC: goto L88BC;
    case 0x88BE: goto L88BE;
    case 0x88C0: goto L88C0;
    case 0x88C2: goto L88C2;
    case 0x88C4: goto L88C4;
    case 0x88C6: goto L88C6;
    case 0x88C8: goto L88C8;
    case 0x88C9: goto L88C9;
    case 0x88CA: goto L88CA;
    case 0x88CE: goto L88CE;
    case 0x88D0: goto L88D0;
    case 0x88D2: goto L88D2;
    case 0x88D4: goto L88D4;
    case 0x88D6: goto L88D6;
    case 0x88D8: goto L88D8;
    case 0x88DA: goto L88DA;
    case 0x88DC: goto L88DC;
    case 0x88DE: goto L88DE;
    case 0x88DF: goto L88DF;
    case 0x88E1: goto L88E1;
    case 0x88E3: goto L88E3;
    case 0x88E4: goto L88E4;
    case 0x88E5: goto L88E5;
    case 0x88E8: goto L88E8;
    case 0x88EB: goto L88EB;
    case 0x88ED: goto L88ED;
    case 0x88EF: goto L88EF;
    case 0x88F2: goto L88F2;
    case 0x88F5: goto L88F5;
    case 0x88F7: goto L88F7;
    case 0x88FA: goto L88FA;
    case 0x88FB: goto L88FB;
    case 0x88FE: goto L88FE;
    case 0x88FF: goto L88FF;
    case 0x8902: goto L8902;
    case 0x8904: goto L8904;
    case 0x8906: goto L8906;
    case 0x8907: goto L8907;
    case 0x890A: goto L890A;
    case 0x890B: goto L890B;
    case 0x890E: goto L890E;
    case 0x8910: goto L8910;
    case 0x8912: goto L8912;
    case 0x8916: goto L8916;
    case 0x8919: goto L8919;
    case 0x891B: goto L891B;
    case 0x891D: goto L891D;
    case 0x891E: goto L891E;
    case 0x8921: goto L8921;
    case 0x8924: goto L8924;
    case 0x8927: goto L8927;
    case 0x8929: goto L8929;
    case 0x892C: goto L892C;
    case 0x892F: goto L892F;
    case 0x8930: goto L8930;
    case 0x8932: goto L8932;
    case 0x8935: goto L8935;
    case 0x8936: goto L8936;
    case 0x8939: goto L8939;
    case 0x893B: goto L893B;
    case 0x893D: goto L893D;
    case 0x893E: goto L893E;
    case 0x8941: goto L8941;
    case 0x8943: goto L8943;
    case 0x8945: goto L8945;
    case 0x8947: goto L8947;
    case 0x894A: goto L894A;
    case 0x894C: goto L894C;
    case 0x894E: goto L894E;
    case 0x8952: goto L8952;
    case 0x8955: goto L8955;
    case 0x8957: goto L8957;
    case 0x8959: goto L8959;
    case 0x895B: goto L895B;
    case 0x895C: goto L895C;
    case 0x895F: goto L895F;
    case 0x8962: goto L8962;
    case 0x8965: goto L8965;
    case 0x8968: goto L8968;
    case 0x896B: goto L896B;
    case 0x896D: goto L896D;
    case 0x8971: goto L8971;
    case 0x8975: goto L8975;
    case 0x8977: goto L8977;
    case 0x8978: goto L8978;
    case 0x897B: goto L897B;
    case 0x897D: goto L897D;
    case 0x8980: goto L8980;
    case 0x8983: goto L8983;
    case 0x8986: goto L8986;
    case 0x8988: goto L8988;
    case 0x898B: goto L898B;
    case 0x898E: goto L898E;
    case 0x898F: goto L898F;
    case 0x8992: goto L8992;
    case 0x8995: goto L8995;
    case 0x8996: goto L8996;
    case 0x8998: goto L8998;
    case 0x8999: goto L8999;
    case 0x899D: goto L899D;
    case 0x899F: goto L899F;
    case 0x89A1: goto L89A1;
    case 0x89A5: goto L89A5;
    case 0x89A7: goto L89A7;
    case 0x89A8: goto L89A8;
    case 0x89A9: goto L89A9;
    case 0x89AC: goto L89AC;
    case 0x89AE: goto L89AE;
    case 0x89B1: goto L89B1;
    case 0x89B4: goto L89B4;
    case 0x89B5: goto L89B5;
    case 0x89B8: goto L89B8;
    case 0x89B9: goto L89B9;
    case 0x89BA: goto L89BA;
    case 0x89BD: goto L89BD;
    case 0x89BF: goto L89BF;
    case 0x89C2: goto L89C2;
    case 0x89C5: goto L89C5;
    case 0x89C8: goto L89C8;
    case 0x89CB: goto L89CB;
    case 0x89CC: goto L89CC;
    case 0x89CF: goto L89CF;
    case 0x89D0: goto L89D0;
    case 0x89D1: goto L89D1;
    case 0x89D4: goto L89D4;
    case 0x89D6: goto L89D6;
    case 0x89D9: goto L89D9;
    case 0x89DB: goto L89DB;
    case 0x89DD: goto L89DD;
    case 0x89E0: goto L89E0;
    case 0x89E1: goto L89E1;
    case 0x89E2: goto L89E2;
    case 0x89E3: goto L89E3;
    case 0x89E5: goto L89E5;
    case 0x89E8: goto L89E8;
    case 0x89E9: goto L89E9;
    case 0x89EB: goto L89EB;
    case 0x89ED: goto L89ED;
    case 0x89EF: goto L89EF;
    case 0x89F0: goto L89F0;
    case 0x89F2: goto L89F2;
    case 0x89F3: goto L89F3;
    case 0x89F4: goto L89F4;
    case 0x89F5: goto L89F5;
    case 0x89F6: goto L89F6;
    case 0x89F9: goto L89F9;
    case 0x89FB: goto L89FB;
    case 0x89FF: goto L89FF;
    case 0x8A00: goto L8A00;
    case 0x8A05: goto L8A05;
    case 0x8A07: goto L8A07;
    case 0x8A09: goto L8A09;
    case 0x8A0B: goto L8A0B;
    case 0x8A0D: goto L8A0D;
    case 0x8A0E: goto L8A0E;
    case 0x8A10: goto L8A10;
    case 0x8A11: goto L8A11;
    case 0x8A14: goto L8A14;
    case 0x8A17: goto L8A17;
    case 0x8A1A: goto L8A1A;
    case 0x8A1D: goto L8A1D;
    case 0x8A20: goto L8A20;
    case 0x8A21: goto L8A21;
    case 0x8A22: goto L8A22;
    case 0x8A23: goto L8A23;
    case 0x8A24: goto L8A24;
    case 0x8A25: goto L8A25;
    case 0x8A27: goto L8A27;
    case 0x8A2A: goto L8A2A;
    case 0x8A2C: goto L8A2C;
    case 0x8A2E: goto L8A2E;
    case 0x8A30: goto L8A30;
    case 0x8A32: goto L8A32;
    case 0x8A34: goto L8A34;
    case 0x8A36: goto L8A36;
    case 0x8A38: goto L8A38;
    case 0x8A39: goto L8A39;
    case 0x8A3A: goto L8A3A;
    case 0x8A3B: goto L8A3B;
    case 0x8A3C: goto L8A3C;
    case 0x8A3F: goto L8A3F;
    case 0x8A41: goto L8A41;
    case 0x8A42: goto L8A42;
    case 0x8A43: goto L8A43;
    case 0x8A44: goto L8A44;
    case 0x8A4B: goto L8A4B;
    case 0x8A4E: goto L8A4E;
    case 0x8A50: goto L8A50;
    case 0x8A52: goto L8A52;
    case 0x8A55: goto L8A55;
    case 0x8A57: goto L8A57;
    case 0x8A5A: goto L8A5A;
    case 0x8A5C: goto L8A5C;
    case 0x8A5F: goto L8A5F;
    case 0x8A61: goto L8A61;
    case 0x8A63: goto L8A63;
    case 0x8A64: goto L8A64;
    case 0x8A65: goto L8A65;
    case 0x8A67: goto L8A67;
    case 0x8A6A: goto L8A6A;
    case 0x8A6C: goto L8A6C;
    case 0x8A6F: goto L8A6F;
    case 0x8A71: goto L8A71;
    case 0x8A74: goto L8A74;
    case 0x8A75: goto L8A75;
    case 0x8A76: goto L8A76;
    case 0x8A77: goto L8A77;
    case 0x8A78: goto L8A78;
    case 0x8A79: goto L8A79;
    case 0x8A7E: goto L8A7E;
    case 0x8A80: goto L8A80;
    case 0x8A83: goto L8A83;
    case 0x8A86: goto L8A86;
    case 0x8A87: goto L8A87;
    case 0x8A89: goto L8A89;
    case 0x8A8B: goto L8A8B;
    case 0x8A8D: goto L8A8D;
    case 0x8A8F: goto L8A8F;
    case 0x8A90: goto L8A90;
    case 0x8A93: goto L8A93;
    case 0x8A96: goto L8A96;
    case 0x8A99: goto L8A99;
    case 0x8A9A: goto L8A9A;
    case 0x8A9C: goto L8A9C;
    case 0x8A9E: goto L8A9E;
    case 0x8AA0: goto L8AA0;
    case 0x8AA3: goto L8AA3;
    case 0x8AA4: goto L8AA4;
    case 0x8AA6: goto L8AA6;
    case 0x8AA8: goto L8AA8;
    case 0x8AAB: goto L8AAB;
    case 0x8AAE: goto L8AAE;
    case 0x8AAF: goto L8AAF;
    case 0x8AB1: goto L8AB1;
    case 0x8AB3: goto L8AB3;
    case 0x8AB5: goto L8AB5;
    case 0x8AB8: goto L8AB8;
    case 0x8ABA: goto L8ABA;
    case 0x8ABB: goto L8ABB;
    case 0x8ABD: goto L8ABD;
    case 0x8ABE: goto L8ABE;
    case 0x8AC0: goto L8AC0;
    case 0x8AC6: goto L8AC6;
    case 0x8AC7: goto L8AC7;
    case 0x8AC8: goto L8AC8;
    case 0x8AC9: goto L8AC9;
    case 0x8ACA: goto L8ACA;
    case 0x8ACD: goto L8ACD;
    case 0x8ACF: goto L8ACF;
    case 0x8AD0: goto L8AD0;
    case 0x8AD1: goto L8AD1;
    case 0x8AD2: goto L8AD2;
    case 0x8AD3: goto L8AD3;
    case 0x8AD4: goto L8AD4;
    case 0x8AD7: goto L8AD7;
    case 0x8ADA: goto L8ADA;
    case 0x8ADC: goto L8ADC;
    case 0x8ADE: goto L8ADE;
    case 0x8AE1: goto L8AE1;
    case 0x8AE3: goto L8AE3;
    case 0x8AE6: goto L8AE6;
    case 0x8AE8: goto L8AE8;
    case 0x8AEB: goto L8AEB;
    case 0x8AED: goto L8AED;
    case 0x8AEF: goto L8AEF;
    case 0x8AF1: goto L8AF1;
    case 0x8AF2: goto L8AF2;
    case 0x8AF3: goto L8AF3;
    case 0x8AF4: goto L8AF4;
    case 0x8AF5: goto L8AF5;
    case 0x8AF6: goto L8AF6;
    case 0x8AF7: goto L8AF7;
    case 0x8AF8: goto L8AF8;
    case 0x8AF9: goto L8AF9;
    case 0x8AFB: goto L8AFB;
    case 0x8AFC: goto L8AFC;
    case 0x8AFE: goto L8AFE;
    case 0x8B01: goto L8B01;
    case 0x8B02: goto L8B02;
    case 0x8B03: goto L8B03;
    case 0x8B04: goto L8B04;
    case 0x8B05: goto L8B05;
    case 0x8B07: goto L8B07;
    case 0x8B08: goto L8B08;
    case 0x8B0B: goto L8B0B;
    case 0x8B0C: goto L8B0C;
    case 0x8B0D: goto L8B0D;
    case 0x8B0E: goto L8B0E;
    case 0x8B10: goto L8B10;
    case 0x8B12: goto L8B12;
    case 0x8B17: goto L8B17;
    case 0x8B1A: goto L8B1A;
    case 0x8B1C: goto L8B1C;
    case 0x8B1F: goto L8B1F;
    case 0x8B22: goto L8B22;
    case 0x8B24: goto L8B24;
    case 0x8B25: goto L8B25;
    case 0x8B28: goto L8B28;
    case 0x8B29: goto L8B29;
    case 0x8B2A: goto L8B2A;
    case 0x8B2D: goto L8B2D;
    case 0x8B30: goto L8B30;
    case 0x8B33: goto L8B33;
    case 0x8B35: goto L8B35;
    case 0x8B38: goto L8B38;
    case 0x8B3A: goto L8B3A;
    case 0x8B40: goto L8B40;
    case 0x8B43: goto L8B43;
    case 0x8B45: goto L8B45;
    case 0x8B46: goto L8B46;
    case 0x8B49: goto L8B49;
    case 0x8B4C: goto L8B4C;
    case 0x8B4F: goto L8B4F;
    case 0x8B52: goto L8B52;
    case 0x8B55: goto L8B55;
    case 0x8B58: goto L8B58;
    case 0x8B5B: goto L8B5B;
    case 0x8B5E: goto L8B5E;
    case 0x8B61: goto L8B61;
    case 0x8B64: goto L8B64;
    case 0x8B67: goto L8B67;
    case 0x8B6A: goto L8B6A;
    case 0x8B6B: goto L8B6B;
    case 0x8B6C: goto L8B6C;
    case 0x8B6D: goto L8B6D;
    case 0x8B6E: goto L8B6E;
    case 0x8B6F: goto L8B6F;
    case 0x8B70: goto L8B70;
    case 0x8B71: goto L8B71;
    case 0x8B72: goto L8B72;
    case 0x8B74: goto L8B74;
    case 0x8B76: goto L8B76;
    case 0x8B79: goto L8B79;
    case 0x8B7A: goto L8B7A;
    case 0x8B7B: goto L8B7B;
    case 0x8B7C: goto L8B7C;
    case 0x8B7D: goto L8B7D;
    case 0x8B7E: goto L8B7E;
    case 0x8B7F: goto L8B7F;
    case 0x8B80: goto L8B80;
    case 0x8B81: goto L8B81;
    case 0x8B82: goto L8B82;
    case 0x8B83: goto L8B83;
    case 0x8B84: goto L8B84;
    case 0x8B85: goto L8B85;
    case 0x8B88: goto L8B88;
    case 0x8B8A: goto L8B8A;
    case 0x8B8E: goto L8B8E;
    case 0x8B91: goto L8B91;
    case 0x8B93: goto L8B93;
    case 0x8B95: goto L8B95;
    case 0x8B97: goto L8B97;
    case 0x8B99: goto L8B99;
    case 0x8B9B: goto L8B9B;
    case 0x8B9D: goto L8B9D;
    case 0x8B9F: goto L8B9F;
    case 0x8BA1: goto L8BA1;
    case 0x8BA3: goto L8BA3;
    case 0x8BA5: goto L8BA5;
    case 0x8BA7: goto L8BA7;
    case 0x8BA9: goto L8BA9;
    case 0x8BAB: goto L8BAB;
    case 0x8BAD: goto L8BAD;
    case 0x8BAF: goto L8BAF;
    case 0x8BB2: goto L8BB2;
    case 0x8BB4: goto L8BB4;
    case 0x8BB6: goto L8BB6;
    case 0x8BB8: goto L8BB8;
    case 0x8BB9: goto L8BB9;
    case 0x8BBA: goto L8BBA;
    case 0x8BBC: goto L8BBC;
    case 0x8BBD: goto L8BBD;
    case 0x8BBE: goto L8BBE;
    case 0x8BC0: goto L8BC0;
    case 0x8BC3: goto L8BC3;
    case 0x8BC4: goto L8BC4;
    case 0x8BC5: goto L8BC5;
    case 0x8BC6: goto L8BC6;
    case 0x8BC7: goto L8BC7;
    case 0x8BC8: goto L8BC8;
    case 0x8BC9: goto L8BC9;
    case 0x8BCA: goto L8BCA;
    case 0x8BCB: goto L8BCB;
    case 0x8BCC: goto L8BCC;
    case 0x8BCD: goto L8BCD;
    case 0x8BCF: goto L8BCF;
    case 0x8BD1: goto L8BD1;
    case 0x8BD4: goto L8BD4;
    case 0x8BD5: goto L8BD5;
    case 0x8BD7: goto L8BD7;
    case 0x8BD9: goto L8BD9;
    case 0x8BDB: goto L8BDB;
    case 0x8BDE: goto L8BDE;
    case 0x8BE0: goto L8BE0;
    case 0x8BE3: goto L8BE3;
    case 0x8BE6: goto L8BE6;
    case 0x8BE9: goto L8BE9;
    case 0x8BEB: goto L8BEB;
    case 0x8BEE: goto L8BEE;
    case 0x8BF1: goto L8BF1;
    case 0x8BF4: goto L8BF4;
    case 0x8BF6: goto L8BF6;
    case 0x8BF7: goto L8BF7;
    case 0x8BF9: goto L8BF9;
    case 0x8BFB: goto L8BFB;
    case 0x8BFE: goto L8BFE;
    case 0x8BFF: goto L8BFF;
    case 0x8C01: goto L8C01;
    case 0x8C02: goto L8C02;
    case 0x8C03: goto L8C03;
    case 0x8C06: goto L8C06;
    case 0x8C08: goto L8C08;
    case 0x8C0B: goto L8C0B;
    case 0x8C0D: goto L8C0D;
    case 0x8C0F: goto L8C0F;
    case 0x8C10: goto L8C10;
    case 0x8C11: goto L8C11;
    case 0x8C13: goto L8C13;
    case 0x8C16: goto L8C16;
    case 0x8C19: goto L8C19;
    case 0x8C1C: goto L8C1C;
    case 0x8C1F: goto L8C1F;
    case 0x8C21: goto L8C21;
    case 0x8C23: goto L8C23;
    case 0x8C26: goto L8C26;
    case 0x8C28: goto L8C28;
    case 0x8C29: goto L8C29;
    case 0x8C2B: goto L8C2B;
    case 0x8C2D: goto L8C2D;
    case 0x8C30: goto L8C30;
    case 0x8C31: goto L8C31;
    case 0x8C33: goto L8C33;
    case 0x8C36: goto L8C36;
    case 0x8C39: goto L8C39;
    case 0x8C3C: goto L8C3C;
    case 0x8C3E: goto L8C3E;
    case 0x8C40: goto L8C40;
    case 0x8C42: goto L8C42;
    case 0x8C44: goto L8C44;
    case 0x8C47: goto L8C47;
    case 0x8C4A: goto L8C4A;
    case 0x8C4C: goto L8C4C;
    case 0x8C4D: goto L8C4D;
    case 0x8C4F: goto L8C4F;
    case 0x8C51: goto L8C51;
    case 0x8C54: goto L8C54;
    case 0x8C55: goto L8C55;
    case 0x8C57: goto L8C57;
    case 0x8C5A: goto L8C5A;
    case 0x8C5D: goto L8C5D;
    case 0x8C60: goto L8C60;
    case 0x8C62: goto L8C62;
    case 0x8C64: goto L8C64;
    case 0x8C66: goto L8C66;
    case 0x8C68: goto L8C68;
    case 0x8C6B: goto L8C6B;
    case 0x8C6E: goto L8C6E;
    case 0x8C70: goto L8C70;
    case 0x8C71: goto L8C71;
    case 0x8C73: goto L8C73;
    case 0x8C75: goto L8C75;
    case 0x8C78: goto L8C78;
    case 0x8C79: goto L8C79;
    case 0x8C7B: goto L8C7B;
    case 0x8C7E: goto L8C7E;
    case 0x8C81: goto L8C81;
    case 0x8C84: goto L8C84;
    case 0x8C87: goto L8C87;
    case 0x8C89: goto L8C89;
    case 0x8C8B: goto L8C8B;
    case 0x8C8E: goto L8C8E;
    case 0x8C91: goto L8C91;
    case 0x8C93: goto L8C93;
    case 0x8C95: goto L8C95;
    case 0x8C98: goto L8C98;
    case 0x8C9B: goto L8C9B;
    case 0x8C9D: goto L8C9D;
    case 0x8C9F: goto L8C9F;
    case 0x8CA2: goto L8CA2;
    case 0x8CA5: goto L8CA5;
    case 0x8CA7: goto L8CA7;
    case 0x8CA9: goto L8CA9;
    case 0x8CAC: goto L8CAC;
    case 0x8CAD: goto L8CAD;
    case 0x8CAF: goto L8CAF;
    case 0x8CB1: goto L8CB1;
    case 0x8CB4: goto L8CB4;
    case 0x8CB5: goto L8CB5;
    case 0x8CB7: goto L8CB7;
    case 0x8CBA: goto L8CBA;
    case 0x8CBD: goto L8CBD;
    case 0x8CC0: goto L8CC0;
    case 0x8CC3: goto L8CC3;
    case 0x8CC5: goto L8CC5;
    case 0x8CC7: goto L8CC7;
    case 0x8CCA: goto L8CCA;
    case 0x8CCC: goto L8CCC;
    case 0x8CCD: goto L8CCD;
    case 0x8CCF: goto L8CCF;
    case 0x8CD1: goto L8CD1;
    case 0x8CD4: goto L8CD4;
    case 0x8CD5: goto L8CD5;
    case 0x8CD7: goto L8CD7;
    case 0x8CDA: goto L8CDA;
    case 0x8CDD: goto L8CDD;
    case 0x8CE0: goto L8CE0;
    case 0x8CE2: goto L8CE2;
    case 0x8CE4: goto L8CE4;
    case 0x8CE6: goto L8CE6;
    case 0x8CE8: goto L8CE8;
    case 0x8CEB: goto L8CEB;
    case 0x8CEE: goto L8CEE;
    case 0x8CF0: goto L8CF0;
    case 0x8CF1: goto L8CF1;
    case 0x8CF3: goto L8CF3;
    case 0x8CF5: goto L8CF5;
    case 0x8CF8: goto L8CF8;
    case 0x8CF9: goto L8CF9;
    case 0x8CFB: goto L8CFB;
    case 0x8CFE: goto L8CFE;
    case 0x8D01: goto L8D01;
    case 0x8D04: goto L8D04;
    case 0x8D06: goto L8D06;
    case 0x8D08: goto L8D08;
    case 0x8D0A: goto L8D0A;
    case 0x8D0C: goto L8D0C;
    case 0x8D0F: goto L8D0F;
    case 0x8D12: goto L8D12;
    case 0x8D14: goto L8D14;
    case 0x8D15: goto L8D15;
    case 0x8D17: goto L8D17;
    case 0x8D19: goto L8D19;
    case 0x8D1C: goto L8D1C;
    case 0x8D1D: goto L8D1D;
    case 0x8D1F: goto L8D1F;
    case 0x8D22: goto L8D22;
    case 0x8D25: goto L8D25;
    case 0x8D28: goto L8D28;
    case 0x8D2B: goto L8D2B;
    case 0x8D2D: goto L8D2D;
    case 0x8D2F: goto L8D2F;
    case 0x8D32: goto L8D32;
    case 0x8D35: goto L8D35;
    case 0x8D37: goto L8D37;
    case 0x8D39: goto L8D39;
    case 0x8D3C: goto L8D3C;
    case 0x8D3F: goto L8D3F;
    case 0x8D41: goto L8D41;
    case 0x8D43: goto L8D43;
    case 0x8D46: goto L8D46;
    case 0x8D49: goto L8D49;
    case 0x8D4B: goto L8D4B;
    case 0x8D4D: goto L8D4D;
    case 0x8D50: goto L8D50;
    case 0x8D51: goto L8D51;
    case 0x8D53: goto L8D53;
    case 0x8D55: goto L8D55;
    case 0x8D58: goto L8D58;
    case 0x8D59: goto L8D59;
    case 0x8D5B: goto L8D5B;
    case 0x8D5E: goto L8D5E;
    case 0x8D61: goto L8D61;
    case 0x8D64: goto L8D64;
    case 0x8D65: goto L8D65;
    case 0x8D67: goto L8D67;
    case 0x8D69: goto L8D69;
    case 0x8D6C: goto L8D6C;
    case 0x8D6D: goto L8D6D;
    case 0x8D6F: goto L8D6F;
    case 0x8D72: goto L8D72;
    case 0x8D75: goto L8D75;
    case 0x8D78: goto L8D78;
    case 0x8D79: goto L8D79;
    case 0x8D7B: goto L8D7B;
    case 0x8D7D: goto L8D7D;
    case 0x8D80: goto L8D80;
    case 0x8D81: goto L8D81;
    case 0x8D82: goto L8D82;
    case 0x8D83: goto L8D83;
    case 0x8D84: goto L8D84;
    case 0x8D85: goto L8D85;
    case 0x8D86: goto L8D86;
    case 0x8D88: goto L8D88;
    case 0x8D8A: goto L8D8A;
    case 0x8D8D: goto L8D8D;
    case 0x8D90: goto L8D90;
    case 0x8D93: goto L8D93;
    case 0x8D96: goto L8D96;
    case 0x8D98: goto L8D98;
    case 0x8D9A: goto L8D9A;
    case 0x8D9D: goto L8D9D;
    case 0x8D9F: goto L8D9F;
    case 0x8DA0: goto L8DA0;
    case 0x8DA2: goto L8DA2;
    case 0x8DA4: goto L8DA4;
    case 0x8DA7: goto L8DA7;
    case 0x8DA8: goto L8DA8;
    case 0x8DAA: goto L8DAA;
    case 0x8DAD: goto L8DAD;
    case 0x8DB0: goto L8DB0;
    case 0x8DB3: goto L8DB3;
    case 0x8DB5: goto L8DB5;
    case 0x8DB7: goto L8DB7;
    case 0x8DB9: goto L8DB9;
    case 0x8DBB: goto L8DBB;
    case 0x8DBE: goto L8DBE;
    case 0x8DC1: goto L8DC1;
    case 0x8DC3: goto L8DC3;
    case 0x8DC4: goto L8DC4;
    case 0x8DC6: goto L8DC6;
    case 0x8DC8: goto L8DC8;
    case 0x8DCB: goto L8DCB;
    case 0x8DCC: goto L8DCC;
    case 0x8DCE: goto L8DCE;
    case 0x8DD1: goto L8DD1;
    case 0x8DD4: goto L8DD4;
    case 0x8DD7: goto L8DD7;
    case 0x8DD9: goto L8DD9;
    case 0x8DDB: goto L8DDB;
    case 0x8DDD: goto L8DDD;
    case 0x8DDF: goto L8DDF;
    case 0x8DE2: goto L8DE2;
    case 0x8DE5: goto L8DE5;
    case 0x8DE7: goto L8DE7;
    case 0x8DE8: goto L8DE8;
    case 0x8DEA: goto L8DEA;
    case 0x8DEC: goto L8DEC;
    case 0x8DEF: goto L8DEF;
    case 0x8DF0: goto L8DF0;
    case 0x8DF2: goto L8DF2;
    case 0x8DF5: goto L8DF5;
    case 0x8DF8: goto L8DF8;
    case 0x8DFB: goto L8DFB;
    case 0x8DFE: goto L8DFE;
    case 0x8E00: goto L8E00;
    case 0x8E02: goto L8E02;
    case 0x8E05: goto L8E05;
    case 0x8E08: goto L8E08;
    case 0x8E0A: goto L8E0A;
    case 0x8E0C: goto L8E0C;
    case 0x8E0F: goto L8E0F;
    case 0x8E12: goto L8E12;
    case 0x8E14: goto L8E14;
    case 0x8E16: goto L8E16;
    case 0x8E19: goto L8E19;
    case 0x8E1C: goto L8E1C;
    case 0x8E1E: goto L8E1E;
    case 0x8E20: goto L8E20;
    case 0x8E23: goto L8E23;
    case 0x8E24: goto L8E24;
    case 0x8E26: goto L8E26;
    case 0x8E28: goto L8E28;
    case 0x8E2B: goto L8E2B;
    case 0x8E2C: goto L8E2C;
    case 0x8E2F: goto L8E2F;
    case 0x8E30: goto L8E30;
    case 0x8E33: goto L8E33;
    case 0x8E34: goto L8E34;
    case 0x8E36: goto L8E36;
    case 0x8E37: goto L8E37;
    case 0x8E38: goto L8E38;
    case 0x8E39: goto L8E39;
    case 0x8E3C: goto L8E3C;
    case 0x8E3D: goto L8E3D;
    case 0x8E3E: goto L8E3E;
    case 0x8E3F: goto L8E3F;
    case 0x8E40: goto L8E40;
    case 0x8E41: goto L8E41;
    case 0x8E44: goto L8E44;
    case 0x8E46: goto L8E46;
    case 0x8E47: goto L8E47;
    case 0x8E48: goto L8E48;
    case 0x8E49: goto L8E49;
    case 0x8E4A: goto L8E4A;
    case 0x8E4C: goto L8E4C;
    case 0x8E4E: goto L8E4E;
    case 0x8E4F: goto L8E4F;
    case 0x8E50: goto L8E50;
    case 0x8E51: goto L8E51;
    case 0x8E52: goto L8E52;
    case 0x8E54: goto L8E54;
    case 0x8E56: goto L8E56;
    case 0x8E57: goto L8E57;
    case 0x8E58: goto L8E58;
    case 0x8E59: goto L8E59;
    case 0x8E5A: goto L8E5A;
    case 0x8E5C: goto L8E5C;
    case 0x8E5E: goto L8E5E;
    case 0x8E63: goto L8E63;
    case 0x8E65: goto L8E65;
    case 0x8E68: goto L8E68;
    case 0x8E6B: goto L8E6B;
    case 0x8E6D: goto L8E6D;
    case 0x8E6F: goto L8E6F;
    case 0x8E71: goto L8E71;
    case 0x8E74: goto L8E74;
    case 0x8E77: goto L8E77;
    case 0x8E79: goto L8E79;
    case 0x8E7C: goto L8E7C;
    case 0x8E7E: goto L8E7E;
    case 0x8E81: goto L8E81;
    case 0x8E83: goto L8E83;
    case 0x8E84: goto L8E84;
    case 0x8E86: goto L8E86;
    case 0x8E88: goto L8E88;
    case 0x8E8A: goto L8E8A;
    case 0x8E8B: goto L8E8B;
    case 0x8E8C: goto L8E8C;
    case 0x8E8D: goto L8E8D;
    case 0x8E8E: goto L8E8E;
    case 0x8E91: goto L8E91;
    case 0x8E93: goto L8E93;
    case 0x8E95: goto L8E95;
    case 0x8E97: goto L8E97;
    case 0x8E99: goto L8E99;
    case 0x8E9C: goto L8E9C;
    case 0x8E9D: goto L8E9D;
    case 0x8E9E: goto L8E9E;
    case 0x8EA1: goto L8EA1;
    case 0x8EA3: goto L8EA3;
    case 0x8EA4: goto L8EA4;
    case 0x8EA5: goto L8EA5;
    case 0x8EA6: goto L8EA6;
    case 0x8EA7: goto L8EA7;
    case 0x8EA8: goto L8EA8;
    case 0x8EA9: goto L8EA9;
    case 0x8EAB: goto L8EAB;
    case 0x8EAD: goto L8EAD;
    case 0x8EAE: goto L8EAE;
    case 0x8EAF: goto L8EAF;
    case 0x8EB0: goto L8EB0;
    case 0x8EB1: goto L8EB1;
    case 0x8EB2: goto L8EB2;
    case 0x8EB4: goto L8EB4;
    case 0x8EB6: goto L8EB6;
    case 0x8EB9: goto L8EB9;
    case 0x8EBA: goto L8EBA;
    case 0x8EBD: goto L8EBD;
    case 0x8EC0: goto L8EC0;
    case 0x8EC1: goto L8EC1;
    case 0x8EC2: goto L8EC2;
    case 0x8EC3: goto L8EC3;
    case 0x8EC4: goto L8EC4;
    case 0x8EC5: goto L8EC5;
    case 0x8EC6: goto L8EC6;
    case 0x8EC7: goto L8EC7;
    case 0x8EC8: goto L8EC8;
    case 0x8ECA: goto L8ECA;
    case 0x8ECC: goto L8ECC;
    case 0x8ECE: goto L8ECE;
    case 0x8ECF: goto L8ECF;
    case 0x8ED0: goto L8ED0;
    case 0x8ED3: goto L8ED3;
    case 0x8ED5: goto L8ED5;
    case 0x8ED8: goto L8ED8;
    case 0x8EDA: goto L8EDA;
    case 0x8EDD: goto L8EDD;
    case 0x8EDF: goto L8EDF;
    case 0x8EE0: goto L8EE0;
    case 0x8EE1: goto L8EE1;
    case 0x8EE3: goto L8EE3;
    case 0x8EE6: goto L8EE6;
    case 0x8EE7: goto L8EE7;
    case 0x8EE8: goto L8EE8;
    case 0x8EE9: goto L8EE9;
    case 0x8EEB: goto L8EEB;
    case 0x8EEC: goto L8EEC;
    case 0x8EED: goto L8EED;
    case 0x8EEF: goto L8EEF;
    case 0x8EF1: goto L8EF1;
    case 0x8EF4: goto L8EF4;
    case 0x8EF5: goto L8EF5;
    case 0x8EF6: goto L8EF6;
    case 0x8EF8: goto L8EF8;
    case 0x8EFA: goto L8EFA;
    case 0x8EFD: goto L8EFD;
    case 0x8EFE: goto L8EFE;
    case 0x8EFF: goto L8EFF;
    case 0x8F01: goto L8F01;
    case 0x8F03: goto L8F03;
    case 0x8F06: goto L8F06;
    case 0x8F07: goto L8F07;
    case 0x8F08: goto L8F08;
    case 0x8F0A: goto L8F0A;
    case 0x8F0C: goto L8F0C;
    case 0x8F0F: goto L8F0F;
    case 0x8F10: goto L8F10;
    case 0x8F11: goto L8F11;
    case 0x8F13: goto L8F13;
    case 0x8F15: goto L8F15;
    case 0x8F18: goto L8F18;
    case 0x8F19: goto L8F19;
    case 0x8F1A: goto L8F1A;
    case 0x8F1C: goto L8F1C;
    case 0x8F1E: goto L8F1E;
    case 0x8F21: goto L8F21;
    case 0x8F22: goto L8F22;
    case 0x8F23: goto L8F23;
    case 0x8F25: goto L8F25;
    case 0x8F27: goto L8F27;
    case 0x8F2A: goto L8F2A;
    case 0x8F2B: goto L8F2B;
    case 0x8F2C: goto L8F2C;
    case 0x8F2E: goto L8F2E;
    case 0x8F30: goto L8F30;
    case 0x8F33: goto L8F33;
    case 0x8F34: goto L8F34;
    case 0x8F35: goto L8F35;
    case 0x8F37: goto L8F37;
    case 0x8F39: goto L8F39;
    case 0x8F3C: goto L8F3C;
    case 0x8F3D: goto L8F3D;
    case 0x8F3E: goto L8F3E;
    case 0x8F40: goto L8F40;
    case 0x8F42: goto L8F42;
    case 0x8F45: goto L8F45;
    case 0x8F46: goto L8F46;
    case 0x8F47: goto L8F47;
    case 0x8F49: goto L8F49;
    case 0x8F4B: goto L8F4B;
    case 0x8F4E: goto L8F4E;
    case 0x8F4F: goto L8F4F;
    case 0x8F50: goto L8F50;
    case 0x8F52: goto L8F52;
    case 0x8F54: goto L8F54;
    case 0x8F57: goto L8F57;
    case 0x8F58: goto L8F58;
    case 0x8F59: goto L8F59;
    case 0x8F5B: goto L8F5B;
    case 0x8F5D: goto L8F5D;
    case 0x8F60: goto L8F60;
    case 0x8F61: goto L8F61;
    case 0x8F62: goto L8F62;
    case 0x8F64: goto L8F64;
    case 0x8F66: goto L8F66;
    case 0x8F69: goto L8F69;
    case 0x8F6A: goto L8F6A;
    case 0x8F6B: goto L8F6B;
    case 0x8F6D: goto L8F6D;
    case 0x8F6F: goto L8F6F;
    case 0x8F72: goto L8F72;
    case 0x8F73: goto L8F73;
    case 0x8F74: goto L8F74;
    case 0x8F76: goto L8F76;
    case 0x8F78: goto L8F78;
    case 0x8F7B: goto L8F7B;
    case 0x8F7C: goto L8F7C;
    case 0x8F7D: goto L8F7D;
    case 0x8F7F: goto L8F7F;
    case 0x8F81: goto L8F81;
    case 0x8F84: goto L8F84;
    case 0x8F85: goto L8F85;
    case 0x8F86: goto L8F86;
    case 0x8F88: goto L8F88;
    case 0x8F8A: goto L8F8A;
    case 0x8F8D: goto L8F8D;
    case 0x8F8E: goto L8F8E;
    case 0x8F91: goto L8F91;
    case 0x8F94: goto L8F94;
    case 0x8F96: goto L8F96;
    case 0x8F99: goto L8F99;
    case 0x8F9B: goto L8F9B;
    case 0x8F9E: goto L8F9E;
    case 0x8FA1: goto L8FA1;
    case 0x8FA3: goto L8FA3;
    case 0x8FA6: goto L8FA6;
    case 0x8FA8: goto L8FA8;
    case 0x8FAB: goto L8FAB;
    case 0x8FAE: goto L8FAE;
    case 0x8FB1: goto L8FB1;
    case 0x8FB4: goto L8FB4;
    case 0x8FB5: goto L8FB5;
    case 0x8FB6: goto L8FB6;
    case 0x8FB7: goto L8FB7;
    case 0x8FB8: goto L8FB8;
    case 0x8FB9: goto L8FB9;
    case 0x8FBC: goto L8FBC;
    case 0x8FBF: goto L8FBF;
    case 0x8FC2: goto L8FC2;
    case 0x8FC5: goto L8FC5;
    case 0x8FC8: goto L8FC8;
    case 0x8FC9: goto L8FC9;
    case 0x8FCC: goto L8FCC;
    case 0x8FCF: goto L8FCF;
    case 0x8FD2: goto L8FD2;
    case 0x8FD5: goto L8FD5;
    case 0x8FD8: goto L8FD8;
    case 0x8FDB: goto L8FDB;
    case 0x8FDD: goto L8FDD;
    case 0x8FE0: goto L8FE0;
    case 0x8FE1: goto L8FE1;
    case 0x8FE4: goto L8FE4;
    case 0x8FE7: goto L8FE7;
    case 0x8FEA: goto L8FEA;
    case 0x8FED: goto L8FED;
    case 0x8FEE: goto L8FEE;
    case 0x8FEF: goto L8FEF;
    case 0x8FF1: goto L8FF1;
    case 0x8FF3: goto L8FF3;
    case 0x8FF6: goto L8FF6;
    case 0x8FF8: goto L8FF8;
    case 0x8FFA: goto L8FFA;
    case 0x8FFD: goto L8FFD;
    case 0x8FFF: goto L8FFF;
    case 0x9001: goto L9001;
    case 0x9003: goto L9003;
    case 0x9004: goto L9004;
    case 0x9005: goto L9005;
    case 0x9006: goto L9006;
    case 0x9007: goto L9007;
    case 0x9008: goto L9008;
    case 0x9009: goto L9009;
    case 0x900A: goto L900A;
    case 0x900B: goto L900B;
    case 0x900C: goto L900C;
    case 0x900D: goto L900D;
    case 0x9010: goto L9010;
    case 0x9012: goto L9012;
    case 0x9015: goto L9015;
    case 0x9017: goto L9017;
    case 0x901A: goto L901A;
    case 0x901C: goto L901C;
    case 0x901D: goto L901D;
    case 0x901E: goto L901E;
    case 0x9021: goto L9021;
    case 0x9023: goto L9023;
    case 0x9024: goto L9024;
    case 0x9025: goto L9025;
    case 0x9026: goto L9026;
    case 0x9027: goto L9027;
    case 0x9028: goto L9028;
    case 0x9029: goto L9029;
    case 0x902A: goto L902A;
    case 0x902B: goto L902B;
    case 0x902D: goto L902D;
    case 0x902E: goto L902E;
    case 0x902F: goto L902F;
    case 0x9030: goto L9030;
    case 0x9031: goto L9031;
    case 0x9032: goto L9032;
    case 0x9033: goto L9033;
    case 0x9034: goto L9034;
    case 0x9035: goto L9035;
    case 0x9036: goto L9036;
    case 0x9037: goto L9037;
    case 0x9038: goto L9038;
    case 0x9039: goto L9039;
    case 0x903A: goto L903A;
    case 0x903B: goto L903B;
    case 0x903C: goto L903C;
    case 0x903D: goto L903D;
    case 0x903E: goto L903E;
    case 0x903F: goto L903F;
    case 0x9040: goto L9040;
    case 0x9041: goto L9041;
    case 0x9042: goto L9042;
    case 0x9043: goto L9043;
    case 0x9044: goto L9044;
    case 0x9045: goto L9045;
    case 0x9046: goto L9046;
    case 0x9047: goto L9047;
    case 0x9048: goto L9048;
    case 0x9049: goto L9049;
    case 0x904A: goto L904A;
    case 0x904B: goto L904B;
    case 0x904C: goto L904C;
    case 0x904D: goto L904D;
    case 0x904E: goto L904E;
    case 0x904F: goto L904F;
    case 0x9050: goto L9050;
    case 0x9051: goto L9051;
    case 0x9052: goto L9052;
    case 0x9053: goto L9053;
    case 0x9054: goto L9054;
    case 0x9055: goto L9055;
    case 0x9056: goto L9056;
    case 0x9057: goto L9057;
    case 0x905A: goto L905A;
    case 0x905B: goto L905B;
    case 0x905C: goto L905C;
    case 0x905D: goto L905D;
    case 0x905E: goto L905E;
    case 0x9060: goto L9060;
    case 0x9061: goto L9061;
    case 0x9062: goto L9062;
    case 0x9063: goto L9063;
    case 0x9064: goto L9064;
    case 0x9065: goto L9065;
    case 0x9067: goto L9067;
    case 0x9069: goto L9069;
    case 0x906C: goto L906C;
    case 0x906D: goto L906D;
    case 0x906E: goto L906E;
    case 0x906F: goto L906F;
    case 0x9070: goto L9070;
    case 0x9073: goto L9073;
    case 0x9075: goto L9075;
    case 0x9078: goto L9078;
    case 0x907A: goto L907A;
    case 0x907E: goto L907E;
    case 0x9081: goto L9081;
    case 0x9083: goto L9083;
    case 0x9084: goto L9084;
    case 0x9085: goto L9085;
    case 0x9088: goto L9088;
    case 0x908A: goto L908A;
    case 0x908D: goto L908D;
    case 0x908F: goto L908F;
    case 0x9092: goto L9092;
    case 0x9094: goto L9094;
    case 0x9095: goto L9095;
    case 0x9096: goto L9096;
    case 0x9098: goto L9098;
    case 0x909B: goto L909B;
    case 0x909D: goto L909D;
    case 0x909F: goto L909F;
    case 0x90A1: goto L90A1;
    case 0x90A3: goto L90A3;
    case 0x90A6: goto L90A6;
    case 0x90A8: goto L90A8;
    case 0x90AA: goto L90AA;
    case 0x90AD: goto L90AD;
    case 0x90AF: goto L90AF;
    case 0x90B1: goto L90B1;
    case 0x90B2: goto L90B2;
    case 0x90B3: goto L90B3;
    case 0x90B5: goto L90B5;
    case 0x90B7: goto L90B7;
    case 0x90BA: goto L90BA;
    case 0x90BB: goto L90BB;
    case 0x90BC: goto L90BC;
    case 0x90BD: goto L90BD;
    case 0x90BE: goto L90BE;
    case 0x90BF: goto L90BF;
    case 0x90C2: goto L90C2;
    case 0x90C4: goto L90C4;
    case 0x90C7: goto L90C7;
    case 0x90CA: goto L90CA;
    case 0x90CC: goto L90CC;
    case 0x90CE: goto L90CE;
    case 0x90D1: goto L90D1;
    case 0x90D3: goto L90D3;
    case 0x90D5: goto L90D5;
    case 0x90D7: goto L90D7;
    case 0x90D9: goto L90D9;
    case 0x90DC: goto L90DC;
    case 0x90DE: goto L90DE;
    case 0x90E1: goto L90E1;
    case 0x90E2: goto L90E2;
    case 0x90E4: goto L90E4;
    case 0x90E6: goto L90E6;
    case 0x90E9: goto L90E9;
    case 0x90EB: goto L90EB;
    case 0x90EE: goto L90EE;
    case 0x90EF: goto L90EF;
    case 0x90F0: goto L90F0;
    case 0x90F2: goto L90F2;
    case 0x90F4: goto L90F4;
    case 0x90F7: goto L90F7;
    case 0x90F9: goto L90F9;
    case 0x90FB: goto L90FB;
    case 0x90FD: goto L90FD;
    case 0x9100: goto L9100;
    case 0x9102: goto L9102;
    case 0x9103: goto L9103;
    case 0x9105: goto L9105;
    case 0x9107: goto L9107;
    case 0x910A: goto L910A;
    case 0x910C: goto L910C;
    case 0x910F: goto L910F;
    case 0x9110: goto L9110;
    case 0x9111: goto L9111;
    case 0x9112: goto L9112;
    case 0x9113: goto L9113;
    case 0x9114: goto L9114;
    case 0x9115: goto L9115;
    case 0x9116: goto L9116;
    case 0x9117: goto L9117;
    case 0x9118: goto L9118;
    case 0x911B: goto L911B;
    case 0x911E: goto L911E;
    case 0x9120: goto L9120;
    case 0x9123: goto L9123;
    case 0x9124: goto L9124;
    case 0x9126: goto L9126;
    case 0x9127: goto L9127;
    case 0x9128: goto L9128;
    case 0x9129: goto L9129;
    case 0x912B: goto L912B;
    case 0x912F: goto L912F;
    case 0x9131: goto L9131;
    case 0x9133: goto L9133;
    case 0x9135: goto L9135;
    case 0x9136: goto L9136;
    case 0x9138: goto L9138;
    case 0x913B: goto L913B;
    case 0x913F: goto L913F;
    case 0x9140: goto L9140;
    case 0x9143: goto L9143;
    case 0x9145: goto L9145;
    case 0x9147: goto L9147;
    case 0x914B: goto L914B;
    case 0x914C: goto L914C;
    case 0x914F: goto L914F;
    case 0x9151: goto L9151;
    case 0x9154: goto L9154;
    case 0x9157: goto L9157;
    case 0x9159: goto L9159;
    case 0x915C: goto L915C;
    case 0x915F: goto L915F;
    case 0x9161: goto L9161;
    case 0x9164: goto L9164;
    case 0x9166: goto L9166;
    case 0x9169: goto L9169;
    case 0x916B: goto L916B;
    case 0x916D: goto L916D;
    case 0x916F: goto L916F;
    case 0x9171: goto L9171;
    case 0x9173: goto L9173;
    case 0x9175: goto L9175;
    case 0x9177: goto L9177;
    case 0x917A: goto L917A;
    case 0x917C: goto L917C;
    case 0x917F: goto L917F;
    case 0x9181: goto L9181;
    case 0x9184: goto L9184;
    case 0x9189: goto L9189;
    case 0x918B: goto L918B;
    case 0x918C: goto L918C;
    case 0x918F: goto L918F;
    case 0x9190: goto L9190;
    case 0x9194: goto L9194;
    case 0x9198: goto L9198;
    case 0x919A: goto L919A;
    case 0x919C: goto L919C;
    case 0x919E: goto L919E;
    case 0x91A2: goto L91A2;
    case 0x91A4: goto L91A4;
    case 0x91A6: goto L91A6;
    case 0x91A8: goto L91A8;
    case 0x91A9: goto L91A9;
    case 0x91AB: goto L91AB;
    case 0x91AF: goto L91AF;
    case 0x91B3: goto L91B3;
    case 0x91B5: goto L91B5;
    case 0x91B7: goto L91B7;
    case 0x91B9: goto L91B9;
    case 0x91BA: goto L91BA;
    case 0x91BC: goto L91BC;
    case 0x91BE: goto L91BE;
    case 0x91C1: goto L91C1;
    case 0x91C2: goto L91C2;
    case 0x91C4: goto L91C4;
    case 0x91C7: goto L91C7;
    case 0x91C9: goto L91C9;
    case 0x91CB: goto L91CB;
    case 0x91CE: goto L91CE;
    case 0x91CF: goto L91CF;
    case 0x91D0: goto L91D0;
    case 0x91D1: goto L91D1;
    case 0x91D3: goto L91D3;
    case 0x91D5: goto L91D5;
    case 0x91D6: goto L91D6;
    case 0x91D7: goto L91D7;
    case 0x91D8: goto L91D8;
    case 0x91D9: goto L91D9;
    case 0x91DB: goto L91DB;
    case 0x91DD: goto L91DD;
    case 0x91DE: goto L91DE;
    case 0x91DF: goto L91DF;
    case 0x91E0: goto L91E0;
    case 0x91E1: goto L91E1;
    case 0x91E3: goto L91E3;
    case 0x91E6: goto L91E6;
    case 0x91E9: goto L91E9;
    case 0x91EB: goto L91EB;
    case 0x91ED: goto L91ED;
    case 0x91EF: goto L91EF;
    case 0x91F4: goto L91F4;
    case 0x91F7: goto L91F7;
    case 0x91F9: goto L91F9;
    case 0x91FC: goto L91FC;
    case 0x91FE: goto L91FE;
    case 0x9201: goto L9201;
    case 0x9203: goto L9203;
    case 0x9205: goto L9205;
    case 0x9207: goto L9207;
    case 0x9209: goto L9209;
    case 0x920B: goto L920B;
    case 0x920C: goto L920C;
    case 0x920D: goto L920D;
    case 0x920E: goto L920E;
    case 0x920F: goto L920F;
    case 0x9210: goto L9210;
    case 0x9211: goto L9211;
    case 0x9212: goto L9212;
    case 0x9214: goto L9214;
    case 0x9217: goto L9217;
    case 0x9219: goto L9219;
    case 0x921A: goto L921A;
    case 0x921C: goto L921C;
    case 0x921D: goto L921D;
    case 0x921F: goto L921F;
    case 0x9221: goto L9221;
    case 0x9223: goto L9223;
    case 0x9225: goto L9225;
    case 0x9227: goto L9227;
    case 0x922A: goto L922A;
    case 0x922C: goto L922C;
    case 0x922E: goto L922E;
    case 0x9230: goto L9230;
    case 0x9232: goto L9232;
    case 0x9233: goto L9233;
    case 0x9236: goto L9236;
    case 0x9238: goto L9238;
    case 0x923B: goto L923B;
    case 0x923E: goto L923E;
    case 0x923F: goto L923F;
    case 0x9240: goto L9240;
    case 0x9241: goto L9241;
    case 0x9242: goto L9242;
    case 0x9244: goto L9244;
    case 0x9245: goto L9245;
    case 0x9246: goto L9246;
    case 0x9249: goto L9249;
    case 0x924B: goto L924B;
    case 0x924E: goto L924E;
    case 0x9251: goto L9251;
    case 0x9253: goto L9253;
    case 0x9256: goto L9256;
    case 0x9259: goto L9259;
    case 0x925B: goto L925B;
    case 0x925E: goto L925E;
    case 0x9261: goto L9261;
    case 0x9263: goto L9263;
    case 0x9266: goto L9266;
    case 0x9269: goto L9269;
    case 0x926B: goto L926B;
    case 0x926E: goto L926E;
    case 0x926F: goto L926F;
    case 0x9270: goto L9270;
    case 0x9271: goto L9271;
    default: asm_bad_entry("MUSIC.ASM", entry);
    }

    /* stack arguments of _blit_mem_to_mem */
L80AC: /* _blit_mem_to_mem */
    /* 80AC  push	bp */
    push16(BP);
L80AD:
    /* 80AD  mov	bp,sp */
    BP = SP;
L80AF:
    /* 80AF  mov	dx,[bp+a_req+2] */
    DX = rw(pSS, BP + 0x6);
L80B2:
    /* 80B2  mov	ax,[bp+a_req] */
    AX = rw(pSS, BP + 0x4);
L80B5:
    /* 80B5  pop	bp */
    BP = pop16();
L80B6:
    /* 80B6  call	far ptr _blit_mem_to_mem_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0A73), 0x0000 + PORT_LOAD_SEG, 0x80BB)) != 0) return c;
L80BB:
    /* 80BB  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _blit_mem_to_page */
L80BC: /* _blit_mem_to_page */
    /* 80BC  push	bp */
    push16(BP);
L80BD:
    /* 80BD  mov	bp,sp */
    BP = SP;
L80BF:
    /* 80BF  mov	dx,[bp+a_req+2] */
    DX = rw(pSS, BP + 0x6);
L80C2:
    /* 80C2  mov	ax,[bp+a_req] */
    AX = rw(pSS, BP + 0x4);
L80C5:
    /* 80C5  pop	bp */
    BP = pop16();
L80C6:
    /* 80C6  call	far ptr _blit_mem_to_page_far */
    if ((c = asm_callf(ASM_JMP(0x0AB9, 0x0D77), 0x0000 + PORT_LOAD_SEG, 0x80CB)) != 0) return c;
L80CB:
    /* 80CB  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L85B5: /* _music_silence */
    /* 85B5  push	bx */
    push16(BX);
L85B6:
    /* 85B6  mov	bx,word ptr cs:music_dev_word */
    BX = rw(CODE_TEXT, 0x85B3);
L85BB:
    /* 85BB  cmp	bx,MUSIC_DEV_SPEAKER */
    sub16(BX, 0x0, 0);
L85BE:
    /* 85BE  jne	short msil_not_spk */
    if (!ZF) goto L85C5;
L85C0:
    /* 85C0  call	_spk_notes_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9115), 0x85C3)) != 0) return c;
L85C3:
    /* 85C3  jmp	short msil_done */
    goto L85D9;
L85C5: /* msil_not_spk */
    /* 85C5  cmp	bx,MUSIC_DEV_MPU */
    sub16(BX, 0x4, 0);
L85C8:
    /* 85C8  jne	short msil_not_mpu */
    if (!ZF) goto L85CF;
L85CA:
    /* 85CA  call	_mpu_notes_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8AD0), 0x85CD)) != 0) return c;
L85CD:
    /* 85CD  jmp	short msil_done */
    goto L85D9;
L85CF: /* msil_not_mpu */
    /* 85CF  cmp	bx,MUSIC_DEV_ADLIB */
    sub16(BX, 0x1, 0);
L85D2:
    /* 85D2  jne	short msil_done */
    if (!ZF) goto L85D9;
L85D4:
    /* 85D4  call	_adlib_notes_off */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8E2F), 0x85D7)) != 0) return c;
L85D7:
    /* 85D7  jmp	short msil_done */
    goto L85D9;
L85D9: /* msil_done */
    /* 85D9  pop	bx */
    BX = pop16();
L85DA:
    /* 85DA  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L85DB: /* _song_ev_escape */
    /* 85DB  push	ax */
    push16(AX);
L85DC:
    /* 85DC  mov	ax,word ptr cs:music_dev_word */
    AX = rw(CODE_TEXT, 0x85B3);
L85E0:
    /* 85E0  cmp	ax,MUSIC_DEV_SPEAKER */
    sub16(AX, 0x0, 0);
L85E3:
    /* 85E3  jne	short sesc_not_spk */
    if (!ZF) goto L85EA;
L85E5:
    /* 85E5  call	_spk_ev_escape */
    if ((c = asm_call(ASM_JMP(0x0000, 0x91CF), 0x85E8)) != 0) return c;
L85E8:
    /* 85E8  jmp	short sesc_done */
    goto L85FE;
L85EA: /* sesc_not_spk */
    /* 85EA  cmp	ax,MUSIC_DEV_MPU */
    sub16(AX, 0x4, 0);
L85ED:
    /* 85ED  jne	short sesc_not_mpu */
    if (!ZF) goto L85F4;
L85EF:
    /* 85EF  call	_mpu_ev_escape */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8AF6), 0x85F2)) != 0) return c;
L85F2:
    /* 85F2  jmp	short sesc_done */
    goto L85FE;
L85F4: /* sesc_not_mpu */
    /* 85F4  cmp	ax,MUSIC_DEV_ADLIB */
    sub16(AX, 0x1, 0);
L85F7:
    /* 85F7  jne	short sesc_done */
    if (!ZF) goto L85FE;
L85F9:
    /* 85F9  call	_adlib_ev_escape */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8E48), 0x85FC)) != 0) return c;
L85FC:
    /* 85FC  jmp	short sesc_done */
    goto L85FE;
L85FE: /* sesc_done */
    /* 85FE  pop	ax */
    AX = pop16();
L85FF:
    /* 85FF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8600: /* _song_ev_sysex */
    /* 8600  push	cx */
    push16(CX);
L8601:
    /* 8601  mov	cx,word ptr cs:music_dev_word */
    CX = rw(CODE_TEXT, 0x85B3);
L8606:
    /* 8606  cmp	cx,MUSIC_DEV_SPEAKER */
    sub16(CX, 0x0, 0);
L8609:
    /* 8609  jne	short ssyx_not_spk */
    if (!ZF) goto L8610;
L860B:
    /* 860B  call	_spk_ev_sysex */
    if ((c = asm_call(ASM_JMP(0x0000, 0x91D7), 0x860E)) != 0) return c;
L860E:
    /* 860E  jmp	short ssyx_done */
    goto L8624;
L8610: /* ssyx_not_spk */
    /* 8610  cmp	cx,MUSIC_DEV_MPU */
    sub16(CX, 0x4, 0);
L8613:
    /* 8613  jne	short ssyx_not_mpu */
    if (!ZF) goto L861A;
L8615:
    /* 8615  call	_mpu_ev_sysex */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B04), 0x8618)) != 0) return c;
L8618:
    /* 8618  jmp	short ssyx_done */
    goto L8624;
L861A: /* ssyx_not_mpu */
    /* 861A  cmp	cx,MUSIC_DEV_ADLIB */
    sub16(CX, 0x1, 0);
L861D:
    /* 861D  jne	short ssyx_done */
    if (!ZF) goto L8624;
L861F:
    /* 861F  call	_adlib_ev_sysex */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8E50), 0x8622)) != 0) return c;
L8622:
    /* 8622  jmp	short ssyx_done */
    goto L8624;
L8624: /* ssyx_done */
    /* 8624  pop	cx */
    CX = pop16();
L8625:
    /* 8625  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8626: /* _song_ev_channel */
    /* 8626  push	cx */
    push16(CX);
L8627:
    /* 8627  mov	cx,word ptr cs:music_dev_word */
    CX = rw(CODE_TEXT, 0x85B3);
L862C:
    /* 862C  cmp	cx,MUSIC_DEV_SPEAKER */
    sub16(CX, 0x0, 0);
L862F:
    /* 862F  jne	short sch_not_spk */
    if (!ZF) goto L8636;
L8631:
    /* 8631  call	_spk_ev_channel */
    if ((c = asm_call(ASM_JMP(0x0000, 0x91DF), 0x8634)) != 0) return c;
L8634:
    /* 8634  jmp	short sch_done */
    goto L864A;
L8636: /* sch_not_spk */
    /* 8636  cmp	cx,MUSIC_DEV_MPU */
    sub16(CX, 0x4, 0);
L8639:
    /* 8639  jne	short sch_not_mpu */
    if (!ZF) goto L8640;
L863B:
    /* 863B  call	_mpu_ev_channel */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B0D), 0x863E)) != 0) return c;
L863E:
    /* 863E  jmp	short sch_done */
    goto L864A;
L8640: /* sch_not_mpu */
    /* 8640  cmp	cx,MUSIC_DEV_ADLIB */
    sub16(CX, 0x1, 0);
L8643:
    /* 8643  jne	short sch_done */
    if (!ZF) goto L864A;
L8645:
    /* 8645  call	_adlib_ev_channel */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8E58), 0x8648)) != 0) return c;
L8648:
    /* 8648  jmp	short sch_done */
    goto L864A;
L864A: /* sch_done */
    /* 864A  pop	cx */
    CX = pop16();
L864B:
    /* 864B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L864C: /* _song_tick */
    /* 864C  push	ax */
    push16(AX);
L864D:
    /* 864D  push	bx */
    push16(BX);
L864E:
    /* 864E  push	cx */
    push16(CX);
L864F:
    /* 864F  push	dx */
    push16(DX);
L8650:
    /* 8650  push	si */
    push16(SI);
L8651:
    /* 8651  push	ds */
    push16(asm_ds);
L8652:
    /* 8652  mov	cx,word ptr cs:song_tracks_live */
    CX = rw(CODE_TEXT, 0x85A1);
L8657:
    /* 8657  mov	ax,cx */
    AX = CX;
L8659:
    /* 8659  cmp	cx,0 */
    sub16(CX, 0x0, 0);
L865C:
    /* 865C  je	short stick_song_end */
    if (ZF) goto L8660;
L865E:
    /* 865E  jns	short stick_tracks */
    if (!SF) goto L869C;

    /* the song has ended: one play less; replay it from the start or stop the timer channel */
L8660: /* stick_song_end */
    /* 8660  dec	word ptr cs:song_plays_left */
    ww(CODE_TEXT, 0x8483, dec16(rw(CODE_TEXT, 0x8483)));
L8665:
    /* 8665  je	short stick_stop_timer */
    if (ZF) goto L868C;
L8667:
    /* 8667  lds	si,dword ptr cs:song_base_off */
    { uint16_t o_ = rw(CODE_TEXT, (uint16_t)(0x8485)), s_ = rw(CODE_TEXT, (uint16_t)(0x8485 + 2));
    SI = o_;
    SET_DS(s_); }
L866C:
    /* 866C  pushf */
    push16(asm_flags());
L866D:
    /* 866D  cli */
    ;
L866E:
    /* 866E  push	ax */
    push16(AX);
L866F:
    /* 866F  push	bx */
    push16(BX);
L8670:
    /* 8670  push	cx */
    push16(CX);
L8671:
    /* 8671  push	dx */
    push16(DX);
L8672:
    /* 8672  push	si */
    push16(SI);
L8673:
    /* 8673  push	di */
    push16(DI);
L8674:
    /* 8674  push	es */
    push16(asm_es);
L8675:
    /* 8675  push	bp */
    push16(BP);
L8676:
    /* 8676  call	_song_parse */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8809), 0x8679)) != 0) return c;
L8679:
    /* 8679  call	_music_silence */
    if ((c = asm_call(ASM_JMP(0x0000, 0x85B5), 0x867C)) != 0) return c;
L867C:
    /* 867C  pop	bp */
    BP = pop16();
L867D:
    /* 867D  pop	es */
    SET_ES(pop16());
L867E:
    /* 867E  pop	di */
    DI = pop16();
L867F:
    /* 867F  pop	si */
    SI = pop16();
L8680:
    /* 8680  pop	dx */
    DX = pop16();
L8681:
    /* 8681  pop	cx */
    CX = pop16();
L8682:
    /* 8682  pop	bx */
    BX = pop16();
L8683:
    /* 8683  pop	ax */
    AX = pop16();
L8684:
    /* 8684  popf */
    asm_set_flags(pop16());
L8685:
    /* 8685  mov	cx,word ptr cs:song_tracks_live */
    CX = rw(CODE_TEXT, 0x85A1);
L868A:
    /* 868A  jmp	short stick_tracks */
    goto L869C;

    /* last play done: stop tick channel 0 */
L868C: /* stick_stop_timer */
    /* 868C  cli */
    ;
L868D:
    /* 868D  push	ds */
    push16(asm_ds);
L868E:
    /* 868E  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8691:
    /* 8691  mov	ds,ax */
    SET_DS(AX);
L8693:
    /* 8693  mov	ax,TICK_CHAN_SONG */
    AX = 0x0;
L8696:
    /* 8696  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x8699)) != 0) return c;
L8699:
    /* 8699  pop	ds */
    SET_DS(pop16());
L869A:
    /* 869A  jmp	short stick_exit */
    goto L86E2;

    /* for each live track (cx of them): 32-bit delta at +40h/+42h */
L869C: /* stick_tracks */
    /* 869C  mov	bx,offset song_track_tab */
    BX = 0x81CC;
L869F: /* stick_track_loop */
    /* 869F  mov	ax,cs:[bx+TRACK_DELTA_LO] */
    AX = rw(CODE_TEXT, BX + 0x40);
L86A3:
    /* 86A3  mov	dx,cs:[bx+TRACK_DELTA_HI] */
    DX = rw(CODE_TEXT, BX + 0x42);
L86A7:
    /* 86A7  cmp	dx,-1 */
    sub16(DX, 0xFFFF, 0);
L86AA:
    /* 86AA  jne	short stick_count_down */
    if (!ZF) goto L86B2;
L86AC:
    /* 86AC  inc	bx */
    BX = (uint16_t)(BX + 1);
L86AD:
    /* 86AD  inc	bx */
    BX = (uint16_t)(BX + 1);
L86AE:
    /* 86AE  inc	bx */
    BX = (uint16_t)(BX + 1);
L86AF:
    /* 86AF  inc	bx */
    BX = (uint16_t)(BX + 1);
L86B0:
    /* 86B0  jmp	stick_track_loop */
    goto L869F;

    /* delta - 1; when it reaches 0 play the track's events up to the next nonzero delta */
L86B2: /* stick_count_down */
    /* 86B2  dec	ax */
    AX = (uint16_t)(AX - 1);
L86B3:
    /* 86B3  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L86B6:
    /* 86B6  je	short stick_low_zero */
    if (ZF) goto L86C0;
L86B8:
    /* 86B8  cmp	ax,0FFFFh */
    sub16(AX, 0xFFFF, 0);
L86BB:
    /* 86BB  jne	short stick_store_delta */
    if (!ZF) goto L86D4;
L86BD:
    /* 86BD  dec	dx */
    DX = dec16(DX);
L86BE:
    /* 86BE  jmp	short stick_store_delta */
    goto L86D4;
L86C0: /* stick_low_zero */
    /* 86C0  cmp	dx,0 */
    sub16(DX, 0x0, 0);
L86C3:
    /* 86C3  jne	short stick_store_delta */
    if (!ZF) goto L86D4;
L86C5:
    /* 86C5  lds	si,cs:[bx] */
    { uint16_t o_ = rw(CODE_TEXT, (uint16_t)(BX)), s_ = rw(CODE_TEXT, (uint16_t)(BX + 2));
    SI = o_;
    SET_DS(s_); }
L86C8:
    /* 86C8  call	_song_track_step */
    if ((c = asm_call(ASM_JMP(0x0000, 0x873C), 0x86CB)) != 0) return c;
L86CB:
    /* 86CB  mov	cs:[bx],si */
    ww(CODE_TEXT, BX, SI);
L86CE:
    /* 86CE  mov	si,ds */
    SI = asm_ds;
L86D0:
    /* 86D0  mov	cs:[bx+TRACK_EVENT_SEG],si */
    ww(CODE_TEXT, BX + 0x2, SI);
L86D4: /* stick_store_delta */
    /* 86D4  mov	cs:[bx+TRACK_DELTA_LO],ax */
    ww(CODE_TEXT, BX + 0x40, AX);
L86D8:
    /* 86D8  mov	cs:[bx+TRACK_DELTA_HI],dx */
    ww(CODE_TEXT, BX + 0x42, DX);
L86DC:
    /* 86DC  inc	bx */
    BX = inc16(BX);
L86DD:
    /* 86DD  inc	bx */
    BX = inc16(BX);
L86DE:
    /* 86DE  inc	bx */
    BX = inc16(BX);
L86DF:
    /* 86DF  inc	bx */
    BX = inc16(BX);
L86E0:
    /* 86E0  loop	stick_track_loop */
    if (--CX) goto L869F;
L86E2: /* stick_exit */
    /* 86E2  pop	ds */
    SET_DS(pop16());
L86E3:
    /* 86E3  pop	si */
    SI = pop16();
L86E4:
    /* 86E4  pop	dx */
    DX = pop16();
L86E5:
    /* 86E5  pop	cx */
    CX = pop16();
L86E6:
    /* 86E6  pop	bx */
    BX = pop16();
L86E7:
    /* 86E7  pop	ax */
    AX = pop16();
L86E8:
    /* 86E8  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L86E9: /* _song_timer_start */
    /* 86E9  push	ax */
    push16(AX);
L86EA:
    /* 86EA  push	bx */
    push16(BX);
L86EB:
    /* 86EB  push	cx */
    push16(CX);
L86EC:
    /* 86EC  push	dx */
    push16(DX);
L86ED:
    /* 86ED  mov	ax,word ptr cs:song_division */
    AX = rw(CODE_TEXT, 0x85A3);
L86F1:
    /* 86F1  mov	cx,0F42h */
    CX = 0xF42;
L86F4:
    /* 86F4  mul	cx */
    mul16(CX);
L86F6:
    /* 86F6  mov	cx,word ptr cs:song_tempo_lo */
    CX = rw(CODE_TEXT, 0x85A5);
L86FB:
    /* 86FB  mov	bx,word ptr cs:song_tempo_hi */
    BX = rw(CODE_TEXT, 0x85A7);
L8700:
    /* 8700  mov	cl,ch */
    CL = CH;
L8702:
    /* 8702  mov	ch,bl */
    CH = BL;
L8704:
    /* 8704  div	cx */
    if (asm_div16(CX) && (c = asm_divfault(0x0000, 0x8704, 2)) != 0) return c;
L8706:
    /* 8706  mov	cx,ax */
    CX = AX;
L8708:
    /* 8708  push	ds */
    push16(asm_ds);
L8709:
    /* 8709  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L870C:
    /* 870C  mov	ds,ax */
    SET_DS(AX);
L870E:
    /* 870E  mov	ax,cx */
    AX = CX;
L8710:
    /* 8710  mov	dx,@code */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L8713:
    /* 8713  mov	cx,offset _song_tick */
    CX = 0x864C;
L8716:
    /* 8716  mov	bx,TICK_CHAN_SONG */
    BX = 0x0;
L8719:
    /* 8719  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x871C)) != 0) return c;
L871C:
    /* 871C  pop	ds */
    SET_DS(pop16());
L871D:
    /* 871D  pop	dx */
    DX = pop16();
L871E:
    /* 871E  pop	cx */
    CX = pop16();
L871F:
    /* 871F  pop	bx */
    BX = pop16();
L8720:
    /* 8720  pop	ax */
    AX = pop16();
L8721:
    /* 8721  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8722: /* _song_timer_restart */
    /* 8722  push	bx */
    push16(BX);
L8723:
    /* 8723  push	dx */
    push16(DX);
L8724:
    /* 8724  push	ds */
    push16(asm_ds);
L8725:
    /* 8725  push	es */
    push16(asm_es);
L8726:
    /* 8726  call	_song_timer_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x86E9), 0x8729)) != 0) return c;
L8729:
    /* 8729  pop	es */
    SET_ES(pop16());
L872A:
    /* 872A  pop	ds */
    SET_DS(pop16());
L872B:
    /* 872B  pop	dx */
    DX = pop16();
L872C:
    /* 872C  pop	bx */
    BX = pop16();
L872D:
    /* 872D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L872E: /* _mpu_send_run */
    /* 872E  mov	ah,al */
    AH = AL;
L8730:
    /* 8730  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8733)) != 0) return c;
L8733: /* msend_loop */
    /* 8733  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8734:
    /* 8734  mov	ah,al */
    AH = AL;
L8736:
    /* 8736  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8739)) != 0) return c;
L8739:
    /* 8739  loop	msend_loop */
    if (--CX) goto L8733;
L873B:
    /* 873B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L873C: /* _song_track_step */
    /* 873C  push	cx */
    push16(CX);
L873D: /* tstep_event */
    /* 873D  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L873E:
    /* 873E  test	al,MIDI_STATUS_BIT */
    logic8((uint8_t)(AL & 0x80));
L8740:
    /* 8740  jne	short tstep_status */
    if (!ZF) goto L8745;
L8742:
    /* 8742  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8743:
    /* 8743  jmp	short tstep_next_delta */
    goto L8796;
L8745: /* tstep_status */
    /* 8745  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L8747:
    /* 8747  cmp	al,MIDI_SYSEX */
    sub8(AL, 0xF0, 0);
L8749:
    /* 8749  jl	short tstep_channel */
    if (SF != OF) goto L875B;
L874B:
    /* 874B  je	short tstep_sysex */
    if (ZF) goto L8756;
L874D:
    /* 874D  cmp	al,MIDI_ESCAPE */
    sub8(AL, 0xF7, 0);
L874F:
    /* 874F  jne	short tstep_meta */
    if (!ZF) goto L8760;
L8751:
    /* 8751  call	_song_ev_escape */
    if ((c = asm_call(ASM_JMP(0x0000, 0x85DB), 0x8754)) != 0) return c;
L8754:
    /* 8754  jmp	short tstep_next_delta */
    goto L8796;
L8756: /* tstep_sysex */
    /* 8756  call	_song_ev_sysex */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8600), 0x8759)) != 0) return c;
L8759:
    /* 8759  jmp	short tstep_next_delta */
    goto L8796;
L875B: /* tstep_channel */
    /* 875B  call	_song_ev_channel */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8626), 0x875E)) != 0) return c;
L875E:
    /* 875E  jmp	short tstep_next_delta */
    goto L8796;

    /* meta event: al = type, ah = length (one byte) */
L8760: /* tstep_meta */
    /* 8760  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L8761:
    /* 8761  cmp	al,MIDI_META_TEMPO */
    sub8(AL, 0x51, 0);
L8763:
    /* 8763  jne	short tstep_not_tempo */
    if (!ZF) goto L8773;
L8765:
    /* 8765  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8766:
    /* 8766  mov	byte ptr cs:song_tempo_hi,al */
    wb(CODE_TEXT, 0x85A7, AL);
L876A:
    /* 876A  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L876B:
    /* 876B  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L876D:
    /* 876D  mov	word ptr cs:song_tempo_lo,ax */
    ww(CODE_TEXT, 0x85A5, AX);
L8771:
    /* 8771  jmp	short tstep_next_delta */
    goto L8796;
L8773: /* tstep_not_tempo */
    /* 8773  cmp	al,MIDI_META_EOT */
    sub8(AL, 0x2F, 0);
L8775:
    /* 8775  jne	short tstep_not_eot */
    if (!ZF) goto L8784;
L8777:
    /* 8777  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L8778:
    /* 8778  mov	ax,TRACK_ENDED */
    AX = 0xFFFF;
L877B:
    /* 877B  mov	dx,ax */
    DX = AX;
L877D:
    /* 877D  dec	word ptr cs:song_tracks_live */
    ww(CODE_TEXT, 0x85A1, dec16(rw(CODE_TEXT, 0x85A1)));
L8782:
    /* 8782  jmp	short tstep_exit */
    goto L87A0;
L8784: /* tstep_not_eot */
    /* 8784  cmp	al,MIDI_META_CHAN_PREFIX */
    sub8(AL, 0x20, 0);
L8786:
    /* 8786  jne	short tstep_meta_skip */
    if (!ZF) goto L8790;
L8788:
    /* 8788  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8789:
    /* 8789  mov	cs:[bx+TRACK_PREFIX],al */
    wb(CODE_TEXT, BX + 0x80, AL);
L878E:
    /* 878E  jmp	short tstep_next_delta */
    goto L8796;

    /* any other meta event: skip its data */
L8790: /* tstep_meta_skip */
    /* 8790  mov	cl,ah */
    CL = AH;
L8792:
    /* 8792  add	si,cx */
    SI = (uint16_t)(SI + CX);
L8794:
    /* 8794  jmp	short tstep_next_delta */
    goto L8796;

    /* delta time of the next event: zero = play it now */
L8796: /* tstep_next_delta */
    /* 8796  call	_midi_read_varlen */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8891), 0x8799)) != 0) return c;
L8799:
    /* 8799  jne	short tstep_delta_wait */
    if (!ZF) goto L879D;
L879B:
    /* 879B  jmp	tstep_event */
    goto L873D;
L879D: /* tstep_delta_wait */
    /* 879D  call	_song_ptr_norm */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A23), 0x87A0)) != 0) return c;
L87A0: /* tstep_exit */
    /* 87A0  pop	cx */
    CX = pop16();
L87A1:
    /* 87A1  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L87A2: /* _song_tracks_prime */
    /* 87A2  mov	cx,word ptr cs:song_tracks_live */
    CX = rw(CODE_TEXT, 0x85A1);
L87A7:
    /* 87A7  mov	bx,offset song_track_tab */
    BX = 0x81CC;
L87AA: /* prime_loop */
    /* 87AA  lds	si,cs:[bx] */
    { uint16_t o_ = rw(CODE_TEXT, (uint16_t)(BX)), s_ = rw(CODE_TEXT, (uint16_t)(BX + 2));
    SI = o_;
    SET_DS(s_); }
L87AD:
    /* 87AD  call	_midi_read_varlen */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8891), 0x87B0)) != 0) return c;
L87B0:
    /* 87B0  jne	short prime_store */
    if (!ZF) goto L87B5;
L87B2:
    /* 87B2  call	_song_track_step */
    if ((c = asm_call(ASM_JMP(0x0000, 0x873C), 0x87B5)) != 0) return c;
L87B5: /* prime_store */
    /* 87B5  mov	cs:[bx+TRACK_DELTA_LO],ax */
    ww(CODE_TEXT, BX + 0x40, AX);
L87B9:
    /* 87B9  mov	cs:[bx+TRACK_DELTA_HI],dx */
    ww(CODE_TEXT, BX + 0x42, DX);
L87BD:
    /* 87BD  mov	cs:[bx],si */
    ww(CODE_TEXT, BX, SI);
L87C0:
    /* 87C0  mov	ax,ds */
    AX = asm_ds;
L87C2:
    /* 87C2  mov	cs:[bx+TRACK_EVENT_SEG],ax */
    ww(CODE_TEXT, BX + 0x2, AX);
L87C6:
    /* 87C6  inc	bx */
    BX = inc16(BX);
L87C7:
    /* 87C7  inc	bx */
    BX = inc16(BX);
L87C8:
    /* 87C8  inc	bx */
    BX = inc16(BX);
L87C9:
    /* 87C9  inc	bx */
    BX = inc16(BX);
L87CA:
    /* 87CA  loop	prime_loop */
    if (--CX) goto L87AA;
L87CC:
    /* 87CC  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _song_start */
L87CD: /* _song_start */
    /* 87CD  push	bp */
    push16(BP);
L87CE:
    /* 87CE  mov	bp,sp */
    BP = SP;
L87D0:
    /* 87D0  push	es */
    push16(asm_es);
L87D1:
    /* 87D1  push	ds */
    push16(asm_ds);
L87D2:
    /* 87D2  push	si */
    push16(SI);
L87D3:
    /* 87D3  push	di */
    push16(DI);
L87D4:
    /* 87D4  mov	ax,[bp+a_plays] */
    AX = rw(pSS, BP + 0xC);
L87D7:
    /* 87D7  mov	word ptr cs:song_plays_left,ax */
    ww(CODE_TEXT, 0x8483, AX);
L87DB:
    /* 87DB  les	si,[bp+a_bank] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    SI = o_;
    SET_ES(s_); }
L87DE:
    /* 87DE  mov	word ptr adlib_bank_off,si */
    ww(pDS, 0x5580, SI);
L87E2:
    /* 87E2  mov	si,es */
    SI = asm_es;
L87E4:
    /* 87E4  mov	word ptr adlib_bank_seg,si */
    ww(pDS, 0x5582, SI);
L87E8:
    /* 87E8  lds	si,[bp+a_song] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x4)), s_ = rw(pSS, (uint16_t)(BP + 0x4 + 2));
    SI = o_;
    SET_DS(s_); }
L87EB:
    /* 87EB  mov	word ptr cs:song_base_off,si */
    ww(CODE_TEXT, 0x8485, SI);
L87F0:
    /* 87F0  mov	ax,ds */
    AX = asm_ds;
L87F2:
    /* 87F2  mov	word ptr cs:song_base_seg,ax */
    ww(CODE_TEXT, 0x8487, AX);
L87F6:
    /* 87F6  call	_song_parse */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8809), 0x87F9)) != 0) return c;
L87F9:
    /* 87F9  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L87FB:
    /* 87FB  je	short sstart_exit */
    if (ZF) goto L8803;
L87FD:
    /* 87FD  call	_song_timer_restart */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8722), 0x8800)) != 0) return c;
L8800:
    /* 8800  mov	ax,1 */
    AX = 0x1;
L8803: /* sstart_exit */
    /* 8803  pop	di */
    DI = pop16();
L8804:
    /* 8804  pop	si */
    SI = pop16();
L8805:
    /* 8805  pop	ds */
    SET_DS(pop16());
L8806:
    /* 8806  pop	es */
    SET_ES(pop16());
L8807:
    /* 8807  pop	bp */
    BP = pop16();
L8808:
    /* 8808  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8809: /* _song_parse */
    /* 8809  cmp	word ptr [si],MIDI_TAG_MT */
    sub16(rw(pDS, SI), 0x544D, 0);
L880D:
    /* 880D  jne	parse_refused */
    if (!ZF) goto L888E;
L880F:
    /* 880F  nop */
    ;
L8810:
    /* 8810  nop */
    ;
L8811:
    /* 8811  nop */
    ;
L8812:
    /* 8812  inc	si */
    SI = (uint16_t)(SI + 1);
L8813:
    /* 8813  inc	si */
    SI = (uint16_t)(SI + 1);
L8814:
    /* 8814  cmp	word ptr [si],MIDI_TAG_HD */
    sub16(rw(pDS, SI), 0x6468, 0);
L8818:
    /* 8818  jne	parse_refused */
    if (!ZF) goto L888E;
L881A:
    /* 881A  nop */
    ;
L881B:
    /* 881B  nop */
    ;
L881C:
    /* 881C  nop */
    ;
L881D:
    /* 881D  inc	si */
    SI = (uint16_t)(SI + 1);
L881E:
    /* 881E  inc	si */
    SI = (uint16_t)(SI + 1);
L881F:
    /* 881F  cmp	word ptr [si],0 */
    sub16(rw(pDS, SI), 0x0, 0);
L8822:
    /* 8822  jne	parse_refused */
    if (!ZF) goto L888E;
L8824:
    /* 8824  nop */
    ;
L8825:
    /* 8825  nop */
    ;
L8826:
    /* 8826  nop */
    ;
L8827:
    /* 8827  inc	si */
    SI = (uint16_t)(SI + 1);
L8828:
    /* 8828  inc	si */
    SI = (uint16_t)(SI + 1);
L8829:
    /* 8829  cmp	word ptr [si],MIDI_HDR_LEN_BE */
    sub16(rw(pDS, SI), 0x600, 0);
L882D:
    /* 882D  jne	short parse_refused */
    if (!ZF) goto L888E;
L882F:
    /* 882F  inc	si */
    SI = (uint16_t)(SI + 1);
L8830:
    /* 8830  inc	si */
    SI = (uint16_t)(SI + 1);
L8831:
    /* 8831  cmp	word ptr [si],MIDI_FORMAT_2_BE */
    sub16(rw(pDS, SI), 0x200, 0);
L8835:
    /* 8835  je	short parse_refused */
    if (ZF) goto L888E;
L8837:
    /* 8837  inc	si */
    SI = (uint16_t)(SI + 1);
L8838:
    /* 8838  inc	si */
    SI = (uint16_t)(SI + 1);
L8839:
    /* 8839  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L883A:
    /* 883A  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L883C:
    /* 883C  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L883F:
    /* 883F  je	short parse_refused */
    if (ZF) goto L888E;
L8841:
    /* 8841  cmp	ax,SONG_MAX_TRACKS */
    sub16(AX, 0x10, 0);
L8844:
    /* 8844  jg	short parse_refused */
    if (!ZF && SF == OF) goto L888E;
L8846:
    /* 8846  mov	word ptr cs:song_tracks_live,ax */
    ww(CODE_TEXT, 0x85A1, AX);
L884A:
    /* 884A  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L884B:
    /* 884B  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L884D:
    /* 884D  test	ah,MIDI_DIV_SMPTE */
    logic8((uint8_t)(AH & 0x80));
L8850:
    /* 8850  jne	short parse_refused */
    if (!ZF) goto L888E;
L8852:
    /* 8852  mov	word ptr cs:song_division,ax */
    ww(CODE_TEXT, 0x85A3, AX);
L8856:
    /* 8856  mov	cx,word ptr cs:song_tracks_live */
    CX = rw(CODE_TEXT, 0x85A1);
L885B:
    /* 885B  mov	bx,offset song_track_tab */
    BX = 0x81CC;

    /* each track chunk: 'MTrk', a length below 64K; the pointer to its data goes into the table */
L885E: /* parse_track_loop */
    /* 885E  call	_song_ptr_norm */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A23), 0x8861)) != 0) return c;
L8861:
    /* 8861  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L8862:
    /* 8862  cmp	ax,MIDI_TAG_MT */
    sub16(AX, 0x544D, 0);
L8865:
    /* 8865  jne	short parse_refused */
    if (!ZF) goto L888E;
L8867:
    /* 8867  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L8868:
    /* 8868  cmp	ax,MIDI_TAG_RK */
    sub16(AX, 0x6B72, 0);
L886B:
    /* 886B  jne	short parse_refused */
    if (!ZF) goto L888E;
L886D:
    /* 886D  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L886E:
    /* 886E  cmp	ax,0 */
    sub16(AX, 0x0, 0);
L8871:
    /* 8871  jne	short parse_refused */
    if (!ZF) goto L888E;
L8873:
    /* 8873  lodsw */
    AX = rw(pDS, SI); SI = (uint16_t)(SI + STEP(2));
L8874:
    /* 8874  mov	cs:[bx],si */
    ww(CODE_TEXT, BX, SI);
L8877:
    /* 8877  inc	bx */
    BX = (uint16_t)(BX + 1);
L8878:
    /* 8878  inc	bx */
    BX = (uint16_t)(BX + 1);
L8879:
    /* 8879  mov	cs:[bx],ds */
    ww(CODE_TEXT, BX, asm_ds);
L887C:
    /* 887C  inc	bx */
    BX = (uint16_t)(BX + 1);
L887D:
    /* 887D  inc	bx */
    BX = (uint16_t)(BX + 1);
L887E:
    /* 887E  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L8880:
    /* 8880  add	si,ax */
    SI = add16(SI, AX, 0);
L8882:
    /* 8882  jb	short parse_refused */
    if (CF) goto L888E;
L8884:
    /* 8884  loop	parse_track_loop */
    if (--CX) goto L885E;
L8886:
    /* 8886  call	_song_tracks_prime */
    if ((c = asm_call(ASM_JMP(0x0000, 0x87A2), 0x8889)) != 0) return c;
L8889:
    /* 8889  mov	ax,0FFFFh */
    AX = 0xFFFF;
L888C:
    /* 888C  jmp	short parse_ret */
    goto L8890;
L888E: /* parse_refused */
    /* 888E  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L8890: /* parse_ret */
    /* 8890  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8891: /* _midi_read_varlen */
    /* 8891  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L8893:
    /* 8893  mov	dx,ax */
    DX = AX;
L8895:
    /* 8895  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8896:
    /* 8896  test	al,MIDI_VARLEN_MORE */
    logic8((uint8_t)(AL & 0x80));
L8898:
    /* 8898  je	short varlen_set_zf */
    if (ZF) goto L88DE;
L889A:
    /* 889A  mov	ah,al */
    AH = AL;
L889C:
    /* 889C  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L889D:
    /* 889D  test	al,MIDI_VARLEN_MORE */
    logic8((uint8_t)(AL & 0x80));
L889F:
    /* 889F  jne	short varlen_three */
    if (!ZF) goto L88AA;
L88A1:
    /* 88A1  and	ax,MIDI_VARLEN_DATA2 */
    AX = (uint16_t)(AX & 0x7F7F);
L88A4:
    /* 88A4  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L88A6:
    /* 88A6  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L88A8:
    /* 88A8  jmp	short varlen_set_zf */
    goto L88DE;
L88AA: /* varlen_three */
    /* 88AA  xchg	dx,ax */
    { uint16_t t_ = DX;
    DX = AX;
    AX = t_; }
L88AB:
    /* 88AB  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L88AC:
    /* 88AC  test	al,MIDI_VARLEN_MORE */
    logic8((uint8_t)(AL & 0x80));
L88AE:
    /* 88AE  jne	short varlen_four */
    if (!ZF) goto L88C6;
L88B0:
    /* 88B0  xchg	dl,ah */
    { uint8_t t_ = AH;
    AH = DL;
    DL = t_; }
L88B2:
    /* 88B2  xchg	dh,dl */
    { uint8_t t_ = DL;
    DL = DH;
    DH = t_; }
L88B4:
    /* 88B4  and	dx,MIDI_VARLEN_DATA2 */
    DX = (uint16_t)(DX & 0x7F7F);
L88B8:
    /* 88B8  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L88BA:
    /* 88BA  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L88BC:
    /* 88BC  shr	dl,1 */
    DL = shr8(DL, 1);
L88BE:
    /* 88BE  rcr	ax,1 */
    AX = rcr16(AX, 1);
L88C0:
    /* 88C0  shr	dl,1 */
    DL = shr8(DL, 1);
L88C2:
    /* 88C2  rcr	ax,1 */
    AX = rcr16(AX, 1);
L88C4:
    /* 88C4  jmp	short varlen_set_zf */
    goto L88DE;

    /* four bytes (bit 7 of the fourth is not tested) */
L88C6: /* varlen_four */
    /* 88C6  mov	ah,al */
    AH = AL;
L88C8:
    /* 88C8  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L88C9:
    /* 88C9  xchg	dx,ax */
    { uint16_t t_ = DX;
    DX = AX;
    AX = t_; }
L88CA:
    /* 88CA  and	dx,MIDI_VARLEN_DATA2 */
    DX = (uint16_t)(DX & 0x7F7F);
L88CE:
    /* 88CE  shl	dl,1 */
    DL = (uint8_t)(DL << 1);
L88D0:
    /* 88D0  shr	dx,1 */
    DX = (uint16_t)(DX >> 1);
L88D2:
    /* 88D2  shl	ax,1 */
    AX = (uint16_t)(AX << 1);
L88D4:
    /* 88D4  shl	al,1 */
    AL = (uint8_t)(AL << 1);
L88D6:
    /* 88D6  shr	dl,1 */
    DL = shr8(DL, 1);
L88D8:
    /* 88D8  rcr	ax,1 */
    AX = rcr16(AX, 1);
L88DA:
    /* 88DA  shr	dl,1 */
    DL = shr8(DL, 1);
L88DC:
    /* 88DC  rcr	ax,1 */
    AX = rcr16(AX, 1);

    /* ZF = (dx:ax == 0) */
L88DE: /* varlen_set_zf */
    /* 88DE  push	bx */
    push16(BX);
L88DF:
    /* 88DF  mov	bx,ax */
    BX = AX;
L88E1:
    /* 88E1  or	bx,dx */
    BX = logic16((uint16_t)(BX | DX));
L88E3:
    /* 88E3  pop	bx */
    BX = pop16();
L88E4:
    /* 88E4  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L88E5: /* _music_detect */
    /* 88E5  mov	cx,0FFFFh */
    CX = 0xFFFF;
L88E8:
    /* 88E8  mov	ax,word ptr music_state */
    AX = rw(pDS, 0x557A);
L88EB:
    /* 88EB  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L88ED:
    /* 88ED  jne	short mdet_ret */
    if (!ZF) goto L8919;
L88EF:
    /* 88EF  mov	ax,1 */
    AX = 0x1;
L88F2:
    /* 88F2  mov	word ptr music_state,ax */
    ww(pDS, 0x557A, AX);
L88F5:
    /* 88F5  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L88F7:
    /* 88F7  mov	word ptr music_detect_ran,ax */
    ww(pDS, 0x5584, AX);
L88FA:
    /* 88FA  push	cx */
    push16(CX);
L88FB:
    /* 88FB  call	_mpu_detect */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A75), 0x88FE)) != 0) return c;
L88FE:
    /* 88FE  pop	cx */
    CX = pop16();
L88FF:
    /* 88FF  mov	ax,MUSIC_DEV_MPU */
    AX = 0x4;
L8902:
    /* 8902  je	short mdet_probe_adlib */
    if (ZF) goto L8906;
L8904:
    /* 8904  or	cx,ax */
    CX = (uint16_t)(CX | AX);
L8906: /* mdet_probe_adlib */
    /* 8906  push	cx */
    push16(CX);
L8907:
    /* 8907  call	_adlib_detect */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B2A), 0x890A)) != 0) return c;
L890A:
    /* 890A  pop	cx */
    CX = pop16();
L890B:
    /* 890B  mov	ax,MUSIC_DEV_ADLIB */
    AX = 0x1;
L890E:
    /* 890E  je	short mdet_set_device */
    if (ZF) goto L8912;
L8910:
    /* 8910  or	cx,ax */
    CX = (uint16_t)(CX | AX);
L8912: /* mdet_set_device */
    /* 8912  mov	word ptr cs:music_dev_word,ax */
    ww(CODE_TEXT, 0x85B3, AX);
L8916:
    /* 8916  mov	word ptr music_dev_copy,ax */
    ww(pDS, 0x5586, AX);
L8919: /* mdet_ret */
    /* 8919  mov	ax,cx */
    AX = CX;
L891B:
    /* 891B  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L891D:
    /* 891D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L891E: /* _music_set_device */
    /* 891E  mov	cx,0FFFFh */
    CX = 0xFFFF;
L8921:
    /* 8921  mov	ax,word ptr music_state */
    AX = rw(pDS, 0x557A);
L8924:
    /* 8924  cmp	ax,1 */
    sub16(AX, 0x1, 0);
L8927:
    /* 8927  jne	short mforce_ret */
    if (!ZF) goto L8957;
L8929:
    /* 8929  mov	ax,2 */
    AX = 0x2;
L892C:
    /* 892C  mov	word ptr music_state,ax */
    ww(pDS, 0x557A, AX);

    /* stack arguments of _music_force_device */
L892F: /* _music_force_device */
    /* 892F  push	bp */
    push16(BP);
L8930:
    /* 8930  mov	bp,sp */
    BP = SP;
L8932:
    /* 8932  mov	ax,[bp+a_mask] */
    AX = rw(pSS, BP + 0x4);
L8935:
    /* 8935  pop	bp */
    BP = pop16();
L8936:
    /* 8936  mov	cx,0 */
    CX = 0x0;

    /* cx = number of the lowest set bit */
L8939: /* mforce_bit_loop */
    /* 8939  shr	ax,1 */
    AX = shr16(AX, 1);
L893B:
    /* 893B  jb	short mforce_bit_found */
    if (CF) goto L8947;
L893D:
    /* 893D  inc	cx */
    CX = (uint16_t)(CX + 1);
L893E:
    /* 893E  cmp	cx,16 */
    sub16(CX, 0x10, 0);
L8941:
    /* 8941  jne	mforce_bit_loop */
    if (!ZF) goto L8939;
L8943:
    /* 8943  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L8945:
    /* 8945  jmp	short mforce_speaker */
    goto L895C;
L8947: /* mforce_bit_found */
    /* 8947  mov	ax,0 */
    AX = 0x0;
L894A:
    /* 894A  rcl	ax,1 */
    AX = rcl16(AX, 1);
L894C:
    /* 894C  shl	ax,cl */
    AX = (uint16_t)(AX << (CL & 31));
L894E: /* mforce_store */
    /* 894E  mov	word ptr cs:music_dev_word,ax */
    ww(CODE_TEXT, 0x85B3, AX);
L8952:
    /* 8952  mov	word ptr music_dev_copy,ax */
    ww(pDS, 0x5586, AX);
L8955:
    /* 8955  mov	cx,ax */
    CX = AX;
L8957: /* mforce_ret */
    /* 8957  mov	ax,cx */
    AX = CX;
L8959:
    /* 8959  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L895B:
    /* 895B  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* mask 0: the PC speaker */
L895C: /* mforce_speaker */
    /* 895C  mov	bx,TICK_CHAN_SPEAKER */
    BX = 0x1;
L895F:
    /* 895F  mov	ax,SPK_TICK_HZ */
    AX = 0x64;
L8962:
    /* 8962  mov	dx,@code */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L8965:
    /* 8965  mov	cx,offset _spk_tick */
    CX = 0x9136;
L8968:
    /* 8968  call	_tick_chan_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DF9), 0x896B)) != 0) return c;
L896B:
    /* 896B  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L896D:
    /* 896D  mov	byte ptr cs:spk_gate_on,al */
    wb(CODE_TEXT, 0x83EE, AL);
L8971:
    /* 8971  mov	word ptr cs:spk_cur_divisor,ax */
    ww(CODE_TEXT, 0x83EF, AX);
L8975:
    /* 8975  jmp	mforce_store */
    goto L894E;
L8977: /* _music_play */
    /* 8977  push	ds */
    push16(asm_ds);
L8978:
    /* 8978  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L897B:
    /* 897B  mov	ds,ax */
    SET_DS(AX);
L897D:
    /* 897D  mov	ax,word ptr music_dev_copy */
    AX = rw(pDS, 0x5586);
L8980:
    /* 8980  cmp	ax,MUSIC_DEV_NONE */
    sub16(AX, 0x8000, 0);
L8983:
    /* 8983  mov	ax,0 */
    AX = 0x0;
L8986:
    /* 8986  je	short mplay_no_music */
    if (ZF) goto L8995;
L8988:
    /* 8988  mov	ax,TICK_CHAN_SONG */
    AX = 0x0;
L898B:
    /* 898B  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x898E)) != 0) return c;
L898E:
    /* 898E  pop	ds */
    SET_DS(pop16());
L898F:
    /* 898F  call	_music_silence */
    if ((c = asm_call(ASM_JMP(0x0000, 0x85B5), 0x8992)) != 0) return c;
L8992:
    /* 8992  jmp	_song_start */
    goto L87CD;
L8995: /* mplay_no_music */
    /* 8995  pop	ds */
    SET_DS(pop16());
L8996:
    /* 8996  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L8998:
    /* 8998  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8999: /* _music_playing */
    /* 8999  mov	ax,word ptr cs:song_tracks_live */
    AX = rw(CODE_TEXT, 0x85A1);
L899D:
    /* 899D  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L899F:
    /* 899F  jne	short mplaying_ret */
    if (!ZF) goto L89A7;
L89A1:
    /* 89A1  mov	ax,word ptr cs:song_plays_left */
    AX = rw(CODE_TEXT, 0x8483);
L89A5:
    /* 89A5  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L89A7: /* mplaying_ret */
    /* 89A7  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L89A8: /* _music_stop */
    /* 89A8  push	ds */
    push16(asm_ds);
L89A9:
    /* 89A9  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L89AC:
    /* 89AC  mov	ds,ax */
    SET_DS(AX);
L89AE:
    /* 89AE  mov	ax,TICK_CHAN_SONG */
    AX = 0x0;
L89B1:
    /* 89B1  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x89B4)) != 0) return c;
L89B4:
    /* 89B4  pop	ds */
    SET_DS(pop16());
L89B5:
    /* 89B5  call	_music_silence */
    if ((c = asm_call(ASM_JMP(0x0000, 0x85B5), 0x89B8)) != 0) return c;
L89B8:
    /* 89B8  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L89B9:
    /* 89B9  push	ds */
    push16(asm_ds);
L89BA:
    /* 89BA  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L89BD:
    /* 89BD  mov	ds,ax */
    SET_DS(AX);
L89BF:
    /* 89BF  mov	ax,1 */
    AX = 0x1;
L89C2:
    /* 89C2  mov	word ptr music_detect_ran,ax */
    ww(pDS, 0x5584, AX);
L89C5:
    /* 89C5  mov	ax,TICK_CHAN_SONG */
    AX = 0x0;
L89C8:
    /* 89C8  call	_tick_chan_stop */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E1F), 0x89CB)) != 0) return c;
L89CB:
    /* 89CB  pop	ds */
    SET_DS(pop16());
L89CC:
    /* 89CC  call	_music_silence */
    if ((c = asm_call(ASM_JMP(0x0000, 0x85B5), 0x89CF)) != 0) return c;
L89CF:
    /* 89CF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L89D0:
    /* 89D0  push	ds */
    push16(asm_ds);
L89D1:
    /* 89D1  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L89D4:
    /* 89D4  mov	ds,ax */
    SET_DS(AX);
L89D6:
    /* 89D6  mov	ax,word ptr music_detect_ran */
    AX = rw(pDS, 0x5584);
L89D9:
    /* 89D9  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L89DB:
    /* 89DB  je	short mstop_dead_ret */
    if (ZF) goto L89E0;
L89DD:
    /* 89DD  call	_song_timer_start */
    if ((c = asm_call(ASM_JMP(0x0000, 0x86E9), 0x89E0)) != 0) return c;
L89E0: /* mstop_dead_ret */
    /* 89E0  pop	ds */
    SET_DS(pop16());
L89E1:
    /* 89E1  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L89E2: /* _mpu_write */
    /* 89E2  push	cx */
    push16(CX);
L89E3:
    /* 89E3  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L89E5:
    /* 89E5  mov	dx,PORT_MPU_CMD_STAT */
    DX = 0x331;
L89E8: /* mpuw_wait */
    /* 89E8  in	al,dx */
    AL = asm_in8(DX);
L89E9:
    /* 89E9  test	al,MPU_STAT_OUT_BUSY */
    logic8((uint8_t)(AL & 0x40));
L89EB:
    /* 89EB  loopne	mpuw_wait */
    if (--CX && !ZF) goto L89E8;
L89ED:
    /* 89ED  jne	short mpuw_timeout */
    if (!ZF) goto L89F5;
L89EF:
    /* 89EF  dec	dx */
    DX = dec16(DX);
L89F0:
    /* 89F0  mov	al,ah */
    AL = AH;
L89F2:
    /* 89F2  out	dx,al */
    asm_out8(DX, AL);
L89F3: /* mpuw_exit */
    /* 89F3  pop	cx */
    CX = pop16();
L89F4:
    /* 89F4  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* timeout: cx = 0 here */
L89F5: /* mpuw_timeout */
    /* 89F5  push	ds */
    push16(asm_ds);
L89F6:
    /* 89F6  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L89F9:
    /* 89F9  mov	ds,ax */
    SET_DS(AX);
L89FB:
    /* 89FB  mov	word ptr mpu_present,cx */
    ww(pDS, 0x557C, CX);
L89FF:
    /* 89FF  pop	ds */
    SET_DS(pop16());
L8A00:
    /* 8A00  mov	word ptr cs:song_tracks_live,cx */
    ww(CODE_TEXT, 0x85A1, CX);
L8A05:
    /* 8A05  jmp	mpuw_exit */
    goto L89F3;
L8A07: /* _midi_drum_on */
    /* 8A07  mov	ah,MIDI_NOTE_ON_CH10 */
    AH = 0x99;
L8A09:
    /* 8A09  jmp	short _midi_send_msg3 */
    goto L8A0D;
L8A0B:
    /* 8A0B  mov	ah,MIDI_NOTE_OFF_CH10 */
    AH = 0x89;
L8A0D: /* _midi_send_msg3 */
    /* 8A0D  push	bp */
    push16(BP);
L8A0E:
    /* 8A0E  mov	bp,sp */
    BP = SP;
L8A10:
    /* 8A10  push	dx */
    push16(DX);
L8A11:
    /* 8A11  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A14)) != 0) return c;
L8A14:
    /* 8A14  mov	ah,[bp+4] */
    AH = rb(pSS, BP + 0x4);
L8A17:
    /* 8A17  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A1A)) != 0) return c;
L8A1A:
    /* 8A1A  mov	ah,[bp+6] */
    AH = rb(pSS, BP + 0x6);
L8A1D:
    /* 8A1D  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A20)) != 0) return c;
L8A20:
    /* 8A20  pop	dx */
    DX = pop16();
L8A21:
    /* 8A21  pop	bp */
    BP = pop16();
L8A22:
    /* 8A22  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8A23: /* _song_ptr_norm */
    /* 8A23  push	ax */
    push16(AX);
L8A24:
    /* 8A24  push	bx */
    push16(BX);
L8A25:
    /* 8A25  mov	ax,si */
    AX = SI;
L8A27:
    /* 8A27  and	si,15 */
    SI = (uint16_t)(SI & 0xF);
L8A2A:
    /* 8A2A  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L8A2C:
    /* 8A2C  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L8A2E:
    /* 8A2E  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L8A30:
    /* 8A30  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L8A32:
    /* 8A32  mov	bx,ds */
    BX = asm_ds;
L8A34:
    /* 8A34  add	ax,bx */
    AX = add16(AX, BX, 0);
L8A36:
    /* 8A36  mov	ds,ax */
    SET_DS(AX);
L8A38:
    /* 8A38  pop	bx */
    BX = pop16();
L8A39:
    /* 8A39  pop	ax */
    AX = pop16();
L8A3A:
    /* 8A3A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8A3B: /* _spk_io_delay */
    /* 8A3B  push	cx */
    push16(CX);
L8A3C:
    /* 8A3C  mov	cx,4 */
    CX = 0x4;
L8A3F: /* spkdly_loop */
    /* 8A3F  loop	spkdly_loop */
    if (--CX) goto L8A3F;
L8A41:
    /* 8A41  pop	cx */
    CX = pop16();
L8A42:
    /* 8A42  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8A43:
    /* 8A43  push	cx */
    push16(CX);
L8A44:
    /* 8A44  mov	word ptr cs:song_tracks_live,0 */
    ww(CODE_TEXT, 0x85A1, 0x0);
L8A4B:
    /* 8A4B  mov	cx,MIDI_CHANNELS */
    CX = 0x10;
L8A4E:
    /* 8A4E  mov	bh,MIDI_CONTROL */
    BH = 0xB0;
L8A50: /* spkdly_dead_chan */
    /* 8A50  mov	bl,MIDI_CC_ALL_NOTES_OFF */
    BL = 0x7B;
L8A52:
    /* 8A52  call	_mpu_send_ctrl_7f */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A65), 0x8A55)) != 0) return c;
L8A55:
    /* 8A55  mov	bl,MIDI_CC_RESET_CTRLS */
    BL = 0x79;
L8A57:
    /* 8A57  call	_mpu_send_ctrl_7f */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A65), 0x8A5A)) != 0) return c;
L8A5A:
    /* 8A5A  mov	bl,MIDI_CC_VOLUME */
    BL = 0x7;
L8A5C:
    /* 8A5C  call	_mpu_send_ctrl_7f */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A65), 0x8A5F)) != 0) return c;
L8A5F:
    /* 8A5F  inc	bh */
    BH = inc8(BH);
L8A61:
    /* 8A61  loop	spkdly_dead_chan */
    if (--CX) goto L8A50;
L8A63:
    /* 8A63  pop	cx */
    CX = pop16();
L8A64:
    /* 8A64  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8A65: /* _mpu_send_ctrl_7f */
    /* 8A65  mov	ah,bh */
    AH = BH;
L8A67:
    /* 8A67  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A6A)) != 0) return c;
L8A6A:
    /* 8A6A  mov	ah,bl */
    AH = BL;
L8A6C:
    /* 8A6C  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A6F)) != 0) return c;
L8A6F:
    /* 8A6F  mov	ah,MIDI_DATA_MAX */
    AH = 0x7F;
L8A71:
    /* 8A71  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8A74)) != 0) return c;
L8A74:
    /* 8A74  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8A75: /* _mpu_detect */
    /* 8A75  push	ax */
    push16(AX);
L8A76:
    /* 8A76  push	bx */
    push16(BX);
L8A77:
    /* 8A77  push	cx */
    push16(CX);
L8A78:
    /* 8A78  push	dx */
    push16(DX);
L8A79:
    /* 8A79  cmp	word ptr mpu_present,0 */
    sub16(rw(pDS, 0x557C), 0x0, 0);
L8A7E:
    /* 8A7E  je	short mpudet_exit */
    if (ZF) goto L8AC6;
L8A80:
    /* 8A80  mov	cx,MPU_POLL_LIMIT */
    CX = 0x1388;
L8A83:
    /* 8A83  mov	dx,PORT_MPU_CMD_STAT */
    DX = 0x331;
L8A86: /* mpudet_wait_cmd */
    /* 8A86  in	al,dx */
    AL = asm_in8(DX);
L8A87:
    /* 8A87  test	al,MPU_STAT_OUT_BUSY */
    logic8((uint8_t)(AL & 0x40));
L8A89:
    /* 8A89  loopne	mpudet_wait_cmd */
    if (--CX && !ZF) goto L8A86;
L8A8B:
    /* 8A8B  jne	short mpudet_absent */
    if (!ZF) goto L8AC0;
L8A8D:
    /* 8A8D  mov	al,MPU_CMD_RESET */
    AL = 0xFF;
L8A8F:
    /* 8A8F  out	dx,al */
    asm_out8(DX, AL);
L8A90:
    /* 8A90  mov	bx,3 */
    BX = 0x3;
L8A93: /* mpudet_ack_try */
    /* 8A93  mov	cx,MPU_POLL_LIMIT */
    CX = 0x1388;
L8A96:
    /* 8A96  mov	dx,PORT_MPU_CMD_STAT */
    DX = 0x331;
L8A99: /* mpudet_wait_data */
    /* 8A99  in	al,dx */
    AL = asm_in8(DX);
L8A9A:
    /* 8A9A  test	al,MPU_STAT_NO_DATA */
    logic8((uint8_t)(AL & 0x80));
L8A9C:
    /* 8A9C  loopne	mpudet_wait_data */
    if (--CX && !ZF) goto L8A99;
L8A9E:
    /* 8A9E  jne	short mpudet_no_ack */
    if (!ZF) goto L8ABD;
L8AA0:
    /* 8AA0  mov	dx,PORT_MPU_DATA */
    DX = 0x330;
L8AA3:
    /* 8AA3  in	al,dx */
    AL = asm_in8(DX);
L8AA4:
    /* 8AA4  cmp	al,MPU_ACK */
    sub8(AL, 0xFE, 0);
L8AA6:
    /* 8AA6  jne	short mpudet_no_ack */
    if (!ZF) goto L8ABD;
L8AA8:
    /* 8AA8  mov	cx,MPU_POLL_LIMIT */
    CX = 0x1388;
L8AAB:
    /* 8AAB  mov	dx,PORT_MPU_CMD_STAT */
    DX = 0x331;
L8AAE: /* mpudet_wait_uart */
    /* 8AAE  in	al,dx */
    AL = asm_in8(DX);
L8AAF:
    /* 8AAF  test	al,MPU_STAT_OUT_BUSY */
    logic8((uint8_t)(AL & 0x40));
L8AB1:
    /* 8AB1  loopne	mpudet_wait_uart */
    if (--CX && !ZF) goto L8AAE;
L8AB3:
    /* 8AB3  jne	short mpudet_absent */
    if (!ZF) goto L8AC0;
L8AB5:
    /* 8AB5  mov	dx,PORT_MPU_CMD_STAT */
    DX = 0x331;
L8AB8:
    /* 8AB8  mov	al,MPU_CMD_UART */
    AL = 0x3F;
L8ABA:
    /* 8ABA  out	dx,al */
    asm_out8(DX, AL);
L8ABB:
    /* 8ABB  jmp	short mpudet_exit */
    goto L8AC6;
L8ABD: /* mpudet_no_ack */
    /* 8ABD  dec	bx */
    BX = dec16(BX);
L8ABE:
    /* 8ABE  jne	mpudet_ack_try */
    if (!ZF) goto L8A93;
L8AC0: /* mpudet_absent */
    /* 8AC0  mov	word ptr mpu_present,0 */
    ww(pDS, 0x557C, 0x0);
L8AC6: /* mpudet_exit */
    /* 8AC6  pop	dx */
    DX = pop16();
L8AC7:
    /* 8AC7  pop	cx */
    CX = pop16();
L8AC8:
    /* 8AC8  pop	bx */
    BX = pop16();
L8AC9:
    /* 8AC9  pop	cx */
    CX = pop16();
L8ACA:
    /* 8ACA  mov	ax,word ptr mpu_present */
    AX = rw(pDS, 0x557C);
L8ACD:
    /* 8ACD  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L8ACF:
    /* 8ACF  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8AD0: /* _mpu_notes_off */
    /* 8AD0  push	dx */
    push16(DX);
L8AD1:
    /* 8AD1  push	cx */
    push16(CX);
L8AD2:
    /* 8AD2  push	bx */
    push16(BX);
L8AD3:
    /* 8AD3  push	ax */
    push16(AX);
L8AD4:
    /* 8AD4  mov	bx,9009h */
    BX = 0x9009;
L8AD7: /* mpuoff_chan_loop */
    /* 8AD7  mov	cx,MIDI_DATA_MAX */
    CX = 0x7F;
L8ADA: /* mpuoff_note_loop */
    /* 8ADA  mov	ah,bh */
    AH = BH;
L8ADC:
    /* 8ADC  add	ah,bl */
    AH = (uint8_t)(AH + BL);
L8ADE:
    /* 8ADE  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8AE1)) != 0) return c;
L8AE1:
    /* 8AE1  mov	ah,cl */
    AH = CL;
L8AE3:
    /* 8AE3  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8AE6)) != 0) return c;
L8AE6:
    /* 8AE6  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L8AE8:
    /* 8AE8  call	_mpu_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x89E2), 0x8AEB)) != 0) return c;
L8AEB:
    /* 8AEB  loop	mpuoff_note_loop */
    if (--CX) goto L8ADA;
L8AED:
    /* 8AED  dec	bl */
    BL = dec8(BL);
L8AEF:
    /* 8AEF  jne	mpuoff_chan_loop */
    if (!ZF) goto L8AD7;
L8AF1:
    /* 8AF1  pop	ax */
    AX = pop16();
L8AF2:
    /* 8AF2  pop	bx */
    BX = pop16();
L8AF3:
    /* 8AF3  pop	cx */
    CX = pop16();
L8AF4:
    /* 8AF4  pop	dx */
    DX = pop16();
L8AF5:
    /* 8AF5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8AF6: /* _mpu_ev_escape */
    /* 8AF6  push	ax */
    push16(AX);
L8AF7:
    /* 8AF7  push	cx */
    push16(CX);
L8AF8:
    /* 8AF8  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8AF9:
    /* 8AF9  mov	cl,al */
    CL = AL;
L8AFB:
    /* 8AFB  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8AFC:
    /* 8AFC  dec	cl */
    CL = (uint8_t)(CL - 1);
L8AFE:
    /* 8AFE  call	_mpu_send_run */
    if ((c = asm_call(ASM_JMP(0x0000, 0x872E), 0x8B01)) != 0) return c;
L8B01:
    /* 8B01  pop	cx */
    CX = pop16();
L8B02:
    /* 8B02  pop	ax */
    AX = pop16();
L8B03:
    /* 8B03  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B04: /* _mpu_ev_sysex */
    /* 8B04  push	cx */
    push16(CX);
L8B05:
    /* 8B05  mov	cl,[si] */
    CL = rb(pDS, SI);
L8B07:
    /* 8B07  inc	si */
    SI = (uint16_t)(SI + 1);
L8B08:
    /* 8B08  call	_mpu_send_run */
    if ((c = asm_call(ASM_JMP(0x0000, 0x872E), 0x8B0B)) != 0) return c;
L8B0B:
    /* 8B0B  pop	cx */
    CX = pop16();
L8B0C:
    /* 8B0C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B0D: /* _mpu_ev_channel */
    /* 8B0D  push	cx */
    push16(CX);
L8B0E:
    /* 8B0E  test	al,MIDI_CHAN_MASK */
    logic8((uint8_t)(AL & 0xF));
L8B10:
    /* 8B10  jne	short mpuch_have_chan */
    if (!ZF) goto L8B17;
L8B12:
    /* 8B12  or	al,cs:[bx+TRACK_PREFIX] */
    AL = (uint8_t)(AL | rb(CODE_TEXT, BX + 0x80));
L8B17: /* mpuch_have_chan */
    /* 8B17  mov	cx,2 */
    CX = 0x2;
L8B1A:
    /* 8B1A  mov	ah,al */
    AH = AL;
L8B1C:
    /* 8B1C  and	ah,MIDI_STATUS_MASK */
    AH = (uint8_t)(AH & 0xF0);
L8B1F:
    /* 8B1F  cmp	ah,MIDI_PROGRAM */
    sub8(AH, 0xC0, 0);
L8B22:
    /* 8B22  jne	short mpuch_send */
    if (!ZF) goto L8B25;
L8B24:
    /* 8B24  dec	cx */
    CX = (uint16_t)(CX - 1);
L8B25: /* mpuch_send */
    /* 8B25  call	_mpu_send_run */
    if ((c = asm_call(ASM_JMP(0x0000, 0x872E), 0x8B28)) != 0) return c;
L8B28:
    /* 8B28  pop	cx */
    CX = pop16();
L8B29:
    /* 8B29  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B2A: /* _adlib_detect */
    /* 8B2A  mov	ax,1 */
    AX = 0x1;
L8B2D:
    /* 8B2D  mov	word ptr adlib_present,ax */
    ww(pDS, 0x557E, AX);
L8B30:
    /* 8B30  call	_adlib_probe */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8FB6), 0x8B33)) != 0) return c;
L8B33:
    /* 8B33  je	short adet_absent */
    if (ZF) goto L8B3A;
L8B35:
    /* 8B35  call	_adlib_reset */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8EEB), 0x8B38)) != 0) return c;
L8B38:
    /* 8B38  jmp	short adet_ret */
    goto L8B40;
L8B3A: /* adet_absent */
    /* 8B3A  mov	word ptr adlib_present,0 */
    ww(pDS, 0x557E, 0x0);
L8B40: /* adet_ret */
    /* 8B40  mov	ax,word ptr adlib_present */
    AX = rw(pDS, 0x557E);
L8B43:
    /* 8B43  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L8B45:
    /* 8B45  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B46:
    /* 8B46  mov	ax,1 */
    AX = 0x1;
L8B49:
    /* 8B49  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B4C)) != 0) return c;
L8B4C:
    /* 8B4C  mov	ax,102h */
    AX = 0x102;
L8B4F:
    /* 8B4F  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B52)) != 0) return c;
L8B52:
    /* 8B52  mov	ax,203h */
    AX = 0x203;
L8B55:
    /* 8B55  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B58)) != 0) return c;
L8B58:
    /* 8B58  mov	ax,304h */
    AX = 0x304;
L8B5B:
    /* 8B5B  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B5E)) != 0) return c;
L8B5E:
    /* 8B5E  mov	ax,405h */
    AX = 0x405;
L8B61:
    /* 8B61  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B64)) != 0) return c;
L8B64:
    /* 8B64  mov	ax,506h */
    AX = 0x506;
L8B67:
    /* 8B67  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8B6A)) != 0) return c;
L8B6A:
    /* 8B6A  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B6B: /* _adlib_program */
    /* 8B6B  push	ax */
    push16(AX);
L8B6C:
    /* 8B6C  push	di */
    push16(DI);
L8B6D:
    /* 8B6D  push	si */
    push16(SI);
L8B6E:
    /* 8B6E  push	cx */
    push16(CX);
L8B6F:
    /* 8B6F  push	ds */
    push16(asm_ds);
L8B70:
    /* 8B70  push	bx */
    push16(BX);
L8B71:
    /* 8B71  push	es */
    push16(asm_es);
L8B72:
    /* 8B72  mov	bl,al */
    BL = AL;
L8B74:
    /* 8B74  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L8B76:
    /* 8B76  call	_adlib_bank_patch */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B81), 0x8B79)) != 0) return c;
L8B79:
    /* 8B79  pop	es */
    SET_ES(pop16());
L8B7A:
    /* 8B7A  pop	bx */
    BX = pop16();
L8B7B:
    /* 8B7B  pop	ds */
    SET_DS(pop16());
L8B7C:
    /* 8B7C  pop	cx */
    CX = pop16();
L8B7D:
    /* 8B7D  pop	si */
    SI = pop16();
L8B7E:
    /* 8B7E  pop	di */
    DI = pop16();
L8B7F:
    /* 8B7F  pop	ax */
    AX = pop16();
L8B80:
    /* 8B80  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8B81: /* _adlib_bank_patch */
    /* 8B81  push	si */
    push16(SI);
L8B82:
    /* 8B82  push	di */
    push16(DI);
L8B83:
    /* 8B83  push	ds */
    push16(asm_ds);
L8B84:
    /* 8B84  push	es */
    push16(asm_es);
L8B85:
    /* 8B85  mov	si,DGROUP */
    SI = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8B88:
    /* 8B88  mov	ds,si */
    SET_DS(SI);
L8B8A:
    /* 8B8A  lds	si,dword ptr adlib_bank_off */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x5580)), s_ = rw(pDS, (uint16_t)(0x5580 + 2));
    SI = o_;
    SET_DS(s_); }
L8B8E:
    /* 8B8E  mov	di,[si+BANK_LIST_OFS] */
    DI = rw(pDS, SI + 0xC);
L8B91:
    /* 8B91  add	di,si */
    DI = (uint16_t)(DI + SI);
L8B93:
    /* 8B93  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8B95:
    /* 8B95  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8B97:
    /* 8B97  mov	cx,bx */
    CX = BX;
L8B99:
    /* 8B99  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8B9B:
    /* 8B9B  add	bx,cx */
    BX = (uint16_t)(BX + CX);
L8B9D:
    /* 8B9D  add	di,bx */
    DI = (uint16_t)(DI + BX);
L8B9F:
    /* 8B9F  mov	bx,[di] */
    BX = rw(pDS, DI);
L8BA1:
    /* 8BA1  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8BA3:
    /* 8BA3  mov	di,bx */
    DI = BX;
L8BA5:
    /* 8BA5  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8BA7:
    /* 8BA7  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8BA9:
    /* 8BA9  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8BAB:
    /* 8BAB  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L8BAD:
    /* 8BAD  sub	bx,di */
    BX = (uint16_t)(BX - DI);
L8BAF:
    /* 8BAF  mov	di,[si+BANK_PATCHES_OFS] */
    DI = rw(pDS, SI + 0x10);
L8BB2:
    /* 8BB2  add	di,si */
    DI = (uint16_t)(DI + SI);
L8BB4:
    /* 8BB4  add	di,bx */
    DI = (uint16_t)(DI + BX);
L8BB6:
    /* 8BB6  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L8BB8:
    /* 8BB8  push	ds */
    push16(asm_ds);
L8BB9:
    /* 8BB9  push	di */
    push16(DI);
L8BBA:
    /* 8BBA  mov	al,ah */
    AL = AH;
L8BBC:
    /* 8BBC  pop	di */
    DI = pop16();
L8BBD:
    /* 8BBD  pop	ds */
    SET_DS(pop16());
L8BBE:
    /* 8BBE  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L8BC0:
    /* 8BC0  call	_adlib_load_patch */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8BC8), 0x8BC3)) != 0) return c;
L8BC3:
    /* 8BC3  pop	es */
    SET_ES(pop16());
L8BC4:
    /* 8BC4  pop	ds */
    SET_DS(pop16());
L8BC5:
    /* 8BC5  pop	di */
    DI = pop16();
L8BC6:
    /* 8BC6  pop	si */
    SI = pop16();
L8BC7:
    /* 8BC7  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8BC8: /* _adlib_load_patch */
    /* 8BC8  push	ax */
    push16(AX);
L8BC9:
    /* 8BC9  push	bx */
    push16(BX);
L8BCA:
    /* 8BCA  push	cx */
    push16(CX);
L8BCB:
    /* 8BCB  push	dx */
    push16(DX);
L8BCC:
    /* 8BCC  push	ax */
    push16(AX);
L8BCD:
    /* 8BCD  mov	ah,OPL_REG_KBD_SPLIT */
    AH = 0x8;
L8BCF:
    /* 8BCF  mov	al,0 */
    AL = 0x0;
L8BD1:
    /* 8BD1  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8BD4)) != 0) return c;
L8BD4:
    /* 8BD4  pop	ax */
    AX = pop16();
L8BD5:
    /* 8BD5  mov	dh,[bx+di] */
    DH = rb(pDS, BX + DI);
L8BD7:
    /* 8BD7  and	dh,dh */
    DH = logic8((uint8_t)(DH & DH));
L8BD9:
    /* 8BD9  je $+5 */
    if (ZF) goto L8BDE;
L8BDB:
    /* 8BDB  jmp	apatch_perc */
    goto L8D86;
L8BDE: /* apatch_melodic */
    /* 8BDE  mov	dl,al */
    DL = AL;
L8BE0:
    /* 8BE0  add	dl,OPL_REG_FEEDBACK */
    DL = (uint8_t)(DL + 0xC0);
L8BE3:
    /* 8BE3  mov	dh,[bx+di+PATCH_MOD_FEEDBACK] */
    DH = rb(pDS, BX + DI + 0x4);
L8BE6:
    /* 8BE6  and	dh,7 */
    DH = (uint8_t)(DH & 0x7);
L8BE9:
    /* 8BE9  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8BEB:
    /* 8BEB  mov	ah,[bx+di+PATCH_MOD_CONNECT] */
    AH = rb(pDS, BX + DI + 0xE);
L8BEE:
    /* 8BEE  and	ah,1 */
    AH = (uint8_t)(AH & 0x1);
L8BF1:
    /* 8BF1  xor	ah,1 */
    AH = (uint8_t)(AH ^ 0x1);
L8BF4:
    /* 8BF4  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8BF6:
    /* 8BF6  push	ax */
    push16(AX);
L8BF7:
    /* 8BF7  mov	ah,dl */
    AH = DL;
L8BF9:
    /* 8BF9  mov	al,dh */
    AL = DH;
L8BFB:
    /* 8BFB  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8BFE)) != 0) return c;
L8BFE:
    /* 8BFE  pop	ax */
    AX = pop16();
L8BFF:
    /* 8BFF  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L8C01:
    /* 8C01  push	ds */
    push16(asm_ds);
L8C02:
    /* 8C02  push	di */
    push16(DI);
L8C03:
    /* 8C03  mov	cx,DGROUP */
    CX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8C06:
    /* 8C06  mov	ds,cx */
    SET_DS(CX);
L8C08:
    /* 8C08  mov	di,offset DGROUP:_adlib_op_ofs */
    DI = 0x5593;
L8C0B:
    /* 8C0B  add	di,ax */
    DI = (uint16_t)(DI + AX);
L8C0D:
    /* 8C0D  mov	al,[di] */
    AL = rb(pDS, DI);
L8C0F:
    /* 8C0F  pop	di */
    DI = pop16();
L8C10:
    /* 8C10  pop	ds */
    SET_DS(pop16());
L8C11:
    /* 8C11  mov	dl,al */
    DL = AL;
L8C13:
    /* 8C13  add	dl,OPL_REG_LEVEL */
    DL = (uint8_t)(DL + 0x40);
L8C16:
    /* 8C16  mov	dh,[bx+di+PATCH_MOD_LEVEL] */
    DH = rb(pDS, BX + DI + 0xA);
L8C19:
    /* 8C19  and	dh,OPL_LEVEL_MASK */
    DH = (uint8_t)(DH & 0x3F);
L8C1C:
    /* 8C1C  mov	ah,[bx+di+PATCH_MOD_KSL] */
    AH = rb(pDS, BX + DI + 0x2);
L8C1F:
    /* 8C1F  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8C21:
    /* 8C21  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8C23:
    /* 8C23  and	ah,OPL_KSL_MASK */
    AH = (uint8_t)(AH & 0xC0);
L8C26:
    /* 8C26  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8C28:
    /* 8C28  push	ax */
    push16(AX);
L8C29:
    /* 8C29  mov	ah,dl */
    AH = DL;
L8C2B:
    /* 8C2B  mov	al,dh */
    AL = DH;
L8C2D:
    /* 8C2D  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8C30)) != 0) return c;
L8C30:
    /* 8C30  pop	ax */
    AX = pop16();
L8C31:
    /* 8C31  mov	dl,al */
    DL = AL;
L8C33:
    /* 8C33  add	dl,OPL_REG_ATTACK_DECAY */
    DL = (uint8_t)(DL + 0x60);
L8C36:
    /* 8C36  mov	dh,[bx+di+PATCH_MOD_ATTACK] */
    DH = rb(pDS, BX + DI + 0x5);
L8C39:
    /* 8C39  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8C3C:
    /* 8C3C  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C3E:
    /* 8C3E  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C40:
    /* 8C40  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C42:
    /* 8C42  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C44:
    /* 8C44  mov	ah,[bx+di+PATCH_MOD_DECAY] */
    AH = rb(pDS, BX + DI + 0x8);
L8C47:
    /* 8C47  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8C4A:
    /* 8C4A  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8C4C:
    /* 8C4C  push	ax */
    push16(AX);
L8C4D:
    /* 8C4D  mov	ah,dl */
    AH = DL;
L8C4F:
    /* 8C4F  mov	al,dh */
    AL = DH;
L8C51:
    /* 8C51  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8C54)) != 0) return c;
L8C54:
    /* 8C54  pop	ax */
    AX = pop16();
L8C55:
    /* 8C55  mov	dl,al */
    DL = AL;
L8C57:
    /* 8C57  add	dl,OPL_REG_SUSTAIN_REL */
    DL = (uint8_t)(DL + 0x80);
L8C5A:
    /* 8C5A  mov	dh,[bx+di+PATCH_MOD_SUSTAIN] */
    DH = rb(pDS, BX + DI + 0x6);
L8C5D:
    /* 8C5D  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8C60:
    /* 8C60  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C62:
    /* 8C62  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C64:
    /* 8C64  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C66:
    /* 8C66  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8C68:
    /* 8C68  mov	ah,[bx+di+PATCH_MOD_RELEASE] */
    AH = rb(pDS, BX + DI + 0x9);
L8C6B:
    /* 8C6B  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8C6E:
    /* 8C6E  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8C70:
    /* 8C70  push	ax */
    push16(AX);
L8C71:
    /* 8C71  mov	ah,dl */
    AH = DL;
L8C73:
    /* 8C73  mov	al,dh */
    AL = DH;
L8C75:
    /* 8C75  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8C78)) != 0) return c;
L8C78:
    /* 8C78  pop	ax */
    AX = pop16();
L8C79:
    /* 8C79  mov	dl,al */
    DL = AL;
L8C7B:
    /* 8C7B  add	dl,OPL_REG_CHAR */
    DL = (uint8_t)(DL + 0x20);
L8C7E:
    /* 8C7E  mov	dh,[bx+di+PATCH_MOD_MULT] */
    DH = rb(pDS, BX + DI + 0x3);
L8C81:
    /* 8C81  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8C84:
    /* 8C84  mov	ah,[bx+di+PATCH_MOD_TREMOLO] */
    AH = rb(pDS, BX + DI + 0xB);
L8C87:
    /* 8C87  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8C89:
    /* 8C89  je	short apatch_mod_no_trem */
    if (ZF) goto L8C8E;
L8C8B:
    /* 8C8B  or	dh,OPL_CHAR_TREMOLO */
    DH = (uint8_t)(DH | 0x80);
L8C8E: /* apatch_mod_no_trem */
    /* 8C8E  mov	ah,[bx+di+PATCH_MOD_VIBRATO] */
    AH = rb(pDS, BX + DI + 0xC);
L8C91:
    /* 8C91  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8C93:
    /* 8C93  je	short apatch_mod_no_vib */
    if (ZF) goto L8C98;
L8C95:
    /* 8C95  or	dh,OPL_CHAR_VIBRATO */
    DH = (uint8_t)(DH | 0x40);
L8C98: /* apatch_mod_no_vib */
    /* 8C98  mov	ah,[bx+di+PATCH_MOD_SUSTAINED] */
    AH = rb(pDS, BX + DI + 0x7);
L8C9B:
    /* 8C9B  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8C9D:
    /* 8C9D  je	short apatch_mod_no_sus */
    if (ZF) goto L8CA2;
L8C9F:
    /* 8C9F  or	dh,OPL_CHAR_SUSTAINED */
    DH = (uint8_t)(DH | 0x20);
L8CA2: /* apatch_mod_no_sus */
    /* 8CA2  mov	ah,[bx+di+PATCH_MOD_KSR] */
    AH = rb(pDS, BX + DI + 0xD);
L8CA5:
    /* 8CA5  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8CA7:
    /* 8CA7  je	short apatch_mod_wr20 */
    if (ZF) goto L8CAC;
L8CA9:
    /* 8CA9  or	dh,OPL_CHAR_KSR */
    DH = (uint8_t)(DH | 0x10);
L8CAC: /* apatch_mod_wr20 */
    /* 8CAC  push	ax */
    push16(AX);
L8CAD:
    /* 8CAD  mov	ah,dl */
    AH = DL;
L8CAF:
    /* 8CAF  mov	al,dh */
    AL = DH;
L8CB1:
    /* 8CB1  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8CB4)) != 0) return c;
L8CB4:
    /* 8CB4  pop	ax */
    AX = pop16();
L8CB5:
    /* 8CB5  mov	dl,al */
    DL = AL;
L8CB7:
    /* 8CB7  add	dl,OPL_REG_LEVEL_CAR */
    DL = (uint8_t)(DL + 0x43);
L8CBA:
    /* 8CBA  mov	dh,[bx+di+PATCH_CAR_LEVEL] */
    DH = rb(pDS, BX + DI + 0x17);
L8CBD:
    /* 8CBD  and	dh,OPL_LEVEL_MASK */
    DH = (uint8_t)(DH & 0x3F);
L8CC0:
    /* 8CC0  mov	ah,[bx+di+PATCH_CAR_KSL] */
    AH = rb(pDS, BX + DI + 0xF);
L8CC3:
    /* 8CC3  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8CC5:
    /* 8CC5  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8CC7:
    /* 8CC7  and	ah,OPL_KSL_MASK */
    AH = (uint8_t)(AH & 0xC0);
L8CCA:
    /* 8CCA  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8CCC:
    /* 8CCC  push	ax */
    push16(AX);
L8CCD:
    /* 8CCD  mov	ah,dl */
    AH = DL;
L8CCF:
    /* 8CCF  mov	al,dh */
    AL = DH;
L8CD1:
    /* 8CD1  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8CD4)) != 0) return c;
L8CD4:
    /* 8CD4  pop	ax */
    AX = pop16();
L8CD5:
    /* 8CD5  mov	dl,al */
    DL = AL;
L8CD7:
    /* 8CD7  add	dl,OPL_REG_ATK_DEC_CAR */
    DL = (uint8_t)(DL + 0x63);
L8CDA:
    /* 8CDA  mov	dh,[bx+di+PATCH_CAR_ATTACK] */
    DH = rb(pDS, BX + DI + 0x12);
L8CDD:
    /* 8CDD  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8CE0:
    /* 8CE0  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8CE2:
    /* 8CE2  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8CE4:
    /* 8CE4  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8CE6:
    /* 8CE6  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8CE8:
    /* 8CE8  mov	ah,[bx+di+PATCH_CAR_DECAY] */
    AH = rb(pDS, BX + DI + 0x15);
L8CEB:
    /* 8CEB  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8CEE:
    /* 8CEE  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8CF0:
    /* 8CF0  push	ax */
    push16(AX);
L8CF1:
    /* 8CF1  mov	ah,dl */
    AH = DL;
L8CF3:
    /* 8CF3  mov	al,dh */
    AL = DH;
L8CF5:
    /* 8CF5  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8CF8)) != 0) return c;
L8CF8:
    /* 8CF8  pop	ax */
    AX = pop16();
L8CF9:
    /* 8CF9  mov	dl,al */
    DL = AL;
L8CFB:
    /* 8CFB  add	dl,OPL_REG_SUS_REL_CAR */
    DL = (uint8_t)(DL + 0x83);
L8CFE:
    /* 8CFE  mov	dh,[bx+di+PATCH_CAR_SUSTAIN] */
    DH = rb(pDS, BX + DI + 0x13);
L8D01:
    /* 8D01  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8D04:
    /* 8D04  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8D06:
    /* 8D06  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8D08:
    /* 8D08  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8D0A:
    /* 8D0A  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8D0C:
    /* 8D0C  mov	ah,[bx+di+PATCH_CAR_RELEASE] */
    AH = rb(pDS, BX + DI + 0x16);
L8D0F:
    /* 8D0F  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8D12:
    /* 8D12  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8D14:
    /* 8D14  push	ax */
    push16(AX);
L8D15:
    /* 8D15  mov	ah,dl */
    AH = DL;
L8D17:
    /* 8D17  mov	al,dh */
    AL = DH;
L8D19:
    /* 8D19  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8D1C)) != 0) return c;
L8D1C:
    /* 8D1C  pop	ax */
    AX = pop16();
L8D1D:
    /* 8D1D  mov	dl,al */
    DL = AL;
L8D1F:
    /* 8D1F  add	dl,OPL_REG_CHAR_CAR */
    DL = (uint8_t)(DL + 0x23);
L8D22:
    /* 8D22  mov	dh,[bx+di+PATCH_CAR_MULT] */
    DH = rb(pDS, BX + DI + 0x10);
L8D25:
    /* 8D25  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8D28:
    /* 8D28  mov	ah,[bx+di+PATCH_CAR_TREMOLO] */
    AH = rb(pDS, BX + DI + 0x18);
L8D2B:
    /* 8D2B  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8D2D:
    /* 8D2D  je	short apatch_car_no_trem */
    if (ZF) goto L8D32;
L8D2F:
    /* 8D2F  or	dh,OPL_CHAR_TREMOLO */
    DH = (uint8_t)(DH | 0x80);
L8D32: /* apatch_car_no_trem */
    /* 8D32  mov	ah,[bx+di+PATCH_CAR_VIBRATO] */
    AH = rb(pDS, BX + DI + 0x19);
L8D35:
    /* 8D35  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8D37:
    /* 8D37  je	short apatch_car_no_vib */
    if (ZF) goto L8D3C;
L8D39:
    /* 8D39  or	dh,OPL_CHAR_VIBRATO */
    DH = (uint8_t)(DH | 0x40);
L8D3C: /* apatch_car_no_vib */
    /* 8D3C  mov	ah,[bx+di+PATCH_CAR_SUSTAINED] */
    AH = rb(pDS, BX + DI + 0x14);
L8D3F:
    /* 8D3F  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8D41:
    /* 8D41  je	short apatch_car_no_sus */
    if (ZF) goto L8D46;
L8D43:
    /* 8D43  or	dh,OPL_CHAR_SUSTAINED */
    DH = (uint8_t)(DH | 0x20);
L8D46: /* apatch_car_no_sus */
    /* 8D46  mov	ah,[bx+di+PATCH_CAR_KSR] */
    AH = rb(pDS, BX + DI + 0x1A);
L8D49:
    /* 8D49  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8D4B:
    /* 8D4B  je	short apatch_car_wr23 */
    if (ZF) goto L8D50;
L8D4D:
    /* 8D4D  or	dh,OPL_CHAR_KSR */
    DH = (uint8_t)(DH | 0x10);
L8D50: /* apatch_car_wr23 */
    /* 8D50  push	ax */
    push16(AX);
L8D51:
    /* 8D51  mov	ah,dl */
    AH = DL;
L8D53:
    /* 8D53  mov	al,dh */
    AL = DH;
L8D55:
    /* 8D55  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8D58)) != 0) return c;
L8D58:
    /* 8D58  pop	ax */
    AX = pop16();
L8D59:
    /* 8D59  mov	dl,al */
    DL = AL;
L8D5B:
    /* 8D5B  add	dl,OPL_REG_WAVEFORM */
    DL = (uint8_t)(DL + 0xE0);
L8D5E:
    /* 8D5E  mov	dh,[bx+di+PATCH_MOD_WAVE] */
    DH = rb(pDS, BX + DI + 0x1C);
L8D61:
    /* 8D61  and	dh,3 */
    DH = (uint8_t)(DH & 0x3);
L8D64:
    /* 8D64  push	ax */
    push16(AX);
L8D65:
    /* 8D65  mov	ah,dl */
    AH = DL;
L8D67:
    /* 8D67  mov	al,dh */
    AL = DH;
L8D69:
    /* 8D69  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8D6C)) != 0) return c;
L8D6C:
    /* 8D6C  pop	ax */
    AX = pop16();
L8D6D:
    /* 8D6D  mov	dl,al */
    DL = AL;
L8D6F:
    /* 8D6F  add	dl,OPL_REG_WAVEFORM_CAR */
    DL = (uint8_t)(DL + 0xE3);
L8D72:
    /* 8D72  mov	dh,[bx+di+PATCH_CAR_WAVE] */
    DH = rb(pDS, BX + DI + 0x1D);
L8D75:
    /* 8D75  and	dh,3 */
    DH = (uint8_t)(DH & 0x3);
L8D78:
    /* 8D78  push	ax */
    push16(AX);
L8D79:
    /* 8D79  mov	ah,dl */
    AH = DL;
L8D7B:
    /* 8D7B  mov	al,dh */
    AL = DH;
L8D7D:
    /* 8D7D  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8D80)) != 0) return c;
L8D80:
    /* 8D80  pop	ax */
    AX = pop16();
L8D81: /* apatch_exit */
    /* 8D81  pop	dx */
    DX = pop16();
L8D82:
    /* 8D82  pop	cx */
    CX = pop16();
L8D83:
    /* 8D83  pop	bx */
    BX = pop16();
L8D84:
    /* 8D84  pop	ax */
    AX = pop16();
L8D85:
    /* 8D85  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* percussion patch (patch[0] nonzero): only the modulator fields, to operator offset 1 (41h, 61h, 81h, 21h) */
L8D86: /* apatch_perc */
    /* 8D86  mov	al,1 */
    AL = 0x1;
L8D88:
    /* 8D88  mov	dl,al */
    DL = AL;
L8D8A:
    /* 8D8A  add	dl,OPL_REG_LEVEL */
    DL = (uint8_t)(DL + 0x40);
L8D8D:
    /* 8D8D  mov	dh,[bx+di+PATCH_MOD_LEVEL] */
    DH = rb(pDS, BX + DI + 0xA);
L8D90:
    /* 8D90  and	dh,OPL_LEVEL_MASK */
    DH = (uint8_t)(DH & 0x3F);
L8D93:
    /* 8D93  mov	ah,[bx+di+PATCH_MOD_KSL] */
    AH = rb(pDS, BX + DI + 0x2);
L8D96:
    /* 8D96  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8D98:
    /* 8D98  shr	ah,1 */
    AH = (uint8_t)(AH >> 1);
L8D9A:
    /* 8D9A  and	ah,OPL_KSL_MASK */
    AH = (uint8_t)(AH & 0xC0);
L8D9D:
    /* 8D9D  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8D9F:
    /* 8D9F  push	ax */
    push16(AX);
L8DA0:
    /* 8DA0  mov	ah,dl */
    AH = DL;
L8DA2:
    /* 8DA2  mov	al,dh */
    AL = DH;
L8DA4:
    /* 8DA4  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8DA7)) != 0) return c;
L8DA7:
    /* 8DA7  pop	ax */
    AX = pop16();
L8DA8:
    /* 8DA8  mov	dl,al */
    DL = AL;
L8DAA:
    /* 8DAA  add	dl,OPL_REG_ATTACK_DECAY */
    DL = (uint8_t)(DL + 0x60);
L8DAD:
    /* 8DAD  mov	dh,[bx+di+PATCH_MOD_ATTACK] */
    DH = rb(pDS, BX + DI + 0x5);
L8DB0:
    /* 8DB0  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8DB3:
    /* 8DB3  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DB5:
    /* 8DB5  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DB7:
    /* 8DB7  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DB9:
    /* 8DB9  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DBB:
    /* 8DBB  mov	ah,[bx+di+PATCH_MOD_DECAY] */
    AH = rb(pDS, BX + DI + 0x8);
L8DBE:
    /* 8DBE  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8DC1:
    /* 8DC1  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8DC3:
    /* 8DC3  push	ax */
    push16(AX);
L8DC4:
    /* 8DC4  mov	ah,dl */
    AH = DL;
L8DC6:
    /* 8DC6  mov	al,dh */
    AL = DH;
L8DC8:
    /* 8DC8  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8DCB)) != 0) return c;
L8DCB:
    /* 8DCB  pop	ax */
    AX = pop16();
L8DCC:
    /* 8DCC  mov	dl,al */
    DL = AL;
L8DCE:
    /* 8DCE  add	dl,OPL_REG_SUSTAIN_REL */
    DL = (uint8_t)(DL + 0x80);
L8DD1:
    /* 8DD1  mov	dh,[bx+di+PATCH_MOD_SUSTAIN] */
    DH = rb(pDS, BX + DI + 0x6);
L8DD4:
    /* 8DD4  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8DD7:
    /* 8DD7  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DD9:
    /* 8DD9  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DDB:
    /* 8DDB  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DDD:
    /* 8DDD  shl	dh,1 */
    DH = (uint8_t)(DH << 1);
L8DDF:
    /* 8DDF  mov	ah,[bx+di+PATCH_MOD_RELEASE] */
    AH = rb(pDS, BX + DI + 0x9);
L8DE2:
    /* 8DE2  and	ah,OPL_NIBBLE_MASK */
    AH = (uint8_t)(AH & 0xF);
L8DE5:
    /* 8DE5  or	dh,ah */
    DH = (uint8_t)(DH | AH);
L8DE7:
    /* 8DE7  push	ax */
    push16(AX);
L8DE8:
    /* 8DE8  mov	ah,dl */
    AH = DL;
L8DEA:
    /* 8DEA  mov	al,dh */
    AL = DH;
L8DEC:
    /* 8DEC  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8DEF)) != 0) return c;
L8DEF:
    /* 8DEF  pop	ax */
    AX = pop16();
L8DF0:
    /* 8DF0  mov	dl,al */
    DL = AL;
L8DF2:
    /* 8DF2  add	dl,OPL_REG_CHAR */
    DL = (uint8_t)(DL + 0x20);
L8DF5:
    /* 8DF5  mov	dh,[bx+di+PATCH_MOD_MULT] */
    DH = rb(pDS, BX + DI + 0x3);
L8DF8:
    /* 8DF8  and	dh,OPL_NIBBLE_MASK */
    DH = (uint8_t)(DH & 0xF);
L8DFB:
    /* 8DFB  mov	ah,[bx+di+PATCH_MOD_TREMOLO] */
    AH = rb(pDS, BX + DI + 0xB);
L8DFE:
    /* 8DFE  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8E00:
    /* 8E00  je	short apatch_prc_no_trem */
    if (ZF) goto L8E05;
L8E02:
    /* 8E02  or	dh,OPL_CHAR_TREMOLO */
    DH = (uint8_t)(DH | 0x80);
L8E05: /* apatch_prc_no_trem */
    /* 8E05  mov	ah,[bx+di+PATCH_MOD_VIBRATO] */
    AH = rb(pDS, BX + DI + 0xC);
L8E08:
    /* 8E08  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8E0A:
    /* 8E0A  je	short apatch_prc_no_vib */
    if (ZF) goto L8E0F;
L8E0C:
    /* 8E0C  or	dh,OPL_CHAR_VIBRATO */
    DH = (uint8_t)(DH | 0x40);
L8E0F: /* apatch_prc_no_vib */
    /* 8E0F  mov	ah,[bx+di+PATCH_MOD_SUSTAINED] */
    AH = rb(pDS, BX + DI + 0x7);
L8E12:
    /* 8E12  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8E14:
    /* 8E14  je	short apatch_prc_no_sus */
    if (ZF) goto L8E19;
L8E16:
    /* 8E16  or	dh,OPL_CHAR_SUSTAINED */
    DH = (uint8_t)(DH | 0x20);
L8E19: /* apatch_prc_no_sus */
    /* 8E19  mov	ah,[bx+di+PATCH_MOD_KSR] */
    AH = rb(pDS, BX + DI + 0xD);
L8E1C:
    /* 8E1C  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L8E1E:
    /* 8E1E  je	short apatch_prc_wr21 */
    if (ZF) goto L8E23;
L8E20:
    /* 8E20  or	dh,OPL_CHAR_KSR */
    DH = (uint8_t)(DH | 0x10);
L8E23: /* apatch_prc_wr21 */
    /* 8E23  push	ax */
    push16(AX);
L8E24:
    /* 8E24  mov	ah,dl */
    AH = DL;
L8E26:
    /* 8E26  mov	al,dh */
    AL = DH;
L8E28:
    /* 8E28  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8E2B)) != 0) return c;
L8E2B:
    /* 8E2B  pop	ax */
    AX = pop16();
L8E2C:
    /* 8E2C  jmp	apatch_exit */
    goto L8D81;
L8E2F: /* _adlib_notes_off */
    /* 8E2F  push	ax */
    push16(AX);
L8E30:
    /* 8E30  mov	bx,1 */
    BX = 0x1;
L8E33: /* aoff_voice_loop */
    /* 8E33  push	bx */
    push16(BX);
L8E34:
    /* 8E34  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L8E36:
    /* 8E36  push	ax */
    push16(AX);
L8E37:
    /* 8E37  push	ax */
    push16(AX);
L8E38:
    /* 8E38  push	ax */
    push16(AX);
L8E39:
    /* 8E39  call	_adlib_note */
    if ((c = asm_call(ASM_JMP(0x0000, 0x905D), 0x8E3C)) != 0) return c;
L8E3C:
    /* 8E3C  pop	ax */
    AX = pop16();
L8E3D:
    /* 8E3D  pop	ax */
    AX = pop16();
L8E3E:
    /* 8E3E  pop	ax */
    AX = pop16();
L8E3F:
    /* 8E3F  pop	bx */
    BX = pop16();
L8E40:
    /* 8E40  inc	bx */
    BX = (uint16_t)(BX + 1);
L8E41:
    /* 8E41  cmp	bx,9 */
    sub16(BX, 0x9, 0);
L8E44:
    /* 8E44  jle	aoff_voice_loop */
    if (ZF || SF != OF) goto L8E33;
L8E46:
    /* 8E46  pop	ax */
    AX = pop16();
L8E47:
    /* 8E47  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8E48: /* _adlib_ev_escape */
    /* 8E48  push	ax */
    push16(AX);
L8E49:
    /* 8E49  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8E4A:
    /* 8E4A  mov	ah,0 */
    AH = 0x0;
L8E4C:
    /* 8E4C  add	si,ax */
    SI = add16(SI, AX, 0);
L8E4E:
    /* 8E4E  pop	ax */
    AX = pop16();
L8E4F:
    /* 8E4F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8E50: /* _adlib_ev_sysex */
    /* 8E50  push	ax */
    push16(AX);
L8E51:
    /* 8E51  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8E52:
    /* 8E52  mov	ah,0 */
    AH = 0x0;
L8E54:
    /* 8E54  add	si,ax */
    SI = add16(SI, AX, 0);
L8E56:
    /* 8E56  pop	ax */
    AX = pop16();
L8E57:
    /* 8E57  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8E58: /* _adlib_ev_channel */
    /* 8E58  push	bx */
    push16(BX);
L8E59:
    /* 8E59  push	cx */
    push16(CX);
L8E5A:
    /* 8E5A  test	al,MIDI_CHAN_MASK */
    logic8((uint8_t)(AL & 0xF));
L8E5C:
    /* 8E5C  jne	short ach_have_chan */
    if (!ZF) goto L8E63;
L8E5E:
    /* 8E5E  or	al,cs:[bx+TRACK_PREFIX] */
    AL = (uint8_t)(AL | rb(CODE_TEXT, BX + 0x80));
L8E63: /* ach_have_chan */
    /* 8E63  mov	ah,al */
    AH = AL;
L8E65:
    /* 8E65  and	ah,MIDI_CHAN_MASK */
    AH = (uint8_t)(AH & 0xF);
L8E68:
    /* 8E68  cmp	ah,OPL_LAST_VOICE */
    sub8(AH, 0x8, 0);
L8E6B:
    /* 8E6B  jle	short ach_voice_ok */
    if (ZF || SF != OF) goto L8E6F;
L8E6D:
    /* 8E6D  jmp	short ach_skip_data */
    goto L8E83;
L8E6F: /* ach_voice_ok */
    /* 8E6F  mov	ah,al */
    AH = AL;
L8E71:
    /* 8E71  and	ah,MIDI_STATUS_MASK */
    AH = (uint8_t)(AH & 0xF0);
L8E74:
    /* 8E74  cmp	ah,MIDI_PROGRAM */
    sub8(AH, 0xC0, 0);
L8E77:
    /* 8E77  je	short ach_program */
    if (ZF) goto L8E8E;
L8E79:
    /* 8E79  cmp	ah,MIDI_NOTE_ON */
    sub8(AH, 0x90, 0);
L8E7C:
    /* 8E7C  je	short ach_note_on */
    if (ZF) goto L8E9E;
L8E7E:
    /* 8E7E  cmp	ah,MIDI_NOTE_OFF */
    sub8(AH, 0x80, 0);
L8E81:
    /* 8E81  je	short ach_note_off */
    if (ZF) goto L8EC7;

    /* skip the data bytes */
L8E83: /* ach_skip_data */
    /* 8E83  inc	si */
    SI = (uint16_t)(SI + 1);
L8E84:
    /* 8E84  and	al,MIDI_STATUS_MASK */
    AL = (uint8_t)(AL & 0xF0);
L8E86:
    /* 8E86  cmp	al,MIDI_PROGRAM */
    sub8(AL, 0xC0, 0);
L8E88:
    /* 8E88  je	short ach_exit */
    if (ZF) goto L8E8B;
L8E8A:
    /* 8E8A  inc	si */
    SI = inc16(SI);
L8E8B: /* ach_exit */
    /* 8E8B  pop	cx */
    CX = pop16();
L8E8C:
    /* 8E8C  pop	bx */
    BX = pop16();
L8E8D:
    /* 8E8D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8E8E: /* ach_program */
    /* 8E8E  call	_adlib_ev_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8E93), 0x8E91)) != 0) return c;
L8E91:
    /* 8E91  jmp	ach_exit */
    goto L8E8B;
L8E93: /* _adlib_ev_program */
    /* 8E93  and	al,MIDI_CHAN_MASK */
    AL = (uint8_t)(AL & 0xF);
L8E95:
    /* 8E95  mov	ah,al */
    AH = AL;
L8E97:
    /* 8E97  mov	al,[si] */
    AL = rb(pDS, SI);
L8E99:
    /* 8E99  call	_adlib_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B6B), 0x8E9C)) != 0) return c;
L8E9C:
    /* 8E9C  inc	si */
    SI = inc16(SI);
L8E9D:
    /* 8E9D  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* (the 9x branch of adlib_ev_channel) */
L8E9E: /* ach_note_on */
    /* 8E9E  call	_adlib_ev_note_on */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8EA3), 0x8EA1)) != 0) return c;
L8EA1:
    /* 8EA1  jmp	ach_exit */
    goto L8E8B;
L8EA3: /* _adlib_ev_note_on */
    /* 8EA3  push	ax */
    push16(AX);
L8EA4:
    /* 8EA4  push	bx */
    push16(BX);
L8EA5:
    /* 8EA5  push	cx */
    push16(CX);
L8EA6:
    /* 8EA6  push	dx */
    push16(DX);
L8EA7:
    /* 8EA7  push	di */
    push16(DI);
L8EA8:
    /* 8EA8  push	es */
    push16(asm_es);
L8EA9:
    /* 8EA9  and	al,MIDI_CHAN_MASK */
    AL = (uint8_t)(AL & 0xF);
L8EAB:
    /* 8EAB  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L8EAD:
    /* 8EAD  push	ax */
    push16(AX);
L8EAE:
    /* 8EAE  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8EAF:
    /* 8EAF  push	ax */
    push16(AX);
L8EB0:
    /* 8EB0  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8EB1:
    /* 8EB1  push	ax */
    push16(AX);
L8EB2:
    /* 8EB2  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L8EB4:
    /* 8EB4  je	short anon_push_keyon */
    if (ZF) goto L8EB9;
L8EB6:
    /* 8EB6  mov	ax,OPL_KEY_ON */
    AX = 0x20;
L8EB9: /* anon_push_keyon */
    /* 8EB9  push	ax */
    push16(AX);
L8EBA:
    /* 8EBA  call	_adlib_note */
    if ((c = asm_call(ASM_JMP(0x0000, 0x905D), 0x8EBD)) != 0) return c;
L8EBD:
    /* 8EBD  add	sp,8 */
    SP = add16(SP, 0x8, 0);
L8EC0:
    /* 8EC0  pop	es */
    SET_ES(pop16());
L8EC1:
    /* 8EC1  pop	di */
    DI = pop16();
L8EC2:
    /* 8EC2  pop	dx */
    DX = pop16();
L8EC3:
    /* 8EC3  pop	cx */
    CX = pop16();
L8EC4:
    /* 8EC4  pop	bx */
    BX = pop16();
L8EC5:
    /* 8EC5  pop	ax */
    AX = pop16();
L8EC6:
    /* 8EC6  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* the 8x branch of adlib_ev_channel: clears the key-on bit (20h) of B0+channel from its shadow value
        and skips the two data bytes */
L8EC7: /* ach_note_off */
    /* 8EC7  push	ax */
    push16(AX);
L8EC8:
    /* 8EC8  and	al,MIDI_CHAN_MASK */
    AL = (uint8_t)(AL & 0xF);
L8ECA:
    /* 8ECA  add	al,OPL_REG_KEY_BLOCK */
    AL = (uint8_t)(AL + 0xB0);
L8ECC:
    /* 8ECC  mov	ah,al */
    AH = AL;
L8ECE:
    /* 8ECE  push	ds */
    push16(asm_ds);
L8ECF:
    /* 8ECF  push	bx */
    push16(BX);
L8ED0:
    /* 8ED0  mov	bx,@code */
    BX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L8ED3:
    /* 8ED3  mov	ds,bx */
    SET_DS(BX);
L8ED5:
    /* 8ED5  mov	bx,offset adlib_reg_shadow */
    BX = 0x80CC;
L8ED8:
    /* 8ED8  add	bl,ah */
    BL = add8(BL, AH, 0);
L8EDA:
    /* 8EDA  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L8EDD:
    /* 8EDD  mov	al,[bx] */
    AL = rb(pDS, BX);
L8EDF:
    /* 8EDF  pop	bx */
    BX = pop16();
L8EE0:
    /* 8EE0  pop	ds */
    SET_DS(pop16());
L8EE1:
    /* 8EE1  and	al,0FFh-OPL_KEY_ON */
    AL = (uint8_t)(AL & 0xDF);
L8EE3:
    /* 8EE3  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8EE6)) != 0) return c;
L8EE6:
    /* 8EE6  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8EE7:
    /* 8EE7  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L8EE8:
    /* 8EE8  pop	ax */
    AX = pop16();
L8EE9:
    /* 8EE9  jmp	ach_exit */
    goto L8E8B;
L8EEB: /* _adlib_reset */
    /* 8EEB  push	ax */
    push16(AX);
L8EEC:
    /* 8EEC  push	ax */
    push16(AX);
L8EED:
    /* 8EED  mov	ah,OPL_REG_LEVEL */
    AH = 0x40;
L8EEF:
    /* 8EEF  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8EF1:
    /* 8EF1  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8EF4)) != 0) return c;
L8EF4:
    /* 8EF4  pop	ax */
    AX = pop16();
L8EF5:
    /* 8EF5  push	ax */
    push16(AX);
L8EF6:
    /* 8EF6  mov	ah,OPL_REG_LEVEL+1 */
    AH = 0x41;
L8EF8:
    /* 8EF8  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8EFA:
    /* 8EFA  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8EFD)) != 0) return c;
L8EFD:
    /* 8EFD  pop	ax */
    AX = pop16();
L8EFE:
    /* 8EFE  push	ax */
    push16(AX);
L8EFF:
    /* 8EFF  mov	ah,OPL_REG_LEVEL+2 */
    AH = 0x42;
L8F01:
    /* 8F01  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F03:
    /* 8F03  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F06)) != 0) return c;
L8F06:
    /* 8F06  pop	ax */
    AX = pop16();
L8F07:
    /* 8F07  push	ax */
    push16(AX);
L8F08:
    /* 8F08  mov	ah,OPL_REG_LEVEL+8 */
    AH = 0x48;
L8F0A:
    /* 8F0A  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F0C:
    /* 8F0C  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F0F)) != 0) return c;
L8F0F:
    /* 8F0F  pop	ax */
    AX = pop16();
L8F10:
    /* 8F10  push	ax */
    push16(AX);
L8F11:
    /* 8F11  mov	ah,OPL_REG_LEVEL+9 */
    AH = 0x49;
L8F13:
    /* 8F13  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F15:
    /* 8F15  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F18)) != 0) return c;
L8F18:
    /* 8F18  pop	ax */
    AX = pop16();
L8F19:
    /* 8F19  push	ax */
    push16(AX);
L8F1A:
    /* 8F1A  mov	ah,OPL_REG_LEVEL+0Ah */
    AH = 0x4A;
L8F1C:
    /* 8F1C  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F1E:
    /* 8F1E  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F21)) != 0) return c;
L8F21:
    /* 8F21  pop	ax */
    AX = pop16();
L8F22:
    /* 8F22  push	ax */
    push16(AX);
L8F23:
    /* 8F23  mov	ah,OPL_REG_LEVEL+10h */
    AH = 0x50;
L8F25:
    /* 8F25  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F27:
    /* 8F27  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F2A)) != 0) return c;
L8F2A:
    /* 8F2A  pop	ax */
    AX = pop16();
L8F2B:
    /* 8F2B  push	ax */
    push16(AX);
L8F2C:
    /* 8F2C  mov	ah,OPL_REG_LEVEL+11h */
    AH = 0x51;
L8F2E:
    /* 8F2E  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F30:
    /* 8F30  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F33)) != 0) return c;
L8F33:
    /* 8F33  pop	ax */
    AX = pop16();
L8F34:
    /* 8F34  push	ax */
    push16(AX);
L8F35:
    /* 8F35  mov	ah,OPL_REG_LEVEL+12h */
    AH = 0x52;
L8F37:
    /* 8F37  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F39:
    /* 8F39  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F3C)) != 0) return c;
L8F3C:
    /* 8F3C  pop	ax */
    AX = pop16();
L8F3D:
    /* 8F3D  push	ax */
    push16(AX);
L8F3E:
    /* 8F3E  mov	ah,OPL_REG_LEVEL+3 */
    AH = 0x43;
L8F40:
    /* 8F40  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F42:
    /* 8F42  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F45)) != 0) return c;
L8F45:
    /* 8F45  pop	ax */
    AX = pop16();
L8F46:
    /* 8F46  push	ax */
    push16(AX);
L8F47:
    /* 8F47  mov	ah,OPL_REG_LEVEL+4 */
    AH = 0x44;
L8F49:
    /* 8F49  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F4B:
    /* 8F4B  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F4E)) != 0) return c;
L8F4E:
    /* 8F4E  pop	ax */
    AX = pop16();
L8F4F:
    /* 8F4F  push	ax */
    push16(AX);
L8F50:
    /* 8F50  mov	ah,OPL_REG_LEVEL+5 */
    AH = 0x45;
L8F52:
    /* 8F52  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F54:
    /* 8F54  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F57)) != 0) return c;
L8F57:
    /* 8F57  pop	ax */
    AX = pop16();
L8F58:
    /* 8F58  push	ax */
    push16(AX);
L8F59:
    /* 8F59  mov	ah,OPL_REG_LEVEL+0Bh */
    AH = 0x4B;
L8F5B:
    /* 8F5B  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F5D:
    /* 8F5D  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F60)) != 0) return c;
L8F60:
    /* 8F60  pop	ax */
    AX = pop16();
L8F61:
    /* 8F61  push	ax */
    push16(AX);
L8F62:
    /* 8F62  mov	ah,OPL_REG_LEVEL+0Ch */
    AH = 0x4C;
L8F64:
    /* 8F64  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F66:
    /* 8F66  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F69)) != 0) return c;
L8F69:
    /* 8F69  pop	ax */
    AX = pop16();
L8F6A:
    /* 8F6A  push	ax */
    push16(AX);
L8F6B:
    /* 8F6B  mov	ah,OPL_REG_LEVEL+0Dh */
    AH = 0x4D;
L8F6D:
    /* 8F6D  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F6F:
    /* 8F6F  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F72)) != 0) return c;
L8F72:
    /* 8F72  pop	ax */
    AX = pop16();
L8F73:
    /* 8F73  push	ax */
    push16(AX);
L8F74:
    /* 8F74  mov	ah,OPL_REG_LEVEL+13h */
    AH = 0x53;
L8F76:
    /* 8F76  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F78:
    /* 8F78  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F7B)) != 0) return c;
L8F7B:
    /* 8F7B  pop	ax */
    AX = pop16();
L8F7C:
    /* 8F7C  push	ax */
    push16(AX);
L8F7D:
    /* 8F7D  mov	ah,OPL_REG_LEVEL+14h */
    AH = 0x54;
L8F7F:
    /* 8F7F  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F81:
    /* 8F81  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F84)) != 0) return c;
L8F84:
    /* 8F84  pop	ax */
    AX = pop16();
L8F85:
    /* 8F85  push	ax */
    push16(AX);
L8F86:
    /* 8F86  mov	ah,OPL_REG_LEVEL+15h */
    AH = 0x55;
L8F88:
    /* 8F88  mov	al,OPL_LEVEL_SILENT */
    AL = 0xFF;
L8F8A:
    /* 8F8A  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F8D)) != 0) return c;
L8F8D:
    /* 8F8D  pop	ax */
    AX = pop16();
L8F8E:
    /* 8F8E  mov	ax,100h */
    AX = 0x100;
L8F91: /* areset_zero_lo */
    /* 8F91  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8F94)) != 0) return c;
L8F94:
    /* 8F94  inc	ah */
    AH = (uint8_t)(AH + 1);
L8F96:
    /* 8F96  cmp	ah,40h */
    sub8(AH, 0x40, 0);
L8F99:
    /* 8F99  jne	areset_zero_lo */
    if (!ZF) goto L8F91;
L8F9B:
    /* 8F9B  mov	ax,6000h */
    AX = 0x6000;
L8F9E: /* areset_zero_hi */
    /* 8F9E  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FA1)) != 0) return c;
L8FA1:
    /* 8FA1  inc	ah */
    AH = (uint8_t)(AH + 1);
L8FA3:
    /* 8FA3  cmp	ah,0F6h */
    sub8(AH, 0xF6, 0);
L8FA6:
    /* 8FA6  jne	areset_zero_hi */
    if (!ZF) goto L8F9E;
L8FA8:
    /* 8FA8  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or 06h */
    AX = 0x406;
L8FAB:
    /* 8FAB  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FAE)) != 0) return c;
L8FAE:
    /* 8FAE  mov	ax,OPL_REG_RHYTHM shl 8 */
    AX = 0xBD00;
L8FB1:
    /* 8FB1  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FB4)) != 0) return c;
L8FB4:
    /* 8FB4  pop	ax */
    AX = pop16();
L8FB5:
    /* 8FB5  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8FB6: /* _adlib_probe */
    /* 8FB6  push	ax */
    push16(AX);
L8FB7:
    /* 8FB7  push	cx */
    push16(CX);
L8FB8:
    /* 8FB8  push	dx */
    push16(DX);
L8FB9:
    /* 8FB9  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_MASK_BOTH */
    AX = 0x460;
L8FBC:
    /* 8FBC  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FBF)) != 0) return c;
L8FBF:
    /* 8FBF  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_RESET_FLAGS */
    AX = 0x480;
L8FC2:
    /* 8FC2  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FC5)) != 0) return c;
L8FC5:
    /* 8FC5  call	_adlib_status */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9056), 0x8FC8)) != 0) return c;
L8FC8:
    /* 8FC8  push	ax */
    push16(AX);
L8FC9:
    /* 8FC9  mov	ax,(OPL_REG_TIMER1 shl 8) or 0FFh */
    AX = 0x2FF;
L8FCC:
    /* 8FCC  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FCF)) != 0) return c;
L8FCF:
    /* 8FCF  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_START_T1 */
    AX = 0x421;
L8FD2:
    /* 8FD2  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FD5)) != 0) return c;
L8FD5:
    /* 8FD5  mov	cx,0C7h */
    CX = 0xC7;
L8FD8: /* aprobe_delay */
    /* 8FD8  call	_adlib_status */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9056), 0x8FDB)) != 0) return c;
L8FDB:
    /* 8FDB  loop	aprobe_delay */
    if (--CX) goto L8FD8;
L8FDD:
    /* 8FDD  call	_adlib_status */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9056), 0x8FE0)) != 0) return c;
L8FE0:
    /* 8FE0  push	ax */
    push16(AX);
L8FE1:
    /* 8FE1  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_MASK_BOTH */
    AX = 0x460;
L8FE4:
    /* 8FE4  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FE7)) != 0) return c;
L8FE7:
    /* 8FE7  mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_RESET_FLAGS */
    AX = 0x480;
L8FEA:
    /* 8FEA  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x8FED)) != 0) return c;
L8FED:
    /* 8FED  pop	ax */
    AX = pop16();
L8FEE:
    /* 8FEE  pop	dx */
    DX = pop16();
L8FEF:
    /* 8FEF  mov	ah,0 */
    AH = 0x0;
L8FF1:
    /* 8FF1  and	al,OPL_STAT_TIMER_MASK */
    AL = (uint8_t)(AL & 0xE0);
L8FF3:
    /* 8FF3  and	dl,OPL_STAT_TIMER_MASK */
    DL = (uint8_t)(DL & 0xE0);
L8FF6:
    /* 8FF6  cmp	al,OPL_STAT_T1_EXPIRED */
    sub8(AL, 0xC0, 0);
L8FF8:
    /* 8FF8  jne	short aprobe_set_zf */
    if (!ZF) goto L9001;
L8FFA:
    /* 8FFA  cmp	dl,0 */
    sub8(DL, 0x0, 0);
L8FFD:
    /* 8FFD  jne	short aprobe_set_zf */
    if (!ZF) goto L9001;
L8FFF:
    /* 8FFF  mov	ah,1 */
    AH = 0x1;
L9001: /* aprobe_set_zf */
    /* 9001  and	ah,ah */
    AH = logic8((uint8_t)(AH & AH));
L9003:
    /* 9003  pop	dx */
    DX = pop16();
L9004:
    /* 9004  pop	cx */
    CX = pop16();
L9005:
    /* 9005  pop	ax */
    AX = pop16();
L9006:
    /* 9006  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9007: /* _adlib_write */
    /* 9007  pushf */
    push16(asm_flags());
L9008:
    /* 9008  cli */
    ;
L9009:
    /* 9009  push	ax */
    push16(AX);
L900A:
    /* 900A  push	dx */
    push16(DX);
L900B:
    /* 900B  push	ds */
    push16(asm_ds);
L900C:
    /* 900C  push	bx */
    push16(BX);
L900D:
    /* 900D  mov	bx,@code */
    BX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L9010:
    /* 9010  mov	ds,bx */
    SET_DS(BX);
L9012:
    /* 9012  mov	bx,offset adlib_reg_shadow */
    BX = 0x80CC;
L9015:
    /* 9015  add	bl,ah */
    BL = add8(BL, AH, 0);
L9017:
    /* 9017  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L901A:
    /* 901A  mov	[bx],al */
    wb(pDS, BX, AL);
L901C:
    /* 901C  pop	bx */
    BX = pop16();
L901D:
    /* 901D  pop	ds */
    SET_DS(pop16());
L901E:
    /* 901E  mov	dx,PORT_ADLIB_ADDR */
    DX = 0x388;
L9021:
    /* 9021  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L9023:
    /* 9023  out	dx,al */
    asm_out8(DX, AL);
L9024:
    /* 9024  in	al,dx */
    AL = asm_in8(DX);
L9025:
    /* 9025  in	al,dx */
    AL = asm_in8(DX);
L9026:
    /* 9026  in	al,dx */
    AL = asm_in8(DX);
L9027:
    /* 9027  in	al,dx */
    AL = asm_in8(DX);
L9028:
    /* 9028  in	al,dx */
    AL = asm_in8(DX);
L9029:
    /* 9029  in	al,dx */
    AL = asm_in8(DX);
L902A:
    /* 902A  inc	dx */
    DX = (uint16_t)(DX + 1);
L902B:
    /* 902B  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L902D:
    /* 902D  out	dx,al */
    asm_out8(DX, AL);
L902E:
    /* 902E  dec	dx */
    DX = (uint16_t)(DX - 1);
L902F:
    /* 902F  in	al,dx */
    AL = asm_in8(DX);
L9030:
    /* 9030  in	al,dx */
    AL = asm_in8(DX);
L9031:
    /* 9031  in	al,dx */
    AL = asm_in8(DX);
L9032:
    /* 9032  in	al,dx */
    AL = asm_in8(DX);
L9033:
    /* 9033  in	al,dx */
    AL = asm_in8(DX);
L9034:
    /* 9034  in	al,dx */
    AL = asm_in8(DX);
L9035:
    /* 9035  in	al,dx */
    AL = asm_in8(DX);
L9036:
    /* 9036  in	al,dx */
    AL = asm_in8(DX);
L9037:
    /* 9037  in	al,dx */
    AL = asm_in8(DX);
L9038:
    /* 9038  in	al,dx */
    AL = asm_in8(DX);
L9039:
    /* 9039  in	al,dx */
    AL = asm_in8(DX);
L903A:
    /* 903A  in	al,dx */
    AL = asm_in8(DX);
L903B:
    /* 903B  in	al,dx */
    AL = asm_in8(DX);
L903C:
    /* 903C  in	al,dx */
    AL = asm_in8(DX);
L903D:
    /* 903D  in	al,dx */
    AL = asm_in8(DX);
L903E:
    /* 903E  in	al,dx */
    AL = asm_in8(DX);
L903F:
    /* 903F  in	al,dx */
    AL = asm_in8(DX);
L9040:
    /* 9040  in	al,dx */
    AL = asm_in8(DX);
L9041:
    /* 9041  in	al,dx */
    AL = asm_in8(DX);
L9042:
    /* 9042  in	al,dx */
    AL = asm_in8(DX);
L9043:
    /* 9043  in	al,dx */
    AL = asm_in8(DX);
L9044:
    /* 9044  in	al,dx */
    AL = asm_in8(DX);
L9045:
    /* 9045  in	al,dx */
    AL = asm_in8(DX);
L9046:
    /* 9046  in	al,dx */
    AL = asm_in8(DX);
L9047:
    /* 9047  in	al,dx */
    AL = asm_in8(DX);
L9048:
    /* 9048  in	al,dx */
    AL = asm_in8(DX);
L9049:
    /* 9049  in	al,dx */
    AL = asm_in8(DX);
L904A:
    /* 904A  in	al,dx */
    AL = asm_in8(DX);
L904B:
    /* 904B  in	al,dx */
    AL = asm_in8(DX);
L904C:
    /* 904C  in	al,dx */
    AL = asm_in8(DX);
L904D:
    /* 904D  in	al,dx */
    AL = asm_in8(DX);
L904E:
    /* 904E  in	al,dx */
    AL = asm_in8(DX);
L904F:
    /* 904F  in	al,dx */
    AL = asm_in8(DX);
L9050:
    /* 9050  in	al,dx */
    AL = asm_in8(DX);
L9051:
    /* 9051  in	al,dx */
    AL = asm_in8(DX);
L9052:
    /* 9052  pop	dx */
    DX = pop16();
L9053:
    /* 9053  pop	ax */
    AX = pop16();
L9054:
    /* 9054  popf */
    asm_set_flags(pop16());
L9055:
    /* 9055  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9056: /* _adlib_status */
    /* 9056  push	dx */
    push16(DX);
L9057:
    /* 9057  mov	dx,PORT_ADLIB_ADDR */
    DX = 0x388;
L905A:
    /* 905A  in	al,dx */
    AL = asm_in8(DX);
L905B:
    /* 905B  pop	dx */
    DX = pop16();
L905C:
    /* 905C  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _adlib_note */
L905D: /* _adlib_note */
    /* 905D  push	bp */
    push16(BP);
L905E:
    /* 905E  mov	bp,sp */
    BP = SP;
L9060:
    /* 9060  push	bx */
    push16(BX);
L9061:
    /* 9061  push	cx */
    push16(CX);
L9062:
    /* 9062  push	dx */
    push16(DX);
L9063:
    /* 9063  push	ds */
    push16(asm_ds);
L9064:
    /* 9064  push	ax */
    push16(AX);
L9065:
    /* 9065  mov	ah,OPL_REG_KBD_SPLIT */
    AH = 0x8;
L9067:
    /* 9067  mov	al,0 */
    AL = 0x0;
L9069:
    /* 9069  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x906C)) != 0) return c;
L906C:
    /* 906C  pop	ax */
    AX = pop16();
L906D:
    /* 906D  push	bx */
    push16(BX);
L906E:
    /* 906E  push	ds */
    push16(asm_ds);
L906F:
    /* 906F  push	ax */
    push16(AX);
L9070:
    /* 9070  mov	bx,DGROUP */
    BX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L9073:
    /* 9073  mov	ds,bx */
    SET_DS(BX);
L9075:
    /* 9075  mov	bx,[bp+a_voice] */
    BX = rw(pSS, BP + 0xA);
L9078:
    /* 9078  xor	bh,bh */
    BH = (uint8_t)(BH ^ BH);
L907A:
    /* 907A  mov	dl,[bx+_adlib_op_ofs] */
    DL = rb(pDS, BX + 0x5593);
L907E:
    /* 907E  add	dl,OPL_REG_LEVEL_CAR */
    DL = (uint8_t)(DL + 0x43);
L9081:
    /* 9081  mov	ah,dl */
    AH = DL;
L9083:
    /* 9083  push	ds */
    push16(asm_ds);
L9084:
    /* 9084  push	bx */
    push16(BX);
L9085:
    /* 9085  mov	bx,@code */
    BX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L9088:
    /* 9088  mov	ds,bx */
    SET_DS(BX);
L908A:
    /* 908A  mov	bx,offset adlib_reg_shadow */
    BX = 0x80CC;
L908D:
    /* 908D  add	bl,ah */
    BL = add8(BL, AH, 0);
L908F:
    /* 908F  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L9092:
    /* 9092  mov	al,[bx] */
    AL = rb(pDS, BX);
L9094:
    /* 9094  pop	bx */
    BX = pop16();
L9095:
    /* 9095  pop	ds */
    SET_DS(pop16());
L9096:
    /* 9096  mov	ah,20h */
    AH = 0x20;
L9098:
    /* 9098  sub	dh,[bp+a_velocity] */
    DH = (uint8_t)(DH - rb(pSS, BP + 0x6));
L909B:
    /* 909B  shr	dh,1 */
    DH = (uint8_t)(DH >> 1);
L909D:
    /* 909D  shr	dh,1 */
    DH = (uint8_t)(DH >> 1);
L909F:
    /* 909F  shr	dh,1 */
    DH = (uint8_t)(DH >> 1);
L90A1:
    /* 90A1  shr	dh,1 */
    DH = (uint8_t)(DH >> 1);
L90A3:
    /* 90A3  and	dh,OPL_LEVEL_MASK */
    DH = (uint8_t)(DH & 0x3F);
L90A6:
    /* 90A6  sub	ah,dh */
    AH = (uint8_t)(AH - DH);
L90A8:
    /* 90A8  mov	dh,ah */
    DH = AH;
L90AA:
    /* 90AA  and	dh,OPL_LEVEL_MASK */
    DH = (uint8_t)(DH & 0x3F);
L90AD:
    /* 90AD  and	al,OPL_KSL_MASK */
    AL = (uint8_t)(AL & 0xC0);
L90AF:
    /* 90AF  or	dh,al */
    DH = (uint8_t)(DH | AL);
L90B1:
    /* 90B1  push	dx */
    push16(DX);
L90B2:
    /* 90B2  push	ax */
    push16(AX);
L90B3:
    /* 90B3  mov	ah,dl */
    AH = DL;
L90B5:
    /* 90B5  mov	al,dh */
    AL = DH;
L90B7:
    /* 90B7  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x90BA)) != 0) return c;
L90BA:
    /* 90BA  pop	ax */
    AX = pop16();
L90BB:
    /* 90BB  pop	dx */
    DX = pop16();
L90BC:
    /* 90BC  pop	ax */
    AX = pop16();
L90BD:
    /* 90BD  pop	ds */
    SET_DS(pop16());
L90BE:
    /* 90BE  pop	bx */
    BX = pop16();
L90BF:
    /* 90BF  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L90C2:
    /* 90C2  mov	ds,ax */
    SET_DS(AX);
L90C4:
    /* 90C4  mov	bx,[bp+a_note] */
    BX = rw(pSS, BP + 0x8);
L90C7:
    /* 90C7  mov	di,offset DGROUP:octavetab */
    DI = 0x55B4;
L90CA:
    /* 90CA  mov	cl,[bx+di] */
    CL = rb(pDS, BX + DI);
L90CC:
    /* 90CC  dec	cl */
    CL = (uint8_t)(CL - 1);
L90CE:
    /* 90CE  mov	di,offset DGROUP:semitonetab */
    DI = 0x5614;
L90D1:
    /* 90D1  mov	al,[bx+di] */
    AL = rb(pDS, BX + DI);
L90D3:
    /* 90D3  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L90D5:
    /* 90D5  mov	bx,ax */
    BX = AX;
L90D7:
    /* 90D7  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L90D9:
    /* 90D9  mov	di,offset DGROUP:fnumtab */
    DI = 0x559C;
L90DC:
    /* 90DC  mov	ax,[bx+di] */
    AX = rw(pDS, BX + DI);
L90DE:
    /* 90DE  and	ax,OPL_FNUM_MASK */
    AX = (uint16_t)(AX & 0x3FF);
L90E1:
    /* 90E1  push	ax */
    push16(AX);
L90E2:
    /* 90E2  mov	ah,al */
    AH = AL;
L90E4:
    /* 90E4  mov	al,OPL_REG_FNUM_LO */
    AL = 0xA0;
L90E6:
    /* 90E6  add	al,[bp+a_voice] */
    AL = (uint8_t)(AL + rb(pSS, BP + 0xA));
L90E9:
    /* 90E9  xchg	ah,al */
    { uint8_t t_ = AL;
    AL = AH;
    AH = t_; }
L90EB:
    /* 90EB  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x90EE)) != 0) return c;
L90EE:
    /* 90EE  pop	ax */
    AX = pop16();
L90EF:
    /* 90EF  pop	ds */
    SET_DS(pop16());
L90F0:
    /* 90F0  mov	al,ah */
    AL = AH;
L90F2:
    /* 90F2  and	al,3 */
    AL = (uint8_t)(AL & 0x3);
L90F4:
    /* 90F4  and	cl,OPL_BLOCK_MASK */
    CL = (uint8_t)(CL & 0x7);
L90F7:
    /* 90F7  shl	cl,1 */
    CL = (uint8_t)(CL << 1);
L90F9:
    /* 90F9  shl	cl,1 */
    CL = (uint8_t)(CL << 1);
L90FB:
    /* 90FB  add	al,cl */
    AL = (uint8_t)(AL + CL);
L90FD:
    /* 90FD  add	al,[bp+a_keyon] */
    AL = (uint8_t)(AL + rb(pSS, BP + 0x4));
L9100:
    /* 9100  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L9102:
    /* 9102  push	ax */
    push16(AX);
L9103:
    /* 9103  mov	ah,al */
    AH = AL;
L9105:
    /* 9105  mov	al,OPL_REG_KEY_BLOCK */
    AL = 0xB0;
L9107:
    /* 9107  add	al,[bp+a_voice] */
    AL = (uint8_t)(AL + rb(pSS, BP + 0xA));
L910A:
    /* 910A  xchg	al,ah */
    { uint8_t t_ = AH;
    AH = AL;
    AL = t_; }
L910C:
    /* 910C  call	_adlib_write */
    if ((c = asm_call(ASM_JMP(0x0000, 0x9007), 0x910F)) != 0) return c;
L910F:
    /* 910F  pop	ax */
    AX = pop16();
L9110:
    /* 9110  pop	dx */
    DX = pop16();
L9111:
    /* 9111  pop	cx */
    CX = pop16();
L9112:
    /* 9112  pop	bx */
    BX = pop16();
L9113:
    /* 9113  pop	bp */
    BP = pop16();
L9114:
    /* 9114  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9115: /* _spk_notes_off */
    /* 9115  push	ax */
    push16(AX);
L9116:
    /* 9116  push	bx */
    push16(BX);
L9117:
    /* 9117  push	cx */
    push16(CX);
L9118:
    /* 9118  mov	bx,offset spk_chan_note */
    BX = 0x83CC;
L911B:
    /* 911B  mov	cx,0Fh */
    CX = 0xF;
L911E:
    /* 911E  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L9120: /* spkoff_clear_loop */
    /* 9120  mov	cs:[bx],al */
    wb(CODE_TEXT, BX, AL);
L9123:
    /* 9123  inc	bx */
    BX = (uint16_t)(BX + 1);
L9124:
    /* 9124  loop	spkoff_clear_loop */
    if (--CX) goto L9120;
L9126:
    /* 9126  pop	cx */
    CX = pop16();
L9127:
    /* 9127  pop	bx */
    BX = pop16();
L9128:
    /* 9128  pop	ax */
    AX = pop16();
L9129:
    /* 9129  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L912B:
    /* 912B  mov	byte ptr cs:spk_gate_on,al */
    wb(CODE_TEXT, 0x83EE, AL);
L912F:
    /* 912F  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L9131:
    /* 9131  and	al,SPK_GATE_OFF_MASK */
    AL = logic8((uint8_t)(AL & 0xFC));
L9133:
    /* 9133  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L9135:
    /* 9135  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L9136: /* _spk_tick */
    /* 9136  xor	cx,cx */
    CX = (uint16_t)(CX ^ CX);
L9138:
    /* 9138  mov	bx,offset spk_chan_note */
    BX = 0x83CC;
L913B:
    /* 913B  mov	ax,word ptr cs:spk_turn */
    AX = rw(CODE_TEXT, 0x83EC);
L913F:
    /* 913F  inc	ax */
    AX = (uint16_t)(AX + 1);
L9140:
    /* 9140  cmp	ax,2 */
    sub16(AX, 0x2, 0);
L9143:
    /* 9143  jb	short spkt_turn_store */
    if (CF) goto L9147;
L9145:
    /* 9145  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L9147: /* spkt_turn_store */
    /* 9147  mov	word ptr cs:spk_turn,ax */
    ww(CODE_TEXT, 0x83EC, AX);
L914B:
    /* 914B  inc	ax */
    AX = (uint16_t)(AX + 1);
L914C:
    /* 914C  mov	bx,offset spk_chan_prog */
    BX = 0x8473;
L914F:
    /* 914F  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L9151:
    /* 9151  mov	cl,cs:[bx] */
    CL = rb(CODE_TEXT, BX);
L9154:
    /* 9154  mov	bx,offset spk_prog_transp */
    BX = 0x83F1;
L9157:
    /* 9157  add	bl,cl */
    BL = add8(BL, CL, 0);
L9159:
    /* 9159  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L915C:
    /* 915C  mov	cl,cs:[bx] */
    CL = rb(CODE_TEXT, BX);
L915F:
    /* 915F  xor	ch,ch */
    CH = (uint8_t)(CH ^ CH);
L9161:
    /* 9161  mov	bx,offset spk_chan_note */
    BX = 0x83CC;
L9164:
    /* 9164  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L9166:
    /* 9166  mov	al,cs:[bx] */
    AL = rb(CODE_TEXT, BX);
L9169:
    /* 9169  cmp	al,0Ah */
    sub8(AL, 0xA, 0);
L916B:
    /* 916B  jae	short spkt_note_ok */
    if (!CF) goto L916F;
L916D:
    /* 916D  xor	al,al */
    AL = (uint8_t)(AL ^ AL);
L916F: /* spkt_note_ok */
    /* 916F  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L9171:
    /* 9171  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L9173:
    /* 9173  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L9175:
    /* 9175  je	short spkt_silence */
    if (ZF) goto L91A9;
L9177:
    /* 9177  add	ax,30h */
    AX = (uint16_t)(AX + 0x30);
L917A:
    /* 917A  add	ax,cx */
    AX = (uint16_t)(AX + CX);
L917C:
    /* 917C  mov	bx,offset spk_divisor_tab */
    BX = 0x8489;
L917F:
    /* 917F  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L9181:
    /* 9181  mov	ax,cs:[bx] */
    AX = rw(CODE_TEXT, BX);
L9184:
    /* 9184  cmp	ax,word ptr cs:spk_cur_divisor */
    sub16(AX, rw(CODE_TEXT, 0x83EF), 0);
L9189:
    /* 9189  je	short spkt_divisor_set */
    if (ZF) goto L9190;
L918B:
    /* 918B  push	ax */
    push16(AX);
L918C:
    /* 918C  call	_spk_set_divisor */
    if ((c = asm_call(ASM_JMP(0x0000, 0x91B9), 0x918F)) != 0) return c;
L918F:
    /* 918F  pop	ax */
    AX = pop16();
L9190: /* spkt_divisor_set */
    /* 9190  mov	word ptr cs:spk_cur_divisor,ax */
    ww(CODE_TEXT, 0x83EF, AX);
L9194:
    /* 9194  mov	al,byte ptr cs:spk_gate_on */
    AL = rb(CODE_TEXT, 0x83EE);
L9198:
    /* 9198  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L919A:
    /* 919A  jne	short spkt_ret */
    if (!ZF) goto L91A8;
L919C:
    /* 919C  inc	al */
    AL = (uint8_t)(AL + 1);
L919E:
    /* 919E  mov	byte ptr cs:spk_gate_on,al */
    wb(CODE_TEXT, 0x83EE, AL);
L91A2:
    /* 91A2  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L91A4:
    /* 91A4  or	al,SPK_GATE_BITS */
    AL = logic8((uint8_t)(AL | 0x3));
L91A6: /* spkt_gate_out */
    /* 91A6  out	PORT_SPEAKER,al */
    asm_out8(0x61, AL);
L91A8: /* spkt_ret */
    /* 91A8  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* silence: gate off */
L91A9: /* spkt_silence */
    /* 91A9  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L91AB:
    /* 91AB  mov	byte ptr cs:spk_gate_on,al */
    wb(CODE_TEXT, 0x83EE, AL);
L91AF:
    /* 91AF  mov	word ptr cs:spk_cur_divisor,ax */
    ww(CODE_TEXT, 0x83EF, AX);
L91B3:
    /* 91B3  in	al,PORT_SPEAKER */
    AL = asm_in8(0x61);
L91B5:
    /* 91B5  and	al,SPK_GATE_OFF_MASK */
    AL = logic8((uint8_t)(AL & 0xFC));
L91B7:
    /* 91B7  jmp	spkt_gate_out */
    goto L91A6;
L91B9: /* _spk_set_divisor */
    /* 91B9  push	ax */
    push16(AX);
L91BA:
    /* 91BA  mov	al,PIT_CMD_CH2_SQUARE */
    AL = 0xB6;
L91BC:
    /* 91BC  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L91BE:
    /* 91BE  call	_spk_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A3B), 0x91C1)) != 0) return c;
L91C1:
    /* 91C1  pop	ax */
    AX = pop16();
L91C2:
    /* 91C2  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L91C4:
    /* 91C4  call	_spk_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A3B), 0x91C7)) != 0) return c;
L91C7:
    /* 91C7  mov	al,ah */
    AL = AH;
L91C9:
    /* 91C9  out	PORT_PIT_CH2,al */
    asm_out8(0x42, AL);
L91CB:
    /* 91CB  call	_spk_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8A3B), 0x91CE)) != 0) return c;
L91CE:
    /* 91CE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L91CF: /* _spk_ev_escape */
    /* 91CF  push	ax */
    push16(AX);
L91D0:
    /* 91D0  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L91D1:
    /* 91D1  mov	ah,0 */
    AH = 0x0;
L91D3:
    /* 91D3  add	si,ax */
    SI = add16(SI, AX, 0);
L91D5:
    /* 91D5  pop	ax */
    AX = pop16();
L91D6:
    /* 91D6  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L91D7: /* _spk_ev_sysex */
    /* 91D7  push	ax */
    push16(AX);
L91D8:
    /* 91D8  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L91D9:
    /* 91D9  mov	ah,0 */
    AH = 0x0;
L91DB:
    /* 91DB  add	si,ax */
    SI = add16(SI, AX, 0);
L91DD:
    /* 91DD  pop	ax */
    AX = pop16();
L91DE:
    /* 91DE  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L91DF: /* _spk_ev_channel */
    /* 91DF  push	ax */
    push16(AX);
L91E0:
    /* 91E0  push	bx */
    push16(BX);
L91E1:
    /* 91E1  mov	ah,al */
    AH = AL;
L91E3:
    /* 91E3  and	ah,MIDI_STATUS_MASK */
    AH = (uint8_t)(AH & 0xF0);
L91E6:
    /* 91E6  cmp	ah,MIDI_PROGRAM */
    sub8(AH, 0xC0, 0);
L91E9:
    /* 91E9  je	short spkch_program */
    if (ZF) goto L9227;
L91EB:
    /* 91EB  test	al,MIDI_CHAN_MASK */
    logic8((uint8_t)(AL & 0xF));
L91ED:
    /* 91ED  jne	short spkch_have_chan */
    if (!ZF) goto L91F4;
L91EF:
    /* 91EF  or	al,cs:[bx+TRACK_PREFIX] */
    AL = (uint8_t)(AL | rb(CODE_TEXT, BX + 0x80));
L91F4: /* spkch_have_chan */
    /* 91F4  mov	bx,offset spk_chan_note */
    BX = 0x83CC;
L91F7:
    /* 91F7  mov	ah,al */
    AH = AL;
L91F9:
    /* 91F9  and	ah,MIDI_CHAN_MASK */
    AH = (uint8_t)(AH & 0xF);
L91FC:
    /* 91FC  add	bl,ah */
    BL = add8(BL, AH, 0);
L91FE:
    /* 91FE  adc	bh,0 */
    BH = (uint8_t)(BH + 0x0 + CF);
L9201:
    /* 9201  and	al,MIDI_STATUS_MASK */
    AL = (uint8_t)(AL & 0xF0);
L9203:
    /* 9203  cmp	al,MIDI_NOTE_ON */
    sub8(AL, 0x90, 0);
L9205:
    /* 9205  je	short spkch_note_on */
    if (ZF) goto L9219;
L9207:
    /* 9207  cmp	al,MIDI_NOTE_OFF */
    sub8(AL, 0x80, 0);
L9209:
    /* 9209  je	short spkch_note_off */
    if (ZF) goto L9210;
L920B:
    /* 920B  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L920C:
    /* 920C  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L920D: /* spkch_exit */
    /* 920D  pop	bx */
    BX = pop16();
L920E:
    /* 920E  pop	ax */
    AX = pop16();
L920F:
    /* 920F  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* 8x note off */
L9210: /* spkch_note_off */
    /* 9210  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L9211:
    /* 9211  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L9212:
    /* 9212  xor	al,al */
    AL = logic8((uint8_t)(AL ^ AL));
L9214: /* spkch_store_note */
    /* 9214  mov	cs:[bx],al */
    wb(CODE_TEXT, BX, AL);
L9217:
    /* 9217  jmp	spkch_exit */
    goto L920D;

    /* 9x note on: al = velocity, ah = note */
L9219: /* spkch_note_on */
    /* 9219  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L921A:
    /* 921A  mov	ah,al */
    AH = AL;
L921C:
    /* 921C  lodsb */
    AL = rb(pDS, SI); SI = (uint16_t)(SI + STEP(1));
L921D:
    /* 921D  cmp	al,0 */
    sub8(AL, 0x0, 0);
L921F:
    /* 921F  je	short spkch_vel_zero */
    if (ZF) goto L9225;
L9221:
    /* 9221  mov	al,ah */
    AL = AH;
L9223:
    /* 9223  jmp	spkch_store_note */
    goto L9214;
L9225: /* spkch_vel_zero */
    /* 9225  jmp	spkch_store_note */
    goto L9214;
L9227: /* spkch_program */
    /* 9227  call	_spk_ev_program */
    if ((c = asm_call(ASM_JMP(0x0000, 0x922C), 0x922A)) != 0) return c;
L922A:
    /* 922A  jmp	spkch_exit */
    goto L920D;
L922C: /* _spk_ev_program */
    /* 922C  and	al,MIDI_CHAN_MASK */
    AL = (uint8_t)(AL & 0xF);
L922E:
    /* 922E  mov	ah,al */
    AH = AL;
L9230:
    /* 9230  mov	al,[si] */
    AL = rb(pDS, SI);
L9232:
    /* 9232  push	bx */
    push16(BX);
L9233:
    /* 9233  mov	bx,offset spk_chan_prog */
    BX = 0x8473;
L9236:
    /* 9236  add	bl,ah */
    BL = add8(BL, AH, 0);
L9238:
    /* 9238  adc	bh,0 */
    BH = add8(BH, 0x0, CF);
L923B:
    /* 923B  mov	cs:[bx],al */
    wb(CODE_TEXT, BX, AL);
L923E:
    /* 923E  pop	bx */
    BX = pop16();
L923F:
    /* 923F  inc	si */
    SI = inc16(SI);
L9240:
    /* 9240  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _adlib_sfx */
L9241: /* _adlib_sfx */
    /* 9241  push	bp */
    push16(BP);
L9242:
    /* 9242  mov	bp,sp */
    BP = SP;
L9244:
    /* 9244  push	ds */
    push16(asm_ds);
L9245:
    /* 9245  push	si */
    push16(SI);
L9246:
    /* 9246  mov	ax,@code */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L9249:
    /* 9249  mov	ds,ax */
    SET_DS(AX);
L924B:
    /* 924B  mov	si,offset sfx_note_buf */
    SI = 0x9272;
L924E:
    /* 924E  mov	bx,[bp+a_patch] */
    BX = rw(pSS, BP + 0x4);
L9251:
    /* 9251  mov	ah,1 */
    AH = 0x1;
L9253:
    /* 9253  call	_adlib_bank_patch */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8B81), 0x9256)) != 0) return c;
L9256:
    /* 9256  mov	ax,@code */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L9259:
    /* 9259  mov	ds,ax */
    SET_DS(AX);
L925B:
    /* 925B  mov	si,offset sfx_note_buf */
    SI = 0x9272;
L925E:
    /* 925E  mov	al,[bp+a_note] */
    AL = rb(pSS, BP + 0x6);
L9261:
    /* 9261  mov	[si],al */
    wb(pDS, SI, AL);
L9263:
    /* 9263  mov	al,[bp+a_velocity] */
    AL = rb(pSS, BP + 0x8);
L9266:
    /* 9266  mov	[si+1],al */
    wb(pDS, SI + 0x1, AL);
L9269:
    /* 9269  mov	al,1 */
    AL = 0x1;
L926B:
    /* 926B  call	_adlib_ev_note_on */
    if ((c = asm_call(ASM_JMP(0x0000, 0x8EA3), 0x926E)) != 0) return c;
L926E:
    /* 926E  pop	si */
    SI = pop16();
L926F:
    /* 926F  pop	ds */
    SET_DS(pop16());
L9270:
    /* 9270  pop	bp */
    BP = pop16();
L9271:
    /* 9271  retn */
    SP = (uint16_t)(SP + 2); return ASM_RET;
}
