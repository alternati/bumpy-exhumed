; /* target: JOYKEY */
; /* opts: /ml */
; Boundary: PROVED by the bytes: pad bytes before it (7531h) and after it (7B49h).
; Neighbours: uses nothing; used by STARTUP (4), BALLMOVE (2), FARSTUBS (2), GAME (2), GFXSTUBS (2), HISCORE (1), RPMENU (1), STEPS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Joystick and keyboard driver: logical joystick tables (DefJoy/TstJoy, French
; error messages), game-port reading timed with PIT channel 0, and an int 9
; keyboard handler that keeps a key-down table and calls a hook.
; Linked into the C code's _TEXT. DS is loaded with DGROUP by hand throughout.
; Offers: _joy_init, _joy_define, _joy_def_set, _joy_test, _joy_status, _joy_stick_bits, _joy_calibrate,
;   _joy_read_pos, _joy_port_read, _kb_install, _kb_remove, _key_down, _key_test, _key_wait_down,
;   _dos_getch, _kbd_flush, _kb_hook_set.
; Needs: nothing from other modules.
; named constants (each proved by the code that uses it)
BIOS_KBD_HEAD     	equ	1Ah	; BIOS data offset of the keyboard buffer head pointer (the tail follows at +2)
BIOS_KBD_BUF_START	equ	80h	; BIOS data offset of the keyboard buffer start pointer (the end pointer follows); the flush sets head and tail to it
DOS_GETCH_RAW     	equ	7h	; AH for int 21h: read a character without echo or break check, used to drain the input
DOS_GETCH         	equ	8h	; AH for int 21h: read a character without echo (_dos_getch)
DOS_PRINT_STRING  	equ	9h	; AH for int 21h: print the '$'-terminated string at DS:DX
DOS_KBD_STATUS    	equ	0Bh	; AH for int 21h: check standard input status; AL is non-zero when a character waits
DOS_SET_VECTOR    	equ	25h	; AH for int 21h: set interrupt vector AL to DS:DX (kb_int9, then the saved vector)
DOS_GET_VECTOR    	equ	35h	; AH for int 21h: get interrupt vector AL into ES:BX (saved as old_int9)
INT_KEYBOARD      	equ	9h	; interrupt number in AL for the get/set vector calls: IRQ 1, the keyboard handler kb_int9 replaces
INT_DOS           	equ	21h	; the DOS function interrupt, called with AH = function
JOY_UP            	equ	1h	; joystick result bit set when the Y reading is below its low limit
JOY_DOWN          	equ	2h	; joystick result bit set when the Y reading is at or above its high limit
JOY_LEFT          	equ	4h	; joystick result bit set when the X reading is below its low limit
JOY_RIGHT         	equ	8h	; joystick result bit set when the X reading is at or above its high limit
JOY_BUTTON1       	equ	10h	; joystick result bit set when the first button bit of the game port is low
JOY_BUTTON2       	equ	20h	; joystick result bit set when the second button bit of the game port is low
JOY_READ_FAIL     	equ	0FFFFh	; value _joy_port_read returns in AX at joy_fail; the caller then reports no bits
JOYDEF_KEY_GROUP  	equ	0FDh	; logical joystick definition: bytes below this are stick numbers or scan codes; FDh ends a key group and starts the next (result bits, then scan codes)
JOYDEF_KEYS_MARK  	equ	0FEh	; logical joystick definition: marker that opens the key groups after the stick numbers and closes them (the saved DS is popped)
JOYDEF_END        	equ	0FFh	; logical joystick definition: marker ending the definition
JOYPORT_A_AXES    	equ	3h	; game port bits 0-1: the X and Y axis one-shots of joystick 0, tested by the probe
JOYPORT_B_AXES    	equ	0Ch	; game port bits 2-3: the X and Y axis one-shots of joystick 1, tested by the probe
JOYPORT_A_BTN1    	equ	10h	; game port bit 4: joystick 0 button 1 (inverted, gives result bit 10h)
JOYPORT_A_BTN2    	equ	20h	; game port bit 5: joystick 0 button 2 (inverted, gives result bit 20h)
JOYPORT_B_BTN1    	equ	40h	; game port bit 6: joystick 1 button 1 (inverted, gives result bit 10h)
JOYPORT_B_BTN2    	equ	80h	; game port bit 7: joystick 1 button 2 (inverted, gives result bit 20h)
KBD_CTRL_ACK      	equ	80h	; bit 7 of port 61h: pulsed high to acknowledge the keyboard
PIC_EOI           	equ	20h	; end-of-interrupt command written to the interrupt controller before iret
PORT_PIC_CMD      	equ	20h	; command port of the master interrupt controller: receives the EOI
PORT_PIT_CH0      	equ	40h	; timer channel 0 counter port, read twice (low byte, high byte) to time the joystick axes
PORT_PIT_MODE     	equ	43h	; timer mode/command port: the counter latch command is written to it
PORT_KBD_DATA     	equ	60h	; keyboard data port: the int 9 handler reads the scan code from it
PORT_KBD_CTRL     	equ	61h	; keyboard control port (PPI port B): read, written with bit 7 set, then restored
PORT_JOYSTICK     	equ	201h	; game port: written to fire the axis one-shots, read for axis bits 0-3 and button bits 4-7
SCAN_CODE_MASK    	equ	7Fh	; keeps the key number of a scan code (drops the release bit) before indexing keytab
SCAN_RELEASE      	equ	80h	; bit 7 of the scan code: set on release, when the handler stores 0 in keytab
SCAN_OVERRUN      	equ	0FFh	; scan code FFh (keyboard overrun): acknowledged by the handler instead of being stored
SEG_BIOS_DATA     	equ	40h	; segment of the BIOS data area, loaded into DS to reach the keyboard buffer pointers

		JUMPS
		LOCALS
		.model	compact

		.data
