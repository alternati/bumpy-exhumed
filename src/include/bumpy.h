/* bumpy.h: the structs shared by the C files (readability pass). Each canonical
   definition was reconciled by tools/structrec.py from the files' own copies; the specs are
   in map/structs. Data pointers are far by default (compact model). */
#ifndef BUMPY_H
#define BUMPY_H

/* an object record, also the blit descriptor (T0203's blitdesc): 0x26 bytes */
struct s_obj { int f0; void *p2; int f6, f8, fA, fC, fE; void *p10; int f14, f16, f18, f1A, f1C, f1E, f20; unsigned char b22, b23, b24, b25; };

/* palette information (T0203's pals): a header, the 16-colour map, then 16 RGB triples */
struct s_pal { char pad[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };

/* a 0xC2-byte record (the array at DS:A0D8, T0203's bumtab80 and cur_bum point into such records) */
struct s_A0D8 { unsigned char a[0x30], b[0x30], c[0x30], f90, f91, f92, f93, f94, f95, f96, pad[0x2B]; };

/* a level record (boardsr0 points to the levels, curlvl10 to the current one): 16 words, then a
   20 x 13 grid of 3-byte cells; 0x32C bytes */
struct s_32C { unsigned w[16]; unsigned char m[20][13][3]; };

/* The small records every file defined alike (copies were textually identical) */
struct s_pt { int x, y; };                      /* a screen point */
struct s_ab { unsigned char a, b; };
struct s_snd { unsigned char v, pad; unsigned char *ptr; };      /* a sound: volume, data */
struct fileent { char *name; unsigned char drive; char pad; long size; };   /* a data file: name, its drive letter ('z': none), size */
struct s_08C4 { char pad[6]; int f6, f8; char pad1[0x0A]; int f14, f16; char pad2[6]; int f1E, f20; };
struct s_2520 { unsigned char a, b; void *p; };
struct s_xyz { int x, y, z; void *p6; unsigned b0:3, b3:1, b4:1, b5:1, b6:1, b7:1; char pad[9]; int f14, f16; };
struct s_hs { char *name; unsigned long score; };              /* a high-score entry */
struct s_08C0 { int f0; void *p2; char pad[0x0E]; int f14, f16, f18, f1A, f1C; };
struct s_ch { unsigned char on, x1; unsigned char *data; unsigned char cur, pad; int v8, vA; };   /* a sound channel */
struct s_08BC { int f0; void *p2; char pad[0x0E]; int f14, f16; };
#endif
