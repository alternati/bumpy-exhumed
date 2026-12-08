/* dgwin.h: the DGROUP window's table (x86/dgmap.c, x86/dgwin.c). */
#ifndef DGWIN_H
#define DGWIN_H
#include <stdint.h>
struct dg_entry { uint16_t off, size, asm_owned; unsigned char *p; };
extern const struct dg_entry dg_map[];
extern const int dg_nmap;
/* The assembly modules' variables (x86/asmdata.c, tools/asmdata.py) */
extern const struct dg_entry asm_dg_map[];
extern const int asm_dg_nmap;
#endif
extern const uint16_t dg_mod_JOYKEY;    /* JOYKEY.ASM's _DATA: joy_defs (40h), calib_count, ..., keytab_ptr at +10h past joy_defs */