joy_defs	dd	16 dup(0)	; far pointers to the logical joystick definitions
calib_count	dw	0		; PIT ticks counted while reading the port
joy0_buttons	db	0		; last direction/button bits of joystick 0
joy1_buttons	db	0		; and of joystick 1
joy0_lim	db	4 dup(0)	; joystick 0 limits: Y low, X low, Y high, X high (see _joy_calibrate)
joy1_lim	db	4 dup(0)	; joystick 1 limits: Y low, X low, Y high, X high
old_int9_off	dw	0		; previous int 9 vector
old_int9_seg	dw	0
keytab_ptr	dw	offset DGROUP:_keytab
		public	_keytab		; for the replay builds' start-up menus (src/replay/RPMENU.C)
_keytab		db	128 dup(0)	; nonzero while the key (scan code) is down
kb_installed	dw	0		; nonzero while our int 9 handler is installed
joy_tx		dw	0		; port timing of the X axis (BH: port bit 0, or 2 for stick B)
joy_ty		dw	0		; port timing of the Y axis (BL: port bit 1, or 3 for stick B)
joy0_mode	db	0	; 1 = joystick 0 present, 0 = absent (probed again at the next read), FFh = bad reading at calibration (never read)
joy1_mode	db	0

		.code

; Clear the logical joystick table and calibrate both joysticks.
		public	_joy_init
_joy_init	proc	near
		pushf
		push	ax
		push	bx
		push	cx
		push	dx
		push	si
		push	di
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		cld
		mov	di,offset DGROUP:joy_defs
		mov	cx,32
		xor	ax,ax
		rep	stosw
		mov	ax,0
		call	_joy_calibrate
		mov	ax,1
		call	_joy_calibrate
		pop	es
		pop	ds
		pop	di
		pop	si
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		popf
		ret
_joy_init	endp

; DefJoy(int n, void far *def): C entry of _joy_def_set.
		public	_joy_define
; stack arguments of _joy_define
a_n	=	4	; logical joystick number
a_def	=	6	; far pointer to its definition
_joy_define	proc	near
		push	bp
		mov	bp,sp
		push	ds
		push	es
		push	si
		push	di
		mov	ax,[bp+a_n]
		xor	ah,ah
		les	si,[bp+a_def]
		call	_joy_def_set
		pop	di
		pop	si
		pop	es
		pop	ds
		pop	bp
		ret
_joy_define	endp

; DefJoy: store ES:SI as logical joystick AL (0-15).
		public	_joy_def_set
