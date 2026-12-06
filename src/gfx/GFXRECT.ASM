; /* target: GFXRECT */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (10); used by GFXSTUBS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXRECT: rectangle fill into a screen page.
; _rect_fill_far is the far entry (called from C); it goes through _rect_fill_mode_jt to
; _rect_fill_planar (EGA/VGA), which picks the draw op through _rect_fill_op_jt. Each op fills
; the four planes in turn with the plane's 16-bit pattern word (_fill_plane_pattern, GFXMODE).
; The proc boundaries below are artefacts of the generator: the op handlers run on into each
; other and into the procs named after their row loops; the comments say what each really holds.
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
; Offers: _rect_fill_op_jt, _rect_fill_mode_jt, _rect_fill_vga_regs, _rect_fill_planar, _fill_plane_store,
;   _fill_plane_and, _rect_fill_far.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _video_mode, _blt_src_kind, _blt_dst_kind, _blt_dst_stride, _blt_w, _blt_h, _blt_setup, _blt_set_ptrs,
;   _fill_plane_pattern, _vga_regs_load.
; named constants
OPC_OR		equ	09h	; opcode byte of `or r/m16,r16`, stored into the patched instruction for draw op 3
OPC_AND		equ	21h	; opcode byte of `and r/m16,r16`: draw op 4
OPC_XOR		equ	31h	; opcode byte of `xor r/m16,r16`: draw op 5
; named constants (each proved by the code that uses it)
BLT_KIND_PAGE   	equ	1h	; _blt_src_kind/_blt_dst_kind value: a screen page (pointer from _screen_pages, page size)
BLT_KIND_NONE   	equ	2h	; _blt_src_kind value: no source (a fill); _blt_set_ptrs skips the source pointer
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields
PAGE_WIDTH_WORDS	equ	14h	; width used instead of the request's when the kind is a screen page: 20 words = 320 pixels
PAGE_HEIGHT_ROWS	equ	19h	; height used instead of the request's when the kind is a screen page: 25 rows = 200 lines
PORT_SEQ_INDEX  	equ	3C4h	; VGA sequencer index port (index/value pair written with out dx,ax)
SEQ_MAP_MASK    	equ	2h	; sequencer register index: map mask, the planes the next writes go to

		JUMPS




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
; draw ops (request +1Ch): 0 store (002Bh), 1 nothing (0178h, a retn), 2 clear the pattern's bits
; (00C6h), 3 or (011Dh), 4 and (0115h), 5 xor (0125h), 6 and-not then or (0072h)
_rect_fill_op_jt		dw	offset rect_fill_op_copy,offset rect_fill_op_none,offset rect_fill_op_special,offset rect_fill_op_or,offset rect_fill_op_and,offset rect_fill_op_xor,offset rect_fill_op_masked
; per video mode: 0, 3, 4 -> a bare retn (01AEh, 01AFh, 01B0h); 1, 2 -> 0000h = _rect_fill_planar.
; Oddity of the original: the mode 5 (VGA256) entry is 0000h too, i.e. the planar fill itself
; (left unfilled; the four blit mode tables send mode 5 to a retn).
_rect_fill_mode_jt		dw	offset rect_fill_mode_cga,offset _rect_fill_planar,offset _rect_fill_planar,offset rect_fill_mode_tandy,offset rect_fill_mode_mcga,offset _rect_fill_planar
; seven index/value words for the graphics controller (3CEh), then one for the sequencer (3C4h),
; loaded by _vga_regs_load: set/reset 0, enable set/reset 0, colour compare 0, rotate/function 0
; (plain store), mode 0 (write mode 0, read mode 0), colour don't care 0Fh, bit mask FFh; map mask 0
_rect_fill_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_fill_plane_pattern:near
		extrn	_vga_regs_load:near

; _rect_fill_planar (0000h): fill for video modes 1 and 2. In: ES:DI = request block, DS = DGROUP.
; Loads the EGA/VGA registers, converts the rectangle (_blt_setup, x and w in 16-pixel words -> bytes),
; sets ES:DI to the first destination byte and calls the op handler with DS:SI = the request block.
; The proc also holds the plane loop of op 0 (from 002Bh).
		public	_rect_fill_planar
