; /* target: SPRITES */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 0CECh).
; Neighbours: uses GFXMODE (2); used by BLITSTUB (9), GFXTEXT (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Sprite and blit drivers (CGA, EGA/VGA, Tandy): the whole far code segment at paragraph 0CECh.
; Far entries, called by SPEAKER's C wrappers: _sprite_bank_fixup_far, _blit_desc_draw_far,
; _rect_show_far, _sprite_list_draw_far, _clip_rect_set_far, _draw_page_set_far,
; _sprite_list_prep_far, _flip_table_init_far and _sprite_draw_far. The first five dispatch by
; _video_mode through bank_fixup_jt..clip_rect_set_jt to the per-mode handlers: cga_* with cga_bank_fixup, cga_clip_rect_set, cga_list_draw and
; cga_blit (mode 0); ega_* with ega_rect_show_ret, ega_bank_fixup, ega_clip_rect_set and ega_list_draw (modes 1 and 2: EGA and VGA share
; every handler); _tdy_blit and the tdy_rect_show.. group (mode 3, Tandy). The handlers (_ega_blit,
; _tdy_blit and the cga_*/ega_* labels) are declared 'label far' but are called near and end in retn.
; NOT LIVE IN THIS RELEASE: only video modes 1 (EGA) and 2 (VGA) can be chosen. GFXMODE's
; _mode_avail is 0,1,1,0,0,0, nothing writes it, and _video_menu_far tests F2 and F3 only. So the CGA
; code (mode 0: _cga_rect_show to the end of cga_blit's blitters) and the Tandy code (mode 3: tdy_rect_show to
; _tdy_blit) are never reached, nor is the abort spr_mode_abort (mode 4) or the retn of mode 5. Forced by a poke
; mode 0 draws into BIOS mode 0Dh with no palette (a black screen) and mode 3 sets no mode
; at all. The latent bugs noted in those handlers cannot show.
; The blitters patch their own code: the 'mov ax,0 / jmp ax'
; at cblt_and_entry_patch, cblt_or_entry_patch, cblt_or_words_patch, cblt_and_words_patch, eblt_handler_patch and tblt_handler_patch are patched before each blit.
; The two *_entry_patch sites get one of two fixed offsets (the single-byte step or the word chain,
; by the parity of the row's byte count); the other four get handler offsets from the tables at the end
; (cblt_and_by_words...tblt_handlers). cs: variables live at spr_video_mode_save, eblt_mapmask_first and spr_mode_byte.
; Offers: _draw_page_ptr, _draw_page_ptr_seg, _draw_base_off, _draw_base_seg, _spr_src_off, _spr_dst_off,
;   _cga_mask_seg_add, _spr_work_ptr, _spr_work_buf, _flip_table, _spr_one_list, _spr_one_list_seg,
;   _cga_color_map, _sprite_list, _sprite_list_seg, _clip_left, _clip_x2_or_w, _clip_top, _clip_y2_or_h,
;   _clip_w_or_x2, _clip_h_or_y2, _spr_dst_col, _spr_dst_row, _spr_skip_rows, _spr_skip_cols, _spr_col,
;   _spr_row, _blit_desc, _blit_src_seg, _blit_mask_off, _blit_mask_seg, _blit_dst_off, _blit_dst_seg,
;   _blit_src_stride, _blit_dst_stride, _blit_width, _blit_rows, _blit_mode, _blit_shift,
;   _blit_clip_flags, _cga_rect_show, _cga_spr_list_set, _cga_spr_list_draw, _cga_spr_clip, _cga_spr_draw,
;   _ega_spr_image_fixup, _ega_spr_list_set, _ega_spr_list_draw, _ega_spr_clip, _ega_spr_draw, _ega_blit,
;   _tdy_blit, _sprite_bank_fixup_far, _blit_desc_draw_far, _rect_show_far, _sprite_list_draw_far,
;   _clip_rect_set_far, _draw_page_set_far, _sprite_list_prep_far, _flip_table_init_far, _sprite_draw_far.
; Needs: _video_mode, _screen_pages.
; named constants (each proved by the code that uses it)
		include	BLITD.INC	; the blit descriptor: BLITD_* fields
CGA_ROW_BYTES     	equ	50h	; Bytes per row of the CGA draw page: row * 80 gives the offset, and it is stored in _blit_dst_stride.
DOS_PRINT_CHAR    	equ	2h	; ah for int 21h in spr_mode_abort: function 2 prints the character in dl.
EGA_ROW_BYTES     	equ	28h	; Bytes per row of an EGA/VGA plane: row * 40 gives the offset, and it is stored in _blit_dst_stride.
GC_IX_DATA_ROTATE 	equ	3h	; Graphics controller index 3 (data rotate / function): out to port 3CEh, then 0 to the data port.
GC_IX_MODE        	equ	5h	; Graphics controller index 5 (mode): out to port 3CEh, then 0 to the data port.
GC_IX_BIT_MASK    	equ	8h	; Graphics controller index 8 (bit mask): in al for the word out to port 3CEh, the mask in ah.
GC_BITMASK_ALL    	equ	0FF08h	; Word out to the graphics controller at the end of _ega_blit: index 8 (bit mask) in al, 0FFh (all bits) in ah.
; The image header: the six words before an image's pixels, at negative offsets from the image pointer
;. _sprite_list_prep_far copies them into the sprite object; _ega_spr_image_fixup swaps their bytes.
IMGH_REC_COUNT	equ	-0Ch	; count of three-word records (copied to SPR_REC_COUNT, clamped to 3)
IMGH_FLAGS	equ	-0Ah	; format word: the low byte goes to SPR_IMG_FLAGS (IMGF_PACKED, IMGF_FORMAT_MASK)
IMGH_ORIGIN_Y	equ	-8	; copied to SPR_ORIGIN_Y
IMGH_ORIGIN_X	equ	-6	; copied to SPR_ORIGIN_X
IMGH_WIDTH	equ	-4	; width (copied to SPR_WIDTH; width * height is the size of a plane)
IMGH_HEIGHT	equ	-2	; height in rows (copied to SPR_HEIGHT)
IMG_HEADER_SIZE   	equ	0Ch	; Size of the image header: six words are copied to the work buffer and the image pointer is set this far past them.
IMGF_PACKED       	equ	40h	; Bit of the image header format byte: the image is packed and is unpacked into the work buffer (unpack_packed).
IMGF_FORMAT_MASK  	equ	0C0h	; Bits of the image header format byte: either one set means the image is not plain (prep_packed).
INT_VIDEO         	equ	10h	; BIOS video interrupt: spr_mode_abort sets text mode 3 through it.
INT_DOS_TERMINATE 	equ	20h	; DOS terminate interrupt: spr_mode_abort ends the program with it.
INT_DOS           	equ	21h	; DOS interrupt: spr_mode_abort prints dl with ah = 2 through it.
MAPMASK_PLANES_0_1	equ	3h	; Byte out to the sequencer data port (3C4h + 1) with index 2 (map mask) selected: planes 0 and 1, then 0 is stored.
MAPMASK_PLANE3    	equ	8h	; Byte out to the sequencer data port (3C4h + 1) with index 2 (map mask) selected: plane 3 only, then bh is stored.
MAPMASK_ALL_PLANES	equ	0Fh	; Byte out to the sequencer data port after index 2 (map mask): all four planes enabled.
PORT_SEQ_INDEX    	equ	3C4h	; EGA/VGA sequencer index port: index 2 (map mask) goes out here, the plane mask to the next port.
PORT_GC_INDEX     	equ	3CEh	; EGA/VGA graphics controller index port: index 8 (bit mask), 5 (mode) and 3 (rotate) go out here, data to the next port.
SEG_COLOR_VIDEO   	equ	0B800h	; Video memory segment loaded into es as the rep movsw destination of the CGA and Tandy rect_show.
SEQ_IX_MAP_MASK   	equ	2h	; Sequencer index 2 (map mask): out to port 3C4h, then the plane mask to the data port.
SEQ_MAPMASK_PLANE2	equ	402h	; Word out to the sequencer port: index 2 (map mask) in al, plane mask 4 (plane 2) in ah.
; A sprite object of the draw list (es:di or es:bx points at one). A STRUC; the fields are plain
; offsets, as the equ lines they replace were. The code reads x and y as [di] and [di+2].
SPROBJ		struc
SPR_X		dw	?	; +00: x of the origin on the page
SPR_Y		dw	?	; +02: y of the origin
SPR_IMG_NO	dw	?	; +04: number of the image: _sprite_list_prep_far takes entry SPR_IMG_NO of the table below
SPR_IMG_TABLE	dd	?	; +06: far pointer to a table of far pointers to images
SPR_FLAGS	db	?	; +0A: flag byte; SPRF_DRAW must be set for the list walkers to draw it, SPRF_FLIP mirrors it
SPR_IMG_FLAGS	db	?	; +0B: _sprite_list_prep_far stores the image header format byte ([di-0Ah]) here
SPR_IMAGE	dd	?	; +0C: far pointer to the image, set by _sprite_list_prep_far and loaded by les for the blit source
SPR_WIDTH	dw	?	; +10: image width copied from the image header; culled against the clip and used as the source stride
SPR_HEIGHT	dw	?	; +12: image height in rows, from the image header; culled and clipped against the clip rows
SPR_ORIGIN_X	dw	?	; +14: subtracted from x to get the left edge (copied from the image header)
SPR_ORIGIN_Y	dw	?	; +16: subtracted from y to get the top row (copied from the image header)
SPR_REC_COUNT	dw	?	; +18: count from the image header, clamped to 3, of three-word records copied to SPR_RECS
SPR_RECS	dw	9 dup (?)	; +1A: up to three three-word records of the image header (what they are is not proved)
SPROBJ		ends
SPR_IMAGE_SEG	equ	SPR_IMAGE+2	; +0E: the segment word of the image pointer
SPR_ROWS_LIMIT    	equ	64h	; A sprite of 100 rows or more is rejected by the EGA and Tandy clip (cmp / jge reject).
SPRF_FLIP         	equ	20h	; Bit of SPR_FLAGS: the walker mirrors the x origin and the unpacker writes the mirror image through _flip_table.
SPRF_DRAW         	equ	80h	; Bit of SPR_FLAGS: the list walkers skip an object without it.
TDY_ROW_BYTES     	equ	0A0h	; Bytes per row of the Tandy draw page: row * 160 gives the offset, and it is stored in _blit_dst_stride.
TDY_BANK_STEP     	equ	2000h	; Distance between the four interleaved row banks of Tandy video memory: added after each of three rows, 6000h taken back after the fourth.
VID_SET_TEXT_MODE3	equ	3h	; ax for int 10h in spr_mode_abort: ah = 0 (set video mode), al = 3 (80x25 colour text).

		JUMPS
_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

S0CEC_TEXT	segment para public 'CODE'
		assume	cs:S0CEC_TEXT, ds:DGROUP

_DATA		segment
		extrn	_video_mode:word
		extrn	_screen_pages:word
		public	_draw_page_ptr, _draw_page_ptr_seg, _draw_base_off, _draw_base_seg, _spr_src_off, _spr_dst_off
		public	_cga_mask_seg_add, _spr_work_ptr, _spr_work_buf, _flip_table, _spr_one_list, _spr_one_list_seg
		public	_cga_color_map, _sprite_list, _sprite_list_seg, _clip_left, _clip_x2_or_w, _clip_top
		public	_clip_y2_or_h, _clip_w_or_x2, _clip_h_or_y2, _spr_dst_col, _spr_dst_row, _spr_skip_rows
		public	_spr_skip_cols, _spr_col, _spr_row, _blit_desc, _blit_src_seg, _blit_mask_off
		public	_blit_mask_seg, _blit_dst_off, _blit_dst_seg, _blit_src_stride, _blit_dst_stride, _blit_width
		public	_blit_rows, _blit_mode, _blit_shift, _blit_clip_flags
; DS:567C-56DD: near tables used only by GFXRECT (the graphics segment): offsets of GFXRECT
; code (mov ax,[bx+_blt_pm_op_jt]; call [bx+_blt_pm_mode_jt]; call [si+_blt_pp_mode_jt]) and EGA graphics
; controller index/value words (_blt_pm_vga_regs, _blt_pp_vga_regs). DS:567C itself is not referenced.
_draw_page_ptr		dd	_screen_pages		; far pointer to _screen_pages
_draw_page_ptr_seg		equ	word ptr _draw_page_ptr+2	; its segment word
_draw_base_off		dw	00000h
_draw_base_seg		dw	00000h
_spr_src_off		dw	00000h
_spr_dst_off		dw	00000h,00000h
_cga_mask_seg_add		dw	00000h
_spr_work_ptr		dw	offset DGROUP:_spr_work_buf	; near pointer to the 4 KB buffer below
_spr_work_buf		dw	2048 dup (0)
_flip_table		dw	128 dup (0)
_spr_one_list		dw	00000h
_spr_one_list_seg		dw	0000h
		db	000h,000h,000h,000h,001h
_cga_color_map		dw	00003h,00000h,00003h,00101h,00103h,00202h,00100h,00302h
_sprite_list		label	dword
		dw	00000h
_sprite_list_seg		dw	00000h
_clip_left		dw	00000h
_clip_x2_or_w		dw	00028h
_clip_top		dw	00000h
_clip_y2_or_h		dw	000C8h
_clip_w_or_x2		dw	00028h
_clip_h_or_y2		dw	000C8h
_spr_dst_col		dw	00000h
_spr_dst_row		dw	00000h
_spr_skip_rows		dw	00000h
_spr_skip_cols		dw	00000h
_spr_col		dw	00000h
_spr_row		dw	00000h
_blit_desc		dw	00000h
_blit_src_seg		dw	00000h
_blit_mask_off		dw	00000h
_blit_mask_seg		dw	00000h
_blit_dst_off		dw	00000h
_blit_dst_seg		dw	00000h
_blit_src_stride		dw	00000h
_blit_dst_stride		dw	00000h
_blit_width		dw	00000h
_blit_rows		dw	0000h
		db	000h
_blit_mode		db	000h
_blit_shift		db	000h
_blit_clip_flags		dw	00000h
_DATA		ends

		public	_cga_rect_show
		public	_cga_spr_list_set
		public	_cga_spr_list_draw
		public	_cga_spr_clip
		public	_cga_spr_draw
		public	_ega_spr_image_fixup
		public	_ega_spr_list_set
		public	_ega_spr_list_draw
		public	_ega_spr_clip
		public	_ega_spr_draw
		public	_ega_blit
		public	_tdy_blit
		public	_sprite_bank_fixup_far
		public	_blit_desc_draw_far
		public	_rect_show_far
		public	_sprite_list_draw_far
		public	_clip_rect_set_far
		public	_draw_page_set_far
		public	_sprite_list_prep_far
		public	_flip_table_init_far
		public	_sprite_draw_far

; ---- CGA (video mode 0): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
; _cga_rect_show (called near): copies a rectangle (x [bp+4..6], y [bp+8..10]) of the draw
; page to video memory at B800h, even and odd rows interleaved. cga_bank_fixup, cga_clip_rect_set and cga_list_draw below
; are the CGA sprite bank fixup, clip setup and list walker (reached through bank_fixup_jt..clip_rect_set_jt).
; stack arguments of rect_show: the code takes the width from a_x1 - a_x0 and the rows from a_y1 - a_y0
a_x0		=	4	; left x
a_x1		=	6	; right x
a_y0		=	8	; top y
a_y1		=	0Ah	; bottom y
_cga_rect_show	label	far
		mov	cx,[bp+a_x1]
		shr	cx,1
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+a_x0]
		shr	di,1
		shr	di,1
		and	di,-2
		sub	cx,di
		add	cx,1
		shr	cx,1
		mov	bx,[bp+a_y0]
		and	bx,-2
		mov	dx,[bp+a_y1]
		sub	dx,bx
		shr	dx,1
		mov	ax,SEG_COLOR_VIDEO
		mov	es,ax
		mov	al,28h
		mul	bl
		mov	bx,cx
; original's bug (latent: the menu only selects EGA/VGA): the source is the address of _draw_base_off,
; not the page offset it holds.
		mov	si,offset _draw_base_off
		add	si,di
		add	di,ax
		add	ax,ax
		add	si,ax
		mov	ax,bx
		add	ax,ax
		mov	bp,CGA_ROW_BYTES
cga_show_row_pair:	; two rows a turn, bx words each: one row, then the next 1000h further on in video memory; the page pointer goes on 80 bytes a row
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,1000h
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		sub	di,1000h
		add	di,bp
		add	si,bp
		dec	dx
		jne	cga_show_row_pair
		retn
; cga_bank_fixup (es:di -> sprite bank): CGA sprite_bank_fixup: turns each entry's big-endian 32-bit
; offset into a far pointer relative to es; stops at a zero entry.
cga_bank_fixup:
		mov	ax,es
		mov	bx,es:[di]
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short cga_bank_done
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		add	di,4
		jmp	cga_bank_fixup
cga_bank_done:	; a zero entry: the end of the bank
		retn
; dead code: nothing reaches this (to cga_clip_rect_set): three C-callable image converters.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
a_src		=	4	; stack arguments of this dead converter (our names): far pointer to the source image
a_dst		=	8	; far pointer to the destination
		lds	si,[bp+a_src]
		les	di,[bp+a_dst]
		mov	ax,[si+IMGH_WIDTH]
		mov	bx,[si+IMGH_HEIGHT]
		mul	bx
		shr	ax,1
		shr	ax,1
		mov	cx,ax
dead_c2p_group:	; one 8-byte group at es:di, four plane words; cx = width * height / 4 groups
		push	cx
		mov	al,es:[di]
		mov	ah,es:[di+2]
		mov	bl,es:[di+4]
		mov	bh,es:[di+6]
		mov	cx,8
		xor	si,si
		xor	dx,dx
dead_c2p_bit_hi:	; one pixel of the planes' first bytes: its 4-bit colour indexes _cga_color_map. A colour that is not 0 gives 2 bits of the pixel word in si; colour 0 gives its 2 bits to dx
		xor	bp,bp
		shl	bh,1
		rcl	bp,1
		shl	bl,1
		rcl	bp,1
		shl	ah,1
		rcl	bp,1
		shl	al,1
		rcl	bp,1
		add	bp,offset _cga_color_map
		shl	si,1
		shl	si,1
		shl	dx,1
		shl	dx,1
		cmp	bp,offset _cga_color_map
		mov	bp,[bp]
		je	short dead_c2p_zero_hi
		and	bp,3
		or	si,bp
		jmp	short dead_c2p_bit_hi_nx
dead_c2p_zero_hi:	; colour 0: the 2 bits go to dx
		and	bp,3
		or	dx,bp
dead_c2p_bit_hi_nx:	; eight pixels; then the planes' second bytes are loaded, and si and the inverse of dx stored in bytes 0..3 of the group
		loop	dead_c2p_bit_hi
		mov	al,es:[di+1]
		mov	ah,es:[di+3]
		mov	bl,es:[di+5]
		mov	bh,es:[di+7]
		mov	es:[di],si
		not	dx
		mov	es:[di+2],dx
		mov	cx,8
		xor	si,si
		xor	dx,dx
dead_c2p_bit_lo:	; the same for the second bytes
		xor	bp,bp
		shl	bh,1
		rcl	bp,1
		shl	bl,1
		rcl	bp,1
		shl	ah,1
		rcl	bp,1
		shl	al,1
		rcl	bp,1
		add	bp,offset _cga_color_map
		shl	si,1
		shl	si,1
		shl	dx,1
		shl	dx,1
		cmp	bp,offset _cga_color_map
		mov	bp,[bp]
		je	short dead_c2p_zero_lo
		and	bp,3
		or	si,bp
		jmp	short dead_c2p_bit_lo_nx
dead_c2p_zero_lo:	; colour 0: the 2 bits go to dx
		and	bp,3
		or	dx,bp
dead_c2p_bit_lo_nx:	; eight pixels; si and the inverse of dx go to bytes 4..7 of the group
		loop	dead_c2p_bit_lo
		mov	es:[di+4],si
		not	dx
		mov	es:[di+6],dx
		add	di,8
		pop	cx
		dec	cx
		je	short dead_c2p_done
		jmp	dead_c2p_group
dead_c2p_done:	; restore and return
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; dead code: the second converter.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
a_src		=	4	; stack arguments: far pointer to the source image
a_dst		=	8	; far pointer to the destination
		lds	si,[bp+a_src]
		les	di,[bp+a_dst]
		mov	bx,si
		mov	al,[si+IMGH_WIDTH]
		mov	ah,[si+IMGH_HEIGHT]
		mul	ah
		shr	ax,1
		shr	ax,1
		add	si,ax
		mov	cx,ax
dead_expand_group:	; one flag byte, read at bx from the start of the data, for 8 output bytes; the bytes are read at si, after the width * height / 4 flag bytes
		push	cx
		mov	ah,[bx]
		inc	bx
		mov	cx,8
dead_expand_bit:	; a set bit copies the next source byte, a clear bit stores 0
		xor	al,al
		shl	ah,1
		jae	short dead_expand_store
		lodsb
dead_expand_store:	; store the byte
		stosb
		loop	dead_expand_bit
		pop	cx
		loop	dead_expand_group
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; dead code: the third converter.
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
a_dst		=	4	; stack arguments: here the destination comes first
a_src		=	8	; far pointer to the source image
		les	di,[bp+a_dst]
		lds	si,[bp+a_src]
		mov	bx,di
		mov	al,es:[di+IMGH_WIDTH]
		mov	ah,es:[di+IMGH_HEIGHT]
		mul	ah
		shr	ax,1
		shr	ax,1
		add	di,ax
		mov	cx,ax
dead_pack_group:	; one 8-byte group of the source, first reordered in place (bytes 0 4 1 5 2 6 3 7)
		push	cx
		push	bx
		mov	ax,[si]
		mov	bx,[si+2]
		mov	cx,[si+4]
		mov	dx,[si+6]
		mov	[si+1],cl
		mov	[si+2],ah
		mov	[si+3],ch
		mov	[si+4],bl
		mov	[si+5],dl
		mov	[si+6],bh
		pop	bx
		xor	ax,ax
		mov	cx,8
dead_pack_byte:	; each byte that is not 0 is stored and sets its bit of the flag byte: the inverse of the converter above
		shl	ah,1
		lodsb
		or	al,al
		je	short dead_pack_byte_nx
		stosb
		or	ah,1
dead_pack_byte_nx:	; eight bytes; then the flag byte is stored at es:bx. At the end ax = the end of the output less the destination's offset, dx = 0
		loop	dead_pack_byte
		mov	es:[bx],ah
		inc	bx
		pop	cx
		loop	dead_pack_group
		mov	si,[bp+4]
		sub	di,si
		mov	ax,di
		xor	dx,dx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		retn
; cga_clip_rect_set: CGA clip_rect_set. It reads the arguments as left, right, top, bottom, as the Tandy
; tdy_clip_rect_set does (EGA's ega_clip_rect_set reads left, top, right, bottom).
; stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
; them. This handler takes the second for the right edge and the third for the top (see above).
a_left		=	4
a_top		=	6
a_right		=	8
a_bottom	=	0Ah
cga_clip_rect_set:	; left and right in bytes (x / 4, even); stores the right edge and the bottom as they are and also as width and height
		mov	cx,[bp+a_top]
		shr	cx,1
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+a_left]
		shr	di,1
		shr	di,1
		and	di,-2
		mov	_clip_w_or_x2,cx
		sub	cx,di
		mov	_clip_left,di
		mov	_clip_x2_or_w,cx
		mov	di,[bp+a_right]
		mov	_clip_top,di
		mov	cx,[bp+a_bottom]
		mov	_clip_h_or_y2,cx
		sub	cx,di
		mov	_clip_y2_or_h,cx
		retn
; cga_list_draw: CGA sprite_list_draw (list pointer at [bp+4]). original's bug (latent: the menu only selects EGA/VGA):
; it ends in retf though _sprite_list_draw_far calls it near (the EGA twin ega_list_draw ends in retn).
; Seen with _video_mode forced to 0 after the menu: the title picture shows (no sprite list), then
; the first sprite_draw of menu_run never returns. The retf pops the near return IP and, as CS, the es
; that _sprite_list_draw_far pushed, so execution leaves the code segment. Only the timer's counters
; still change; no key is read. CGA is not just unoffered: it cannot pass the main menu.
; Confirmed with breaks (tools/walker_ret.py): held at cga_list_draw the stack holds 2D96h (the return
; address in _sprite_list_draw_far) and above it the pushed es (DGROUP); let go, the game is next held at
; DGROUP:2D96h, in the data, and never after the call. The EGA/VGA twin comes back to the caller.
; stack argument of sprite_list_draw
a_list		=	4	; far pointer to the list of sprite objects
cga_list_draw:	; a null list pointer draws nothing
		les	bx,[bp+a_list]
		or	bx,bx
		je	short cga_list_draw_ret
		call	near ptr _cga_spr_list_set
cga_list_draw_ret:	; a null list pointer: nothing to draw. This retf is the bug described above
		retf

; _cga_spr_list_set (called near, es:bx = object list): stores it in _sprite_list and draws it.
_cga_spr_list_set	label	far
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	word ptr _sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short cga_list_set_ret
		call	near ptr _cga_spr_list_draw
cga_list_set_ret:	; the same code as ega_list_set_ret: return
		retn

; _cga_spr_list_draw (called near): walks the object list at _sprite_list, clips and draws each object.
_cga_spr_list_draw	label	far
		les	bx,dword ptr _sprite_list
cga_walk_obj:	; es:bx = the list entry (its es is kept on the stack), es:di = the object; a null pointer ends the list. si = offset _draw_base_off, which the clip adds to the destination offset
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short cga_walk_end_j
		push	bx
		mov	si,offset _draw_base_off
		jmp	short cga_walk_test
cga_walk_end_j:	; the same code as ega_walk_end_j: a relay for a jump out of short range
		jmp	cga_walk_done
cga_walk_next_j:	; the same code as ega_walk_next_j: a relay, to the next object
		jmp	cga_walk_next
cga_walk_test:	; skip an object without SPRF_DRAW. Left edge = x - origin x: its low two bits, doubled, are the shift (2 bits a pixel), the rest the byte column (4 pixels a byte); top = y - origin y. Then the cull against the four clip edges
		mov	al,es:[di+SPR_FLAGS]
		test	al,SPRF_DRAW
		je	cga_walk_next_j
		mov	ax,es:[di+SPR_X]
		sub	ax,es:[di+SPR_ORIGIN_X]
		mov	bx,ax
		and	bx,3
		add	bx,bx
		mov	byte ptr _blit_shift,bl
		sar	ax,1
		sar	ax,1
		mov	word ptr _spr_col,ax
		mov	ax,es:[di+SPR_Y]
		sub	ax,es:[di+SPR_ORIGIN_Y]
		mov	word ptr _spr_row,ax
		mov	dx,word ptr _clip_h_or_y2
		mov	ax,word ptr _spr_row
		cmp	dx,ax
		jle	short cga_walk_culled_j
		mov	dx,word ptr _clip_w_or_x2
		mov	ax,word ptr _spr_col
		cmp	dx,ax
		jle	short cga_walk_culled_j
		mov	dx,ax
		mov	ax,es:[di+SPR_WIDTH]
		add	dx,ax
		js	cga_walk_next_j
		mov	ax,word ptr _clip_left
		cmp	dx,ax
		jle	short cga_walk_culled_j
		mov	ax,word ptr _spr_row
		mov	dx,ax
		mov	ax,es:[di+SPR_HEIGHT]
		add	dx,ax
		js	short cga_walk_culled_j
		mov	ax,word ptr _clip_top
		cmp	dx,ax
		jle	short cga_walk_culled_j
		push	bx
		push	di
		call	near ptr _cga_spr_draw
		pop	di
		pop	bx
cga_walk_culled_j:	; drawn or culled: on to the next object
		jmp	cga_walk_next_j
cga_walk_next:	; the same code as ega_walk_next: the next list entry, 4 bytes on
		pop	bx
		pop	es
		add	bx,4
		jmp	cga_walk_obj
cga_walk_done:	; the same code as ega_walk_done: the list's end
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into _cga_spr_clip).
		test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW
		jne	short cga_dead_cull_test
