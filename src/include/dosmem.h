/* dosmem.h: DOS memory blocks (DOSMEM) and their C wrappers (MEMSTUBS). */
#ifndef DOSMEM_H
#define DOSMEM_H

/* MEMSTUBS.ASM */
void *dosmem_alloc(int32, char);
void dosmem_free(void *);

#endif
