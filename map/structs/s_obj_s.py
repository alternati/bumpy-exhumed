KIND = 'struct'; TAG = 's_obj'; HEADER = 'bumpy.h'
TEXT = r'''/* an object record, also the blit descriptor (T0203's blitdesc): 0x26 bytes */
struct s_obj { int f0; void *p2; int f6, f8, fA, fC, fE; void *p10; int f14, f16, f18, f1A, f1C, f1E, f20; unsigned char b22, b23, b24, b25; };'''
