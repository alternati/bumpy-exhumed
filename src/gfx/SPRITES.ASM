; /* target: SPRITES */
; /* opts: /ml */
; Sprite and blit drivers (CGA, EGA/VGA, Tandy): the whole far code segment at paragraph 0CECh.
; Far entries, called by SPEAKER's C wrappers: _sprite_bank_fixup_far, _blit_desc_draw_far,
; _rect_show_far, _sprite_list_draw_far, _clip_rect_set_far, _draw_page_set_far,
; _sprite_list_prep_far, _flip_table_init_far and _sprite_draw_far. The first five dispatch by
; _video_mode through T2D09..T2DC6 to the per-mode handlers: cga_* with L006A, L0228, L0262 and
; L048E (mode 0); ega_* with L0C33, L0C34, L0DEF and L0E29 (modes 1 and 2: EGA and VGA share
; every handler); _tdy_blit and the L25E6.. group (mode 3, Tandy). The handlers (_ega_blit,
; _tdy_blit and the cga_*/ega_* labels) are declared 'label far' but are called near and end in retn.
; NOT LIVE IN THIS RELEASE: only video modes 1 (EGA) and 2 (VGA) can be chosen. GFXMODE's
; _mode_avail is 0,1,1,0,0,0, nothing writes it, and _video_menu_far tests F2 and F3 only. So the CGA
; code (mode 0: _cga_rect_show to the end of L048E's blitters) and the Tandy code (mode 3: L25E6 to
; _tdy_blit) are never reached, nor is the abort L0C24 (mode 4) or the retn of mode 5. Forced by a poke
; mode 0 draws into BIOS mode 0Dh with no palette (a black screen) and mode 3 sets no mode
; at all. The latent bugs noted in those handlers cannot show.
; The blitters patch their own code: the 'mov ax,0 / jmp ax'
; at L051D, L08B5, L08D6, L053E, L25E1 and L2BE3 get handler offsets from the
; tables at the end (T3217...T333B). cs: variables live at w_0DED, w_11D5 and b_320E.
		JUMPS
_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

S0CEC_TEXT	segment para public 'CODE'
		assume	cs:S0CEC_TEXT, ds:DGROUP

_DATA		segment
		extrn	_video_mode:word
		extrn	_screen_pages:word
		public	_draw_page_ptr, _draw_page_ptr_seg, _draw_base_off, _draw_base_seg, _spr_src_off, _spr_dst_off
		public	_cga_mask_seg_add, _spr_work_ptr, _spr_work_buf, _flip_table, _spr_one_list, _spr_one_list_seg
		public	_cga_color_map, _sprite_list, _sprite_list_seg, _clip_left, _clip_x2_or_w, _clip_top
		public	_clip_y2_or_h, _clip_w_or_x2, _clip_h_or_y2, _spr_dst_col, _spr_dst_row, _spr_skip_rows
		public	_spr_skip_cols, _spr_col, _spr_row, _blit_desc, _blit_src_seg, _blit_mask_off
		public	_blit_mask_seg, _blit_dst_off, _blit_dst_seg, _blit_src_stride, _blit_dst_stride, _blit_width
		public	_blit_rows, _blit_mode, _blit_shift, _blit_clip_flags
; DS:567C-56DD: near tables used only by GFXRECT (the graphics segment): offsets of GFXRECT
; code (mov ax,[bx+_blt_pm_op_jt]; call [bx+_blt_pm_mode_jt]; call [si+_blt_pp_mode_jt]) and EGA graphics
; controller index/value words (_blt_pm_vga_regs, _blt_pp_vga_regs). DS:567C itself is not referenced.
_draw_page_ptr		dd	_screen_pages		; far pointer to _screen_pages
_draw_page_ptr_seg		equ	word ptr _draw_page_ptr+2	; its segment word
_draw_base_off		dw	00000h
_draw_base_seg		dw	00000h
_spr_src_off		dw	00000h
_spr_dst_off		dw	00000h,00000h
_cga_mask_seg_add		dw	00000h
_spr_work_ptr		dw	offset DGROUP:_spr_work_buf	; near pointer to the 4 KB buffer below
_spr_work_buf		dw	2048 dup (0)
_flip_table		dw	128 dup (0)
_spr_one_list		dw	00000h
_spr_one_list_seg		dw	0000h
		db	000h,000h,000h,000h,001h
_cga_color_map		dw	00003h,00000h,00003h,00101h,00103h,00202h,00100h,00302h
_sprite_list		label	dword
		dw	00000h
_sprite_list_seg		dw	00000h
_clip_left		dw	00000h
_clip_x2_or_w		dw	00028h
_clip_top		dw	00000h
_clip_y2_or_h		dw	000C8h
_clip_w_or_x2		dw	00028h
_clip_h_or_y2		dw	000C8h
_spr_dst_col		dw	00000h
_spr_dst_row		dw	00000h
_spr_skip_rows		dw	00000h
_spr_skip_cols		dw	00000h
_spr_col		dw	00000h
_spr_row		dw	00000h
_blit_desc		dw	00000h
_blit_src_seg		dw	00000h
_blit_mask_off		dw	00000h
_blit_mask_seg		dw	00000h
_blit_dst_off		dw	00000h
_blit_dst_seg		dw	00000h
_blit_src_stride		dw	00000h
_blit_dst_stride		dw	00000h
_blit_width		dw	00000h
_blit_rows		dw	0000h
		db	000h
_blit_mode		db	000h
_blit_shift		db	000h
_blit_clip_flags		dw	00000h
_DATA		ends

		public	_cga_rect_show
		public	_cga_spr_list_set
		public	_cga_spr_list_draw
		public	_cga_spr_clip
		public	_cga_spr_draw
		public	_ega_spr_image_fixup
		public	_ega_spr_list_set
		public	_ega_spr_list_draw
		public	_ega_spr_clip
		public	_ega_spr_draw
		public	_ega_blit
		public	_tdy_blit
		public	_sprite_bank_fixup_far
		public	_blit_desc_draw_far
		public	_rect_show_far
		public	_sprite_list_draw_far
		public	_clip_rect_set_far
		public	_draw_page_set_far
		public	_sprite_list_prep_far
		public	_flip_table_init_far
		public	_sprite_draw_far

; ---- CGA (video mode 0): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
; _cga_rect_show (called near): copies a rectangle (x [bp+4..6], y [bp+8..10]) of the draw
; page to video memory at B800h, even and odd rows interleaved. L006A, L0228 and L0262 below
; are the CGA sprite bank fixup, clip setup and list walker (reached through T2D09..T2DC6).
_cga_rect_show	label	far
		mov	cx,[bp+6]
		shr	cx,1
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+4]
		shr	di,1
		shr	di,1
		and	di,-2
		sub	cx,di
		add	cx,1
		shr	cx,1
		mov	bx,[bp+8]
		and	bx,-2
		mov	dx,[bp+0Ah]
		sub	dx,bx
		shr	dx,1
		mov	ax,0B800h
		mov	es,ax
		mov	al,28h
		mul	bl
		mov	bx,cx
; original's bug (latent: the menu only selects EGA/VGA): the source is the address of _draw_base_off,
; not the page offset it holds.
		mov	si,offset _draw_base_off
		add	si,di
		add	di,ax
		add	ax,ax
		add	si,ax
		mov	ax,bx
		add	ax,ax
		mov	bp,50h
L0048:
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,1000h
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		sub	di,1000h
		add	di,bp
		add	si,bp
		dec	dx
		jne	L0048
		retn
; L006A (es:di -> sprite bank): CGA sprite_bank_fixup: turns each entry's big-endian 32-bit
; offset into a far pointer relative to es; stops at a zero entry.
L006A:
		mov	ax,es
		mov	bx,es:[di]
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short L00A9
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		add	di,4
		jmp	L006A
L00A9:
		retn
; dead code: nothing reaches this (to L0228): three C-callable image converters.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		lds	si,[bp+4]
		les	di,[bp+8]
		mov	ax,[si-4]
		mov	bx,[si-2]
		mul	bx
		shr	ax,1
		shr	ax,1
		mov	cx,ax
L00C6:
		push	cx
		mov	al,es:[di]
		mov	ah,es:[di+2]
		mov	bl,es:[di+4]
		mov	bh,es:[di+6]
		mov	cx,8
		xor	si,si
		xor	dx,dx
L00DD:
		xor	bp,bp
		shl	bh,1
		rcl	bp,1
		shl	bl,1
		rcl	bp,1
		shl	ah,1
		rcl	bp,1
		shl	al,1
		rcl	bp,1
		add	bp,offset _cga_color_map
		shl	si,1
		shl	si,1
		shl	dx,1
		shl	dx,1
		cmp	bp,offset _cga_color_map
		mov	bp,[bp]
		je	short L010B
		and	bp,3
		or	si,bp
		jmp	short L0110