_joy_def_set	proc	near
		push	ds
		mov	dx,DGROUP
		mov	ds,dx
		cmp	al,16
		jb	short @@ok
		mov	dx,offset msg_defjoy_range
		jmp	fatal
@@ok:		add	ax,ax
		add	ax,ax
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,offset DGROUP:joy_defs
		add	bx,ax
		mov	[bx],si
		mov	ax,es
		mov	[bx+2],ax
		pop	ds
		ret
_joy_def_set	endp

; TstJoy(int n): test logical joystick n. Its definition is a list of
; physical tests (bytes below FDh, see _joy_stick_bits) and key lists; returns
; the OR of the matching bits (1 up, 2 down, 4 left, 8 right, 10h/20h fire, as
; joy0_def in ANIMSLOT.ASM pairs them with the arrow keys).
		public	_joy_test
; stack arguments of _joy_test
a_n	=	4	; logical joystick number
_joy_test	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_n]
		pop	bp
		push	ds
		push	es
		push	si
		push	di
		mov	dx,DGROUP
		mov	ds,dx
		xor	ah,ah
		cmp	ax,16
		jb	short @@ok
		mov	dx,offset msg_tstjoy_range
		jmp	fatal			; forward, unpadded short + nop
@@ok:		add	ax,ax
		add	ax,ax
		mov	bx,offset DGROUP:joy_defs
		add	bx,ax
		les	si,[bx]
		mov	ax,es
		or	ax,si
		jnz	short @@defined
		mov	dx,offset msg_tstjoy_undef
		jmp	short fatal
@@defined:	mov	dx,0
@@next:		mov	al,es:[si]
		inc	si
		cmp	al,JOYDEF_KEY_GROUP
		jae	short @@special
		push	dx
		push	si
		call	_joy_stick_bits
		pop	si
		pop	dx
		or	dl,ch
		jmp	@@next
@@special:	cmp	al,JOYDEF_END
		je	short @@done
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,keytab_ptr
@@keys:		mov	al,es:[si]
		inc	si
		cmp	al,JOYDEF_KEY_GROUP
		jae	short @@endkeys
		mov	dh,al
@@key:		mov	al,es:[si]
		inc	si
		cmp	al,JOYDEF_KEY_GROUP
		jae	short @@endkeys
		and	al,SCAN_CODE_MASK
		xlat
		and	al,al
		jz	@@key
		or	dl,dh
		jmp	@@key
@@endkeys:	cmp	al,JOYDEF_KEYS_MARK
		je	short @@popds
		cmp	al,JOYDEF_END
		jne	@@keys
		jmp	short @@done
@@popds:	pop	ds
@@done:		pop	di
		pop	si
		pop	es
		pop	ds
		mov	al,dl
		xor	ah,ah
		ret

; Print the '$'-terminated message at CS:DX and hang.
fatal:		mov	ax,cs
		mov	ds,ax
		mov	ah,DOS_PRINT_STRING
		int	INT_DOS
		jmp	$

msg_tstjoy_undef db	"Erreur dans TstJoy: utilisation d'un joystick logique non defini.$"
msg_defjoy_range db	"Erreur dans DefJoy: tentative d'initialisation d'un joystick logique hors limite.$"
msg_tstjoy_range db	"Erreur dans TstJoy: tentative d'utilisation d'un joystick logique hors limite.$"
_joy_test	endp

; Returns the mode byte of joystick (arg & 1). AH is zeroed before the sign test, so the
; test is dead (original's): FFh comes back as 255, not 0.
		public	_joy_status
; stack arguments of _joy_status
a_n	=	4	; joystick number
_joy_status	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_n]
		pop	bp
		push	ds
		push	bx
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,offset DGROUP:joy0_mode
		and	al,1
		jz	short @@got
		mov	bx,offset DGROUP:joy1_mode
@@got:		mov	al,[bx]
		xor	ah,ah
		and	ax,ax
		jns	short @@ret
		xor	ax,ax
@@ret:		pop	bx
		pop	ds
		ret
_joy_status	endp

; Read joystick AL & 1; return in CH its direction bits (1 up, 2 down from the
; Y axis in AL; 4 left, 8 right from the X axis in AH) and buttons (10h = button 1,
; 20h = button 2, port bits 4/5 or 6/7), also kept in joyN_buttons. The labels
; notup/notleft name the bits the other way round; the bits are as above.
		public	_joy_stick_bits
