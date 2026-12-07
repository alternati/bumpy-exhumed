/* timer.c: replaces src/sys/TIMER.ASM (TIMER, 7C02..808D of its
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

uint32_t asm_mod_TIMER(uint16_t entry)
{
    uint32_t c;
    (void)c;
    switch (entry) {
    case 0x7C02: goto L7C02;
    case 0x7C07: goto L7C07;
    case 0x7C0C: goto L7C0C;
    case 0x7C11: goto L7C11;
    case 0x7C16: goto L7C16;
    case 0x7C1B: goto L7C1B;
    case 0x7C1F: goto L7C1F;
    case 0x7C24: goto L7C24;
    case 0x7C29: goto L7C29;
    case 0x7C2E: goto L7C2E;
    case 0x7C30: goto L7C30;
    case 0x7C34: goto L7C34;
    case 0x7C37: goto L7C37;
    case 0x7C39: goto L7C39;
    case 0x7C3D: goto L7C3D;
    case 0x7C40: goto L7C40;
    case 0x7C42: goto L7C42;
    case 0x7C45: goto L7C45;
    case 0x7C48: goto L7C48;
    case 0x7C4A: goto L7C4A;
    case 0x7C4D: goto L7C4D;
    case 0x7C50: goto L7C50;
    case 0x7C53: goto L7C53;
    case 0x7C56: goto L7C56;
    case 0x7C57: goto L7C57;
    case 0x7C5A: goto L7C5A;
    case 0x7C5B: goto L7C5B;
    case 0x7C5E: goto L7C5E;
    case 0x7C61: goto L7C61;
    case 0x7C63: goto L7C63;
    case 0x7C67: goto L7C67;
    case 0x7C69: goto L7C69;
    case 0x7C6E: goto L7C6E;
    case 0x7C73: goto L7C73;
    case 0x7C78: goto L7C78;
    case 0x7C7A: goto L7C7A;
    case 0x7C7C: goto L7C7C;
    case 0x7C80: goto L7C80;
    case 0x7C81: goto L7C81;
    case 0x7C82: goto L7C82;
    case 0x7C86: goto L7C86;
    case 0x7C87: goto L7C87;
    case 0x7C88: goto L7C88;
    case 0x7C8D: goto L7C8D;
    case 0x7C92: goto L7C92;
    case 0x7C93: goto L7C93;
    case 0x7C94: goto L7C94;
    case 0x7C95: goto L7C95;
    case 0x7C96: goto L7C96;
    case 0x7C97: goto L7C97;
    case 0x7C98: goto L7C98;
    case 0x7C99: goto L7C99;
    case 0x7C9A: goto L7C9A;
    case 0x7C9B: goto L7C9B;
    case 0x7C9C: goto L7C9C;
    case 0x7C9F: goto L7C9F;
    case 0x7CA0: goto L7CA0;
    case 0x7CA3: goto L7CA3;
    case 0x7CA4: goto L7CA4;
    case 0x7CA9: goto L7CA9;
    case 0x7CAE: goto L7CAE;
    case 0x7CB1: goto L7CB1;
    case 0x7CB3: goto L7CB3;
    case 0x7CB4: goto L7CB4;
    case 0x7CB8: goto L7CB8;
    case 0x7CB9: goto L7CB9;
    case 0x7CBC: goto L7CBC;
    case 0x7CBE: goto L7CBE;
    case 0x7CC2: goto L7CC2;
    case 0x7CC3: goto L7CC3;
    case 0x7CC4: goto L7CC4;
    case 0x7CC5: goto L7CC5;
    case 0x7CC6: goto L7CC6;
    case 0x7CC7: goto L7CC7;
    case 0x7CC8: goto L7CC8;
    case 0x7CC9: goto L7CC9;
    case 0x7CCA: goto L7CCA;
    case 0x7CCB: goto L7CCB;
    case 0x7CCC: goto L7CCC;
    case 0x7CCD: goto L7CCD;
    case 0x7CDE: goto L7CDE;
    case 0x7CE1: goto L7CE1;
    case 0x7CE3: goto L7CE3;
    case 0x7CE5: goto L7CE5;
    case 0x7CE7: goto L7CE7;
    case 0x7CEA: goto L7CEA;
    case 0x7CED: goto L7CED;
    case 0x7CF0: goto L7CF0;
    case 0x7CF3: goto L7CF3;
    case 0x7CF4: goto L7CF4;
    case 0x7CF7: goto L7CF7;
    case 0x7CF9: goto L7CF9;
    case 0x7CFA: goto L7CFA;
    case 0x7CFD: goto L7CFD;
    case 0x7CFE: goto L7CFE;
    case 0x7D00: goto L7D00;
    case 0x7D03: goto L7D03;
    case 0x7D06: goto L7D06;
    case 0x7D08: goto L7D08;
    case 0x7D0A: goto L7D0A;
    case 0x7D0D: goto L7D0D;
    case 0x7D0F: goto L7D0F;
    case 0x7D12: goto L7D12;
    case 0x7D15: goto L7D15;
    case 0x7D18: goto L7D18;
    case 0x7D1A: goto L7D1A;
    case 0x7D1D: goto L7D1D;
    case 0x7D1F: goto L7D1F;
    case 0x7D22: goto L7D22;
    case 0x7D25: goto L7D25;
    case 0x7D27: goto L7D27;
    case 0x7D29: goto L7D29;
    case 0x7D2C: goto L7D2C;
    case 0x7D2E: goto L7D2E;
    case 0x7D31: goto L7D31;
    case 0x7D33: goto L7D33;
    case 0x7D35: goto L7D35;
    case 0x7D37: goto L7D37;
    case 0x7D39: goto L7D39;
    case 0x7D3C: goto L7D3C;
    case 0x7D3E: goto L7D3E;
    case 0x7D40: goto L7D40;
    case 0x7D42: goto L7D42;
    case 0x7D44: goto L7D44;
    case 0x7D46: goto L7D46;
    case 0x7D48: goto L7D48;
    case 0x7D4A: goto L7D4A;
    case 0x7D4C: goto L7D4C;
    case 0x7D4E: goto L7D4E;
    case 0x7D50: goto L7D50;
    case 0x7D52: goto L7D52;
    case 0x7D54: goto L7D54;
    case 0x7D57: goto L7D57;
    case 0x7D5A: goto L7D5A;
    case 0x7D5D: goto L7D5D;
    case 0x7D60: goto L7D60;
    case 0x7D63: goto L7D63;
    case 0x7D66: goto L7D66;
    case 0x7D69: goto L7D69;
    case 0x7D6C: goto L7D6C;
    case 0x7D6F: goto L7D6F;
    case 0x7D70: goto L7D70;
    case 0x7D72: goto L7D72;
    case 0x7D74: goto L7D74;
    case 0x7D76: goto L7D76;
    case 0x7D7A: goto L7D7A;
    case 0x7D7C: goto L7D7C;
    case 0x7D80: goto L7D80;
    case 0x7D81: goto L7D81;
    case 0x7D84: goto L7D84;
    case 0x7D87: goto L7D87;
    case 0x7D88: goto L7D88;
    case 0x7D89: goto L7D89;
    case 0x7D8A: goto L7D8A;
    case 0x7D8D: goto L7D8D;
    case 0x7D8F: goto L7D8F;
    case 0x7D92: goto L7D92;
    case 0x7D94: goto L7D94;
    case 0x7D96: goto L7D96;
    case 0x7D98: goto L7D98;
    case 0x7D99: goto L7D99;
    case 0x7D9A: goto L7D9A;
    case 0x7D9D: goto L7D9D;
    case 0x7D9E: goto L7D9E;
    case 0x7DA1: goto L7DA1;
    case 0x7DA3: goto L7DA3;
    case 0x7DA7: goto L7DA7;
    case 0x7DA9: goto L7DA9;
    case 0x7DAD: goto L7DAD;
    case 0x7DAE: goto L7DAE;
    case 0x7DB1: goto L7DB1;
    case 0x7DB2: goto L7DB2;
    case 0x7DB5: goto L7DB5;
    case 0x7DB8: goto L7DB8;
    case 0x7DB9: goto L7DB9;
    case 0x7DBC: goto L7DBC;
    case 0x7DBE: goto L7DBE;
    case 0x7DC0: goto L7DC0;
    case 0x7DC2: goto L7DC2;
    case 0x7DC3: goto L7DC3;
    case 0x7DC7: goto L7DC7;
    case 0x7DC9: goto L7DC9;
    case 0x7DCB: goto L7DCB;
    case 0x7DCC: goto L7DCC;
    case 0x7DCF: goto L7DCF;
    case 0x7DD2: goto L7DD2;
    case 0x7DD3: goto L7DD3;
    case 0x7DD7: goto L7DD7;
    case 0x7DD9: goto L7DD9;
    case 0x7DDB: goto L7DDB;
    case 0x7DDD: goto L7DDD;
    case 0x7DDE: goto L7DDE;
    case 0x7DE1: goto L7DE1;
    case 0x7DE4: goto L7DE4;
    case 0x7DE7: goto L7DE7;
    case 0x7DE8: goto L7DE8;
    case 0x7DE9: goto L7DE9;
    case 0x7DEB: goto L7DEB;
    case 0x7DEE: goto L7DEE;
    case 0x7DF1: goto L7DF1;
    case 0x7DF2: goto L7DF2;
    case 0x7DF5: goto L7DF5;
    case 0x7DF7: goto L7DF7;
    case 0x7DF8: goto L7DF8;
    case 0x7DF9: goto L7DF9;
    case 0x7DFB: goto L7DFB;
    case 0x7DFD: goto L7DFD;
    case 0x7E00: goto L7E00;
    case 0x7E02: goto L7E02;
    case 0x7E05: goto L7E05;
    case 0x7E07: goto L7E07;
    case 0x7E09: goto L7E09;
    case 0x7E0C: goto L7E0C;
    case 0x7E0E: goto L7E0E;
    case 0x7E11: goto L7E11;
    case 0x7E14: goto L7E14;
    case 0x7E15: goto L7E15;
    case 0x7E17: goto L7E17;
    case 0x7E18: goto L7E18;
    case 0x7E19: goto L7E19;
    case 0x7E1B: goto L7E1B;
    case 0x7E1E: goto L7E1E;
    case 0x7E1F: goto L7E1F;
    case 0x7E21: goto L7E21;
    case 0x7E23: goto L7E23;
    case 0x7E25: goto L7E25;
    case 0x7E28: goto L7E28;
    case 0x7E2A: goto L7E2A;
    case 0x7E2D: goto L7E2D;
    case 0x7E2F: goto L7E2F;
    case 0x7E31: goto L7E31;
    case 0x7E33: goto L7E33;
    case 0x7E36: goto L7E36;
    case 0x7E39: goto L7E39;
    case 0x7E3A: goto L7E3A;
    case 0x7E3C: goto L7E3C;
    case 0x7E3D: goto L7E3D;
    case 0x7E3E: goto L7E3E;
    case 0x7E40: goto L7E40;
    case 0x7E43: goto L7E43;
    case 0x7E44: goto L7E44;
    case 0x7E46: goto L7E46;
    case 0x7E48: goto L7E48;
    case 0x7E4A: goto L7E4A;
    case 0x7E4D: goto L7E4D;
    case 0x7E4F: goto L7E4F;
    case 0x7E52: goto L7E52;
    case 0x7E54: goto L7E54;
    case 0x7E56: goto L7E56;
    case 0x7E58: goto L7E58;
    case 0x7E5C: goto L7E5C;
    case 0x7E5E: goto L7E5E;
    case 0x7E5F: goto L7E5F;
    case 0x7E61: goto L7E61;
    case 0x7E62: goto L7E62;
    case 0x7E64: goto L7E64;
    case 0x7E66: goto L7E66;
    case 0x7E68: goto L7E68;
    case 0x7E6C: goto L7E6C;
    case 0x7E6E: goto L7E6E;
    case 0x7E70: goto L7E70;
    case 0x7E73: goto L7E73;
    case 0x7E76: goto L7E76;
    case 0x7E79: goto L7E79;
    case 0x7E7A: goto L7E7A;
    case 0x7E7B: goto L7E7B;
    case 0x7E7F: goto L7E7F;
    case 0x7E80: goto L7E80;
    case 0x7E83: goto L7E83;
    case 0x7E86: goto L7E86;
    case 0x7E88: goto L7E88;
    case 0x7E8B: goto L7E8B;
    case 0x7E8D: goto L7E8D;
    case 0x7E90: goto L7E90;
    case 0x7E93: goto L7E93;
    case 0x7E95: goto L7E95;
    case 0x7E98: goto L7E98;
    case 0x7E9A: goto L7E9A;
    case 0x7E9C: goto L7E9C;
    case 0x7E9F: goto L7E9F;
    case 0x7EA1: goto L7EA1;
    case 0x7EA4: goto L7EA4;
    case 0x7EA6: goto L7EA6;
    case 0x7EA7: goto L7EA7;
    case 0x7EAA: goto L7EAA;
    case 0x7EAC: goto L7EAC;
    case 0x7EAD: goto L7EAD;
    case 0x7EAE: goto L7EAE;
    case 0x7EB1: goto L7EB1;
    case 0x7EB2: goto L7EB2;
    case 0x7EB3: goto L7EB3;
    case 0x7EB5: goto L7EB5;
    case 0x7EB6: goto L7EB6;
    case 0x7EB8: goto L7EB8;
    case 0x7EBB: goto L7EBB;
    case 0x7EBE: goto L7EBE;
    case 0x7EBF: goto L7EBF;
    case 0x7EC1: goto L7EC1;
    case 0x7EC3: goto L7EC3;
    case 0x7EC6: goto L7EC6;
    case 0x7EC8: goto L7EC8;
    case 0x7ECB: goto L7ECB;
    case 0x7ECD: goto L7ECD;
    case 0x7ED0: goto L7ED0;
    case 0x7ED2: goto L7ED2;
    case 0x7ED5: goto L7ED5;
    case 0x7ED7: goto L7ED7;
    case 0x7EDA: goto L7EDA;
    case 0x7EDB: goto L7EDB;
    case 0x7EDD: goto L7EDD;
    case 0x7EDE: goto L7EDE;
    case 0x7EDF: goto L7EDF;
    case 0x7EE1: goto L7EE1;
    case 0x7EE4: goto L7EE4;
    case 0x7EE5: goto L7EE5;
    case 0x7EE7: goto L7EE7;
    case 0x7EE9: goto L7EE9;
    case 0x7EEC: goto L7EEC;
    case 0x7EEE: goto L7EEE;
    case 0x7EF1: goto L7EF1;
    case 0x7EF3: goto L7EF3;
    case 0x7EF6: goto L7EF6;
    case 0x7EF8: goto L7EF8;
    case 0x7EFA: goto L7EFA;
    case 0x7EFB: goto L7EFB;
    case 0x7EFD: goto L7EFD;
    case 0x7EFE: goto L7EFE;
    case 0x7EFF: goto L7EFF;
    case 0x7F01: goto L7F01;
    case 0x7F04: goto L7F04;
    case 0x7F05: goto L7F05;
    case 0x7F09: goto L7F09;
    case 0x7F0B: goto L7F0B;
    case 0x7F0D: goto L7F0D;
    case 0x7F0F: goto L7F0F;
    case 0x7F12: goto L7F12;
    case 0x7F13: goto L7F13;
    case 0x7F16: goto L7F16;
    case 0x7F17: goto L7F17;
    case 0x7F18: goto L7F18;
    case 0x7F1A: goto L7F1A;
    case 0x7F1D: goto L7F1D;
    case 0x7F1E: goto L7F1E;
    case 0x7F20: goto L7F20;
    case 0x7F24: goto L7F24;
    case 0x7F28: goto L7F28;
    case 0x7F2A: goto L7F2A;
    case 0x7F2B: goto L7F2B;
    case 0x7F2C: goto L7F2C;
    case 0x7F2E: goto L7F2E;
    case 0x7F31: goto L7F31;
    case 0x7F34: goto L7F34;
    case 0x7F36: goto L7F36;
    case 0x7F38: goto L7F38;
    case 0x7F3B: goto L7F3B;
    case 0x7F3D: goto L7F3D;
    case 0x7F3F: goto L7F3F;
    case 0x7F41: goto L7F41;
    case 0x7F43: goto L7F43;
    case 0x7F45: goto L7F45;
    case 0x7F48: goto L7F48;
    case 0x7F4B: goto L7F4B;
    case 0x7F4D: goto L7F4D;
    case 0x7F4F: goto L7F4F;
    case 0x7F50: goto L7F50;
    case 0x7F53: goto L7F53;
    case 0x7F56: goto L7F56;
    case 0x7F58: goto L7F58;
    case 0x7F5B: goto L7F5B;
    case 0x7F5C: goto L7F5C;
    case 0x7F5F: goto L7F5F;
    case 0x7F60: goto L7F60;
    case 0x7F61: goto L7F61;
    case 0x7F63: goto L7F63;
    case 0x7F64: goto L7F64;
    case 0x7F65: goto L7F65;
    case 0x7F66: goto L7F66;
    case 0x7F68: goto L7F68;
    case 0x7F6B: goto L7F6B;
    case 0x7F6E: goto L7F6E;
    case 0x7F70: goto L7F70;
    case 0x7F72: goto L7F72;
    case 0x7F75: goto L7F75;
    case 0x7F77: goto L7F77;
    case 0x7F79: goto L7F79;
    case 0x7F7B: goto L7F7B;
    case 0x7F7D: goto L7F7D;
    case 0x7F7F: goto L7F7F;
    case 0x7F82: goto L7F82;
    case 0x7F85: goto L7F85;
    case 0x7F87: goto L7F87;
    case 0x7F8A: goto L7F8A;
    case 0x7F8B: goto L7F8B;
    case 0x7F8C: goto L7F8C;
    case 0x7F8E: goto L7F8E;
    case 0x7F8F: goto L7F8F;
    case 0x7F90: goto L7F90;
    case 0x7F93: goto L7F93;
    case 0x7F96: goto L7F96;
    case 0x7F99: goto L7F99;
    case 0x7F9A: goto L7F9A;
    case 0x7F9B: goto L7F9B;
    case 0x7F9D: goto L7F9D;
    case 0x7F9F: goto L7F9F;
    case 0x7FA2: goto L7FA2;
    case 0x7FA3: goto L7FA3;
    case 0x7FA5: goto L7FA5;
    case 0x7FA8: goto L7FA8;
    case 0x7FAA: goto L7FAA;
    case 0x7FAC: goto L7FAC;
    case 0x7FAF: goto L7FAF;
    case 0x7FB0: goto L7FB0;
    case 0x7FB1: goto L7FB1;
    case 0x7FB2: goto L7FB2;
    case 0x7FB5: goto L7FB5;
    case 0x7FB7: goto L7FB7;
    case 0x7FB9: goto L7FB9;
    case 0x7FBB: goto L7FBB;
    case 0x7FBE: goto L7FBE;
    case 0x7FBF: goto L7FBF;
    case 0x7FC1: goto L7FC1;
    case 0x7FC3: goto L7FC3;
    case 0x7FC6: goto L7FC6;
    case 0x7FC8: goto L7FC8;
    case 0x7FC9: goto L7FC9;
    case 0x7FCB: goto L7FCB;
    case 0x7FCD: goto L7FCD;
    case 0x7FCF: goto L7FCF;
    case 0x7FD1: goto L7FD1;
    case 0x7FD3: goto L7FD3;
    case 0x7FD5: goto L7FD5;
    case 0x7FD7: goto L7FD7;
    case 0x7FD9: goto L7FD9;
    case 0x7FDB: goto L7FDB;
    case 0x7FDC: goto L7FDC;
    case 0x7FDD: goto L7FDD;
    case 0x7FDE: goto L7FDE;
    case 0x7FDF: goto L7FDF;
    case 0x7FE1: goto L7FE1;
    case 0x7FE4: goto L7FE4;
    case 0x7FE7: goto L7FE7;
    case 0x7FEA: goto L7FEA;
    case 0x7FED: goto L7FED;
    case 0x7FEE: goto L7FEE;
    case 0x7FEF: goto L7FEF;
    case 0x7FF0: goto L7FF0;
    case 0x7FF1: goto L7FF1;
    case 0x7FF2: goto L7FF2;
    case 0x7FF5: goto L7FF5;
    case 0x7FF7: goto L7FF7;
    case 0x7FFA: goto L7FFA;
    case 0x7FFC: goto L7FFC;
    case 0x7FFD: goto L7FFD;
    case 0x7FFF: goto L7FFF;
    case 0x8000: goto L8000;
    case 0x8001: goto L8001;
    case 0x8002: goto L8002;
    case 0x8003: goto L8003;
    case 0x8005: goto L8005;
    case 0x8007: goto L8007;
    case 0x8009: goto L8009;
    case 0x800B: goto L800B;
    case 0x800D: goto L800D;
    case 0x800E: goto L800E;
    case 0x8011: goto L8011;
    case 0x8013: goto L8013;
    case 0x8017: goto L8017;
    case 0x8019: goto L8019;
    case 0x801D: goto L801D;
    case 0x801E: goto L801E;
    case 0x8021: goto L8021;
    case 0x8023: goto L8023;
    case 0x8026: goto L8026;
    case 0x8028: goto L8028;
    case 0x802A: goto L802A;
    case 0x802C: goto L802C;
    case 0x802D: goto L802D;
    case 0x802E: goto L802E;
    case 0x8031: goto L8031;
    case 0x8033: goto L8033;
    case 0x8035: goto L8035;
    case 0x8036: goto L8036;
    case 0x8039: goto L8039;
    case 0x803B: goto L803B;
    case 0x803D: goto L803D;
    case 0x803E: goto L803E;
    case 0x8041: goto L8041;
    case 0x8044: goto L8044;
    case 0x8045: goto L8045;
    case 0x8046: goto L8046;
    case 0x8047: goto L8047;
    case 0x8048: goto L8048;
    case 0x8049: goto L8049;
    case 0x804A: goto L804A;
    case 0x804B: goto L804B;
    case 0x804E: goto L804E;
    case 0x8050: goto L8050;
    case 0x8053: goto L8053;
    case 0x8055: goto L8055;
    case 0x8057: goto L8057;
    case 0x805A: goto L805A;
    case 0x805D: goto L805D;
    case 0x8060: goto L8060;
    case 0x8063: goto L8063;
    case 0x8066: goto L8066;
    case 0x8068: goto L8068;
    case 0x806B: goto L806B;
    case 0x806D: goto L806D;
    case 0x806F: goto L806F;
    case 0x8072: goto L8072;
    case 0x8075: goto L8075;
    case 0x8077: goto L8077;
    case 0x807A: goto L807A;
    case 0x807C: goto L807C;
    case 0x807E: goto L807E;
    case 0x8081: goto L8081;
    case 0x8083: goto L8083;
    case 0x8084: goto L8084;
    case 0x8085: goto L8085;
    case 0x8086: goto L8086;
    case 0x8087: goto L8087;
    case 0x8089: goto L8089;
    case 0x808B: goto L808B;
    case 0x808C: goto L808C;
    default: asm_bad_entry("TIMER.ASM", entry);
    }

    /* int 8 handler: advance the six tick channels; for each channel whose accumulator reaches
       500, push its handler's address and the trampoline tick_trampoline above the interrupted cs:ip.
       Then EOI, restore the flags and retf: through each tick_trampoline in turn (the last channel
       queued runs first) and at the end into the interrupted code. */
