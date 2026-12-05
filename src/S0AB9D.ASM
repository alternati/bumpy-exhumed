; /* target: S0AB9D */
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
		public	_blt_mp_op_jt, _blt_mp_mode_jt, _blt_mp_vga_regs
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_src_h:word
		extrn	_blt_src_stride:word
		extrn	_blt_w:word
		extrn	_blt_h:word
_blt_mp_op_jt		dw	00AD0h,00C7Fh,00B3Ch,00C05h,00BFDh,00C0Dh,00B33h
_blt_mp_mode_jt		dw	00C80h,00AA0h,00AA0h,00C86h,00C87h,00C88h
_blt_mp_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
		public	_blt_mp_planar
_blt_mp_planar	proc	far
		mov	si,offset DGROUP:_blt_mp_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2
		call	near ptr _blt_setup
		mov	ax,ds:_blt_src_stride
		mul	word ptr ds:_blt_src_h
		mov	bp,ax
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		call	near ptr _blt_set_ptrs
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_blt_mp_op_jt]
		pop	ds
		call	ax
		retn
_blt_mp_planar	endp

		public	_blt_mp_copy
_blt_mp_copy	proc	far
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0AD9:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0B00
L0ADF:
		shl	al,1
		cmp	al,8
		jg	short L0B32
		add	si,bp
		push	ax
		push	bx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		pop	bx
		pop	ax
		jmp	L0AD9
L0B00:
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0B17:
		cmp	dl,ch
		je	short L0B2E
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0B17
L0B2E:
		pop	di
		pop	si
		jmp	L0ADF
L0B32:
		retn
_blt_mp_copy	endp

		public	_blt_mp_masked
_blt_mp_masked	proc	far
		mov	word ptr cs:L0B81,9090h	; patch: nop nop
		jmp	short L0B43
_blt_mp_masked	endp

		public	_blt_mp_masked_inv
_blt_mp_masked_inv	proc	far
		mov	word ptr cs:L0B81,0D0F7h	; patch: not ax
L0B43:
		mov	dx,3C4h
		mov	ax,2
		out	dx,ax
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L0B63
		jmp	short L0B66
L0B63:
		jmp	L0BFC
L0B66:
		cmp	dl,ch
		je	L0BFC
L0B6D:
		dec	dl
		shr	cx,1
		push	dx
L0B72:
		mov	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		push	si
L0B81:
		nop
		nop
		mov	ch,ah
		mov	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	al,es:[di]
		mov	dx,3C5h
		mov	al,8
		out	dx,al
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		movsb
		mov	ah,ch
		pop	si
		inc	si
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	al,es:[di]
		mov	dx,3C5h
		mov	al,8
		out	dx,al
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		movsb
		dec	cl
		jne	L0B72
		pop	dx
		xor	ch,ch
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0B66
L0BFC:
		retn
_blt_mp_masked_inv	endp

		public	_blt_mp_and
_blt_mp_and	proc	far
		mov	byte ptr cs:L0C62+1,21h		; patch opcode: and
		jmp	short L0C13
_blt_mp_and	endp

		public	_blt_mp_or
_blt_mp_or	proc	far
		mov	byte ptr cs:L0C62+1,9		; patch opcode: or
		jmp	short L0C13
_blt_mp_or	endp

		public	_blt_mp_xor
_blt_mp_xor	proc	far
		mov	byte ptr cs:L0C62+1,31h		; patch opcode: xor
L0C13:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,0
		mov	ah,1
L0C23:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		call	L0C3E
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L0C7E
		add	si,bp
		jmp	L0C23
L0C3E:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L0C7A
L0C58:
		cmp	dl,ch
		je	short L0C7A
		dec	dl
		shr	cx,1
L0C60:
		mov	ax,[si]
L0C62:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0C60
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0C58
L0C7A:
		pop	di
		pop	si
		pop	ax
		retn
L0C7E:
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0C92:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0CB9
L0C98:
		shl	al,1
		cmp	al,8
		jg	short L0D00
		add	si,bp
		push	ax
		push	bx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		pop	bx
		pop	ax
		jmp	L0C92
L0CB9:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0CD2:
		cmp	dl,ch
		je	short L0CFA
		dec	dl
L0CD8:
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		stosw
		loop	L0CD8
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	L0CD2
L0CFA:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0C98
L0D00:
		retn
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0D0A:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0D1A
L0D10:
		shl	al,1
		cmp	al,8
		jg	short L0D73
		add	si,bp
		jmp	L0D0A
L0D1A:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0D33:
		cmp	dl,ch
		je	short L0D6D
		dec	dl
L0D39:
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		cmp	al,0
		je	short L0D50
		mov	es:[di],al
L0D50:
		cmp	ah,0
		je	short L0D59
		mov	es:[di+1],ah
L0D59:
		add	di,2
		loop	L0D39
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	L0D33
L0D6D:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0D10
L0D73:
		retn
		retn
		retn
		retn
_blt_mp_xor	endp

		public	_blit_mem_to_page_far
_blit_mem_to_page_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bp,es:[di+0Eh]
		cmp	bp,1
		jg	short L0DA2
		mov	byte ptr ds:_blt_src_kind,0
		mov	byte ptr ds:_blt_dst_kind,1
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_mp_mode_jt]
L0DA2:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_mem_to_page_far	endp

S0AB9_TEXT	ends
		end
