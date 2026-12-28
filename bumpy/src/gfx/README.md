# gfx/: the graphics drivers (assembly)

Assembly in the original too. Two far code segments and the C stubs to one of them. Each module's header
has its entries, its data and its `Neighbours:` line.

- **The graphics driver, segment 0AB9h, seven modules:** `GFXRECT` (rectangle fill), `GFXMODE` (the video
  menu, mode set, pages and page flip, palettes, the rectangle queue, and the helpers the others share:
  `_blt_setup`, `_blt_set_ptrs`), `GFXBLTMM`, `GFXBLTMP`, `GFXBLTPM`, `GFXBLTPP` (the four blits: memory or
  page to memory or page), `GFXTEXT` (the proportional text renderer). C reaches them through the stubs of
  `sys/GFXSTUBS.ASM` and `sys/FARSTUBS.ASM`.
- **The sprite driver, segment 0CECh:** `SPRITES.ASM`, reached through `BLITSTUB.ASM`. Sprite lists,
  the clip rectangle, the draw page, one sprite, a blit by descriptor (which GFXTEXT also uses).
- **`VSYNC.ASM`**, segment 1036h: wait for the vertical retrace.

How it works, as the code shows:

- Everything dispatches on `_video_mode` through per-mode jump tables. Only modes 1 and 2 (EGA, VGA) can
  be chosen in the menu, and they share every handler: 320x200, 16 colours, four planes, 40 bytes per row.
  The CGA, Tandy, MCGA and VGA256 entries exist and are dead in this game (docs/FINDINGS.md).
- A blit takes a request block (`BLTREQ.INC`, the C's `struct s_obj`): source page or image, rectangle,
  destination, and a draw op (0 copy, 3 or, 4 and, 5 xor, 6 masked, colour 0 transparent). The ops
  `and`/`or`/`xor` are done by storing the opcode byte into the blit loop (`OPC_*`): self-modifying code.
- A memory image is four planes one after the other. A sprite image has a six-word header before its
  pixels (`IMGH_*`); a blit descriptor (`BLITD.INC`) carries source, mask and destination pointers, strides,
  width, rows, mode, shift and clip flags.
- Text: a character is built in a 16x16 buffer and sent to the page with the sprite driver's descriptor
  blit.

Open: SPRITES still has 67 accesses to the neighbours of a pixel pointer by number (not records), the
rectangle queue has no caller, and the glyph header's fields in GFXTEXT are not all proved.