cga_dead_cull_out_j:	; the same code as ega_dead_cull_out_j: dead, with the code above it
		jmp	cga_clip_reject
cga_dead_cull_test:	; dead: edge tests on _spr_col and _spr_row, each failing to cga_clip_reject
		mov	ax,word ptr _spr_col
		add	ax,es:[di+SPR_WIDTH]
		js	cga_dead_cull_out_j
		cmp	ax,word ptr _clip_left
		jle	cga_dead_cull_out_j
		mov	ax,word ptr _spr_row
		add	ax,es:[di+SPR_HEIGHT]
		js	short cga_clip_reject
		cmp	ax,word ptr _clip_top
		jle	short cga_clip_reject
		cmp	ax,word ptr _spr_col
		jle	short cga_clip_reject
		mov	ax,word ptr _clip_h_or_y2
		cmp	ax,word ptr _spr_row
		jle	short cga_clip_reject

; _cga_spr_clip (called near): computes the clipped source/destination window of one object.
_cga_spr_clip	label	far
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,word ptr _clip_left
		sub	ax,word ptr _spr_col
		jns	short cga_clip_skipc_set
		neg	ax
		mov	word ptr _spr_dst_col,ax
		xor	ax,ax
cga_clip_skipc_set:	; the same code as ega_clip_skipc_set: _spr_skip_cols = the columns left of the clip edge; if any, clip flag bit 1
		mov	word ptr _spr_skip_cols,ax
		and	ax,ax
		je	short cga_clip_right
		or	byte ptr _blit_clip_flags,2
cga_clip_right:	; does the sprite end before the right clip edge? then width = its width - the skipped columns. Clip flag bit 0 is set on both branches
		mov	ax,word ptr _clip_w_or_x2
		sub	ax,word ptr _spr_col
		js	short cga_clip_right_cut
		sub	ax,es:[di+SPR_WIDTH]
		js	short cga_clip_right_cut
		or	byte ptr _blit_clip_flags,1
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,es:[di+SPR_WIDTH]
		mov	word ptr _blit_width,ax
		jmp	short cga_clip_width_set
cga_clip_reject:	; the same code as ega_clip_reject: ax = 0: nothing to draw
		xor	ax,ax
		retn
cga_clip_right_cut:	; cut at the right: width = the clip edge - column - skipped columns
		or	byte ptr _blit_clip_flags,1
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,word ptr _clip_w_or_x2
		sub	ax,word ptr _spr_col
