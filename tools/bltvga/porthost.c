/* porthost.c: the port's side of the blitters' control against video memory (tools/bltvga.py,
   tests/bltvga.sh). Not part of the port: tools/bltvga.py compiles it with the port's
   flags and links it with the port's objects in place of sys/main.c, as Exhume's fuzzasm.py
   builds its fuzzhost, and includes the fuzz host's BUMPY glue (tools/fuzz/fuzzhost-bumpy.c, the
   EXE's code blocks and DGROUP, the scratch segments) for the set-up.

     porthost EXE CASES OUT [FULL]

   The same as the DOS side (tools/bltvga/bltvga.c), case for case, on the port: the four
   blitters' far entries run through the x86 machine (asmrt.h: the glue sends them to
   sys/blt*.c), the screen pages are the VGA window (A000h, vga_window_init) and so the emulated
   card, runtime/port/gfx/vga.c, after vga_set_mode(0Dh). The planes are filled and read back and
   the registers set and read through vga.c's own entries (vga_outb, vga_inb, vga_write,
   vga_read), as the DOS side does through the CPU; the memory buffer is the fuzz host's scratch
   segment E000h, the request block lies at F000:0100h, the stack at F000:FFF0h. The indexes of
   the sequencer and the graphics controller (vga.c keeps them but cannot be asked for them) are
   followed through the writes: asm_out_hook for the blitters', here for the host's. */
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "x86/asmrt.h"

struct fuzz_region { const char *name; unsigned char *p; uint32_t lin, size; unsigned char *saved; };
extern int asm_level;

int port_trace;
void port_log(const char *fmt, ...) { (void)fmt; }
void port_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    exit(1);
}
static jmp_buf halted;
static char halt_why[256];
void port_halt(const char *why)
{
    snprintf(halt_why, sizeof halt_why, "%s", why);
    longjmp(halted, 1);
}
void port_on_flip(void) {}

#ifndef FUZZ_GLUE
#error "compile with -DFUZZ_GLUE='\"tools/fuzz/fuzzhost-bumpy.c\"'"
#endif
#include FUZZ_GLUE

#define CASE_SIZE   72
#define RES_SIZE    428
#define GFX_SEG     0x0AB9
#define BUF_SEG     0xE000
#define REQ_SEG     0xF000
#define REQ_OFF     0x0100
#define RET_CS      0x0010
#define RET_IP      0x0000
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))

static const uint16_t far_entry[4] = { 0x0A73, 0x0D77, 0x1028, 0x126E };
static const uint16_t code_offs[8] = { 0x0973, 0x0B81, 0x0B82, 0x0C63, 0x0F19, 0x11B8, 0x0A9C, 0x0A9D };
static uint8_t dg_pristine[0x18], code_pristine[8];
static uint8_t seq_index, gc_index;

static void track_out(uint16_t port, uint8_t v)
{
    if (port == 0x3C4) seq_index = v;
    else if (port == 0x3CE) gc_index = v;
}
static void out8(unsigned port, uint8_t v) { track_out((uint16_t)port, v); vga_outb(port, v); }
static void seq(unsigned i, unsigned v) { out8(0x3C4, (uint8_t)i); out8(0x3C5, (uint8_t)v); }
static void gc(unsigned i, unsigned v) { out8(0x3CE, (uint8_t)i); out8(0x3CF, (uint8_t)v); }

static uint16_t rng;
static uint16_t rnext(void)
{
    rng ^= (uint16_t)(rng << 7);
    rng ^= (uint16_t)(rng >> 9);
    rng ^= (uint16_t)(rng << 8);
    return rng;
}
static uint16_t fillword(int kind)
{
    uint16_t w = rnext();
    if (kind == 1) w &= rnext();
    else if (kind == 2) { uint16_t m = rnext(); if (m & 7) w = 0; }
    return w;
}

