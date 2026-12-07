/* modtab.c: replaces nothing. The translated modules (tools/asm2c.py writes this file and
   them): the code segment, the range of offsets and the function of each. */
#include "x86/asmrt.h"

uint32_t asm_mod_FARSTUBS(uint16_t entry);
uint32_t asm_mod_SNDMENU(uint16_t entry);
uint32_t asm_mod_GFXSTUBS(uint16_t entry);
uint32_t asm_mod_JOYKEY(uint16_t entry);
uint32_t asm_mod_GFXRECT(uint16_t entry);
uint32_t asm_mod_GFXMODE(uint16_t entry);
uint32_t asm_mod_GFXTEXT(uint16_t entry);
uint32_t asm_mod_UNPACK(uint16_t entry);
uint32_t asm_mod_HUGEPTR(uint16_t entry);

const struct asm_module asm_modules[] = {
    { 0x0000, 0x97A4, 0x986A, asm_mod_FARSTUBS, "FARSTUBS.ASM" },
    { 0x102C, 0x0000, 0x0099, asm_mod_SNDMENU, "SNDMENU.ASM" },
    { 0x0000, 0x7B4A, 0x7C02, asm_mod_GFXSTUBS, "GFXSTUBS.ASM" },
    { 0x0000, 0x7532, 0x7B49, asm_mod_JOYKEY, "JOYKEY.ASM" },
    { 0x0AB9, 0x0000, 0x01B1, asm_mod_GFXRECT, "GFXRECT.ASM" },
    { 0x0AB9, 0x01C0, 0x06E1, asm_mod_GFXMODE, "GFXMODE.ASM" },
    { 0x0AB9, 0x12B0, 0x16E3, asm_mod_GFXTEXT, "GFXTEXT.ASM" },
    { 0x0C28, 0x0000, 0x0AD0, asm_mod_UNPACK, "UNPACK.ASM" },
    { 0x0CDA, 0x0000, 0x00A9, asm_mod_HUGEPTR, "HUGEPTR.ASM" },
};
const int asm_nmodules = 9;

/* the ranges of the modules that are hand-written C (asm2c.py's HANDWRITTEN) */
const struct asm_hand asm_hand_ranges[] = {
    { 0x0000, 0x798A, 0x7AB4, "sys/input.c: kb_install, kb_remove (and the handler, port_key)" },
    { 0, 0, 0, 0 }
};
const int asm_nhand_ranges = 1;
/* the places in them the translated code calls or jumps to: each needs its C (checked at start-up) */
const struct asm_hand_call asm_hand_calls[] = {
    { 0, 0 }
};
const int asm_nhand_calls = 0;