_rect_fill_planar	proc	far
		mov	si,offset DGROUP:_rect_fill_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2	; x unit: 2 bytes (16 pixels)
		call	near ptr _blt_setup
		mov	bx,es:[di+BLTREQ_OP]	; the draw op
		push	bx
		mov	bx,di
		push	es
		call	near ptr _blt_set_ptrs	; ES:DI = destination in the page (no source: _blt_src_kind is 2)
		pop	ds	; DS = the request block's segment
		mov	si,bx	; DS:SI = request block (for _fill_plane_pattern)
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_rect_fill_op_jt]	; handler offset for the op
		pop	ds
		call	ax
		retn
; op 0 (002Bh), store. Plane loop: BH = map mask bit (1, 2, 4, 8), BL counts with it (1..4, not used).
rect_fill_op_copy:
		mov	bx,101h
fill_store_plane:	; one plane: select it for writing, get its pattern word, store it over the rectangle
		mov	dx,PORT_SEQ_INDEX	; sequencer
		mov	ah,bh
		mov	al,SEQ_MAP_MASK	; index 2 = map mask: write plane BH only
		out	dx,ax
		call	near ptr _fill_plane_pattern	; AX = this plane's pattern word
		call	near ptr _fill_plane_store
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short fill_store_ret	; BH = 10h: all four planes done
		jmp	fill_store_plane
_rect_fill_planar	endp

; _fill_plane_store: row loop of op 0. In: AX = pattern word, ES:DI = top left. Stores _blt_w/2 words
; on each of _blt_h rows (only the low bytes of both are used); DI is kept.
		public	_fill_plane_store
_fill_plane_store	proc	far
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride	; BP = bytes per page row
		mov	dx,ds:_blt_h	; DL = rows left
		mov	cx,ds:_blt_w
		mov	dh,cl	; DH = width in bytes, CH = 0
		pop	ds
fstore_row:	; one row: _blt_w / 2 words
		cmp	dl,ch	; CH is 0: no rows left
		je	short fstore_done
		dec	dl
		shr	cx,1
		rep	stosw
		mov	cl,dh
		sub	di,cx	; back to the row's start
		add	di,bp	; next row
		jmp	fstore_row
fstore_done:	; di back to the top left
		pop	di
		retn
fill_store_ret:	; end of op 0
		retn
; op 6 (0072h; still inside the proc _fill_plane_store): per plane, dst = (dst and not pattern) or
; pattern, which gives the same bits as op 3 (or). The row loop is inline (fill_set_rows-fill_set_rows_done).
; The read map select (3CEh index 4) is not set anywhere in this module: the read half of ops 2 to 6
; uses whichever plane was selected last, not the plane being written.
rect_fill_op_masked:
		mov	bx,101h
fill_set_plane:	; one plane: select it, get its pattern word, then the inline row loop
		mov	dx,PORT_SEQ_INDEX
		mov	ah,bh
		mov	al,SEQ_MAP_MASK	; map mask: plane BH
		out	dx,ax
		call	near ptr _fill_plane_pattern
		jmp	short fill_set_rows
fill_set_next:	; the next plane; after plane 8, the end
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short fill_set_ret
		jmp	fill_set_plane
fill_set_rows:	; bp = the page stride, dl = the rows, dh = the width in bytes; si = not pattern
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
		not	si	; SI = not pattern
fill_set_row:	; one row, until dl is 0
		cmp	dl,ch
		je	short fill_set_rows_done
		dec	dl
		shr	cx,1
fill_set_word:	; one word: and with not pattern, or with the pattern
		and	es:[di],si
		or	es:[di],ax
		add	di,2
		loop	fill_set_word
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	fill_set_row
fill_set_rows_done:	; di back to the top left; the next plane
		pop	di
		jmp	fill_set_next
fill_set_ret:	; end of op 6
		retn