cga_clip_width_set:	; the same code as ega_clip_width_set: store the width; then the rows above the clip top, the same way
		mov	word ptr _blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,word ptr _clip_top
		sub	ax,word ptr _spr_row
		jns	short cga_clip_skipr_set
		neg	ax
		mov	word ptr _spr_dst_row,ax
		xor	ax,ax
cga_clip_skipr_set:	; _spr_skip_rows = the rows above the clip top; then: does the sprite end above the bottom edge?
		mov	word ptr _spr_skip_rows,ax
		mov	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
		js	short cga_clip_bottom_cut
		sub	ax,es:[di+SPR_HEIGHT]
		js	short cga_clip_bottom_cut
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,es:[di+SPR_HEIGHT]
		jmp	short cga_clip_rows_set
cga_clip_bottom_cut:	; cut at the bottom: rows = the bottom edge - row - skipped rows
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
cga_clip_rows_set:	; store the row count; the destination row = _spr_dst_row + _clip_top, times 80 bytes
		mov	word ptr _blit_rows,ax
		mov	ax,word ptr _spr_dst_row
		add	ax,word ptr _clip_top
		test	ax,ax
		je	short cga_clip_dst_off
		mov	bl,CGA_ROW_BYTES
		mul	bl
cga_clip_dst_off:	; destination offset = si + row * 80 + _spr_dst_col + _clip_left; a width or a row count that is 0 or negative rejects; else ax is not 0
		add	ax,si
		add	ax,word ptr _spr_dst_col
		add	ax,word ptr _clip_left
		mov	word ptr _spr_dst_off,ax
		cmp	word ptr _blit_width,0FFFFh
		je	short cga_clip_reject_j
		js	short cga_clip_reject_j
		test	word ptr _blit_rows,0FFFFh
		je	short cga_clip_reject_j
		js	short cga_clip_reject_j
		or	ax,1
		retn
cga_clip_reject_j:	; the same code as ega_clip_reject_j: a relay
		jmp	cga_clip_reject

; _cga_spr_draw (called near): sets up the clip window and the blit descriptor at _blit_desc, then
; cga_blit blits it: patches the row entry (cblt_and_entry_patch/cblt_or_entry_patch) and the shift handlers
; (cblt_and_words_patch/cblt_or_words_patch, from cblt_and_by_words/cblt_or_by_words) by the row's byte count (an odd count enters at the single-byte step;
; the count of words picks the handler: cblt_and_by_words is the AND pass, cblt_or_by_words the OR pass), and loops blt_rows_left rows.
; spr_mode_abort aborts to DOS (text mode, print dl, int 20h).
_cga_spr_draw	label	far
		call	near ptr _cga_spr_clip
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short cga_draw_src_off
		mov	bl,byte ptr es:[di+SPR_WIDTH]
		mul	bl
cga_draw_src_off:	; source offset = skipped rows * the sprite's width (its low byte) + skipped columns; then the descriptor at _blit_desc is filled in
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_rows
		mov	_blit_rows,ax
		mov	ax,_blit_width
		mov	dx,es:[di+SPR_WIDTH]
		mov	_blit_src_stride,dx
		mov	cx,CGA_ROW_BYTES
		mov	_blit_dst_stride,cx
		mov	_blit_width,ax
; original's bug (latent: the menu only selects EGA/VGA): no es: override here or on [di+8] below,
; so the sprite struct is read through DS (the EGA twin at ega_draw_desc uses es:[di+0Ch]).
		les	di,[di+SPR_IMAGE]
		mov	ax,es
		mov	_blit_src_seg,ax
; original's bug: read through DS, as above.
		sub	ax,[di+8]
		add	ax,_cga_mask_seg_add
		mov	_blit_mask_seg,ax
		add	di,_spr_src_off
		mov	_blit_desc,di
		mov	_blit_mask_off,di
		mov	si,_spr_dst_off
		mov	_blit_dst_off,si
		mov	ax,ds
		mov	_blit_dst_seg,ax
		mov	si,offset _blit_desc
		push	es
		push	di
		call	cga_blit
		pop	di
		pop	es
		retn
cga_blit:	; si = the descriptor. Keeps rows - 1, the clip flags and both row steps (stride - width), then patches the entries of the two passes
		mov	ax,[si+BLITD_ROWS]
		dec	ax
		mov	cs:blt_rows_left,ax
		mov	al,[si+BLITD_CLIP_FLAGS]
		mov	cs:blt_clip_bits,al
		mov	bx,[si+BLITD_SRC_STRIDE]
		mov	ax,[si+BLITD_WIDTH]
		sub	bx,ax
		mov	cs:blt_src_row_step,bx
		mov	bx,[si+BLITD_DST_STRIDE]
		sub	bx,ax
		mov	cs:blt_dst_row_step,bx
		test	ax,1
		mov	bx,offset cblt_and_odd_byte
		jne	short cblt_and_entry_set
		mov	bx,offset cblt_and_words_patch
cblt_and_entry_set:	; patch the AND pass's row entry: the single byte first for an odd width, else the word chain
		mov	word ptr cs:cblt_and_entry_patch+1,bx
		test	ax,1
		mov	bx,offset cblt_or_odd_byte
		jne	short cblt_or_entry_set
		mov	bx,offset cblt_or_words_patch
cblt_or_entry_set:	; the same for the OR pass; then both word-chain entries from cblt_and_by_words / cblt_or_by_words by the width without its low bit. es:bp = the mask, ds:si = the destination, cl = the shift, di = the edge mask of that shift
		mov	word ptr cs:cblt_or_entry_patch+1,bx
		xchg	bx,ax
		and	bx,-2
		mov	ax,word ptr cs:cblt_and_by_words[bx]
		mov	word ptr cs:cblt_and_words_patch+1,ax
		mov	ax,word ptr cs:cblt_or_by_words[bx]
		mov	word ptr cs:cblt_or_words_patch+1,ax
		push	word ptr cs:blt_rows_left
		push	ds
		push	si
		les	bp,[si+BLITD_MASK]
		mov	bl,[si+BLITD_SHIFT]
		mov	cl,bl
		xor	bh,bh
		mov	di,word ptr cs:cblt_edge_masks[bx]
		lds	si,[si+BLITD_DST]
cblt_and_row:	; the AND pass, one row: dx = the bits to keep at the left edge (not di); with clip flag bit 1 the mask byte before the row is shifted in instead
		mov	dx,di
		not	dx
		mov	al,cs:blt_clip_bits
		test	al,2
		je	short cblt_and_entry_patch
		mov	dl,es:[bp-1]
		mov	dh,0FFh
		ror	dx,cl
		not	di
		and	dx,di
		not	di
cblt_and_entry_patch:	; the patched jump: to cblt_and_odd_byte or cblt_and_words_patch
		mov	ax,0
		jmp	ax
cblt_and_odd_byte:	; one mask byte, rotated by cl with ones coming in, ANDed into the destination byte; the bits shifted out are carried in dx
		mov	ah,es:[bp]
		mov	al,0FFh
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		and	[si],ah
		inc	si
		inc	bp
		not	di
		xchg	bh,bl
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_words_patch:	; the patched jump into the word chain (cblt_and_w27 down to cblt_and_w1)
		mov	ax,0
		jmp	ax
cblt_and_w27:	; the first of the unrolled copies: one mask word, bytes swapped, rotated by cl, ANDed into the destination word
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w26:	; the same code as cblt_and_w27: one more word, 26 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w25:	; the same code as cblt_and_w27: one more word, 25 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w24:	; the same code as cblt_and_w27: one more word, 24 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w23:	; the same code as cblt_and_w27: one more word, 23 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w22:	; the same code as cblt_and_w27: one more word, 22 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w21:	; the same code as cblt_and_w27: one more word, 21 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w20:	; the same code as cblt_and_w27: one more word, 20 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w19:	; the same code as cblt_and_w27: one more word, 19 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w18:	; the same code as cblt_and_w27: one more word, 18 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w17:	; the same code as cblt_and_w27: one more word, 17 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w16:	; the same code as cblt_and_w27: one more word, 16 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w15:	; the same code as cblt_and_w27: one more word, 15 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w14:	; the same code as cblt_and_w27: one more word, 14 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w13:	; the same code as cblt_and_w27: one more word, 13 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w12:	; the same code as cblt_and_w27: one more word, 12 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w11:	; the same code as cblt_and_w27: one more word, 11 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w10:	; the same code as cblt_and_w27: one more word, 10 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w9:	; the same code as cblt_and_w27: one more word, 9 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w8:	; the same code as cblt_and_w27: one more word, 8 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w7:	; the same code as cblt_and_w27: one more word, 7 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w6:	; the same code as cblt_and_w27: one more word, 6 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w5:	; the same code as cblt_and_w27: one more word, 5 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w4:	; the same code as cblt_and_w27: one more word, 4 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w3:	; the same code as cblt_and_w27: one more word, 3 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w2:	; the same code as cblt_and_w27: one more word, 2 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_and_w1:	; the same code as cblt_and_w27: one more word, 1 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		and	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
		mov	al,cs:blt_clip_bits
		and	al,1
		jne	short cblt_and_row_next
		or	dx,di
		and	[si],dh
cblt_and_row_next:	; next row: both pointers go on by their row steps; after the last row, the OR pass
		dec	word ptr cs:blt_rows_left
		js	short cblt_or_setup
		add	bp,cs:blt_src_row_step
		add	si,cs:blt_dst_row_step
		jmp	cblt_and_row
cblt_or_setup:	; the OR pass: the descriptor again; es:bp = the image, ds:si = the destination
		pop	si
		pop	ds
		pop	word ptr cs:blt_rows_left
		mov	cl,[si+BLITD_SHIFT]
		les	bp,[si+BLITD_SRC]
		lds	si,[si+BLITD_DST]
cblt_or_row:	; one row, as cblt_and_row with zeros coming in
		mov	dx,0
		mov	al,cs:blt_clip_bits
		test	al,2
		je	short cblt_or_entry_patch
		mov	dl,es:[bp-1]
		xor	dh,dh
		ror	dx,cl
		not	di
		and	dx,di
		not	di
cblt_or_entry_patch:	; the patched jump: to cblt_or_odd_byte or cblt_or_words_patch
		mov	ax,0
		jmp	ax
cblt_or_odd_byte:	; one image byte rotated by cl and ORed into the destination byte; the bits shifted out are carried in dx
		mov	ah,es:[bp]
		xor	al,al
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		or	[si],ah
		inc	si
		inc	bp
		not	di
		xchg	bh,bl
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_words_patch:	; the patched jump into the word chain (cblt_or_w27 down to cblt_or_w1)
		mov	ax,0
		jmp	ax
cblt_or_w27:	; the first of the unrolled copies: one image word, bytes swapped, rotated by cl, ORed into the destination word
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w26:	; the same code as cblt_or_w27: one more word, 26 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w25:	; the same code as cblt_or_w27: one more word, 25 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w24:	; the same code as cblt_or_w27: one more word, 24 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w23:	; the same code as cblt_or_w27: one more word, 23 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w22:	; the same code as cblt_or_w27: one more word, 22 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w21:	; the same code as cblt_or_w27: one more word, 21 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w20:	; the same code as cblt_or_w27: one more word, 20 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w19:	; the same code as cblt_or_w27: one more word, 19 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w18:	; the same code as cblt_or_w27: one more word, 18 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w17:	; the same code as cblt_or_w27: one more word, 17 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w16:	; the same code as cblt_or_w27: one more word, 16 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w15:	; the same code as cblt_or_w27: one more word, 15 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w14:	; the same code as cblt_or_w27: one more word, 14 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w13:	; the same code as cblt_or_w27: one more word, 13 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w12:	; the same code as cblt_or_w27: one more word, 12 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w11:	; the same code as cblt_or_w27: one more word, 11 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w10:	; the same code as cblt_or_w27: one more word, 10 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w9:	; the same code as cblt_or_w27: one more word, 9 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w8:	; the same code as cblt_or_w27: one more word, 8 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w7:	; the same code as cblt_or_w27: one more word, 7 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w6:	; the same code as cblt_or_w27: one more word, 6 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w5:	; the same code as cblt_or_w27: one more word, 5 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w4:	; the same code as cblt_or_w27: one more word, 4 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w3:	; the same code as cblt_or_w27: one more word, 3 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w2:	; the same code as cblt_or_w27: one more word, 2 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
cblt_or_w1:	; the same code as cblt_or_w27: one more word, 1 left in the row
		mov	ax,es:[bp]
		xchg	al,ah
		ror	ax,cl
		mov	bx,ax
		and	ax,di
		or	ax,dx
		xchg	al,ah
		or	[si],ax
		inc	si
		inc	si
		inc	bp
		inc	bp
		not	di
		and	bx,di
		mov	dx,bx
		not	di
		mov	al,cs:blt_clip_bits
		and	al,1
		jne	short cblt_or_row_next
		or	[si],dh
cblt_or_row_next:	; next row; after the last one, return
		dec	word ptr cs:blt_rows_left
		js	short cblt_done
		add	bp,cs:blt_src_row_step
		add	si,cs:blt_dst_row_step
		jmp	cblt_or_row
cblt_done:	; return to _cga_spr_draw
		retn
; spr_mode_abort: abort (video_mode 4 in every table): text mode 3, print the character in al, int 20h.
; Also reached from _ega_blit (eblt_bad_step, a step that is not 2 or 4) with AH = 1 and AL as it was: the
; character printed is then whatever AL held.
; spr_mode_abort (al = a character): the handler of video mode 4 in every table below, and where _ega_blit
; goes on a step it does not know: text mode 3, prints al through DOS, and ends the program (int 20h).
spr_mode_abort:
		push	ax
		mov	ax,VID_SET_TEXT_MODE3
		int	INT_VIDEO
		pop	ax
		mov	dl,al
		mov	ah,DOS_PRINT_CHAR
		int	INT_DOS
		int	INT_DOS_TERMINATE
; ega_rect_show_ret: EGA/VGA rect_show: nothing to do.
ega_rect_show_ret:
		retn
; ega_bank_fixup (es:di -> sprite bank): EGA/VGA sprite_bank_fixup: as cga_bank_fixup, with _ega_spr_image_fixup on each entry.
ega_bank_fixup:
; A bank is a list of 4-byte entries, each a 32-bit big-endian offset from the start of the bank's
; segment. Each
; becomes a far pointer: the high word (byte-swapped, rotated: x 1000h) and the offset's paragraphs
; are added to the bank's segment, the low four bits + 800h become the offset. Then the image at
; that pointer is fixed up, and the next entry is taken until one is 0.
		mov	ax,es
		mov	bx,es:[di]
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short ega_bank_done
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		call	near ptr _ega_spr_image_fixup
		add	di,4
		jmp	ega_bank_fixup
; the entry with both words 0 ends the bank
ega_bank_done:
		retn

; _ega_spr_image_fixup (called near): reorders the bytes of an image's 8-byte groups in place for the
; video mode in _video_mode (saved in spr_video_mode_save). Its only caller is the EGA/VGA ega_bank_fixup, so the
; video_mode 0 branch (efix_dead_cga_row) is never reached: the CGA driver's fixup cga_bank_fixup does not call it.
_ega_spr_image_fixup	label	far
		push	ds
		push	di
		push	si
		push	ax
		push	cx
		mov	ax,word ptr _video_mode
		mov	cs:spr_video_mode_save,ax
		lds	di,es:[di]
		mov	cx,[di+IMGH_HEIGHT]
		xchg	ch,cl
		mov	[di+IMGH_HEIGHT],cx
		and	cx,cx
		js	short efix_exit_j
		je	short efix_exit_j
		jmp	short efix_header