L010B:
		and	bp,3
		or	dx,bp
L0110:
		loop	L00DD
		mov	al,es:[di+1]
		mov	ah,es:[di+3]
		mov	bl,es:[di+5]
		mov	bh,es:[di+7]
		mov	es:[di],si
		not	dx
		mov	es:[di+2],dx
		mov	cx,8
		xor	si,si
		xor	dx,dx
L0132:
		xor	bp,bp
		shl	bh,1
		rcl	bp,1
		shl	bl,1
		rcl	bp,1
		shl	ah,1
		rcl	bp,1
		shl	al,1
		rcl	bp,1
		add	bp,offset _cga_color_map
		shl	si,1
		shl	si,1
		shl	dx,1
		shl	dx,1
		cmp	bp,offset _cga_color_map
		mov	bp,[bp]
		je	short L0160
		and	bp,3
		or	si,bp
		jmp	short L0165
L0160:
		and	bp,3
		or	dx,bp
L0165:
		loop	L0132
		mov	es:[di+4],si
		not	dx
		mov	es:[di+6],dx
		add	di,8
		pop	cx
		dec	cx
		je	short L017B
		jmp	L00C6
L017B:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; dead code: the second converter.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		lds	si,[bp+4]
		les	di,[bp+8]
		mov	bx,si
		mov	al,[si-4]
		mov	ah,[si-2]
		mul	ah
		shr	ax,1
		shr	ax,1
		add	si,ax
		mov	cx,ax
L01A2:
		push	cx
		mov	ah,[bx]
		inc	bx
		mov	cx,8
L01A9:
		xor	al,al
		shl	ah,1
		jae	short L01B0
		lodsb
L01B0:
		stosb
		loop	L01A9
		pop	cx
		loop	L01A2
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; dead code: the third converter.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		les	di,[bp+4]
		lds	si,[bp+8]
		mov	bx,di
		mov	al,es:[di-4]
		mov	ah,es:[di-2]
		mul	ah
		shr	ax,1
		shr	ax,1
		add	di,ax
		mov	cx,ax
L01DF:
		push	cx
		push	bx
		mov	ax,[si]
		mov	bx,[si+2]
		mov	cx,[si+4]
		mov	dx,[si+6]
		mov	[si+1],cl
		mov	[si+2],ah
		mov	[si+3],ch
		mov	[si+4],bl
		mov	[si+5],dl
		mov	[si+6],bh
		pop	bx
		xor	ax,ax
		mov	cx,8
L0204:
		shl	ah,1
		lodsb
		or	al,al
		je	short L020F
		stosb
		or	ah,1
L020F:
		loop	L0204
		mov	es:[bx],ah
		inc	bx
		pop	cx
		loop	L01DF
		mov	si,[bp+4]
		sub	di,si
		mov	ax,di
		xor	dx,dx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; L0228: CGA clip_rect_set. It reads the arguments as left, right, top, bottom, as the Tandy
; L283D does (EGA's L0DEF reads left, top, right, bottom).
L0228:
		mov	cx,[bp+6]
		shr	cx,1
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+4]
		shr	di,1
		shr	di,1
		and	di,-2
		mov	_clip_w_or_x2,cx
		sub	cx,di
		mov	_clip_left,di
		mov	_clip_x2_or_w,cx
		mov	di,[bp+8]
		mov	_clip_top,di
		mov	cx,[bp+0Ah]
		mov	_clip_h_or_y2,cx
		sub	cx,di
		mov	_clip_y2_or_h,cx
		retn
; L0262: CGA sprite_list_draw (list pointer at [bp+4]). original's bug (latent: the menu only selects EGA/VGA):
; it ends in retf though _sprite_list_draw_far calls it near (the EGA twin L0E29 ends in retn).
; Seen with _video_mode forced to 0 after the menu: the title picture shows (no sprite list), then
; the first sprite_draw of menu_run never returns. The retf pops the near return IP and, as CS, the es
; that _sprite_list_draw_far pushed, so execution leaves the code segment. Only the timer's counters
; still change; no key is read. CGA is not just unoffered: it cannot pass the main menu.
; Confirmed with breaks (tools/walker_ret.py): held at L0262 the stack holds 2D96h (the return
; address in _sprite_list_draw_far) and above it the pushed es (DGROUP); let go, the game is next held at
; DGROUP:2D96h, in the data, and never after the call. The EGA/VGA twin comes back to the caller.
L0262:
		les	bx,[bp+4]
		or	bx,bx
		je	short L026C
		call	near ptr _cga_spr_list_set
L026C:
		retf

; _cga_spr_list_set (called near, es:bx = object list): stores it in _sprite_list and draws it.
_cga_spr_list_set	label	far
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	word ptr _sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short L0280
		call	near ptr _cga_spr_list_draw
L0280:
		retn

; _cga_spr_list_draw (called near): walks the object list at _sprite_list, clips and draws each object.
_cga_spr_list_draw	label	far
		les	bx,dword ptr _sprite_list
L0285:
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short L0295
		push	bx
		mov	si,offset _draw_base_off
		jmp	short L029B
L0295:
		jmp	L0313
L0298:
		jmp	L030B
L029B:
		mov	al,es:[di+0Ah]
		test	al,80h
		je	L0298
		mov	ax,es:[di]
		sub	ax,es:[di+14h]
		mov	bx,ax
		and	bx,3
		add	bx,bx
		mov	byte ptr _blit_shift,bl
		sar	ax,1
		sar	ax,1
		mov	word ptr _spr_col,ax
		mov	ax,es:[di+2]
		sub	ax,es:[di+16h]
		mov	word ptr _spr_row,ax
		mov	dx,word ptr _clip_h_or_y2
		mov	ax,word ptr _spr_row
		cmp	dx,ax
		jle	short L0309
		mov	dx,word ptr _clip_w_or_x2
		mov	ax,word ptr _spr_col
		cmp	dx,ax
		jle	short L0309
		mov	dx,ax
		mov	ax,es:[di+10h]
		add	dx,ax
		js	L0298
		mov	ax,word ptr _clip_left
		cmp	dx,ax
		jle	short L0309
		mov	ax,word ptr _spr_row
		mov	dx,ax
		mov	ax,es:[di+12h]
		add	dx,ax
		js	short L0309
		mov	ax,word ptr _clip_top
		cmp	dx,ax
		jle	short L0309
		push	bx
		push	di
		call	near ptr _cga_spr_draw
		pop	di
		pop	bx
L0309:
		jmp	L0298
L030B:
		pop	bx
		pop	es
		add	bx,4
		jmp	L0285
L0313:
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into _cga_spr_clip).
		test	byte ptr es:[di+0Ah],80h
		jne	short L031F
L031C:
		jmp	L0395
L031F:
		mov	ax,word ptr _spr_col
		add	ax,es:[di+10h]
		js	L031C
		cmp	ax,word ptr _clip_left
		jle	L031C
		mov	ax,word ptr _spr_row
		add	ax,es:[di+12h]
		js	short L0395
		cmp	ax,word ptr _clip_top
		jle	short L0395
		cmp	ax,word ptr _spr_col
		jle	short L0395
		mov	ax,word ptr _clip_h_or_y2
		cmp	ax,word ptr _spr_row
		jle	short L0395

; _cga_spr_clip (called near): computes the clipped source/destination window of one object.
_cga_spr_clip	label	far
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,word ptr _clip_left
		sub	ax,word ptr _spr_col
		jns	short L0367
		neg	ax
		mov	word ptr _spr_dst_col,ax
		xor	ax,ax
L0367:
		mov	word ptr _spr_skip_cols,ax
		and	ax,ax
		je	short L0373
		or	byte ptr _blit_clip_flags,2
L0373:
		mov	ax,word ptr _clip_w_or_x2
		sub	ax,word ptr _spr_col
		js	short L0398
		sub	ax,es:[di+10h]
		js	short L0398
		or	byte ptr _blit_clip_flags,1
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,es:[di+10h]
		mov	word ptr _blit_width,ax
		jmp	short L03AA
L0395:
		xor	ax,ax
		retn
L0398:
		or	byte ptr _blit_clip_flags,1
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,word ptr _clip_w_or_x2
		sub	ax,word ptr _spr_col
L03AA:
		mov	word ptr _blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,word ptr _clip_top
		sub	ax,word ptr _spr_row
		jns	short L03C3
		neg	ax
		mov	word ptr _spr_dst_row,ax
		xor	ax,ax
