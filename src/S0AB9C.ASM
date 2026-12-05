; /* target: S0AB9C */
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
		public	_blt_mm_op_jt, _blt_mm_mode_jt
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_dst_h:word
		extrn	_blt_src_h:word
		extrn	_blt_dst_stride:word
		extrn	_blt_src_stride:word
		extrn	_blt_w:word
		extrn	_blt_h:word
_blt_mm_op_jt		dw	00823h,00990h,0091Eh,00927h,0091Fh,0092Fh,00892h
_blt_mm_mode_jt		dw	00991h,007F0h,007F0h,00997h,00998h,00999h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		public	_blt_mm_planar
_blt_mm_planar	proc	far
		mov	cx,2
		call	near ptr _blt_setup
		mov	ax,ds:_blt_src_stride
		mul	word ptr ds:_blt_src_h
		mov	bp,ax
		mov	ax,ds:_blt_dst_stride
		mul	word ptr ds:_blt_dst_h
		mov	bx,ax
		mov	ax,es:[di+1Ch]
		call	near ptr _blt_set_ptrs
		push	bx
		push	ds
		mov	bx,ax
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_blt_mm_op_jt]
		pop	ds
		pop	bx
		call	ax
		retn
_blt_mm_planar	endp

		public	_blt_mm_copy
_blt_mm_copy	proc	far
		cld
		xor	ax,ax
L0826:
		call	near ptr _blt_mm_copy_plane
		inc	ah
		cmp	ah,3
		jg	short L0891
		add	si,bp
		add	di,bx
		push	ax
		push	bx
		push	dx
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
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0826
_blt_mm_copy	endp

		public	_blt_mm_copy_plane
_blt_mm_copy_plane	proc	far
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_src_stride
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0875:
		cmp	dl,0
		je	short L088C
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0875
L088C:
		pop	di
		pop	si
		pop	bp
		pop	bx
		retn
L0891:
		retn
_blt_mm_copy_plane	endp

		public	_blt_mm_masked
_blt_mm_masked	proc	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_blt_dst_stride
		mov	word ptr cs:L0A9C,ax
		mov	ax,ds:_blt_src_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L091D
L08AF:
		cmp	dl,0
		je	short L091D
		dec	dl
		shr	cx,1
		push	ax
		push	dx
L08BA:
		mov	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		not	dx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	L08BA
		pop	dx
		pop	ax
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,ax
		add	di,word ptr cs:L0A9C
		jmp	L08AF
L091D:
		retn
		retn
_blt_mm_masked	endp

		public	_blt_mm_and
_blt_mm_and	proc	far
		mov	byte ptr cs:L0972+1,21h		; patch opcode: and
		jmp	short L0935
_blt_mm_and	endp

		public	_blt_mm_or
_blt_mm_or	proc	far
		mov	byte ptr cs:L0972+1,9		; patch opcode: or
		jmp	short L0935
_blt_mm_or	endp

		public	_blt_mm_xor
_blt_mm_xor	proc	far
		mov	byte ptr cs:L0972+1,31h		; patch opcode: xor
L0935:
		xor	ax,ax
L0937:
		call	L0947
		inc	ah
		cmp	ah,3
		jg	short L098F
		add	si,bp
		add	di,bx
		jmp	L0937
L0947:
		push	ax
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_src_stride
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L0989
L0967:
		cmp	dl,0
		je	short L0989
		dec	dl
		shr	cx,1
L0970:
		mov	ax,[si]
L0972:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0970
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0967
L0989:
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		retn
L098F:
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
		xor	ax,ax
L099D:
		jmp	short L09CE
L099F:
		inc	ah
		cmp	ah,3
		jg	short L0A07
		add	si,bp
		add	di,bx
		push	ax
		push	bx
		push	dx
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
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L099D
L09CE:
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_src_stride
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L09EB:
		cmp	dl,ch
		je	short L0A01
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L09EB
L0A01:
		pop	di
		pop	si
		pop	bp
		pop	bx
		jmp	L099F
L0A07:
		retn
		cld
		xor	ax,ax
L0A0B:
		jmp	short L0A1A
L0A0D:
		inc	ah
		cmp	ah,3
		jg	short L0A6F
		add	si,bp
		add	di,bx
		jmp	L0A0B
L0A1A:
		push	ax
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_src_stride
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0A38:
		cmp	dl,ch
		je	short L0A68
		dec	dl
L0A3E:
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short L0A49
		or	ah,0Fh
L0A49:
		test	ah,0F0h
		je	short L0A51
		or	ah,0F0h
L0A51:
		not	ah
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	L0A3E
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0A38
L0A68:
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		jmp	L0A0D
L0A6F:
		retn
		retn
		retn
		retn
_blt_mm_xor	endp

		public	_blit_mem_to_mem_far
_blit_mem_to_mem_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	byte ptr ds:_blt_src_kind,0
		mov	byte ptr ds:_blt_dst_kind,0
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_mm_mode_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
L0A9C	dw	0		; self-modified word
_blit_mem_to_mem_far	endp

S0AB9_TEXT	ends
		end