; a height of 0 or less: nothing to do
efix_exit_j:
		jmp	efix_exit
; The header words are stored high byte first in the file: each is byte-swapped in place (height above,
; then width, origin x, origin y, the record count, the format word). A packed or special image
; (IMGF_FORMAT_MASK) is left as it is.
efix_header:
		mov	ax,[di+IMGH_WIDTH]
		xchg	ah,al
		mov	[di+IMGH_WIDTH],ax
		mov	ax,[di+IMGH_ORIGIN_X]
		xchg	ah,al
		mov	[di+IMGH_ORIGIN_X],ax
		mov	ax,[di+IMGH_ORIGIN_Y]
		xchg	ah,al
		mov	[di+IMGH_ORIGIN_Y],ax
		mov	ax,[di+IMGH_REC_COUNT]
		xchg	ah,al
		mov	[di+IMGH_REC_COUNT],ax
		mov	ax,[di+IMGH_FLAGS]
		xchg	al,ah
		mov	[di+IMGH_FLAGS],ax
		and	al,IMGF_FORMAT_MASK
		jne	efix_exit_j
		mov	si,di
; video_mode 0 falls into efix_dead_cga_row: never reached (see above).
		mov	ax,cs:spr_video_mode_save
		cmp	ax,0
		jne	efix_row
efix_dead_cga_row:	; dead (video mode 0): dx = width / 4 groups a row; none, nothing to do
		mov	ax,[di+IMGH_WIDTH]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	efix_exit_j
		je	efix_exit_j
efix_dead_cga_group:	; dead: one 8-byte group, bytes exchanged in place
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		mov	ax,[si]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si],bx
		mov	ax,[si+4]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si+4],bx
		xor	ax,ax
		mov	[si+2],ax
		mov	[si+6],ax
		add	si,8
		dec	dx
		jne	short efix_dead_group_j
		loop	short efix_dead_row_j
		jmp	short efix_exit
efix_dead_group_j:	; a relay (dead)
		jmp	efix_dead_cga_group
efix_dead_row_j:	; a relay (dead)
		jmp	efix_dead_cga_row
; EGA/VGA: for each of the height's rows (cx), width/4 groups of 8 bytes; in each group bytes 1..6 are
; permuted in place (1<-2, 2<-4, 4<-1; 3<-6, 6<-5, 5<-3), bytes 0 and 7 stay.
efix_row:
		mov	ax,[di+IMGH_WIDTH]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	short efix_exit
		je	short efix_exit
efix_group:	; one 8-byte group: the permutation described above
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		add	si,8
		dec	dx
		jne	efix_group
		loop	efix_row
; restore and return
efix_exit:
		pop	cx
		pop	ax
		pop	si
		pop	di
		pop	ds
		retn
spr_video_mode_save		dw	0		; saved by _ega_spr_image_fixup (cs: variable)
; ega_clip_rect_set: EGA/VGA clip_rect_set (left, top, right, bottom at [bp+4..0Ah]).
; stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
; them. This is the live handler: left, top, right, bottom.
a_left		=	4
a_top		=	6
a_right		=	8
a_bottom	=	0Ah
ega_clip_rect_set:	; the live handler: left, top, right, bottom
; x in bytes (8 pixels), rounded down to an even byte: _clip_left = left/8, _clip_x2_or_w = (right+1)/8,
; _clip_w_or_x2 = their difference; rows as given: _clip_top, _clip_y2_or_h = bottom, _clip_h_or_y2 = bottom - top.
		mov	ax,[bp+a_left]
		shr	ax,1
		shr	ax,1
		shr	ax,1
		and	ax,0FFFEh
		mov	word ptr _clip_left,ax
		mov	dx,[bp+a_right]
		inc	dx
		shr	dx,1
		shr	dx,1
		shr	dx,1
		and	dx,-2
		mov	word ptr _clip_x2_or_w,dx
		sub	dx,ax
		mov	word ptr _clip_w_or_x2,dx
		mov	ax,[bp+a_top]
		mov	word ptr _clip_top,ax
		mov	dx,[bp+a_bottom]
		mov	word ptr _clip_y2_or_h,dx
		sub	dx,ax
		mov	word ptr _clip_h_or_y2,dx
		retn
; ega_list_draw: EGA/VGA sprite_list_draw (list pointer at [bp+4]).
; stack argument of sprite_list_draw
a_list		=	4	; far pointer to the list of sprite objects
ega_list_draw:	; a null list pointer draws nothing
		les	bx,[bp+a_list]
		or	bx,bx
		je	short ega_list_draw_ret
		call	near ptr _ega_spr_list_set
; a null list pointer: nothing
ega_list_draw_ret:
		retn

; _ega_spr_list_set (called near, es:bx = object list): the 16-colour twin of _cga_spr_list_set.
_ega_spr_list_set	label	far
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	word ptr _sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short ega_list_set_ret
		call	near ptr _ega_spr_list_draw
; null: nothing
ega_list_set_ret:
		retn

; _ega_spr_list_draw (called near): walks the object list at _sprite_list and clips each against the view.
_ega_spr_list_draw	label	far
		les	bx,_sprite_list
; The list is far pointers to sprite objects, ended by a null pointer. es:bx = the list entry, es:di =
; the object (the list's es is kept on the stack while an object is handled).
ega_walk_obj:
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short ega_walk_end_j
		push	bx
		jmp	short ega_walk_test
; jump islands: the conditional jumps below are out of short range
ega_walk_end_j:
		jmp	ega_walk_done
ega_walk_next_j:	; a relay, to the next object
		jmp	ega_walk_next
; Skip an object without SPRF_DRAW. Left edge: x - origin x, or for a flipped object x - 4 * width +
; origin x (width counts 4 pixels a unit here).
ega_walk_test:
		mov	al,es:[di+SPR_FLAGS]
		test	al,SPRF_DRAW
		je	ega_walk_next_j
		mov	ax,es:[di+SPR_X]
		test	byte ptr es:[di+SPR_FLAGS],SPRF_FLIP
		je	short ega_walk_x_noflip
		mov	bx,es:[di+SPR_WIDTH]
		shl	bx,1
		shl	bx,1
		sub	ax,bx
		add	ax,es:[di+SPR_ORIGIN_X]
		jmp	short ega_walk_x_snap
ega_walk_x_noflip:	; not flipped: left edge = x - origin x
		sub	ax,es:[di+SPR_ORIGIN_X]
; flag bit 0: snap the left edge to the nearest multiple of 8 pixels
ega_walk_x_snap:
		test	byte ptr es:[di+SPR_FLAGS],1
		je	short ega_walk_cull
		add	ax,4
		and	ax,0FFF8h
; The shift within the byte (x & 7) goes to blt_x_shift, the byte column (x / 8) to _spr_col, the top row
; (y - origin y) to _spr_row. Then the object is skipped if it is wholly outside: top at or below
; _clip_y2_or_h, left at or right of _clip_x2_or_w, right edge (column + width/2) negative or left of
; _clip_left, bottom row (row + height) negative or above _clip_top. Otherwise _ega_spr_draw.
ega_walk_cull:
		mov	bx,ax
		and	bx,7
		mov	cs:blt_x_shift,bl
		sar	ax,1
		sar	ax,1
		sar	ax,1
		mov	_spr_col,ax
		mov	ax,es:[di+SPR_Y]
		sub	ax,es:[di+SPR_ORIGIN_Y]
		mov	_spr_row,ax
		mov	dx,_clip_y2_or_h
		mov	ax,_spr_row
		cmp	dx,ax
		jle	ega_walk_next_j
		mov	dx,_clip_x2_or_w
		mov	ax,_spr_col
		cmp	dx,ax
		jle	ega_walk_next_j
		mov	dx,ax
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		add	dx,ax
		js	ega_walk_next_j
		mov	ax,_clip_left
		cmp	dx,ax
		jl	ega_walk_next_j
		mov	ax,_spr_row
		mov	dx,ax
		mov	ax,es:[di+SPR_HEIGHT]
		add	dx,ax
		js	short ega_walk_next
		mov	ax,_clip_top
		cmp	dx,ax
		jl	short ega_walk_next
		push	bx
		push	di
		call	near ptr _ega_spr_draw
		pop	di
		pop	bx
		jmp	ega_walk_next_j
; next list entry (4 bytes)
ega_walk_next:
		pop	bx
		pop	es
		add	bx,4
		jmp	ega_walk_obj
; the null entry: drop the saved es and return
ega_walk_done:
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into _ega_spr_clip).
		test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW
		jne	short ega_dead_cull_test
ega_dead_cull_out_j:	; dead, with the code above it
		jmp	ega_clip_reject
ega_dead_cull_test:	; dead: edge tests on _spr_col and _spr_row (width / 2 bytes; 100 rows or more fail), each failing to ega_clip_reject
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		add	ax,_spr_col
		js	ega_dead_cull_out_j
		cmp	ax,_clip_left
		jle	ega_dead_cull_out_j
		mov	ax,es:[di+SPR_HEIGHT]
		cmp	ax,SPR_ROWS_LIMIT
		jge	ega_dead_cull_out_j
		add	ax,_spr_row
		js	ega_clip_reject
		cmp	ax,_clip_top
		jle	ega_clip_reject
		mov	ax,_clip_x2_or_w
		cmp	ax,_spr_col
		jle	short ega_clip_reject
		mov	ax,_clip_top
		add	ax,_clip_y2_or_h
		js	short ega_clip_reject
		cmp	ax,_spr_row
		jle	short ega_clip_reject

; _ega_spr_clip (called near): the 16-colour twin of _cga_spr_clip (clip window).
_ega_spr_clip	label	far
; In: es:di = the object, _spr_col/_spr_row = its top left in bytes and rows. Out: ax = 0 rejected, 1 to
; draw; _spr_skip_cols/_spr_skip_rows = what is cut off at the left/top, _blit_width (bytes) and
; _blit_rows = what is left, _spr_dst_off = the page offset of the first byte, _blit_clip_flags bit 1 =
; cut at the left, bit 0 = cut at the right.
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,word ptr _clip_left
		sub	ax,word ptr _spr_col
		jns	short ega_clip_skipc_set
		neg	ax
		mov	word ptr _spr_dst_col,ax
		xor	ax,ax
; _spr_skip_cols = columns left of the clip (0 if none; then _spr_dst_col = the distance into the clip)
ega_clip_skipc_set:
		mov	word ptr _spr_skip_cols,ax
		and	ax,ax
		je	short ega_clip_right
		or	byte ptr _blit_clip_flags,2
; does the right edge (column + width/2 + 1: one more byte for the shifted bits) pass _clip_x2_or_w?
ega_clip_right:
		mov	ax,word ptr _clip_x2_or_w
		sub	ax,word ptr _spr_col
		js	short ega_clip_right_cut
		mov	bx,es:[di+SPR_WIDTH]
		shr	bx,1
		inc	bx
		sub	ax,bx
		js	short ega_clip_right_cut
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		sub	ax,word ptr _spr_skip_cols
		jns	short ega_clip_width_pos
		xor	ax,ax
; no cut at the right: the width is width/2 - skipped columns
ega_clip_width_pos:
		mov	word ptr _blit_width,ax
		jmp	short ega_clip_width_set
; ax = 0: nothing to draw
ega_clip_reject:
		xor	ax,ax
		retn
; cut at the right: the width is _clip_x2_or_w - column - skipped columns
ega_clip_right_cut:
		mov	ax,word ptr _spr_skip_cols
		neg	ax
		add	ax,word ptr _clip_x2_or_w
		sub	ax,word ptr _spr_col
		or	byte ptr _blit_clip_flags,1
; the same for the rows: _spr_skip_rows = rows above the clip, else _spr_dst_row = rows into it
ega_clip_width_set:
		mov	word ptr _blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,word ptr _clip_top
		sub	ax,word ptr _spr_row
		jns	short ega_clip_skipr_set
		neg	ax
		mov	word ptr _spr_dst_row,ax
		xor	ax,ax
ega_clip_skipr_set:	; _spr_skip_rows = the rows above the clip top; then the bottom edge, _clip_top + _clip_h_or_y2
		mov	word ptr _spr_skip_rows,ax
		mov	ax,word ptr _clip_top
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
		js	short ega_clip_bottom_cut
		sub	ax,es:[di+SPR_HEIGHT]
		js	short ega_clip_bottom_cut
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,es:[di+SPR_HEIGHT]
		jmp	short ega_clip_rows_set
; cut at the bottom: rows = top + _clip_h_or_y2 - row - skipped rows
ega_clip_bottom_cut:
		mov	ax,word ptr _spr_skip_rows
		neg	ax
		add	ax,word ptr _clip_top
		add	ax,word ptr _clip_h_or_y2
		sub	ax,word ptr _spr_row
; destination offset = (_spr_dst_row + _clip_top) * 40 + page base + _spr_dst_col + _clip_left
ega_clip_rows_set:
		mov	word ptr _blit_rows,ax
		mov	ax,word ptr _spr_dst_row
		add	ax,word ptr _clip_top
		test	ax,ax
		je	short ega_clip_dst_off
		mov	bl,EGA_ROW_BYTES
		mul	bl
; add the page base and the columns; then reject an empty or negative width or row count, and 100
; rows or more (SPR_ROWS_LIMIT)
ega_clip_dst_off:
		add	ax,word ptr _draw_base_off
		add	ax,word ptr _spr_dst_col
		add	ax,word ptr _clip_left
		mov	word ptr _spr_dst_off,ax
		mov	ax,word ptr _blit_width
		and	ax,ax
		je	short ega_clip_reject_j
		js	short ega_clip_reject_j
		mov	ax,word ptr _blit_rows
		and	ax,ax
		je	short ega_clip_reject_j
		js	short ega_clip_reject_j
		cmp	ax,SPR_ROWS_LIMIT
		jge	short ega_clip_reject_j
		or	ax,1
		retn
ega_clip_reject_j:	; a relay
		jmp	ega_clip_reject

; _ega_spr_draw (called near): sets up the blit descriptor at _blit_desc and calls _ega_blit.
_ega_spr_draw	label	far
; The clip's answer in ax is not tested here; _ega_blit itself returns at once only when the row count
; is 0 or less.
; Source offset = skipped rows * (2 * width) + 4 * skipped columns: an image row is 4 bytes (one per
; plane) for each 8-pixel column, and SPR_WIDTH counts half-columns.
		call	near ptr _ega_spr_clip
		mov	ax,word ptr _spr_skip_rows
		test	ax,ax
		je	short ega_draw_src_off
		mov	bl,byte ptr es:[di+SPR_WIDTH]
		add	bl,bl
		mul	bl
ega_draw_src_off:	; source offset = skipped rows * 2 * width (its low byte) + 4 * skipped columns, four plane bytes a column; dx = width / 2; blit mode 0
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		mov	word ptr _spr_src_off,ax
		mov	ax,word ptr _blit_width
		mov	dx,es:[di+SPR_WIDTH]
		shr	dx,1
		mov	cl,EGA_ROW_BYTES
		sub	cl,al
		xor	ch,ch
		mov	dh,ch
		mov	byte ptr _blit_mode,0
		jmp	short ega_draw_desc