L03C3:
		mov	word ptr _spr_skip_rows,ax
		mov	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
		js	short L03E0
		sub	ax,es:[di+12h]
		js	short L03E0
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,es:[di+12h]
		jmp	short L03ED
L03E0:
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
L03ED:
		mov	word ptr _blit_rows,ax
		mov	ax,word ptr _spr_dst_row
		add	ax,word ptr _clip_top
		test	ax,ax
		je	short L03FF
		mov	bl,50h
		mul	bl
L03FF:
		add	ax,si
		add	ax,word ptr _spr_dst_col
		add	ax,word ptr _clip_left
		mov	word ptr _spr_dst_off,ax
		cmp	word ptr _blit_width,0FFFFh
		je	short L0423
		js	short L0423
		test	word ptr _blit_rows,0FFFFh
		je	short L0423
		js	short L0423
		or	ax,1
		retn
L0423:
		jmp	L0395

; _cga_spr_draw (called near): sets up the clip window and the blit descriptor at _blit_desc, then
; L048E blits it: patches the row entry (L051D/L08B5) and the shift handlers
; (L053E/L08D6, from T3217/T324F) for the x parity, and loops w_3213 rows.
; L0C24 aborts to DOS (text mode, print dl, int 20h).
_cga_spr_draw	label	far
		call	near ptr _cga_spr_clip
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short L0436
		mov	bl,es:[di+10h]
		mul	bl
L0436:
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_rows
		mov	_blit_rows,ax
		mov	ax,_blit_width
		mov	dx,es:[di+10h]
		mov	_blit_src_stride,dx
		mov	cx,50h
		mov	_blit_dst_stride,cx
		mov	_blit_width,ax
; original's bug (latent: the menu only selects EGA/VGA): no es: override here or on [di+8] below,
; so the sprite struct is read through DS (the EGA twin at L10A6 uses es:[di+0Ch]).
		les	di,[di+0Ch]
		mov	ax,es
		mov	_blit_src_seg,ax
; original's bug: read through DS, as above.
		sub	ax,[di+8]
		add	ax,_cga_mask_seg_add
		mov	_blit_mask_seg,ax
		add	di,_spr_src_off
		mov	_blit_desc,di
		mov	_blit_mask_off,di
		mov	si,_spr_dst_off
		mov	_blit_dst_off,si
		mov	ax,ds
		mov	_blit_dst_seg,ax
		mov	si,offset _blit_desc
		push	es
		push	di
		call	L048E
		pop	di
		pop	es
		retn
L048E:
		mov	ax,[si+12h]
		dec	ax
		mov	cs:w_3213,ax
		mov	al,[si+17h]
		mov	cs:b_3215,al
		mov	bx,[si+0Ch]
		mov	ax,[si+10h]
		sub	bx,ax
		mov	cs:w_3211,bx
		mov	bx,[si+0Eh]
		sub	bx,ax
		mov	cs:w_320F,bx
		test	ax,1
		mov	bx,offset L0522
		jne	short L04BF
		mov	bx,offset L053E
L04BF:
		mov	word ptr cs:L051D+1,bx
		test	ax,1
		mov	bx,offset L08BA
		jne	short L04CF
		mov	bx,offset L08D6
L04CF:
		mov	word ptr cs:L08B5+1,bx
		xchg	bx,ax
		and	bx,-2
		mov	ax,word ptr cs:T3217[bx]
		mov	word ptr cs:L053E+1,ax
		mov	ax,word ptr cs:T324F[bx]
		mov	word ptr cs:L08D6+1,ax
		push	word ptr cs:w_3213
		push	ds
		push	si
		les	bp,[si+4]
		mov	bl,[si+16h]
		mov	cl,bl
		xor	bh,bh
		mov	di,word ptr cs:T3287[bx]
		lds	si,[si+8]
L0503:
		mov	dx,di
		not	dx
		mov	al,cs:b_3215
		test	al,2
		je	short L051D
		mov	dl,es:[bp-1]
		mov	dh,0FFh
		ror	dx,cl
		not	di
		and	dx,di
		not	di
L051D:
		mov	ax,0
		jmp	ax
L0522:
		mov	ah,es:[bp]
		mov	al,0FFh
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		and	[si],ah
		inc	si
		inc	bp
		not	di
		xchg	bh,bl
		and	bx,di
		mov	dx,bx
		not	di
L053E:
		mov	ax,0
		jmp	ax
L0543:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0561:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L057F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L059D:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L05BB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L05D9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L05F7:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0615:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0633:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0651:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L066F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L068D:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L06AB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L06C9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L06E7:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0705:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0723:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0741:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L075F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L077D:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L079B:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L07B9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L07D7:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L07F5:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0813:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0831:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L084F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
		mov	al,cs:b_3215
		and	al,1
		jne	short L0879
		or	dx,di
		and	[si],dh
L0879:
		dec	word ptr cs:w_3213
		js	short L088D
		add	bp,cs:w_3211
		add	si,cs:w_320F
		jmp	L0503
L088D:
		pop	si
		pop	ds
		pop	word ptr cs:w_3213
		mov	cl,[si+16h]
		les	bp,[si]
		lds	si,[si+8]
L089C:
		mov	dx,0
		mov	al,cs:b_3215
		test	al,2
		je	short L08B5
		mov	dl,es:[bp-1]
		xor	dh,dh
		ror	dx,cl
		not	di
		and	dx,di
		not	di
L08B5:
		mov	ax,0
		jmp	ax
L08BA:
		mov	ah,es:[bp]
		xor	al,al
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		or	[si],ah
		inc	si
		inc	bp
		not	di
		xchg	bh,bl
		and	bx,di
		mov	dx,bx
		not	di
L08D6:
		mov	ax,0
		jmp	ax
L08DB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L08F9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0917:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0935:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0953:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0971:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L098F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L09AD:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L09CB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L09E9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A07:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A25:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A43:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A61:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A7F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0A9D:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0ABB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0AD9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0AF7:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0B15:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0B33:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0B51:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0B6F:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0B8D:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0BAB:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0BC9:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
L0BE7:
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
		mov	al,cs:b_3215
		and	al,1
		jne	short L0C0F
		or	[si],dh
L0C0F:
		dec	word ptr cs:w_3213
		js	short L0C23
		add	bp,cs:w_3211
		add	si,cs:w_320F
		jmp	L089C
L0C23:
		retn
; L0C24: abort (video_mode 4 in every table): text mode 3, print the character in al, int 20h.
L0C24:
		push	ax
		mov	ax,3
		int	10h
		pop	ax
		mov	dl,al
		mov	ah,2
		int	21h
		int	20h
; L0C33: EGA/VGA rect_show: nothing to do.
L0C33:
		retn
; L0C34 (es:di -> sprite bank): EGA/VGA sprite_bank_fixup: as L006A, with _ega_spr_image_fixup on each entry.
L0C34:
		mov	ax,es
		mov	bx,es:[di]
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short L0C76
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		call	near ptr _ega_spr_image_fixup
		add	di,4
		jmp	L0C34
L0C76:
		retn

; _ega_spr_image_fixup (called near): reorders the bytes of an image's 8-byte groups in place for the
; video mode in _video_mode (saved in w_0DED). Its only caller is the EGA/VGA L0C34, so the
; video_mode 0 branch (L0CD3) is never reached: the CGA driver's fixup L006A does not call it.
_ega_spr_image_fixup	label	far
		push	ds
		push	di
		push	si
		push	ax
		push	cx
		mov	ax,word ptr _video_mode
		mov	cs:w_0DED,ax
		lds	di,es:[di]
		mov	cx,[di-2]
		xchg	ch,cl
		mov	[di-2],cx
		and	cx,cx
		js	short L0C96
		je	short L0C96
		jmp	short L0C99
L0C96:
		jmp	L0DE7
L0C99:
		mov	ax,[di-4]
		xchg	ah,al
		mov	[di-4],ax
		mov	ax,[di-6]
		xchg	ah,al
		mov	[di-6],ax
		mov	ax,[di-8]
		xchg	ah,al
		mov	[di-8],ax
		mov	ax,[di-0Ch]
		xchg	ah,al
		mov	[di-0Ch],ax
		mov	ax,[di-0Ah]
		xchg	al,ah
		mov	[di-0Ah],ax
		and	al,0C0h
		jne	L0C96
		mov	si,di
; video_mode 0 falls into L0CD3: never reached (see above).
		mov	ax,cs:w_0DED
		cmp	ax,0
		jne	L0DAC
L0CD3:
		mov	ax,[di-4]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	L0C96
		je	L0C96
L0CE2:
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		mov	ax,[si]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si],bx
		mov	ax,[si+4]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si+4],bx
		xor	ax,ax
		mov	[si+2],ax
		mov	[si+6],ax
		add	si,8
		dec	dx
		jne	short L0DA6
		loop	short L0DA9
		jmp	short L0DE7
