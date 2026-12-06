; /* target: GFXTEXT */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (4), SPRITES (1); used by FARSTUBS (14).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXTEXT: the text renderer (proportional font, drawn into a screen page).
; Far entries (called from C): _font_set_far, _text_reset_far, _text_goto_far, _text_x_get_far,
; _text_y_get_far, _text_window_set_far, _text_page_set_far, _text_line_h_set_far,
; _text_colors_set_far, _text_putc_far, _text_print_far, _text_char_w_far, _text_str_w_far,
; _text_widest_char_far. A character is built in _text_glyph_buf (16 x 16 pixels, 8 bytes per
; row: for each 8-pixel column one byte per plane) by _text_char_planar and sent to the page with
; _blit_desc_draw_far (SPRITES). _text_color_fns and _text_char_fns are indexed by _video_mode:
; modes 1, 2 and 5 go to the planar routines, modes 0, 3, 4 to a bare retn.
; Font, as the code reads it: +0 first character, +1 last character, +3 height, +4 spacing
; added to every width, +6 a table of big-endian word offsets (from the font's start) to the
; glyphs; a glyph is width, row count, first row, then the bitmap, (width+7)/8 bytes per row.
;
; One of the seven modules of the graphics driver segment at paragraph 0AB9h (GFXRECT, GFXMODE..GFXTEXT;
; each adds to S0AB9_TEXT, para public: the zero pads between them are TLINK's). Hand-written
; in the original; this source was generated from the EXE bytes and then named. The Lxxxx labels
; are segment offsets, and the jump tables in _DATA hold handler offsets in this segment as
; plain numbers. _video_mode: 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256 (the menu's
; order); _video_menu_far can only choose 1 or 2, which share every handler but the palette ones.
; Not live in this release: every handler and table entry for modes 0 (CGA), 3 (Tandy), 4 (MCGA)
; and 5 (VGA256). GFXMODE's _mode_avail is 0,1,1,0,0,0 and nothing writes it; the menu tests F2 and F3 only.
; Offers: _text_font, _text_font_seg, _text_fg_planes, _text_bg_planes, _text_glyph_buf, _text_win_x0,
;   _text_win_y0, _text_win_x1, _text_win_y1, _text_line_h, _text_page, _text_x, _text_y, _text_color_fns,
;   _text_char_fns, _page_blit_req, _text_char_w_far, _text_widest_char_far, _text_colors_set_far,
;   _font_set_far, _text_x_get_far, _text_y_get_far, _text_reset_far, _text_putc_far, _text_print_far,
;   _text_page_set_far, _text_window_set_far, _text_goto_far, _text_line_h_set_far, _text_str_w_far,
;   _text_glyph_blit, _font_glyph_ptr, _text_colors_planar, _text_color_to_planes, _text_clip_test,
;   _text_glyph_buf_clear, _text_glyph_setup, _text_glyph_edge_mask, _text_char_planar.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _screen_pages, _screen_pages_seg, _video_mode, _text_char_end_nop.
		include	BLITD.INC	; the blit descriptor that _text_glyph_blit fills: BLITD_* fields
; named constants (each proved by the code that uses it)
FONT_LAST_CHAR   	equ	1h	; font header: last character code, the upper bound of the character loops
FONT_HEIGHT      	equ	3h	; font header: height in rows; _font_set_far derives _text_line_h from it and the glyph blit uses it as the row count
FONT_SPACING     	equ	4h	; font header: spacing added to the glyph width to give the advance
GLYPH_HEADER_SIZE	equ	3h	; size of the glyph header (width, rows, first row): the bitmap follows it
TEXT_WIN_Y_MAX   	equ	0C7h	; bottom edge given to _text_window_set_far by _text_reset_far: the last line of a 200-line page
TEXT_WIN_X_MAX   	equ	13Fh	; right edge given to _text_window_set_far by _text_reset_far: the last pixel column of a 320-pixel page

		JUMPS




		extrn	_dosmem_alloc_far:far		; 0CD5:0000
		extrn	_farptr_norm_far:far		; 0CDA:0089
		extrn	_key_test_retf:far		; 0000:7BFA (near proc in _TEXT, called far)
		extrn	_kbd_flush_retf:far		; 0000:7BFE
		extrn	_blit_desc_draw_far:far		; 0CEC:2D15

_DATA		segment word public 'DATA'
		public	_text_font, _text_font_seg, _text_fg_planes, _text_bg_planes, _text_glyph_buf, _text_win_x0, _text_win_y0, _text_win_x1, _text_win_y1, _text_line_h, _text_page, _text_x, _text_y, _text_color_fns, _text_char_fns, _page_blit_req
		extrn	_screen_pages:word
		extrn	_screen_pages_seg:word
		extrn	_video_mode:word
_text_font		dw	00000h
_text_font_seg		dw	00000h
_text_fg_planes		dw	00000h,00000h,00000h,00000h	; foreground: one byte per plane, FFh if the colour has the plane
_text_bg_planes		dw	0000Fh,0000Fh,0000Fh,0000Fh	; background, the same way
_text_glyph_buf		dw	64 dup (0)	; the character being built: 16 rows of 8 bytes
; the clip window in pixels (a character outside it is not drawn) and the pen
_text_win_x0		dw	00000h
_text_win_y0		dw	00000h
_text_win_x1		dw	0013Fh
_text_win_y1		dw	000C7h
_text_line_h		dw	00008h	; font height + 2 (only the low byte is written)
_text_page		dw	00000h	; screen page to draw into (0 or 1)
_text_x		dw	0000Ah
_text_y		dw	0000Ah
; colour set per mode: 1, 2, 5 -> _text_colors_planar (14EFh); 0, 3, 4 -> retn (14EEh, 152Fh, 152Eh)
_text_color_fns		dw	offset text_color_cga,offset _text_colors_planar,offset _text_colors_planar,offset text_color_tandy,offset text_color_mcga,offset _text_colors_planar
; character draw per mode: 1, 2, 5 -> _text_char_planar (1607h); 0, 3, 4 -> retn (1606h, 16E2h, 16E1h)
_text_char_fns		dw	offset text_char_cga,offset _text_char_planar,offset _text_char_planar,offset text_char_tandy,offset text_char_mcga,offset _text_char_planar
_page_blit_req		dw	12 dup (0)	; the descriptor _text_glyph_blit hands to _blit_desc_draw_far
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_text_char_end_nop:near
; _text_char_w_far: AL = character -> AX = its advance (glyph width + the font's spacing). No range check.
		public	_text_char_w_far
_text_char_w_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_text_font
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		call	near ptr _font_glyph_ptr
		xor	ax,ax
		mov	al,[si]
		add	al,es:[di+FONT_SPACING]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_char_w_far	endp

; _text_widest_char_far: -> AL = the character with the largest advance, over first..last inclusive.
; In the loop DH = the character tried, DL = the largest advance so far, CL = its character; of equal
; advances the first character wins (jbe). The loop labels of the short text routines are named
; (widest_next, widest_keep, putc_done, print_next, print_done, page_set_done, str_w_next, str_w_done).
		public	_text_widest_char_far
_text_widest_char_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_text_font
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		xor	dl,dl
		mov	al,es:[di]
		mov	cl,al
widest_next:	; the width of character dh; a wider one than dl is kept (dl the width, cl the character)
		mov	dh,al
		push	cs
		call	near ptr _text_char_w_far
		cmp	al,dl
		jbe	short widest_keep
		mov	dl,al
		mov	cl,dh
widest_keep:	; the next character, up to the font's last
		mov	al,dh
		inc	al
		cmp	al,es:[di+FONT_LAST_CHAR]
		jbe	widest_next
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		mov	al,cl
		ret
_text_widest_char_far	endp

; _text_colors_set_far: AX = foreground colour, DX = background colour; per mode through _text_color_fns.
		public	_text_colors_set_far
_text_colors_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_text_color_fns]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_colors_set_far	endp

; _font_set_far: DX:AX = font -> _text_font; _text_line_h = font height + 2.
		public	_font_set_far
_font_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_text_font_seg,dx
		mov	ds:_text_font,ax
		mov	di,offset DGROUP:_text_font
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		mov	al,es:[di+FONT_HEIGHT]
		add	al,2
		mov	byte ptr ds:_text_line_h,al
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_font_set_far	endp

; _text_x_get_far: -> AX = _text_x.
		public	_text_x_get_far
_text_x_get_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_text_x
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_x_get_far	endp

; _text_y_get_far: -> AX = _text_y.
		public	_text_y_get_far
_text_y_get_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_text_y
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_y_get_far	endp

; _text_reset_far: the defaults: pen at (10,10), window 0,0-319,199, page 0, line height 8, colours 15 on 0.
; The near calls to far procs are each preceded by a push cs.
		public	_text_reset_far
_text_reset_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,0Ah
		mov	dx,0Ah
		push	cs
		call	near ptr _text_goto_far
		mov	ax,0
		mov	bx,0
		mov	cx,TEXT_WIN_X_MAX
		mov	dx,TEXT_WIN_Y_MAX
		push	cs
		call	near ptr _text_window_set_far
		mov	bx,0
		push	cs
		call	near ptr _text_page_set_far
		mov	al,8
		push	cs
		call	near ptr _text_line_h_set_far
		mov	ax,0Fh
		mov	dx,0
		push	cs
		call	near ptr _text_colors_set_far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_reset_far	endp

; _text_putc_far: AL = character: draws it at the pen and advances the pen (per mode through
; _text_char_fns). Characters outside the font are skipped; note that the font's last character is
; skipped too (jae), while _text_widest_char_far and the font header count it in (jbe).
		public	_text_putc_far
_text_putc_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_text_font
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		cmp	al,es:[di]
		jb	short putc_done
		cmp	al,es:[di+FONT_LAST_CHAR]
		jae	short putc_done	; the last character itself is rejected
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_text_char_fns]
putc_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_putc_far	endp

; _text_print_far: DX:AX = zero-terminated string: _text_putc_far for every character.
		public	_text_print_far
_text_print_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	ds,dx
		mov	si,ax
print_next:	; one character of the string; 0 ends it
		mov	al,[si]
		cmp	al,0
		je	short print_done
		push	cs
		call	near ptr _text_putc_far
		inc	si
		jmp	print_next
print_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_print_far	endp

; _text_page_set_far: BX = page (0 or 1; above 1: ignored) -> _text_page.
; The test is signed (jg): a negative page number is stored as it is.
		public	_text_page_set_far
_text_page_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,1
		jg	short page_set_done
		mov	ax,DGROUP
		mov	ds,ax
		mov	ds:_text_page,bx
page_set_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_page_set_far	endp

; _text_window_set_far: AX, BX = left, top; CX, DX = right, bottom (pixels, inclusive) -> the clip window.
		public	_text_window_set_far
_text_window_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	ds:_text_win_x0,ax
		mov	ds:_text_win_y0,bx
		mov	ds:_text_win_x1,cx
		mov	ds:_text_win_y1,dx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_window_set_far	endp

; _text_goto_far: AX = x, DX = y -> the pen.
		public	_text_goto_far
_text_goto_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_text_y,dx
		mov	ds:_text_x,ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_goto_far	endp

; _text_line_h_set_far: AL -> low byte of _text_line_h.
		public	_text_line_h_set_far
_text_line_h_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	byte ptr ds:_text_line_h,al
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_line_h_set_far	endp

; _text_str_w_far: DX:AX = zero-terminated string -> AX = the sum of its characters' advances.
		public	_text_str_w_far
_text_str_w_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	ds,dx
		mov	si,ax
		xor	cx,cx
str_w_next:	; one character: its width is added to cx; 0 ends the string
		mov	al,[si]
		cmp	al,0
		je	short str_w_done
		push	cs
		call	near ptr _text_char_w_far
		add	cx,ax
		inc	si
		jmp	str_w_next
str_w_done:	; ax = the sum; restore and return far
		mov	ax,cx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_str_w_far	endp

; _text_glyph_blit: fills _page_blit_req and calls _blit_desc_draw_far. In: AX = byte offset in the page,
; BL, BH = the source and destination strides (2 and 40 from the caller; 40 = bytes per page row), CL = width in
; bytes, CH = rows, DL = x and 7 (bit shift), DS = DGROUP. Descriptor: +0 far pointer to _text_glyph_buf,
; +8 far pointer into the page _text_page, +10h width, +12h rows, +16h shift.
		public	_text_glyph_blit
_text_glyph_blit	proc	far
		mov	si,offset DGROUP:_page_blit_req
		mov	word ptr [si+BLITD_SRC],offset DGROUP:_text_glyph_buf
		mov	word ptr [si+BLITD_SRC+2],ds
		mov	bp,ds:_text_page
		shl	bp,1
		shl	bp,1
		add	ax,word ptr ds:[bp+_screen_pages]
		mov	word ptr [si+BLITD_DST],ax
		mov	ax,word ptr ds:[bp+_screen_pages_seg]
		mov	word ptr [si+BLITD_DST+2],ax
		xor	ax,ax
		mov	al,bl
		mov	[si+BLITD_SRC_STRIDE],ax
		mov	al,bh
		mov	[si+BLITD_DST_STRIDE],ax
		mov	al,cl
		mov	[si+BLITD_WIDTH],ax
		mov	al,ch
		mov	[si+BLITD_ROWS],ax
		mov	[si+BLITD_SHIFT],dl
		mov	dx,ds
		mov	ax,si
		call	far ptr _blit_desc_draw_far
		retn
_text_glyph_blit	endp

; _font_glyph_ptr: In: AL = character, ES:DI = font. Out: DS:SI = the glyph (DS = font segment). AX, BX
; destroyed.
		public	_font_glyph_ptr
_font_glyph_ptr	proc	far
		sub	al,es:[di]
		xor	ah,ah
		shl	ax,1
		mov	bx,es
		mov	ds,bx
		mov	si,di
		add	si,6
		add	si,ax
		mov	ax,[si]
		xchg	ah,al	; the offsets are stored high byte first
		add	ax,di
		mov	si,ax
		retn
text_color_cga:	; video mode 0: nothing
		retn
_font_glyph_ptr	endp

; _text_colors_planar (14EFh; modes 1, 2, 5): AX = foreground, DX = background -> _text_fg_planes,
; _text_bg_planes.
		public	_text_colors_planar
_text_colors_planar	proc	far
		mov	si,offset DGROUP:_text_fg_planes
		call	near ptr _text_color_to_planes
		mov	si,offset DGROUP:_text_bg_planes
		mov	ax,dx
		call	near ptr _text_color_to_planes
		jmp	short planes_done
_text_colors_planar	endp

; _text_color_to_planes: AX = colour, DS:SI -> four bytes: byte n = FFh if bit n of the colour is set, else 0.
		public	_text_color_to_planes
_text_color_to_planes	proc	far
		mov	word ptr [si],0
		mov	word ptr [si+2],0
		test	ax,1
		je	short planes_bit1
		mov	byte ptr [si],0FFh
planes_bit1:	; bit 1 of the colour: the second plane byte FFh
		test	ax,2
		je	short planes_bit2
		mov	byte ptr [si+1],0FFh
planes_bit2:	; bit 2: the third plane byte
		test	ax,4
		je	short planes_bit3
		mov	byte ptr [si+2],0FFh
; oddity of the original: this je jumps to the next instruction (no effect; the flags are still those of
; the test above)
		je	short planes_bit3
planes_bit3:	; bit 3: the fourth plane byte
		test	ax,8
		je	short planes_done
		mov	byte ptr [si+3],0FFh
planes_done:	; return
		retn
text_color_mcga:	; video mode 4
		retn	; 152Eh: mode 4: nothing
text_color_tandy:	; video mode 3
		retn	; 152Fh: mode 3: nothing
_text_color_to_planes	endp

; _text_clip_test: In: AX = x, DX = y, BH = width, BL = height (pixels), DS = DGROUP. Out: carry set if the
; box is not wholly inside the clip window. AX, DX kept.
		public	_text_clip_test
_text_clip_test	proc	far
		push	ax
		push	dx
		cmp	ax,ds:_text_win_x0
		jl	short clip_out
		add	al,bh	; AX = x + width - 1 (16-bit add done by hand)
		jae	short clip_x_end
		inc	ah
clip_x_end:	; the right edge against _text_win_x1, then the top against _text_win_y0
		dec	ax
		cmp	ax,ds:_text_win_x1
		jg	short clip_out
		cmp	dx,ds:_text_win_y0
		jl	short clip_out
		add	dl,bl	; DX = y + height - 1
		jae	short clip_y_end
		inc	dh
clip_y_end:	; the bottom edge against _text_win_y1; inside: carry clear
		dec	dx
		cmp	dx,ds:_text_win_y1
		jg	short clip_out
		clc
		jmp	short clip_ret
clip_out:	; outside: carry set
		stc
clip_ret:	; restore dx and ax
		pop	dx
		pop	ax
		retn
_text_clip_test	endp

; _text_glyph_buf_clear: fills the 128 bytes of _text_glyph_buf with the background (4 plane bytes x 32).
		public	_text_glyph_buf_clear
_text_glyph_buf_clear	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		mov	si,offset DGROUP:_text_bg_planes
		mov	di,offset DGROUP:_text_glyph_buf
		mov	cx,80h
		shr	cx,1
		shr	cx,1
gbuf_fill:	; four bytes a turn, 20h turns
		mov	ax,[si]
		mov	[di],ax
		mov	ax,[si+2]
		mov	[di+2],ax
		add	di,4
		loop	gbuf_fill
		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_text_glyph_buf_clear	endp

; _text_glyph_setup: In: AL = character, ES:DI = font. Clears the buffer and finds the glyph. Out: AL = font
; byte +2, BL = font height, BH = advance (width + spacing), CL = glyph width, DL = glyph rows, DH = first
; row, DS:SI = bitmap, ES = DGROUP, ES:DI = _text_glyph_buf, BP = offset _text_fg_planes.
		public	_text_glyph_setup
_text_glyph_setup	proc	far
		call	near ptr _text_glyph_buf_clear
		call	near ptr _font_glyph_ptr
		mov	al,es:[di+2]
		mov	bl,es:[di+FONT_HEIGHT]
		mov	bh,[si]
		mov	cl,bh
		add	bh,es:[di+FONT_SPACING]
		mov	dl,[si+1]
		mov	dh,[si+2]
		add	si,GLYPH_HEADER_SIZE
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	es,bp
		mov	bp,offset DGROUP:_text_fg_planes
		mov	di,offset DGROUP:_text_glyph_buf
		pop	ds
		retn
_text_glyph_setup	endp

; _text_glyph_edge_mask: In: CL = glyph width, BH = advance, BL = rows, ES:DI = _text_glyph_buf. In the
; 8-pixel column number width/8, for BL rows, keeps the left (advance and 7) pixels of the four plane
; bytes and clears the rest (colour 0); nothing if the advance is a multiple of 8. All registers kept.
		public	_text_glyph_edge_mask
_text_glyph_edge_mask	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		xor	ch,ch
		shr	cx,1
		shr	cx,1
		shr	cx,1
		shl	cx,1
		shl	cx,1
		add	di,cx	; 4 plane bytes per 8-pixel column
		mov	cl,bh
		and	cl,7
		xor	al,al
		jcxz	short edge_done
edge_mask_bit:	; one more bit set from the left of the mask, cl times
		stc
		rcr	al,1	; AL = mask with the left CL bits set
		loop	edge_mask_bit
		mov	cx,4
edge_row:	; one row of the buffer: bl rows left
		cmp	bl,0
		je	short edge_done
		dec	bl
edge_plane:	; the mask is and-ed into the first byte of each of the four planes; then 8 bytes on, the next row
		and	es:[di],al
		inc	di
		loop	edge_plane
		mov	cx,4
		sub	di,cx
		add	di,8
		jmp	edge_row
edge_done:	; restore
		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
text_char_cga:	; video mode 0: nothing
		retn
_text_glyph_edge_mask	endp

; _text_char_planar (1607h; modes 1, 2, 5): draws character AL at the pen. Stages: build the glyph in
; _text_glyph_buf (background, edge mask, then the bitmap rows in the foreground colour), advance
; _text_x, test the box against the clip window, and blit the buffer to the page.
		public	_text_char_planar
_text_char_planar	proc	far
		call	near ptr _text_glyph_setup
		cmp	cl,0	; glyph of width 0: nothing drawn, pen not moved
		je	char_done
char_build:	; the edge mask, then di to the first row of the glyph in the buffer
		push	ax
		call	near ptr _text_glyph_edge_mask
		mov	al,8
		mul	dh	; skip to the glyph's first row (8 bytes per row)
		xor	ah,ah
		add	di,ax
		xor	ch,ch
		dec	cl
		shr	cx,1
		shr	cx,1
		shr	cx,1
		inc	cx
		mov	dh,cl	; DH = CX = bitmap bytes per row = (width - 1) / 8 + 1
		push	bx
char_row:	; one bitmap row: dl rows left
		cmp	dl,0
		je	short char_rows_done
		dec	dl
		push	di
		push	dx
char_byte:	; one bitmap byte, 8 pixels, into the four plane bytes of the buffer
		mov	al,[si]	; one bitmap byte = 8 pixels
		mov	bl,al
		mov	bh,al	; BX = the byte for both plane pairs
		mov	ax,es:[bp]
		and	ax,bx
		mov	dx,ax
		mov	ax,es:[bp+2]
		and	ax,bx
		or	dx,ax
		or	dh,dl
		mov	dl,dh
		not	dx	; DX = not (glyph bits that have a foreground plane), per byte
		cmp	dx,-1
		je	short char_byte_clear	; no foreground plane at these bits (colour 0 or an empty byte)
		mov	ax,es:[bp]
		and	ax,bx
; clear the glyph's coloured bits in all four planes, then set the foreground's planes
		and	es:[di],dx
		or	es:[di],ax
		mov	ax,es:[bp+2]
		and	ax,bx
		and	es:[di+2],dx
		or	es:[di+2],ax
		jmp	short char_byte_next
char_byte_clear:	; the glyph's bits cleared in all four planes
; foreground colour 0: clear the glyph's bits in all four planes
		not	bx
		and	es:[di],bx
		and	es:[di+2],bx
char_byte_next:	; the next bitmap byte; after the row, 8 buffer bytes on
		inc	si
		add	di,4
		loop	char_byte
		pop	dx
		mov	cl,dh
		pop	di
		add	di,8	; next buffer row
		jmp	char_row
; the box: x = _text_x (before the advance), y = _text_y - the value pushed above (font byte +2),
; BH = advance, BL = font height
char_rows_done:
		pop	bx
		mov	ax,DGROUP
		mov	ds,ax
		pop	dx
		xor	dh,dh
		neg	dx
		add	dx,ds:_text_y
		mov	ax,ds:_text_x
		add	byte ptr ds:_text_x,bh	; _text_x += advance (carry by hand)
		jae	short char_clip
		add	word ptr ds:_text_x,100h
char_clip:	; the clip test, then the blit of the buffer
		call	near ptr _text_clip_test
		jb	short char_done	; outside the clip window: not drawn (the pen has moved)
		shl	dx,1
		shl	dx,1
		shl	dx,1
		mov	cx,dx
		shl	cx,1
		shl	cx,1
		add	cx,dx	; CX = y * 40: the row's offset in the page
		mov	dx,ax
		and	dx,7	; DX = x and 7: shift within the byte
		shr	ax,1
		shr	ax,1
		shr	ax,1
		add	ax,cx	; AX = byte offset in the page
		dec	bh
		shr	bh,1
		shr	bh,1
		shr	bh,1
		inc	bh
		mov	cl,bh	; CL = width in bytes, CH = rows (font height)
		mov	ch,bl
		mov	bl,2
		mov	bh,28h	; 40 bytes per page row
		call	near ptr _text_glyph_blit
char_done:	; the end of the character
		call	_text_char_end_nop	; a retn in GFXMODE (no effect)
		retn
text_char_mcga:	; video mode 4
		retn	; 16E1h: mode 4: nothing
text_char_tandy:	; video mode 3
		retn	; 16E2h: mode 3: nothing
_text_char_planar	endp

S0AB9_TEXT	ends
		end
