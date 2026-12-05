; /* target: S0AB9G */
; /* opts: /ml */
; Seg 0AB9h was seven modules (S0AB9, S0AB9B-G), each adding to S0AB9_TEXT (para
; public: the zero pads between them are TLINK's) and each with its own _DATA tables. The
; description below was written for the whole segment.
; Graphics driver: the whole far code segment at paragraph 0AB9h (hand-written).
; EGA/VGA planar output (sequencer map mask at 3C4h, graphics controller at
; 3CEh, video memory at 0A000h, mode set through int 10h). Most entries are far
; routines called from the C wrappers in _TEXT (A93B8, A97A4, A7B4A); the
; drawing mode is set by patching opcodes in place: the stores of 21h, 09h and
; 31h make an `es: and/or/xor` instruction of a blit loop, and 9090h / 0D0F7h
; turn a `not ax` on and off. Per-mode handlers are called through near-offset
; tables in DGROUP (_rect_fill_mode_jt, _pal_store_jt ...). The few DGROUP data left unnamed are _g_<offset>.
; Generated from the EXE bytes (scratch/S0AB9/gen.py) and then named; the
; listing-style labels Lxxxx are segment offsets.
		JUMPS

; handler offsets in this segment, per video mode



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
_text_fg_planes		dw	00000h,00000h,00000h,00000h
_text_bg_planes		dw	0000Fh,0000Fh,0000Fh,0000Fh
_text_glyph_buf		dw	64 dup (0)
_text_win_x0		dw	00000h
_text_win_y0		dw	00000h
_text_win_x1		dw	0013Fh
_text_win_y1		dw	000C7h
_text_line_h		dw	00008h
_text_page		dw	00000h
_text_x		dw	0000Ah
_text_y		dw	0000Ah
_text_color_fns		dw	014EEh,014EFh,014EFh,0152Fh,0152Eh,014EFh
_text_char_fns		dw	01606h,01607h,01607h,016E2h,016E1h,01607h
_page_blit_req		dw	12 dup (0)
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_text_char_end_nop:near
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
		add	al,es:[di+4]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_char_w_far	endp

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
L12F1:
		mov	dh,al
		push	cs
		call	near ptr _text_char_w_far
		cmp	al,dl
		jbe	short L12FF
		mov	dl,al
		mov	cl,dh
L12FF:
		mov	al,dh
		inc	al
		cmp	al,es:[di+1]
		jbe	L12F1
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		mov	al,cl
		ret
_text_widest_char_far	endp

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
		mov	al,es:[di+3]
		add	al,2
		mov	byte ptr ds:_text_line_h,al
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_font_set_far	endp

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
		mov	cx,13Fh
		mov	dx,0C7h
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
		jb	short L13E6
		cmp	al,es:[di+1]
		jae	short L13E6
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_text_char_fns]
L13E6:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_putc_far	endp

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
L13F6:
		mov	al,[si]
		cmp	al,0
		je	short L1403
		push	cs
		call	near ptr _text_putc_far
		inc	si
		jmp	L13F6
L1403:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_print_far	endp

		public	_text_page_set_far
_text_page_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,1
		jg	short L141C
		mov	ax,DGROUP
		mov	ds,ax
		mov	ds:_text_page,bx
L141C:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_page_set_far	endp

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
L1477:
		mov	al,[si]
		cmp	al,0
		je	short L1486
		push	cs
		call	near ptr _text_char_w_far
		add	cx,ax
		inc	si
		jmp	L1477
L1486:
		mov	ax,cx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_text_str_w_far	endp

		public	_text_glyph_blit
_text_glyph_blit	proc	far
		mov	si,offset DGROUP:_page_blit_req
		mov	word ptr [si],offset DGROUP:_text_glyph_buf
		mov	[si+2],ds
		mov	bp,ds:_text_page
		shl	bp,1
		shl	bp,1
		add	ax,word ptr ds:[bp+_screen_pages]
		mov	[si+8],ax
		mov	ax,word ptr ds:[bp+_screen_pages_seg]
		mov	[si+0Ah],ax
		xor	ax,ax
		mov	al,bl
		mov	[si+0Ch],ax
		mov	al,bh
		mov	[si+0Eh],ax
		mov	al,cl
		mov	[si+10h],ax
		mov	al,ch
		mov	[si+12h],ax
		mov	[si+16h],dl
		mov	dx,ds
		mov	ax,si
		call	far ptr _blit_desc_draw_far
		retn
_text_glyph_blit	endp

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
		xchg	ah,al
		add	ax,di
		mov	si,ax
		retn
		retn
_font_glyph_ptr	endp

		public	_text_colors_planar
_text_colors_planar	proc	far
		mov	si,offset DGROUP:_text_fg_planes
		call	near ptr _text_color_to_planes
		mov	si,offset DGROUP:_text_bg_planes
		mov	ax,dx
		call	near ptr _text_color_to_planes
		jmp	short L152D
_text_colors_planar	endp

		public	_text_color_to_planes