; dead code: nothing reaches this blit_mode 1 entry (to ega_draw_desc).
		mov	ax,word ptr _spr_skip_rows
		test	ax,ax
		je	short ega_dead_m1_src_off
		mov	bl,byte ptr es:[di+SPR_WIDTH]
		mul	bl
ega_dead_m1_src_off:	; dead: the mode 1 variant, 2 bytes a skipped column
		add	ax,word ptr _spr_skip_cols
		add	ax,word ptr _spr_skip_cols
		mov	word ptr _spr_src_off,ax
		mov	ax,word ptr _blit_width
		mov	dx,es:[di+SPR_WIDTH]
		shr	dx,1
		mov	cl,EGA_ROW_BYTES
		sub	cl,al
		xor	ch,ch
		mov	byte ptr _blit_mode,1
; Fill the descriptor: shift, source = image + offset, destination = page + _spr_dst_off, destination
; stride 40, source stride = width/2 (dx), and draw.
ega_draw_desc:
		push	es
		push	di
		mov	al,cs:blt_x_shift
		mov	byte ptr _blit_shift,al
		les	bp,es:[di+SPR_IMAGE]
		add	bp,word ptr _spr_src_off
		mov	word ptr _blit_desc,bp
		mov	ax,es
		mov	word ptr _blit_src_seg,ax
		mov	si,word ptr _spr_dst_off
		mov	word ptr _blit_dst_off,si
		mov	ax,word ptr _draw_base_seg
		mov	word ptr _blit_dst_seg,ax
		mov	word ptr _blit_dst_stride,EGA_ROW_BYTES
		mov	word ptr _blit_src_stride,dx
		mov	si,offset _blit_desc
		call	near ptr _ega_blit
		pop	di
		pop	es
		retn

; _ega_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): EGA planar blit; programs the
; graphics controller, picks a row handler from eblt_step_modes by mode, patches eblt_handler_patch and
; the plane pattern words below, then runs the row handlers (eblt_col_40 on).
_ega_blit	label	far
		push	ds
		mov	al,[si+BLITD_CLIP_FLAGS]
		mov	cs:blt_clip_bits,al
		mov	al,[si+BLITD_SHIFT]
		mov	cs:blt_x_shift,al
		mov	ax,[si+BLITD_ROWS]
		dec	ax
		mov	cs:blt_rows_left,ax
		js	eblt_done
; (a row count of 0 or less: return at once)
eblt_setup:
; bx = width in columns; blt_dst_row_step = destination stride - width; cx = source stride - width
; (scaled below by the mode's bytes per column). Then the adapter is put in a known state: graphics
; mode register 0 (write mode 0), data rotate 0 (replace), map mask all planes. The pairs of short
; jumps are I/O delays.
		mov	bx,[si+BLITD_WIDTH]
		mov	ax,[si+BLITD_DST_STRIDE]
		sub	ax,bx
		mov	cs:blt_dst_row_step,ax
		mov	cx,[si+BLITD_SRC_STRIDE]
		sub	cx,bx
		mov	al,[si+BLITD_MODE]
		push	dx
		push	ax
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_MODE
		out	dx,al
		jmp	short eblt_gc5_delay
eblt_gc5_delay:	; a jump to the next instruction: a short delay between the two port writes
		jmp	short eblt_gc5_data
eblt_gc5_data:	; graphics controller, mode register = 0
		inc	dx
		mov	al,0
		out	dx,al
		pop	ax
		pop	dx
		push	dx
		push	ax
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_DATA_ROTATE
		out	dx,al
		jmp	short eblt_gc3_delay
eblt_gc3_delay:	; a jump to the next instruction: a short delay between the two port writes
		jmp	short eblt_gc3_data
eblt_gc3_data:	; graphics controller, data rotate register = 0
		inc	dx
		mov	al,0
		out	dx,al
		pop	ax
		pop	dx
		push	dx
		push	ax
		mov	dx,PORT_SEQ_INDEX
		mov	al,SEQ_IX_MAP_MASK
		out	dx,al
		jmp	short eblt_seq2_delay
eblt_seq2_delay:	; a jump to the next instruction: a short delay between the two port writes
		jmp	short eblt_seq2_data
eblt_seq2_data:	; sequencer, map mask = all planes
		inc	dx
		mov	al,MAPMASK_ALL_PLANES
		out	dx,al
		pop	ax
		pop	dx
; eblt_step_modes[mode] (6 bytes: handler list, row entry, bytes per column). The row's handler is
; list[width]: the unrolled code is entered where exactly `width` columns are left. Its offset is
; patched into the jump at eblt_handler_patch; ax = the row entry.
		add	bx,bx
		xor	ah,ah
		add	ax,ax
		mov	dx,ax
		add	ax,ax
		add	ax,dx
		mov	bp,offset eblt_step_modes
		add	bp,ax
		mov	dx,cs:[bp+4]
		mov	di,cs:[bp]
		mov	ax,cs:[bx+di]
		mov	word ptr cs:eblt_handler_patch+1,ax
		mov	ax,cs:[bp+2]
		push	ax
		push	bx
		mov	al,cs:spr_mode_byte
		mov	bx,offset ega_plane_seq
		and	al,40h
		je	short eblt_planes_copy
		mov	bx,offset ega_plane_seq_alt
; copy the four map mask values (plane order) the column code uses into its cs: variables
eblt_planes_copy:
		mov	ax,cs:[bx]
		mov	cs:eblt_mapmask_first,ax
		mov	al,cs:[bx+2]
		mov	cs:eblt_mapmask_2,al
		mov	al,cs:[bx+4]
		mov	cs:eblt_mapmask_3,al
		mov	al,cs:[bx+6]
		mov	cs:eblt_mapmask_4,al
		pop	bx
		pop	ax
		les	bp,[si+BLITD_SRC]
		lds	si,[si+BLITD_DST]
		mov	bl,cs:blt_x_shift
		xor	bh,bh
		add	bx,bx
		mov	di,word ptr cs:eblt_edge_masks[bx]
		cmp	dx,4
		je	short eblt_step4
		cmp	dx,2
		je	short eblt_step2
		cmp	dx,1
		je	short eblt_bad_step_j
		cmp	dx,3
		je	short eblt_bad_step_j
; a step other than 2 or 4: abort (the tables hold only 4 and 2)
eblt_bad_step:
		mov	ah,1
		jmp	spr_mode_abort
eblt_bad_step_j:	; a relay
		jmp	eblt_bad_step
; blt_src_row_step = (source stride - width) * bytes per column; es:bp = source, ds:si = destination, di = the edge mask for the shift; then the row entry
eblt_step4:
		add	cx,cx
eblt_step2:	; a step of 2 doubles the count once; a step of 4 came in one instruction higher and doubles it twice
		add	cx,cx
		mov	cs:blt_src_row_step,cx
		jmp	ax
; Patched by the setup above: the plane pattern for the current mode.
eblt_mapmask_first		dw	0
eblt_mapmask_2		db	0
eblt_mapmask_3		db	0
eblt_mapmask_4		db	0
ega_plane_seq		dw	0102h,2,4,8		; plane patterns, mode bit 40h clear
ega_plane_seq_alt		dw	0102h,2,8,4		; mode bit 40h set
; One 8-pixel column of a mode 0 image: four source bytes, one per plane (ax = planes a,b; dx = c,d).
; Both words are rotated right by the shift; the mask di keeps, in each byte, the bits that stay in this
; column, and they are joined with the bits carried from the column before (bx, cx). The OR of the four
; plane bytes goes to the bit mask register: only pixels with a colour other than 0 are written. The
; read of [si] loads the latches; then each plane byte is written with the map mask on its plane
; (eblt_mapmask_first..4). Last, the rotated words are taken back and the bits the rotation moved out
; (the other mask) become the carry for the next column, with the bytes of each word swapped back.
eblt_col_40:
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_39:	; the same code as eblt_col_40: one more 8-pixel column, 39 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_38:	; the same code as eblt_col_40: one more 8-pixel column, 38 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_37:	; the same code as eblt_col_40: one more 8-pixel column, 37 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_36:	; the same code as eblt_col_40: one more 8-pixel column, 36 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_35:	; the same code as eblt_col_40: one more 8-pixel column, 35 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_34:	; the same code as eblt_col_40: one more 8-pixel column, 34 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_33:	; the same code as eblt_col_40: one more 8-pixel column, 33 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_32:	; the same code as eblt_col_40: one more 8-pixel column, 32 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_31:	; the same code as eblt_col_40: one more 8-pixel column, 31 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_30:	; the same code as eblt_col_40: one more 8-pixel column, 30 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_29:	; the same code as eblt_col_40: one more 8-pixel column, 29 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_28:	; the same code as eblt_col_40: one more 8-pixel column, 28 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_27:	; the same code as eblt_col_40: one more 8-pixel column, 27 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_26:	; the same code as eblt_col_40: one more 8-pixel column, 26 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_25:	; the same code as eblt_col_40: one more 8-pixel column, 25 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_24:	; the same code as eblt_col_40: one more 8-pixel column, 24 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_23:	; the same code as eblt_col_40: one more 8-pixel column, 23 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_22:	; the same code as eblt_col_40: one more 8-pixel column, 22 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_21:	; the same code as eblt_col_40: one more 8-pixel column, 21 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_20:	; the same code as eblt_col_40: one more 8-pixel column, 20 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_19:	; the same code as eblt_col_40: one more 8-pixel column, 19 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_18:	; the same code as eblt_col_40: one more 8-pixel column, 18 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_17:	; the same code as eblt_col_40: one more 8-pixel column, 17 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_16:	; the same code as eblt_col_40: one more 8-pixel column, 16 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_15:	; the same code as eblt_col_40: one more 8-pixel column, 15 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_14:	; the same code as eblt_col_40: one more 8-pixel column, 14 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_13:	; the same code as eblt_col_40: one more 8-pixel column, 13 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_12:	; the same code as eblt_col_40: one more 8-pixel column, 12 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_11:	; the same code as eblt_col_40: one more 8-pixel column, 11 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_10:	; the same code as eblt_col_40: one more 8-pixel column, 10 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_9:	; the same code as eblt_col_40: one more 8-pixel column, 9 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_8:	; the same code as eblt_col_40: one more 8-pixel column, 8 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_7:	; the same code as eblt_col_40: one more 8-pixel column, 7 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_6:	; the same code as eblt_col_40: one more 8-pixel column, 6 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_5:	; the same code as eblt_col_40: one more 8-pixel column, 5 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_4:	; the same code as eblt_col_40: one more 8-pixel column, 4 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_3:	; the same code as eblt_col_40: one more 8-pixel column, 3 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_2:	; the same code as eblt_col_40: one more 8-pixel column, 2 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_col_1:	; the same code as eblt_col_40: one more 8-pixel column, 1 left in the row
		mov	ax,es:[bp]
		mov	dx,es:[bp+2]
		add	bp,4
		push	cx
		mov	cl,cs:blt_x_shift
		ror	ax,cl
		ror	dx,cl
		pop	cx
		push	ax
		push	dx
		and	ax,di
		and	dx,di
		or	bx,ax
		or	cx,dx
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
		inc	si
		pop	cx
		pop	bx
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
		mov	al,cs:blt_clip_bits
		and	al,1
		jne	short eblt_row_next
		mov	ax,bx
		or	ax,cx
		or	ah,al
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,cs:eblt_mapmask_first
		out	dx,ax
		mov	al,ah
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,cs:eblt_mapmask_2
		out	dx,al
		mov	[si],bh
		mov	al,cs:eblt_mapmask_3
		out	dx,al
		mov	[si],cl
		mov	al,cs:eblt_mapmask_4
		out	dx,al
		mov	[si],ch
; After the last column: unless the row is cut at the right (clip bit 0), the carried bits are written
; into one more byte, the same way. Then the next row: both pointers go on by their row steps.
eblt_row_next:
		dec	word ptr cs:blt_rows_left
		js	short eblt_done
		add	bp,cs:blt_src_row_step
		add	si,cs:blt_dst_row_step
; Row entry: no carry; but if the row is cut at the left (clip bit 1), the carry is made from the
; column just before the first one drawn ([bp-4], [bp-2]).
eblt_row_start:
		xor	bx,bx
		xor	cx,cx
		mov	al,cs:blt_clip_bits
		and	al,2
		je	short eblt_row_go
		mov	bx,es:[bp-4]
		mov	ax,es:[bp-2]
		mov	cl,cs:blt_x_shift
		ror	bx,cl
		ror	ax,cl
		mov	cx,ax
		not	di
		xchg	bh,bl
		xchg	ch,cl
		and	bx,di
		and	cx,di
		not	di
eblt_row_go:	; to the patched jump, for the row's first column
		jmp	eblt_handler_patch
; bit mask back to all bits, and return
eblt_done:
		mov	dx,PORT_GC_INDEX
		mov	ax,GC_BITMASK_ALL
		out	dx,ax
		pop	ds
		retn
; One column of a mode 1 image: two source bytes. Their OR is the bit mask; the first byte is written
; to plane 2, the second to plane 3, and 0 to planes 0 and 1. No shift and no carry in this mode.
eblt_m1_col_27:
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_26:	; the same code as eblt_m1_col_27: one more column, 26 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_25:	; the same code as eblt_m1_col_27: one more column, 25 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_24:	; the same code as eblt_m1_col_27: one more column, 24 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_23:	; the same code as eblt_m1_col_27: one more column, 23 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_22:	; the same code as eblt_m1_col_27: one more column, 22 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_21:	; the same code as eblt_m1_col_27: one more column, 21 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_20:	; the same code as eblt_m1_col_27: one more column, 20 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_19:	; the same code as eblt_m1_col_27: one more column, 19 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_18:	; the same code as eblt_m1_col_27: one more column, 18 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_17:	; the same code as eblt_m1_col_27: one more column, 17 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_16:	; the same code as eblt_m1_col_27: one more column, 16 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_15:	; the same code as eblt_m1_col_27: one more column, 15 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_14:	; the same code as eblt_m1_col_27: one more column, 14 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_13:	; the same code as eblt_m1_col_27: one more column, 13 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_12:	; the same code as eblt_m1_col_27: one more column, 12 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_11:	; the same code as eblt_m1_col_27: one more column, 11 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_10:	; the same code as eblt_m1_col_27: one more column, 10 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_9:	; the same code as eblt_m1_col_27: one more column, 9 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_8:	; the same code as eblt_m1_col_27: one more column, 8 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_7:	; the same code as eblt_m1_col_27: one more column, 7 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_6:	; the same code as eblt_m1_col_27: one more column, 6 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_5:	; the same code as eblt_m1_col_27: one more column, 5 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_4:	; the same code as eblt_m1_col_27: one more column, 4 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_3:	; the same code as eblt_m1_col_27: one more column, 3 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_2:	; the same code as eblt_m1_col_27: one more column, 2 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
eblt_m1_col_1:	; the same code as eblt_m1_col_27: one more column, 1 left in the row
		mov	ax,es:[bp]
		mov	bx,ax
		or	ah,al
		add	bp,2
		push	dx
		mov	dx,PORT_GC_INDEX
		mov	al,GC_IX_BIT_MASK
		out	dx,ax
		mov	dx,PORT_SEQ_INDEX
		mov	ax,SEQ_MAPMASK_PLANE2
		out	dx,ax
		inc	dx
		mov	ah,[si]
		mov	[si],bl
		mov	al,MAPMASK_PLANE3
		out	dx,al
		mov	[si],bh
		mov	al,MAPMASK_PLANES_0_1
		out	dx,al
		mov	byte ptr [si],0
		inc	si
		pop	dx
; next row of a mode 1 image
eblt_m1_row_next:
		dec	word ptr cs:blt_rows_left
		js	short eblt_m1_done_j
		add	bp,cs:blt_src_row_step
		add	si,cs:blt_dst_row_step
eblt_m1_row_start:	; to the patched jump
		jmp	short eblt_handler_patch
eblt_m1_done_j:	; a relay
		jmp	eblt_done
; the jump to the row's first column: the operand of this mov is patched by _ega_blit's setup
eblt_handler_patch:
		mov	ax,0
		jmp	ax

; ---- Tandy (video mode 3): not live in this release (see the head of this file and GFXMODE's _mode_avail) ----
; tdy_rect_show: the Tandy (mode 3) rectangle copy; tdy_image_fixup converts planar words;
; tdy_bank_fixup/tdy_clip_rect_set/tdy_list_draw: the Tandy (mode 3) variants of cga_bank_fixup, cga_clip_rect_set, cga_list_draw and _ega_spr_list_draw.
; stack arguments of rect_show: the code takes the width from a_x1 - a_x0 and the rows from a_y1 - a_y0
a_x0		=	4	; left x
a_x1		=	6	; right x
a_y0		=	8	; top y
a_y1		=	0Ah	; bottom y
tdy_rect_show:	; computes bx = the words a row and dx = the turns of four rows; es = B800h
		mov	cx,[bp+a_x1]
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+a_x0]
		shr	di,1
		and	di,-2
		sub	cx,di
		add	cx,1
		shr	cx,1
		mov	bx,[bp+a_y0]
		and	bx,-4
		mov	dx,[bp+a_y1]
		sub	dx,bx
		shr	dx,1
		shr	dx,1
		mov	ax,SEG_COLOR_VIDEO
		mov	es,ax
		mov	al,28h
		mul	bl
		mov	bx,cx
; original's bug (latent: the menu only selects EGA/VGA): the address of _draw_base_off, not its contents,
; as in _cga_rect_show.
		mov	si,offset _draw_base_off
		add	si,di
		add	di,ax
		add	ax,ax
		add	si,ax
		mov	ax,bx
		add	ax,ax
		mov	bp,TDY_ROW_BYTES
tdy_show_row_quad:	; four rows a turn, bx words each, one in each of the four row banks (TDY_BANK_STEP apart); the page pointer goes on 160 bytes a row
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,TDY_BANK_STEP
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,TDY_BANK_STEP
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		add	di,TDY_BANK_STEP
		add	si,bp
		mov	cx,bx
		rep	movsw
		sub	si,ax
		sub	di,ax
		sub	di,3*TDY_BANK_STEP
		add	di,bp
		add	si,bp
		dec	dx
		jne	tdy_show_row_quad
		retn
tdy_image_fixup:	; es:di = a bank entry, a far pointer to an image. cx = the big-endian word 24h bytes before the image: 0 or negative, nothing to do
		push	ds
		push	di
		push	si
		push	ax
		push	bx
		push	cx
		push	dx
		lds	di,es:[di]
		mov	cx,[di-24h]
		xchg	ch,cl
		and	cx,cx
		js	short tfix_exit_j
		je	short tfix_exit_j
		mov	si,di
		jmp	short tfix_row
tfix_exit_j:	; a relay
		jmp	tfix_empty_j
tfix_row:	; dx = the big-endian word at -22h, / 4: 0 or negative, nothing to do; the word at -16h must be 3, else nothing is done
		mov	ax,[di-22h]
		xchg	ah,al
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	tfix_exit_j
		je	tfix_exit_j
		mov	ax,[di-16h]
		xchg	ah,al
		cmp	ax,3
		jne	tfix_not3_j
tfix_group:	; dead (video mode 3): one 8-byte group. The four plane words are byte-swapped, then their bits are rotated out one from each plane in turn (dx, cx, bx, ax) into di, 16 at a time, and stored byte-swapped as the four words of the group: 4 bits a pixel
		push	cx
		push	dx
		push	di
		mov	ax,[si]
		mov	bx,[si+2]
		mov	cx,[si+4]
		mov	dx,[si+6]
		xchg	al,ah
		xchg	bl,bh
		xchg	cl,ch
		xchg	dl,dh
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+2],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+4],ax
		xchg	di,ax
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		rcl	dx,1
		rcl	di,1
		rcl	cx,1
		rcl	di,1
		rcl	bx,1
		rcl	di,1
		rcl	ax,1
		rcl	di,1
		xchg	di,ax
		xchg	al,ah
		mov	[si+6],ax
		xchg	di,ax
		pop	di
		pop	dx
		pop	cx
		add	si,8
		dec	dx
		jne	short tfix_group_j
		loop	short tfix_row_j
