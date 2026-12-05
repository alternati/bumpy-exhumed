; /* target: S0AB9B */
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
_rect_queue_cnt		db	000h
_palette_table		dw	00000h
_palette_table_seg		dw	00000h
_rect_queue		dw	128 dup (0)
_screen_pages		dw	00000h
_screen_pages_seg		dw	00000h,00000h,00000h
_video_mode		dw	00000h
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
_pal_store_jt		dw	00605h,00606h,00620h,0064Bh,0064Ch,00620h
_pal_show_jt		dw	00661h,00662h,00677h,006BDh,006BEh,006BFh
		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_mode_set_jt		dw	0020Eh,0020Eh,0020Eh,00215h,00215h,00215h
_page_init_jt		dw	00268h,00268h,00268h,00293h,00293h,00268h
_page_flip_jt		dw	00379h,00379h,00379h,0037Eh,0037Eh,00379h
_rect_xshift_jt		dw	003D6h,003D6h,003D6h,003DBh,003DBh
_mode_avail		db	0,1,1,0,0,0	; mode available flags, one per menu line
		db	0
_DATA		ends
DGROUP		group	_DATA

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP
		public	_text_char_end_nop, _blt_setup, _blt_set_ptrs, _fill_plane_pattern, _vga_regs_load
		public	_gfx_nop_far
_gfx_nop_far	proc	far
		ret
_gfx_nop_far	endp

		public	_rect_queue_clear_far
_rect_queue_clear_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short L01DB
		cmp	bx,1
		jg	short L01DB
		mov	ax,DGROUP
		mov	ds,ax
		dec	bx
		mov	byte ptr [bx+_rect_queue_cnt],0
L01DB:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rect_queue_clear_far	endp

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
		mov	ax,0Dh
		int	10h
		jmp	short L0215
L0215:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_gfx_mode_set_far	endp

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

		public	_screen_pages_init_far
_screen_pages_init_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	cl,0
		jne	short L023E
		jmp	short L02AB
L023E:
		cmp	cl,2
		jg	short L02AB
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		push	cx
		mov	di,offset DGROUP:_rect_queue_cnt
		mov	cx,1
		cld
		xor	al,al
		rep	stosb
		pop	cx
		mov	si,offset DGROUP:_screen_pages
		xor	ch,ch
		dec	cl
		mov	bx,ds:_video_mode
		shl	bx,1
		jmp	word ptr [bx+_page_init_jt]
		mov	word ptr [si+2],0A000h
		mov	word ptr [si],0
		cmp	word ptr ds:_video_mode,5
		jne	short L0287
		mov	word ptr [si+6],0A400h
		mov	word ptr [si+4],0
		call	L05CE
		jmp	short L02AB
L0287:
		mov	word ptr [si+6],0A200h
		mov	word ptr [si+4],0
		jmp	short L02AB
		cmp	cl,1
		jl	short L02AB
L0298:
		push	ax
		push	dx
		call	far ptr _dosmem_alloc_far
		mov	[si+2],dx
		mov	[si],ax
		add	si,4
		pop	dx
		pop	ax
		loop	L0298
L02AB:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_screen_pages_init_far	endp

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

		public	_video_menu_far
_video_menu_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,2
		int	10h
		mov	si,offset DGROUP:_menu_title_str
		xor	bh,bh
		mov	dx,101h
		mov	ah,2
		int	10h
		mov	ah,9
		mov	dx,si
		int	21h
		mov	si,offset DGROUP:_menu_mode_strs
		mov	di,offset DGROUP:_mode_avail
		mov	bh,0
		mov	cx,6
		mov	dx,0A21h
L02FD:
		cmp	byte ptr [di],1
		jne	short L0310
		mov	ah,2
		int	10h
		push	dx
		mov	ah,9
		mov	dx,si
		int	21h
		pop	dx
		inc	dh
L0310:
		add	si,15
		inc	di
		loop	L02FD
L0316:
		mov	al,3Ch
		call	far ptr _key_test_retf
		jne	short L032A
		mov	al,3Dh
		call	far ptr _key_test_retf
		jne	short L0338
		jmp	L0316
L032A:
		mov	word ptr ds:_video_mode,1
		mov	word ptr ds:_g_530E,40h
		jmp	short L034B
L0338:
		mov	word ptr ds:_video_mode,2
		mov	word ptr ds:_g_530E,40h
		jmp	short L034B
		call	far ptr _kbd_flush_retf
L034B:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_video_menu_far	endp

		public	_page_flip_far
_page_flip_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short L037E
		cmp	bx,1
		jg	short L037E
		mov	ax,DGROUP
		mov	ds,ax
		xor	cx,cx
		xchg	cl,byte ptr [bx+_g_530F]	; bx = 1: _rect_queue_cnt
		mov	si,offset DGROUP:_screen_pages
		mov	bp,ds:_video_mode
		shl	bp,1
		jmp	word ptr ds:[bp+_page_flip_jt]
		call	near ptr _page_flip_crtc
		jmp	short L037E