_text_color_to_planes	proc	far
		mov	word ptr [si],0
		mov	word ptr [si+2],0
		test	ax,1
		je	short L1510
		mov	byte ptr [si],0FFh
L1510:
		test	ax,2
		je	short L1519
		mov	byte ptr [si+1],0FFh
L1519:
		test	ax,4
		je	short L1524
		mov	byte ptr [si+2],0FFh
		je	short L1524
L1524:
		test	ax,8
		je	short L152D
		mov	byte ptr [si+3],0FFh
L152D:
		retn
		retn
		retn
_text_color_to_planes	endp

		public	_text_clip_test
_text_clip_test	proc	far
		push	ax
		push	dx
		cmp	ax,ds:_text_win_x0
		jl	short L155B
		add	al,bh
		jae	short L153E
		inc	ah
L153E:
		dec	ax
		cmp	ax,ds:_text_win_x1
		jg	short L155B
		cmp	dx,ds:_text_win_y0
		jl	short L155B
		add	dl,bl
		jae	short L1551
		inc	dh
L1551:
		dec	dx
		cmp	dx,ds:_text_win_y1
		jg	short L155B
		clc
		jmp	short L155C
L155B:
		stc
L155C:
		pop	dx
		pop	ax
		retn
_text_clip_test	endp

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
L1575:
		mov	ax,[si]
		mov	[di],ax
		mov	ax,[si+2]
		mov	[di+2],ax
		add	di,4
		loop	L1575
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

		public	_text_glyph_setup
_text_glyph_setup	proc	far
		call	near ptr _text_glyph_buf_clear
		call	near ptr _font_glyph_ptr
		mov	al,es:[di+2]
		mov	bl,es:[di+3]
		mov	bh,[si]
		mov	cl,bh
		add	bh,es:[di+4]
		mov	dl,[si+1]
		mov	dh,[si+2]
		add	si,3
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	es,bp
		mov	bp,offset DGROUP:_text_fg_planes
		mov	di,offset DGROUP:_text_glyph_buf
		pop	ds
		retn
_text_glyph_setup	endp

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
		add	di,cx
		mov	cl,bh
		and	cl,7
		xor	al,al
		jcxz	short L15FC
L15DD:
		stc
		rcr	al,1
		loop	L15DD
		mov	cx,4
L15E5:
		cmp	bl,0
		je	short L15FC
		dec	bl
L15EC:
		and	es:[di],al
		inc	di
		loop	L15EC
		mov	cx,4
		sub	di,cx
		add	di,8
		jmp	L15E5
L15FC:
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
		retn
_text_glyph_edge_mask	endp

		public	_text_char_planar
_text_char_planar	proc	far
		call	near ptr _text_glyph_setup
		cmp	cl,0
		je	L16DD
L1612:
		push	ax
		call	near ptr _text_glyph_edge_mask
		mov	al,8
		mul	dh
		xor	ah,ah
		add	di,ax
		xor	ch,ch
		dec	cl
		shr	cx,1
		shr	cx,1
		shr	cx,1
		inc	cx
		mov	dh,cl
		push	bx
L162C:
		cmp	dl,0
		je	short L168A
		dec	dl
		push	di
		push	dx
L1635:
		mov	al,[si]
		mov	bl,al
		mov	bh,al
		mov	ax,es:[bp]
		and	ax,bx
		mov	dx,ax
		mov	ax,es:[bp+2]
		and	ax,bx
		or	dx,ax
		or	dh,dl
		mov	dl,dh
		not	dx
		cmp	dx,-1
		je	short L1672
		mov	ax,es:[bp]
		and	ax,bx
		and	es:[di],dx
		or	es:[di],ax
		mov	ax,es:[bp+2]
		and	ax,bx
		and	es:[di+2],dx
		or	es:[di+2],ax
		jmp	short L167B
L1672:
		not	bx
		and	es:[di],bx
		and	es:[di+2],bx
L167B:
		inc	si
		add	di,4
		loop	L1635
		pop	dx
		mov	cl,dh
		pop	di
		add	di,8
		jmp	L162C
L168A:
		pop	bx
		mov	ax,DGROUP
		mov	ds,ax
		pop	dx
		xor	dh,dh
		neg	dx
		add	dx,ds:_text_y
		mov	ax,ds:_text_x
		add	byte ptr ds:_text_x,bh
		jae	short L16A8
		add	word ptr ds:_text_x,100h
L16A8:
		call	near ptr _text_clip_test
		jb	short L16DD
		shl	dx,1
		shl	dx,1
		shl	dx,1
		mov	cx,dx
		shl	cx,1
		shl	cx,1
		add	cx,dx
		mov	dx,ax
		and	dx,7
		shr	ax,1
		shr	ax,1
		shr	ax,1
		add	ax,cx
		dec	bh
		shr	bh,1
		shr	bh,1
		shr	bh,1
		inc	bh
		mov	cl,bh
		mov	ch,bl
		mov	bl,2
		mov	bh,28h
		call	near ptr _text_glyph_blit
L16DD:
		call	_text_char_end_nop
		retn
		retn
		retn
_text_char_planar	endp

S0AB9_TEXT	ends
		end
