; /* target: GFXBLTPM */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (10), HUGEPTR (1); used by BLITSTUB (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXBLTPM: blit page -> memory (a rectangle of a screen page into a planar image in memory).
; _blit_page_to_mem_far is the far entry; _blt_pm_mode_jt sends video modes 1 and 2 (EGA, VGA) to
; _blt_pm_planar and every other mode to a bare retn. Draw ops through _blt_pm_op_jt: 0 copy,
; 1 nothing, 2 special (nothing here), 3 or, 4 and, 5 xor, 6 masked (colour 0 transparent).
; The page is read plane by plane through the read map select (3CEh index 4), 40 bytes per row;
; the destination is four planes one after the other.
; Patched code: 21h/09h/31h (and/or/xor) at pm_logic_patch+1.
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
; Offers: _blt_pm_nop_jt, _blt_pm_op_jt, _blt_pm_mode_jt, _blt_pm_vga_regs, _blt_pm_planar, _blt_pm_copy,
;   _blt_pm_copy_plane, _blt_pm_masked, _blt_pm_and, _blt_pm_or, _blt_pm_xor, _blit_page_to_mem_far.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _video_mode, _blt_src_kind, _blt_dst_kind, _blt_dst_h, _blt_dst_stride, _blt_w, _blt_h, _blt_setup,
;   _blt_set_ptrs, _vga_regs_load.
; named constants
OPC_OR		equ	09h	; opcode byte of `or r/m16,r16`, stored into the patched instruction for draw op 3
OPC_AND		equ	21h	; opcode byte of `and r/m16,r16`: draw op 4
OPC_XOR		equ	31h	; opcode byte of `xor r/m16,r16`: draw op 5
GC_MODE		equ	5	; graphics controller register index: mode (value 8: read mode 1, colour compare; write mode 0)
; named constants (each proved by the code that uses it)
BLT_KIND_MEM  	equ	0h	; _blt_src_kind/_blt_dst_kind value: an image in memory (far pointer and size from the request)
BLT_KIND_PAGE 	equ	1h	; _blt_src_kind/_blt_dst_kind value: a screen page (pointer from _screen_pages, page size)
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields
GC_READ_MAP   	equ	4h	; graphics controller register index: read map select, the plane the next reads come from
PAGE_ROW_BYTES	equ	28h	; pointer step from one row of a screen page to the next: 320 pixels in 40 bytes per plane
PORT_GC_INDEX 	equ	3CEh	; VGA graphics controller index port (index/value pairs written with out dx,ax)
PORT_GC_DATA  	equ	3CFh	; VGA graphics controller data port: takes the plane number after index 4 was written to 3CEh

		JUMPS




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
; Unreferenced table (no code uses _blt_pm_nop_jt): seven entries that all point at bare retn bytes
; (0F37h-0F3Bh, in the run of retn after pm_logic_done).
_blt_pm_nop_jt		dw	offset blt_pm_nop_copy,offset blt_pm_nop_none,offset blt_pm_nop_special,offset blt_pm_nop_or,offset blt_pm_nop_or,offset blt_pm_nop_or,offset blt_pm_nop_masked
; draw ops (request +1Ch): 0 _blt_pm_copy (0DE0h), 1 nothing (0F35h, a retn), 2 nothing (0EC3h, the second
; retn after _blt_pm_masked), 3 _blt_pm_or, 4 _blt_pm_and, 5 _blt_pm_xor, 6 _blt_pm_masked (0E3Ch)
_blt_pm_op_jt		dw	offset _blt_pm_copy,offset blt_pm_op_none,offset blt_pm_op_special,offset _blt_pm_or,offset _blt_pm_and,offset _blt_pm_xor,offset _blt_pm_masked
; per video mode: 1, 2 -> _blt_pm_planar (0DB0h); 0, 3, 4, 5 -> bare retn bytes (0F36h, 0F3Ch-0F3Eh)
_blt_pm_mode_jt		dw	offset blt_pm_mode_cga,offset _blt_pm_planar,offset _blt_pm_planar,offset blt_pm_mode_tandy,offset blt_pm_mode_mcga,offset blt_pm_mode_vga256
; seven index/value words for the graphics controller (3CEh), then one for the sequencer (3C4h), loaded
; by _vga_regs_load: set/reset 0, enable set/reset 0, colour compare 0, rotate/function 0, mode 0 (write mode 0, read mode 0),
; colour don't care 0Fh, bit mask FFh; map mask 0
_blt_pm_vga_regs		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
; _blt_pm_planar (0DB0h): modes 1 and 2. In: ES:DI = request block, DS = DGROUP. Loads the EGA/VGA
; registers, converts the request (_blt_setup) and calls the op handler with DS:SI = source in the
; page, ES:DI = destination (normalised), BP = bytes per destination plane.
		public	_blt_pm_planar
_blt_pm_planar	proc	far
		mov	si,offset DGROUP:_blt_pm_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2	; x unit: 2 bytes (16 pixels)
		call	near ptr _blt_setup
		mov	ax,ds:_blt_dst_stride
		mul	word ptr ds:_blt_dst_h
		mov	bp,ax	; BP = bytes per destination plane
		mov	bx,es:[di+BLTREQ_OP]	; the draw op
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

; _blt_pm_copy: op 0. For each plane (read map select 0..3) copies the rectangle out of the page, then
; moves the destination on one plane and normalises it.
		public	_blt_pm_copy
_blt_pm_copy	proc	far
		cld
		mov	dx,PORT_GC_INDEX	; graphics controller index 4 = read map select
		mov	al,GC_READ_MAP
		out	dx,al
		mov	al,0
pm_copy_plane_loop:	; one plane: the read map data port takes al, the plane to read (0..3)
		mov	dx,PORT_GC_DATA	; 3CFh: read plane AL
		out	dx,al
		call	near ptr _blt_pm_copy_plane
		inc	al
		cmp	al,3
		jg	short pm_copy_ret	; four planes done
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
		jmp	pm_copy_plane_loop
_blt_pm_copy	endp

; _blt_pm_copy_plane: one plane of op 0: _blt_h rows of _blt_w/2 words from the page (40 bytes per row)
; to ES:DI.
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
pm_copy_row:	; one row of words: dl rows left
		cmp	dl,0
		je	short pm_copy_plane_done
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES
		add	di,bx
		jmp	pm_copy_row
pm_copy_plane_done:	; restore si and di
		pop	di
		pop	si
		retn
pm_copy_ret:	; end of _blt_pm_copy
		retn
_blt_pm_copy_plane	endp

; _blt_pm_masked: op 6. For each word: read mode 1 (colour compare with colour 0, all planes cared for)
; gives BX = 1 where the page pixel is colour 0; then in read mode 0, for planes 0..3 (read map
; select; DI += BP per plane), dst = (dst and BX) or page word: page pixels of colour 0 leave the
; destination alone. No pointer normalisation: the four destination planes must lie in one segment.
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
		jcxz	short pm_msk_done
pm_msk_row:	; one row: dl rows left; bx is kept over the words
		cmp	dl,0
		je	short pm_msk_done
		dec	dl
		shr	cx,1
		push	bx
		push	dx
		mov	dx,PORT_GC_INDEX
pm_msk_word:	; one word: the colour-0 mask by read mode 1, then the planes
		push	di
		mov	ax,(8 shl 8) or GC_MODE	; index 5 = mode: read mode 1 (colour compare)
		out	dx,ax
		mov	bx,[si]	; BX = mask: 1 where the pixel is colour 0
		mov	ax,5	; mode: read mode 0 again
		out	dx,ax
		mov	ax,4	; read map select: plane 0
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,(1 shl 8) or GC_READ_MAP	; plane 1
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,(2 shl 8) or GC_READ_MAP	; plane 2
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,(3 shl 8) or GC_READ_MAP	; plane 3
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		pop	di
		add	si,2
		add	di,2
		loop	pm_msk_word
		pop	dx
		pop	bx
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES	; page row = 40 bytes
		add	di,bx
		jmp	pm_msk_row
pm_msk_done:	; all rows done
		retn
blt_pm_op_special:	; draw op 2
		retn	; 0EC3h: op 2 (nothing)
_blt_pm_masked	endp

; _blt_pm_and (op 4), _blt_pm_or (op 3), _blt_pm_xor (op 5): each patches the opcode byte after the es:
; prefix at pm_logic_patch and joins pm_logic_start in _blt_pm_xor.
		public	_blt_pm_and
_blt_pm_and	proc	far
		mov	byte ptr cs:pm_logic_patch+1,OPC_AND		; patch opcode: and
		jmp	short pm_logic_start
_blt_pm_and	endp

		public	_blt_pm_or
_blt_pm_or	proc	far
		mov	byte ptr cs:pm_logic_patch+1,OPC_OR		; patch opcode: or
		jmp	short pm_logic_start
_blt_pm_or	endp

; _blt_pm_xor: op 5 and the common code of ops 3, 4, 5. Plane loop pm_logic_plane_loop (read map select 0..3, DI += BP,
; no normalisation); row loop pm_logic_plane: dst = dst <op> page word.
; The proc also holds the retn bytes the tables point at and two unreferenced routines.
		public	_blt_pm_xor
_blt_pm_xor	proc	far
		mov	byte ptr cs:pm_logic_patch+1,OPC_XOR		; patch opcode: xor
pm_logic_start:	; the common code of ops 3, 4 and 5: the read map select index register is set once; al = the plane, from 0
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP	; index 4 = read map select
		out	dx,al
		mov	al,0
pm_logic_plane_loop:	; one plane: read map select = al, then its rows
		mov	dx,PORT_GC_DATA
		out	dx,al
		call	pm_logic_plane
		inc	al
		cmp	al,3
		jg	short pm_logic_done
		add	di,bp
		jmp	pm_logic_plane_loop
pm_logic_plane:	; the rows of one plane; ax, si and di are kept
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
		jcxz	short pm_logic_plane_done
pm_logic_row:	; one row: dl rows left
		cmp	dl,0
		je	short pm_logic_plane_done
		dec	dl
		shr	cx,1
pm_logic_word:	; one word of the source
		mov	ax,[si]
pm_logic_patch:	; the instruction whose opcode byte the three entries set
		and	es:[di],ax	; patched: and / or / xor
		add	si,2
		add	di,2
		loop	pm_logic_word
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES	; page row = 40 bytes
		add	di,bx
		jmp	pm_logic_row
pm_logic_plane_done:	; restore; back to the plane loop
		pop	di
		pop	si
		pop	ax
		retn
pm_logic_done:	; end of ops 3, 4, 5
		retn
blt_pm_op_none:	; draw op 1
		retn	; 0F35h: op 1 (nothing)
blt_pm_mode_cga:	; video mode 0
		retn	; 0F36h: mode 0 (CGA): nothing
blt_pm_nop_copy:	; a bare retn
		retn	; 0F37h-0F3Bh: only _blt_pm_nop_jt points here
blt_pm_nop_masked:	; a bare retn
		retn
blt_pm_nop_special:	; a bare retn
		retn
blt_pm_nop_or:	; a bare retn
		retn
blt_pm_nop_none:	; a bare retn
		retn
blt_pm_mode_tandy:	; video mode 3
		retn	; 0F3Ch: mode 3 (Tandy): nothing
blt_pm_mode_mcga:	; video mode 4
		retn	; 0F3Dh: mode 4 (MCGA): nothing
blt_pm_mode_vga256:	; video mode 5
		retn	; 0F3Eh: mode 5 (VGA256): nothing
; Dead code: nothing reaches 0F3Fh-0FA9h (no table entry, no call). A copy that packs two source bytes
; into one destination byte (low nibble and high nibble), source rows of 80 bytes.
		cld
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP
		out	dx,al
		mov	al,0
pm_dead_pack_plane:	; dead: one plane: the read map data port takes al
		mov	dx,PORT_GC_DATA
		out	dx,al
		jmp	short pm_dead_pack_rows
pm_dead_pack_next_plane:	; dead: the next plane, up to 3; the destination goes one plane on
		inc	al
		cmp	al,3
		jg	short pm_dead_pack_done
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
		jmp	pm_dead_pack_plane
pm_dead_pack_rows:	; dead: the rows of one plane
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
pm_dead_pack_row:	; dead: one row
		cmp	dl,ch
		je	short pm_dead_pack_rows_done
		dec	dl
pm_dead_pack_byte:	; dead: two source bytes into one destination byte
		lodsw
		shl	ah,1
		shl	ah,1
		shl	ah,1
		shl	ah,1
		or	al,ah
		stosb
		loop	pm_dead_pack_byte
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	pm_dead_pack_row
pm_dead_pack_rows_done:	; dead: restore; the next plane
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	pm_dead_pack_next_plane
pm_dead_pack_done:	; dead: return
		retn
; Dead code: nothing reaches 0FAAh-1024h. A byte-wise masked blit through a mask made of the source
; byte's non-zero nibbles, source rows of 80 bytes.
		cld
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP
		out	dx,al
		mov	al,0
pm_dead_msk_plane:	; dead: one plane: the read map data port takes al
		mov	dx,PORT_GC_DATA
		out	dx,al
		jmp	short pm_dead_msk_rows
pm_dead_msk_next_plane:	; dead: the next plane, up to 3; the destination goes one plane on
		inc	al
		cmp	al,3
		jg	short pm_dead_msk_done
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
		jmp	pm_dead_msk_plane
pm_dead_msk_rows:	; dead: the rows of one plane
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
pm_dead_msk_row:	; dead: one row
		cmp	dl,ch
		je	short pm_dead_msk_rows_done
		dec	dl
pm_dead_msk_byte:	; dead: one source byte; ah becomes its mask: a low nibble that is not 0 gives 0Fh
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short pm_dead_msk_low_done
		or	ah,0Fh
pm_dead_msk_low_done:	; dead: a high nibble that is not 0 gives F0h
		test	ah,0F0h
		je	short pm_dead_msk_high_done
		or	ah,0F0h
pm_dead_msk_high_done:	; dead: clear the covered bits of the destination and or the byte in
		not	ah
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	pm_dead_msk_byte
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	pm_dead_msk_row
pm_dead_msk_rows_done:	; dead: restore; the next plane
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	pm_dead_msk_next_plane
pm_dead_msk_done:	; dead: return
		retn
		retn	; three unreferenced retn bytes
		retn
		retn
_blt_pm_xor	endp

; _blit_page_to_mem_far: far entry. In: DX:AX = request block (source page +0, x +6, y +8; destination
; pointer +10h, x +14h, y +16h, width +18h, height +1Ah; op +1Ch, w +1Eh, h +20h). Does nothing if
; the page number is above 1. Source kind 1 (page), destination kind 0 (memory). SI, DI, BP, DS, ES kept.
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
		jg	short page_to_mem_done
		mov	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE
		mov	byte ptr ds:_blt_dst_kind,BLT_KIND_MEM
		mov	bx,ds:_video_mode
		shl	bx,1
		call	word ptr [bx+_blt_pm_mode_jt]
page_to_mem_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_page_to_mem_far	endp

S0AB9_TEXT	ends
		end
