KIND = 'struct'; TAG = 's_obj'; HEADER = 'bumpy.h'
TEXT = r'''/* an object record, also the blit descriptor (T0203's blitdesc): 0x26 bytes */
struct s_obj { int f0; void *img; int ox, oy, w, h, fE; void *p10; int x, y, f18, f1A, f1C, dw, dh; unsigned char b22, b23, b24, b25; };'''