_joy_stick_bits	proc	near
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		push	ax
		call	_joy_port_read
		pop	bx
		xor	ch,ch
		cmp	ax,JOY_READ_FAIL
		je	short @@ret
		and	bx,1
		jz	short @@joy0
		cmp	ah,joy1_lim+1		; X below its low limit: left
		jae	short @@1notup
		or	ch,JOY_LEFT
		jmp	short @@1x
@@1notup:	cmp	ah,joy1_lim+3		; X at or above its high limit: right
		jb	short @@1x
		or	ch,JOY_RIGHT
@@1x:		cmp	al,joy1_lim		; Y below its low limit: up
		jae	short @@1notleft
		or	ch,JOY_UP
		jmp	short @@1btn
@@1notleft:	cmp	al,joy1_lim+2		; Y at or above its high limit: down
		jb	short @@1btn
		or	ch,JOY_DOWN
@@1btn:		mov	dx,PORT_JOYSTICK
		in	al,dx
		not	al
		test	al,JOYPORT_B_BTN1
		jz	short @@1b2
		or	ch,JOY_BUTTON1
@@1b2:		test	al,JOYPORT_B_BTN2
		jz	short @@1st
		or	ch,JOY_BUTTON2
@@1st:		mov	joy1_buttons,ch
		jmp	short @@ret
@@ret:		pop	ds
		ret
@@joy0:		cmp	ah,joy0_lim+1		; X below its low limit: left
		jae	short @@0notup
		or	ch,JOY_LEFT
		jmp	short @@0x
@@0notup:	cmp	ah,joy0_lim+3		; X at or above its high limit: right
		jb	short @@0x
		or	ch,JOY_RIGHT
@@0x:		cmp	al,joy0_lim		; Y below its low limit: up
		jae	short @@0notleft
		or	ch,JOY_UP
		jmp	short @@0btn
@@0notleft:	cmp	al,joy0_lim+2		; Y at or above its high limit: down
		jb	short @@0btn
		or	ch,JOY_DOWN
@@0btn:		mov	dx,PORT_JOYSTICK
		in	al,dx
		not	al
		test	al,JOYPORT_A_BTN1
		jz	short @@0b2
		or	ch,JOY_BUTTON1
@@0b2:		test	al,JOYPORT_A_BTN2
		jz	short @@0st
		or	ch,JOY_BUTTON2
@@0st:		mov	joy0_buttons,ch
		jmp	@@ret
_joy_stick_bits	endp

; Calibrate joystick AX (0 or 1): read the centre position and set the
; direction thresholds at half and three halves of it: joyN_lim = Y/2, X/2, then
; the bytes of 2*AX - AX/2 (Y*3/2, X*3/2; a carry or borrow crosses from the Y byte
; into the X byte as the word is doubled and subtracted). Marks the joystick
; present (1) first; no answer: mode 0, AX = FF00h; a reading below 2 on
; either axis: mode FFh, AX = FFFFh.
		public	_joy_calibrate
_joy_calibrate	proc	near
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,offset DGROUP:joy0_mode
		and	ax,ax
		jz	short @@got
		mov	bx,offset DGROUP:joy1_mode
@@got:		mov	cl,1
		mov	[bx],cl
		mov	bx,ax
		push	ax
		push	bx
		call	_joy_port_read
		pop	bx
		pop	cx
		cmp	ax,0FFFFh
		je	short @@absent
		cmp	ah,2
		jb	short @@bad
		cmp	al,2
		jb	short @@bad
		mov	cx,ax
		shr	al,1
		shr	ah,1
		mov	dx,ax
		add	cx,cx
		sub	cx,dx
		mov	ax,DGROUP
		mov	ds,ax
		and	bx,1
		jz	short @@set0
		mov	joy1_lim,dl
		mov	joy1_lim+1,dh
		mov	joy1_lim+2,cl
		mov	joy1_lim+3,ch
		jmp	short @@ret
@@set0:		mov	joy0_lim,dl
		mov	joy0_lim+1,dh
		mov	joy0_lim+2,cl
		mov	joy0_lim+3,ch
@@ret:		pop	ds
		ret
@@bad:		push	cx
		mov	cx,0