tfix_exit:	; restore and return
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		pop	si
		pop	di
		pop	ds
		retn
tfix_row_j:	; a relay
		jmp	tfix_row
tfix_group_j:	; a relay
		jmp	tfix_group
tfix_empty_j:	; a relay
		jmp	tfix_exit
tfix_not3_j:	; a relay
		jmp	tfix_exit
tdy_bank_fixup:	; es:di = the sprite bank
a_ptr		=	4	; stack argument of sprite_bank_fixup: a far pointer
		les	di,[bp+a_ptr]
tdy_bank_entry:	; one 4-byte entry. A first word of FFFFh is skipped; a zero entry ends; else the big-endian 32-bit offset becomes a far pointer (offset = its low 4 bits + 800h, segment = es + the rest / 16) and the image is converted
		mov	ax,es
		mov	bx,es:[di]
		cmp	bx,-1
		je	short tdy_bank_next
		xchg	bh,bl
		ror	bx,1
		ror	bx,1
		ror	bx,1
		ror	bx,1
		add	ax,bx
		mov	cx,bx
		mov	bx,es:[di+2]
		or	cx,bx
		je	short tdy_bank_done
		xchg	bh,bl
		mov	cx,bx
		and	cx,15
		add	cx,800h
		and	bx,-16
		shr	bx,1
		shr	bx,1
		shr	bx,1
		shr	bx,1
		add	ax,bx
		mov	es:[di+2],ax
		mov	es:[di],cx
		call	tdy_image_fixup
tdy_bank_next:	; the next entry
		add	di,4
		jmp	tdy_bank_entry
tdy_bank_done:	; a zero entry: the end of the bank
		retn
; tdy_clip_rect_set: the Tandy driver's clip setup (video_mode 3). A latent bug in the original: it
; reads clip_rect_set's arguments as left, right, top, bottom (they are left, top, right, bottom) and
; writes only _clip_x2_or_w/_clip_y2_or_h, while its clipper reads _clip_w_or_x2/_clip_h_or_y2 (left at
; EGA's 28h, C8h). Never seen: only EGA and VGA can be chosen (GFXMODE's _mode_avail, keys F2/F3).
; stack arguments of clip_rect_set, named by position as the C passes them and as the EGA handler reads
; them. This handler takes the second for the right edge and the third for the top, as the CGA one.
a_left		=	4
a_top		=	6
a_right		=	8
a_bottom	=	0Ah
tdy_clip_rect_set:	; left and width in bytes (x / 2, even), top and height in rows
		mov	cx,[bp+a_top]
		shr	cx,1
		add	cx,1
		and	cx,-2
		mov	di,[bp+a_left]
		shr	di,1
		and	di,-2
		sub	cx,di
		mov	_clip_left,di
		mov	_clip_x2_or_w,cx
		mov	di,[bp+a_right]
		mov	_clip_top,di
		mov	cx,[bp+a_bottom]
		sub	cx,di
		mov	_clip_y2_or_h,cx
		retn
; stack argument of sprite_list_draw
a_list		=	4	; far pointer to the list of sprite objects
tdy_list_draw:	; a null list pointer draws nothing
		les	bx,[bp+a_list]
		or	bx,bx
		je	short tdy_list_draw_ret
		call	tdy_spr_list_set
tdy_list_draw_ret:	; the same code as ega_list_draw_ret: return near
		retn
tdy_spr_list_set:	; es:bx = the list: stored in _sprite_list and, unless null, drawn
		mov	word ptr _sprite_list,bx
		mov	si,es
		mov	_sprite_list_seg,si
		mov	ax,bx
		or	ax,si
		je	short tdy_list_set_ret
		call	tdy_spr_list_draw
tdy_list_set_ret:	; the same code as ega_list_set_ret: return
		retn
tdy_spr_list_draw:	; the same code as _ega_spr_list_draw: es:bx = the object list
		les	bx,_sprite_list
tdy_walk_obj:	; the same code as ega_walk_obj: es:bx = the list entry, es:di = the object; a null pointer ends the list
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short tdy_walk_end_j
		push	bx
		jmp	short tdy_walk_test
tdy_walk_end_j:	; the same code as ega_walk_end_j: a relay for a jump out of short range
		jmp	tdy_walk_done
tdy_walk_next_j:	; the same code as ega_walk_next_j: a relay, to the next object
		jmp	tdy_walk_next
tdy_walk_test:	; skip an object without SPRF_DRAW. Left edge = x - origin x: its low bit times 4 is the shift (4 bits a pixel), the rest the byte column (2 pixels a byte); top = y - origin y. Width / 2 = 0 or height 0: skipped. Then the cull against the four clip edges, the width taken as width / 2 bytes
		mov	al,es:[di+SPR_FLAGS]
		test	al,SPRF_DRAW
		je	tdy_walk_next_j
		mov	ax,es:[di+SPR_X]
		sub	ax,es:[di+SPR_ORIGIN_X]
		mov	bx,ax
		and	bl,1
		add	bl,bl
		add	bl,bl
		mov	cs:blt_x_shift,bl
		sar	ax,1
		mov	_spr_col,ax
		mov	ax,es:[di+SPR_Y]
		sub	ax,es:[di+SPR_ORIGIN_Y]
		mov	_spr_row,ax
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		je	tdy_walk_next_j
		mov	ax,es:[di+SPR_HEIGHT]
		and	ax,ax
		je	tdy_walk_next_j
		mov	dx,_clip_h_or_y2
		mov	ax,_spr_row
		cmp	dx,ax
		jle	tdy_walk_next_j
		mov	dx,_clip_w_or_x2
		mov	ax,_spr_col
		cmp	dx,ax
		jle	tdy_walk_next_j
		mov	dx,ax
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		add	dx,ax
		js	tdy_walk_next_j
		mov	ax,_clip_left
		cmp	dx,ax
		jle	tdy_walk_next_j
		mov	ax,_spr_row
		mov	dx,ax
		mov	ax,es:[di+SPR_HEIGHT]
		add	dx,ax
		js	short tdy_walk_next
		mov	ax,_clip_top
		cmp	dx,ax
		jle	short tdy_walk_next
		push	bx
		push	di
		call	tdy_spr_draw
		pop	di
		pop	bx
		jmp	tdy_walk_next_j
tdy_walk_next:	; the same code as ega_walk_next: the next list entry, 4 bytes on
		pop	bx
		pop	es
		add	bx,4
		jmp	tdy_walk_obj
tdy_walk_done:	; the same code as ega_walk_done: the list's end
		pop	es
		retn
; dead code: nothing reaches this alternate cull entry (it would fall into tdy_spr_clip).
		test	byte ptr es:[di+SPR_FLAGS],SPRF_DRAW
		jne	short tdy_dead_cull_test
tdy_dead_cull_out_j:	; the same code as ega_dead_cull_out_j: dead, with the code above it
		jmp	tdy_clip_reject
tdy_dead_cull_test:	; dead: edge tests on _spr_col and _spr_row (width / 2 bytes; 100 rows or more fail), each failing to tdy_clip_reject
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		add	ax,_spr_col
		js	tdy_dead_cull_out_j
		cmp	ax,_clip_left
		jle	tdy_dead_cull_out_j
		mov	ax,es:[di+SPR_HEIGHT]
		cmp	ax,SPR_ROWS_LIMIT
		jge	tdy_dead_cull_out_j
		add	ax,_spr_row
		js	tdy_clip_reject
		cmp	ax,_clip_top
		jle	short tdy_clip_reject
		mov	ax,_clip_w_or_x2
		cmp	ax,_spr_col
		jle	short tdy_clip_reject
		mov	ax,_clip_h_or_y2
		cmp	ax,_spr_row
		jle	short tdy_clip_reject
tdy_spr_clip:	; the clip of one object: clears the clip flags; the columns left of _clip_left are skipped, or the sprite starts _spr_dst_col bytes right of it
		mov	byte ptr _blit_clip_flags,0
		mov	word ptr _spr_dst_col,0
		mov	ax,_clip_left
		sub	ax,_spr_col
		jns	short tdy_clip_skipc_set
		neg	ax
		mov	_spr_dst_col,ax
		xor	ax,ax
tdy_clip_skipc_set:	; _spr_skip_cols = the columns left of the clip edge (0 if none)
		mov	_spr_skip_cols,ax
		and	ax,ax
		je	short tdy_clip_right
		or	byte ptr _blit_clip_flags,2
tdy_clip_right:	; does the sprite, width / 2 + 1 bytes, end before the right clip edge? then width = width / 2 - the skipped columns, not below 0
		mov	ax,_clip_w_or_x2
		sub	ax,_spr_col
		js	short tdy_clip_right_cut
		mov	bx,es:[di+SPR_WIDTH]
		shr	bx,1
		inc	bx
		sub	ax,bx
		js	short tdy_clip_right_cut
		mov	ax,es:[di+SPR_WIDTH]
		shr	ax,1
		sub	ax,_spr_skip_cols
		jns	short tdy_clip_width_pos
		xor	ax,ax
tdy_clip_width_pos:	; store the width and go on with the rows
		mov	_blit_width,ax
		jmp	short tdy_clip_width_set
tdy_clip_reject:	; the same code as ega_clip_reject: ax = 0: nothing to draw
		xor	ax,ax
		retn
tdy_clip_right_cut:	; cut at the right: width = the clip edge - column - skipped columns; clip flag bit 0
		mov	ax,_spr_skip_cols
		neg	ax
		add	ax,_clip_w_or_x2
		sub	ax,_spr_col
		or	byte ptr _blit_clip_flags,1
tdy_clip_width_set:	; store the width; then the rows
		mov	_blit_width,ax
		mov	word ptr _spr_dst_row,0
		mov	ax,_clip_top
		sub	ax,_spr_row
		jns	short tdy_clip_skipr_set
		neg	ax
		mov	_spr_dst_row,ax
		xor	ax,ax
tdy_clip_skipr_set:	; _spr_skip_rows = the rows above the clip top; then: does the sprite end above the bottom edge?
		mov	_spr_skip_rows,ax
		mov	ax,_clip_h_or_y2
		sub	ax,_spr_row
		js	short tdy_clip_bottom_cut
		sub	ax,es:[di+SPR_HEIGHT]
		js	short tdy_clip_bottom_cut
		mov	ax,_spr_skip_rows
		neg	ax
		add	ax,es:[di+SPR_HEIGHT]
		jmp	short tdy_clip_rows_set
tdy_clip_bottom_cut:	; cut at the bottom: rows = the bottom edge - row - skipped rows
		mov	ax,_spr_skip_rows
		neg	ax
		add	ax,_clip_h_or_y2
		sub	ax,_spr_row
