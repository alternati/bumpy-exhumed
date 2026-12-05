; /* target: S102C */
; /* opts: /ml */
; Start-up video setup: the whole far code segment at paragraph 102Ch.
; Sets 80x25 text mode, prints a title and the menu lines whose flags are set,
; then waits for one of F5..F8 (scan codes 3Fh..42h) and stores the choice.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_g_6840, _g_6858, _g_689C, _g_689E
_g_6840		db	'BUMPY (C) LORICIEL 1992$'	; title line
_g_6858		db	'< F5 >: NO SOUND$'		; four menu lines, 11h bytes apart
		db	'< F6 >: PC BASE $'
		db	'< F7 >: ADLIB   $'
		db	'< F8 >: MT32    $'
_g_689C		dw	0				; the choice: 8000h, 0, 1 or 4
_g_689E		db	1,1,1,1				; four flags: 1 = show that menu line
_DATA		ends

		extrn	_key_test_far:far		; AL = scan code; ZF clear when that key is down
		extrn	_kbd_flush_far:far

S102C_TEXT	segment para public 'CODE'
		assume	cs:S102C_TEXT, ds:DGROUP

		public	_sub_202C0
_sub_202C0	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,2			; 80x25 text mode
		int	10h
		mov	si,offset DGROUP:_g_6840
		xor	bh,bh			; cursor to row 1, column 1
		mov	dx,101h
		mov	ah,2
		int	10h
		mov	ah,9			; print the title
		mov	dx,si
		int	21h
		mov	si,offset DGROUP:_g_6858
		mov	di,offset DGROUP:_g_689E
		mov	bh,0
		mov	cx,4
		mov	dx,0A21h		; first line at row 10, column 33
next_line:	cmp	byte ptr [di],1
		jne	short skip_line
		mov	ah,2
		int	10h
		push	dx
		mov	ah,9
		mov	dx,si
		int	21h
		pop	dx
		inc	dh			; shown lines go on consecutive rows
skip_line:	add	si,11h
		inc	di
		loop	next_line

wait_key:	mov	al,3Fh			; F5
		call	_key_test_far
		jnz	short is_f5
		mov	al,40h			; F6
		call	_key_test_far
		jnz	short is_f6
		mov	al,41h			; F7
		call	_key_test_far
		jnz	short is_f7
		mov	al,42h			; F8
		call	_key_test_far
		jnz	short is_f8
		jmp	wait_key

is_f5:		mov	_g_689C,8000h
		jmp	short done
is_f6:		mov	_g_689C,0
		jmp	short done
is_f7:		mov	_g_689C,1
		jmp	short done
is_f8:		mov	_g_689C,4
		jmp	short done
		call	_kbd_flush_far		; never reached

done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_202C0	endp

S102C_TEXT	ends
		end
