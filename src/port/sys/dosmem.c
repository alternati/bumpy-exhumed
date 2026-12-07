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

void *dosmem_alloc(int32_t size, char unused)
{
    unsigned long n = ((unsigned long)size + 15) & ~15ul;
    void *p = farmalloc(n);
    (void)unused;
    if (p) memset(p, 0, n);
    return p;
}

void dosmem_free(void *block)
{
    if (block) farfree(block);
}