@@wait:		loop	@@wait
		pop	cx
		mov	ax,0FFFFh
		jmp	short @@mark
@@absent:	xor	al,al
@@mark:		mov	bx,offset DGROUP:joy0_mode
		and	cx,cx
		jz	short @@put
		mov	bx,offset DGROUP:joy1_mode
@@put:		mov	[bx],al
		jmp	@@ret
_joy_calibrate	endp

; C entry of _joy_port_read.
		public	_joy_read_pos
_joy_read_pos	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
_joy_read_pos	endp

; Read the position of joystick AL & 1 from the game port: AH = X (timing of the BH
; axis, port bit 0 or 2), AL = Y (BL axis, bit 1 or 3), both halved, low bytes; or AX = FFFFh when
; it does not answer. Mode 1 is read, mode 0 is probed first, any other mode fails.
		public	_joy_port_read
_joy_port_read	proc	near
		pushf
		cli
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		and	al,1
		jz	short @@stick0
		mov	bx,408h			; BH = 4 stick B X, BL = 8 stick B Y
		mov	al,joy1_mode
		dec	al
		jz	short @@read
		inc	al
		jz	short @@probe1x
		jmp	joy_fail
@@probe1x:	jmp	joy_probe1
@@stick0:	mov	bx,102h			; BH = 1 stick A X, BL = 2 stick A Y
		mov	al,joy0_mode
		dec	al
		jz	short @@read
		inc	al
		jz	short @@probe0x
		jmp	joy_fail
@@probe0x:	jmp	joy_probe0
@@read:		mov	dx,PORT_JOYSTICK			; wait for both axis bits to drop
		xor	cx,cx
@@settle:	in	al,dx
		test	al,bl
		loopnz	@@settle
		jcxz	short @@timeout
		test	al,bh
		loopnz	@@settle
@@timeout:	jcxz	short @@failx
		jmp	short @@fire
@@failx:	jmp	joy_fail
@@fire:		mov	dx,PORT_JOYSTICK
		out	dx,al
		in	al,dx
		test	al,bh
		jnz	short @@count
		test	al,bl
		jnz	short @@count
		mov	al,6			; PIT channel 0: latch, mode 3
		out	PORT_PIT_MODE,al
		push	cx
		mov	cx,100
@@delay:	loop	@@delay
		pop	cx
@@sync1:	in	al,PORT_PIT_CH0
		mov	ah,al
		in	al,PORT_PIT_CH0
		and	ah,10h
		jz	@@sync1
@@sync2:	in	al,PORT_PIT_CH0
		mov	ah,al
		in	al,PORT_PIT_CH0
		and	ah,10h
		jnz	@@sync2
@@count:	xor	cx,cx
		mov	calib_count,cx
		mov	cx,1000
@@tick:		in	al,PORT_PIT_CH0
		mov	ah,al
		in	al,PORT_PIT_CH0
		and	ah,10h
		jz	@@tick
		inc	calib_count
		in	al,dx
		and	bl,bl
		jz	short @@testbh
		test	al,bl
		jz	short @@bldone
		and	bh,bh
		jz	short @@tock
@@testbh:	test	al,bh
		jz	short @@bhdone
@@tock:		in	al,PORT_PIT_CH0
		mov	ah,al
		in	al,PORT_PIT_CH0
		test	ah,10h
		jnz	@@tock
		loop	@@tick
		jmp	short joy_fail
@@bhdone:	mov	ax,calib_count
		mov	joy_tx,ax
		xor	bh,bh
		and	bl,bl
		jz	short @@result
		jmp	@@tock
@@bldone:	mov	ax,calib_count
		mov	joy_ty,ax
		xor	bl,bl
		and	bh,bh
		jz	short @@result
		jmp	@@tock
joy_fail:	mov	ax,JOY_READ_FAIL
		jmp	short joy_ret
@@result:	mov	dx,joy_tx		; X (despite the ypos label below)
		and	dx,dx
		jns	short @@map_ypos_cur
		xor	dx,dx
@@map_ypos_cur:		mov	cl,1
		shr	dx,cl
		mov	ax,joy_ty
		and	ax,ax
		jns	short @@pos2
		xor	ax,ax
