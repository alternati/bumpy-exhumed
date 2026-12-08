/* dgwin.c: replaces DOS's loading of BUMPY.EXE for the translated assembly (docs/PORT.md,
   M4): the code blocks (the bytes of segments 0, 0AB9h, 0C28h and 0CECh from the user's EXE, which the
   translated modules read as data and patch) and DGROUP as a window (asmrt.h's
   ASM_DGROUP_WINDOW). DGROUP's paragraph maps to asm_dg_base, a 64 KB block that holds nothing;
   each byte the assembly reads or writes there goes to the game's C object at that offset
   (x86/dgmap.c), to the assembly modules' own (x86/asmdata.c) or, for the rest, to
   DGROUP's own bytes (port_dgroup_image, from the EXE). The glue table and the divide fault are
   here too. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "x86/asmrt.h"
#include "dgwin.h"
void *farmalloc(unsigned long n);   /* mem/parmap.c */
int dosmem_far(const void *p, uint16_t *seg, uint16_t *off);   /* sys/dosmem.c */

#define DGROUP_SEG ((uint16_t)(PORT_DGROUP_PARA + PORT_LOAD_SEG))

uint8_t CODE_TEXT[0x10000], CODE_GFX[0x10000], CODE_UNPACK[0x10000], CODE_SPRITES[0x10000];
/* Segment 0, whose first 400h bytes are the interrupt vectors: int 21h's set and get
   vector (asm_int) keep them there, as DOS does, and TIMER's int 0Fh restore writes them itself.
   Nothing raises an interrupt through them in the port (its clock and keyboard are the platform's):
   they are what the assembly leaves, which the fuzz compares with DOS's (a region at linear 0). */
uint8_t SEG0[0x10000];
uint8_t *asm_dg_base;
static unsigned char *owner[0x10000];  /* the host byte of each DGROUP offset that is a C object */

uint8_t *bumpy_code_base(uint16_t seg)
{
    if (seg == 0) return SEG0;
    if (seg == (uint16_t)(0x0000 + PORT_LOAD_SEG)) return CODE_TEXT;
    if (seg == (uint16_t)(0x0AB9 + PORT_LOAD_SEG)) return CODE_GFX;
    if (seg == (uint16_t)(0x0C28 + PORT_LOAD_SEG)) return CODE_UNPACK;
    if (seg == (uint16_t)(0x0CEC + PORT_LOAD_SEG)) return CODE_SPRITES;
    /* DGROUP, and any paragraph inside it: UNPACK normalises pointers to its work buffer in
       DGROUP (183B:4E97 becomes 1D24:0007), and the bytes must be the window's */
    if ((uint16_t)(seg - DGROUP_SEG) < 0x1000) return asm_dg_base + (uint32_t)(uint16_t)(seg - DGROUP_SEG) * 16;
    return 0;
}

uint8_t asm_dg_read(uint16_t off)
{
    return owner[off] ? *owner[off] : port_dgroup_image[off];
}

/* BUMPY_DGWATCH=hex offset: say each write the assembly makes to that DGROUP byte (with
   BUMPY_ASMTRACE, the line before it is the routine) */
static long dg_watch = -2;

void asm_dg_write(uint16_t off, uint8_t v)
{
    if (dg_watch == -2) { const char *e = getenv("BUMPY_DGWATCH"); dg_watch = e ? strtol(e, 0, 16) : -1; }
    if (off == dg_watch) fprintf(stderr, "bumpy: DGROUP:%04X = %02X (was %02X) ax=%04X bx=%04X cx=%04X dx=%04X si=%04X di=%04X bp=%04X ds=%04X es=%04X\n", off, v, asm_dg_read(off), AX, BX, CX, DX, SI, DI, BP, asm_ds, asm_es);
    if (owner[off]) *owner[off] = v; else port_dgroup_image[off] = v;
}

/* a segment's bytes from the EXE's load image (the file after its header); bumpy_asm_init then
   applies the EXE's relocations to them */
/* The EXE's relocations that fall in a 64 KB block copied from paragraph para: each names a word
   holding a segment, and DOS adds the load segment to it (`_draw_page_ptr dd
   _screen_pages` in DGROUP's data had the unrelocated DGROUP). Returns how many. */
static int image_relocate(const unsigned char *d, unsigned para, uint8_t *dst)
{
    unsigned n = d[6] | d[7] << 8, at = d[0x18] | d[0x19] << 8, i;
    int done = 0;
    for (i = 0; i < n; i++) {
        const unsigned char *e = d + at + i * 4;
        long lin = (long)(e[2] | e[3] << 8) * 16 + (e[0] | e[1] << 8) - (long)para * 16;
        if (lin >= 0 && lin + 1 < 0x10000) {
            unsigned v = (dst[lin] | dst[lin + 1] << 8) + PORT_LOAD_SEG;
            dst[lin] = (uint8_t)v; dst[lin + 1] = (uint8_t)(v >> 8);
            done++;
        }
    }
    return done;
}

