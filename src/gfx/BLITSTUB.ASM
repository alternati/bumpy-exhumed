; /* target: BLITSTUB */
; /* opts: /ml */
; Boundary: start PROVED (the pad byte at 93B7h); its end before _snd_io_delay is CHOSEN by us.
; Neighbours: uses SPRITES (9), GFXBLTPM (1), GFXBLTPP (1); used by STARTUP (5), GAME (4), BALLMOVE (2), HISCORE (2), GFXSETUP (1), STEPS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; BLITSTUB.ASM: C-callable near stubs, in _TEXT, for the far entries of the page blits (GFXBLTPM,
; GFXBLTPP) and of SPRITES.ASM (segment 0CECh).
; Offers: _blit_page_to_mem, _blit_page_to_page, _sprite_bank_fixup, _blit_desc_draw, _rect_show,
; _sprite_list_draw, _clip_rect_set, _draw_page_set, _sprite_list_prep, _flip_table_init, _sprite_draw.
; Needs: the far entries named below. No data.
; Split from SPEAKER.ASM: the stubs came before the speaker driver, which starts at an even
; address, and own no data, so the link is the same; whether the original kept them in one file is not known.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_blit_page_to_mem_far:far
		extrn	_blit_page_to_page_far:far
		extrn	_sprite_bank_fixup_far:far
		extrn	_blit_desc_draw_far:far
		extrn	_rect_show_far:far
		extrn	_sprite_list_draw_far:far
		extrn	_clip_rect_set_far:far
		extrn	_draw_page_set_far:far
		extrn	_sprite_list_prep_far:far
		extrn	_flip_table_init_far:far
		extrn	_sprite_draw_far:far

		.code

; Wrappers for the far entries of GFXRECT and SPRITES: a far pointer argument goes in dx:ax;
; those that only set up bp leave the C arguments for the far routine to read at [bp+4].
; blit_page_to_mem(far ptr): dx:ax = the pointer, calls _blit_page_to_mem_far.
		public	_blit_page_to_mem
; stack arguments of _blit_page_to_mem
a_req	=	4	; far pointer to the blit request block
_blit_page_to_mem	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_req+2]
		mov	ax,[bp+a_req]
		pop	bp
		call	_blit_page_to_mem_far
		ret
_blit_page_to_mem	endp

; blit_page_to_page(far ptr): dx:ax = the pointer, calls _blit_page_to_page_far.
		public	_blit_page_to_page
; stack arguments of _blit_page_to_page
a_req	=	4	; far pointer to the blit request block
_blit_page_to_page	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_req+2]
		mov	ax,[bp+a_req]
		pop	bp
		call	_blit_page_to_page_far
		ret
_blit_page_to_page	endp

; sprite_bank_fixup(far ptr bank): SPRITES's _sprite_bank_fixup_far reads the pointer at [bp+4].
		public	_sprite_bank_fixup
_sprite_bank_fixup	proc	near
		push	bp
		mov	bp,sp
		call	_sprite_bank_fixup_far
		pop	bp
		ret
_sprite_bank_fixup	endp

; blit_desc_draw(far ptr desc): SPRITES's _blit_desc_draw_far with dx:ax = the blit descriptor.
		public	_blit_desc_draw
; stack arguments of _blit_desc_draw
a_desc	=	4	; far pointer to the blit descriptor
_blit_desc_draw	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_desc+2]
		mov	ax,[bp+a_desc]
		pop	bp
		call	_blit_desc_draw_far
		ret
_blit_desc_draw	endp

; rect_show(four words): SPRITES's _rect_show_far reads them at [bp+4..0Ah]; its EGA/VGA handler is a bare retn.
		public	_rect_show
_rect_show	proc	near
		push	bp
		mov	bp,sp
		call	_rect_show_far
		pop	bp
		ret
_rect_show	endp

; sprite_list_draw(far ptr list): SPRITES's _sprite_list_draw_far reads the list pointer at [bp+4].
		public	_sprite_list_draw
_sprite_list_draw	proc	near
		push	bp
		mov	bp,sp
		call	_sprite_list_draw_far
		pop	bp
		ret
_sprite_list_draw	endp

; clip_rect_set(left, top, right, bottom): SPRITES's _clip_rect_set_far reads the four words at [bp+4..0Ah].
		public	_clip_rect_set
_clip_rect_set	proc	near
		push	bp
		mov	bp,sp
		call	_clip_rect_set_far
		pop	bp
		ret
_clip_rect_set	endp

; draw_page_set(n): SPRITES's _draw_page_set_far reads the page index at [bp+4].
		public	_draw_page_set
_draw_page_set	proc	near
		push	bp
		mov	bp,sp
		call	_draw_page_set_far
		pop	bp
		ret
_draw_page_set	endp

; sprite_list_prep(far ptr list): SPRITES's _sprite_list_prep_far reads the list pointer at [bp+4].
		public	_sprite_list_prep
_sprite_list_prep	proc	near
		push	bp
		mov	bp,sp
		call	_sprite_list_prep_far
		pop	bp
		ret
_sprite_list_prep	endp

; flip_table_init(): SPRITES's _flip_table_init_far, no arguments.
		public	_flip_table_init
_flip_table_init	proc	near
		call	_flip_table_init_far
		ret
_flip_table_init	endp

; sprite_draw(far ptr sprite): SPRITES's _sprite_draw_far reads the pointer at [bp+4].
		public	_sprite_draw
_sprite_draw	proc	near
		push	bp
		mov	bp,sp
		call	_sprite_draw_far
		pop	bp
		ret
_sprite_draw	endp

		end