L7C02: /* _timer_int8 */
    /* 7C02  pop	word ptr cs:int8_ret_off */
    { uint16_t t_ = pop16(); ww(CODE_TEXT, 0x7CDA, t_); }
L7C07:
    /* 7C07  pop	word ptr cs:int8_ret_seg */
    { uint16_t t_ = pop16(); ww(CODE_TEXT, 0x7CDC, t_); }
L7C0C:
    /* 7C0C  pop	word ptr cs:int8_save_flags */
    { uint16_t t_ = pop16(); ww(CODE_TEXT, 0x7CD8, t_); }
L7C11:
    /* 7C11  push	word ptr cs:int8_ret_seg */
    push16(rw(CODE_TEXT, 0x7CDC));
L7C16:
    /* 7C16  push	word ptr cs:int8_ret_off */
    push16(rw(CODE_TEXT, 0x7CDA));
L7C1B:
    /* 7C1B  mov	cs:int8_save_ax,ax */
    ww(CODE_TEXT, 0x7CCE, AX);
L7C1F:
    /* 7C1F  mov	cs:int8_save_bx,bx */
    ww(CODE_TEXT, 0x7CD0, BX);
L7C24:
    /* 7C24  mov	cs:int8_save_cx,cx */
    ww(CODE_TEXT, 0x7CD2, CX);
