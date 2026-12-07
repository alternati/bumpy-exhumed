/* fuzzhost-bumpy.c: BUMPY's side of Exhume's tools/fuzzhost.c ([fuzz] host_glue; docs/PORT.md,
   M4): the scratch and stack segments, the EXE's code blocks and DGROUP (x86/dgwin.c), and
   what the port's sys/main.c gives the rest of the port, which fuzzhost replaces. */
#include "asmgame.h"

static unsigned char scratch[0x10010], stack[0x10010];
struct fuzz_region fuzz_regions[] = {
    { "scratch E000", scratch, 0xE000u * 16u, 0x10000, 0 },
    { "stack F000", stack, 0xF000u * 16u, 0x10000, 0 },
};
int fuzz_nregions = (int)(sizeof fuzz_regions / sizeof fuzz_regions[0]);

/* sys/main.c's */
int port_load_exe(const char *path) { (void)path; return 0; }
int port_check_exe(const char *path) { (void)path; return 0; }
void port_game_nulls(unsigned char *ds0, unsigned char *ivt) { (void)ds0; (void)ivt; }

int fuzz_init(const char *exe)
{
    if (bumpy_asm_init(exe)) return 1;
    pm_add("fuzz scratch", scratch, 0x10000, 0xE000);
    pm_add("fuzz stack", stack, 0x10000, 0xF000);
    return 0;
}

int fuzz_call(const char *kind, unsigned seg, unsigned off, uint32_t *c)
{
    (void)kind; (void)seg; (void)off; (void)c;
    return 0;
}
