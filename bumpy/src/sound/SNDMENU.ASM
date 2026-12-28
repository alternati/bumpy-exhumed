; /* target: SNDMENU */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 102Ch).
; Neighbours: uses FARSTUBS (2); used by BALLMOVE (1), BOARDFX (1), FARSTUBS (1), GAME (1), MONSTER (1), PATHSTEP (1), RPMENU (1), SFX (1), STEPS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Start-up video setup: the whole far code segment at paragraph 102Ch.
; Sets 80x25 text mode, prints a title and the menu lines whose flags are set,
; then waits for one of F5..F8 (scan codes 3Fh..42h) and stores the choice.
; Offers: _sound_menu_title_str, _sound_menu_dev_strs, _sound_dev, _sound_menu_dev_shown, _sound_menu_far.
; Needs: _key_test_far, _kbd_flush_far.
; named constants (each proved by the code that uses it)
BIOS_SET_CURSOR 	equ	2h	; int 10h function in ah: cursor to row dh, column dl of page bh, before each printed line.
DOS_PRINT_STRING	equ	9h	; int 21h function in ah: prints the $-terminated string at ds:dx (the title and menu lines).
INT_VIDEO       	equ	10h	; BIOS video interrupt: sets the text mode and the cursor position.
INT_DOS         	equ	21h	; DOS services interrupt, called with ah = 25h/35h (vectors) or 09h (print string).
MENU_LINE_SIZE  	equ	11h	; Distance between the four $-terminated menu strings of _sound_menu_dev_strs (16 characters and the $).
SCAN_F5         	equ	3Fh	; Scan code given to key_test_far; when down the choice is NO SOUND, the < F5 > line.
SCAN_F6         	equ	40h	; Scan code given to key_test_far; when down the choice is PC BASE, the < F6 > line.
SCAN_F7         	equ	41h	; Scan code given to key_test_far; when down the choice is ADLIB, the < F7 > line.
SCAN_F8         	equ	42h	; Scan code given to key_test_far; when down the choice is MT32, the < F8 > line.
SND_SPEAKER     	equ	0h	; Device word value for the PC speaker: the dispatchers call the spk_ handlers on it; the menu stores it for F6 PC BASE.
SND_ADLIB       	equ	1h	; Device word value (and detect mask bit) for the AdLib: the dispatchers call the adlib_ handlers on it; F7 ADLIB in the menu.
SND_MT32        	equ	4h	; Device word value (and detect mask bit) for the MPU-401: the dispatchers call the mpu_ handlers on it; F8 MT32 in the menu.
SND_NONE        	equ	8000h	; Device word value for no music: music_play returns 0 without playing when music_dev_copy has it; F5 NO SOUND in the menu.

		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_sound_menu_title_str, _sound_menu_dev_strs, _sound_dev, _sound_menu_dev_shown
_sound_menu_title_str		db	'BUMPY (C) LORICIEL 1992$'	; title line
_sound_menu_dev_strs		db	'< F5 >: NO SOUND$'		; four menu lines, 11h bytes apart
		db	'< F6 >: PC BASE $'
		db	'< F7 >: ADLIB   $'
		db	'< F8 >: MT32    $'
_sound_dev		dw	0				; the choice: 8000h, 0, 1 or 4
_sound_menu_dev_shown		db	1,1,1,1				; four flags: 1 = show that menu line
_DATA		ends

		extrn	_key_test_far:far		; AL = scan code; ZF clear when that key is down
		extrn	_kbd_flush_far:far

S102C_TEXT	segment para public 'CODE'
		assume	cs:S102C_TEXT, ds:DGROUP

		public	_sound_menu_far
_sound_menu_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,2			; 80x25 text mode
		int	INT_VIDEO
		mov	si,offset DGROUP:_sound_menu_title_str
		xor	bh,bh			; cursor to row 1, column 1
		mov	dx,101h
		mov	ah,BIOS_SET_CURSOR
		int	INT_VIDEO
		mov	ah,DOS_PRINT_STRING			; print the title
		mov	dx,si
		int	INT_DOS
		mov	si,offset DGROUP:_sound_menu_dev_strs
		mov	di,offset DGROUP:_sound_menu_dev_shown
		mov	bh,0
		mov	cx,4
		mov	dx,0A21h		; first line at row 10, column 33
next_line:	cmp	byte ptr [di],1
		jne	short skip_line
		mov	ah,BIOS_SET_CURSOR
		int	INT_VIDEO
		push	dx
		mov	ah,DOS_PRINT_STRING
		mov	dx,si
		int	INT_DOS
		pop	dx
		inc	dh			; shown lines go on consecutive rows
skip_line:	add	si,MENU_LINE_SIZE
		inc	di
		loop	next_line

wait_key:	mov	al,SCAN_F5			; F5
		call	_key_test_far
		jnz	short is_f5
		mov	al,SCAN_F6			; F6
		call	_key_test_far
		jnz	short is_f6
		mov	al,SCAN_F7			; F7
		call	_key_test_far
		jnz	short is_f7
		mov	al,SCAN_F8			; F8
		call	_key_test_far
		jnz	short is_f8
		jmp	wait_key

is_f5:		mov	_sound_dev,SND_NONE
		jmp	short done
is_f6:		mov	_sound_dev,SND_SPEAKER
		jmp	short done
is_f7:		mov	_sound_dev,SND_ADLIB
		jmp	short done
is_f8:		mov	_sound_dev,SND_MT32
		jmp	short done
		call	_kbd_flush_far		; never reached

done:		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sound_menu_far	endp

S102C_TEXT	ends
		end