L7C29:
    /* 7C29  mov	cs:int8_save_dx,dx */
    ww(CODE_TEXT, 0x7CD4, DX);
L7C2E:
    /* 7C2E  mov	ax,ds */
    AX = asm_ds;
L7C30:
    /* 7C30  mov	cs:int8_save_ds,ax */
    ww(CODE_TEXT, 0x7CD6, AX);
L7C34:
    /* 7C34  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7C37:
    /* 7C37  mov	ds,ax */
    SET_DS(AX);
L7C39:
    /* 7C39  lds	bx,dword ptr _tick_channels_ptr */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x54CC)), s_ = rw(pDS, (uint16_t)(0x54CC + 2));
    BX = o_;
    SET_DS(s_); }
L7C3D:
    /* 7C3D  mov	cx,TICK_CHAN_COUNT */
    CX = 0x6;
L7C40: /* int8_chan_loop */
    /* 7C40  mov	ax,[bx] */
    AX = rw(pDS, BX);
L7C42:
    /* 7C42  add	ax,[bx+TICKCH_ACCUM] */
    AX = (uint16_t)(AX + rw(pDS, BX + 0x2));
L7C45:
    /* 7C45  cmp	ax,TICK_BASE_HZ */
    sub16(AX, 0x1F4, 0);
L7C48:
    /* 7C48  jl	short int8_chan_next */
    if (SF != OF) goto L7C5B;
L7C4A:
    /* 7C4A  sub	ax,TICK_BASE_HZ */
    AX = (uint16_t)(AX - 0x1F4);
L7C4D:
    /* 7C4D  push	word ptr [bx+TICKCH_HANDLER_SEG] */
    push16(rw(pDS, BX + 0x4));
L7C50:
    /* 7C50  push	word ptr [bx+TICKCH_HANDLER_OFF] */
    push16(rw(pDS, BX + 0x6));
L7C53:
    /* 7C53  mov	dx,_TEXT */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7C56:
    /* 7C56  push	dx */
    push16(DX);
L7C57:
    /* 7C57  mov	dx,offset tick_trampoline */
    DX = 0x7C87;
L7C5A:
    /* 7C5A  push	dx */
    push16(DX);
L7C5B: /* int8_chan_next */
    /* 7C5B  mov	[bx+TICKCH_ACCUM],ax */
    ww(pDS, BX + 0x2, AX);
L7C5E:
    /* 7C5E  add	bx,TICKCH_SIZE */
    BX = (uint16_t)(BX + 0x8);
L7C61:
    /* 7C61  loop	int8_chan_loop */
    if (--CX) goto L7C40;
L7C63:
    /* 7C63  mov	ax,cs:int8_save_ds */
    AX = rw(CODE_TEXT, 0x7CD6);
L7C67:
    /* 7C67  mov	ds,ax */
    SET_DS(AX);
L7C69:
    /* 7C69  mov	bx,cs:int8_save_bx */
    BX = rw(CODE_TEXT, 0x7CD0);
L7C6E:
    /* 7C6E  mov	cx,cs:int8_save_cx */
    CX = rw(CODE_TEXT, 0x7CD2);