@@pos2:		mov	cl,1
		shr	ax,cl
		mov	ah,dl			; AH = X/2, AL = Y/2
joy_ret:	pop	ds
		popf
		ret
; Probe (mode 0): fail if an axis bit of the port is set, else mark the joystick present.
joy_probe0:	mov	dx,PORT_JOYSTICK
		in	al,dx
		and	al,JOYPORT_A_AXES
		jnz	joy_fail
		mov	al,1
		mov	joy0_mode,al
		mov	ax,0
		jmp	short @@retry
@@fail:		jmp	joy_fail
joy_probe1:	mov	dx,PORT_JOYSTICK
		in	al,dx
		and	al,JOYPORT_B_AXES
		jnz	@@fail
		mov	al,1
		mov	joy1_mode,al
		mov	ax,1
; original's dead test: ax is loaded with FFFFh and compared with FFFFh, so je @@fail is
; always taken: the probe marks the joystick present and fails; the recursive call
; below is never reached.
@@retry:	push	bx
		push	ax
		mov	ax,0FFFFh
		cmp	ax,0FFFFh
		pop	ax
		pop	bx
		je	@@fail
		push	bx
		call	_joy_port_read
		pop	bx
		jmp	joy_ret
_joy_port_read	endp

; Clear the key table and install the int 9 handler (once).
		public	_kb_install
_kb_install	proc	near
		push	si
		push	di
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		cld
		mov	di,keytab_ptr
		mov	cx,64
		mov	ax,0
		rep	stosw
		pop	es
		call	_kbd_flush
		mov	ax,kb_installed
		and	ax,ax
		jnz	short @@ret
		inc	ax
		mov	kb_installed,ax
		push	ds
		push	es
		mov	al,INT_KEYBOARD
		mov	ah,DOS_GET_VECTOR
		int	INT_DOS
		mov	dx,es
		mov	ax,@code
		mov	es,ax
		mov	old_int9_off,bx
		mov	word ptr es:old_int9,bx
		mov	old_int9_seg,dx
		mov	word ptr es:old_int9+2,dx
		mov	dx,offset kb_int9
		mov	bx,@code
		mov	ds,bx
		mov	al,INT_KEYBOARD
		mov	ah,DOS_SET_VECTOR
		int	INT_DOS
		pop	es
		pop	ds
@@ret:		pop	ds
		pop	di
		pop	si
		ret

; Int 9 handler: keeps the BIOS buffer from filling, marks keytab[scan]
; while a key is down, calls kb_hook and chains to the old handler.
; Scan code FFh (overrun) is acknowledged here.
kb_int9:	pushf
		cli
		push	ax
		push	bx
		push	cx
		push	ds
		push	di
		push	si
		push	dx
		mov	ax,SEG_BIOS_DATA
		mov	ds,ax
		mov	bx,BIOS_KBD_BUF_START			; buffer start, end
		mov	di,[bx]
		mov	si,[bx+2]
		mov	bx,BIOS_KBD_HEAD			; head, tail
		mov	cx,[bx]
		mov	dx,[bx+2]
		sub	si,di
		sub	dx,cx
		jae	short @@used
		sub	si,dx
		mov	dx,si
@@used:		cmp	dx,16
		jb	short @@room
		mov	ax,cs:kb_tail
		mov	[bx+2],ax
@@room:		mov	ax,[bx+2]
		mov	cs:kb_tail,ax
		in	al,PORT_KBD_DATA
		cmp	al,SCAN_OVERRUN
		je	short @@overrun
		mov	cl,al
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,keytab_ptr
		mov	ah,0
		and	al,SCAN_CODE_MASK
		mov	di,ax
		test	cl,SCAN_RELEASE
		jz	short @@down
		xor	al,al
@@down:		mov	[bx+di],al
		call	cs:kb_hook
		pop	dx
		pop	si
		pop	di
		pop	ds
		pop	cx
		pop	bx
		pop	ax
		popf
		jmp	cs:old_int9
@@overrun:	in	al,PORT_KBD_CTRL			; acknowledge the keyboard
		mov	ah,al
		or	al,KBD_CTRL_ACK
		out	PORT_KBD_CTRL,al
		mov	al,ah
		out	PORT_KBD_CTRL,al
		pop	dx
		pop	si
		pop	di
		pop	ds
		pop	cx
		pop	bx
		mov	al,PIC_EOI			; EOI
		out	PORT_PIC_CMD,al
		pop	ax
		popf
		iret

