; /* target: GFXBLTMP */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (10), HUGEPTR (1); used by MUSIC (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXBLTMP: blit memory -> page (a planar image in conventional memory into a screen page).
; _blit_mem_to_page_far is the far entry; _blt_mp_mode_jt sends video modes 1 and 2 (EGA, VGA) to
; _blt_mp_planar and every other mode to a bare retn. Draw ops through _blt_mp_op_jt: 0 copy,
; 1 nothing, 2 special (_blt_mp_masked_inv), 3 or, 4 and, 5 xor, 6 masked (colour 0 transparent).
; The source is four planes one after the other (stride x height bytes each); the page is written
; through the sequencer map mask (3C4h index 2) with 40 bytes per row.
; Patched code: 9090h (nop nop) or 0D0F7h (not ax) at mp_mask_patch; 21h/09h/31h (and/or/xor) at mp_rop_patch+1.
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
; Offers: _blt_mp_op_jt, _blt_mp_mode_jt, _blt_mp_vga_regs, _blt_mp_planar, _blt_mp_copy, _blt_mp_masked,
;   _blt_mp_masked_inv, _blt_mp_and, _blt_mp_or, _blt_mp_xor, _blit_mem_to_page_far.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _video_mode, _blt_src_kind, _blt_dst_kind, _blt_src_h, _blt_src_stride, _blt_w, _blt_h, _blt_setup,
;   _blt_set_ptrs, _vga_regs_load.
; named constants
OPC_OR		equ	09h	; opcode byte of `or r/m16,r16`, stored into the patched instruction for draw op 3
OPC_AND		equ	21h	; opcode byte of `and r/m16,r16`: draw op 4
OPC_XOR		equ	31h	; opcode byte of `xor r/m16,r16`: draw op 5
OPC_NOP_NOP	equ	9090h	; two nop instructions, stored over the `not ax` of the masked loop
OPC_NOT_AX	equ	0D0F7h	; the instruction `not ax` (F7 D0) as a word, stored back at mp_mask_patch
; named constants (each proved by the code that uses it)
BLT_KIND_MEM   	equ	0h	; _blt_src_kind/_blt_dst_kind value: an image in memory (far pointer and size from the request)
BLT_KIND_PAGE  	equ	1h	; _blt_src_kind/_blt_dst_kind value: a screen page (pointer from _screen_pages, page size)
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields
GC_READ_MAP    	equ	4h	; graphics controller register index: read map select, the plane the next reads come from
GC_BIT_MASK    	equ	8h	; graphics controller register index: bit mask, written with the edge mask in AH
PAGE_ROW_BYTES 	equ	28h	; pointer step from one row of a screen page to the next: 320 pixels in 40 bytes per plane
PORT_SEQ_INDEX 	equ	3C4h	; VGA sequencer index port (index/value pair written with out dx,ax)
PORT_SEQ_DATA  	equ	3C5h	; VGA sequencer data port: takes the map mask value after index 2 was written to 3C4h
PORT_GC_INDEX  	equ	3CEh	; VGA graphics controller index port (index/value pairs written with out dx,ax)
PORT_GC_DATA   	equ	3CFh	; VGA graphics controller data port: takes the plane number after index 4 was written to 3CEh
SEQ_MAP_MASK   	equ	2h	; sequencer register index: map mask, the planes the next writes go to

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
_blt_mp_op_jt		dw	offset _blt_mp_copy,offset blt_mp_op_none,offset _blt_mp_masked_inv,offset _blt_mp_or,offset _blt_mp_and,offset _blt_mp_xor,offset _blt_mp_masked
; per video mode: 1, 2 -> _blt_mp_planar (0AA0h); 0, 3, 4, 5 -> bare retn bytes (0C80h, 0C86h-0C88h)
_blt_mp_mode_jt		dw	offset blt_mp_mode_cga,offset _blt_mp_planar,offset _blt_mp_planar,offset blt_mp_mode_tandy,offset blt_mp_mode_mcga,offset blt_mp_mode_vga256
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
		mov	bx,es:[di+BLTREQ_OP]	; the draw op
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
; page (the row count is the low byte of _blt_h; the end test compares it with CH, the high byte of _blt_w), then moves the source on one plane and normalises it.
		public	_blt_mp_copy
_blt_mp_copy	proc	far
		cld
		mov	dx,PORT_SEQ_INDEX	; sequencer index 2 = map mask
		mov	al,SEQ_MAP_MASK
		out	dx,al
		mov	al,1
mp_copy_set_plane:	; one plane: the map mask data port takes al, the bit of the plane to write
		mov	dx,PORT_SEQ_DATA	; 3C5h: write the plane in AL only
		out	dx,al
		jmp	short mp_copy_rows
mp_copy_next_plane:	; the next plane bit (1, 2, 4, 8); the source goes one plane on
		shl	al,1
		cmp	al,8
		jg	short mp_copy_ret	; AL = 10h: four planes done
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
		jmp	mp_copy_set_plane
mp_copy_rows:	; the rows of one plane; si and di are kept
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
mp_copy_row:	; one row of words: dl rows left
		cmp	dl,ch
		je	short mp_copy_plane_done
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,PAGE_ROW_BYTES	; page row = 40 bytes
		jmp	mp_copy_row
mp_copy_plane_done:	; restore si and di; the next plane
		pop	di
		pop	si
		jmp	mp_copy_next_plane
mp_copy_ret:	; the end of op 0
		retn
_blt_mp_copy	endp

; _blt_mp_masked: op 6. Turns the patch word at mp_mask_patch into two nops, then the loop in _blt_mp_masked_inv.
		public	_blt_mp_masked
_blt_mp_masked	proc	far
		mov	word ptr cs:mp_mask_patch,OPC_NOP_NOP	; patch: nop nop
		jmp	short mp_mask_common
_blt_mp_masked	endp

; _blt_mp_masked_inv: op 2 of memory -> page only (the other three blits have a retn for op 2): the
; masked loop with `not ax` patched in at mp_mask_patch, so only the source's colour-0 pixels are written.
; The loop (mp_mask_common), for each source word: AX = the four planes or'ed (1 = pixel not colour 0), kept
; or inverted by the patched word; then per byte the mask goes to the bit mask register (3CEh index
; 8), a read of the page byte fills the latches, and planes 3, 2, 1, 0 are written in turn (map
; mask 8, 4, 2, 1) so that only the masked pixels change.
		public	_blt_mp_masked_inv
_blt_mp_masked_inv	proc	far
		mov	word ptr cs:mp_mask_patch,OPC_NOT_AX	; patch: not ax
mp_mask_common:	; the common code of the two masked ops: map mask 0 for now, then the sizes
		mov	dx,PORT_SEQ_INDEX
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
		jcxz	short mp_mask_no_w
		jmp	short mp_mask_row_test
mp_mask_no_w:	; a width of 0: nothing to do
		jmp	mp_mask_ret
mp_mask_row_test:	; no rows left: the end
		cmp	dl,ch
		je	mp_mask_ret
mp_mask_row:	; one row; dx is kept over the words
		dec	dl
		shr	cx,1
		push	dx
mp_mask_word:	; one word: the four source planes are or-ed into the mask
		mov	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		push	si
mp_mask_patch:	; patched: nop nop (op 6) or not ax (op 2)
		nop
		nop
		mov	ch,ah	; CH = mask of the second byte
		mov	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_BIT_MASK	; index 8 = bit mask: the first byte's mask
		out	dx,ax
		mov	al,es:[di]	; read to load the latches
		mov	dx,PORT_SEQ_DATA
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
		mov	dx,PORT_GC_INDEX
		mov	al,GC_BIT_MASK
		out	dx,ax
		mov	al,es:[di]
		mov	dx,PORT_SEQ_DATA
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
		jne	mp_mask_word
		pop	dx
		xor	ch,ch
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,PAGE_ROW_BYTES	; page row = 40 bytes
		jmp	mp_mask_row_test
mp_mask_ret:	; the end of the masked ops
		retn
_blt_mp_masked_inv	endp

; _blt_mp_and (op 4), _blt_mp_or (op 3), _blt_mp_xor (op 5): each patches the opcode byte after the es:
; prefix at mp_rop_patch and joins mp_rop_common in _blt_mp_xor.
		public	_blt_mp_and
_blt_mp_and	proc	far
		mov	byte ptr cs:mp_rop_patch+1,OPC_AND		; patch opcode: and
		jmp	short mp_rop_common
_blt_mp_and	endp

		public	_blt_mp_or
_blt_mp_or	proc	far
		mov	byte ptr cs:mp_rop_patch+1,OPC_OR		; patch opcode: or
		jmp	short mp_rop_common
_blt_mp_or	endp

; _blt_mp_xor: op 5 and the common code of ops 3, 4, 5. Plane loop mp_rop_plane: AL = plane number to the read
; map select (3CEh index 4, data at 3CFh), AH = its bit to the map mask (3C4h index 2, data at 3C5h),
; so the memory operand reads and writes the same plane; row loop mp_rop_rows: dst = dst <op> src.
; The proc also holds the retn bytes the tables point at and two unreferenced routines.
		public	_blt_mp_xor
_blt_mp_xor	proc	far
		mov	byte ptr cs:mp_rop_patch+1,OPC_XOR		; patch opcode: xor
mp_rop_common:	; the common code of ops 3, 4 and 5: the read map select and map mask index registers are set once
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP	; graphics controller index 4 = read map select
		out	dx,al
		mov	dx,PORT_SEQ_INDEX
		mov	al,SEQ_MAP_MASK	; sequencer index 2 = map mask
		out	dx,al
		mov	al,0
		mov	ah,1
mp_rop_plane:	; one plane: read map select = al, map mask = ah
		mov	dx,PORT_GC_DATA
		out	dx,al
		xchg	al,ah
		mov	dx,PORT_SEQ_DATA
		out	dx,al
		xchg	ah,al
		call	mp_rop_rows
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short mp_rop_ret
		add	si,bp
		jmp	mp_rop_plane
mp_rop_rows:	; the rows of one plane; ax, si and di are kept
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
		jcxz	short mp_rop_rows_ret
mp_rop_row:	; one row: dl rows left
		cmp	dl,ch
		je	short mp_rop_rows_ret
		dec	dl
		shr	cx,1
mp_rop_word:	; one word of the source
		mov	ax,[si]
mp_rop_patch:	; the instruction whose opcode byte the three entries set
		and	es:[di],ax	; patched: and / or / xor
		add	si,2
		add	di,2
		loop	mp_rop_word
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,PAGE_ROW_BYTES	; page row = 40 bytes
		jmp	mp_rop_row
mp_rop_rows_ret:	; restore; back to the plane loop
		pop	di
		pop	si
		pop	ax
		retn
mp_rop_ret:	; end of ops 3, 4, 5
		retn
blt_mp_op_none:	; draw op 1
		retn	; 0C7Fh: op 1 (nothing)
blt_mp_mode_cga:	; video mode 0
		retn	; 0C80h: mode 0 (CGA): nothing
		retn
		retn
		retn
		retn
		retn
blt_mp_mode_tandy:	; video mode 3
		retn	; 0C86h: mode 3 (Tandy): nothing
blt_mp_mode_mcga:	; video mode 4
		retn	; 0C87h: mode 4 (MCGA): nothing
blt_mp_mode_vga256:	; video mode 5
		retn	; 0C88h: mode 5 (VGA256): nothing
; Dead code: nothing reaches 0C89h-0D00h (no table entry, no call). A copy that expands every source
; byte into two destination bytes (low nibble, then high nibble), destination rows of 80 bytes.
		cld
		mov	dx,PORT_SEQ_INDEX
		mov	al,SEQ_MAP_MASK
		out	dx,al
		mov	al,1
mp_nib_set_plane:	; dead: one plane: the map mask data port takes al
		mov	dx,PORT_SEQ_DATA
		out	dx,al
		jmp	short mp_nib_rows
mp_nib_next_plane:	; dead: the next plane bit; the source goes one plane on
		shl	al,1
		cmp	al,8
		jg	short mp_nib_ret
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
		jmp	mp_nib_set_plane
mp_nib_rows:	; dead: the rows of one plane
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
mp_nib_row:	; dead: one row
		cmp	dl,ch
		je	short mp_nib_plane_done
		dec	dl
mp_nib_byte:	; dead: one source byte, split into its two nibbles
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		stosw
		loop	mp_nib_byte
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	mp_nib_row
mp_nib_plane_done:	; dead: restore; the next plane
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	mp_nib_next_plane
mp_nib_ret:	; dead: return
		retn
; Dead code: nothing reaches 0D01h-0D73h. The same nibble expansion, skipping nibbles that are 0
; (transparent).
		cld
		mov	dx,PORT_SEQ_INDEX
		mov	al,SEQ_MAP_MASK
		out	dx,al
		mov	al,1
mp_nibt_set_plane:	; dead: one plane: the map mask data port takes al
		mov	dx,PORT_SEQ_DATA
		out	dx,al
		jmp	short mp_nibt_rows
mp_nibt_next_plane:	; dead: the next plane bit; the source goes one plane on
		shl	al,1
		cmp	al,8
		jg	short mp_nibt_ret
		add	si,bp
		jmp	mp_nibt_set_plane
mp_nibt_rows:	; dead: the rows of one plane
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
mp_nibt_row:	; dead: one row
		cmp	dl,ch
		je	short mp_nibt_plane_done
		dec	dl
mp_nibt_byte:	; dead: one source byte, split into its two nibbles
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		cmp	al,0
		je	short mp_nibt_hi
		mov	es:[di],al
mp_nibt_hi:	; dead: a high nibble of 0 is not stored
		cmp	ah,0
		je	short mp_nibt_advance
		mov	es:[di+1],ah
mp_nibt_advance:	; dead: two destination bytes on; the next source byte
		add	di,2
		loop	mp_nibt_byte
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	mp_nibt_row
mp_nibt_plane_done:	; dead: restore; the next plane
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	mp_nibt_next_plane
mp_nibt_ret:	; dead: return
		retn
		retn	; three unreferenced retn bytes
		retn
		retn
_blt_mp_xor	endp

; _blit_mem_to_page_far: far entry. In: DX:AX = request block (source pointer +2, x +6, y +8, width +0Ah,
; height +0Ch; destination page +0Eh, x +14h, y +16h; op +1Ch, w +1Eh, h +20h). Does nothing if the
; page number is above 1 (a signed jg: a negative page passes). Source kind 0 (memory), destination kind 1 (page). SI, DI, BP, DS, ES kept.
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
		mov	bp,es:[di+BLTREQ_DST_PAGE]
		cmp	bp,1
		jg	short mem_to_page_done
		mov	byte ptr ds:_blt_src_kind,BLT_KIND_MEM
		mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_mp_mode_jt]
mem_to_page_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_mem_to_page_far	endp

S0AB9_TEXT	ends
		end