L7C73:
    /* 7C73  mov	dx,cs:int8_save_dx */
    DX = rw(CODE_TEXT, 0x7CD4);
L7C78:
    /* 7C78  mov	al,PIC_EOI */
    AL = 0x20;
L7C7A:
    /* 7C7A  out	PORT_PIC_CMD,al */
    asm_out8(0x20, AL);
L7C7C:
    /* 7C7C  mov	ax,cs:int8_save_flags */
    AX = rw(CODE_TEXT, 0x7CD8);
L7C80:
    /* 7C80  push	ax */
    push16(AX);
L7C81:
    /* 7C81  popf */
    asm_set_flags(pop16());
L7C82:
    /* 7C82  mov	ax,cs:int8_save_ax */
    AX = rw(CODE_TEXT, 0x7CCE);
L7C86:
    /* 7C86  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* Trampoline, runs BEFORE each queued handler: pops the handler's address, saves flags and
       registers, pushes the return to tick_handler_back and retfs into the handler with DS = DGROUP. */
L7C87: /* tick_trampoline */
    /* 7C87  cli */
    ;
L7C88:
    /* 7C88  pop	word ptr cs:int8_ret_off */
    { uint16_t t_ = pop16(); ww(CODE_TEXT, 0x7CDA, t_); }
L7C8D:
    /* 7C8D  pop	word ptr cs:int8_ret_seg */
    { uint16_t t_ = pop16(); ww(CODE_TEXT, 0x7CDC, t_); }
L7C92:
    /* 7C92  pushf */
    push16(asm_flags());
L7C93:
    /* 7C93  push	di */
    push16(DI);
L7C94:
    /* 7C94  push	si */
    push16(SI);
L7C95:
    /* 7C95  push	bp */
    push16(BP);
L7C96:
    /* 7C96  push	ds */
    push16(asm_ds);
L7C97:
    /* 7C97  push	es */
    push16(asm_es);
L7C98:
    /* 7C98  push	ax */
    push16(AX);
L7C99:
    /* 7C99  push	bx */
    push16(BX);
L7C9A:
    /* 7C9A  push	cx */
    push16(CX);
L7C9B:
    /* 7C9B  push	dx */
    push16(DX);
L7C9C:
    /* 7C9C  mov	dx,_TEXT */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7C9F:
    /* 7C9F  push	dx */
    push16(DX);
L7CA0:
    /* 7CA0  mov	dx,offset tick_handler_back */
    DX = 0x7CB9;
L7CA3:
    /* 7CA3  push	dx */
    push16(DX);
L7CA4:
    /* 7CA4  push	word ptr cs:int8_ret_seg */
    push16(rw(CODE_TEXT, 0x7CDC));
L7CA9:
    /* 7CA9  push	word ptr cs:int8_ret_off */
    push16(rw(CODE_TEXT, 0x7CDA));
L7CAE:
    /* 7CAE  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7CB1:
    /* 7CB1  mov	ds,ax */
    SET_DS(AX);
L7CB3:
    /* 7CB3  sti */
    ;
L7CB4:
    /* 7CB4  inc	byte ptr int8_depth */
    wb(pDS, 0x54D5, inc8(rb(pDS, 0x54D5)));
L7CB8:
    /* 7CB8  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* The handlers return here: restore what tick_trampoline saved, then retf to the next trampoline
       or to the interrupted code. */
L7CB9: /* tick_handler_back */
    /* 7CB9  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7CBC:
    /* 7CBC  mov	ds,ax */
    SET_DS(AX);
L7CBE:
    /* 7CBE  dec	byte ptr int8_depth */
    wb(pDS, 0x54D5, (uint8_t)(rb(pDS, 0x54D5) - 1));
L7CC2:
    /* 7CC2  pop	dx */
    DX = pop16();
L7CC3:
    /* 7CC3  pop	cx */
    CX = pop16();
L7CC4:
    /* 7CC4  pop	bx */
    BX = pop16();
L7CC5:
    /* 7CC5  pop	ax */
    AX = pop16();
L7CC6:
    /* 7CC6  pop	es */
    SET_ES(pop16());
L7CC7:
    /* 7CC7  pop	ds */
    SET_DS(pop16());
L7CC8:
    /* 7CC8  pop	bp */
    BP = pop16();
L7CC9:
    /* 7CC9  pop	si */
    SI = pop16();
L7CCA:
    /* 7CCA  pop	di */
    DI = pop16();
L7CCB:
    /* 7CCB  popf */
    asm_set_flags(pop16());
L7CCC:
    /* 7CCC  sti */
    ;
L7CCD:
    /* 7CCD  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L7CDE: /* _timer_install */
    /* 7CDE  mov	al,timer_installed */
    AL = rb(pDS, 0x54D4);
L7CE1:
    /* 7CE1  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L7CE3:
    /* 7CE3  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L7CE5:
    /* 7CE5  je	short tinst_do */
    if (ZF) goto L7CEA;
L7CE7:
    /* 7CE7  jmp	tinst_done */
    goto L7DB1;
L7CEA: /* tinst_do */
    /* 7CEA  call	_pit_measure */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7FB0), 0x7CED)) != 0) return c;
L7CED:
    /* 7CED  mov	pit_div_measured,ax */
    ww(pDS, 0x54D6, AX);
L7CF0:
    /* 7CF0  mov	cx,6 */
    CX = 0x6;
L7CF3: /* tinst_clear_chans */
    /* 7CF3  push	cx */
    push16(CX);
L7CF4:
    /* 7CF4  mov	ax,0 */
    AX = 0x0;
L7CF7:
    /* 7CF7  mov	bx,cx */
    BX = CX;
L7CF9:
    /* 7CF9  dec	bx */
    BX = (uint16_t)(BX - 1);
L7CFA:
    /* 7CFA  call	_tick_slot_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E62), 0x7CFD)) != 0) return c;
L7CFD:
    /* 7CFD  pop	cx */
    CX = pop16();
L7CFE:
    /* 7CFE  loop	tinst_clear_chans */
    if (--CX) goto L7CF3;
L7D00:
    /* 7D00  mov	bx,offset DGROUP:_tick_counters */
    BX = 0x54F6;
L7D03:
    /* 7D03  mov	cx,10h */
    CX = 0x10;
L7D06:
    /* 7D06  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L7D08: /* tinst_clear_counters */
    /* 7D08  mov	[bx],ax */
    ww(pDS, BX, AX);
L7D0A:
    /* 7D0A  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7D0D:
    /* 7D0D  loop	tinst_clear_counters */
    if (--CX) goto L7D08;
L7D0F:
    /* 7D0F  mov	bx,offset DGROUP:_timeout_slots */
    BX = 0x5516;
L7D12:
    /* 7D12  mov	cx,10h */
    CX = 0x10;
L7D15:
    /* 7D15  mov	ax,0FFFFh */
    AX = 0xFFFF;
L7D18: /* tinst_clear_timeouts */
    /* 7D18  mov	[bx],ax */
    ww(pDS, BX, AX);
L7D1A:
    /* 7D1A  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7D1D:
    /* 7D1D  loop	tinst_clear_timeouts */
    if (--CX) goto L7D18;
L7D1F:
    /* 7D1F  mov	cx,TICK_BIOS_HZ */
    CX = 0x12;
L7D22:
    /* 7D22  mov	ax,pit_div_measured */
    AX = rw(pDS, 0x54D6);
L7D25:
    /* 7D25  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7D27:
    /* 7D27  je	short tinst_set_chans */
    if (ZF) goto L7D52;
L7D29:
    /* 7D29  cmp	ax,0F800h */
    sub16(AX, 0xF800, 0);
L7D2C:
    /* 7D2C  jae	short tinst_set_chans */
    if (!CF) goto L7D52;
L7D2E:
    /* 7D2E  cmp	ax,PIT_DIV_500HZ */
    sub16(AX, 0x951, 0);
L7D31:
    /* 7D31  jb	short tinst_set_chans */
    if (CF) goto L7D52;
L7D33:
    /* 7D33  mov	cx,ax */
    CX = AX;
L7D35:
    /* 7D35  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L7D37:
    /* 7D37  shr	cx,1 */
    CX = (uint16_t)(CX >> 1);
L7D39:
    /* 7D39  mov	ax,0FFFFh */
    AX = 0xFFFF;
L7D3C:
    /* 7D3C  xor	dx,dx */
    DX = (uint16_t)(DX ^ DX);
L7D3E:
    /* 7D3E  div	cx */
    if (asm_div16(CX) && (c = asm_divfault(0x0000, 0x7D3E, 2)) != 0) return c;
L7D40:
    /* 7D40  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7D42:
    /* 7D42  mov	cx,ax */
    CX = AX;
L7D44:
    /* 7D44  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7D46:
    /* 7D46  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7D48:
    /* 7D48  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7D4A:
    /* 7D4A  add	ax,cx */
    AX = (uint16_t)(AX + CX);
L7D4C:
    /* 7D4C  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L7D4E:
    /* 7D4E  shr	ax,1 */
    AX = (uint16_t)(AX >> 1);
L7D50:
    /* 7D50  mov	cx,ax */
    CX = AX;
L7D52: /* tinst_set_chans */
    /* 7D52  mov	ax,cx */
    AX = CX;
L7D54:
    /* 7D54  mov	bx,0 */
    BX = 0x0;
L7D57:
    /* 7D57  mov	dx,_TEXT */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7D5A:
    /* 7D5A  mov	cx,offset tick_chain_old_int8 */
    CX = 0x7E7A;
