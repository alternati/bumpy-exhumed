/* dgwin.h: the DGROUP window's table (x86/dgmap.c, x86/dgwin.c). */
#ifndef DGWIN_H
#define DGWIN_H
#include <stdint.h>
struct dg_entry { uint16_t off, size, asm_owned; unsigned char *p; };
extern const struct dg_entry dg_map[];
extern const int dg_nmap;
#endif
