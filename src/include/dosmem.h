/* dosmem.h: DOS memory blocks (S0CD5) and their C wrappers (A808E). */
#ifndef DOSMEM_H
#define DOSMEM_H

/* A808E.ASM */
void *dosmem_alloc(long, char);
void dosmem_free(void *);

#endif
