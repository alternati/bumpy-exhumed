; /* target: A927C */
; /* opts: /ml */
; Mouse driver calls (int 33h) and C-callable wrappers for the far routines
; of segments 0CDAh and 0CE5h. Linked into the C code's _TEXT.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_farptr_add_far:far
		extrn	_farptr_sub_far:far
		extrn	_farptr_norm_far:far
		extrn	_sub_1CE50:far
		extrn	_sub_1CE6F:far

		.data
		public	_g_5674
_g_5674		db	0		; nonzero when a mouse driver is present (al of int 33h fn 0)


		.code

; Reset the mouse driver, remember whether one is present, park the pointer
; at (0,0) and confine it to 640x200. Returns 0 with a mouse, -1 without.
		public	_mouse_init
_mouse_init	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,0			; reset driver
		int	33h
		mov	_g_5674,al
		xor	ax,0FFFFh
		push	ax
		mov	ax,4			; set pointer position
		mov	cx,0
		mov	dx,cx
		int	33h
		mov	ax,7			; horizontal range
		mov	cx,0
		mov	dx,640
		int	33h
		mov	ax,8			; vertical range
		mov	cx,0
		mov	dx,200
		int	33h
		pop	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_mouse_init	endp

; Move the pointer's x to 2*arg (keeping y).
		public	_sub_192B4
_sub_192B4	proc	near
		push	bp
		mov	bp,sp
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		mov	al,_g_5674
		test	al,0FFh
		je	short @@done
		mov	ax,3			; read position and buttons
		int	33h
		mov	cx,[bp+4]
		shl	cx,1
		mov	ax,4			; set pointer position
		int	33h
@@done:		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		pop	bp
		ret
_sub_192B4	endp

; Move the pointer's y to arg (keeping x).
		public	_sub_192E1
_sub_192E1	proc	near
		push	bp
		mov	bp,sp
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		mov	al,_g_5674
		test	al,0FFh
		je	short @@done
		mov	ax,3
		int	33h
		mov	dx,[bp+4]
		mov	ax,4
		int	33h
@@done:		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		pop	bp
		ret
_sub_192E1	endp

; Pointer x / 2. With no mouse AL is 0 and AH is left as it was (also below).
		public	_sub_1930C
_sub_1930C	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_g_5674
		test	al,0FFh
		je	short @@done
		mov	ax,3
		int	33h
		sar	cx,1
		mov	ax,cx
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1930C	endp

; Pointer y.
		public	_sub_19327
_sub_19327	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_g_5674
		test	al,0FFh
		je	short @@done
		mov	ax,3
		int	33h
		mov	ax,dx
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_19327	endp

; Left and right button state (bits 0 and 1).
		public	_sub_19340
_sub_19340	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_g_5674
		test	al,0FFh
		je	short @@done
		mov	ax,3
		int	33h
		mov	ax,bx
		and	ax,3
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_19340	endp

; C wrappers: far pointer argument into ES:DI, a long into BX:AX.
		public	_farptr_add
_farptr_add	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		mov	bx,[bp+10]
		mov	ax,[bp+8]
		call	_farptr_add_far
		pop	di
		pop	bp
		ret
_farptr_add	endp

		public	_farptr_sub
_farptr_sub	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		mov	bx,[bp+10]
		mov	ax,[bp+8]
		call	_farptr_sub_far
		pop	di
		pop	bp
		ret
_farptr_sub	endp

		public	_farptr_norm
_farptr_norm	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		call	_farptr_norm_far
		pop	di
		pop	bp
		ret
_farptr_norm	endp

; Pass the int argument in AX.
		public	_rnd_seed
_rnd_seed	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1CE50
		ret
_rnd_seed	endp

		public	_rnd_word
_rnd_word	proc	near
		call	_sub_1CE6F
		ret
_rnd_word	endp

		end
