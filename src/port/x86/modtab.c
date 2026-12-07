/* modtab.c: replaces nothing. The translated modules (tools/asm2c.py writes this file and
   them): the code segment, the range of offsets and the function of each. */
#include "x86/asmrt.h"

uint32_t asm_mod_VSYNC(uint16_t entry);
uint32_t asm_mod_BLITSTUB(uint16_t entry);
uint32_t asm_mod_GFXBLTMM(uint16_t entry);
uint32_t asm_mod_GFXBLTMP(uint16_t entry);
uint32_t asm_mod_GFXBLTPM(uint16_t entry);
uint32_t asm_mod_GFXBLTPP(uint16_t entry);
uint32_t asm_mod_SPRITES(uint16_t entry);
uint32_t asm_mod_FARSTUBS(uint16_t entry);
uint32_t asm_mod_SNDMENU(uint16_t entry);
uint32_t asm_mod_GFXSTUBS(uint16_t entry);
uint32_t asm_mod_JOYKEY(uint16_t entry);
uint32_t asm_mod_GFXRECT(uint16_t entry);
uint32_t asm_mod_GFXMODE(uint16_t entry);
uint32_t asm_mod_GFXTEXT(uint16_t entry);
uint32_t asm_mod_UNPACK(uint16_t entry);
uint32_t asm_mod_HUGEPTR(uint16_t entry);
uint32_t asm_mod_TIMER(uint16_t entry);
uint32_t asm_mod_SPEAKER(uint16_t entry);
uint32_t asm_mod_MUSIC(uint16_t entry);

const struct asm_module asm_modules[] = {
    { 0x1036, 0x0000, 0x0033, asm_mod_VSYNC, "VSYNC.ASM" },
    { 0x0000, 0x93B8, 0x9434, asm_mod_BLITSTUB, "BLITSTUB.ASM" },
    { 0x0AB9, 0x07F0, 0x0A9C, asm_mod_GFXBLTMM, "GFXBLTMM.ASM" },
    { 0x0AB9, 0x0AA0, 0x0DA8, asm_mod_GFXBLTMP, "GFXBLTMP.ASM" },
    { 0x0AB9, 0x0DB0, 0x1058, asm_mod_GFXBLTPM, "GFXBLTPM.ASM" },
    { 0x0AB9, 0x1060, 0x12A7, asm_mod_GFXBLTPP, "GFXBLTPP.ASM" },
    { 0x0CEC, 0x0000, 0x320E, asm_mod_SPRITES, "SPRITES.ASM" },
    { 0x0000, 0x97A4, 0x986A, asm_mod_FARSTUBS, "FARSTUBS.ASM" },
    { 0x102C, 0x0000, 0x0099, asm_mod_SNDMENU, "SNDMENU.ASM" },
    { 0x0000, 0x7B4A, 0x7C02, asm_mod_GFXSTUBS, "GFXSTUBS.ASM" },
    { 0x0000, 0x7532, 0x7B49, asm_mod_JOYKEY, "JOYKEY.ASM" },
    { 0x0AB9, 0x0000, 0x01B1, asm_mod_GFXRECT, "GFXRECT.ASM" },
    { 0x0AB9, 0x01C0, 0x06E1, asm_mod_GFXMODE, "GFXMODE.ASM" },
    { 0x0AB9, 0x12B0, 0x16E3, asm_mod_GFXTEXT, "GFXTEXT.ASM" },
    { 0x0C28, 0x0000, 0x0AD0, asm_mod_UNPACK, "UNPACK.ASM" },
    { 0x0CDA, 0x0000, 0x00A9, asm_mod_HUGEPTR, "HUGEPTR.ASM" },
    { 0x0000, 0x7C02, 0x808D, asm_mod_TIMER, "TIMER.ASM" },
    { 0x0000, 0x9434, 0x9788, asm_mod_SPEAKER, "SPEAKER.ASM" },
    { 0x0000, 0x80AC, 0x9272, asm_mod_MUSIC, "MUSIC.ASM" },
};
const int asm_nmodules = 19;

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
