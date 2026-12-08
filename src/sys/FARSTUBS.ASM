; /* target: FARSTUBS */
; /* opts: /ml */
; Boundary: PROVED by the bytes: it starts after SPEAKER's closing zeros and ends where CC.LIB's modules begin (986Ah).
; Neighbours: uses GFXTEXT (14), JOYKEY (2), SNDMENU (1), VSYNC (1); used by STARTUP (8), GAME (2), SNDMENU (2), BALLMOVE (1), HISCORE (1), RPMENU (1), RPSOUND (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Call stubs linked into the C code's _TEXT, just before the C library:
; near entries to the far segments 102Ch and 1036h, far entries to two
; near keyboard routines (for the far segment 102Ch), and C-callable near
; wrappers that load register arguments from the stack for the far routines
; of segment 0AB9h.
; Offers: _sound_menu, _key_test_far, _kbd_flush_far, _text_char_w, _text_widest_char, _text_colors_set,
;   _font_set, _text_x_get, _text_y_get, _text_reset, _text_putc, _text_print, _text_page_set,
;   _text_window_set, _text_goto, _text_line_h_set, _text_str_w, _vsync_wait.
; Needs: _sound_menu_far, _vsync_wait_far, _text_char_w_far, _text_widest_char_far, _text_colors_set_far,
;   _font_set_far, _text_x_get_far, _text_y_get_far, _text_reset_far, _text_putc_far, _text_print_far,
;   _text_page_set_far, _text_window_set_far, _text_goto_far, _text_line_h_set_far, _text_str_w_far,
;   _key_test, _kbd_flush.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_sound_menu_far:far		; 102C:0000 text-mode title and menu
		extrn	_vsync_wait_far:far		; 1036:0000
		extrn	_text_char_w_far:far		; 0AB9:12B0
		extrn	_text_widest_char_far:far		; 0AB9:12D5
		extrn	_text_colors_set_far:far		; 0AB9:1311
		extrn	_font_set_far:far		; 0AB9:132B
		extrn	_text_x_get_far:far		; 0AB9:1355
		extrn	_text_y_get_far:far		; 0AB9:1368
		extrn	_text_reset_far:far		; 0AB9:137B
		extrn	_text_putc_far:far		; 0AB9:13BC
		extrn	_text_print_far:far		; 0AB9:13EC
		extrn	_text_page_set_far:far		; 0AB9:1409
		extrn	_text_window_set_far:far		; 0AB9:1422
		extrn	_text_goto_far:far		; 0AB9:1441
		extrn	_text_line_h_set_far:far		; 0AB9:1458
		extrn	_text_str_w_far:far		; 0AB9:146B

		.data

		.code
		extrn	_key_test:near		; AL = scan code; ZF clear when that key is down
		extrn	_kbd_flush:near

; Near entry to the far start-up screen at 102C:0000.
		public	_sound_menu
_sound_menu	proc	near
		call	_sound_menu_far
		ret
_sound_menu	endp

; Far entries to the near keyboard routines, for the far segment 102Ch.
		public	_key_test_far
_key_test_far	proc	far
		call	_key_test
		ret
_key_test_far	endp

		public	_kbd_flush_far
_kbd_flush_far	proc	far
		call	_kbd_flush
		ret
_kbd_flush_far	endp

; C-callable wrappers for segment 0AB9h: the arguments go in registers
; (a byte in AL, a word in AX or BX, a long in DX:AX).
		public	_text_char_w
; stack arguments of _text_char_w
a_ch	=	4	; character
_text_char_w	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+a_ch]
		pop	bp
		call	_text_char_w_far
		ret
_text_char_w	endp

		public	_text_widest_char
_text_widest_char	proc	near
		call	_text_widest_char_far
		ret
_text_widest_char	endp

		public	_text_colors_set
; stack arguments of _text_colors_set
a_fg	=	4	; foreground colour
a_bg	=	6	; background colour
_text_colors_set	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_fg]
		mov	dx,[bp+a_bg]
		pop	bp
		call	_text_colors_set_far
		ret
_text_colors_set	endp

		public	_font_set
; stack arguments of _font_set
a_font	=	4	; far pointer to the font
_font_set	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_font+2]
		mov	ax,[bp+a_font]
		pop	bp
		call	_font_set_far
		ret
_font_set	endp

		public	_text_x_get
_text_x_get	proc	near
		call	_text_x_get_far
		ret
_text_x_get	endp

		public	_text_y_get
_text_y_get	proc	near
		call	_text_y_get_far
		ret
_text_y_get	endp

		public	_text_reset
_text_reset	proc	near
		call	_text_reset_far
		ret
_text_reset	endp

		public	_text_putc
; stack arguments of _text_putc
a_ch	=	4	; character
_text_putc	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+a_ch]
		pop	bp
		call	_text_putc_far
		ret
_text_putc	endp

		public	_text_print
; stack arguments of _text_print
a_str	=	4	; far pointer to a zero-terminated string
_text_print	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_str+2]
		mov	ax,[bp+a_str]
		pop	bp
		call	_text_print_far
		ret
_text_print	endp

		public	_text_page_set
; stack arguments of _text_page_set
a_page	=	4	; page number, 0 or 1
_text_page_set	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+a_page]
		pop	bp
		call	_text_page_set_far
		ret
_text_page_set	endp

		public	_text_window_set
; stack arguments of _text_window_set
a_left	=	4
a_top	=	6
a_right	=	8
a_bottom	=	0Ah
_text_window_set	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_left]
		mov	bx,[bp+a_top]
		mov	cx,[bp+a_right]
		mov	dx,[bp+a_bottom]
		pop	bp
		call	_text_window_set_far
		ret
_text_window_set	endp

		public	_text_goto
; stack arguments of _text_goto
a_x	=	4
a_y	=	6
_text_goto	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_x]
		mov	dx,[bp+a_y]
		pop	bp
		call	_text_goto_far
		ret
_text_goto	endp

		public	_text_line_h_set
; stack arguments of _text_line_h_set
a_h	=	4	; line height
_text_line_h_set	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+a_h]
		pop	bp
		call	_text_line_h_set_far
		ret
_text_line_h_set	endp

		public	_text_str_w
; stack arguments of _text_str_w
a_str	=	4	; far pointer to a zero-terminated string
_text_str_w	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_str+2]
		mov	ax,[bp+a_str]
		pop	bp
		call	_text_str_w_far
		ret
_text_str_w	endp

; Near entry to the far routine at 1036:0000.
		public	_vsync_wait
_vsync_wait	proc	near
		call	_vsync_wait_far
		ret
_vsync_wait	endp

		end
