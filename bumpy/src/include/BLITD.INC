; BLITD.INC: the blit descriptor that _blit_desc_draw_far and the sprite blits of SPRITES.ASM take
; (SI points at it in cga_blit, _ega_blit and _tdy_blit). SPRITES.ASM keeps one in _DATA, _blit_desc and the
; variables after it, in this order; GFXTEXT.ASM fills _page_blit_req as one for a glyph. The fields are
; plain offsets; TASM checks an operand's size against the field's. Included by SPRITES and GFXTEXT.
BLITD		struc
BLITD_SRC	dd	?	; +00: far pointer to the source image (_blit_desc, _blit_src_seg), loaded with les bp
BLITD_MASK	dd	?	; +04: far pointer to the mask (_blit_mask_off, _blit_mask_seg), loaded with les bp by the CGA blit
BLITD_DST	dd	?	; +08: far pointer to the destination (_blit_dst_off, _blit_dst_seg), loaded with lds si
BLITD_SRC_STRIDE	dw	?	; +0C: _blit_src_stride: the sprite's width in bytes (a row of the source)
BLITD_DST_STRIDE	dw	?	; +0E: _blit_dst_stride: bytes per row of the page (CGA_ROW_BYTES, EGA_ROW_BYTES, TDY_ROW_BYTES)
BLITD_WIDTH	dw	?	; +10: _blit_width: bytes drawn per row
BLITD_ROWS	dw	?	; +12: _blit_rows, loaded into blt_rows_left
		db	?	; +14: not read
BLITD_MODE	db	?	; +15: _blit_mode, the index into the step-mode table
BLITD_SHIFT	db	?	; +16: _blit_shift, loaded into blt_x_shift
BLITD_CLIP_FLAGS	db	?	; +17: the low byte of _blit_clip_flags, loaded into blt_clip_bits
BLITD		ends
