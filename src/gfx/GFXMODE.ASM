; /* target: GFXMODE */
; /* opts: /ml */
; Boundary: PROVED by the bytes: one of the seven modules of segment 0AB9h, paragraph pads between them and a _DATA block each, in link order.
; Neighbours: uses GFXSTUBS (2), DOSMEM (1), HUGEPTR (1); used by GFXBLTMM (11), GFXBLTMP (10), GFXBLTPM (10), GFXRECT (10), GFXSTUBS (10), GFXBLTPP (8), GFXTEXT (4), SPRITES (2), GAME (1), HISCORE (1), RPMENU (1), STARTUP (1), VSYNC (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXMODE: video mode routines and the shared blit helpers.
; Far entries (called from C): _video_menu_far (the start-up menu, sets _video_mode),
; _gfx_mode_set_far, _screen_pages_init_far, _page_flip_far, _palette_table_set_far,
; _palette_store_far, _palette_apply_far, _rect_queue_add_far, _rect_queue_clear_far.
; Near helpers for the fill and blit modules: _blt_setup (request block -> _blt_* variables),
; _blt_set_ptrs (source and destination pointers), _fill_plane_pattern, _vga_regs_load.
; The per-mode jump tables are indexed by _video_mode.
;
; One of the seven modules of the graphics driver segment at paragraph 0AB9h (GFXRECT, GFXMODE..GFXTEXT;
; each adds to S0AB9_TEXT, para public: the zero pads between them are TLINK's). Hand-written
; in the original; this source was generated from the EXE bytes and then named. The Lxxxx labels
; are segment offsets, and the jump tables in _DATA hold handler offsets in this segment as
; plain numbers. _video_mode: 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256 (the menu's
; order); _video_menu_far can only choose 1 or 2, which share every handler but the palette ones.
; Not live in this release: every handler and table entry for modes 0 (CGA), 3 (Tandy), 4 (MCGA)
; and 5 (VGA256). GFXMODE's _mode_avail is 0,1,1,0,0,0 and nothing writes it; the menu tests F2 and F3 only.
; Offers: _menu_title_str, _menu_mode_strs, _g_530E, _g_530F, _rect_queue_cnt, _palette_table,
;   _palette_table_seg, _rect_queue, _screen_pages, _screen_pages_seg, _video_mode, _blt_src_kind,
;   _blt_dst_kind, _blt_dst_x, _blt_src_x, _blt_dst_h, _blt_src_h, _blt_dst_stride, _blt_src_stride,
;   _blt_dst_y, _blt_src_y, _blt_w, _blt_h, _pal_store_jt, _pal_show_jt, _mode_set_jt, _page_init_jt,
;   _page_flip_jt, _rect_xshift_jt, _mode_avail, _text_char_end_nop, _blt_setup, _blt_set_ptrs,
;   _fill_plane_pattern, _vga_regs_load, _gfx_nop_far, _rect_queue_clear_far, _palette_store_far,
;   _gfx_mode_set_far, _palette_table_set_far, _screen_pages_init_far, _palette_apply_far,
;   _video_menu_far, _page_flip_far, _rect_queue_add_far, _blt_setup, _blt_set_ptrs, _palette_entry_ofs,
;   _fill_plane_pattern, _palette_store_ega, _palette_store_vga, _vga_regs_load, _palette_apply_ega,
;   _palette_apply_vga, _page_flip_crtc.
; Needs: _dosmem_alloc_far, _farptr_norm_far, _key_test_retf, _kbd_flush_retf, _blit_desc_draw_far.
; named constants (each proved by the code that uses it)
BLT_KIND_PAGE       	equ	1h	; _blt_src_kind/_blt_dst_kind value: a screen page (pointer from _screen_pages, page size)
BLT_KIND_NONE       	equ	2h	; _blt_src_kind value: no source (a fill); _blt_set_ptrs skips the source pointer
BLTOP_SRC_SKIP      	equ	100h	; draw op flag: add the lines at +26h of the request to the source y
BLTOP_SRC_X_BYTE    	equ	200h	; draw op flag: the source x is one byte further (inc of _blt_src_x)
BLTOP_DST_X_BYTE    	equ	400h	; draw op flag: the destination x is one byte further (inc of _blt_dst_x)
		include	BLTREQ.INC	; the blit request block (struct s_obj of the C): BLTREQ_* fields
CRTC_START_HIGH     	equ	0Ch	; CRTC register index: start address high, whose bit 5 flips the displayed page
DOS_PRINT_STRING    	equ	9h	; AH for int 21h: print the '$'-terminated string at DS:DX
INT_VIDEO           	equ	10h	; the BIOS video interrupt, called with AH = function
INT_DOS             	equ	21h	; the DOS function interrupt, called with AH = function
LINES_PER_ROW       	equ	8h	; y scale: y and heights are multiplied by this power of two (character rows to lines)
MENU_MODE_COUNT     	equ	6h	; loop count over _menu_mode_strs and _mode_avail: six video modes
MENU_LINE_SIZE      	equ	0Fh	; step from one '$'-terminated line of _menu_mode_strs to the next
PAGE_WIDTH_WORDS    	equ	14h	; width used instead of the request's when the kind is a screen page: 20 words = 320 pixels
PAGE_HEIGHT_ROWS    	equ	19h	; height used instead of the request's when the kind is a screen page: 25 rows = 200 lines
PALREC_EGA_REGS     	equ	23h	; palette record: the EGA palette register bytes, passed in ES:DX to int 10h AX = 1002h
PALREC_VGA_RGB      	equ	33h	; palette record: 16 colours of R, G, B, written to the DAC data port
PORT_SEQ_INDEX      	equ	3C4h	; VGA sequencer index port (index/value pair written with out dx,ax)
PORT_DAC_WRITE_INDEX	equ	3C8h	; VGA DAC write index port; the port after it takes the R, G, B bytes
PORT_GC_INDEX       	equ	3CEh	; VGA graphics controller index port (index/value pairs written with out dx,ax)
PORT_CRTC_INDEX     	equ	3D4h	; colour CRTC index port; the port after it is the data port
SCAN_F2             	equ	3Ch	; scan code passed in AL to _key_test_retf; the key picks EGA, menu line '< F2 >'
SCAN_F3             	equ	3Dh	; scan code passed in AL to _key_test_retf; the key picks VGA, menu line '< F3 >'
SEG_VIDEO           	equ	0A000h	; segment stored as screen page 0: the EGA/VGA graphics memory
SEG_VIDEO_PAGE1     	equ	0A200h	; segment stored as screen page 1: 2000h bytes into video memory, the offset the CRTC start address flips to
SEG_VIDEO_PAGE1_256 	equ	0A400h	; segment stored as screen page 1 when _video_mode is 5 (VGA256)
VID_MODE_TEXT80     	equ	2h	; AX for int 10h: function 0 (set mode), mode 2 = 80x25 text, set before the menu is printed
VID_SET_CURSOR      	equ	2h	; AH for int 10h: set cursor position (DH row, DL column, BH page) before each menu string
VID_MODE_EGA320     	equ	0Dh	; AX for int 10h: function 0 (set mode), mode 0Dh = EGA 320x200 16 colours
VID_SET_ALL_PALETTE 	equ	1002h	; AX for int 10h: set all palette registers and overscan from the 17 bytes at ES:DX
VMODE_EGA           	equ	1h	; _video_mode value stored when F2 is chosen (menu line EGA)
VMODE_VGA           	equ	2h	; _video_mode value stored when F3 is chosen (menu line VGA)
VMODE_VGA256        	equ	5h	; _video_mode value of the sixth menu line (VGA256), compared to place page 1 and the palette

		JUMPS




		extrn	_dosmem_alloc_far:far		; 0CD5:0000
		extrn	_farptr_norm_far:far		; 0CDA:0089
		extrn	_key_test_retf:far		; 0000:7BFA (near proc in _TEXT, called far)
		extrn	_kbd_flush_retf:far		; 0000:7BFE
		extrn	_blit_desc_draw_far:far		; 0CEC:2D15

_DATA		segment word public 'DATA'
; _menu_mode_strs: six 15-byte lines, one per video mode, '$'-terminated for int 21h function 9
		public	_menu_title_str, _menu_mode_strs, _g_530E, _g_530F, _rect_queue_cnt, _palette_table, _palette_table_seg, _rect_queue, _screen_pages, _screen_pages_seg, _video_mode, _blt_src_kind, _blt_dst_kind, _blt_dst_x, _blt_src_x, _blt_dst_h, _blt_src_h, _blt_dst_stride, _blt_src_stride, _blt_dst_y, _blt_src_y, _blt_w, _blt_h, _pal_store_jt, _pal_show_jt, _mode_set_jt, _page_init_jt, _page_flip_jt, _rect_xshift_jt, _mode_avail
_menu_title_str		db	'BUMPY (C) LORICIEL 1992$'
_menu_mode_strs		db	'< F1 >: CGA   $'
		db	'< F2 >: EGA   $'
		db	'< F3 >: VGA   $'
		db	'< F4 >: TANDY $'
		db	'< F5 >: MCGA  $'
		db	'< F6 >: VGA256$'
; The two bytes before _rect_queue_cnt keep their placeholder names on purpose. _g_530E: the video
; menu stores the WORD 40h here (EGA and VGA alike), which also zeroes _g_530F; nothing reads it (a leftover
; setting, perhaps a page or row count). _g_530F: no variable of its own; _page_flip_far reaches
; _rect_queue_cnt through [bx+_g_530F] with bx = 1 (one byte before, by address arithmetic).
_g_530E		db	000h		; set to 40h (a word) by _video_menu_far; never read
_g_530F		db	000h		; base for [bx+_g_530F] = _rect_queue_cnt (bx = 1); never used by itself
_rect_queue_cnt		db	000h	; rectangles queued for page 1 (index = page - 1)
_palette_table		dw	00000h	; far pointer to the palette records (99 bytes each), set by _palette_table_set_far
_palette_table_seg		dw	00000h
_rect_queue		dw	128 dup (0)	; 8 bytes per rectangle: x, y, w, h (bytes, lines, bytes, lines); room for 32
_screen_pages		dw	00000h	; far pointers to the screen pages, 4 bytes each (pages 0 and 1 are used)
_screen_pages_seg		dw	00000h,00000h,00000h
_video_mode		dw	00000h	; 0 CGA, 1 EGA, 2 VGA, 3 Tandy, 4 MCGA, 5 VGA256
; The blit request in bytes and lines, filled by _blt_setup. Kind: 0 memory, 1 screen page, 2 none (fill).
_blt_src_kind		db	000h
_blt_dst_kind		db	000h
_blt_dst_x		dw	00000h
_blt_src_x		dw	00000h
_blt_dst_h		dw	00000h
_blt_src_h		dw	00000h
_blt_dst_stride		dw	00000h
_blt_src_stride		dw	00000h
_blt_dst_y		dw	00000h
_blt_src_y		dw	00000h
_blt_w		dw	00000h
_blt_h		dw	00000h
; palette store per mode: 0, 3, 4 -> retn; 1 -> _palette_store_ega (0606h); 2 and 5 -> _palette_store_vga (0620h)
_pal_store_jt		dw	offset pal_store_cga,offset _palette_store_ega,offset _palette_store_vga,offset pal_store_tandy,offset pal_store_mcga,offset _palette_store_vga
; palette show per mode: 1 -> _palette_apply_ega (0662h), 2 -> _palette_apply_vga (0677h); 0, 3, 4, 5 -> retn
_pal_show_jt		dw	offset pal_show_cga,offset _palette_apply_ega,offset _palette_apply_vga,offset pal_show_tandy,offset pal_show_mcga,offset pal_show_vga256
; Oddity of the original: an unnamed, unreferenced copy of the register words of _rect_fill_vga_regs
; (the same eight values as the fill and blit modules' *_vga_regs tables); no label, nothing reads it.
		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
; mode set per mode: 0, 1, 2 -> 020Eh (BIOS mode 0Dh); 3, 4, 5 -> modeset_done (nothing)
_mode_set_jt		dw	offset mode_set_cga,offset mode_set_cga,offset mode_set_cga,offset modeset_done,offset modeset_done,offset modeset_done
; page init per mode: 0, 1, 2, 5 -> 0268h (pages in video memory); 3, 4 -> 0293h (pages allocated)
_page_init_jt		dw	offset page_init_cga,offset page_init_cga,offset page_init_cga,offset page_init_tandy,offset page_init_tandy,offset page_init_cga
; page flip per mode: 0, 1, 2, 5 -> 0379h (_page_flip_crtc); 3, 4 -> pgflip_done (nothing)
_page_flip_jt		dw	offset page_flip_cga,offset page_flip_cga,offset page_flip_cga,offset pgflip_done,offset pgflip_done,offset page_flip_cga
; x scale for the rectangle queue: 0, 1, 2 -> 03D6h (scale 2); 3, 4 -> rqadd_scale_set with BX = mode * 2 left
; as the scale: the loops count its shifts, so 6 (mode 3) multiplies by 4 and 8 (mode 4) by 8.
; Five entries only: mode 5 would take the first two bytes of _mode_avail as its handler.
_rect_xshift_jt		dw	offset rect_xshift_cga,offset rect_xshift_cga,offset rect_xshift_cga,offset rqadd_scale_set,offset rqadd_scale_set
; This table is why only EGA and VGA exist for a player. Nothing writes it (no hardware is
; asked); with it at 0 the CGA, Tandy, MCGA and VGA256 handlers of this segment and of SPRITES are dead.
_mode_avail		db	0,1,1,0,0,0	; mode available flags, one per menu line
		db	0
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		public	_text_char_end_nop, _blt_setup, _blt_set_ptrs, _fill_plane_pattern, _vga_regs_load
; _gfx_nop_far: a far ret and nothing else.
		public	_gfx_nop_far
_gfx_nop_far	proc	far
		ret
_gfx_nop_far	endp

; _rect_queue_clear_far: BX = page (only 1 is accepted): empties that page's rectangle queue.
		public	_rect_queue_clear_far
_rect_queue_clear_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short rqclr_done
		cmp	bx,1
		jg	short rqclr_done
		mov	ax,DGROUP
		mov	ds,ax
		dec	bx
		mov	byte ptr [bx+_rect_queue_cnt],0
rqclr_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rect_queue_clear_far	endp

; _palette_store_far: copies the colours of a palette record into the palette table. In: DX:AX = source
; record, BX = slot in the table; per mode through _pal_store_jt. The second ret is never reached.
		public	_palette_store_far
_palette_store_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	es,bp
		mov	bp,ds:_video_mode
		shl	bp,1
		call	word ptr ds:[bp+_pal_store_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		ret
_palette_store_far	endp

; _gfx_mode_set_far: sets the graphics mode: modes 0, 1, 2 -> int 10h mode 0Dh (320x200, 16 colours);
; modes 3, 4, 5 do nothing. Reads _video_mode through the caller's DS (DS is not loaded here).
		public	_gfx_mode_set_far
_gfx_mode_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,ds:_video_mode
		shl	bx,1
		jmp	word ptr [bx+_mode_set_jt]
mode_set_cga:	; video modes 0, 1 and 2: the BIOS mode VID_MODE_EGA320
		mov	ax,VID_MODE_EGA320	; 020Eh: modes 0, 1, 2
		int	INT_VIDEO
		jmp	short modeset_done
modeset_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_gfx_mode_set_far	endp

; _palette_table_set_far: DX:AX = far pointer to the palette records -> _palette_table.
		public	_palette_table_set_far
_palette_table_set_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_palette_table_seg,dx
		mov	ds:_palette_table,ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_palette_table_set_far	endp

; _screen_pages_init_far: sets up the screen pages. In: CL = number of pages (1 or 2; 0 or above 2: nothing; the
; test is a signed jg, so 80h-FFh pass),
; for modes 3 and 4 also the registers _dosmem_alloc_far takes (AX, DX are kept across each call).
; Empties the rectangle queue.
		public	_screen_pages_init_far
_screen_pages_init_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	cl,0
		jne	short pginit_chk_max
		jmp	short pginit_done
pginit_chk_max:	; at most 2 pages
		cmp	cl,2
		jg	short pginit_done
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		push	cx
		mov	di,offset DGROUP:_rect_queue_cnt
		mov	cx,1
		cld
		xor	al,al
		rep	stosb	; _rect_queue_cnt = 0
		pop	cx
		mov	si,offset DGROUP:_screen_pages
		xor	ch,ch
		dec	cl
		mov	bx,ds:_video_mode
		shl	bx,1
		jmp	word ptr [bx+_page_init_jt]
; 0268h, modes 0, 1, 2, 5: page 0 = A000:0000, page 1 = A200:0000 (A400:0000 in mode 5)
page_init_cga:
		mov	word ptr [si+2],SEG_VIDEO
		mov	word ptr [si],0
		cmp	word ptr ds:_video_mode,VMODE_VGA256
		jne	short pginit_page1_a200
		mov	word ptr [si+6],SEG_VIDEO_PAGE1_256
		mov	word ptr [si+4],0
		call	palofs_mode5_nop	; a retn in _palette_entry_ofs's proc: nothing
		jmp	short pginit_done
pginit_page1_a200:	; page 1 lies at SEG_VIDEO_PAGE1:0
		mov	word ptr [si+6],SEG_VIDEO_PAGE1
		mov	word ptr [si+4],0
		jmp	short pginit_done
; 0293h, modes 3, 4: CL - 1 pages are allocated with _dosmem_alloc_far (DX:AX = the block)
page_init_tandy:
		cmp	cl,1
		jl	short pginit_done
pginit_alloc_next:	; one page: allocated with _dosmem_alloc_far, its far pointer stored at si
		push	ax
		push	dx
		call	far ptr _dosmem_alloc_far
		mov	[si+2],dx
		mov	[si],ax
		add	si,4
		pop	dx
		pop	ax
		loop	pginit_alloc_next
pginit_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_screen_pages_init_far	endp

; _palette_apply_far: sends a palette of the table to the card. In: BX = slot; per mode through _pal_show_jt.
		public	_palette_apply_far
_palette_apply_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		mov	bp,ds:_video_mode
		shl	bp,1
		call	word ptr ds:[bp+_pal_show_jt]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_palette_apply_far	endp

; _video_menu_far: the start-up menu. Sets text mode 2, prints the title at row 1, column 1 and, from row
; 10, column 33, the line of every mode whose _mode_avail byte is 1 (EGA and VGA); then waits for
; F2 (scan code 3Ch: _video_mode = 1) or F3 (3Dh: _video_mode = 2).
		public	_video_menu_far
_video_menu_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,VID_MODE_TEXT80	; int 10h function 0: text mode 2 (80x25)
		int	INT_VIDEO
		mov	si,offset DGROUP:_menu_title_str
		xor	bh,bh
		mov	dx,101h
		mov	ah,VID_SET_CURSOR	; set the cursor: row DH, column DL
		int	INT_VIDEO
		mov	ah,DOS_PRINT_STRING	; int 21h function 9: print the '$' string at DS:DX
		mov	dx,si
		int	INT_DOS
		mov	si,offset DGROUP:_menu_mode_strs
		mov	di,offset DGROUP:_mode_avail
		mov	bh,0
		mov	cx,MENU_MODE_COUNT
		mov	dx,0A21h
menu_line_loop:	; one of the menu's lines: printed only if its byte at di is 1
		cmp	byte ptr [di],1
		jne	short menu_line_next
		mov	ah,VID_SET_CURSOR
		int	INT_VIDEO
		push	dx
		mov	ah,DOS_PRINT_STRING
		mov	dx,si
		int	INT_DOS
		pop	dx
		inc	dh
menu_line_next:	; the next line, 15 bytes on
		add	si,MENU_LINE_SIZE	; next 15-byte line
		inc	di
		loop	menu_line_loop
menu_key_wait:	; wait for F2 or F3
		mov	al,SCAN_F2	; scan code of F2
		call	far ptr _key_test_retf
		jne	short menu_pick_ega
		mov	al,SCAN_F3	; scan code of F3
		call	far ptr _key_test_retf
		jne	short menu_pick_vga
		jmp	menu_key_wait
menu_pick_ega:	; F2: EGA
		mov	word ptr ds:_video_mode,VMODE_EGA
		mov	word ptr ds:_g_530E,40h	; never read (see _g_530E)
		jmp	short menu_done
menu_pick_vga:	; F3: VGA
		mov	word ptr ds:_video_mode,VMODE_VGA
		mov	word ptr ds:_g_530E,40h
		jmp	short menu_done
; dead code: nothing reaches this call (both branches above jump over it)
		call	far ptr _kbd_flush_retf
menu_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_video_menu_far	endp

; _page_flip_far: BX = page (only 1 is accepted). Takes the page's rectangle count into CX and zeroes it,
; then modes 0, 1, 2, 5 swap the shown and the drawn page (_page_flip_crtc); modes 3, 4 do nothing
; (CX is not used after that).
		public	_page_flip_far
_page_flip_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short pgflip_done
		cmp	bx,1
		jg	short pgflip_done
		mov	ax,DGROUP
		mov	ds,ax
		xor	cx,cx
		xchg	cl,byte ptr [bx+_g_530F]	; bx = 1: _rect_queue_cnt
		mov	si,offset DGROUP:_screen_pages
		mov	bp,ds:_video_mode
		shl	bp,1
		jmp	word ptr ds:[bp+_page_flip_jt]
page_flip_cga:	; video modes 0, 1, 2 and 5: the flip through _page_flip_crtc
		call	near ptr _page_flip_crtc	; 0379h: modes 0, 1, 2, 5
		jmp	short pgflip_done
pgflip_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_page_flip_far	endp

; _rect_queue_add_far: adds a rectangle to a page's queue. In: DX:AX -> five words: page (only 1 is
; accepted), x, y, w, h. Stored as 8 bytes: x and w times the mode's scale (2 for modes 0-2: 16-pixel
; words -> bytes), y and h times 8 (character rows -> lines). No check against the queue's 32 entries.
		public	_rect_queue_add_far
_rect_queue_add_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	si,offset DGROUP:_rect_queue
		mov	bx,es:[di]
		cmp	bx,0
		je	rqadd_done
rqadd_page_max:	; only page 1 has a queue here: page 0 and pages above 1 are left out
		cmp	bx,1
		jg	rqadd_done
		dec	bx
		mov	ax,bx
		mov	dx,100h	; AX = (page - 1) * 256: the page's part of the queue (always 0)
		push	dx
rqadd_base_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	dx,1
		je	short rqadd_base_done
		shl	ax,1
		jmp	rqadd_base_shl
rqadd_base_done:	; si = the page's part of the queue, then its next free entry
		pop	dx
		add	si,ax
		xor	ax,ax
		mov	al,byte ptr [bx+_rect_queue_cnt]	; 8 bytes per entry
		shl	ax,1
		shl	ax,1
		shl	ax,1
		add	si,ax
		inc	byte ptr [bx+_rect_queue_cnt]
		mov	bx,ds:_video_mode
		shl	bx,1
		jmp	word ptr [bx+_rect_xshift_jt]
rect_xshift_cga:	; video modes 0, 1 and 2: the x scale is 2
		mov	bx,2	; 03D6h: modes 0, 1, 2
		jmp	short rqadd_scale_set
rqadd_scale_set:	; bx = the x scale; x and w are multiplied by it, y and h by LINES_PER_ROW
; the loops of this kind multiply AX by the power of two in BX (or CX): one shl per shr until it is 0
		mov	ax,es:[di+2]	; x
		push	bx
rqadd_x_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	bx,1
		je	short rqadd_x_done
		shl	ax,1
		jmp	rqadd_x_shl
rqadd_x_done:	; store x; then w
		pop	bx
		mov	[si],ax
		mov	ax,es:[di+6]	; w
		push	bx
rqadd_w_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	bx,1
		je	short rqadd_w_done
		shl	ax,1
		jmp	rqadd_w_shl
rqadd_w_done:	; store w; then y, with the row scale
		pop	bx
		mov	[si+4],ax
		mov	bx,LINES_PER_ROW
		mov	ax,es:[di+4]	; y
		push	bx
rqadd_y_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	bx,1
		je	short rqadd_y_done
		shl	ax,1
		jmp	rqadd_y_shl
rqadd_y_done:	; store y; then h
		pop	bx
		mov	[si+2],ax
		mov	ax,es:[di+8]	; h
		push	bx
rqadd_h_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	bx,1
		je	short rqadd_h_done
		shl	ax,1
		jmp	rqadd_h_shl
rqadd_h_done:	; store h
		pop	bx
		mov	[si+6],ax
rqadd_done:	; restore and return far
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rect_queue_add_far	endp

; _blt_setup: converts the request block into the _blt_* variables. In: ES:DI = request block, CX = x scale
; (2: x and widths are in 16-pixel words, stored in bytes), DS = DGROUP, _blt_src_kind/_blt_dst_kind set.
; y and heights are times 8 (character rows -> lines). A page (kind 1) is 20 x 25 units = 40 bytes x 200 lines.
; Request block: +0 source page, +2 source far pointer, +6 x, +8 y, +0Ah width, +0Ch height of the source
; image; +0Eh destination page, +10h far pointer, +14h x, +16h y, +18h width, +1Ah height of the
; destination; +1Ch draw op with flag bits (100h: add +26h lines to the source y; 200h: source x one
; byte further; 400h: destination x one byte further; the flags are cleared once used); +1Eh w, +20h h
; of the rectangle; +22h..+25h fill colours (_fill_plane_pattern); +26h extra source lines.
		public	_blt_setup
_blt_setup	proc	far
		mov	ax,es:[di+BLTREQ_SRC_X]	; source x
		push	cx
bset_sx_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_sx_scaled
		shl	ax,1
		jmp	bset_sx_shl
bset_sx_scaled:	; with the flag BLTOP_SRC_X_BYTE one more byte, and the flag is cleared
		pop	cx
		test	word ptr es:[di+BLTREQ_OP],BLTOP_SRC_X_BYTE	; flag 200h: source x + 1 byte
		je	short bset_sx_store
		inc	ax
		and	word ptr es:[di+BLTREQ_OP],0FDFFh
bset_sx_store:	; _blt_src_x; then the source stride: the page width, or the source width of the request
		mov	ds:_blt_src_x,ax
		mov	ax,PAGE_WIDTH_WORDS	; a page is 20 words wide
		cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE
		je	short bset_sstride_scale
		mov	ax,es:[di+BLTREQ_SRC_W]	; source width
bset_sstride_scale:	; the stride in bytes
		push	cx
bset_sstride_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_sstride_store
		shl	ax,1
		jmp	bset_sstride_shl
bset_sstride_store:	; _blt_src_stride; then the destination x
		pop	cx
		mov	ds:_blt_src_stride,ax
		mov	ax,es:[di+BLTREQ_DST_X]	; destination x
		push	cx
bset_dx_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_dx_scaled
		shl	ax,1
		jmp	bset_dx_shl
bset_dx_scaled:	; with the flag BLTOP_DST_X_BYTE one more byte, and the flag is cleared
		pop	cx
		test	word ptr es:[di+BLTREQ_OP],BLTOP_DST_X_BYTE	; flag 400h: destination x + 1 byte
		je	short bset_dx_store
		inc	ax
		and	word ptr es:[di+BLTREQ_OP],0FBFFh
bset_dx_store:	; _blt_dst_x; then the destination stride: the page width, or the destination width of the request
		mov	ds:_blt_dst_x,ax
		mov	ax,PAGE_WIDTH_WORDS
		cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		je	short bset_dstride_scale
		mov	ax,es:[di+BLTREQ_DST_W]	; destination width
bset_dstride_scale:	; the stride in bytes
		push	cx
bset_dstride_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_dstride_store
		shl	ax,1
		jmp	bset_dstride_shl
bset_dstride_store:	; _blt_dst_stride; then the rectangle width
		pop	cx
		mov	ds:_blt_dst_stride,ax
		mov	ax,es:[di+BLTREQ_W]	; rectangle width
		push	cx
bset_w_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_w_store
		shl	ax,1
		jmp	bset_w_shl
bset_w_store:	; _blt_w; then the rows, scaled by LINES_PER_ROW: the source y
		pop	cx
		mov	ds:_blt_w,ax
		mov	cx,LINES_PER_ROW	; y scale: 8 lines
		mov	ax,es:[di+BLTREQ_SRC_Y]
		push	cx
bset_sy_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_sy_scaled
		shl	ax,1
		jmp	bset_sy_shl
bset_sy_scaled:	; with the flag BLTOP_SRC_SKIP the lines of BLTREQ_SRC_SKIP are added
		pop	cx
		test	word ptr es:[di+BLTREQ_OP],BLTOP_SRC_SKIP	; flag 100h: source y + [+26h] lines
		je	short bset_sy_store
		add	ax,es:[di+BLTREQ_SRC_SKIP]
		and	word ptr es:[di+BLTREQ_OP],0FEh	; clears the whole high byte and bit 0
bset_sy_store:	; _blt_src_y; then the source height: the page height, or the source height of the request
		mov	ds:_blt_src_y,ax
		mov	ax,PAGE_HEIGHT_ROWS	; a page is 25 rows high
		cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE
		je	short bset_sh_scale
		mov	ax,es:[di+BLTREQ_SRC_H]	; source height
bset_sh_scale:	; the height in lines
		push	cx
bset_sh_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_sh_store
		shl	ax,1
		jmp	bset_sh_shl
bset_sh_store:	; _blt_src_h; then the destination y
		pop	cx
		mov	ds:_blt_src_h,ax
		mov	ax,es:[di+BLTREQ_DST_Y]	; destination y
		push	cx
bset_dy_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_dy_store
		shl	ax,1
		jmp	bset_dy_shl
bset_dy_store:	; _blt_dst_y; then the destination height: the page height, or that of the request
		pop	cx
		mov	ds:_blt_dst_y,ax
		mov	ax,PAGE_HEIGHT_ROWS
		cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		je	short bset_dh_scale
		mov	ax,es:[di+BLTREQ_DST_H]	; destination height
bset_dh_scale:	; the height in lines
		push	cx
bset_dh_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_dh_store
		shl	ax,1
		jmp	bset_dh_shl
bset_dh_store:	; _blt_dst_h; then the rectangle height
		pop	cx
		mov	ds:_blt_dst_h,ax
		mov	ax,es:[di+BLTREQ_H]	; rectangle height
		push	cx
bset_h_shl:	; ax times the scale, a power of two: one doubling for each halving of the scale
		shr	cx,1
		je	short bset_h_store
		shl	ax,1
		jmp	bset_h_shl
bset_h_store:	; _blt_h
		pop	cx
		mov	ds:_blt_h,ax
		retn
_blt_setup	endp

; _blt_set_ptrs: In: ES:DI = request block, DS = DGROUP. Out: DS:SI = first source byte (page or memory,
; normalised; left alone for kind 2), ES:DI = first destination byte (page: the page's segment, offset
; from 0; memory: normalised). AX-DX, BP kept; DS is no longer DGROUP on return (for kind 2 it still is).
		public	_blt_set_ptrs
_blt_set_ptrs	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		mov	bx,di
		cmp	byte ptr ds:_blt_src_kind,BLT_KIND_NONE
		je	short bptr_dst
		mov	ax,ds:_blt_src_y
		mul	word ptr ds:_blt_src_stride
		add	ax,ds:_blt_src_x
		mov	si,ax
		cmp	byte ptr ds:_blt_src_kind,BLT_KIND_PAGE
		jne	short bptr_src_mem
		mov	bp,es:[bx]	; source page number -> _screen_pages entry
		shl	bp,1
		shl	bp,1
		lds	ax,dword ptr ds:[bp+_screen_pages]
		jmp	short bptr_src_norm
bptr_src_mem:	; a source in memory: its far pointer from the request
		lds	ax,es:[bx+BLTREQ_SRC_PTR]	; source far pointer
bptr_src_norm:	; the offset in the image is added and the pointer normalised
		add	si,ax
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		push	bx
		call	far ptr _farptr_norm_far
		pop	bx
		mov	ds,dx
		mov	si,ax
		pop	es
bptr_dst:	; the destination: y * stride first
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_blt_dst_y
		mul	word ptr ds:_blt_dst_stride
		add	ax,ds:_blt_dst_x
		mov	di,ax
		cmp	byte ptr ds:_blt_dst_kind,BLT_KIND_PAGE
		jne	short bptr_dst_mem
		mov	bp,es:[bx+BLTREQ_DST_PAGE]	; destination page number
		shl	bp,1
		shl	bp,1
		les	ax,dword ptr ds:[bp+_screen_pages]
		pop	ds
		jmp	short bptr_done
bptr_dst_mem:	; a destination in memory: its far pointer from the request, the offset added, normalised
		les	ax,es:[bx+BLTREQ_DST_PTR]	; destination far pointer
		pop	ds
		add	di,ax
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
bptr_done:	; restore
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_blt_set_ptrs	endp

; _palette_entry_ofs: AX = BX * 99, the offset of palette record BX (DX destroyed). The retn at palofs_mode5_nop is
; what _screen_pages_init_far calls in mode 5.
		public	_palette_entry_ofs
_palette_entry_ofs	proc	far
		mov	dx,bx
		shl	dx,1
		shl	dx,1
		mov	ax,dx
		shl	ax,1
		shl	ax,1
		shl	ax,1
		add	dx,ax
		shl	ax,1
		add	ax,dx
		sub	ax,bx
		retn
		retn
palofs_mode5_nop:	; a bare retn
		retn
_palette_entry_ofs	endp

; _fill_plane_pattern: In: DS:SI = request block, BH = plane bit. Out: AX = the plane's fill word: bit n of
; a nibble is set if colour byte +22h+n has the plane bit; the nibble is repeated four times (a
; pattern of four pixel columns with one colour each). DL destroyed.
		public	_fill_plane_pattern
_fill_plane_pattern	proc	far
		xor	ax,ax
		mov	dl,[si+BLTREQ_COLOR0]
		test	dl,bh
		je	short fpat_col1
		mov	al,1
fpat_col1:	; the second colour byte: bit 1 of the nibble if it has the plane bit
		mov	dl,[si+BLTREQ_COLOR1]
		test	dl,bh
		je	short fpat_col2
		or	al,2
fpat_col2:	; the third: bit 2
		mov	dl,[si+BLTREQ_COLOR2]
		test	dl,bh
		je	short fpat_col3
		or	al,4
fpat_col3:	; the fourth: bit 3
		mov	dl,[si+BLTREQ_COLOR3]
		test	dl,bh
		je	short fpat_repeat
		or	al,8
fpat_repeat:	; the nibble is repeated into the high nibble
		mov	dl,al
		shl	dl,1
		shl	dl,1
		shl	dl,1
		shl	dl,1
		or	al,dl
		mov	ah,al
		retn
		retn
pal_store_cga:	; a bare retn
		retn
_fill_plane_pattern	endp

; _palette_store_ega (0606h, mode 1): copies the 16 bytes at +35 of the record DX:AX (the EGA palette
; registers) into record BX of the palette table.
		public	_palette_store_ega
_palette_store_ega	proc	far
		mov	di,offset DGROUP:_palette_table
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _palette_entry_ofs
		add	di,ax
		add	di,PALREC_EGA_REGS
		add	si,PALREC_EGA_REGS
		mov	cx,8
		rep	movsw
		retn
_palette_store_ega	endp

; _palette_store_vga (0620h, modes 2 and 5): copies the 48 bytes at +51 of the record DX:AX (16 colours x
; R, G, B) into record BX of the palette table; in mode 5 the destination is 48 bytes further.
		public	_palette_store_vga
_palette_store_vga	proc	far
		mov	di,offset DGROUP:_palette_table
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _palette_entry_ofs
		add	di,ax
		add	di,PALREC_VGA_RGB
		add	si,PALREC_VGA_RGB
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		cmp	word ptr ds:_video_mode,VMODE_VGA256
		jne	short pstv_copy
		add	di,48
pstv_copy:	; 18h words: the 16 colours, three bytes each
		pop	ds
		mov	cx,18h
		rep	movsw
		retn
pal_store_tandy:	; video mode 3
		retn	; 064Bh: mode 3: nothing
pal_store_mcga:	; video mode 4
		retn	; 064Ch: mode 4: nothing
_palette_store_vga	endp

; _vga_regs_load: DS:SI -> eight words: seven index/value pairs written to the graphics controller (3CEh),
; the eighth to the sequencer (3C4h). The retn bytes after it serve as handlers (_text_char_end_nop,
; called at the end of _text_char_planar, is one).
		public	_vga_regs_load
_vga_regs_load	proc	far
		mov	dx,PORT_GC_INDEX
		mov	cx,7
vregs_gc_next:	; seven index/value words to the graphics controller
		lodsw
		out	dx,ax
		loop	vregs_gc_next
		mov	dx,PORT_SEQ_INDEX
		mov	ax,[si]
		out	dx,ax
		retn
		retn
_text_char_end_nop:	; a bare retn
		retn
		retn
pal_show_cga:	; a bare retn
		retn
_vga_regs_load	endp

; _palette_apply_ega (0662h, mode 1): int 10h AX = 1002h (set all palette registers) with the 17 bytes at
; +35 of record BX.
		public	_palette_apply_ega
_palette_apply_ega	proc	far
		mov	si,offset DGROUP:_palette_table
		les	si,[si]
		call	near ptr _palette_entry_ofs
		add	si,ax
		add	si,PALREC_EGA_REGS
		mov	dx,si
		mov	ax,VID_SET_ALL_PALETTE
		int	INT_VIDEO
		retn
_palette_apply_ega	endp

; _palette_apply_vga (0677h, mode 2): writes the 16 colours at +51 of record BX to the DAC: eight to
; registers 0-7 and eight to registers 10h-17h (3C8h index, 3C9h data, three bytes each).
		public	_palette_apply_vga
_palette_apply_vga	proc	far
		mov	si,offset DGROUP:_palette_table
		les	si,[si]
		call	near ptr _palette_entry_ofs
		add	si,ax
		add	si,PALREC_VGA_RGB
		mov	dx,PORT_DAC_WRITE_INDEX	; DAC write index 0
		mov	al,0
		out	dx,al
		inc	dx
		mov	cx,8
papv_low8_next:	; one colour: three bytes to the data port; 8 colours
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	papv_low8_next
		dec	dx
		mov	al,10h	; DAC write index 10h
		out	dx,al
		inc	dx
		mov	cx,8
papv_high8_next:	; the same for the next 8 colours
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	papv_high8_next
		retn
pal_show_tandy:	; video mode 3
		retn	; 06BDh: mode 3: nothing
pal_show_mcga:	; video mode 4
		retn	; 06BEh: mode 4: nothing
pal_show_vga256:	; video mode 5
		retn	; 06BFh: mode 5: nothing
		retn
_palette_apply_vga	endp

; _page_flip_crtc: In: BX = page (1), DS:SI = _screen_pages. Toggles bit 5 of CRTC register 0Ch (start
; address high: the display starts at offset 0000h or 2000h, i.e. A000:0 or A200:0), then swaps the
; segments of _screen_pages[0] and [BX]. The bit-reversal table bit_reverse_table after it is not referenced
; in this module.
		public	_page_flip_crtc
_page_flip_crtc	proc	far
		cli
		mov	dx,PORT_CRTC_INDEX
		mov	al,CRTC_START_HIGH	; CRTC index 0Ch = start address high
		out	dx,al
		inc	dx
		in	al,dx
		mov	ah,20h
		xor	al,ah	; toggle 20h
		out	dx,al
		sti
		shl	bx,1
		shl	bx,1
		mov	ax,[si+2]
		xchg	ax,[bx+si+2]
		mov	[si+2],ax
		retn
		retn
		retn
		retn
bit_reverse_table	label	byte		; bit-reversal table: bit_reverse_table[i] = i with bits 7..0 reversed, then 15 bytes of padding
		db	000h,080h,040h,0C0h,020h,0A0h,060h,0E0h
		db	010h,090h,050h,0D0h,030h,0B0h,070h,0F0h
		db	008h,088h,048h,0C8h,028h,0A8h,068h,0E8h
		db	018h,098h,058h,0D8h,038h,0B8h,078h,0F8h
		db	004h,084h,044h,0C4h,024h,0A4h,064h,0E4h
		db	014h,094h,054h,0D4h,034h,0B4h,074h,0F4h
		db	00Ch,08Ch,04Ch,0CCh,02Ch,0ACh,06Ch,0ECh
		db	01Ch,09Ch,05Ch,0DCh,03Ch,0BCh,07Ch,0FCh
		db	002h,082h,042h,0C2h,022h,0A2h,062h,0E2h
		db	012h,092h,052h,0D2h,032h,0B2h,072h,0F2h
		db	00Ah,08Ah,04Ah,0CAh,02Ah,0AAh,06Ah,0EAh
		db	01Ah,09Ah,05Ah,0DAh,03Ah,0BAh,07Ah,0FAh
		db	006h,086h,046h,0C6h,026h,0A6h,066h,0E6h
		db	016h,096h,056h,0D6h,036h,0B6h,076h,0F6h
		db	00Eh,08Eh,04Eh,0CEh,02Eh,0AEh,06Eh,0EEh
		db	01Eh,09Eh,05Eh,0DEh,03Eh,0BEh,07Eh,0FEh
		db	001h,081h,041h,0C1h,021h,0A1h,061h,0E1h
		db	011h,091h,051h,0D1h,031h,0B1h,071h,0F1h
		db	009h,089h,049h,0C9h,029h,0A9h,069h,0E9h
		db	019h,099h,059h,0D9h,039h,0B9h,079h,0F9h
		db	005h,085h,045h,0C5h,025h,0A5h,065h,0E5h
		db	015h,095h,055h,0D5h,035h,0B5h,075h,0F5h
		db	00Dh,08Dh,04Dh,0CDh,02Dh,0ADh,06Dh,0EDh
		db	01Dh,09Dh,05Dh,0DDh,03Dh,0BDh,07Dh,0FDh
		db	003h,083h,043h,0C3h,023h,0A3h,063h,0E3h
		db	013h,093h,053h,0D3h,033h,0B3h,073h,0F3h
		db	00Bh,08Bh,04Bh,0CBh,02Bh,0ABh,06Bh,0EBh
		db	01Bh,09Bh,05Bh,0DBh,03Bh,0BBh,07Bh,0FBh
		db	007h,087h,047h,0C7h,027h,0A7h,067h,0E7h
		db	017h,097h,057h,0D7h,037h,0B7h,077h,0F7h
		db	00Fh,08Fh,04Fh,0CFh,02Fh,0AFh,06Fh,0EFh
		db	01Fh,09Fh,05Fh,0DFh,03Fh,0BFh,07Fh,0FFh
_page_flip_crtc	endp

S0AB9_TEXT	ends
		end