L0DA6:
		jmp	L0CE2
L0DA9:
		jmp	L0CD3
L0DAC:
		mov	ax,[di-4]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	short L0DE7
		je	short L0DE7
L0DBB:
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		add	si,8
		dec	dx
		jne	L0DBB
		loop	L0DAC
L0DE7:
		pop	cx
		pop	ax
		pop	si
		pop	di
		pop	ds
		retn
w_0DED		dw	0		; saved by _ega_spr_image_fixup (cs: variable)
; L0DEF: EGA/VGA clip_rect_set (left, top, right, bottom at [bp+4..0Ah]).
L0DEF:
		mov	ax,[bp+4]
		shr	ax,1
		shr	ax,1
		shr	ax,1
		and	ax,0FFFEh
		mov	word ptr _clip_left,ax
		mov	dx,[bp+8]
		inc	dx
		shr	dx,1
		shr	dx,1
		shr	dx,1
		and	dx,-2
		mov	word ptr _clip_x2_or_w,dx
		sub	dx,ax
		mov	word ptr _clip_w_or_x2,dx
		mov	ax,[bp+6]
		mov	word ptr _clip_top,ax
		mov	dx,[bp+0Ah]
		mov	word ptr _clip_y2_or_h,dx
		sub	dx,ax
		mov	word ptr _clip_h_or_y2,dx
		retn
; L0E29: EGA/VGA sprite_list_draw (list pointer at [bp+4]).
L0E29:
		les	bx,[bp+4]
		or	bx,bx
		je	short L0E33
		call	near ptr _ega_spr_list_set
L0E33:
		retn

; _ega_spr_list_set (called near, es:bx = object list): the 16-colour twin of _cga_spr_list_set.
_ega_spr_list_set	label	far
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	word ptr _sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short L0E47
		call	near ptr _ega_spr_list_draw
L0E47:
		retn

; _ega_spr_list_draw (called near): walks the object list at _sprite_list and clips each against the view.
_ega_spr_list_draw	label	far
		les	bx,_sprite_list
L0E4C:
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short L0E59
		push	bx
		jmp	short L0E5F
L0E59:
		jmp	L0EFF
L0E5C:
		jmp	L0EF7
L0E5F:
		mov	al,es:[di+0Ah]
		test	al,80h
		je	L0E5C
		mov	ax,es:[di]
		test	byte ptr es:[di+0Ah],20h
		je	short L0E81
		mov	bx,es:[di+10h]
		shl	bx,1
		shl	bx,1
		sub	ax,bx
		add	ax,es:[di+14h]
		jmp	short L0E85
L0E81:
		sub	ax,es:[di+14h]
L0E85:
		test	byte ptr es:[di+0Ah],1
		je	short L0E92
		add	ax,4
		and	ax,0FFF8h
L0E92:
		mov	bx,ax
		and	bx,7
		mov	cs:b_3216,bl
		sar	ax,1
		sar	ax,1
		sar	ax,1
		mov	_spr_col,ax
		mov	ax,es:[di+2]
		sub	ax,es:[di+16h]
		mov	_spr_row,ax
		mov	dx,_clip_y2_or_h
		mov	ax,_spr_row
		cmp	dx,ax
		jle	L0E5C
		mov	dx,_clip_x2_or_w
		mov	ax,_spr_col
		cmp	dx,ax
		jle	L0E5C
		mov	dx,ax
		mov	ax,es:[di+10h]
		shr	ax,1
		add	dx,ax
		js	L0E5C
		mov	ax,_clip_left
		cmp	dx,ax
		jl	L0E5C
		mov	ax,_spr_row
		mov	dx,ax
		mov	ax,es:[di+12h]
		add	dx,ax
		js	short L0EF7
		mov	ax,_clip_top
		cmp	dx,ax
		jl	short L0EF7
		push	bx
		push	di
		call	near ptr _ega_spr_draw
		pop	di
		pop	bx
		jmp	L0E5C
L0EF7:
		pop	bx
		pop	es
		add	bx,4
		jmp	L0E4C
L0EFF:
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into _ega_spr_clip).
		test	byte ptr es:[di+0Ah],80h
		jne	short L0F0B
L0F08:
		jmp	L0F9E
L0F0B:
		mov	ax,es:[di+10h]
		shr	ax,1
		add	ax,_spr_col
		js	L0F08
		cmp	ax,_clip_left
		jle	L0F08
		mov	ax,es:[di+12h]
		cmp	ax,64h
		jge	L0F08
		add	ax,_spr_row
		js	L0F9E
		cmp	ax,_clip_top
		jle	L0F9E
		mov	ax,_clip_x2_or_w
		cmp	ax,_spr_col
		jle	short L0F9E
		mov	ax,_clip_top
		add	ax,_clip_y2_or_h
		js	short L0F9E
		cmp	ax,_spr_row
		jle	short L0F9E

; _ega_spr_clip (called near): the 16-colour twin of _cga_spr_clip (clip window).
_ega_spr_clip	label	far
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,word ptr _clip_left
		sub	ax,word ptr _spr_col
		jns	short L0F6B
		neg	ax
		mov	word ptr _spr_dst_col,ax
		xor	ax,ax
L0F6B:
		mov	word ptr _spr_skip_cols,ax
		and	ax,ax
		je	short L0F77
		or	byte ptr _blit_clip_flags,2
L0F77:
		mov	ax,word ptr _clip_x2_or_w
		sub	ax,word ptr _spr_col
		js	short L0FA1
		mov	bx,es:[di+10h]
		shr	bx,1
		inc	bx
		sub	ax,bx
		js	short L0FA1
		mov	ax,es:[di+10h]
		shr	ax,1
		sub	ax,word ptr _spr_skip_cols
		jns	short L0F99
		xor	ax,ax
L0F99:
		mov	word ptr _blit_width,ax
		jmp	short L0FB3
L0F9E:
		xor	ax,ax
		retn
L0FA1:
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,word ptr _clip_x2_or_w
		sub	ax,word ptr _spr_col
		or	byte ptr _blit_clip_flags,1
L0FB3:
		mov	word ptr _blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,word ptr _clip_top
		sub	ax,word ptr _spr_row
		jns	short L0FCC
		neg	ax
		mov	word ptr _spr_dst_row,ax
		xor	ax,ax
L0FCC:
		mov	word ptr _spr_skip_rows,ax
		mov	ax,word ptr _clip_top
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
		js	short L0FED
		sub	ax,es:[di+12h]
		js	short L0FED
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,es:[di+12h]
		jmp	short L0FFE
L0FED:
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,word ptr _clip_top
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
L0FFE:
		mov	word ptr _blit_rows,ax
		mov	ax,word ptr _spr_dst_row
		add	ax,word ptr _clip_top
		test	ax,ax
		je	short L1010
		mov	bl,28h
		mul	bl
L1010:
		add	ax,word ptr _draw_base_off
		add	ax,word ptr _spr_dst_col
		add	ax,word ptr _clip_left
		mov	word ptr _spr_dst_off,ax
		mov	ax,word ptr _blit_width
		and	ax,ax
		je	short L103A
		js	short L103A
		mov	ax,word ptr _blit_rows
		and	ax,ax
		je	short L103A
		js	short L103A
		cmp	ax,64h
		jge	short L103A
		or	ax,1
		retn
L103A:
		jmp	L0F9E

; _ega_spr_draw (called near): sets up the blit descriptor at _blit_desc and calls _ega_blit.
_ega_spr_draw	label	far
		call	near ptr _ega_spr_clip
		mov	ax,word ptr _spr_skip_rows
		test	ax,ax
		je	short L104F
		mov	bl,es:[di+10h]
		add	bl,bl
		mul	bl
L104F:
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		mov	word ptr _spr_src_off,ax
		mov	ax,word ptr _blit_width
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,28h
		sub	cl,al
		xor	ch,ch
		mov	dh,ch
		mov	byte ptr _blit_mode,0
		jmp	short L10A6
; dead code: nothing reaches this blit_mode 1 entry (to L10A6).
		mov	ax,word ptr _spr_skip_rows
		test	ax,ax
		je	short L1087
		mov	bl,es:[di+10h]
		mul	bl
L1087:
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		mov	word ptr _spr_src_off,ax
		mov	ax,word ptr _blit_width
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,28h
		sub	cl,al
		xor	ch,ch
		mov	byte ptr _blit_mode,1
