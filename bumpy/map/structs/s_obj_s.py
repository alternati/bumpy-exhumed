KIND = 'struct'; TAG = 's_obj'; HEADER = 'bumpy.h'
TEXT = r'''/* a blit descriptor (STARTUP's blitdesc), 0x26 bytes, read by blt_setup/blt_set_ptrs (GFXMODE.ASM). It copies
   a cw x ch rectangle, in cells of 16 x 8 pixels, from (sx, sy) of the source to (x, y) of the
   destination. The four entry points pick the ends:
     blit_mem_to_mem  memory img -> memory dst        blit_mem_to_page  memory img -> screen page dpage
     blit_page_to_mem  screen page spage -> memory dst  blit_page_to_page  screen page spage -> page dpage
   w/h and dstw/dsth are the source and destination sizes (strides; 0x14 x 0x19 for the screen).
   mode: the low byte picks the raster operation (0 copy, 2 and 6 masked copies, 3 OR, 4 AND, 5 XOR).
   The high flags are cleared after use: 0x200 source x + 1 byte, 0x400 destination x + 1 byte,
   0x100 adds the word at +0x26 to source y (past the record; cleared by `and 0FEh`, an original bug?).
   c0-c3: four colour numbers of the pattern the rectangle fill uses (likely). */
struct s_obj { int16 spage; FARFIELD img; int16 sx, sy, w, h, dpage; FARFIELD dst; int16 x, y, dstw, dsth, mode, cw, ch; unsigned char c0, c1, c2, c3; };'''