; op 2 (00C6h): per plane, dst = dst and not pattern (clears the pattern's bits).
rect_fill_op_special:
		mov	bx,101h
fill_clr_plane:	; one plane: select it, and the rectangle with not pattern
		mov	dx,PORT_SEQ_INDEX
		mov	ah,bh
		mov	al,SEQ_MAP_MASK	; map mask: plane BH
		out	dx,ax
		call	near ptr _fill_plane_pattern
		not	ax
		call	near ptr _fill_plane_and
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short fill_clr_ret
		jmp	fill_clr_plane
_fill_plane_store	endp

; _fill_plane_and: row loop of op 2. In: AX = mask word, ES:DI = top left; dst = dst and AX.
; The proc also holds ops 4, 3 and 5 (from 0115h) and the retn of op 1.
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
fand_row:	; one row, until dl is 0
		cmp	dl,ch
		je	short fand_done
		dec	dl
		shr	cx,1
fand_word:	; one word
		and	es:[di],ax
		add	di,2
		loop	fand_word
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	fand_row
fand_done:	; di back to the top left
		pop	di
		retn
fill_clr_ret:	; end of op 2
		retn
; ops 4 (0115h, and), 3 (011Dh, or) and 5 (0125h, xor): each patches the opcode byte of the
; `and es:[di],ax` at fill_logic_patch (26h is the es: prefix, the byte after it becomes 21h, 09h or 31h),
; then the common plane loop fill_logic_start runs the row loop fill_logic_rows.
rect_fill_op_and:
		mov	byte ptr cs:fill_logic_patch+1,OPC_AND		; patch opcode: and
		jmp	short fill_logic_start
rect_fill_op_or:	; draw op 3
		mov	byte ptr cs:fill_logic_patch+1,OPC_OR		; patch opcode: or
		jmp	short fill_logic_start
rect_fill_op_xor:	; draw op 5
		mov	byte ptr cs:fill_logic_patch+1,OPC_XOR		; patch opcode: xor
fill_logic_start:	; the plane loop of ops 3, 4 and 5: bh = the map mask bit, from 1
		mov	bx,101h
fill_logic_plane:	; one plane: select it, get its pattern word, run the row loop
		mov	dx,PORT_SEQ_INDEX
		mov	ah,bh
		mov	al,SEQ_MAP_MASK	; map mask: plane BH
		out	dx,ax
		call	near ptr _fill_plane_pattern
		call	fill_logic_rows
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short fill_logic_ret
		jmp	fill_logic_plane
; row loop of ops 3, 4, 5: dst = dst <op> pattern word
fill_logic_rows:
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_blt_dst_stride
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
fill_logic_row:	; one row, until dl is 0
		cmp	dl,ch
		je	short fill_logic_rows_done
		dec	dl
		shr	cx,1
fill_logic_patch:	; the instruction whose opcode byte the three entries above set
		and	es:[di],ax	; patched: and / or / xor
		add	di,2
		loop	fill_logic_patch
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	fill_logic_row
fill_logic_rows_done:	; di back to the top left
		pop	di
		retn
fill_logic_ret:	; end of ops 3, 4, 5
		retn
rect_fill_op_none:	; draw op 1
		retn	; 0178h: op 1 (nothing)
_fill_plane_and	endp

; _rect_fill_far: far entry. In: DX:AX = request block (destination page +0Eh, x +14h, y +16h, w +1Eh,
; h +20h, op +1Ch, pattern colours +22h..+25h). Sets the destination size fields +18h/+1Ah to 20 x 25
; (a whole page: 20 words by 25 character rows), source kind 2 (none), destination kind 1 (page), and
; calls the handler for _video_mode. All registers but AX-DX kept.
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
		mov	word ptr es:[di+BLTREQ_DST_W],PAGE_WIDTH_WORDS
		mov	word ptr es:[di+BLTREQ_DST_H],PAGE_HEIGHT_ROWS
		mov	byte ptr ds:_blt_src_kind,BLT_KIND_NONE
		mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_rect_fill_mode_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
rect_fill_mode_cga:	; video mode 0
		retn	; 01AEh: mode 0 (CGA): nothing
rect_fill_mode_tandy:	; video mode 3
		retn	; 01AFh: mode 3 (Tandy): nothing
rect_fill_mode_mcga:	; video mode 4
		retn	; 01B0h: mode 4 (MCGA): nothing
_rect_fill_far	endp

S0AB9_TEXT	ends
		end