L10A6:
		push	es
		push	di
		mov	al,cs:b_3216
		mov	byte ptr _blit_shift,al
		les	bp,es:[di+0Ch]
		add	bp,word ptr _spr_src_off
		mov	word ptr _blit_desc,bp
		mov	ax,es
		mov	word ptr _blit_src_seg,ax
		mov	si,word ptr _spr_dst_off
		mov	word ptr _blit_dst_off,si
		mov	ax,word ptr _draw_base_seg
		mov	word ptr _blit_dst_seg,ax
		mov	word ptr _blit_dst_stride,28h
		mov	word ptr _blit_src_stride,dx
		mov	si,offset _blit_desc
		call	near ptr _ega_blit
		pop	di
		pop	es
		retn

; _ega_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): EGA planar blit; programs the
; graphics controller, picks a row handler from T328F by mode, patches L25E1 and
; the plane pattern words below, then runs the row handlers (L11EA on).
_ega_blit	label	far
		push	ds
		mov	al,[si+17h]
		mov	cs:b_3215,al
		mov	al,[si+16h]
		mov	cs:b_3216,al
		mov	ax,[si+12h]
		dec	ax
		mov	cs:w_3213,ax
		js	L2139
L10FD:
		mov	bx,[si+10h]
		mov	ax,[si+0Eh]
		sub	ax,bx
		mov	cs:w_320F,ax
		mov	cx,[si+0Ch]
		sub	cx,bx
		mov	al,[si+15h]
		push	dx
		push	ax
		mov	dx,3CEh
		mov	al,5
		out	dx,al
		jmp	short L111B
L111B:
		jmp	short L111D
L111D:
		inc	dx
		mov	al,0
		out	dx,al
		pop	ax
		pop	dx
		push	dx
		push	ax
		mov	dx,3CEh
		mov	al,3
		out	dx,al
		jmp	short L112D
L112D:
		jmp	short L112F
L112F:
		inc	dx
		mov	al,0
		out	dx,al
		pop	ax
		pop	dx
		push	dx
		push	ax
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		jmp	short L113F
L113F:
		jmp	short L1141
L1141:
		inc	dx
		mov	al,0Fh
		out	dx,al
		pop	ax
		pop	dx
		add	bx,bx
		xor	ah,ah
		add	ax,ax
		mov	dx,ax
		add	ax,ax
		add	ax,dx
		mov	bp,offset T328F
		add	bp,ax
		mov	dx,cs:[bp+4]
		mov	di,cs:[bp]
		mov	ax,cs:[bx+di]
		mov	word ptr cs:L25E1+1,ax
		mov	ax,cs:[bp+2]
		push	ax
		push	bx
		mov	al,cs:b_320E
		mov	bx,offset T11DA
		and	al,40h
		je	short L117B
		mov	bx,offset T11E2
L117B:
		mov	ax,cs:[bx]
		mov	cs:w_11D5,ax
		mov	al,cs:[bx+2]
		mov	cs:b_11D7,al
		mov	al,cs:[bx+4]
		mov	cs:b_11D8,al
		mov	al,cs:[bx+6]
		mov	cs:b_11D9,al
		pop	bx
		pop	ax
		les	bp,[si]
		lds	si,[si+8]
		mov	bl,cs:b_3216
		xor	bh,bh
		add	bx,bx
		mov	di,word ptr cs:T3325[bx]
		cmp	dx,4
		je	short L11CA
		cmp	dx,2
		je	short L11CC
		cmp	dx,1
		je	short L11C8
		cmp	dx,3
		je	short L11C8
L11C3:
		mov	ah,1
		jmp	L0C24
L11C8:
		jmp	L11C3
L11CA:
		add	cx,cx
L11CC:
		add	cx,cx
		mov	cs:w_3211,cx
		jmp	ax
; Patched by the setup above: the plane pattern for the current mode.
w_11D5		dw	0
b_11D7		db	0
b_11D8		db	0
b_11D9		db	0
T11DA		dw	0102h,2,4,8		; plane patterns, mode bit 40h clear
T11E2		dw	0102h,2,8,4		; mode bit 40h set
L11EA:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1249:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L12A8:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1307:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1366:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L13C5:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1424:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1483:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L14E2:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1541:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L15A0:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L15FF:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L165E:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L16BD:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L171C:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L177B:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L17DA:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1839:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1898:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L18F7:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1956:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L19B5:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1A14:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1A73:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1AD2:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1B31:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1B90:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1BEF:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1C4E:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1CAD:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1D0C:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1D6B:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1DCA:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1E29:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1E88:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1EE7:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1F46:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L1FA5:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L2004:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L2063:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:b_3216
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
		mov	al,cs:b_3215
		and	al,1
		jne	short L20FA
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,cs:w_11D5
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:b_11D7
		out	dx,al
		mov	[si],bh
		mov	al,cs:b_11D8
		out	dx,al
		mov	[si],cl
		mov	al,cs:b_11D9
		out	dx,al
		mov	[si],ch
L20FA:
		dec	word ptr cs:w_3213
		js	short L2139
		add	bp,cs:w_3211
		add	si,cs:w_320F
L210B:
		xor	bx,bx
		xor	cx,cx
		mov	al,cs:b_3215
		and	al,2
		je	short L2136
		mov	bx,es:[bp-4]
		mov	ax,es:[bp-2]
		mov	cl,cs:b_3216
		ror	bx,cl
		ror	ax,cl
		mov	cx,ax
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
L2136:
		jmp	L25E1
L2139:
		mov	dx,3CEh
		mov	ax,0FF08h
		out	dx,ax
		pop	ds
		retn
L2142:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L216D:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2198:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L21C3:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L21EE:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2219:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2244:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L226F:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L229A:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L22C5:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L22F0:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L231B:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2346:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2371:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L239C:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L23C7:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L23F2:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L241D:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2448:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2473:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L249E:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L24C9:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L24F4:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L251F:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L254A:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L2575:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L25A0:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,8
		out	dx,al
		mov	[si],bh
		mov	al,3
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
L25CB:
		dec	word ptr cs:w_3213
		js	short L25DE
		add	bp,cs:w_3211
		add	si,cs:w_320F
L25DC:
		jmp	short L25E1
L25DE:
		jmp	L2139
L25E1:
		mov	ax,0
		jmp	ax

; ---- Tandy (video mode 3): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
; L25E6: the Tandy (mode 3) rectangle copy; L266A converts planar words;
; L27F2/L283D/L286B: the Tandy (mode 3) variants of L006A, L0228, L0262 and _ega_spr_list_draw.
L25E6:
		mov	cx,[bp+6]
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+4]
		shr	di,1
		and	di,-2
		sub	cx,di
		add	cx,1
		shr	cx,1
		mov	bx,[bp+8]
		and	bx,-4
		mov	dx,[bp+0Ah]
		sub	dx,bx
		shr	dx,1
		shr	dx,1
		mov	ax,0B800h
		mov	es,ax
		mov	al,28h
		mul	bl
		mov	bx,cx
; original's bug (latent: the menu only selects EGA/VGA): the address of _draw_base_off, not its contents,
; as in _cga_rect_show.
		mov	si,offset _draw_base_off
		add	si,di
		add	di,ax
		add	ax,ax
		add	si,ax
		mov	ax,bx
		add	ax,ax
		mov	bp,0A0h
L262C:
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,2000h
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,2000h
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,2000h
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		sub	di,6000h
		add	di,bp
		add	si,bp
		dec	dx
		jne	L262C
		retn
L266A:
		push	ds
		push	di
		push	si
		push	ax
		push	bx
		push	cx
		push	dx
		lds	di,es:[di]
		mov	cx,[di-24h]
		xchg	ch,cl
		and	cx,cx
		js	short L2683
		je	short L2683
		mov	si,di
		jmp	short L2686
L2683:
		jmp	L27EE
L2686:
		mov	ax,[di-22h]
		xchg	ah,al
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	L2683
		je	L2683
		mov	ax,[di-16h]
		xchg	ah,al
		cmp	ax,3
		jne	L27F0
L26A4:
		push	cx
		push	dx
		push	di
		mov	ax,[si]
		mov	bx,[si+2]
		mov	cx,[si+4]
		mov	dx,[si+6]
		xchg	al,ah
		xchg	bl,bh
		xchg	cl,ch
		xchg	dl,dh
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+2],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+4],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+6],ax
		xchg	di,ax
		pop	di
		pop	dx
		pop	cx
		add	si,8
		dec	dx
		jne	short L27EB
		loop	short L27E8
L27E0:
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		pop	si
		pop	di
		pop	ds
		retn
L27E8:
		jmp	L2686
L27EB:
		jmp	L26A4
L27EE:
		jmp	L27E0
L27F0:
		jmp	L27E0
L27F2:
		les	di,[bp+4]
