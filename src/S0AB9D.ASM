; /* target: S0AB9D */
; /* opts: /ml */
; S0AB9D: blit memory -> page (a planar image in conventional memory into a screen page).
; _blit_mem_to_page_far is the far entry; _blt_mp_mode_jt sends video modes 1 and 2 (EGA, VGA) to
; _blt_mp_planar and every other mode to a bare retn. Draw ops through _blt_mp_op_jt: 0 copy,
; 1 nothing, 2 special (_blt_mp_masked_inv), 3 or, 4 and, 5 xor, 6 masked (colour 0 transparent).
; The source is four planes one after the other (stride x height bytes each); the page is written
; through the sequencer map mask (3C4h index 2) with 40 bytes per row.
; Patched code: 9090h (nop nop) or 0D0F7h (not ax) at L0B81; 21h/09h/31h (and/or/xor) at L0C62+1.
;
; One of the seven modules of the graphics driver segment at paragraph 0AB9h (S0AB9, S0AB9B-G;
; each adds to S0AB9_TEXT, para public: the zero pads between them are TLINK's). Hand-written
; in the original; this source was generated from the EXE bytes and then named. The Lxxxx labels
; are segment offsets, and the jump tables in _DATA hold handler offsets in this segment as
; plain numbers. _video_mode: 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256 (the menu's
; order); _video_menu_far can only choose 1 or 2, which share every handler but the palette ones.
; Not live in this release: every handler and table entry for modes 0 (CGA), 3 (Tandy), 4 (MCGA)
; and 5 (VGA256). S0AB9B's _mode_avail is 0,1,1,0,0,0 and nothing writes it; the menu tests F2 and F3 only.
; The request block (far pointer in DX:AX at the far entries, ES:DI inside) is described at
; _blt_setup in S0AB9B.ASM.
		JUMPS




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
; draw ops (request +1Ch): 0 _blt_mp_copy (0AD0h), 1 nothing (0C7Fh, a retn), 2 _blt_mp_masked_inv (0B3Ch),
; 3 _blt_mp_or, 4 _blt_mp_and, 5 _blt_mp_xor, 6 _blt_mp_masked (0B33h)
_blt_mp_op_jt		dw	00AD0h,00C7Fh,00B3Ch,00C05h,00BFDh,00C0Dh,00B33h
; per video mode: 1, 2 -> _blt_mp_planar (0AA0h); 0, 3, 4, 5 -> bare retn bytes (0C80h, 0C86h-0C88h)
_blt_mp_mode_jt		dw	00C80h,00AA0h,00AA0h,00C86h,00C87h,00C88h
; seven index/value words for the graphics controller (3CEh), then one for the sequencer (3C4h), loaded
; by _vga_regs_load: set/reset 0, enable set/reset 0, colour compare 0, rotate/function 0, mode 0 (write mode 0, read mode 0),
; colour don't care 0Fh, bit mask FFh; map mask 0
_blt_mp_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
; _blt_mp_planar (0AA0h): modes 1 and 2. In: ES:DI = request block, DS = DGROUP. Loads the EGA/VGA
; registers, converts the request (_blt_setup) and calls the op handler with DS:SI = source (normalised),
; ES:DI = destination in the page, BP = bytes per source plane.
		public	_blt_mp_planar
_blt_mp_planar	proc	far
		mov	si,offset DGROUP:_blt_mp_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2	; x unit: 2 bytes (16 pixels)
		call	near ptr _blt_setup
		mov	ax,ds:_blt_src_stride
		mul	word ptr ds:_blt_src_h
		mov	bp,ax	; BP = bytes per source plane
		mov	bx,es:[di+1Ch]	; the draw op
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

; _blt_mp_copy: op 0. For each plane (map mask 1, 2, 4, 8) copies _blt_h rows of _blt_w/2 words to the
; page, then moves the source on one plane and normalises it.
		public	_blt_mp_copy
_blt_mp_copy	proc	far
		cld
		mov	dx,3C4h	; sequencer index 2 = map mask
		mov	al,2
		out	dx,al
		mov	al,1
L0AD9:
		mov	dx,3C5h	; 3C5h: write the plane in AL only
		out	dx,al
		jmp	short L0B00
L0ADF:
		shl	al,1
		cmp	al,8
		jg	short L0B32	; AL = 10h: four planes done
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
		add	di,40	; page row = 40 bytes
		jmp	L0B17
L0B2E:
		pop	di
		pop	si
		jmp	L0ADF
L0B32:
		retn
_blt_mp_copy	endp

; _blt_mp_masked: op 6. Turns the patch word at L0B81 into two nops, then the loop in _blt_mp_masked_inv.
		public	_blt_mp_masked
_blt_mp_masked	proc	far
		mov	word ptr cs:L0B81,9090h	; patch: nop nop
		jmp	short L0B43
_blt_mp_masked	endp

; _blt_mp_masked_inv: op 2 of memory -> page only (the other three blits have a retn for op 2): the
; masked loop with `not ax` patched in at L0B81, so only the source's colour-0 pixels are written.
; The loop (L0B43), for each source word: AX = the four planes or'ed (1 = pixel not colour 0), kept
; or inverted by the patched word; then per byte the mask goes to the bit mask register (3CEh index
; 8), a read of the page byte fills the latches, and planes 3, 2, 1, 0 are written in turn (map
; mask 8, 4, 2, 1) so that only the masked pixels change.
		public	_blt_mp_masked_inv
_blt_mp_masked_inv	proc	far
		mov	word ptr cs:L0B81,0D0F7h	; patch: not ax
L0B43:
		mov	dx,3C4h
		mov	ax,2	; map mask 0 for now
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
L0B81:	; patched: nop nop (op 6) or not ax (op 2)
		nop
		nop
		mov	ch,ah	; CH = mask of the second byte
		mov	ah,al
		mov	dx,3CEh
		mov	al,8	; index 8 = bit mask: the first byte's mask
		out	dx,ax
		mov	al,es:[di]	; read to load the latches
		mov	dx,3C5h
		mov	al,8	; map mask 8: plane 3 (SI is at plane 3)
		out	dx,al
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1	; plane 2
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1	; plane 1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1	; plane 0, stored by the movsb
		out	dx,al
		sub	si,bp
		movsb
		mov	ah,ch	; the second byte, the same way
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
		add	di,40	; page row = 40 bytes
		jmp	L0B66
L0BFC:
		retn
_blt_mp_masked_inv	endp

; _blt_mp_and (op 4), _blt_mp_or (op 3), _blt_mp_xor (op 5): each patches the opcode byte after the es:
; prefix at L0C62 and joins L0C13 in _blt_mp_xor.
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

; _blt_mp_xor: op 5 and the common code of ops 3, 4, 5. Plane loop L0C23: AL = plane number to the read
; map select (3CEh index 4, data at 3CFh), AH = its bit to the map mask (3C4h index 2, data at 3C5h),
; so the memory operand reads and writes the same plane; row loop L0C3E: dst = dst <op> src.
; The proc also holds the retn bytes the tables point at and two unreferenced routines.
		public	_blt_mp_xor
_blt_mp_xor	proc	far
		mov	byte ptr cs:L0C62+1,31h		; patch opcode: xor
L0C13:
		mov	dx,3CEh
		mov	al,4	; graphics controller index 4 = read map select
		out	dx,al
		mov	dx,3C4h
		mov	al,2	; sequencer index 2 = map mask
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
		and	es:[di],ax	; patched: and / or / xor
		add	si,2
		add	di,2
		loop	L0C60
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40	; page row = 40 bytes
		jmp	L0C58
L0C7A:
		pop	di
		pop	si
		pop	ax
		retn
L0C7E:	; end of ops 3, 4, 5
		retn
		retn	; 0C7Fh: op 1 (nothing)
		retn	; 0C80h: mode 0 (CGA): nothing
		retn
		retn
		retn
		retn
		retn
		retn	; 0C86h: mode 3 (Tandy): nothing
		retn	; 0C87h: mode 4 (MCGA): nothing
		retn	; 0C88h: mode 5 (VGA256): nothing
; Dead code: nothing reaches 0C89h-0D00h (no table entry, no call). A copy that expands every source
; byte into two destination bytes (low nibble, then high nibble), destination rows of 80 bytes.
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
; Dead code: nothing reaches 0D01h-0D73h. The same nibble expansion, skipping nibbles that are 0
; (transparent).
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
		retn	; three unreferenced retn bytes
		retn
		retn
_blt_mp_xor	endp

; _blit_mem_to_page_far: far entry. In: DX:AX = request block (source pointer +2, x +6, y +8, width +0Ah,
; height +0Ch; destination page +0Eh, x +14h, y +16h; op +1Ch, w +1Eh, h +20h). Does nothing if the
; page number is above 1. Source kind 0 (memory), destination kind 1 (page). SI, DI, BP, DS, ES kept.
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