no_hook:	retf				; default kb_hook

old_int9	dd	0			; previous int 9 vector
kb_tail		dw	0			; BIOS buffer tail last seen
kb_hook		dd	no_hook			; called on each key event
_kb_install	endp

; Restore the int 9 vector and flush the keyboard.
		public	_kb_remove
_kb_remove	proc	near
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,kb_installed
		and	ax,ax
		jz	short @@ret
		xor	ax,ax
		mov	kb_installed,ax
		push	ds
		push	es
		mov	dx,old_int9_off
		mov	bx,old_int9_seg
		mov	ds,bx
		mov	al,INT_KEYBOARD
		mov	ah,DOS_SET_VECTOR
		int	INT_DOS
		pop	es
		pop	ds
		call	_kbd_flush
@@flush:	mov	ah,DOS_KBD_STATUS
		int	INT_DOS
		and	al,al
		jz	short @@ret
		mov	ah,DOS_GETCH_RAW
		int	INT_DOS
		jmp	@@flush
@@ret:		pop	ds
		pop	di
		pop	si
		ret
_kb_remove	endp

; Is key (scan code arg) down? C entry of _key_test.
		public	_key_down
; stack arguments of _key_down
a_scan	=	4	; scan code
_key_down	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_scan]
		pop	bp
_key_down	endp

; keytab[AL & 7Fh] in AX, flags set.
		public	_key_test
_key_test	proc	near
		push	ds
		push	bx
		push	di
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,keytab_ptr
		xor	ah,ah
		and	al,SCAN_CODE_MASK
		add	di,ax
		mov	al,[di]
		pop	di
		pop	bx
		pop	ds
		and	ax,ax
		ret
_key_test	endp

; Wait until key (scan code arg) is down.
		public	_key_wait_down
; stack arguments of _key_wait_down
a_scan	=	4	; scan code
_key_wait_down	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_scan]
		pop	bp
@@wait:		push	ax
		call	_key_test
		pop	ax
		jz	@@wait
		ret

; kbhit(): a character from DOS if one is waiting, else 0.
kbhit_dos:	push	si
		push	di
		mov	ah,DOS_KBD_STATUS
		int	INT_DOS
		and	al,al
		jz	short @@none
		call	_dos_getch
@@none:		xor	ah,ah
		and	ax,ax
		pop	di
		pop	si
		ret
_key_wait_down	endp

; Read a character from DOS without echo.
		public	_dos_getch
_dos_getch	proc	near
		push	si
		push	di
		mov	ah,DOS_GETCH
		int	INT_DOS
		pop	di
		pop	si
		ret
_dos_getch	endp

; Empty the BIOS keyboard buffer (head = tail = buffer start).
		public	_kbd_flush
_kbd_flush	proc	near
		push	ds
		push	ax
		push	bx
		mov	ax,SEG_BIOS_DATA
		mov	ds,ax
		mov	bx,BIOS_KBD_BUF_START
		mov	ax,[bx]
		mov	bx,BIOS_KBD_HEAD
		mov	[bx],ax
		mov	[bx+2],ax
		pop	bx
		pop	ax
		pop	ds
		ret
_kbd_flush	endp

; Set kb_hook from a far pointer argument.
		public	_kb_hook_set
; stack arguments of _kb_hook_set
a_hook	=	4	; far pointer to the hook
_kb_hook_set	proc	near
		push	bp
		mov	bp,sp
		push	ax
		push	ds
		mov	ax,@code
		mov	ds,ax
		mov	ax,[bp+a_hook]
		mov	word ptr cs:kb_hook,ax
		mov	ax,[bp+a_hook+2]
		mov	word ptr cs:kb_hook+2,ax
		pop	ds
		pop	ax
		pop	bp
		ret

; Set kb_hook from DX:AX.
set_hook_regs:	push	ds
		push	ax
		mov	ax,@code
		mov	ds,ax
		pop	ax
		mov	word ptr cs:kb_hook,ax
		mov	word ptr cs:kb_hook+2,dx
		pop	ds
		ret
_kb_hook_set	endp

		end
