; /* target: S0AB9E */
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
		public	_blt_pm_nop_jt, _blt_pm_op_jt, _blt_pm_mode_jt, _blt_pm_vga_regs
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_dst_h:word
		extrn	_blt_dst_stride:word
		extrn	_blt_w:word
		extrn	_blt_h:word
_blt_pm_nop_jt		dw	0F37h,0F3Bh,0F39h,0F3Ah,0F3Ah,0F3Ah,0F38h
_blt_pm_op_jt		dw	00DE0h,00F35h,00EC3h,00ECCh,00EC4h,00ED4h,00E3Ch
_blt_pm_mode_jt		dw	00F36h,00DB0h,00DB0h,00F3Ch,00F3Dh,00F3Eh
_blt_pm_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
		public	_blt_pm_planar
_blt_pm_planar	proc	far
		mov	si,offset DGROUP:_blt_pm_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2
		call	near ptr _blt_setup
		mov	ax,ds:_blt_dst_stride
		mul	word ptr ds:_blt_dst_h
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
		mov	ax,word ptr [bx+_blt_pm_op_jt]
		pop	ds
		call	ax
		retn
_blt_pm_planar	endp

		public	_blt_pm_copy
_blt_pm_copy	proc	far
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0DE9:
		mov	dx,3CFh
		out	dx,al
		call	near ptr _blt_pm_copy_plane
		inc	al
		cmp	al,3
		jg	short L0E3B
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0DE9
_blt_pm_copy	endp

		public	_blt_pm_copy_plane
_blt_pm_copy_plane	proc	far
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0E20:
		cmp	dl,0
		je	short L0E38
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0E20
L0E38:
		pop	di
		pop	si
		retn
L0E3B:
		retn
_blt_pm_copy_plane	endp

		public	_blt_pm_masked
_blt_pm_masked	proc	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L0EC2
L0E53:
		cmp	dl,0
		je	short L0EC2
		dec	dl
		shr	cx,1
		push	bx
		push	dx
		mov	dx,3CEh
L0E61:
		push	di
		mov	ax,805h
		out	dx,ax
		mov	bx,[si]
		mov	ax,5
		out	dx,ax
		mov	ax,4
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,104h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,204h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,304h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		pop	di
		add	si,2
		add	di,2
		loop	L0E61
		pop	dx
		pop	bx
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0E53
L0EC2:
		retn
		retn
_blt_pm_masked	endp

		public	_blt_pm_and
_blt_pm_and	proc	far
		mov	byte ptr cs:L0F18+1,21h		; patch opcode: and
		jmp	short L0EDA
_blt_pm_and	endp

		public	_blt_pm_or
_blt_pm_or	proc	far
		mov	byte ptr cs:L0F18+1,9		; patch opcode: or
		jmp	short L0EDA
_blt_pm_or	endp

		public	_blt_pm_xor
_blt_pm_xor	proc	far
		mov	byte ptr cs:L0F18+1,31h		; patch opcode: xor
L0EDA:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0EE2:
		mov	dx,3CFh
		out	dx,al
		call	L0EF3
		inc	al
		cmp	al,3
		jg	short L0F34
		add	di,bp
		jmp	L0EE2
L0EF3:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short L0F30
L0F0D:
		cmp	dl,0
		je	short L0F30
		dec	dl
		shr	cx,1
L0F16:
		mov	ax,[si]
L0F18:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0F16
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0F0D
L0F30:
		pop	di
		pop	si
		pop	ax
		retn
L0F34:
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
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0F48:
		mov	dx,3CFh
		out	dx,al
		jmp	short L0F67
L0F4E:
		inc	al
		cmp	al,3
		jg	short L0FA9
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0F48
L0F67:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0F80:
		cmp	dl,ch
		je	short L0FA3
		dec	dl
L0F86:
		lodsw
		shl	ah,1
		shl	ah,1
		shl	ah,1
		shl	ah,1
		or	al,ah
		stosb
		loop	L0F86
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	L0F80
L0FA3:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0F4E
L0FA9:
		retn
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0FB3:
		mov	dx,3CFh
		out	dx,al
		jmp	short L0FD2
L0FB9:
		inc	al
		cmp	al,3
		jg	short L1024
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0FB3
L0FD2:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
L0FEB:
		cmp	dl,ch
		je	short L101E
		dec	dl
L0FF1:
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short L0FFC
		or	ah,0Fh
L0FFC:
		test	ah,0F0h
		je	short L1004
		or	ah,0F0h
L1004:
		not	ah
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	L0FF1
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	L0FEB
L101E:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0FB9
L1024:
		retn
		retn
		retn
		retn
_blt_pm_xor	endp

		public	_blit_page_to_mem_far
_blit_page_to_mem_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bp,es:[di]
		cmp	bp,1
		jg	short L1052
		mov	byte ptr ds:_blt_src_kind,1
		mov	byte ptr ds:_blt_dst_kind,0
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_pm_mode_jt]
L1052:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_page_to_mem_far	endp

S0AB9_TEXT	ends
		end
