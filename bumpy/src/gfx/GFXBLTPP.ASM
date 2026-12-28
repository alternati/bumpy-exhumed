; /* target: GFXBLTPP */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXMODE (8); used by BLITSTUB (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXBLTPP: blit page -> page (a rectangle of one screen page into another, or within one).
; _blit_page_to_page_far is the far entry; _blt_pp_mode_jt sends video modes 1 and 2 (EGA, VGA) to
; _blt_pp_planar and every other mode to a bare retn. Draw ops through _blt_pp_op_jt: 0 copy,
; 1 nothing, 2 special (nothing here), 3 or, 4 and, 5 xor, 6 masked (colour 0 transparent).
; Both pages have 40 bytes per row. The copy uses write mode 1 (the four planes go through the
; latches in one pass). Patched code: 21h/09h/31h (and/or/xor) at pp_logic_patch+1.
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
; Offers: _blt_pp_op_jt, _blt_pp_mode_jt, _blt_pp_vga_regs, _blt_pp_planar, _blt_pp_copy, _blt_pp_masked,
;   _blt_pp_and, _blt_pp_or, _blt_pp_xor, _blit_page_to_page_far.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far,
;   _video_mode, _blt_src_kind, _blt_dst_kind, _blt_w, _blt_h, _blt_setup, _blt_set_ptrs, _vga_regs_load.
; named constants
OPC_OR		equ	09h	; opcode byte of `or r/m16,r16`, stored into the patched instruction for draw op 3
OPC_AND		equ	21h	; opcode byte of `and r/m16,r16`: draw op 4
OPC_XOR		equ	31h	; opcode byte of `xor r/m16,r16`: draw op 5
GC_MODE		equ	5	; graphics controller register index: mode (value 8: read mode 1, colour compare; write mode 0)
; named constants (each proved by the code that uses it)
BLT_KIND_PAGE  	equ	1h	; _blt_src_kind/_blt_dst_kind value: a screen page (pointer from _screen_pages, page size)
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields
GC_READ_MAP    	equ	4h	; graphics controller register index: read map select, the plane the next reads come from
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
		public	_blt_pp_op_jt, _blt_pp_mode_jt, _blt_pp_vga_regs
		extrn	_video_mode:word
		extrn	_blt_src_kind:word
		extrn	_blt_dst_kind:word
		extrn	_blt_w:word
		extrn	_blt_h:word
; draw ops (request +1Ch): 0 _blt_pp_copy (1087h), 1 nothing (11D5h, a retn), 2 nothing (1156h, the second
; retn after _blt_pp_masked), 3 _blt_pp_or, 4 _blt_pp_and, 5 _blt_pp_xor, 6 _blt_pp_masked (10B8h)
_blt_pp_op_jt		dw	offset _blt_pp_copy,offset blt_pp_op_none,offset blt_pp_op_special,offset _blt_pp_or,offset _blt_pp_and,offset _blt_pp_xor,offset _blt_pp_masked
; per video mode: 1, 2 -> _blt_pp_planar (1060h); 0, 3, 4, 5 -> bare retn bytes (11D6h, 11DCh-11DEh)
_blt_pp_mode_jt		dw	offset blt_pp_mode_cga,offset _blt_pp_planar,offset _blt_pp_planar,offset blt_pp_mode_tandy,offset blt_pp_mode_mcga,offset blt_pp_mode_vga256
; seven index/value words for the graphics controller (3CEh), then one for the sequencer (3C4h), loaded
; by _vga_regs_load: set/reset 0, enable set/reset 0, colour compare 0, rotate/function 0, mode 01h (WRITE MODE 1: latch copy; the other
; three tables have mode 0),
; colour don't care 0Fh, bit mask FFh; map mask 0
_blt_pp_vga_regs		dw	00000h,00001h,00002h,00003h,00105h,00F07h,0FF08h,00002h
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		extrn	_blt_setup:near
		extrn	_blt_set_ptrs:near
		extrn	_vga_regs_load:near
; _blt_pp_planar (1060h): modes 1 and 2. In: ES:DI = request block, DS = DGROUP. Loads the EGA/VGA
; registers (write mode 1), converts the request (_blt_setup) and calls the op handler with DS:SI =
; source and ES:DI = destination, both in video memory.
		public	_blt_pp_planar
_blt_pp_planar	proc	far
		mov	si,offset DGROUP:_blt_pp_vga_regs
		call	near ptr _vga_regs_load
		mov	cx,2	; x unit: 2 bytes (16 pixels)
		call	near ptr _blt_setup
		mov	bx,es:[di+BLTREQ_OP]	; the draw op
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

; _blt_pp_copy: op 0. Map mask 0Fh (all planes) and write mode 1: each movsb byte read fills the latches
; and the write stores them, so one pass copies the four planes. _blt_h rows of _blt_w bytes.
		public	_blt_pp_copy
_blt_pp_copy	proc	far
		cld
		mov	dx,PORT_SEQ_INDEX
		mov	ax,(0Fh shl 8) or SEQ_MAP_MASK	; sequencer index 2 = map mask, 0Fh: all four planes
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
pp_copy_row:	; one row: dl rows left, dh = the width in bytes
		cmp	dl,0
		je	short pp_copy_done
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES	; page row = 40 bytes
		add	di,PAGE_ROW_BYTES
		jmp	pp_copy_row
pp_copy_done:	; all rows copied
		retn
_blt_pp_copy	endp

; _blt_pp_masked: op 6. For each word: read mode 1 (colour compare with colour 0) gives BP = 1 where the
; source pixel is colour 0; then in read mode 0 / write mode 0, for planes 0..3 (read map select
; and map mask set together), dst = (dst and BP) or src: colour 0 is transparent.
		public	_blt_pp_masked
_blt_pp_masked	proc	far
		mov	dx,PORT_GC_INDEX
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	bh,cl
		pop	ds
		jcxz	short pp_msk_none
		jmp	short pp_msk_start
pp_msk_none:	; a width of 0: nothing to do
		jmp	pp_msk_done
pp_msk_start:	; dx = the graphics controller index port
		mov	dx,PORT_GC_INDEX
pp_msk_row:	; one row: bl rows left, bh = the width in bytes
		cmp	bl,0
		je	short pp_msk_done
		dec	bl
		shr	cx,1
pp_msk_word:	; one word: the colour-0 mask in bp, then the four planes one after the other
		mov	ax,(8 shl 8) or GC_MODE	; index 5 = mode: read mode 1 (colour compare), write mode 0
		out	dx,ax
		mov	ax,[si]
		mov	bp,ax	; BP = mask: 1 where the pixel is colour 0
		mov	ax,5	; mode: read mode 0, write mode 0
		out	dx,ax
		mov	ax,4	; read map select: plane 0
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,(1 shl 8) or SEQ_MAP_MASK	; map mask: plane 0
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,(2 shl 8) or SEQ_MAP_MASK	; map mask: plane 1
		out	dx,ax
		mov	dx,PORT_GC_INDEX
		mov	ax,(1 shl 8) or GC_READ_MAP	; read map select: plane 1
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,(2 shl 8) or GC_READ_MAP	; read map select: plane 2
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,(4 shl 8) or SEQ_MAP_MASK	; map mask: plane 2
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,(8 shl 8) or SEQ_MAP_MASK	; map mask: plane 3
		out	dx,ax
		mov	dx,PORT_GC_INDEX
		mov	ax,(3 shl 8) or GC_READ_MAP	; read map select: plane 3
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	pp_msk_word
		mov	cl,bh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES	; page row = 40 bytes
		add	di,PAGE_ROW_BYTES
		jmp	pp_msk_row
pp_msk_done:	; all rows done
		retn
blt_pp_op_special:	; draw op 2
		retn	; 1156h: op 2 (nothing)
_blt_pp_masked	endp

; _blt_pp_and (op 4), _blt_pp_or (op 3), _blt_pp_xor (op 5): each patches the opcode byte after the es:
; prefix at pp_logic_patch and joins pp_logic_start in _blt_pp_xor.
		public	_blt_pp_and
_blt_pp_and	proc	far
		mov	byte ptr cs:pp_logic_patch+1,OPC_AND		; patch opcode: and
		jmp	short pp_logic_start
_blt_pp_and	endp

		public	_blt_pp_or
_blt_pp_or	proc	far
		mov	byte ptr cs:pp_logic_patch+1,OPC_OR		; patch opcode: or
		jmp	short pp_logic_start
_blt_pp_or	endp

; _blt_pp_xor: op 5 and the common code of ops 3, 4, 5. Plane loop pp_logic_plane_loop: AL = plane number to the read
; map select (3CEh index 4), AH = its bit to the map mask (3C4h index 2); row loop pp_logic_plane: dst = dst
; <op> src. Oddity: the mode register is still 01h here (write mode 1, from _blt_pp_vga_regs; nothing
; on this path sets write mode 0 as _blt_pp_masked does), so the card would store its latches and
; not the computed word (read from the code only, not tried on hardware).
; The proc also holds the retn bytes the tables point at and two unreferenced routines.
		public	_blt_pp_xor
_blt_pp_xor	proc	far
		mov	byte ptr cs:pp_logic_patch+1,OPC_XOR		; patch opcode: xor
pp_logic_start:	; the common code of ops 3, 4 and 5: the two index registers are set once, then al = the plane, ah = its bit
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP	; index 4 = read map select
		out	dx,al
		mov	dx,PORT_SEQ_INDEX
		mov	al,SEQ_MAP_MASK	; index 2 = map mask
		out	dx,al
		mov	al,0
		mov	ah,1
pp_logic_plane_loop:	; one plane: read map select = al, map mask = ah, then its rows
		mov	dx,PORT_GC_DATA
		out	dx,al
		xchg	al,ah
		mov	dx,PORT_SEQ_DATA
		out	dx,al
		xchg	ah,al
		call	pp_logic_plane
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short pp_logic_done
		jmp	pp_logic_plane_loop
pp_logic_plane:	; the rows of one plane; ax, si and di are kept for the next plane
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
; Fault of the original: for a width of 0 this jcxz leaves before the `pop ds` below, so the exit pops
; DS into DI, DI into SI, SI into AX and returns to the pushed AX (plane number and bit: 0100h for
; plane 0) as an address. GFXBLTPM's twin pops DS first and is sound. Read from the code, not run.
		jcxz	short pp_logic_plane_done
		pop	ds
pp_logic_row:	; one row: dl rows left, dh = the width in bytes
		cmp	dl,0
		je	short pp_logic_plane_done
		dec	dl
		shr	cx,1
pp_logic_word:	; one word of the source
		mov	ax,[si]
pp_logic_patch:	; the instruction whose opcode byte the three entries set
		and	es:[di],ax	; patched: and / or / xor
		add	si,2
		add	di,2
		loop	pp_logic_word
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,PAGE_ROW_BYTES
		add	di,PAGE_ROW_BYTES
		jmp	pp_logic_row
pp_logic_plane_done:	; back to the plane loop
		pop	di
		pop	si
		pop	ax
		retn
pp_logic_done:	; end of ops 3, 4, 5
		retn
blt_pp_op_none:	; draw op 1
		retn	; 11D5h: op 1 (nothing)
blt_pp_mode_cga:	; video mode 0
		retn	; 11D6h: mode 0 (CGA): nothing
		retn
		retn
		retn
		retn
		retn
blt_pp_mode_tandy:	; video mode 3
		retn	; 11DCh: mode 3 (Tandy): nothing
blt_pp_mode_mcga:	; video mode 4
		retn	; 11DDh: mode 4 (MCGA): nothing
blt_pp_mode_vga256:	; video mode 5
		retn	; 11DEh: mode 5 (VGA256): nothing
; Dead code: nothing reaches 11DFh-120Eh (no table entry, no call). The latch copy of _blt_pp_copy with
; rows of 80 bytes.
		cld
		mov	dx,PORT_SEQ_INDEX
		mov	ax,(0Fh shl 8) or SEQ_MAP_MASK
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_blt_h
		mov	cx,ds:_blt_w
		mov	dh,cl
		pop	ds
pp_dead_copy_row:	; dead: one row, 80 bytes to the next
		cmp	dl,ch
		je	short pp_dead_copy_done
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	pp_dead_copy_row
pp_dead_copy_done:	; dead: return
		retn
; Dead code: nothing reaches 120Fh-126Ah. A byte copy per plane that skips source bytes equal to 0,
; rows of 80 bytes.
		cld
		mov	dx,PORT_GC_INDEX
		mov	al,GC_READ_MAP
		out	dx,al
		mov	al,0
		mov	ah,1
pp_dead_skip_plane:	; dead: one plane: read map select = al, map mask = ah
		mov	dx,PORT_GC_DATA
		out	dx,al
		xchg	al,ah
		mov	dx,PORT_SEQ_DATA
		out	dx,al
		xchg	ah,al
		jmp	short pp_dead_skip_rows
pp_dead_skip_next_plane:	; dead: the next plane, up to plane 3
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short pp_dead_skip_done
		jmp	pp_dead_skip_plane
pp_dead_skip_rows:	; dead: the rows of one plane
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
pp_dead_skip_row:	; dead: one row
		cmp	dl,ch
		je	short pp_dead_skip_rows_done
		dec	dl
pp_dead_skip_byte:	; dead: a source byte that is not 0 is stored
		lodsb
		cmp	al,ch
		je	short pp_dead_skip_next_byte
		mov	es:[di],al
pp_dead_skip_next_byte:	; dead: the next byte
		inc	di
		loop	pp_dead_skip_byte
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	pp_dead_skip_row
pp_dead_skip_rows_done:	; dead: the plane is done
		pop	di
		pop	si
		pop	ax
		jmp	pp_dead_skip_next_plane
pp_dead_skip_done:	; dead: return
		retn
		retn	; three unreferenced retn bytes
		retn
		retn
_blt_pp_xor	endp

; _blit_page_to_page_far: far entry. In: DX:AX = request block (source page +0, x +6, y +8; destination
; page +0Eh, x +14h, y +16h; op +1Ch, w +1Eh, h +20h). Does nothing if either page number is above 1.
; Source and destination kind 1 (page). SI, DI, BP, DS, ES kept.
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
		jg	short page_to_page_done
		mov	bp,es:[di+BLTREQ_DST_PAGE]
		cmp	bp,1
		jg	short page_to_page_done
		mov	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE
		mov	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		mov	si,ds:_video_mode
		shl	si,1
		call	word ptr [si+_blt_pp_mode_jt]
page_to_page_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_blit_page_to_page_far	endp

S0AB9_TEXT	ends
		end