tdy_clip_rows_set:	; store the row count; the destination row = _spr_dst_row + _clip_top, times 160 bytes
		mov	_blit_rows,ax
		mov	ax,_spr_dst_row
		add	ax,_clip_top
		test	ax,ax
		je	short tdy_clip_dst_off
		mov	bl,TDY_ROW_BYTES
		mul	bl
tdy_clip_dst_off:	; destination offset = offset _draw_base_off + row * 160 + _spr_dst_col + _clip_left; a width or a row count that is 0 or negative, or 100 rows or more, rejects; else ax is not 0
		add	ax,offset _draw_base_off
		add	ax,_spr_dst_col
		add	ax,_clip_left
		mov	_spr_dst_off,ax
		mov	ax,_blit_width
		and	ax,ax
		je	short tdy_clip_reject_j
		js	short tdy_clip_reject_j
		mov	ax,_blit_rows
		and	ax,ax
		je	short tdy_clip_reject_j
		js	short tdy_clip_reject_j
		cmp	ax,SPR_ROWS_LIMIT
		jge	short tdy_clip_reject_j
		or	ax,1
		retn
tdy_clip_reject_j:	; the same code as ega_clip_reject_j: a relay
		jmp	tdy_clip_reject
tdy_spr_draw:	; clip, then the source offset = skipped rows * (width / 2, its low byte) + skipped columns
		call	tdy_spr_clip
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short tdy_draw_src_off
		mov	bl,byte ptr es:[di+SPR_WIDTH]
		shr	bl,1
		mul	bl
tdy_draw_src_off:	; dx = the source stride, width / 2; blit mode 0
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_width
		mov	dx,es:[di+SPR_WIDTH]
		shr	dx,1
		mov	cl,TDY_ROW_BYTES
		sub	cl,al
		xor	ch,ch
		mov	dh,ch
		mov	byte ptr _blit_mode,0
		jmp	short tdy_draw_desc
; dead code: nothing reaches this blit_mode 1 entry (to tdy_draw_desc).
		mov	ax,_spr_skip_rows
		test	ax,ax
		je	short tdy_dead_m1_src_off
		mov	bl,byte ptr es:[di+SPR_WIDTH]
		mul	bl
tdy_dead_m1_src_off:	; dead: the mode 1 variant; the skipped columns are added twice
		add	ax,_spr_skip_cols
		add	ax,_spr_skip_cols
		mov	_spr_src_off,ax
		mov	ax,_blit_width
		mov	dx,es:[di+SPR_WIDTH]
		shr	dx,1
		mov	cl,TDY_ROW_BYTES
		sub	cl,al
		xor	ch,ch
		mov	byte ptr _blit_mode,1
tdy_draw_desc:	; fill in the descriptor at _blit_desc (shift, source = image + offset, destination in DGROUP, strides 160 and dx) and blit it
		push	es
		push	di
		mov	al,cs:blt_x_shift
		mov	byte ptr _blit_shift,al
; original's bug (latent: the menu only selects EGA/VGA): no es: override, so the sprite struct is
; read through DS (the EGA twin at ega_draw_desc uses es:[di+0Ch]).
		les	bp,[di+SPR_IMAGE]
		add	bp,_spr_src_off
		mov	_blit_desc,bp
		mov	ax,es
		mov	_blit_src_seg,ax
		mov	si,_spr_dst_off
		mov	_blit_dst_off,si
		mov	ax,DGROUP
		mov	_blit_dst_seg,ax
		mov	word ptr _blit_dst_stride,TDY_ROW_BYTES
		mov	_blit_src_stride,dx
		mov	si,offset _blit_desc
		call	near ptr _tdy_blit
		pop	di
		pop	es
		retn

; _tdy_blit ('label far' but called near, ends in retn; ds:si -> blit descriptor): draws a byte-plane image row by row;
; selects a row routine from tblt_step_mode by mode [si+15h], patches the mov ax at tblt_handler_patch
; with the per-row handler, and loops blt_rows_left rows.
_tdy_blit	label	far
		push	ds
		mov	al,[si+BLITD_CLIP_FLAGS]
		mov	cs:blt_clip_bits,al
		mov	al,[si+BLITD_SHIFT]
		mov	cs:blt_x_shift,al
		mov	ax,[si+BLITD_ROWS]
		dec	ax
		mov	cs:blt_rows_left,ax
		js	tblt_done
tblt_setup:	; row steps = stride - width on both sides; the mode picks a 6-byte entry of tblt_step_mode: a handler list, from which the width picks the handler patched in below, and the row entry jumped to. es:bp = the source, ds:si = the destination, dl = the edge mask of the shift, dh = the width in bytes
		mov	bx,[si+BLITD_WIDTH]
		mov	ax,[si+BLITD_DST_STRIDE]
		sub	ax,bx
		mov	cs:blt_dst_row_step,ax
		mov	cx,[si+BLITD_SRC_STRIDE]
		sub	cx,bx
		mov	al,[si+BLITD_MODE]
		mov	dh,bl
		add	bx,bx
		xor	ah,ah
		add	ax,ax
		mov	di,ax
		add	ax,ax
		add	ax,di
		mov	bp,offset tblt_step_mode
		add	bp,ax
		mov	di,cs:[bp]
		mov	ax,cs:[bx+di]
		mov	word ptr cs:tblt_handler_patch+1,ax
		mov	ax,cs:[bp+2]
		les	bp,[si+BLITD_SRC]
		lds	si,[si+BLITD_DST]
		mov	bl,cs:blt_x_shift
		xor	bh,bh
		sar	bx,1
		sar	bx,1
		mov	dl,byte ptr cs:tblt_edge_mask[bx]
		mov	cs:blt_src_row_step,cx
		jmp	ax
tblt_row:	; one row: a shift of 0 takes the plain loop
		push	dx
		and	cl,cl
		jne	short tblt_byte_shift
tblt_byte_plain:	; one source byte: the destination keeps the pixels whose nibble in the source byte is 0 (the mask is tdy_nibble_masks[the byte]) and the byte is ORed in
		mov	bl,es:[bp]
		inc	bp
		xor	bh,bh
		mov	al,cs:[bx+di]
		and	al,[si]
		or	al,bl
		mov	[si],al
		inc	si
		dec	dh
		jne	tblt_byte_plain
		pop	dx
		jmp	short tblt_row_next
tblt_byte_shift:	; the same with a shift: the byte is rotated by cl, its part under the edge mask dl joins the bits carried in bl, and the rest is carried to the next byte
		mov	al,es:[bp]
		inc	bp
		mov	cl,cs:blt_x_shift
		ror	al,cl
		mov	ah,al
		and	al,dl
		or	bl,al
		xor	bh,bh
		mov	al,[si]
		and	al,cs:[bx+di]
		or	al,bl
		mov	[si],al
		inc	si
		mov	bl,ah
		not	dl
		and	bl,dl
		not	dl
		dec	dh
		jne	tblt_byte_shift
		pop	dx
		mov	al,cs:blt_clip_bits
		and	al,1
		jne	short tblt_row_next	; the target is the next instruction: the test of bit 0 does nothing
tblt_row_next:	; next row: both pointers go on by their row steps; after the last row, return
		dec	word ptr cs:blt_rows_left
		js	short tblt_done
		add	bp,cs:blt_src_row_step
		add	si,cs:blt_dst_row_step
tblt_row_start:	; a row's entry: di = tdy_nibble_masks, no carry; with clip flag bit 1 the byte before the row is rotated in as the carry
		mov	cl,cs:blt_x_shift
		mov	di,offset tdy_nibble_masks
		xor	bl,bl
		mov	al,cs:blt_clip_bits
		and	al,2
		je	short tblt_row_go
		mov	bl,es:[bp-1]
		ror	bl,cl
		not	dl
		and	bl,dl
		not	dl
tblt_row_go:	; to the patched jump
		jmp	short tblt_handler_patch
tblt_done:	; restore ds and return
		pop	ds
		retn
		jmp	tblt_done	; dead: nothing reaches it
tblt_handler_patch:	; the patched jump to the row handler
		mov	ax,0
		jmp	ax
tdy_nibble_masks		db	0FFh,15 dup (0F0h)	; 16x16 nibble mask table for _tdy_blit
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
		db	0Fh,15 dup (0)
; the handlers of video mode 5 in the five tables below: each a bare retn
bank_fixup_m5_ret:
		retn
blit_desc_m5_ret:	; video mode 5: nothing
		retn
rect_show_m5_ret:	; video mode 5: nothing
		retn
list_draw_m5_ret:	; video mode 5: nothing
		retn
clip_set_m5_ret:	; video mode 5: nothing
		retn

; The far entries that dispatch by _video_mode: each table holds the handlers of modes 0 (CGA),
; 1 (EGA), 2 (VGA), 3 (Tandy), 4 (spr_mode_abort: abort) and 5 (a bare retn); handlers are called near.
; _sprite_bank_fixup_far: es:di = the far pointer at the caller's [bp+4], then the mode's bank fixup.
_sprite_bank_fixup_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,offset bank_fixup_jt
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
a_ptr		=	4	; stack argument of sprite_bank_fixup: a far pointer
		les	di,[bp+a_ptr]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
bank_fixup_jt	dw	cga_bank_fixup,ega_bank_fixup,ega_bank_fixup,tdy_bank_fixup,spr_mode_abort,bank_fixup_m5_ret

; _blit_desc_draw_far (dx:ax = blit descriptor): the mode's blitter with ds:si = the descriptor.
_blit_desc_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds,dx
		mov	si,ax
		mov	bx,offset blit_desc_jt
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
blit_desc_jt	dw	cga_blit,_ega_blit,_ega_blit,_tdy_blit,spr_mode_abort,blit_desc_m5_ret