static uint32_t crctab[256];
static void crc_init(void)
{
    uint32_t i, j;
    for (i = 0; i < 256; i++) {
        uint32_t c = i;
        for (j = 0; j < 8; j++) c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
        crctab[i] = c;
    }
}
static uint32_t crc(const uint8_t *p, size_t n)
{
    uint32_t c = 0xFFFFFFFFu;
    while (n--) c = crctab[(c ^ *p++) & 0xFF] ^ (c >> 8);
    return ~c;
}

static uint16_t get16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static void put16(uint8_t *p, unsigned v) { p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void put32(uint8_t *p, uint32_t v) { put16(p, v & 0xFFFF); put16(p + 2, v >> 16); }

static unsigned char *buf;     /* the scratch segment E000h (fuzzhost-bumpy.c's) */
static unsigned char *reqp;    /* F000:0100h */

/* one case; 0, or 1 when the port stopped (port_halt: the message in halt_why) */
static int run_case(const uint8_t *c, uint8_t *r, FILE *full)
{
    unsigned i, p, k;
    int kind = c[2];
    uint32_t ret;

    /* the planes: write mode 0, all functions off, one plane at a time (a word as two bytes,
       low first, as the CPU's word write) */
    gc(1, 0); gc(3, 0); gc(5, 0); gc(8, 0xFF);
    rng = get16(c + 4) ? get16(c + 4) : 1;
    for (p = 0; p < 4; p++) {
        seq(2, 1u << p);
        for (k = 0; k < 0x8000; k++) {
            uint16_t w = fillword(kind);
            vga_write((uint16_t)(k * 2), (uint8_t)w);
            vga_write((uint16_t)(k * 2 + 1), (uint8_t)(w >> 8));
        }
    }
    rng = get16(c + 6) ? get16(c + 6) : 1;
    for (k = 0; k < 0x8000; k++) put16(buf + k * 2, fillword(kind));
    gc(5, 0);
    (void)vga_read(get16(c + 8));
    seq(2, c[12]);
    gc(0, c[13]); gc(1, c[14]); gc(2, c[15]); gc(3, c[16]); gc(4, c[17]); gc(5, c[18]); gc(7, c[19]); gc(8, c[20]);
    out8(0x3C4, c[10]);
    out8(0x3CE, c[11]);
    for (i = 0; i < 0x18; i++) asm_dg_write((uint16_t)(0x541D + i), dg_pristine[i]);
    for (i = 0; i < 8; i++) CODE_GFX[code_offs[i]] = code_pristine[i];
    asm_dg_write(0x541D, c[1]); asm_dg_write(0x541E, 0);
    for (i = 0; i < 8; i++) asm_dg_write((uint16_t)(0x5415 + i), c[22 + i]);
    memcpy(reqp, c + 30, 0x28);
    put16(reqp + 0x04, BUF_SEG);
    put16(reqp + 0x12, BUF_SEG);

    EAX = 0; EBX = 0x1111; ECX = 0x2222; EDX = REQ_SEG; AX = REQ_OFF;
    ESI = 0x3333; EDI = 0x4444; EBP = 0x5555;
    SET_DS(DGROUP_SEG); SET_ES(DGROUP_SEG); SET_SS(REQ_SEG); ESP = 0xFFF0;
    asm_set_flags(0x0002);
    asm_level = 0;
    halt_why[0] = 0;
    if (setjmp(halted)) return 1;
    ret = asm_callf(ASM_JMP(GFX_SEG, far_entry[c[0]]), RET_CS, RET_IP);
    if (ret) { snprintf(halt_why, sizeof halt_why, "returned past the call (%08X)", (unsigned)ret); return 1; }

    memset(r, 0, RES_SIZE);
    put16(r + 2, AX); put16(r + 4, BX); put16(r + 6, CX); put16(r + 8, DX);
    put16(r + 10, SI); put16(r + 12, DI); put16(r + 14, BP); put16(r + 16, asm_flags() & 0x0CC1);
    r[18] = seq_index;
    r[19] = gc_index;
    vga_outb(0x3C4, 2); r[20] = vga_inb(0x3C5);
    vga_outb(0x3C4, 4); r[21] = vga_inb(0x3C5);
    for (i = 0; i <= 8; i++) { vga_outb(0x3CE, i); r[22 + i] = vga_inb(0x3CF); }
    gc(5, 1);
    seq(2, 0x0F);
    vga_write(0xFFFF, 0);
    gc(5, 0);
    memcpy(r + 36, reqp, 0x28);
    put16(r + 36 + 0x04, 0);
    put16(r + 36 + 0x12, 0);
    for (i = 0; i < 0x18; i++) r[76 + i] = asm_dg_read((uint16_t)(0x541D + i));
    for (i = 0; i < 8; i++) r[100 + i] = CODE_GFX[code_offs[i]];
    for (p = 0; p < 4; p++) {
        static uint8_t plane[0x10000];
        gc(4, p);
        for (k = 0; k < 0x10000; k++) plane[k] = vga_read((uint16_t)k);    /* read mode 0, map p */
        r[32 + p] = plane[0xFFFF];
        for (k = 0; k < 16; k++) put32(r + 108 + (p * 16 + k) * 4, crc(plane + k * 0x1000, 0x1000));
        if (full && (c[3] & 1)) fwrite(plane, 1, 0x10000, full);
    }
    for (k = 0; k < 16; k++) put32(r + 364 + k * 4, crc(buf + k * 0x1000, 0x1000));
    if (full && (c[3] & 1)) fwrite(buf, 1, 0x10000, full);
    return 0;
}

int main(int argc, char **argv)
{
    FILE *fc, *fo, *ff = NULL;
    uint8_t hdr[8], c[CASE_SIZE], r[RES_SIZE];
    unsigned n, i, halts = 0;
    if (argc < 4) { fprintf(stderr, "usage: porthost EXE CASES OUT [FULL]\n"); return 2; }
    crc_init();
    if (fuzz_init(argv[1])) { fprintf(stderr, "porthost: cannot load %s\n", argv[1]); return 1; }
    vga_window_init();
    vga_set_mode(0x0D);
    asm_out_hook = track_out;
    buf = scratch;
    reqp = stack + REQ_OFF;
    for (i = 0; i < 0x18; i++) dg_pristine[i] = asm_dg_read((uint16_t)(0x541D + i));
    for (i = 0; i < 8; i++) code_pristine[i] = CODE_GFX[code_offs[i]];
    fc = fopen(argv[2], "rb");
    fo = fopen(argv[3], "wb");
    if (argc > 4) ff = fopen(argv[4], "wb");
    if (!fc || !fo) { fprintf(stderr, "porthost: cannot open the case or output file\n"); return 1; }
    if (fread(hdr, 1, 8, fc) != 8 || memcmp(hdr, "BVGA", 4)) { fprintf(stderr, "porthost: not a case file\n"); return 1; }
    n = get16(hdr + 6);
    {   /* the out file's header: the load, buffer and request segments and the request's offset,
           for registers that hold one of them (tools/bltvga.py) */
        uint8_t oh[16];
        memset(oh, 0, 16);
        memcpy(oh, "BVGA", 4);
        put16(oh + 4, PORT_LOAD_SEG); put16(oh + 6, BUF_SEG);
        put16(oh + 8, REQ_SEG); put16(oh + 10, REQ_OFF);
        put16(oh + 12, n);
        fwrite(oh, 1, 16, fo);
    }
    for (i = 0; i < n; i++) {
        if (fread(c, 1, CASE_SIZE, fc) != CASE_SIZE) { fprintf(stderr, "porthost: short case file\n"); return 1; }
        if (run_case(c, r, ff)) {
            /* the port stopped: a record of FFh bytes (DOS never writes one: its flags word is
               masked), the message on stderr */
            memset(r, 0xFF, RES_SIZE);
            fprintf(stderr, "porthost: case %u: the port stopped: %s\n", i, halt_why);
            halts++;
        }
        put16(r, i);
        fwrite(r, 1, RES_SIZE, fo);
    }
    fclose(fo);
    if (ff) fclose(ff);
    printf("porthost: %u cases, %u stopped\n", n, halts);
    return 0;
}
