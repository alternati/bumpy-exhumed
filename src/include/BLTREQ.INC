; BLTREQ.INC: the blit request block that the C passes to the fills and blits of the graphics
; segment (far pointer in DX:AX at the far entries, ES:DI or DS:SI inside). It is the C's struct s_obj
; (src/include/bumpy.h); _blt_setup in GFXMODE.ASM turns it into the _blt_* variables. The fields are
; plain offsets; TASM checks an operand's size against the field's, so a part of a field is read with
; `byte ptr` or `word ptr`. Included by GFXMODE, GFXRECT and the four GFXBLT modules.
BLTREQ		struc
BLTREQ_SRC_PAGE	dw	?	; +00: source page number (a source in a page)
BLTREQ_SRC_PTR	dd	?	; +02: far pointer to the source image, loaded with lds when the source is memory
BLTREQ_SRC_X	dw	?	; +06: source x, scaled into _blt_src_x
BLTREQ_SRC_Y	dw	?	; +08: source y, scaled into _blt_src_y
BLTREQ_SRC_W	dw	?	; +0A: source image width, scaled into _blt_src_stride when the source is memory
BLTREQ_SRC_H	dw	?	; +0C: source image height, scaled into _blt_src_h when the source is memory
BLTREQ_DST_PAGE	dw	?	; +0E: destination page number, index into _screen_pages
BLTREQ_DST_PTR	dd	?	; +10: far pointer to the destination, loaded with les when the destination is memory
BLTREQ_DST_X	dw	?	; +14: destination x, scaled into _blt_dst_x
BLTREQ_DST_Y	dw	?	; +16: destination y, scaled into _blt_dst_y
BLTREQ_DST_W	dw	?	; +18: destination width, scaled into _blt_dst_stride when the destination is memory
BLTREQ_DST_H	dw	?	; +1A: destination height, scaled into _blt_dst_h when the destination is memory
BLTREQ_OP	dw	?	; +1C: draw operation word with the flag bits _blt_setup tests and clears
BLTREQ_W	dw	?	; +1E: rectangle width, scaled into _blt_w
BLTREQ_H	dw	?	; +20: rectangle height, scaled into _blt_h
BLTREQ_COLOR0	db	?	; +22: fill colour of pixel column 0, tested against the plane bit for pattern bit 0
BLTREQ_COLOR1	db	?	; +23: fill colour of pixel column 1
BLTREQ_COLOR2	db	?	; +24: fill colour of pixel column 2
BLTREQ_COLOR3	db	?	; +25: fill colour of pixel column 3
BLTREQ		ends
BLTREQ_SRC_SKIP	equ	size BLTREQ	; +26: the word AFTER the record: lines added to the source y when flag 100h of the draw op is set