L27F5:
		mov	ax,es
		mov	bx,es:[di]
		cmp	bx,-1
		je	short L2837
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short L283C
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		call	L266A
L2837:
		add	di,4
		jmp	L27F5
L283C:
		retn
; L283D: the Tandy driver's clip setup (video_mode 3). A latent bug in the original: it
; reads clip_rect_set's arguments as left, right, top, bottom (they are left, top, right, bottom) and
; writes only _clip_x2_or_w/_clip_y2_or_h, while its clipper reads _clip_w_or_x2/_clip_h_or_y2 (left at
; EGA's 28h, C8h). Never seen: only EGA and VGA can be chosen (GFXMODE's _mode_avail, keys F2/F3).
L283D:
		mov	cx,[bp+6]
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+4]
		shr	di,1
		and	di,-2
		sub	cx,di
		mov	_clip_left,di
		mov	_clip_x2_or_w,cx
		mov	di,[bp+8]
		mov	_clip_top,di
		mov	cx,[bp+0Ah]
		sub	cx,di
		mov	_clip_y2_or_h,cx
		retn
L286B:
		les	bx,[bp+4]
		or	bx,bx
		je	short L2875
		call	L2876
L2875:
		retn
L2876:
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	_sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short L2889
		call	L288A
L2889:
		retn
L288A:
		les	bx,_sprite_list
L288E:
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short L289B
		push	bx
		jmp	short L28A1
L289B:
		jmp	L292D
L289E:
		jmp	L2925
L28A1:
		mov	al,es:[di+0Ah]
		test	al,80h
		je	L289E
		mov	ax,es:[di]
		sub	ax,es:[di+14h]
		mov	bx,ax
		and	bl,1
		add	bl,bl
		add	bl,bl
		mov	cs:b_3216,bl
		sar	ax,1
		mov	_spr_col,ax
		mov	ax,es:[di+2]
		sub	ax,es:[di+16h]
		mov	_spr_row,ax
		mov	ax,es:[di+10h]
		shr	ax,1
		je	L289E
		mov	ax,es:[di+12h]
		and	ax,ax
		je	L289E
		mov	dx,_clip_h_or_y2
		mov	ax,_spr_row
		cmp	dx,ax
		jle	L289E
		mov	dx,_clip_w_or_x2
		mov	ax,_spr_col
		cmp	dx,ax
		jle	L289E
		mov	dx,ax
		mov	ax,es:[di+10h]
		shr	ax,1
		add	dx,ax
		js	L289E
		mov	ax,_clip_left
		cmp	dx,ax
		jle	L289E
		mov	ax,_spr_row
		mov	dx,ax
		mov	ax,es:[di+12h]
		add	dx,ax
		js	short L2925
		mov	ax,_clip_top
		cmp	dx,ax
		jle	short L2925
		push	bx
		push	di
		call	L2A59
		pop	di
		pop	bx
		jmp	L289E
L2925:
		pop	bx
		pop	es
		add	bx,4
		jmp	L288E
L292D:
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into L2975).
		test	byte ptr es:[di+0Ah],80h
		jne	short L2939
L2936:
		jmp	L29C3
L2939:
		mov	ax,es:[di+10h]
		shr	ax,1
		add	ax,_spr_col
		js	L2936
		cmp	ax,_clip_left
		jle	L2936
		mov	ax,es:[di+12h]
		cmp	ax,64h
		jge	L2936
		add	ax,_spr_row
		js	L29C3
		cmp	ax,_clip_top
		jle	short L29C3
		mov	ax,_clip_w_or_x2
		cmp	ax,_spr_col
		jle	short L29C3
		mov	ax,_clip_h_or_y2
		cmp	ax,_spr_row
		jle	short L29C3
L2975:
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,_clip_left
		sub	ax,_spr_col
		jns	short L2990
		neg	ax
		mov	_spr_dst_col,ax
		xor	ax,ax
L2990:
		mov	_spr_skip_cols,ax
		and	ax,ax
		je	short L299C
		or	byte ptr _blit_clip_flags,2
L299C:
		mov	ax,_clip_w_or_x2
		sub	ax,_spr_col
		js	short L29C6
		mov	bx,es:[di+10h]
		shr	bx,1
		inc	bx
		sub	ax,bx
		js	short L29C6
		mov	ax,es:[di+10h]
		shr	ax,1
		sub	ax,_spr_skip_cols
		jns	short L29BE
		xor	ax,ax
L29BE:
		mov	_blit_width,ax
		jmp	short L29D8
L29C3:
		xor	ax,ax
		retn
L29C6:
		mov	ax,_spr_skip_cols
		neg	ax
		add	ax,_clip_w_or_x2
		sub	ax,_spr_col
		or	byte ptr _blit_clip_flags,1
L29D8:
		mov	_blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,_clip_top
		sub	ax,_spr_row
		jns	short L29F1
		neg	ax
		mov	_spr_dst_row,ax
		xor	ax,ax
L29F1:
		mov	_spr_skip_rows,ax
		mov	ax,_clip_h_or_y2
		sub	ax,_spr_row
		js	short L2A0E
		sub	ax,es:[di+12h]
		js	short L2A0E
		mov	ax,_spr_skip_rows
		neg	ax
		add	ax,es:[di+12h]
		jmp	short L2A1B
L2A0E:
		mov	ax,_spr_skip_rows
		neg	ax
		add	ax,_clip_h_or_y2
		sub	ax,_spr_row
L2A1B:
		mov	_blit_rows,ax
		mov	ax,_spr_dst_row
		add	ax,_clip_top
		test	ax,ax
		je	short L2A2D
		mov	bl,0A0h
		mul	bl
L2A2D:
		add	ax,offset _draw_base_off
		add	ax,_spr_dst_col
		add	ax,_clip_left
		mov	_spr_dst_off,ax
		mov	ax,_blit_width
		and	ax,ax
		je	short L2A56
		js	short L2A56
		mov	ax,_blit_rows
		and	ax,ax
		je	short L2A56
		js	short L2A56
		cmp	ax,64h
		jge	short L2A56
		or	ax,1
		retn
L2A56:
		jmp	L29C3
L2A59:
		call	L2975
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short L2A6B
		mov	bl,es:[di+10h]
		shr	bl,1
		mul	bl
L2A6B:
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_width
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,0A0h
		sub	cl,al
		xor	ch,ch
		mov	dh,ch
		mov	byte ptr _blit_mode,0
		jmp	short L2AB6
; dead code: nothing reaches this blit_mode 1 entry (to L2AB6).
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short L2A97
		mov	bl,es:[di+10h]
		mul	bl
L2A97:
		add	ax,_spr_skip_cols
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_width
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,0A0h
		sub	cl,al
		xor	ch,ch
		mov	byte ptr _blit_mode,1
L2AB6:
		push	es
		push	di
		mov	al,cs:b_3216
		mov	byte ptr _blit_shift,al
; original's bug (latent: the menu only selects EGA/VGA): no es: override, so the sprite struct is
; read through DS (the EGA twin at L10A6 uses es:[di+0Ch]).
		les	bp,[di+0Ch]
		add	bp,_spr_src_off
		mov	_blit_desc,bp
		mov	ax,es
		mov	_blit_src_seg,ax
		mov	si,_spr_dst_off
		mov	_blit_dst_off,si
		mov	ax,DGROUP
		mov	_blit_dst_seg,ax
		mov	word ptr _blit_dst_stride,0A0h
		mov	_blit_src_stride,dx
		mov	si,offset _blit_desc
		call	near ptr _tdy_blit
		pop	di
		pop	es
		retn

; _tdy_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): draws a byte-plane image row by row;
; selects a row routine from T3335 by mode [si+15h], patches the mov ax at L2BE3
; with the per-row handler, and loops w_3213 rows.
_tdy_blit	label	far
		push	ds
		mov	al,[si+17h]
		mov	cs:b_3215,al
		mov	al,[si+16h]
		mov	cs:b_3216,al
		mov	ax,[si+12h]
		dec	ax
		mov	cs:w_3213,ax
		js	L2BDF
L2B0C:
		mov	bx,[si+10h]
		mov	ax,[si+0Eh]
		sub	ax,bx
		mov	cs:w_320F,ax
		mov	cx,[si+0Ch]
		sub	cx,bx
		mov	al,[si+15h]
		mov	dh,bl
		add	bx,bx
		xor	ah,ah
		add	ax,ax
		mov	di,ax
		add	ax,ax
		add	ax,di
		mov	bp,offset T3335
		add	bp,ax
		mov	di,cs:[bp]
		mov	ax,cs:[bx+di]
		mov	word ptr cs:L2BE3+1,ax
		mov	ax,cs:[bp+2]
		les	bp,[si]
		lds	si,[si+8]
		mov	bl,cs:b_3216
		xor	bh,bh
		sar	bx,1
		sar	bx,1
		mov	dl,byte ptr cs:T33FB[bx]
		mov	cs:w_3211,cx
		jmp	ax
