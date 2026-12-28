; /* target: GFXBLTMM */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (11), HUGEPTR (1); used by MUSIC (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXBLTMM: blit memory -> memory (a rectangle of one planar image in conventional memory into
; another). _blit_mem_to_mem_far is the far entry; _blt_mm_mode_jt sends video modes 1 and 2
; (EGA, VGA) to _blt_mm_planar and every other mode to a bare retn. Draw ops through
; _blt_mm_op_jt: 0 copy, 1 nothing, 2 special (nothing here), 3 or, 4 and, 5 xor, 6 masked
; (colour 0 transparent). A memory image is four planes one after the other, each stride x
; height bytes; no video register is touched in this module.
; The patched opcode: ops 3, 4, 5 store 09h, 21h or 31h into the `es: and/or/xor [di],ax` at mm_logic_patch.
;
; One of the seven modules of the graphics driver segment at paragraph 0AB9h (GFXRECT, GFXMODE..GFXTEXT;
; each adds to S0AB9_TEXT, para public: the zero pads between them are TLINK's). Hand-written
; in the original; this source was generated from the EXE bytes and then named. The Lxxxx labels
; are segment offsets, and the jump tables in _DATA hold handler offsets in this segment as
; plain numbers. _video_mode: 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256 (the menu's
; order); _video_menu_far can only choose 1 or 2, which share every handler but the palette ones.
; Not live in this release: every handler and table entry for modes 0 (CGA), 3 (Tandy), 4 (MCGA)
; and 5 (VGA256). GFXMODE's _mode_avail is 0,1,1,0,0,0 and nothing writes it; the menu tests F2 and F3 only.
; The request block (far pointer in DX:AX at the far entries, ES:DI inside) is described at
; _blt_setup in GFXMODE.ASM.
; Offers: _blt_mm_op_jt, _blt_mm_mode_jt, _blt_mm_planar, _blt_mm_copy, _blt_mm_copy_plane,
;   _blt_mm_masked, _blt_mm_and, _blt_mm_or, _blt_mm_xor, _blit_mem_to_mem_far.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _video_mode, _blt_src_kind, _blt_dst_kind, _blt_dst_h, _blt_src_h, _blt_dst_stride, _blt_src_stride,
;   _blt_w, _blt_h, _blt_setup, _blt_set_ptrs.
; named constants
OPC_OR		equ	09h	; opcode byte of `or r/m16,r16`, stored into the patched instruction for draw op 3
OPC_AND		equ	21h	; opcode byte of `and r/m16,r16`: draw op 4
OPC_XOR		equ	31h	; opcode byte of `xor r/m16,r16`: draw op 5
; named constants (each proved by the code that uses it)
BLT_KIND_MEM	equ	0h	; _blt_src_kind/_blt_dst_kind value: an image in memory (far pointer and size from the request)
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields

		JUMPS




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
; draw ops (request +1Ch): 0 _blt_mm_copy (0823h), 1 nothing (0990h, a retn), 2 nothing (091Eh, the
; second retn after _blt_mm_masked), 3 _blt_mm_or, 4 _blt_mm_and, 5 _blt_mm_xor, 6 _blt_mm_masked
_blt_mm_op_jt		dw	offset _blt_mm_copy,offset blt_mm_op_none,offset blt_mm_op_special,offset _blt_mm_or,offset _blt_mm_and,offset _blt_mm_xor,offset _blt_mm_masked
; per video mode: 1, 2 -> _blt_mm_planar (07F0h); 0, 3, 4, 5 -> bare retn bytes (0991h, 0997h-0999h)
_blt_mm_mode_jt		dw	offset blt_mm_mode_cga,offset _blt_mm_planar,offset _blt_mm_planar,offset blt_mm_mode_tandy,offset blt_mm_mode_mcga,offset blt_mm_mode_vga256
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
; _blt_mm_planar (07F0h): modes 1 and 2. In: ES:DI = request block, DS = DGROUP. Converts the request
; (_blt_setup), then calls the op handler with DS:SI = source, ES:DI = destination (both normalised far
; pointers), BP = source plane size, BX = destination plane size (stride x height, bytes).
		public	_blt_mm_planar
_blt_mm_planar	proc	far
		mov	cx,2	; x unit: 2 bytes (16 pixels)
		call	near ptr _blt_setup
		mov	ax,ds:_blt_src_stride
		mul	word ptr ds:_blt_src_h
		mov	bp,ax	; BP = bytes per source plane
		mov	ax,ds:_blt_dst_stride
		mul	word ptr ds:_blt_dst_h
		mov	bx,ax	; BX = bytes per destination plane
		mov	ax,es:[di+BLTREQ_OP]	; AX = the draw op
		call	near ptr _blt_set_ptrs
		push	bx
		push	ds
		mov	bx,ax
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_blt_mm_op_jt]	; handler offset for the op
		pop	ds
		pop	bx
		call	ax
		retn
_blt_mm_planar	endp

; _blt_mm_copy: op 0. Copies the rectangle plane by plane (AH = plane 0..3); after each plane both
; pointers move on one plane and are normalised again (_farptr_norm_far: ES:DI in, DX:AX out).
		public	_blt_mm_copy
_blt_mm_copy	proc	far
		cld
		xor	ax,ax
mm_copy_plane_loop:	; one plane (ah = 0..3), then both pointers one plane on and normalised
		call	near ptr _blt_mm_copy_plane
		inc	ah
		cmp	ah,3
		jg	short mm_copy_done	; four planes done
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
		call	far ptr _farptr_norm_far	; normalise the source pointer
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		call	far ptr _farptr_norm_far	; normalise the destination pointer
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	mm_copy_plane_loop
_blt_mm_copy	endp

; _blt_mm_copy_plane: one plane of op 0. _blt_h rows of _blt_w/2 words from DS:SI to ES:DI; SI, DI, BX,
; BP kept.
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
		mov	dh,cl	; DH = width in bytes, DL = rows left
		pop	ds
mm_cpl_row:	; one row: dl rows left, dh = the width in bytes; bx and bp = the two strides
		cmp	dl,0
		je	short mm_cpl_done
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx	; back to the row's start, then one stride down
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	mm_cpl_row
mm_cpl_done:	; restore si, di, bp, bx
		pop	di
		pop	si
		pop	bp
		pop	bx
		retn
mm_copy_done:	; end of _blt_mm_copy
		retn
_blt_mm_copy_plane	endp

; _blt_mm_masked: op 6. For each word: mask = not (the four source planes or'ed), then in every plane
; dst = (dst and mask) or src: source pixels of colour 0 leave the destination alone. BP/BX = plane
; sizes; the pointers walk up to plane 3 and back. The destination stride is kept in the code segment
; word mm_msk_dst_stride (after _blit_mem_to_mem_far) because DS is the source segment in the loop.
; No pointer normalisation here: the four planes must lie in one 64 KB segment.
		public	_blt_mm_masked
_blt_mm_masked	proc	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_blt_dst_stride
		mov	word ptr cs:mm_msk_dst_stride,ax	; mm_msk_dst_stride = destination stride
		mov	ax,ds:_blt_src_stride
		mov	dx,ds:_blt_h	; AX = source stride; DL = rows
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
		jcxz	short mm_msk_done
mm_msk_row:	; one row: dl rows left; ax (the source stride) and dx are kept on the stack over the words
		cmp	dl,0
		je	short mm_msk_done
		dec	dl
		shr	cx,1
		push	ax
		push	dx
mm_msk_word:	; one word: the mask from the four source planes, then planes 3 down to 0
		mov	dx,[si]	; DX = plane 0 word
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		not	dx	; DX = mask: 1 where the pixel is colour 0 (SI, DI now at plane 3)
		mov	ax,es:[di]	; plane 3
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]	; plane 2
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]	; plane 1
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]	; plane 0
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	mm_msk_word
		pop	dx
		pop	ax
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,ax
		add	di,word ptr cs:mm_msk_dst_stride
		jmp	mm_msk_row