L7D5D:
    /* 7D5D  call	_tick_slot_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E62), 0x7D60)) != 0) return c;
L7D60:
    /* 7D60  mov	ax,32h */
    AX = 0x32;
L7D63:
    /* 7D63  mov	bx,1 */
    BX = 0x1;
L7D66:
    /* 7D66  mov	dx,_TEXT */
    DX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7D69:
    /* 7D69  mov	cx,offset tick_counters_tick */
    CX = 0x7E80;
L7D6C:
    /* 7D6C  call	_tick_slot_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E62), 0x7D6F)) != 0) return c;
L7D6F:
    /* 7D6F  push	es */
    push16(asm_es);
L7D70:
    /* 7D70  mov	ah,DOS_GET_VECTOR */
    AH = 0x35;
L7D72:
    /* 7D72  mov	al,INT_TIMER */
    AL = 0x8;
L7D74:
    /* 7D74  int	INT_DOS */
    asm_int(0x21);
L7D76:
    /* 7D76  mov	old_int8_off,bx */
    ww(pDS, 0x54D0, BX);
L7D7A:
    /* 7D7A  mov	bx,es */
    BX = asm_es;
L7D7C:
    /* 7D7C  mov	old_int8_seg,bx */
    ww(pDS, 0x54D2, BX);
L7D80:
    /* 7D80  pop	es */
    SET_ES(pop16());
L7D81:
    /* 7D81  mov	ax,1 */
    AX = 0x1;
L7D84:
    /* 7D84  mov	timer_installed,al */
    wb(pDS, 0x54D4, AL);
L7D87:
    /* 7D87  pushf */
    push16(asm_flags());
L7D88:
    /* 7D88  cli */
    ;
L7D89:
    /* 7D89  push	ds */
    push16(asm_ds);
L7D8A:
    /* 7D8A  mov	ax,_TEXT */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L7D8D:
    /* 7D8D  mov	ds,ax */
    SET_DS(AX);
L7D8F:
    /* 7D8F  mov	dx,offset _timer_int8 */
    DX = 0x7C02;
L7D92:
    /* 7D92  mov	ah,DOS_SET_VECTOR */
    AH = 0x25;
L7D94:
    /* 7D94  mov	al,INT_TIMER */
    AL = 0x8;
L7D96:
    /* 7D96  int	INT_DOS */
    asm_int(0x21);
L7D98:
    /* 7D98  pop	ds */
    SET_DS(pop16());
L7D99:
    /* 7D99  popf */
    asm_set_flags(pop16());
L7D9A:
    /* 7D9A  call	_pit_set_500hz */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DB2), 0x7D9D)) != 0) return c;
L7D9D:
    /* 7D9D  push	es */
    push16(asm_es);
L7D9E:
    /* 7D9E  mov	ax,350Fh */
    AX = 0x350F;
L7DA1:
    /* 7DA1  int	INT_DOS */
    asm_int(0x21);
L7DA3:
    /* 7DA3  mov	old_int0f_off,bx */
    ww(pDS, 0x54D8, BX);
L7DA7:
    /* 7DA7  mov	bx,es */
    BX = asm_es;
L7DA9:
    /* 7DA9  mov	old_int0f_seg,bx */
    ww(pDS, 0x54DA, BX);
L7DAD:
    /* 7DAD  pop	es */
    SET_ES(pop16());
L7DAE:
    /* 7DAE  mov	ax,1 */
    AX = 0x1;
L7DB1: /* tinst_done */
    /* 7DB1  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7DB2: /* _pit_set_500hz */
    /* 7DB2  mov	ax,PIT_DIV_500HZ */
    AX = 0x951;
L7DB5:
    /* 7DB5  call	_pit_set_divisor */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F9A), 0x7DB8)) != 0) return c;
L7DB8:
    /* 7DB8  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7DB9: /* _timer_remove */
    /* 7DB9  mov	al,timer_installed */
    AL = rb(pDS, 0x54D4);
L7DBC:
    /* 7DBC  xor	ah,ah */
    AH = (uint8_t)(AH ^ AH);
L7DBE:
    /* 7DBE  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L7DC0:
    /* 7DC0  je	short tremove_done */
    if (ZF) goto L7DE7;
L7DC2:
    /* 7DC2  push	ds */
    push16(asm_ds);
L7DC3:
    /* 7DC3  lds	dx,dword ptr old_int0f_off */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x54D8)), s_ = rw(pDS, (uint16_t)(0x54D8 + 2));
    DX = o_;
    SET_DS(s_); }
L7DC7:
    /* 7DC7  mov	ah,DOS_SET_VECTOR */
    AH = 0x25;
L7DC9:
    /* 7DC9  mov	al,INT_IRQ7 */
    AL = 0xF;
L7DCB:
    /* 7DCB  pop	ds */
    SET_DS(pop16());
L7DCC:
    /* 7DCC  mov	ax,pit_div_measured */
    AX = rw(pDS, 0x54D6);
L7DCF:
    /* 7DCF  call	_pit_set_divisor */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F9A), 0x7DD2)) != 0) return c;
L7DD2:
    /* 7DD2  push	ds */
    push16(asm_ds);
L7DD3:
    /* 7DD3  lds	dx,dword ptr old_int8_off */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x54D0)), s_ = rw(pDS, (uint16_t)(0x54D0 + 2));
    DX = o_;
    SET_DS(s_); }
L7DD7:
    /* 7DD7  mov	ah,DOS_SET_VECTOR */
    AH = 0x25;
L7DD9:
    /* 7DD9  mov	al,INT_TIMER */
    AL = 0x8;
L7DDB:
    /* 7DDB  int	INT_DOS */
    asm_int(0x21);
L7DDD:
    /* 7DDD  pop	ds */
    SET_DS(pop16());
L7DDE:
    /* 7DDE  mov	ax,0 */
    AX = 0x0;
L7DE1:
    /* 7DE1  mov	timer_installed,al */
    wb(pDS, 0x54D4, AL);
L7DE4:
    /* 7DE4  mov	ax,1 */
    AX = 0x1;
L7DE7: /* tremove_done */
    /* 7DE7  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _timer_chan_start */
L7DE8: /* _timer_chan_start */
    /* 7DE8  push	bp */
    push16(BP);
L7DE9:
    /* 7DE9  mov	bp,sp */
    BP = SP;
L7DEB:
    /* 7DEB  mov	bx,[bp+a_channel] */
    BX = rw(pSS, BP + 0x4);
L7DEE:
    /* 7DEE  mov	ax,[bp+a_rate] */
    AX = rw(pSS, BP + 0x6);
L7DF1:
    /* 7DF1  push	ds */
    push16(asm_ds);
L7DF2:
    /* 7DF2  lds	cx,[bp+a_handler] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    CX = o_;
    SET_DS(s_); }
L7DF5:
    /* 7DF5  mov	dx,ds */
    DX = asm_ds;
L7DF7:
    /* 7DF7  pop	ds */
    SET_DS(pop16());
L7DF8:
    /* 7DF8  pop	bp */
    BP = pop16();
L7DF9: /* _tick_chan_start */
    /* 7DF9  and	bx,bx */
    BX = logic16((uint16_t)(BX & BX));
L7DFB:
    /* 7DFB  js	short chstart_done */
    if (SF) goto L7E15;
L7DFD:
    /* 7DFD  cmp	bx,4 */
    sub16(BX, 0x4, 0);
L7E00:
    /* 7E00  jge	short chstart_done */
    if (SF == OF) goto L7E15;
L7E02:
    /* 7E02  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7E05:
    /* 7E05  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7E07:
    /* 7E07  js	short chstart_done */
    if (SF) goto L7E15;
L7E09:
    /* 7E09  cmp	ax,TICK_BASE_HZ */
    sub16(AX, 0x1F4, 0);
L7E0C:
    /* 7E0C  jge	short chstart_done */
    if (SF == OF) goto L7E15;
L7E0E:
    /* 7E0E  call	_tick_slot_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E62), 0x7E11)) != 0) return c;
L7E11:
    /* 7E11  mov	ax,1 */
    AX = 0x1;
L7E14:
    /* 7E14  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7E15: /* chstart_done */
    /* 7E15  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7E17:
    /* 7E17  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _timer_chan_stop */
L7E18: /* _timer_chan_stop */
    /* 7E18  push	bp */
    push16(BP);
L7E19:
    /* 7E19  mov	bp,sp */
    BP = SP;
L7E1B:
    /* 7E1B  mov	ax,[bp+a_channel] */
    AX = rw(pSS, BP + 0x4);
L7E1E:
    /* 7E1E  pop	bp */
    BP = pop16();
L7E1F: /* _tick_chan_stop */
    /* 7E1F  mov	bx,ax */
    BX = AX;
L7E21:
    /* 7E21  and	bx,bx */
    BX = logic16((uint16_t)(BX & BX));
L7E23:
    /* 7E23  js	short chstop_done */
    if (SF) goto L7E3A;
L7E25:
    /* 7E25  cmp	bx,4 */
    sub16(BX, 0x4, 0);
L7E28:
    /* 7E28  jge	short chstop_done */
    if (SF == OF) goto L7E3A;
L7E2A:
    /* 7E2A  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7E2D:
    /* 7E2D  xor	ax,ax */
    AX = (uint16_t)(AX ^ AX);
L7E2F:
    /* 7E2F  mov	cx,ax */
    CX = AX;
