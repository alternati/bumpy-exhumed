; /* target: S0AB9F */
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
		public	_blt_pp_op_jt, _blt_pp_mode_jt, _blt_pp_vga_regs
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_w:word
		extrn	_blt_h:word
_blt_pp_op_jt		dw	01087h,011D5h,01156h,0115Fh,01157h,01167h,010B8h
_blt_pp_mode_jt		dw	011D6h,01060h,01060h,011DCh,011DDh,011DEh
_blt_pp_vga_regs		dw	00000h,00001h,00002h,00003h,00105h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
		public	_blt_pp_planar
_blt_pp_planar	proc	far
		mov	si,offset DGROUP:_blt_pp_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2
		call	near ptr _blt_setup
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		call	near ptr _blt_set_ptrs
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_blt_pp_op_jt]
		pop	ds
		call	ax
		retn
_blt_pp_planar	endp

		public	_blt_pp_copy
_blt_pp_copy	proc	far
		cld
		mov	dx,3C4h
		mov	ax,0F02h
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L10A0:
		cmp	dl,0
		je	short L10B7
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L10A0
L10B7:
		retn
_blt_pp_copy	endp

		public	_blt_pp_masked
_blt_pp_masked	proc	far
		mov	dx,3CEh
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	bh,cl
		pop	ds
		jcxz	short L10D0
		jmp	short L10D3
L10D0:
		jmp	L1155
L10D3:
		mov	dx,3CEh
L10D6:
		cmp	bl,0
		je	short L1155
		dec	bl
		shr	cx,1
L10DF:
		mov	ax,805h
		out	dx,ax
		mov	ax,[si]
		mov	bp,ax
		mov	ax,5
		out	dx,ax
		mov	ax,4
		out	dx,ax
		mov	dx,3C4h
		mov	ax,102h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,202h
		out	dx,ax
		mov	dx,3CEh
		mov	ax,104h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,204h
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,802h
		out	dx,ax
		mov	dx,3CEh
		mov	ax,304h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	L10DF
		mov	cl,bh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L10D6
L1155:
		retn
		retn
_blt_pp_masked	endp

		public	_blt_pp_and
_blt_pp_and	proc	far
		mov	byte ptr cs:L11B7+1,21h		; patch opcode: and
		jmp	short L116D
_blt_pp_and	endp

		public	_blt_pp_or
_blt_pp_or	proc	far
		mov	byte ptr cs:L11B7+1,9		; patch opcode: or
		jmp	short L116D
_blt_pp_or	endp

		public	_blt_pp_xor
_blt_pp_xor	proc	far
		mov	byte ptr cs:L11B7+1,31h		; patch opcode: xor
L116D:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,0
		mov	ah,1
L117D:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		call	L1196
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L11D4
		jmp	L117D
L1196:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		jcxz	short L11D0
		pop	ds
L11AC:
		cmp	dl,0
		je	short L11D0
		dec	dl
		shr	cx,1
L11B5:
		mov	ax,[si]
L11B7:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L11B5
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L11AC
L11D0:
		pop	di
		pop	si
		pop	ax
		retn
L11D4:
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
		mov	ax,0F02h
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L11F8:
		cmp	dl,ch
		je	short L120E
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	L11F8
L120E:
		retn
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
		mov	ah,1
L121A:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		jmp	short L1232
L1228:
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L126A
		jmp	L121A
L1232:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L1246:
		cmp	dl,ch
		je	short L1265
		dec	dl
L124C:
		lodsb
		cmp	al,ch
		je	short L1254
		mov	es:[di],al
L1254:
		inc	di
		loop	L124C
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	L1246
L1265:
		pop	di
		pop	si
		pop	ax
		jmp	L1228
L126A:
		retn
		retn
		retn
		retn
_blt_pp_xor	endp

		public	_blit_page_to_page_far
_blit_page_to_page_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bx,es:[di]
		cmp	bx,1
		jg	short L12A1
		mov	bp,es:[di+0Eh]
		cmp	bp,1
		jg	short L12A1
		mov	byte ptr ds:_blt_src_kind,1
		mov	byte ptr ds:_blt_dst_kind,1
		mov	si,ds:_video_mode
		shl	si,1
		call	word ptr [si+_blt_pp_mode_jt]
L12A1:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_page_to_page_far	endp

S0AB9_TEXT	ends
		end
