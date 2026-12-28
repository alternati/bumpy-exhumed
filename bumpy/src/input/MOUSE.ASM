; /* target: MOUSE */
; /* opts: /ml */
; Boundary: start PROVED (after the zeros that end MUSIC); its end at _farptr_add is CHOSEN by us.
; Neighbours: uses nothing; used by STARTUP (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; MOUSE.ASM: the mouse, through the driver's int 33h. Linked into the C code's _TEXT.
; Offers: _mouse_init (reset, park at (0,0), confine to 640x200), _mouse_set_x/_y, _mouse_get_x/_y,
; _mouse_buttons, and the byte _mouse_present. Needs: nothing but the driver.
; named constants (each proved by the code that uses it)
INT_MOUSE        	equ	33h	; the mouse driver interrupt, called with AX = function
MOUSE_RESET      	equ	0h	; AX for int 33h: reset the driver; AL of the answer is kept in _mouse_present
MOUSE_BUTTON_MASK	equ	3h	; keeps bits 0 and 1 of BX after the status call: the left and right buttons
MOUSE_GET_STATUS 	equ	3h	; AX for int 33h: read position and buttons (BX buttons, CX x, DX y are used after it)
MOUSE_SET_POS    	equ	4h	; AX for int 33h: set the pointer position to CX, DX
MOUSE_SET_X_RANGE	equ	7h	; AX for int 33h: set the horizontal range CX..DX
MOUSE_SET_Y_RANGE	equ	8h	; AX for int 33h: set the vertical range CX..DX
MOUSE_Y_MAX      	equ	0C8h	; upper limit in DX of the vertical range given to the driver
MOUSE_X_MAX      	equ	280h	; upper limit in DX of the horizontal range given to the driver

		JUMPS
		LOCALS
		.model	compact

		.data
		public	_mouse_present
_mouse_present		db	0		; nonzero when a mouse driver is present (al of int 33h fn 0)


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
		mov	ax,MOUSE_RESET			; reset driver
		int	INT_MOUSE
		mov	_mouse_present,al
		xor	ax,0FFFFh
		push	ax
		mov	ax,MOUSE_SET_POS			; set pointer position
		mov	cx,0
		mov	dx,cx
		int	INT_MOUSE
		mov	ax,MOUSE_SET_X_RANGE			; horizontal range
		mov	cx,0
		mov	dx,MOUSE_X_MAX
		int	INT_MOUSE
		mov	ax,MOUSE_SET_Y_RANGE			; vertical range
		mov	cx,0
		mov	dx,MOUSE_Y_MAX
		int	INT_MOUSE
		pop	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_mouse_init	endp

; Move the pointer's x to 2*arg (keeping y).
		public	_mouse_set_x
; stack arguments of _mouse_set_x
a_x	=	4	; half the new x
_mouse_set_x	proc	near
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
		mov	al,_mouse_present
		test	al,0FFh
		je	short @@done
		mov	ax,MOUSE_GET_STATUS			; read position and buttons
		int	INT_MOUSE
		mov	cx,[bp+a_x]
		shl	cx,1
		mov	ax,MOUSE_SET_POS			; set pointer position
		int	INT_MOUSE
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
_mouse_set_x	endp

; Move the pointer's y to arg (keeping x).
		public	_mouse_set_y
; stack arguments of _mouse_set_y
a_y	=	4	; the new y
_mouse_set_y	proc	near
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
		mov	al,_mouse_present
		test	al,0FFh
		je	short @@done
		mov	ax,MOUSE_GET_STATUS
		int	INT_MOUSE
		mov	dx,[bp+a_y]
		mov	ax,MOUSE_SET_POS
		int	INT_MOUSE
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
_mouse_set_y	endp

; Pointer x / 2. With no mouse AL is 0 and AH is left as it was (also below).
		public	_mouse_get_x
_mouse_get_x	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_mouse_present
		test	al,0FFh
		je	short @@done
		mov	ax,MOUSE_GET_STATUS
		int	INT_MOUSE
		sar	cx,1
		mov	ax,cx
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_mouse_get_x	endp

; Pointer y.
		public	_mouse_get_y
_mouse_get_y	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_mouse_present
		test	al,0FFh
		je	short @@done
		mov	ax,MOUSE_GET_STATUS
		int	INT_MOUSE
		mov	ax,dx
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_mouse_get_y	endp

; Left and right button state (bits 0 and 1).
		public	_mouse_buttons
_mouse_buttons	proc	near
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	al,_mouse_present
		test	al,0FFh
		je	short @@done
		mov	ax,MOUSE_GET_STATUS
		int	INT_MOUSE
		mov	ax,bx
		and	ax,MOUSE_BUTTON_MASK
@@done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_mouse_buttons	endp

		end
