; /* target: GFXSTUBS */
; /* opts: /ml */
; Boundary: start PROVED (the pad byte at 7B49h); its end at the int 8 handler is CHOSEN by us.
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; GFXSTUBS.ASM: C-callable near stubs, in _TEXT, for the far entries of the graphics driver (segment 0AB9h)
; and of the unpacker (0C28h): stack arguments loaded into registers, then a far call; and the far
; entries _key_test_retf and _kbd_flush_retf to JOYKEY's keyboard routines.
; Offers: _rect_fill, _unpack_chunks, _gfx_nop, _rect_queue_clear, _palette_store, _gfx_mode_set,
; _palette_table_set, _screen_pages_init, _palette_apply, _video_menu, _page_flip, _rect_queue_add.
; Needs: the far entries named below. No data (the timer driver that followed is TIMER.ASM).
		JUMPS
		LOCALS
		.model	compact

		extrn	_key_test:near
		extrn	_kbd_flush:near
		extrn	_rect_fill_far:far
		extrn	_gfx_nop_far:far
		extrn	_rect_queue_clear_far:far
		extrn	_palette_store_far:far
		extrn	_gfx_mode_set_far:far
		extrn	_palette_table_set_far:far
		extrn	_screen_pages_init_far:far
		extrn	_palette_apply_far:far
		extrn	_video_menu_far:far
		extrn	_page_flip_far:far
		extrn	_rect_queue_add_far:far
		extrn	_unpack_chunks_far:far

		.code
; Stubs: C arguments into registers, then the far routine of segment 0AB9h (0C28h for _unpack_chunks).
; rect_fill(two words): dx:ax = the argument, calls _rect_fill_far.
		public	_rect_fill
_rect_fill	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _rect_fill_far
		ret
_rect_fill	endp

; unpack_chunks(three two-word arguments): di:si, bx:ax, dx:cx, calls UNPACK's _unpack_chunks_far.
		public	_unpack_chunks
_unpack_chunks	proc	near
		push	bp
		mov	bp,sp
		mov	di,[bp+6]
		mov	si,[bp+4]
		mov	bx,[bp+0Ah]
		mov	ax,[bp+8]
		mov	dx,[bp+0Eh]
		mov	cx,[bp+0Ch]
		pop	bp
		call	far ptr _unpack_chunks_far
		ret
_unpack_chunks	endp

; gfx_nop(two words): dx:ax = the argument, calls _gfx_nop_far.
		public	_gfx_nop
_gfx_nop	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _gfx_nop_far
		ret
_gfx_nop	endp

; rect_queue_clear(n): bx = the argument, calls _rect_queue_clear_far.
		public	_rect_queue_clear
_rect_queue_clear	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _rect_queue_clear_far
		ret
_rect_queue_clear	endp

; palette_store(two words, n): dx:ax and bx, calls _palette_store_far. The second ret is never reached.
		public	_palette_store
_palette_store	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		mov	bx,[bp+8]
		pop	bp
		call	far ptr _palette_store_far
		ret
		ret
_palette_store	endp

; gfx_mode_set(): calls _gfx_mode_set_far, no arguments.
		public	_gfx_mode_set
_gfx_mode_set	proc	near
		call	far ptr _gfx_mode_set_far
		ret
_gfx_mode_set	endp

; palette_table_set(two words): dx:ax = the argument, calls _palette_table_set_far.
		public	_palette_table_set
_palette_table_set	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _palette_table_set_far
		ret
_palette_table_set	endp

; screen_pages_init(n): cl = the argument's low byte, calls _screen_pages_init_far.
		public	_screen_pages_init
_screen_pages_init	proc	near
		push	bp
		mov	bp,sp
		mov	cl,[bp+4]
		pop	bp
		call	far ptr _screen_pages_init_far
		ret
_screen_pages_init	endp

; palette_apply(n): bx = the argument, calls _palette_apply_far.
		public	_palette_apply
_palette_apply	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _palette_apply_far
		ret
_palette_apply	endp

; video_menu(): calls _video_menu_far, no arguments.
		public	_video_menu
_video_menu	proc	near
		call	far ptr _video_menu_far
		ret
_video_menu	endp

; page_flip(n): bx = the argument, calls _page_flip_far.
		public	_page_flip
_page_flip	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _page_flip_far
		ret
_page_flip	endp

; rect_queue_add(two words): dx:ax = the argument, calls _rect_queue_add_far.
		public	_rect_queue_add
_rect_queue_add	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _rect_queue_add_far
		ret
_rect_queue_add	endp

; Far entries for the keyboard routines of JOYKEY: _key_test here, _kbd_flush below.
		public	_key_test_retf
_key_test_retf	proc	near
		call	_key_test
		retf
_key_test_retf	endp

; Far entry of _kbd_flush.
		public	_kbd_flush_retf
_kbd_flush_retf	proc	near
		call	_kbd_flush
		retf
_kbd_flush_retf	endp

		end
