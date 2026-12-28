/* dosmem.c: replaces DOSMEM.ASM and MEMSTUBS.ASM (int 21h 48h/49h) for the port: DOS memory blocks
   come from the runtime's far heap (mem/parmap.c), which gives them paragraph numbers as DOS did, so
   segment arithmetic on them still works when the translated assembly arrives (M4). Milestone M3 of
   docs/PORT.md. As DOS: sizes are rounded up to a paragraph; a block that cannot be had is a
   null pointer. Not as DOS: the block comes zeroed (DOS leaves what was there; the game fills every
   buffer before it reads it, to be confirmed by the sessions). */
#include <stdint.h>
#include <string.h>
#include "port.h"

void *farmalloc(unsigned long n);
void farfree(void *block);

/* A DOS block is segment:0000 (int 21h 48h), and the assembly counts on it: the sprite
   bank fixup makes its pointers from the bank's segment alone. The far heap's blocks are
   segment:0004, so a block is taken 16 bytes larger and starts 12 bytes in, at the next paragraph.
   dosmem_far gives a pointer inside a block as that paragraph and the distance from the start
   (64 KB steps into the segment past 0FFFFh), which is what the C's pointer arithmetic gave in DOS. */
#define NBLOCKS 64
static struct { unsigned char *raw, *base; unsigned long size; unsigned seg; } blocks[NBLOCKS];

void *dosmem_alloc(int32_t size, char unused)
{
    unsigned long n = ((unsigned long)size + 15) & ~15ul;
    unsigned char *p = farmalloc(n + 16);
    int i;
    (void)unused;
    if (!p) return 0;
    memset(p, 0, n + 16);
    for (i = 0; i < NBLOCKS && blocks[i].raw; i++) ;
    if (i == NBLOCKS) { farfree(p); return 0; }
    blocks[i].raw = p; blocks[i].base = p + 12; blocks[i].size = n;
    blocks[i].seg = port_fp_seg(p) + 1;
    return p + 12;
}

void dosmem_free(void *block)
{
    int i;
    for (i = 0; i < NBLOCKS; i++)
        if (blocks[i].raw && blocks[i].base == (unsigned char *)block) { farfree(blocks[i].raw); blocks[i].raw = 0; return; }
    if (block) farfree(block);
}

int dosmem_far(const void *p, uint16_t *seg, uint16_t *off)
{
    const unsigned char *q = p;
    int i;
    for (i = 0; i < NBLOCKS; i++)
        if (blocks[i].raw && q >= blocks[i].base && q < blocks[i].base + blocks[i].size) {
            unsigned long d = (unsigned long)(q - blocks[i].base);
            *seg = (uint16_t)(blocks[i].seg + (d >> 16) * 0x1000); *off = (uint16_t)d;
            return 1;
        }
    return 0;
}