mm_msk_done:	; all rows done
		retn
blt_mm_op_special:	; draw op 2
		retn	; 091Eh: op 2 (nothing)
_blt_mm_masked	endp

; _blt_mm_and (op 4), _blt_mm_or (op 3), _blt_mm_xor (op 5): each patches the opcode byte after the es:
; prefix at mm_logic_patch and joins mm_logic_start in _blt_mm_xor.
		public	_blt_mm_and
_blt_mm_and	proc	far
		mov	byte ptr cs:mm_logic_patch+1,OPC_AND		; patch opcode: and
		jmp	short mm_logic_start
_blt_mm_and	endp

		public	_blt_mm_or
_blt_mm_or	proc	far
		mov	byte ptr cs:mm_logic_patch+1,OPC_OR		; patch opcode: or
		jmp	short mm_logic_start
_blt_mm_or	endp

; _blt_mm_xor: op 5, and the common code of ops 3, 4, 5: plane loop mm_logic_plane_loop (AH = plane 0..3, SI += BP,
; DI += BX per plane, no normalisation) and the per-plane row loop mm_logic_plane (dst = dst <op> src).
; The proc also holds, as the generator left them, the retn bytes the tables point at and two
; unreferenced routines (099Ah, 0A08h).
		public	_blt_mm_xor
_blt_mm_xor	proc	far
		mov	byte ptr cs:mm_logic_patch+1,OPC_XOR		; patch opcode: xor
mm_logic_start:	; the common code of ops 3, 4 and 5: ah = the plane, from 0
		xor	ax,ax
mm_logic_plane_loop:	; one plane, then both pointers one plane on (si += bp, di += bx)
		call	mm_logic_plane
		inc	ah
		cmp	ah,3
		jg	short mm_logic_done
		add	si,bp
		add	di,bx
		jmp	mm_logic_plane_loop