L037E:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_page_flip_far	endp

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
		je	L0421
L03A0:
		cmp	bx,1
		jg	L0421
		dec	bx
		mov	ax,bx
		mov	dx,100h
		push	dx
L03AF:
		shr	dx,1
		je	short L03B7
		shl	ax,1
		jmp	L03AF
L03B7:
		pop	dx
		add	si,ax
		xor	ax,ax
		mov	al,byte ptr [bx+_rect_queue_cnt]
		shl	ax,1
		shl	ax,1
		shl	ax,1
		add	si,ax
		inc	byte ptr [bx+_rect_queue_cnt]
		mov	bx,ds:_video_mode
		shl	bx,1
		jmp	word ptr [bx+_rect_xshift_jt]
		mov	bx,2
		jmp	short L03DB
L03DB:
		mov	ax,es:[di+2]
		push	bx
L03E0:
		shr	bx,1
		je	short L03E8
		shl	ax,1
		jmp	L03E0
L03E8:
		pop	bx
		mov	[si],ax
		mov	ax,es:[di+6]
		push	bx
L03F0:
		shr	bx,1
		je	short L03F8
		shl	ax,1
		jmp	L03F0
L03F8:
		pop	bx
		mov	[si+4],ax
		mov	bx,8
		mov	ax,es:[di+4]
		push	bx
L0404:
		shr	bx,1
		je	short L040C
		shl	ax,1
		jmp	L0404
L040C:
		pop	bx
		mov	[si+2],ax
		mov	ax,es:[di+8]
		push	bx
L0415:
		shr	bx,1
		je	short L041D
		shl	ax,1
		jmp	L0415
L041D:
		pop	bx
		mov	[si+6],ax
L0421:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rect_queue_add_far	endp

		public	_blt_setup
_blt_setup	proc	far
		mov	ax,es:[di+6]
		push	cx
L042C:
		shr	cx,1
		je	short L0434
		shl	ax,1
		jmp	L042C
L0434:
		pop	cx
		test	word ptr es:[di+1Ch],200h
		je	short L0444
		inc	ax
		and	word ptr es:[di+1Ch],0FDFFh
L0444:
		mov	ds:_blt_src_x,ax
		mov	ax,14h
		cmp	byte ptr ds:_blt_src_kind,1
		je	short L0455
		mov	ax,es:[di+0Ah]
L0455:
		push	cx
L0456:
		shr	cx,1
		je	short L045E
		shl	ax,1
		jmp	L0456
L045E:
		pop	cx
		mov	ds:_blt_src_stride,ax
		mov	ax,es:[di+14h]
		push	cx
L0467:
		shr	cx,1
		je	short L046F
		shl	ax,1
		jmp	L0467
L046F:
		pop	cx
		test	word ptr es:[di+1Ch],400h
		je	short L047F
		inc	ax
		and	word ptr es:[di+1Ch],0FBFFh
L047F:
		mov	ds:_blt_dst_x,ax
		mov	ax,14h
		cmp	byte ptr ds:_blt_dst_kind,1
		je	short L0490
		mov	ax,es:[di+18h]
L0490:
		push	cx
L0491:
		shr	cx,1
		je	short L0499
		shl	ax,1
		jmp	L0491
L0499:
		pop	cx
		mov	ds:_blt_dst_stride,ax
		mov	ax,es:[di+1Eh]
		push	cx
L04A2:
		shr	cx,1
		je	short L04AA
		shl	ax,1
		jmp	L04A2
L04AA:
		pop	cx
		mov	ds:_blt_w,ax
		mov	cx,8
		mov	ax,es:[di+8]
		push	cx
L04B6:
		shr	cx,1
		je	short L04BE
		shl	ax,1
		jmp	L04B6
L04BE:
		pop	cx
		test	word ptr es:[di+1Ch],100h
		je	short L04D1
		add	ax,es:[di+26h]
		and	word ptr es:[di+1Ch],0FEh
L04D1:
		mov	ds:_blt_src_y,ax
		mov	ax,19h
		cmp	byte ptr ds:_blt_src_kind,1
		je	short L04E2
		mov	ax,es:[di+0Ch]
L04E2:
		push	cx
L04E3:
		shr	cx,1
		je	short L04EB
		shl	ax,1
		jmp	L04E3
L04EB:
		pop	cx
		mov	ds:_blt_src_h,ax
		mov	ax,es:[di+16h]
		push	cx
L04F4:
		shr	cx,1
		je	short L04FC
		shl	ax,1
		jmp	L04F4
L04FC:
		pop	cx
		mov	ds:_blt_dst_y,ax
		mov	ax,19h
		cmp	byte ptr ds:_blt_dst_kind,1
		je	short L050E
		mov	ax,es:[di+1Ah]
L050E:
		push	cx
