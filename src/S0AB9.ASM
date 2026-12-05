; /* target: S0AB9 */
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
		public	_rect_fill_op_jt, _rect_fill_mode_jt, _rect_fill_vga_regs
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_dst_stride:word
		extrn	_blt_w:word
		extrn	_blt_h:word
_rect_fill_op_jt		dw	0002Bh,00178h,000C6h,0011Dh,00115h,00125h,00072h
_rect_fill_mode_jt		dw	001AEh,00000h,00000h,001AFh,001B0h,00000h
_rect_fill_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_fill_plane_pattern:near
		extrn	_vga_regs_load:near

		public	_rect_fill_planar
_rect_fill_planar	proc	far
		mov	si,offset DGROUP:_rect_fill_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2
		call	near ptr _blt_setup
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		push	es
		call	near ptr _blt_set_ptrs
		pop	ds
		mov	si,bx
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_rect_fill_op_jt]
		pop	ds
		call	ax
		retn
		mov	bx,101h
L002E:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _fill_plane_pattern
		call	near ptr _fill_plane_store
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0071
		jmp	L002E
_rect_fill_planar	endp

		public	_fill_plane_store
_fill_plane_store	proc	far
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L005D:
		cmp	dl,ch
		je	short L006F
		dec	dl
		shr	cx,1
		rep	stosw
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L005D
L006F:
		pop	di
		retn
L0071:
		retn
		mov	bx,101h
L0075:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _fill_plane_pattern
		jmp	short L008D
L0082:
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L00C5
		jmp	L0075
L008D:
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		mov	si,ax
		not	si
L00A7:
		cmp	dl,ch
		je	short L00C2
		dec	dl
		shr	cx,1
L00AF:
		and	es:[di],si
		or	es:[di],ax
		add	di,2
		loop	L00AF
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L00A7
L00C2:
		pop	di
		jmp	L0082
L00C5:
		retn
		mov	bx,101h
L00C9:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _fill_plane_pattern
		not	ax
		call	near ptr _fill_plane_and
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0114
		jmp	L00C9
_fill_plane_store	endp

		public	_fill_plane_and
_fill_plane_and	proc	far
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L00FA:
		cmp	dl,ch
		je	short L0112
		dec	dl
		shr	cx,1
L0102:
		and	es:[di],ax
		add	di,2
		loop	L0102
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L00FA
L0112:
		pop	di
		retn
L0114:
		retn
		mov	byte ptr cs:L0165+1,21h		; patch opcode: and
		jmp	short L012B
		mov	byte ptr cs:L0165+1,9		; patch opcode: or
		jmp	short L012B
		mov	byte ptr cs:L0165+1,31h		; patch opcode: xor
L012B:
		mov	bx,101h
L012E:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _fill_plane_pattern
		call	L0147
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0177
		jmp	L012E
L0147:
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L015D:
		cmp	dl,ch
		je	short L0175
		dec	dl
		shr	cx,1
L0165:
		and	es:[di],ax
		add	di,2
		loop	L0165
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L015D
L0175:
		pop	di
		retn
L0177:
		retn
		retn
_fill_plane_and	endp

		public	_rect_fill_far
_rect_fill_far	proc	far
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
		mov	word ptr es:[di+18h],14h
		mov	word ptr es:[di+1Ah],19h
		mov	byte ptr ds:_blt_src_kind,2
		mov	byte ptr ds:_blt_dst_kind,1
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_rect_fill_mode_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		retn
		retn
		retn
_rect_fill_far	endp

S0AB9_TEXT	ends
		end