mm_logic_plane:	; the rows of one plane; ax, bx, bp, si and di are kept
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
		jcxz	short mm_logic_plane_ret
mm_logic_row:	; one row: dl rows left, dh = the width in bytes
		cmp	dl,0
		je	short mm_logic_plane_ret
		dec	dl
		shr	cx,1
mm_logic_word:	; one word of the source
		mov	ax,[si]
mm_logic_patch:	; the instruction whose opcode byte the three entries set
		and	es:[di],ax	; patched: and / or / xor
		add	si,2
		add	di,2
		loop	mm_logic_word
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	mm_logic_row
mm_logic_plane_ret:	; restore and back to the plane loop
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		retn
mm_logic_done:	; end of ops 3, 4, 5
		retn
blt_mm_op_none:	; draw op 1
		retn	; 0990h: op 1 (nothing)
blt_mm_mode_cga:	; video mode 0
		retn	; 0991h: mode 0 (CGA): nothing
		retn
		retn
		retn
		retn
		retn
blt_mm_mode_tandy:	; video mode 3
		retn	; 0997h: mode 3 (Tandy): nothing
blt_mm_mode_mcga:	; video mode 4
		retn	; 0998h: mode 4 (MCGA): nothing
blt_mm_mode_vga256:	; video mode 5
		retn	; 0999h: mode 5 (VGA256): nothing
; Dead code: nothing reaches 099Ah-0A07h (no table entry, no call). A second copy of the plane-by-plane
; copy of _blt_mm_copy with the row loop inline.
		cld
		xor	ax,ax
mm_dcopy_plane_loop:	; dead: to the plane's rows
		jmp	short mm_dcopy_plane
mm_dcopy_next_plane:	; dead: the next plane, both pointers one plane on and normalised
		inc	ah
		cmp	ah,3
		jg	short mm_dcopy_done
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
		jmp	mm_dcopy_plane_loop
mm_dcopy_plane:	; dead: the rows of one plane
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
mm_dcopy_row:	; dead: one row of words
		cmp	dl,ch
		je	short mm_dcopy_plane_end
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	mm_dcopy_row
mm_dcopy_plane_end:	; dead: restore; the next plane
		pop	di
		pop	si
		pop	bp
		pop	bx
		jmp	mm_dcopy_next_plane
mm_dcopy_done:	; dead: return
		retn
; Dead code: nothing reaches 0A08h-0A6Fh. A byte-wise masked blit, four passes: each source byte is
; stored through a mask made of its two nibbles (a non-zero nibble covers its four bits), i.e. for
; images of two 4-bit pixels per byte (probably meant for the Tandy or MCGA tables).
		cld
		xor	ax,ax
mm_nib_plane_loop:	; dead: to the pass's rows
		jmp	short mm_nib_plane
mm_nib_next_plane:	; dead: the next of the four passes, both pointers one plane on
		inc	ah
		cmp	ah,3
		jg	short mm_nib_done
		add	si,bp
		add	di,bx
		jmp	mm_nib_plane_loop
mm_nib_plane:	; dead: the rows of one pass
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
mm_nib_row:	; dead: one row
		cmp	dl,ch
		je	short mm_nib_plane_end
		dec	dl
mm_nib_byte:	; dead: one source byte; ah becomes its mask: a low nibble that is not 0 gives 0Fh
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short mm_nib_test_hi
		or	ah,0Fh
mm_nib_test_hi:	; dead: a high nibble that is not 0 gives F0h
		test	ah,0F0h
		je	short mm_nib_store
		or	ah,0F0h
mm_nib_store:	; dead: clear the covered bits of the destination and or the byte in
		not	ah	; AH = bits to clear: the non-empty nibbles
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	mm_nib_byte
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	mm_nib_row
mm_nib_plane_end:	; dead: restore; the next pass
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		jmp	mm_nib_next_plane
mm_nib_done:	; dead: return
		retn
		retn	; three unreferenced retn bytes
		retn
		retn
_blt_mm_xor	endp

; _blit_mem_to_mem_far: far entry. In: DX:AX = request block (source pointer +2, x +6, y +8, width +0Ah,
; height +0Ch; destination pointer +10h, x +14h, y +16h, width +18h, height +1Ah; op +1Ch, w +1Eh,
; h +20h). Source and destination kind 0 (memory). SI, DI, BP, DS, ES kept.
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
		mov	byte ptr ds:_blt_src_kind,BLT_KIND_MEM
		mov	byte ptr ds:_blt_dst_kind,BLT_KIND_MEM
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_mm_mode_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
mm_msk_dst_stride	dw	0	; destination stride for _blt_mm_masked (a variable in the code segment)
_blit_mem_to_mem_far	endp

S0AB9_TEXT	ends
		end
