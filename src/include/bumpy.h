/* bumpy.h: the structs shared by the C files (readability pass). Each canonical
   definition was reconciled by tools/structrec.py from the files' own copies; the specs are
   in map/structs. Data pointers are far by default (compact model). */
#ifndef BUMPY_H
#define BUMPY_H

/* an object record, also the blit descriptor (T0203's blitdesc): 0x26 bytes */
struct s_obj { int f0; void *p2; int f6, f8, fA, fC, fE; void *p10; int f14, f16, f18, f1A, f1C, f1E, f20; unsigned char b22, b23, b24, b25; };

/* palette information (T0203's pals): a header, the 16-colour map, then 16 RGB triples */
struct s_pal { char pad[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };

#endif