; _rect_show_far (arguments at the caller's [bp+4..0Ah]): the mode's rectangle copy to the screen.
_rect_show_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset rect_show_jt
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
rect_show_jt	dw	_cga_rect_show,ega_rect_show_ret,ega_rect_show_ret,tdy_rect_show,spr_mode_abort,rect_show_m5_ret

; _sprite_list_draw_far (list pointer at the caller's [bp+4]): loads _draw_base_off/_seg from the
; current draw page, then the mode's list walker.
_sprite_list_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		push	ds
		lds	si,dword ptr _draw_page_ptr
		lds	si,[si]
		mov	ax,ds
		pop	ds
		mov	word ptr _draw_base_off,si
		mov	word ptr _draw_base_seg,ax
		mov	bx,offset list_draw_jt
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
list_draw_jt	dw	cga_list_draw,ega_list_draw,ega_list_draw,tdy_list_draw,spr_mode_abort,list_draw_m5_ret

; _clip_rect_set_far (arguments at the caller's [bp+4..0Ah]): the mode's clip setup.
_clip_rect_set_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset clip_rect_set_jt
		mov	di,word ptr _video_mode
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
clip_rect_set_jt	dw	cga_clip_rect_set,ega_clip_rect_set,ega_clip_rect_set,tdy_clip_rect_set,spr_mode_abort,clip_set_m5_ret

; _draw_page_set_far (page index at the caller's [bp+4]): points _draw_page_ptr at that entry of _screen_pages.
_draw_page_set_far	label	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
a_page		=	4	; stack argument of draw_page_set: the page index
		mov	ax,[bp+a_page]
		shl	ax,1
		shl	ax,1
		add	ax,offset _screen_pages	; table of far pointers
		mov	word ptr _draw_page_ptr,ax
		mov	ax,DGROUP
		mov	word ptr _draw_page_ptr_seg,ax
		pop	ds
		retf

; _sprite_list_prep_far (far ptr at [bp+4]): points _spr_work_ptr at the buffer _spr_work_buf and
; resolves and unpacks every sprite of a list (called by _sprite_draw_far).
; Its labels are named, not numbered (they were L2E00..L3068): prep_sprite (the list loop: one
; record), prep_next (the next record), prep_packed (the format byte has bit 40h or 80h), unpack_packed
; (bit 40h: the header is copied to the work buffer), unpack_flip / unpack_flip_row / unpack_flip_group /
; unpack_flip_end (the record's flip: the mirror image, right), unpack_noflip_group (no flip: the loop that
; tests the wrong byte), prep_plain_skip (bit 80h only: nothing; the mirror path after it is dead).
; The inner labels too. unpack_flip_b1..b7 and unpack_noflip_b1..b7: where the group's byte 1..7
; is taken if its control bit is set (byte 0 is taken at the group label itself); unpack_flip_order: all
; eight are read, the CGA byte order if cs:spr_video_mode_save is 0; unpack_flip_store: the four held bytes are stored;
; unpack_flip_row_end; unpack_noflip_last: byte 7 is stored. dead_mirror_plain / dead_mirror_row /
; dead_mirror_group / dead_mirror_store: the unreachable mirror path for plain images.
_sprite_list_prep_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
a_list		=	4	; stack argument of sprite_list_prep: far pointer to the list
		les	si,[bp+a_list]
		mov	word ptr _spr_work_ptr,offset _spr_work_buf
; es:si = the list entry; a null pointer ends the list
prep_sprite:
		push	es
		les	bx,es:[si]
		mov	ax,es
		or	ax,bx
		jne	short prep_have_obj
		pop	es
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
; SPR_IMAGE = entry SPR_IMG_NO of the far-pointer table SPR_IMG_TABLE. A null image clears the object's
; flags (the walker then skips it); the header is read all the same.
prep_have_obj:
		mov	ax,es:[bx+SPR_IMG_NO]
		shl	ax,1
		shl	ax,1
		mov	di,DGROUP
		mov	ds,di
		lds	di,es:[bx+SPR_IMG_TABLE]
		add	di,ax
		lds	di,[di]
		mov	word ptr es:[bx+SPR_IMAGE],di
		mov	ax,ds
		mov	word ptr es:[bx+SPR_IMAGE_SEG],ax
		or	ax,di
		jne	short prep_copy_header
		mov	word ptr es:[bx+SPR_FLAGS],0
; copy height, width and the two origins from the image header into the object
prep_copy_header:
		mov	ax,[di+IMGH_HEIGHT]
		mov	es:[bx+SPR_HEIGHT],ax
		mov	ax,[di+IMGH_WIDTH]
		mov	es:[bx+SPR_WIDTH],ax
		mov	ax,[di+IMGH_ORIGIN_X]
		mov	es:[bx+SPR_ORIGIN_X],ax
		mov	ax,[di+IMGH_ORIGIN_Y]
		mov	es:[bx+SPR_ORIGIN_Y],ax
		mov	ax,[di+IMGH_REC_COUNT]
		mov	es:[bx+SPR_REC_COUNT],ax
		cmp	ax,3
		jb	short prep_recs_clamped
		mov	ax,3
; at most three records
prep_recs_clamped:
		mov	es:[bx+SPR_REC_COUNT],ax
		or	ax,ax
		je	short prep_flags
		push	ds
		push	di
		push	es
		push	si
		push	cx
		mov	cx,ax
		lea	si,[di+IMGH_REC_COUNT]
		lea	di,[bx+SPR_RECS]
; the records lie below the header; their words are copied in descending address order (after each
; movsw si steps back two words)
prep_rec_copy:
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		loop	prep_rec_copy
		pop	cx
		pop	si
		pop	es
		pop	di
		pop	ds
; keep the format byte; a plain image needs nothing more
prep_flags:
		mov	al,[di+IMGH_FLAGS]
		mov	es:[bx+SPR_IMG_FLAGS],al
		and	al,IMGF_FORMAT_MASK
		jne	short prep_packed
; next list entry
prep_next:
		add	si,4
		pop	es
		jmp	prep_sprite
; packed (bit 40h): unpack; bit 80h alone: nothing
prep_packed:
		test	al,IMGF_PACKED
		je	prep_plain_skip
; Copy the 12-byte header to the work buffer (at _spr_work_ptr, in DGROUP) and point the object's image
; just past the copy. The packed body: first one control byte for each 8-byte group (bx walks them;
; there are (width/4) x height groups, counted in 8-bit arithmetic), then the data bytes (si). Byte k of
; a group is present in the data if bit 7-k of its control byte is set; otherwise it is 0.
unpack_packed:
		push	si
		push	di
		mov	dh,es:[bx+SPR_FLAGS]
		mov	ax,es:_spr_work_ptr
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,IMG_HEADER_SIZE
		mov	word ptr es:[bx+SPR_IMAGE],ax
		mov	ax,DGROUP
		mov	word ptr es:[bx+SPR_IMAGE_SEG],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	bx,si
		mov	al,[si+IMGH_WIDTH]
		shr	al,1
		shr	al,1
		mov	ah,[si+IMGH_HEIGHT]
		mul	ah
		add	si,ax
		mov	cx,ax
		test	dh,SPRF_FLIP
		je	unpack_noflip_group
; A flipped object: bp = width; for each row di is moved to the row's last group and the groups are stored
; from there leftwards (di goes back 16 after the 8 bytes of a group), each data byte through _flip_table.
unpack_flip:
		mov	cx,[bx+IMGH_WIDTH]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[bx+IMGH_HEIGHT]
; one row: cx = width/4 groups
unpack_flip_row:
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
; one group: cl = its control byte; bytes 1, 3, 5 and 7 are stored at once, 0, 2, 4 and 6 are held in ch, dl, dh and ah
unpack_flip_group:
		push	cx
		mov	cl,[bx]
		inc	bx
		push	bx
		xor	ah,ah
		xor	al,al
		test	cl,80h
		je	short unpack_flip_b1
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b1:	; byte 0 of the group is done (taken if its control bit was set, else 0)
		mov	ch,al
		xor	al,al
		test	cl,40h
		je	short unpack_flip_b2
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b2:	; byte 1 of the group is done (taken if its control bit was set, else 0)
		stosb
		xor	al,al
		test	cl,20h
		je	short unpack_flip_b3
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b3:	; byte 2 of the group is done (taken if its control bit was set, else 0)
		mov	dl,al
		xor	al,al
		test	cl,10h
		je	short unpack_flip_b4
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b4:	; byte 3 of the group is done (taken if its control bit was set, else 0)
		stosb
		xor	al,al
		test	cl,8
		je	short unpack_flip_b5
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b5:	; byte 4 of the group is done (taken if its control bit was set, else 0)
		mov	dh,al
		xor	al,al
		test	cl,4
		je	short unpack_flip_b6
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b6:	; byte 5 of the group is done (taken if its control bit was set, else 0)
		stosb
		xor	al,al
		test	cl,2
		je	short unpack_flip_b7
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bx,ax
		mov	al,es:[bx]
		inc	si
unpack_flip_b7:	; byte 6 of the group is done (taken if its control bit was set, else 0)
		mov	ah,al
		xor	al,al
		test	cl,1
		je	short unpack_flip_order
		mov	al,[si]
		mov	bx,offset _flip_table
		add	bl,al
		adc	bh,0
		mov	al,es:[bx]
		inc	si
unpack_flip_order:	; the eighth byte: al is stored and the byte held in ah goes to cl; video mode 0 takes the lines below, the others go to unpack_flip_store
		stosb
		mov	cl,ah
		mov	ax,cs:spr_video_mode_save
		cmp	ax,0
		jne	short unpack_flip_store
		mov	ax,es:[di+IMGH_HEIGHT]
		xchg	ah,al
		mov	es:[di+IMGH_HEIGHT],ax
		mov	ax,es:[di+IMGH_WIDTH]
		xchg	ah,al
		mov	es:[di+IMGH_WIDTH],ax
		xchg	ch,dl
		xchg	dh,cl
; the four held bytes follow the four stored on the way
unpack_flip_store:
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		mov	al,dh
		stosb
		mov	al,cl
		stosb
		sub	di,16
		pop	bx
		pop	cx
		dec	cx
		or	cx,cx
		je	short unpack_flip_row_end
		jmp	unpack_flip_group
; next row
unpack_flip_row_end:
		pop	cx
		dec	cx
		or	cx,cx
		je	short unpack_flip_end
		jmp	unpack_flip_row
; _spr_work_ptr = the end of what was written: the next packed image is unpacked after this one
unpack_flip_end:
		shl	bp,1
		add	di,bp
		add	di,8
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next
; Likely an original bug: the control byte goes to CL but the eight `shl cx,1` below test CH's
; bits, the high byte of the group count (0 for a sprite of less than 256 groups): no image byte is ever
; read. An earlier pass (tools/packed_sprite.py reads the buffer back): each group unpacks to 00 00 00 00 00 0F 00 00
; for a control byte FFh; the 0Fh is the control's bits 4..1, shifted into CH after the `xor ch,ch` and
; stored by `mov al,ch` (on screen: a block 4 pixels wide). The flip path (unpack_flip) tests CL and unpacks
; right: the buffer is the exact mirror image. sprite_list_prep_far is not dispatched by video mode: CGA
; and Tandy unpack through this same loop. The game ships no packed sprite.
unpack_noflip_group:
		push	cx
		mov	cl,[bx]
		inc	bx
		xor	ax,ax
		shl	cx,1
		jae	short unpack_noflip_b1
		mov	al,[si]
		inc	si
unpack_noflip_b1:	; byte 0 of the group is done (taken if its control bit was set, else 0)
		stosb
		shl	cx,1
		jae	short unpack_noflip_b2
		mov	ah,[si]
		inc	si
unpack_noflip_b2:	; byte 1 of the group is done (taken if its control bit was set, else 0)
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b3
		mov	al,[si]
		inc	si
unpack_noflip_b3:	; byte 2 of the group is done (taken if its control bit was set, else 0)
		stosb
		xor	ch,ch
		shl	cx,1
		jae	short unpack_noflip_b4
		mov	ch,[si]
		inc	si
unpack_noflip_b4:	; byte 3 of the group is done (taken if its control bit was set, else 0)
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b5
		mov	al,[si]
		inc	si
unpack_noflip_b5:	; byte 4 of the group is done (taken if its control bit was set, else 0)
		stosb
		xor	dl,dl
		shl	cx,1
		jae	short unpack_noflip_b6
		mov	dl,[si]
		inc	si
unpack_noflip_b6:	; byte 5 of the group is done (taken if its control bit was set, else 0)
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_b7
		mov	al,[si]
		inc	si
unpack_noflip_b7:	; byte 6 of the group is done (taken if its control bit was set, else 0)
		stosb
		mov	al,ah
		stosb
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		xor	al,al
		shl	cx,1
		jae	short unpack_noflip_last
		mov	al,[si]
		inc	si
unpack_noflip_last:	; store the byte: 0 for a clear flag bit
		stosb
		pop	cx
		loop	unpack_noflip_group
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next
; format bit 80h without bit 40h: nothing is done
prep_plain_skip:
		jmp	prep_next
; dead code: nothing reaches this (to _flip_table_init_far): a mirror path for unpacked images.
dead_mirror_plain:
		push	si
		push	di
		mov	ax,es:_spr_work_ptr
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,IMG_HEADER_SIZE
		mov	word ptr es:[bx+SPR_IMAGE],ax
		mov	ax,DGROUP
		mov	word ptr es:[bx+SPR_IMAGE_SEG],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	cx,[si+IMGH_WIDTH]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[si+IMGH_HEIGHT]
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		mov	bx,offset _flip_table
dead_mirror_row:	; dead: one row: di goes 4 * width bytes on, to the end of the row in the destination; width / 4 groups
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
dead_mirror_group:	; dead: one 8-byte group read forwards, each byte through _flip_table (xlatb): the first four are held in cx and dx, the last four stored first
		push	cx
		mov	al,es:[si]
		inc	si
		xlatb
		mov	cl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	ch,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dh,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	ax,cs:spr_video_mode_save
		cmp	ax,0
		jne	short dead_mirror_store
		mov	ax,[di+IMGH_HEIGHT]
		xchg	ah,al
		mov	[di+IMGH_HEIGHT],ax
		mov	ax,[di+IMGH_WIDTH]
		xchg	ah,al
		mov	[di+IMGH_WIDTH],ax
		xchg	dh,dl
		xchg	ch,cl
dead_mirror_store:	; dead: the four held bytes follow, and di goes back 12 bytes: the row is written from its end to its start
		mov	[di],cx
		mov	[di+2],dx
		sub	di,12
		pop	cx
		loop	dead_mirror_group
		pop	cx
		loop	dead_mirror_row
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		shl	bp,1
		add	di,bp
		add	di,8
		mov	es:_spr_work_ptr,di
		pop	di
		pop	si
		jmp	prep_next

; _flip_table_init_far: builds _flip_table (the CGA branch reverses 2-bit pairs).
_flip_table_init_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset _flip_table
		mov	cx,0
		mov	ax,word ptr _video_mode
		cmp	ax,0
		jne	short flip_ega_byte
; mode 0: entry i = byte i with its four 2-bit pixels in reverse order
flip_cga_byte:
		mov	dl,cl
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		mov	[bx],ah
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	flip_cga_byte
		jmp	short flip_init_done
; other modes: entry i = byte i with its eight bits in reverse order
flip_ega_byte:
		mov	ah,cl
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		mov	[bx],al
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	flip_ega_byte
; restore and return
flip_init_done:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf

; _sprite_draw_far(far ptr p): saves p in _spr_one_list, its mode byte p[10] in spr_mode_byte,
; then calls _sprite_list_prep_far and _sprite_list_draw_far with &_spr_one_list.
_sprite_draw_far	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
a_p		=	4	; stack argument of sprite_draw: far pointer to one sprite object
		mov	ax,[bp+a_p]
		mov	_spr_one_list,ax
		mov	dx,[bp+a_p+2]
		mov	_spr_one_list_seg,dx
		mov	es,dx
		mov	di,ax
		mov	al,es:[di+SPR_FLAGS]
		mov	cs:spr_mode_byte,al
		mov	bp,sp
		mov	ax,DGROUP
		push	ax
		mov	ax,offset _spr_one_list
		push	ax
		push	bp
		mov	bp,sp
		sub	bp,2
		call	far ptr _sprite_list_prep_far
		pop	bp
		mov	sp,bp
		mov	bp,sp
		mov	ax,DGROUP
		push	ax
		mov	ax,offset _spr_one_list
		push	ax
		push	bp
		mov	bp,sp
		sub	bp,2
		call	far ptr _sprite_list_draw_far
		pop	bp
		mov	sp,bp
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
spr_mode_byte		db	0		; mode byte (p[10]) from _sprite_draw_far
blt_dst_row_step		dw	0	; destination stride - width: added to SI, the pointer written through, after each row (the name was crossed with the next)
blt_src_row_step		dw	0	; source stride - width: added to BP, the pointer read from, after each row
blt_rows_left		dw	0
blt_clip_bits		db	0
blt_x_shift		db	0		; bit shift (x & 7)

; Tables: cblt_and_by_words and cblt_or_by_words are code offsets into cga_blit (patched in), indexed by the
; row's count of words; cblt_edge_masks are masks, not code. eblt_step_modes and tblt_step_mode hold
; triples (handler list, entry, step); tblt_edge_mask is the Tandy edge mask.
cblt_and_by_words		dw	cblt_and_row_next,cblt_and_w1,cblt_and_w2,cblt_and_w3,cblt_and_w4,cblt_and_w5,cblt_and_w6,cblt_and_w7	; AND pass (mask) of cga_blit, by count of words
		dw	cblt_and_w8,cblt_and_w9,cblt_and_w10,cblt_and_w11,cblt_and_w12,cblt_and_w13,cblt_and_w14,cblt_and_w15
		dw	cblt_and_w16,cblt_and_w17,cblt_and_w18,cblt_and_w19,cblt_and_w20,cblt_and_w21,cblt_and_w22,cblt_and_w23
		dw	cblt_and_w24,cblt_and_w25,cblt_and_w26,cblt_and_w27
cblt_or_by_words		dw	cblt_or_row_next,cblt_or_w1,cblt_or_w2,cblt_or_w3,cblt_or_w4,cblt_or_w5,cblt_or_w6,cblt_or_w7	; OR pass (image), by count of words
		dw	cblt_or_w8,cblt_or_w9,cblt_or_w10,cblt_or_w11,cblt_or_w12,cblt_or_w13,cblt_or_w14,cblt_or_w15
		dw	cblt_or_w16,cblt_or_w17,cblt_or_w18,cblt_or_w19,cblt_or_w20,cblt_or_w21,cblt_or_w22,cblt_or_w23
		dw	cblt_or_w24,cblt_or_w25,cblt_or_w26,cblt_or_w27
cblt_edge_masks		dw	0FFFFh,3FFFh,0FFFh,03FFh	; edge masks
eblt_step_modes		dw	offset eblt_col_handlers,eblt_row_start,4	; per mode: handler list, entry, step
		dw	offset eblt_m1_col_handlers,eblt_m1_row_start,2
eblt_col_handlers		dw	eblt_row_next,eblt_col_1,eblt_col_2,eblt_col_3,eblt_col_4,eblt_col_5,eblt_col_6,eblt_col_7
		dw	eblt_col_8,eblt_col_9,eblt_col_10,eblt_col_11,eblt_col_12,eblt_col_13,eblt_col_14,eblt_col_15
		dw	eblt_col_16,eblt_col_17,eblt_col_18,eblt_col_19,eblt_col_20,eblt_col_21,eblt_col_22,eblt_col_23
		dw	eblt_col_24,eblt_col_25,eblt_col_26,eblt_col_27,eblt_col_28,eblt_col_29,eblt_col_30,eblt_col_31
		dw	eblt_col_32,eblt_col_33,eblt_col_34,eblt_col_35,eblt_col_36,eblt_col_37,eblt_col_38,eblt_col_39
		dw	eblt_col_40
eblt_m1_col_handlers		dw	eblt_m1_row_next,eblt_m1_col_1,eblt_m1_col_2,eblt_m1_col_3,eblt_m1_col_4,eblt_m1_col_5,eblt_m1_col_6,eblt_m1_col_7
		dw	eblt_m1_col_8,eblt_m1_col_9,eblt_m1_col_10,eblt_m1_col_11,eblt_m1_col_12,eblt_m1_col_13,eblt_m1_col_14,eblt_m1_col_15
		dw	eblt_m1_col_16,eblt_m1_col_17,eblt_m1_col_18,eblt_m1_col_19,eblt_m1_col_20,eblt_m1_col_21,eblt_m1_col_22,eblt_m1_col_23
		dw	eblt_m1_col_24,eblt_m1_col_25,eblt_m1_col_26,eblt_m1_col_27
eblt_edge_masks		dw	0FFFFh,7F7Fh,3F3Fh,1F1Fh,0F0Fh,0707h,0303h,0101h	; edge masks
tblt_step_mode		dw	offset tblt_handlers,tblt_row_start,4	; _tdy_blit: handler list, entry, step
tblt_handlers		dw	tblt_row_next,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
		dw	tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row,tblt_row
tblt_edge_mask		dw	0FFFh

S0CEC_TEXT	ends
		end