L7E31:
    /* 7E31  mov	dx,ax */
    DX = AX;
L7E33:
    /* 7E33  call	_tick_slot_set */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7E62), 0x7E36)) != 0) return c;
L7E36:
    /* 7E36  mov	ax,1 */
    AX = 0x1;
L7E39:
    /* 7E39  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7E3A: /* chstop_done */
    /* 7E3A  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7E3C:
    /* 7E3C  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _timer_chan_rate */
L7E3D: /* _timer_chan_rate */
    /* 7E3D  push	bp */
    push16(BP);
L7E3E:
    /* 7E3E  mov	bp,sp */
    BP = SP;
L7E40:
    /* 7E40  mov	ax,[bp+a_channel] */
    AX = rw(pSS, BP + 0x4);
L7E43:
    /* 7E43  pop	bp */
    BP = pop16();
L7E44:
    /* 7E44  mov	bx,ax */
    BX = AX;
L7E46:
    /* 7E46  and	bx,bx */
    BX = logic16((uint16_t)(BX & BX));
L7E48:
    /* 7E48  js	short chrate_done */
    if (SF) goto L7E5F;
L7E4A:
    /* 7E4A  cmp	bx,4 */
    sub16(BX, 0x4, 0);
L7E4D:
    /* 7E4D  jge	short chrate_done */
    if (SF == OF) goto L7E5F;
L7E4F:
    /* 7E4F  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7E52:
    /* 7E52  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E54:
    /* 7E54  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E56:
    /* 7E56  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E58:
    /* 7E58  add	bx,offset DGROUP:_tick_channels */
    BX = add16(BX, 0x549C, 0);
L7E5C:
    /* 7E5C  mov	ax,[bx] */
    AX = rw(pDS, BX);
L7E5E:
    /* 7E5E  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7E5F: /* chrate_done */
    /* 7E5F  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7E61:
    /* 7E61  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7E62: /* _tick_slot_set */
    /* 7E62  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E64:
    /* 7E64  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E66:
    /* 7E66  add	bx,bx */
    BX = (uint16_t)(BX + BX);
L7E68:
    /* 7E68  add	bx,offset DGROUP:_tick_channels */
    BX = (uint16_t)(BX + 0x549C);
L7E6C:
    /* 7E6C  mov	[bx+TICKCH_RATE],ax */
    ww(pDS, BX, AX);
L7E6E:
    /* 7E6E  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7E70:
    /* 7E70  mov	[bx+TICKCH_ACCUM],ax */
    ww(pDS, BX + 0x2, AX);
L7E73:
    /* 7E73  mov	[bx+TICKCH_HANDLER_OFF],cx */
    ww(pDS, BX + 0x6, CX);
L7E76:
    /* 7E76  mov	[bx+TICKCH_HANDLER_SEG],dx */
    ww(pDS, BX + 0x4, DX);
L7E79:
    /* 7E79  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* Channel 0 handler: chain to the old int 8. */
L7E7A: /* tick_chain_old_int8 */
    /* 7E7A  pushf */
    push16(asm_flags());
L7E7B:
    /* 7E7B  call	dword ptr old_int8_off */
    { uint16_t o_ = rw(pDS, (uint16_t)(0x54D0)), s_ = rw(pDS, (uint16_t)(0x54D0 + 2));
      if ((c = asm_callf(ASM_JMP((uint16_t)(s_ - PORT_LOAD_SEG), o_), 0x0000 + PORT_LOAD_SEG, 0x7E7F)) != 0) return c; }
L7E7F:
    /* 7E7F  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;

    /* Channel 1 handler: bump the 16 counters and run the timeout slots. */
L7E80: /* tick_counters_tick */
    /* 7E80  mov	bx,offset DGROUP:_tick_counters */
    BX = 0x54F6;
L7E83:
    /* 7E83  mov	cx,10h */
    CX = 0x10;
L7E86: /* ctick_counter_next */
    /* 7E86  inc	word ptr [bx] */
    ww(pDS, BX, (uint16_t)(rw(pDS, BX) + 1));
L7E88:
    /* 7E88  add	bx,2 */
    BX = (uint16_t)(BX + 0x2);
L7E8B:
    /* 7E8B  loop	ctick_counter_next */
    if (--CX) goto L7E86;
L7E8D:
    /* 7E8D  mov	cx,4 */
    CX = 0x4;
L7E90:
    /* 7E90  mov	bx,offset DGROUP:_timeout_slots */
    BX = 0x5516;
L7E93: /* ctick_timeout_loop */
    /* 7E93  mov	ax,[bx+TMO_COUNT] */
    AX = rw(pDS, BX);
L7E95:
    /* 7E95  cmp	ax,0FFFFh */
    sub16(AX, 0xFFFF, 0);
L7E98:
    /* 7E98  je	short ctick_timeout_next */
    if (ZF) goto L7EA1;
L7E9A:
    /* 7E9A  inc	word ptr [bx+TMO_COUNT] */
    ww(pDS, BX, (uint16_t)(rw(pDS, BX) + 1));
L7E9C:
    /* 7E9C  cmp	ax,[bx+TMO_LIMIT] */
    sub16(AX, rw(pDS, BX + 0x2), 0);
L7E9F:
    /* 7E9F  jge	short ctick_timeout_fire */
    if (SF == OF) goto L7EA7;
L7EA1: /* ctick_timeout_next */
    /* 7EA1  add	bx,size TMOSLOT */
    BX = add16(BX, 0x8, 0);
L7EA4:
    /* 7EA4  loop	ctick_timeout_loop */
    if (--CX) goto L7E93;
L7EA6:
    /* 7EA6  retf */
    SP = (uint16_t)(SP + 4); return ASM_RETF;
L7EA7: /* ctick_timeout_fire */
    /* 7EA7  mov	ax,0FFFFh */
    AX = 0xFFFF;
L7EAA:
    /* 7EAA  mov	[bx+TMO_COUNT],ax */
    ww(pDS, BX, AX);
L7EAC:
    /* 7EAC  push	cx */
    push16(CX);
L7EAD:
    /* 7EAD  push	bx */
    push16(BX);
L7EAE:
    /* 7EAE  call	dword ptr [bx+TMO_HANDLER] */
    { uint16_t o_ = rw(pDS, (uint16_t)(BX + 0x4)), s_ = rw(pDS, (uint16_t)(BX + 0x4 + 2));
      if ((c = asm_callf(ASM_JMP((uint16_t)(s_ - PORT_LOAD_SEG), o_), 0x0000 + PORT_LOAD_SEG, 0x7EB1)) != 0) return c; }
L7EB1:
    /* 7EB1  pop	bx */
    BX = pop16();
L7EB2:
    /* 7EB2  pop	cx */
    CX = pop16();
L7EB3:
    /* 7EB3  jmp	ctick_timeout_next */
    goto L7EA1;

    /* stack arguments of _tick_counter_set */
L7EB5: /* _tick_counter_set */
    /* 7EB5  push	bp */
    push16(BP);
L7EB6:
    /* 7EB6  mov	bp,sp */
    BP = SP;
L7EB8:
    /* 7EB8  mov	ax,[bp+a_counter] */
    AX = rw(pSS, BP + 0x4);
L7EBB:
    /* 7EBB  mov	cx,[bp+a_value] */
    CX = rw(pSS, BP + 0x6);
L7EBE:
    /* 7EBE  pop	bp */
    BP = pop16();
L7EBF:
    /* 7EBF  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7EC1:
    /* 7EC1  js	short cset_done */
    if (SF) goto L7EDB;
L7EC3:
    /* 7EC3  cmp	ax,0Eh */
    sub16(AX, 0xE, 0);
L7EC6:
    /* 7EC6  jge	short cset_done */
    if (SF == OF) goto L7EDB;
L7EC8:
    /* 7EC8  add	ax,2 */
    AX = (uint16_t)(AX + 0x2);
L7ECB:
    /* 7ECB  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7ECD:
    /* 7ECD  mov	bx,offset DGROUP:_tick_counters */
    BX = 0x54F6;
L7ED0:
    /* 7ED0  add	bx,ax */
    BX = add16(BX, AX, 0);
L7ED2:
    /* 7ED2  mov	ax,[bp+a_value] */
    AX = rw(pSS, BP + 0x6);
L7ED5:
    /* 7ED5  mov	[bx],cx */
    ww(pDS, BX, CX);
L7ED7:
    /* 7ED7  mov	ax,1 */
    AX = 0x1;
L7EDA:
    /* 7EDA  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7EDB: /* cset_done */
    /* 7EDB  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7EDD:
    /* 7EDD  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _tick_counter_get */
L7EDE: /* _tick_counter_get */
    /* 7EDE  push	bp */
    push16(BP);
L7EDF:
    /* 7EDF  mov	bp,sp */
    BP = SP;
L7EE1:
    /* 7EE1  mov	ax,[bp+a_counter] */
    AX = rw(pSS, BP + 0x4);
L7EE4:
    /* 7EE4  pop	bp */
    BP = pop16();
L7EE5:
    /* 7EE5  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7EE7:
    /* 7EE7  js	short cget_done */
    if (SF) goto L7EFB;
L7EE9:
    /* 7EE9  cmp	ax,0Eh */
    sub16(AX, 0xE, 0);
L7EEC:
    /* 7EEC  jge	short cget_done */
    if (SF == OF) goto L7EFB;
L7EEE:
    /* 7EEE  add	ax,2 */
    AX = (uint16_t)(AX + 0x2);
