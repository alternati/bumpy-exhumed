/* fuzzhost-bumpy.c: BUMPY's side of Exhume's tools/fuzzhost.c ([fuzz] host_glue; docs/PORT.md,
   M4): the scratch and stack segments, the EXE's code blocks and DGROUP (x86/dgwin.c), and
   what the port's sys/main.c gives the rest of the port, which fuzzhost replaces. */
#include <stdlib.h>
#include <string.h>
#include "asmgame.h"
#include "x86/dgwin.h"

/* The scratch and stack segments are one block, E000:0000 to F000:FFFF, as linear memory is in
   DOS: a write past E000:FFFF lands at F000:0000 on both sides. They were two arrays of 10010h bytes,
   and a blit_mem_to_mem case (seed 6, case 99) that ran past E000:FFFF wrote into scratch's 16 spare
   bytes, which no region holds and nothing put back: 600 cases later a MUSIC song case read them
   where DOS read F000:0000 (9 cases of the quick fuzz differed). */
static unsigned char scratch_stack[0x20010];
#define scratch (scratch_stack)
#define stack (scratch_stack + 0x10000)
static unsigned char colour_video[0x8000];   /* B800h, where SPRITES's CGA and Tandy rect_show copy */
struct fuzz_region fuzz_regions[] = {
    /* SPRITES's code block (0CECh), which holds its cs: variables and the jumps its blitters
       patch: reset before each case and compared, so a patch or a cs: variable written wrong differs.
       Its 34F0h bytes up to DGROUP only, and before _TEXT, whose 64 KB run over it: a case's memory
       goes to the first region that holds its address */
    { "CODE_SPRITES", CODE_SPRITES, (0x0CECu + PORT_LOAD_SEG) * 16u, (0x103Bu - 0x0CECu) * 16u, 0 },   /* DGROUP at 103Bh */
    /* Segment 0AB9h's code block (GFXRECT, GFXMODE, GFXTEXT, the four blitters: the opcodes
       the blitters patch, GFXRECT's and the masked blitter's cs: words), up to UNPACK's paragraph
       0C28h; before, these addresses fell in the _TEXT region and were compared against CODE_TEXT,
       so the targets ignored them */
    { "CODE_GFX", CODE_GFX, (0x0AB9u + PORT_LOAD_SEG) * 16u, (0x0C28u - 0x0AB9u) * 16u, 0 },
    { "scratch E000", scratch, 0xE000u * 16u, 0x10000, 0 },
    { "stack F000", stack, 0xF000u * 16u, 0x10000, 0 },
    { "B800 colour video", colour_video, 0xB800u * 16u, 0x8000, 0 },
    /* DGROUP's own bytes (x86/dgwin.c's port_dgroup_image, what no C object of the port
       holds), so a routine's writes to the assembly's variables there are compared (TIMER's tables) */
    { "DGROUP", port_dgroup_image, (PORT_DGROUP_PARA + PORT_LOAD_SEG) * 16u, 0x10000, 0 },
    /* _TEXT's code block, which SPEAKER's routines write their state into (cs: words): reset
       before each case as the DOS side's memory is, and compared */
    { "_TEXT", CODE_TEXT, PORT_LOAD_SEG * 16u, 0x10000, 0 },
    /* The interrupt vectors (x86/dgwin.c's SEG0), which int 21h's set and get vector use in
       the port as in fuzzasm's DOS (its DOS_INTS), and TIMER's int 0Fh restore writes */
    { "IVT", SEG0, 0, 0x400, 0 },
};
int fuzz_nregions = (int)(sizeof fuzz_regions / sizeof fuzz_regions[0]);

/* The assembly modules' DGROUP variables are C objects (x86/asmdata.c) behind the window,
   not the DGROUP region's bytes: before each call they take the region's bytes (as the case set
   them), after it they are copied back, so the region is what the routine left in them and is
   compared with DOS's memory (fuzzhost.c's FUZZ_BEFORE_CALL and FUZZ_AFTER_CALL) */
static void asmdata_in(void)
{
    int i;
    for (i = 0; i < asm_dg_nmap; i++) memcpy(asm_dg_map[i].p, port_dgroup_image + asm_dg_map[i].off, asm_dg_map[i].size);
}
static void asmdata_out(void)
{
    int i;
    for (i = 0; i < asm_dg_nmap; i++) memcpy(port_dgroup_image + asm_dg_map[i].off, asm_dg_map[i].p, asm_dg_map[i].size);
}
#define FUZZ_BEFORE_CALL asmdata_in
#define FUZZ_AFTER_CALL asmdata_out