L050F:
		shr	cx,1
		je	short L0517
		shl	ax,1
		jmp	L050F
L0517:
		pop	cx
		mov	ds:_blt_dst_h,ax
		mov	ax,es:[di+20h]
		push	cx
L0520:
		shr	cx,1
		je	short L0528
		shl	ax,1
		jmp	L0520
L0528:
		pop	cx
		mov	ds:_blt_h,ax
		retn
_blt_setup	endp

		public	_blt_set_ptrs
_blt_set_ptrs	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		mov	bx,di
		cmp	byte ptr ds:_blt_src_kind,2
		je	short L0576
		mov	ax,ds:_blt_src_y
		mul	word ptr ds:_blt_src_stride
		add	ax,ds:_blt_src_x
		mov	si,ax
		cmp	byte ptr ds:_blt_src_kind,1
		jne	short L055D
		mov	bp,es:[bx]
		shl	bp,1
		shl	bp,1
		lds	ax,dword ptr ds:[bp+_screen_pages]
		jmp	short L0561
L055D:
		lds	ax,es:[bx+2]
L0561:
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
L0576:
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_blt_dst_y
		mul	word ptr ds:_blt_dst_stride
		add	ax,ds:_blt_dst_x
		mov	di,ax
		cmp	byte ptr ds:_blt_dst_kind,1
		jne	short L05A0
		mov	bp,es:[bx+0Eh]
		shl	bp,1
		shl	bp,1
		les	ax,dword ptr ds:[bp+_screen_pages]
		pop	ds
		jmp	short L05B0
L05A0:
		les	ax,es:[bx+10h]
		pop	ds
		add	di,ax
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
L05B0:
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_blt_set_ptrs	endp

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
L05CE:
		retn
_palette_entry_ofs	endp

		public	_fill_plane_pattern
_fill_plane_pattern	proc	far
		xor	ax,ax
		mov	dl,[si+22h]
		test	dl,bh
		je	short L05DA
		mov	al,1
L05DA:
		mov	dl,[si+23h]
		test	dl,bh
		je	short L05E3
		or	al,2
L05E3:
		mov	dl,[si+24h]
		test	dl,bh
		je	short L05EC
		or	al,4
L05EC:
		mov	dl,[si+25h]
		test	dl,bh
		je	short L05F5
		or	al,8
L05F5:
		mov	dl,al
		shl	dl,1
		shl	dl,1
		shl	dl,1
		shl	dl,1
		or	al,dl
		mov	ah,al
		retn
		retn
		retn
_fill_plane_pattern	endp

		public	_palette_store_ega
_palette_store_ega	proc	far
		mov	di,offset DGROUP:_palette_table
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _palette_entry_ofs
		add	di,ax
		add	di,35
		add	si,35
		mov	cx,8
		rep	movsw
		retn
_palette_store_ega	endp

		public	_palette_store_vga
_palette_store_vga	proc	far
		mov	di,offset DGROUP:_palette_table
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _palette_entry_ofs
		add	di,ax
		add	di,51
		add	si,51
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		cmp	word ptr ds:_video_mode,5
		jne	short L0644
		add	di,48
L0644:
		pop	ds
		mov	cx,18h
		rep	movsw
		retn
		retn
		retn
_palette_store_vga	endp

		public	_vga_regs_load
_vga_regs_load	proc	far
		mov	dx,3CEh
		mov	cx,7
L0653:
		lodsw
		out	dx,ax
		loop	L0653
		mov	dx,3C4h
		mov	ax,[si]
		out	dx,ax
		retn
		retn
_text_char_end_nop:
		retn
		retn
		retn
_vga_regs_load	endp

		public	_palette_apply_ega
_palette_apply_ega	proc	far
		mov	si,offset DGROUP:_palette_table
		les	si,[si]
		call	near ptr _palette_entry_ofs
		add	si,ax
		add	si,35
		mov	dx,si
		mov	ax,1002h
		int	10h
		retn
_palette_apply_ega	endp

		public	_palette_apply_vga
_palette_apply_vga	proc	far
		mov	si,offset DGROUP:_palette_table
		les	si,[si]
		call	near ptr _palette_entry_ofs
		add	si,ax
		add	si,51
		mov	dx,3C8h
		mov	al,0
		out	dx,al
		inc	dx
		mov	cx,8
L068E:
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	L068E
		dec	dx
		mov	al,10h
		out	dx,al
		inc	dx
		mov	cx,8
L06A9:
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	L06A9
		retn
		retn
		retn
		retn
		retn
_palette_apply_vga	endp

		public	_page_flip_crtc
_page_flip_crtc	proc	far
		cli
		mov	dx,3D4h
		mov	al,0Ch
		out	dx,al
		inc	dx
		in	al,dx
		mov	ah,20h
		xor	al,ah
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
L06E1	label	byte		; bit-reversal table: L06E1[i] = i with bits 7..0 reversed, then 15 bytes of padding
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