L7EF1:
    /* 7EF1  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7EF3:
    /* 7EF3  mov	bx,offset DGROUP:_tick_counters */
    BX = 0x54F6;
L7EF6:
    /* 7EF6  add	bx,ax */
    BX = add16(BX, AX, 0);
L7EF8:
    /* 7EF8  mov	ax,[bx] */
    AX = rw(pDS, BX);
L7EFA:
    /* 7EFA  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7EFB: /* cget_done */
    /* 7EFB  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7EFD:
    /* 7EFD  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _tick_sync */
L7EFE: /* _tick_sync */
    /* 7EFE  push	bp */
    push16(BP);
L7EFF:
    /* 7EFF  mov	bp,sp */
    BP = SP;
L7F01:
    /* 7F01  mov	ax,[bp+a_ticks] */
    AX = rw(pSS, BP + 0x4);
L7F04:
    /* 7F04  pop	bp */
    BP = pop16();
L7F05: /* tsync_wait */
    /* 7F05  mov	bx,_tick_counters */
    BX = rw(pDS, 0x54F6);
L7F09:
    /* 7F09  cmp	ax,bx */
    sub16(AX, BX, 0);
L7F0B:
    /* 7F0B  jae	tsync_wait */
    if (!CF) goto L7F05;
L7F0D:
    /* 7F0D  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7F0F:
    /* 7F0F  mov	_tick_counters,ax */
    ww(pDS, 0x54F6, AX);
L7F12:
    /* 7F12  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7F13:
    /* 7F13  mov	ax,_tick_counters */
    AX = rw(pDS, 0x54F6);
L7F16:
    /* 7F16  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _tick_delay */
L7F17: /* _tick_delay */
    /* 7F17  push	bp */
    push16(BP);
L7F18:
    /* 7F18  mov	bp,sp */
    BP = SP;
L7F1A:
    /* 7F1A  mov	ax,[bp+a_ticks] */
    AX = rw(pSS, BP + 0x4);
L7F1D:
    /* 7F1D  pop	bp */
    BP = pop16();
L7F1E:
    /* 7F1E  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L7F20:
    /* 7F20  mov	tick_counter_1,bx */
    ww(pDS, 0x54F8, BX);
L7F24: /* tdelay_wait */
    /* 7F24  cmp	ax,tick_counter_1 */
    sub16(AX, rw(pDS, 0x54F8), 0);
L7F28:
    /* 7F28  jg	tdelay_wait */
    if (!ZF && SF == OF) goto L7F24;
L7F2A:
    /* 7F2A  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _timeout_set */
L7F2B: /* _timeout_set */
    /* 7F2B  push	bp */
    push16(BP);
L7F2C:
    /* 7F2C  mov	bp,sp */
    BP = SP;
L7F2E:
    /* 7F2E  mov	bx,offset DGROUP:_timeout_slots */
    BX = 0x5516;
L7F31:
    /* 7F31  mov	ax,[bp+a_slot] */
    AX = rw(pSS, BP + 0x4);
L7F34:
    /* 7F34  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7F36:
    /* 7F36  js	short tmo_set_fail */
    if (SF) goto L7F61;
L7F38:
    /* 7F38  cmp	ax,4 */
    sub16(AX, 0x4, 0);
L7F3B:
    /* 7F3B  jge	short tmo_set_fail */
    if (SF == OF) goto L7F61;
L7F3D:
    /* 7F3D  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F3F:
    /* 7F3F  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F41:
    /* 7F41  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F43:
    /* 7F43  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L7F45:
    /* 7F45  mov	ax,[bp+a_limit] */
    AX = rw(pSS, BP + 0x6);
L7F48:
    /* 7F48  mov	[bx+TMO_LIMIT],ax */
    ww(pDS, BX + 0x2, AX);
L7F4B:
    /* 7F4B  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7F4D:
    /* 7F4D  mov	[bx+TMO_COUNT],ax */
    ww(pDS, BX, AX);
L7F4F:
    /* 7F4F  push	es */
    push16(asm_es);
L7F50:
    /* 7F50  les	ax,[bp+a_handler] */
    { uint16_t o_ = rw(pSS, (uint16_t)(BP + 0x8)), s_ = rw(pSS, (uint16_t)(BP + 0x8 + 2));
    AX = o_;
    SET_ES(s_); }
L7F53:
    /* 7F53  mov	word ptr [bx+TMO_HANDLER],ax */
    ww(pDS, BX + 0x4, AX);
L7F56:
    /* 7F56  mov	ax,es */
    AX = asm_es;
L7F58:
    /* 7F58  mov	word ptr [bx+TMO_HANDLER+2],ax */
    ww(pDS, BX + 0x6, AX);
L7F5B:
    /* 7F5B  pop	es */
    SET_ES(pop16());
L7F5C:
    /* 7F5C  mov	ax,1 */
    AX = 0x1;
L7F5F:
    /* 7F5F  pop	bp */
    BP = pop16();
L7F60:
    /* 7F60  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7F61: /* tmo_set_fail */
    /* 7F61  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7F63:
    /* 7F63  pop	bp */
    BP = pop16();
L7F64:
    /* 7F64  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* stack arguments of _timeout_cancel */
L7F65: /* _timeout_cancel */
    /* 7F65  push	bp */
    push16(BP);
L7F66:
    /* 7F66  mov	bp,sp */
    BP = SP;
L7F68:
    /* 7F68  mov	bx,offset DGROUP:_timeout_slots */
    BX = 0x5516;
L7F6B:
    /* 7F6B  mov	ax,[bp+a_slot] */
    AX = rw(pSS, BP + 0x4);
L7F6E:
    /* 7F6E  and	ax,ax */
    AX = logic16((uint16_t)(AX & AX));
L7F70:
    /* 7F70  js	short tmo_cancel_fail */
    if (SF) goto L7F8C;
L7F72:
    /* 7F72  cmp	ax,4 */
    sub16(AX, 0x4, 0);
L7F75:
    /* 7F75  jge	short tmo_cancel_fail */
    if (SF == OF) goto L7F8C;
L7F77:
    /* 7F77  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F79:
    /* 7F79  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F7B:
    /* 7F7B  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L7F7D:
    /* 7F7D  add	bx,ax */
    BX = add16(BX, AX, 0);
L7F7F:
    /* 7F7F  mov	ax,0FFFFh */
    AX = 0xFFFF;
L7F82:
    /* 7F82  mov	[bx+TMO_LIMIT],ax */
    ww(pDS, BX + 0x2, AX);
L7F85:
    /* 7F85  mov	[bx+TMO_COUNT],ax */
    ww(pDS, BX, AX);
L7F87:
    /* 7F87  mov	ax,1 */
    AX = 0x1;
L7F8A:
    /* 7F8A  pop	bp */
    BP = pop16();
L7F8B:
    /* 7F8B  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7F8C: /* tmo_cancel_fail */
    /* 7F8C  xor	ax,ax */
    AX = logic16((uint16_t)(AX ^ AX));
L7F8E:
    /* 7F8E  pop	bp */
    BP = pop16();
L7F8F:
    /* 7F8F  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7F90: /* _pit_io_delay */
    /* 7F90  call	_pit_io_delay_2 */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F93), 0x7F93)) != 0) return c;
L7F93: /* _pit_io_delay_2 */
    /* 7F93  call	_pit_io_delay_3 */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F96), 0x7F96)) != 0) return c;
L7F96: /* _pit_io_delay_3 */
    /* 7F96  call	_pit_io_delay_ret */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F99), 0x7F99)) != 0) return c;
L7F99: /* _pit_io_delay_ret */
    /* 7F99  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7F9A: /* _pit_set_divisor */
    /* 7F9A  push	ax */
    push16(AX);
L7F9B:
    /* 7F9B  mov	al,PIT_CMD_CH0_SQUARE */
    AL = 0x36;
L7F9D:
    /* 7F9D  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L7F9F:
    /* 7F9F  call	_pit_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F90), 0x7FA2)) != 0) return c;
L7FA2:
    /* 7FA2  pop	ax */
    AX = pop16();
L7FA3:
    /* 7FA3  out	PORT_PIT_CH0,al */
    asm_out8(0x40, AL);
L7FA5:
    /* 7FA5  call	_pit_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F90), 0x7FA8)) != 0) return c;
L7FA8:
    /* 7FA8  mov	al,ah */
    AL = AH;
L7FAA:
    /* 7FAA  out	PORT_PIT_CH0,al */
    asm_out8(0x40, AL);
L7FAC:
    /* 7FAC  call	_pit_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F90), 0x7FAF)) != 0) return c;
L7FAF:
    /* 7FAF  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7FB0: /* _pit_measure */
    /* 7FB0  push	bx */
    push16(BX);
L7FB1:
    /* 7FB1  push	cx */
    push16(CX);
L7FB2:
    /* 7FB2  mov	cx,19h */
    CX = 0x19;
L7FB5:
    /* 7FB5  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L7FB7:
    /* 7FB7  mov	al,PIT_CMD_CH0_LATCH */
    AL = 0x6;
L7FB9:
    /* 7FB9  out	PORT_PIT_CMD,al */
    asm_out8(0x43, AL);
L7FBB:
    /* 7FBB  call	_pit_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F90), 0x7FBE)) != 0) return c;
L7FBE: /* pitm_read */
    /* 7FBE  cli */
    ;