static void image_copy(const unsigned char *img, long n, unsigned para, uint8_t *dst, long len)
{
    long at = (long)para * 16, k = n - at < len ? n - at : len;
    memset(dst, 0, (size_t)len);
    if (k > 0) memcpy(dst, img + at, (size_t)k);
}

int bumpy_asm_init(const char *exe)
{
    FILE *f = fopen(exe, "rb");
    unsigned char *d;
    long n;
    int i, k;
    if (!f) return -1;
    fseek(f, 0, SEEK_END); n = ftell(f); fseek(f, 0, SEEK_SET);
    d = malloc((size_t)n);
    if (!d || fread(d, 1, (size_t)n, f) != (size_t)n) { fclose(f); free(d); return -1; }
    fclose(f);
    {
        long hdr = (long)(d[8] | d[9] << 8) * 16;
        image_copy(d + hdr, n - hdr, 0x0000, CODE_TEXT, 0x10000);
        image_copy(d + hdr, n - hdr, 0x0AB9, CODE_GFX, 0x10000);
        image_copy(d + hdr, n - hdr, 0x0C28, CODE_UNPACK, 0x10000);
        image_copy(d + hdr, n - hdr, 0x0CEC, CODE_SPRITES, 0x10000);
        image_copy(d + hdr, n - hdr, PORT_DGROUP_PARA, port_dgroup_image, 0x10000);
        k = image_relocate(d, 0x0000, CODE_TEXT) + image_relocate(d, 0x0AB9, CODE_GFX)
            + image_relocate(d, 0x0C28, CODE_UNPACK) + image_relocate(d, 0x0CEC, CODE_SPRITES);
        i = image_relocate(d, PORT_DGROUP_PARA, port_dgroup_image);
        if (getenv("BUMPY_ASMTRACE")) fprintf(stderr, "bumpy: relocations applied: %d in the code blocks, %d in DGROUP\n", k, i);
    }
    free(d);
    asm_dg_base = calloc(1, 0x20010);   /* 64 KB of window and 64 KB a normalised pointer's offset can reach */
    {   /* the translated code's stack: 8 KB of the far heap, as a DOS program's SS:SP */
        unsigned char *stk = farmalloc(0x2000);
        if (!stk) return -1;
        SET_SS(port_fp_seg(stk));
        SP = (uint16_t)((port_fp_off(stk) + 0x2000 - 16) & ~1u);
    }
    /* The assembly's variables start with asmdata.c's initial values, written from the
       .ASM sources; each must be the EXE's relocated bytes, as DOS loads them (a generator or a
       source that has drifted stops here, before the game runs) */
    for (i = 0; i < asm_dg_nmap; i++) {
        const struct dg_entry *e = &asm_dg_map[i];
        for (k = 0; k < e->size; k++)
            if (e->p[k] != port_dgroup_image[e->off + k]) {
                fprintf(stderr, "bumpy: x86/asmdata.c's variable at DGROUP:%04Xh differs from the EXE at byte %d "
                        "(%02X, the EXE %02X): run tools/asmdata.py\n", e->off, k, e->p[k], port_dgroup_image[e->off + k]);
                return -1;
            }
    }
    for (i = 0; i < dg_nmap + asm_dg_nmap; i++) {
        const struct dg_entry *e = i < dg_nmap ? &dg_map[i] : &asm_dg_map[i - dg_nmap];
        if (e->asm_owned) memcpy(e->p, port_dgroup_image + e->off, e->size);
        for (k = 0; k < e->size && e->off + k < 0x10000; k++) owner[e->off + k] = e->p + k;
    }
    return 0;
}

/* a host pointer as the segment:offset the assembly takes: DGROUP's for a C object in it,
   else the paragraph map's (the far heap, windows) */
void bumpy_far(const void *p, uint16_t *seg, uint16_t *off)
{
    const unsigned char *q = p;
    int i;
    for (i = 0; i < dg_nmap + asm_dg_nmap; i++) {
        const struct dg_entry *e = i < dg_nmap ? &dg_map[i] : &asm_dg_map[i - dg_nmap];
        if (q >= e->p && q < e->p + e->size) {
            *seg = DGROUP_SEG; *off = (uint16_t)(e->off + (q - e->p)); return;
        }
    }
    if (q >= port_dgroup_image && q < port_dgroup_image + 0x10000) {
        *seg = DGROUP_SEG; *off = (uint16_t)(q - port_dgroup_image); return;
    }
    if (dosmem_far(p, seg, off)) return;        /* a DOS block: its paragraph, offset from 0 (sys/dosmem.c) */
    *seg = (uint16_t)port_fp_seg(p); *off = (uint16_t)port_fp_off(p);
}