L2B5E:
		push	dx
		and	cl,cl
		jne	short L2B7B
L2B63:
		mov	bl,es:[bp]
		inc	bp
		xor	bh,bh
		mov	al,cs:[bx+di]
		and	al,[si]
		or	al,bl
		mov	[si],al
		inc	si
		dec	dh
		jne	L2B63
		pop	dx
		jmp	short L2BAE
L2B7B:
		mov	al,es:[bp]
		inc	bp
		mov	cl,cs:b_3216
		ror	al,cl
		mov	ah,al
		and	al,dl
		or	bl,al
		xor	bh,bh
		mov	al,[si]
		and	al,cs:[bx+di]
		or	al,bl
		mov	[si],al
		inc	si
		mov	bl,ah
		not	dl
		and	bl,dl
		not	dl
		dec	dh
		jne	L2B7B
		pop	dx
		mov	al,cs:b_3215
		and	al,1
		jne	short L2BAE
L2BAE:
		dec	word ptr cs:w_3213
		js	short L2BDF
		add	bp,cs:w_3211
		add	si,cs:w_320F
L2BBF:
		mov	cl,cs:b_3216
		mov	di,offset T2BE8
		xor	bl,bl
		mov	al,cs:b_3215
		and	al,2
		je	short L2BDD
		mov	bl,es:[bp-1]
		ror	bl,cl
		not	dl
		and	bl,dl
		not	dl
L2BDD:
		jmp	short L2BE3
L2BDF:
		pop	ds
		retn
		jmp	L2BDF
L2BE3:
		mov	ax,0
		jmp	ax
T2BE8		db	0FFh,15 dup (0F0h)	; 16x16 nibble mask table for _tdy_blit
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
L2CE8:
		retn
L2CE9:
		retn
L2CEA:
		retn
L2CEB:
		retn
L2CEC:
		retn

; The far entries that dispatch by _video_mode: each table holds the handlers of modes 0 (CGA),
; 1 (EGA), 2 (VGA), 3 (Tandy), 4 (L0C24: abort) and 5 (a bare retn); handlers are called near.
; _sprite_bank_fixup_far: es:di = the far pointer at the caller's [bp+4], then the mode's bank fixup.
_sprite_bank_fixup_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,offset T2D09
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		les	di,[bp+4]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D09	dw	L006A,L0C34,L0C34,L27F2,L0C24,L2CE8

; _blit_desc_draw_far (dx:ax = blit descriptor): the mode's blitter with ds:si = the descriptor.
_blit_desc_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds,dx
		mov	si,ax
		mov	bx,offset T2D37
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D37	dw	L048E,_ega_blit,_ega_blit,_tdy_blit,L0C24,L2CE9