L7FBF:
    /* 7FBF  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L7FC1:
    /* 7FC1  mov	ah,al */
    AH = AL;
L7FC3:
    /* 7FC3  call	_pit_io_delay */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F90), 0x7FC6)) != 0) return c;
L7FC6:
    /* 7FC6  in	al,PORT_PIT_CH0 */
    AL = asm_in8(0x40);
L7FC8:
    /* 7FC8  sti */
    ;
L7FC9:
    /* 7FC9  cmp	al,bh */
    sub8(AL, BH, 0);
L7FCB:
    /* 7FCB  jb	pitm_read */
    if (CF) goto L7FBE;
L7FCD:
    /* 7FCD  jne	short pitm_keep_high */
    if (!ZF) goto L7FD3;
L7FCF:
    /* 7FCF  cmp	bl,ah */
    sub8(BL, AH, 0);
L7FD1:
    /* 7FD1  jae	short pitm_next */
    if (!CF) goto L7FD5;
L7FD3: /* pitm_keep_high */
    /* 7FD3  mov	bl,ah */
    BL = AH;
L7FD5: /* pitm_next */
    /* 7FD5  mov	bh,al */
    BH = AL;
L7FD7:
    /* 7FD7  loop	pitm_read */
    if (--CX) goto L7FBE;
L7FD9:
    /* 7FD9  mov	ax,bx */
    AX = BX;
L7FDB:
    /* 7FDB  pop	cx */
    CX = pop16();
L7FDC:
    /* 7FDC  pop	bx */
    BX = pop16();
L7FDD:
    /* 7FDD  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7FDE: /* _timer_int8_replace */
    /* 7FDE  push	bp */
    push16(BP);
L7FDF:
    /* 7FDF  mov	bp,sp */
    BP = SP;
L7FE1:
    /* 7FE1  mov	ax,[bp+4] */
    AX = rw(pSS, BP + 0x4);
L7FE4:
    /* 7FE4  mov	dx,[bp+8] */
    DX = rw(pSS, BP + 0x8);
L7FE7:
    /* 7FE7  mov	cx,[bp+6] */
    CX = rw(pSS, BP + 0x6);
L7FEA:
    /* 7FEA  call	_tick_int8_replace */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7FEF), 0x7FED)) != 0) return c;
L7FED:
    /* 7FED  pop	bp */
    BP = pop16();
L7FEE:
    /* 7FEE  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L7FEF: /* _tick_int8_replace */
    /* 7FEF  push	es */
    push16(asm_es);
L7FF0:
    /* 7FF0  push	ds */
    push16(asm_ds);
L7FF1:
    /* 7FF1  push	ax */
    push16(AX);
L7FF2:
    /* 7FF2  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L7FF5:
    /* 7FF5  mov	ds,ax */
    SET_DS(AX);
L7FF7:
    /* 7FF7  mov	al,timer_installed */
    AL = rb(pDS, 0x54D4);
L7FFA:
    /* 7FFA  and	al,al */
    AL = logic8((uint8_t)(AL & AL));
L7FFC:
    /* 7FFC  pop	ax */
    AX = pop16();
L7FFD:
    /* 7FFD  je	short int8rep_done */
    if (ZF) goto L8045;
L7FFF:
    /* 7FFF  pushf */
    push16(asm_flags());
L8000:
    /* 8000  cli */
    ;
L8001:
    /* 8001  push	ax */
    push16(AX);
L8002:
    /* 8002  push	ds */
    push16(asm_ds);
L8003:
    /* 8003  mov	ds,dx */
    SET_DS(DX);
L8005:
    /* 8005  mov	dx,cx */
    DX = CX;
L8007:
    /* 8007  mov	ah,DOS_SET_VECTOR */
    AH = 0x25;
L8009:
    /* 8009  mov	al,INT_TIMER */
    AL = 0x8;
L800B:
    /* 800B  int	INT_DOS */
    asm_int(0x21);
L800D:
    /* 800D  pop	ds */
    SET_DS(pop16());
L800E:
    /* 800E  mov	ax,350Fh */
    AX = 0x350F;
L8011:
    /* 8011  int	INT_DOS */
    asm_int(0x21);
L8013:
    /* 8013  mov	old_int0f_off,bx */
    ww(pDS, 0x54D8, BX);
L8017:
    /* 8017  mov	bx,es */
    BX = asm_es;
L8019:
    /* 8019  mov	old_int0f_seg,bx */
    ww(pDS, 0x54DA, BX);
L801D:
    /* 801D  push	ds */
    push16(asm_ds);
L801E:
    /* 801E  mov	ax,_TEXT */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L8021:
    /* 8021  mov	ds,ax */
    SET_DS(AX);
L8023:
    /* 8023  mov	dx,offset int0f_handler */
    DX = 0x8086;
L8026:
    /* 8026  mov	ah,DOS_SET_VECTOR */
    AH = 0x25;
L8028:
    /* 8028  mov	al,INT_IRQ7 */
    AL = 0xF;
L802A:
    /* 802A  int	INT_DOS */
    asm_int(0x21);
L802C:
    /* 802C  pop	ds */
    SET_DS(pop16());
L802D:
    /* 802D  pop	ax */
    AX = pop16();
L802E:
    /* 802E  mov	bx,offset DGROUP:pit_div_by_rate */
    BX = 0x54DE;
L8031:
    /* 8031  add	ax,ax */
    AX = (uint16_t)(AX + AX);
L8033:
    /* 8033  add	bx,ax */
    BX = (uint16_t)(BX + AX);
L8035:
    /* 8035  push	ds */
    push16(asm_ds);
L8036:
    /* 8036  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8039:
    /* 8039  mov	ds,ax */
    SET_DS(AX);
L803B:
    /* 803B  mov	ax,[bx] */
    AX = rw(pDS, BX);
L803D:
    /* 803D  pop	ds */
    SET_DS(pop16());
L803E:
    /* 803E  mov	pit_div_in_use,ax */
    ww(pDS, 0x54DC, AX);
L8041:
    /* 8041  call	_pit_set_divisor */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7F9A), 0x8044)) != 0) return c;
L8044:
    /* 8044  popf */
    asm_set_flags(pop16());
L8045: /* int8rep_done */
    /* 8045  pop	ds */
    SET_DS(pop16());
L8046:
    /* 8046  pop	es */
    SET_ES(pop16());
L8047:
    /* 8047  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;
L8048:
    /* 8048  pushf */
    push16(asm_flags());
L8049:
    /* 8049  cli */
    ;
L804A:
    /* 804A  push	ds */
    push16(asm_ds);
L804B:
    /* 804B  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L804E:
    /* 804E  mov	ds,ax */
    SET_DS(AX);
L8050:
    /* 8050  call	_pit_set_500hz */
    if ((c = asm_call(ASM_JMP(0x0000, 0x7DB2), 0x8053)) != 0) return c;
L8053:
    /* 8053  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L8055:
    /* 8055  mov	ds,bx */
    SET_DS(BX);
L8057:
    /* 8057  mov	ax,_TEXT */
    AX = (uint16_t)(0x0000 + PORT_LOAD_SEG);
L805A:
    /* 805A  mov	[bx+IVT_INT08_SEG],ax */
    ww(pDS, BX + 0x22, AX);
L805D:
    /* 805D  mov	ax,offset _timer_int8 */
    AX = 0x7C02;
L8060:
    /* 8060  mov	[bx+IVT_INT08_OFF],ax */
    ww(pDS, BX + 0x20, AX);
L8063:
    /* 8063  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8066:
    /* 8066  mov	ds,ax */
    SET_DS(AX);
L8068:
    /* 8068  mov	ax,old_int0f_off */
    AX = rw(pDS, 0x54D8);
L806B:
    /* 806B  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L806D:
    /* 806D  mov	ds,bx */
    SET_DS(BX);
L806F:
    /* 806F  mov	[bx+IVT_INT0F_OFF],ax */
    ww(pDS, BX + 0x3C, AX);
L8072:
    /* 8072  mov	ax,DGROUP */
    AX = (uint16_t)(0x103B + PORT_LOAD_SEG);
L8075:
    /* 8075  mov	ds,ax */
    SET_DS(AX);
L8077:
    /* 8077  mov	ax,old_int0f_seg */
    AX = rw(pDS, 0x54DA);
L807A:
    /* 807A  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L807C:
    /* 807C  mov	ds,bx */
    SET_DS(BX);
L807E:
    /* 807E  mov	[bx+IVT_INT0F_SEG],ax */
    ww(pDS, BX + 0x3E, AX);
L8081:
    /* 8081  xor	bx,bx */
    BX = (uint16_t)(BX ^ BX);
L8083:
    /* 8083  pop	ds */
    SET_DS(pop16());
L8084:
    /* 8084  popf */
    asm_set_flags(pop16());
L8085:
    /* 8085  ret */
    SP = (uint16_t)(SP + 2); return ASM_RET;

    /* int 0Fh handler: EOI only. */
L8086: /* int0f_handler */
    /* 8086  push	ax */
    push16(AX);
L8087:
    /* 8087  mov	al,PIC_EOI */
    AL = 0x20;
L8089:
    /* 8089  out	PORT_PIC_CMD,al */
    asm_out8(0x20, AL);
L808B:
    /* 808B  pop	ax */
    AX = pop16();
L808C:
    /* 808C  iret */
    SP = (uint16_t)(SP + 4); asm_set_flags(pop16()); return ASM_IRET;
}
