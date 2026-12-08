/* bltvga.c: the DOS side of the blitters' control against video memory (tools/bltvga.py,
   tests/bltvga.sh). Turbo C++ 1.01, large model, with bltcall.asm.

     BLTVGA EXE CASES OUT FULL

   Loads the load module of EXE (BUMPY.EXE as the tree builds it: the gate proves it is the
   original) at a paragraph of its own and applies its relocations, as DOS loads it; nothing of
   it runs but the four blitters' far entries (segment 0AB9h: _blit_mem_to_mem_far,
   _blit_mem_to_page_far, _blit_page_to_mem_far, _blit_page_to_page_far) and what they call
   (GFXMODE's _vga_regs_load, _blt_setup, _blt_set_ptrs; HUGEPTR's _farptr_norm_far). Sets mode
   0Dh through the BIOS, then for each case of CASES (tools/bltvga.py's format, below): fills the
   four planes and the 64 KB memory buffer from the case's seeds, puts the case's registers and
   latches on the card, the case's _video_mode and _screen_pages in DGROUP, the pristine bytes of
   the blitters' variables and patched code, calls the entry with DX:AX = the request, and writes
   what is left: the CPU registers, the card's registers (sequencer and graphics controller
   indexes, map mask, memory mode, GC 0-8), the latches (a write in write mode 1 at A000:FFFFh,
   all planes: the byte there is the latches after), the request, the _blt_* variables, the
   patch bytes, and a CRC-32 per 4 KB of each plane (read map select, read mode 0) and of the
   buffer. A case with bit 0 of its flags also writes the four planes and the buffer whole to
   FULL. tools/bltvga/porthost.c does the same in the port, on vga.c's card. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dos.h>
#include <alloc.h>

#define CASE_SIZE   72
#define RES_SIZE    428
#define GFX_PARA    0x0AB9
#define DG_PARA     0x103B

void far blt_call(unsigned off, unsigned seg, unsigned reqoff, unsigned reqseg, unsigned far *out);
unsigned long far crc_block(unsigned off, unsigned seg, unsigned n, unsigned long crc, unsigned long far *table);

static unsigned long far crctab[256];
static unsigned loadseg, bufseg;
volatile unsigned char sink;     /* a read that loads the latches */
static unsigned char req[0x28];
static unsigned char dg_pristine[0x18];
static unsigned code_offs[8] = { 0x0973, 0x0B81, 0x0B82, 0x0C63, 0x0F19, 0x11B8, 0x0A9C, 0x0A9D };
static unsigned char code_pristine[8];
static unsigned far_entry[4] = { 0x0A73, 0x0D77, 0x1028, 0x126E };

static void die(char *why) { printf("bltvga: %s\n", why); exit(1); }

static unsigned char far *lin(unsigned seg, unsigned off) { return (unsigned char far *)MK_FP(seg, off); }

static unsigned paraof(void far *p) { return FP_SEG(p) + ((FP_OFF(p) + 15) >> 4); }

static void load_exe(char *path)
{
    FILE *f = fopen(path, "rb");
    unsigned hdr[14], i, n, k, rel[2];
    unsigned long size, at;
    void far *mem;
    if (!f) die("cannot open the EXE");
    fread(hdr, 2, 14, f);
    size = (unsigned long)hdr[2] * 512 - (hdr[1] ? 512 - hdr[1] : 0) - (unsigned long)hdr[4] * 16;
    mem = farmalloc(0x20400UL + 16);         /* the load module and DGROUP's 64 KB */
    if (!mem) die("no memory for the EXE");
    loadseg = paraof(mem);
    for (k = 0; k < 0x2040; k += 0x400) memset(lin(loadseg + k, 0), 0, k + 0x400 <= 0x2040 ? 0x4000 : (0x2040 - k) * 16);
    fseek(f, (long)hdr[4] * 16, SEEK_SET);
    for (at = 0; at < size; at += n) {
        n = size - at > 0x4000 ? 0x4000 : (unsigned)(size - at);
        if (fread(lin(loadseg + (unsigned)(at >> 4), 0), 1, n, f) != n) die("short EXE");
    }
    fseek(f, (long)hdr[12], SEEK_SET);
    for (i = 0; i < hdr[3]; i++) {
        unsigned far *w;
        fread(rel, 2, 2, f);
        w = (unsigned far *)MK_FP(loadseg + rel[1], rel[0]);
        *w += loadseg;
    }
    fclose(f);
}