; _rect_show_far (arguments at the caller's [bp+4..0Ah]): the mode's rectangle copy to the screen.
_rect_show_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset T2D61
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D61	dw	_cga_rect_show,L0C33,L0C33,L25E6,L0C24,L2CEA

; _sprite_list_draw_far (list pointer at the caller's [bp+4]): loads _draw_base_off/_seg from the
; current draw page, then the mode's list walker.
_sprite_list_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		push	ds
		lds	si,dword ptr _draw_page_ptr
		lds	si,[si]
		mov	ax,ds
		pop	ds
		mov	word ptr _draw_base_off,si
		mov	word ptr _draw_base_seg,ax
		mov	bx,offset T2D9C
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D9C	dw	L0262,L0E29,L0E29,L286B,L0C24,L2CEB

; _clip_rect_set_far (arguments at the caller's [bp+4..0Ah]): the mode's clip setup.
_clip_rect_set_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset T2DC6
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2DC6	dw	L0228,L0DEF,L0DEF,L283D,L0C24,L2CEC

; _draw_page_set_far (page index at the caller's [bp+4]): points _draw_page_ptr at that entry of _screen_pages.
_draw_page_set_far	label	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,[bp+4]
		shl	ax,1
		shl	ax,1
		add	ax,offset _screen_pages	; table of far pointers
		mov	word ptr _draw_page_ptr,ax
		mov	ax,DGROUP
		mov	word ptr _draw_page_ptr_seg,ax
		pop	ds
		retf

; _sprite_list_prep_far (far ptr at [bp+4]): points _spr_work_ptr at the buffer _spr_work_buf and
; resolves and unpacks every sprite of a list (called by _sprite_draw_far).
; Its labels are named, not numbered (they were L2E00..L3068): prep_sprite (the list loop: one
; record), prep_next (the next record), prep_packed (the format byte has bit 40h or 80h), unpack_packed
; (bit 40h: the header is copied to the work buffer), unpack_flip / unpack_flip_row / unpack_flip_group /
; unpack_flip_end (the record's flip: the mirror image, right), unpack_noflip_group (no flip: the loop that
; tests the wrong byte), prep_plain_skip (bit 80h only: nothing; the mirror path after it is dead).
; The inner labels too. unpack_flip_b1..b7 and unpack_noflip_b1..b7: where the group's byte 1..7
; is taken if its control bit is set (byte 0 is taken at the group label itself); unpack_flip_order: all
; eight are read, the CGA byte order if cs:w_0DED is 0; unpack_flip_store: the four held bytes are stored;
; unpack_flip_row_end; unpack_noflip_last: byte 7 is stored. dead_mirror_plain / dead_mirror_row /
; dead_mirror_group / dead_mirror_store: the unreachable mirror path for plain images.
_sprite_list_prep_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		les	si,[bp+4]
		mov	word ptr _spr_work_ptr,offset _spr_work_buf
prep_sprite:
		push	es
		les	bx,es:[si]
		mov	ax,es
		or	ax,bx
		jne	short L2E11
		pop	es
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
L2E11:
		mov	ax,es:[bx+4]
		shl	ax,1
		shl	ax,1
		mov	di,DGROUP
		mov	ds,di
		lds	di,es:[bx+6]
		add	di,ax
		lds	di,[di]
		mov	es:[bx+0Ch],di
		mov	ax,ds
		mov	es:[bx+0Eh],ax
		or	ax,di
		jne	short L2E3A
		mov	word ptr es:[bx+0Ah],0
L2E3A:
		mov	ax,[di-2]
		mov	es:[bx+12h],ax
		mov	ax,[di-4]
		mov	es:[bx+10h],ax
		mov	ax,[di-6]
		mov	es:[bx+14h],ax
		mov	ax,[di-8]
		mov	es:[bx+16h],ax
		mov	ax,[di-0Ch]
		mov	es:[bx+18h],ax
		cmp	ax,3
		jb	short L2E65
		mov	ax,3
L2E65:
		mov	es:[bx+18h],ax
		or	ax,ax
		je	short L2E90
		push	ds
		push	di
		push	es
		push	si
		push	cx
		mov	cx,ax
		lea	si,[di-0Ch]
		lea	di,[bx+1Ah]
L2E7A:
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		loop	L2E7A
		pop	cx
		pop	si
		pop	es
		pop	di
		pop	ds
L2E90:
		mov	al,[di-0Ah]
		mov	es:[bx+0Bh],al
		and	al,0C0h
		jne	short prep_packed
prep_next:
		add	si,4
		pop	es
		jmp	prep_sprite
prep_packed:
		test	al,40h
		je	prep_plain_skip
unpack_packed:
		push	si
		push	di
		mov	dh,es:[bx+0Ah]
		mov	ax,es:_spr_work_ptr
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,0Ch
		mov	es:[bx+0Ch],ax
		mov	ax,DGROUP
		mov	es:[bx+0Eh],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	bx,si
		mov	al,[si-4]
		shr	al,1
		shr	al,1
		mov	ah,[si-2]
		mul	ah
		add	si,ax
		mov	cx,ax
		test	dh,20h
		je	unpack_noflip_group
unpack_flip:
		mov	cx,[bx-4]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[bx-2]
unpack_flip_row:
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
unpack_flip_group:
		push	cx
		mov	cl,[bx]
		inc	bx
		push	bx
		xor	ah,ah
		xor	al,al
		test	cl,80h
		je	short unpack_flip_b1
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b1:
		mov	ch,al
		xor	al,al
		test	cl,40h
		je	short unpack_flip_b2
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b2:
		stosb
		xor	al,al
		test	cl,20h
		je	short unpack_flip_b3
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b3:
		mov	dl,al
		xor	al,al
		test	cl,10h
		je	short unpack_flip_b4
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b4:
		stosb
		xor	al,al
		test	cl,8
		je	short unpack_flip_b5
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b5:
		mov	dh,al
		xor	al,al
		test	cl,4
		je	short unpack_flip_b6
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b6:
		stosb
		xor	al,al
		test	cl,2
		je	short unpack_flip_b7
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b7:
		mov	ah,al
		xor	al,al
		test	cl,1
		je	short unpack_flip_order
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bl,al
		adc	bh,0
		mov	al,es:[bx]
		inc	si
unpack_flip_order:
		stosb
		mov	cl,ah
		mov	ax,cs:w_0DED
		cmp	ax,0
		jne	short unpack_flip_store
		mov	ax,es:[di-2]
		xchg	ah,al
		mov	es:[di-2],ax
		mov	ax,es:[di-4]
		xchg	ah,al
		mov	es:[di-4],ax
		xchg	ch,dl
		xchg	dh,cl
unpack_flip_store:
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		mov	al,dh
		stosb
		mov	al,cl
		stosb
		sub	di,16
		pop	bx
		pop	cx
		dec	cx
		or	cx,cx
		je	short unpack_flip_row_end
		jmp	unpack_flip_group
unpack_flip_row_end:
		pop	cx
		dec	cx
		or	cx,cx
		je	short unpack_flip_end
		jmp	unpack_flip_row
unpack_flip_end:
		shl	bp,1
		add	di,bp
		add	di,8
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next
; Likely an original bug: the control byte goes to CL but the eight `shl cx,1` below test CH's
; bits, the high byte of the group count (0 for a sprite of less than 256 groups): no image byte is ever
; read. An earlier pass (tools/packed_sprite.py reads the buffer back): each group unpacks to 00 00 00 00 00 0F 00 00
; for a control byte FFh; the 0Fh is the control's bits 4..1, shifted into CH after the `xor ch,ch` and
; stored by `mov al,ch` (on screen: a block 4 pixels wide). The flip path (unpack_flip) tests CL and unpacks
; right: the buffer is the exact mirror image. sprite_list_prep_far is not dispatched by video mode: CGA
; and Tandy unpack through this same loop. The game ships no packed sprite.
unpack_noflip_group:
		push	cx
		mov	cl,[bx]
		inc	bx
		xor	ax,ax
		shl	cx,1
		jae	short unpack_noflip_b1
		mov	al,[si]
		inc	si
unpack_noflip_b1:
		stosb
		shl	cx,1
		jae	short unpack_noflip_b2
		mov	ah,[si]
		inc	si
unpack_noflip_b2:
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b3
		mov	al,[si]
		inc	si
unpack_noflip_b3:
		stosb
		xor	ch,ch
		shl	cx,1
		jae	short unpack_noflip_b4
		mov	ch,[si]
		inc	si
unpack_noflip_b4:
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b5
		mov	al,[si]
		inc	si
unpack_noflip_b5:
		stosb
		xor	dl,dl
		shl	cx,1
		jae	short unpack_noflip_b6
		mov	dl,[si]
		inc	si
unpack_noflip_b6:
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b7
		mov	al,[si]
		inc	si
unpack_noflip_b7:
		stosb
		mov	al,ah
		stosb
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_last
		mov	al,[si]
		inc	si
unpack_noflip_last:
		stosb
		pop	cx
		loop	unpack_noflip_group
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next
prep_plain_skip:
		jmp	prep_next
; dead code: nothing reaches this (to _flip_table_init_far): a mirror path for unpacked images.
dead_mirror_plain:
		push	si
		push	di
		mov	ax,es:_spr_work_ptr
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,0Ch
		mov	es:[bx+0Ch],ax
		mov	ax,DGROUP
		mov	es:[bx+0Eh],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	cx,[si-4]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[si-2]
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		mov	bx,offset _flip_table
dead_mirror_row:
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
dead_mirror_group:
		push	cx
		mov	al,es:[si]
		inc	si
		xlatb
		mov	cl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	ch,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dh,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	ax,cs:w_0DED
		cmp	ax,0
		jne	short dead_mirror_store
		mov	ax,[di-2]
		xchg	ah,al
		mov	[di-2],ax
		mov	ax,[di-4]
		xchg	ah,al
		mov	[di-4],ax
		xchg	dh,dl
		xchg	ch,cl
dead_mirror_store:
		mov	[di],cx
		mov	[di+2],dx
		sub	di,12
		pop	cx
		loop	dead_mirror_group
		pop	cx
		loop	dead_mirror_row
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		shl	bp,1
		add	di,bp
		add	di,8
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next

; _flip_table_init_far: builds _flip_table (the CGA branch reverses 2-bit pairs).
_flip_table_init_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset _flip_table
		mov	cx,0
		mov	ax,word ptr _video_mode
		cmp	ax,0
		jne	short L3185
L314F:
		mov	dl,cl
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		mov	[bx],ah
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	L314F
		jmp	short L31B1
L3185:
		mov	ah,cl
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		mov	[bx],al
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	L3185
L31B1:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf

; _sprite_draw_far(far ptr p): saves p in _spr_one_list, its mode byte p[10] in b_320E,
; then calls _sprite_list_prep_far and _sprite_list_draw_far with &_spr_one_list.
_sprite_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,[bp+4]
		mov	_spr_one_list,ax
		mov	dx,[bp+6]
		mov	_spr_one_list_seg,dx
		mov	es,dx
		mov	di,ax
		mov	al,es:[di+0Ah]
		mov	cs:b_320E,al
		mov	bp,sp
		mov	ax,DGROUP
		push	ax
		mov	ax,offset _spr_one_list
		push	ax
		push	bp
		mov	bp,sp
		sub	bp,2
		call	far ptr _sprite_list_prep_far
		pop	bp
		mov	sp,bp
		mov	bp,sp
		mov	ax,DGROUP
		push	ax
		mov	ax,offset _spr_one_list
		push	ax
		push	bp
		mov	bp,sp
		sub	bp,2
		call	far ptr _sprite_list_draw_far
		pop	bp
		mov	sp,bp
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
b_320E		db	0		; mode byte (p[10]) from _sprite_draw_far
w_320F		dw	0
w_3211		dw	0
w_3213		dw	0
b_3215		db	0
b_3216		db	0		; bit shift (x & 7)

; Tables: T3217/T324F/T3287 are code offsets into _cga_spr_draw's blitter (patched in),
; T3335 holds (table, entry) pairs per blit mode for _tdy_blit, T33FB the edge masks.
T3217		dw	L0879,L084F,L0831,L0813,L07F5,L07D7,L07B9,L079B	; shift handlers in L048E, even x
		dw	L077D,L075F,L0741,L0723,L0705,L06E7,L06C9,L06AB
		dw	L068D,L066F,L0651,L0633,L0615,L05F7,L05D9,L05BB
		dw	L059D,L057F,L0561,L0543
T324F		dw	L0C0F,L0BE7,L0BC9,L0BAB,L0B8D,L0B6F,L0B51,L0B33	; odd x
		dw	L0B15,L0AF7,L0AD9,L0ABB,L0A9D,L0A7F,L0A61,L0A43
		dw	L0A25,L0A07,L09E9,L09CB,L09AD,L098F,L0971,L0953
		dw	L0935,L0917,L08F9,L08DB
T3287		dw	0FFFFh,3FFFh,0FFFh,03FFh	; edge masks
T328F		dw	offset T329B,L210B,4	; per mode: handler list, entry, step
		dw	offset T32ED,L25DC,2
T329B		dw	L20FA,L2063,L2004,L1FA5,L1F46,L1EE7,L1E88,L1E29
		dw	L1DCA,L1D6B,L1D0C,L1CAD,L1C4E,L1BEF,L1B90,L1B31
		dw	L1AD2,L1A73,L1A14,L19B5,L1956,L18F7,L1898,L1839
		dw	L17DA,L177B,L171C,L16BD,L165E,L15FF,L15A0,L1541
		dw	L14E2,L1483,L1424,L13C5,L1366,L1307,L12A8,L1249
		dw	L11EA
T32ED		dw	L25CB,L25A0,L2575,L254A,L251F,L24F4,L24C9,L249E
		dw	L2473,L2448,L241D,L23F2,L23C7,L239C,L2371,L2346
		dw	L231B,L22F0,L22C5,L229A,L226F,L2244,L2219,L21EE
		dw	L21C3,L2198,L216D,L2142
T3325		dw	0FFFFh,7F7Fh,3F3Fh,1F1Fh,0F0Fh,0707h,0303h,0101h	; edge masks
T3335		dw	offset T333B,L2BBF,4	; _tdy_blit: handler list, entry, step
T333B		dw	L2BAE,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
		dw	L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E,L2B5E
T33FB		dw	0FFFh

S0CEC_TEXT	ends
		end
