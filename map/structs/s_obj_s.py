KIND = 'struct'; TAG = 's_obj'; HEADER = 'bumpy.h'
TEXT = r'''/* an object record, also the blit descriptor (T0203's blitdesc): 0x26 bytes */
struct s_obj { int spage; void *img; int sx, sy, w, h, dpage; void *dst; int x, y, dstw, dsth, mode, cw, ch; unsigned char c0, c1, c2, c3; };'''