/* A near call from the game's C into translated code of segment 0, as Turbo C made it: DS is
   DGROUP (the assembly relies on it: gfx_mode_set_far reads _video_mode before loading DS). */
void bumpy_c_call(uint16_t off)
{
    SET_DS(DGROUP_SEG);
    asm_run_near(0x0000, off);
}

/* FAR_PUT (bumpy.h): a host pointer stored in a record's far-pointer field, offset then segment */
void bumpy_far_put(uint32_t *field, const void *p)
{
    uint16_t seg = 0, off = 0;
    unsigned char *f = (unsigned char *)field;      /* the field may sit at any offset (packed) */
    if (p) bumpy_far(p, &seg, &off);
    f[0] = (unsigned char)off; f[1] = (unsigned char)(off >> 8);
    f[2] = (unsigned char)seg; f[3] = (unsigned char)(seg >> 8);
}

/* the glue table (hand-written routines translated code reaches): sys/glue.c */

uint32_t asm_divfault(uint16_t seg, uint16_t ip, unsigned len)
{
    (void)len;
    asm_halt_at(seg, ip, "divide fault (BUMPY installs no handler the port models)");
}

/* The BIOS and DOS calls the translated modules make (int 10h: GFXMODE; int 21h: the start-up
   menus' text). What the game does not reach yet is logged once and skipped. */
static uint8_t cur_row, cur_col;
void textmode_mode(int mode), textmode_cursor(int row, int col), textmode_putc(int ch);   /* sys/textmode.c */
uint32_t asm_int(uint8_t n)
{
    static int said[256];
    if (n == 0x10 && AH == 0x00) { vga_set_mode(AL & 0x7F); textmode_mode(AL); return 0; }
    if (n == 0x10 && AH == 0x02) { cur_row = DH; cur_col = DL; textmode_cursor(DH, DL); return 0; }
    if (n == 0x10 && AX == 0x1002) {       /* the 16 palette registers and the overscan from ES:DX */
        int i;
        for (i = 0; i < 17; i++) {
            (void)vga_inb(0x3DA);
            vga_outb(0x3C0, (uint8_t)(i < 16 ? i : 0x11));
            vga_outb(0x3C0, rb(pES, (uint16_t)(DX + i)));
        }
        (void)vga_inb(0x3DA);
        vga_outb(0x3C0, 0x20);
        return 0;
    }
    if (n == 0x21 && AH == 0x09) {         /* a '$' string at DS:DX: the start-up menus' text, to the window's text screen and the log */
        char line[128]; int i;
        for (i = 0; i < 127 && rb(pDS, (uint16_t)(DX + i)) != '$'; i++) { line[i] = (char)rb(pDS, (uint16_t)(DX + i)); textmode_putc((uint8_t)line[i]); }
        line[i] = 0;
        fprintf(stderr, PORT_NAME ": text %u,%u: %s\n", cur_row, cur_col, line);
        return 0;
    }
    if (n == 0x21 && AH == 0x0B) {         /* Standard input's status (kbhit_dos, dead in the game) */
        AL = asm_stdin_ready() ? 0xFF : 0;  /* the runtime's asm_stdin: a fuzz case's characters; empty in play */
        return 0;
    }
    if (n == 0x21 && (AH == 0x07 || AH == 0x08)) {   /* A character read (_dos_getch) */
        int c = asm_stdin_getc();
        if (c >= 0) { AL = (uint8_t)c; return 0; }
        /* none: DOS would wait for a key; nothing in the game calls it (kbhit_dos reads only after 0Bh says one waits) */
    }
    if (n == 0x21 && (AH == 0x25 || AH == 0x35)) {   /* Set vector AL to DS:DX; get it in ES:BX */
        uint16_t v = (uint16_t)(AL * 4);
        if (AH == 0x25) { ww(SEG0, v, DX); ww(SEG0, (uint16_t)(v + 2), asm_ds); }
        else { BX = rw(SEG0, v); SET_ES(rw(SEG0, (uint16_t)(v + 2))); }
        return 0;
    }
    if (!said[n]++) port_log("asm: int %02Xh AX=%04X not modelled; skipped\n", n, AX);
    return 0;
}