static void crc_init(void)
{
    unsigned i, j;
    for (i = 0; i < 256; i++) {
        unsigned long c = i;
        for (j = 0; j < 8; j++) c = c & 1 ? 0xEDB88320UL ^ (c >> 1) : c >> 1;
        crctab[i] = c;
    }
}

/* the fill: a 16-bit xorshift (7, 9, 8) from the seed, a word at a time; kind 1 and's two words
   (a quarter of the bits set: many colour-0 pixels), kind 2 keeps one word in eight */
static unsigned rng;
static unsigned rnext(void)
{
    rng ^= rng << 7;
    rng ^= rng >> 9;
    rng ^= rng << 8;
    return rng;
}
static unsigned fillword(int kind)
{
    unsigned w = rnext();
    if (kind == 1) w &= rnext();
    else if (kind == 2) { unsigned m = rnext(); if (m & 7) w = 0; }
    return w;
}

static void seq(unsigned i, unsigned v) { outportb(0x3C4, i); outportb(0x3C5, v); }
static void gc(unsigned i, unsigned v) { outportb(0x3CE, i); outportb(0x3CF, v); }

static void put16(unsigned char *p, unsigned v) { p[0] = v; p[1] = v >> 8; }
static unsigned get16(unsigned char *p) { return p[0] | (unsigned)p[1] << 8; }
static void put32(unsigned char *p, unsigned long v) { put16(p, (unsigned)v); put16(p + 2, (unsigned)(v >> 16)); }

static void run_case(unsigned char *c, unsigned char *r, FILE *full)
{
    unsigned regs[10], i, p, k;
    unsigned char far *dg = lin(loadseg + DG_PARA, 0);
    unsigned char far *code = lin(loadseg + GFX_PARA, 0);
    unsigned far *wp;
    int kind = c[2];

    /* the planes: write mode 0, all functions off, one plane at a time */
    gc(1, 0); gc(3, 0); gc(5, 0); gc(8, 0xFF);
    rng = get16(c + 4) ? get16(c + 4) : 1;
    for (p = 0; p < 4; p++) {
        seq(2, 1 << p);
        wp = (unsigned far *)MK_FP(0xA000, 0);
        for (k = 0; k < 0x8000; k++) wp[k] = fillword(kind);
    }
    /* the buffer */
    rng = get16(c + 6) ? get16(c + 6) : 1;
    wp = (unsigned far *)MK_FP(bufseg, 0);
    for (k = 0; k < 0x8000; k++) wp[k] = fillword(kind);
    /* the card's state before the call: the latches loaded from latch_off (read mode 0), then
       the registers, the indexes last */
    gc(5, 0);
    sink = *lin(0xA000, get16(c + 8));
    seq(2, c[12]);
    gc(0, c[13]); gc(1, c[14]); gc(2, c[15]); gc(3, c[16]); gc(4, c[17]); gc(5, c[18]); gc(7, c[19]); gc(8, c[20]);
    outportb(0x3C4, c[10]);
    outportb(0x3CE, c[11]);
    /* DGROUP and the code: pristine, then the case's _video_mode and _screen_pages */
    for (i = 0; i < 0x18; i++) dg[0x541D + i] = dg_pristine[i];
    for (i = 0; i < 8; i++) code[code_offs[i]] = code_pristine[i];
    dg[0x541D] = c[1]; dg[0x541E] = 0;
    for (i = 0; i < 8; i++) dg[0x5415 + i] = c[22 + i];
    /* the request: the pointers' segments are the buffer's */
    memcpy(req, c + 30, 0x28);
    put16(req + 0x04, bufseg);
    put16(req + 0x12, bufseg);

    blt_call(far_entry[c[0]], loadseg + GFX_PARA, FP_OFF((void far *)req), FP_SEG((void far *)req), regs);

    memset(r, 0, RES_SIZE);
    /* the CPU: AX BX CX DX SI DI BP, the flags CF ZF SF DF OF */
    put16(r + 2, regs[0]); put16(r + 4, regs[1]); put16(r + 6, regs[2]); put16(r + 8, regs[3]);
    put16(r + 10, regs[4]); put16(r + 12, regs[5]); put16(r + 14, regs[8]); put16(r + 16, regs[9] & 0x0CC1);
    /* the card's registers as left */
    r[18] = inportb(0x3C4);
    r[19] = inportb(0x3CE);
    outportb(0x3C4, 2); r[20] = inportb(0x3C5);
    outportb(0x3C4, 4); r[21] = inportb(0x3C5);
    for (i = 0; i <= 8; i++) { outportb(0x3CE, i); r[22 + i] = inportb(0x3CF); }
    /* the latches: a write in write mode 1 to all planes at FFFFh */
    gc(5, 1);
    seq(2, 0x0F);
    *lin(0xA000, 0xFFFF) = 0;
    gc(5, 0);
    /* the request, the variables, the patch bytes */
    memcpy(r + 36, req, 0x28);
    put16(r + 36 + 0x04, 0);
    put16(r + 36 + 0x12, 0);
    for (i = 0; i < 0x18; i++) r[76 + i] = dg[0x541D + i];
    for (i = 0; i < 8; i++) r[100 + i] = code[code_offs[i]];
    /* the planes and the buffer, 4 KB a CRC */
    for (p = 0; p < 4; p++) {
        gc(4, p);
        r[32 + p] = *lin(0xA000, 0xFFFF);
        for (k = 0; k < 16; k++)
            put32(r + 108 + (p * 16 + k) * 4, ~crc_block(k * 0x1000, 0xA000, 0x1000, 0xFFFFFFFFUL, crctab));
        if (full && (c[3] & 1)) {
            for (k = 0; k < 16; k++) {
                memcpy(lin(bufseg + 0x1000, 0), lin(0xA000, k * 0x1000), 0x1000);
                fwrite(lin(bufseg + 0x1000, 0), 1, 0x1000, full);
            }
        }
    }
    for (k = 0; k < 16; k++)
        put32(r + 364 + k * 4, ~crc_block(k * 0x1000, bufseg, 0x1000, 0xFFFFFFFFUL, crctab));
    if (full && (c[3] & 1))
        for (k = 0; k < 16; k++) fwrite(lin(bufseg, k * 0x1000), 1, 0x1000, full);
}