/* The rest of the host state that stands for DOS's memory, put back before each case as
   fuzzasm's DOS side starts each from the image (fuzzhost.c's FUZZ_BEFORE_CASE): the code segments'
   and segment 0's whole arrays (the regions hold only their real bytes: CODE_UNPACK none, and a
   pointer into a code segment past its block lands in the array's tail) and the game C's own objects
   behind the DGROUP window (dg_map; the assembly's, asm_dg_map, are set from the region before each
   call). An unpack_chunks case of the deep fuzzing (seed 501842929, case 1121) wrote over both, and 3
   of 800 adlib_ev_channel cases after it read what it left. Saved at the end of fuzz_init. */
static uint8_t *const host_arrays[] = { CODE_TEXT, CODE_GFX, CODE_UNPACK, CODE_SPRITES, SEG0 };
#define N_HOST_ARRAYS ((int)(sizeof host_arrays / sizeof host_arrays[0]))
static uint8_t *host_saved[N_HOST_ARRAYS], *dg_saved;

static void host_state_save(void)
{
    int i; size_t n = 0;
    for (i = 0; i < N_HOST_ARRAYS; i++) { host_saved[i] = malloc(0x10000); memcpy(host_saved[i], host_arrays[i], 0x10000); }
    for (i = 0; i < dg_nmap; i++) n += dg_map[i].size;
    dg_saved = malloc(n ? n : 1);
    for (i = 0, n = 0; i < dg_nmap; i++) { memcpy(dg_saved + n, dg_map[i].p, dg_map[i].size); n += dg_map[i].size; }
}

static void host_state_restore(void)
{
    int i; size_t n = 0;
    for (i = 0; i < N_HOST_ARRAYS; i++) memcpy(host_arrays[i], host_saved[i], 0x10000);
    for (i = 0; i < dg_nmap; i++) { memcpy(dg_map[i].p, dg_saved + n, dg_map[i].size); n += dg_map[i].size; }
}
#define FUZZ_BEFORE_CASE host_state_restore

/* sys/main.c's */
int port_load_exe(const char *path) { (void)path; return 0; }
int port_check_exe(const char *path) { (void)path; return 0; }
void port_game_nulls(unsigned char *ds0, unsigned char *ivt) { (void)ds0; (void)ivt; }

int fuzz_init(const char *exe)
{
    if (bumpy_asm_init(exe)) return 1;
    pm_add("fuzz scratch", scratch, 0x10000, 0xE000);
    pm_add("fuzz stack", stack, 0x10000, 0xF000);
    pm_add("fuzz B800", colour_video, 0x8000, 0xB800);
    host_state_save();
    return 0;
}

/* "farmodeN" / "nearmodeN" (N a digit): a far or near call with _video_mode = N, which the
   blitters read in DGROUP: the DOS side has it as memory at DGROUP:541Dh, the port as the C object
   behind the window (any mode and near calls, for SPRITES's per-mode handlers) */
int fuzz_call(const char *kind, unsigned seg, unsigned off, uint32_t *c)
{
    int far = !strncmp(kind, "farmode", 7), near = !strncmp(kind, "nearmode", 8);
    const char *n = far ? kind + 7 : kind + 8;
    if ((far || near) && n[0] >= '0' && n[0] <= '9' && !n[1]) {
        /* The C object keeps its value from one case (and target) to the next, DOS's memory
           does not: put the old mode back, or a later target that reads it (blitstub_flip_table_init)
           sees the mode in the port only */
        uint8_t lo = asm_dg_read(0x541D), hi = asm_dg_read(0x541E);
        asm_dg_write(0x541D, (uint8_t)(n[0] - '0')); asm_dg_write(0x541E, 0);
        *c = far ? asm_callf(ASM_JMP(seg, off), 0x0010, 0x0000) : asm_call(ASM_JMP(seg, off), 0xFFF0);   /* fuzzasm's RET_NEAR */
        asm_dg_write(0x541D, lo); asm_dg_write(0x541E, hi);
        return 1;
    }
    return 0;
}