int main(int argc, char **argv)
{
    FILE *fc, *fo, *ff = NULL;
    unsigned char hdr[8], c[CASE_SIZE], r[RES_SIZE];
    unsigned n, i;
    void far *buf;
    union REGS rg;
    if (argc < 4) die("usage: BLTVGA EXE CASES OUT [FULL]");
    crc_init();
    load_exe(argv[1]);
    buf = farmalloc(0x10000UL + 0x1000 + 16);   /* the buffer, and 4 KB past it for the full dump's copies */
    if (!buf) die("no memory for the buffer");
    bufseg = paraof(buf);
    for (i = 0; i < 0x18; i++) dg_pristine[i] = *lin(loadseg + DG_PARA, 0x541D + i);
    for (i = 0; i < 8; i++) code_pristine[i] = *lin(loadseg + GFX_PARA, code_offs[i]);
    fc = fopen(argv[2], "rb");
    fo = fopen(argv[3], "wb");
    if (argc > 4) ff = fopen(argv[4], "wb");
    if (!fc || !fo) die("cannot open the case or output file");
    if (fread(hdr, 1, 8, fc) != 8 || memcmp(hdr, "BVGA", 4)) die("not a case file");
    n = get16(hdr + 6);
    rg.x.ax = 0x000D;
    int86(0x10, &rg, &rg);
    {   /* the out file's header: the load, buffer and request segments and the request's offset,
           for registers that hold one of them (tools/bltvga.py) */
        unsigned char oh[16];
        memset(oh, 0, 16);
        memcpy(oh, "BVGA", 4);
        put16(oh + 4, loadseg); put16(oh + 6, bufseg);
        put16(oh + 8, FP_SEG((void far *)req)); put16(oh + 10, FP_OFF((void far *)req));
        put16(oh + 12, n);
        fwrite(oh, 1, 16, fo);
    }
    for (i = 0; i < n; i++) {
        if (fread(c, 1, CASE_SIZE, fc) != CASE_SIZE) die("short case file");
        run_case(c, r, ff);
        put16(r, i);
        fwrite(r, 1, RES_SIZE, fo);
    }
    fclose(fo);
    if (ff) fclose(ff);
    rg.x.ax = 0x0003;
    int86(0x10, &rg, &rg);
    printf("bltvga: %u cases\n", n);
    return 0;
}
