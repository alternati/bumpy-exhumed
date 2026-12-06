; /* target: JOYKEY */
; /* opts: /ml */
; Joystick and keyboard driver: logical joystick tables (DefJoy/TstJoy, French
; error messages), game-port reading timed with PIT channel 0, and an int 9
; keyboard handler that keeps a key-down table and calls a hook.
; Linked into the C code's _TEXT. DS is loaded with DGROUP by hand throughout.
; Offers: _joy_init, _joy_define, _joy_def_set, _joy_test, _joy_status, _joy_stick_bits, _joy_calibrate,
;   _joy_read_pos, _joy_port_read, _kb_install, _kb_remove, _key_down, _key_test, _key_wait_down,
;   _dos_getch, _kbd_flush, _kb_hook_set.
; Needs: nothing from other modules.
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
keytab_ptr	dw	offset DGROUP:keytab
keytab		db	128 dup(0)	; nonzero while the key (scan code) is down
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
_joy_define	proc	near
		push	bp
		mov	bp,sp
		push	ds
		push	es
		push	si
		push	di
		mov	ax,[bp+4]
		xor	ah,ah
		les	si,[bp+6]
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
_joy_test	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
		cmp	al,0FDh
		jae	short @@special
		push	dx
		push	si
		call	_joy_stick_bits
		pop	si
		pop	dx
		or	dl,ch
		jmp	@@next
@@special:	cmp	al,0FFh
		je	short @@done
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,keytab_ptr
@@keys:		mov	al,es:[si]
		inc	si
		cmp	al,0FDh
		jae	short @@endkeys
		mov	dh,al
@@key:		mov	al,es:[si]
		inc	si
		cmp	al,0FDh
		jae	short @@endkeys
		and	al,7Fh
		xlat
		and	al,al
		jz	@@key
		or	dl,dh
		jmp	@@key
@@endkeys:	cmp	al,0FEh
		je	short @@popds
		cmp	al,0FFh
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
		mov	ah,9
		int	21h
		jmp	$

msg_tstjoy_undef db	"Erreur dans TstJoy: utilisation d'un joystick logique non defini.$"
msg_defjoy_range db	"Erreur dans DefJoy: tentative d'initialisation d'un joystick logique hors limite.$"
msg_tstjoy_range db	"Erreur dans TstJoy: tentative d'utilisation d'un joystick logique hors limite.$"
_joy_test	endp

; Returns the mode byte of joystick (arg & 1). AH is zeroed before the sign test, so the
; test is dead (original's): FFh comes back as 255, not 0.
		public	_joy_status
_joy_status	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
		cmp	ax,0FFFFh
		je	short @@ret
		and	bx,1
		jz	short @@joy0
		cmp	ah,joy1_lim+1		; X below its low limit: left
		jae	short @@1notup
		or	ch,4
		jmp	short @@1x
@@1notup:	cmp	ah,joy1_lim+3		; X at or above its high limit: right
		jb	short @@1x
		or	ch,8
@@1x:		cmp	al,joy1_lim		; Y below its low limit: up
		jae	short @@1notleft
		or	ch,1
		jmp	short @@1btn
@@1notleft:	cmp	al,joy1_lim+2		; Y at or above its high limit: down
		jb	short @@1btn
		or	ch,2
@@1btn:		mov	dx,201h
		in	al,dx
		not	al
		test	al,40h
		jz	short @@1b2
		or	ch,10h
@@1b2:		test	al,80h
		jz	short @@1st
		or	ch,20h
@@1st:		mov	joy1_buttons,ch
		jmp	short @@ret
@@ret:		pop	ds
		ret
@@joy0:		cmp	ah,joy0_lim+1		; X below its low limit: left
		jae	short @@0notup
		or	ch,4
		jmp	short @@0x
@@0notup:	cmp	ah,joy0_lim+3		; X at or above its high limit: right
		jb	short @@0x
		or	ch,8
@@0x:		cmp	al,joy0_lim		; Y below its low limit: up
		jae	short @@0notleft
		or	ch,1
		jmp	short @@0btn
@@0notleft:	cmp	al,joy0_lim+2		; Y at or above its high limit: down
		jb	short @@0btn
		or	ch,2
@@0btn:		mov	dx,201h
		in	al,dx
		not	al
		test	al,10h
		jz	short @@0b2
		or	ch,10h
@@0b2:		test	al,20h
		jz	short @@0st
		or	ch,20h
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
@@read:		mov	dx,201h			; wait for both axis bits to drop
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
@@fire:		mov	dx,201h
		out	dx,al
		in	al,dx
		test	al,bh
		jnz	short @@count
		test	al,bl
		jnz	short @@count
		mov	al,6			; PIT channel 0: latch, mode 3
		out	43h,al
		push	cx
		mov	cx,100
@@delay:	loop	@@delay
		pop	cx
@@sync1:	in	al,40h
		mov	ah,al
		in	al,40h
		and	ah,10h
		jz	@@sync1
@@sync2:	in	al,40h
		mov	ah,al
		in	al,40h
		and	ah,10h
		jnz	@@sync2
@@count:	xor	cx,cx
		mov	calib_count,cx
		mov	cx,1000
@@tick:		in	al,40h
		mov	ah,al
		in	al,40h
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
@@tock:		in	al,40h
		mov	ah,al
		in	al,40h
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
joy_fail:	mov	ax,0FFFFh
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
joy_probe0:	mov	dx,201h
		in	al,dx
		and	al,3
		jnz	joy_fail
		mov	al,1
		mov	joy0_mode,al
		mov	ax,0
		jmp	short @@retry
@@fail:		jmp	joy_fail
joy_probe1:	mov	dx,201h
		in	al,dx
		and	al,0Ch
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
		mov	al,9
		mov	ah,35h
		int	21h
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
		mov	al,9
		mov	ah,25h
		int	21h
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
		mov	ax,40h
		mov	ds,ax
		mov	bx,80h			; buffer start, end
		mov	di,[bx]
		mov	si,[bx+2]
		mov	bx,1Ah			; head, tail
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
		in	al,60h
		cmp	al,0FFh
		je	short @@overrun
		mov	cl,al
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,keytab_ptr
		mov	ah,0
		and	al,7Fh
		mov	di,ax
		test	cl,80h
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
@@overrun:	in	al,61h			; acknowledge the keyboard
		mov	ah,al
		or	al,80h
		out	61h,al
		mov	al,ah
		out	61h,al
		pop	dx
		pop	si
		pop	di
		pop	ds
		pop	cx
		pop	bx
		mov	al,20h			; EOI
		out	20h,al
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
		mov	al,9
		mov	ah,25h
		int	21h
		pop	es
		pop	ds
		call	_kbd_flush
@@flush:	mov	ah,0Bh
		int	21h
		and	al,al
		jz	short @@ret
		mov	ah,7
		int	21h
		jmp	@@flush
@@ret:		pop	ds
		pop	di
		pop	si
		ret
_kb_remove	endp

; Is key (scan code arg) down? C entry of _key_test.
		public	_key_down
_key_down	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
		and	al,7Fh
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
_key_wait_down	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
@@wait:		push	ax
		call	_key_test
		pop	ax
		jz	@@wait
		ret

; kbhit(): a character from DOS if one is waiting, else 0.
kbhit_dos:	push	si
		push	di
		mov	ah,0Bh
		int	21h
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
		mov	ah,8
		int	21h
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
		mov	ax,40h
		mov	ds,ax
		mov	bx,80h
		mov	ax,[bx]
		mov	bx,1Ah
		mov	[bx],ax
		mov	[bx+2],ax
		pop	bx
		pop	ax
		pop	ds
		ret
_kbd_flush	endp

; Set kb_hook from a far pointer argument.
		public	_kb_hook_set
_kb_hook_set	proc	near
		push	bp
		mov	bp,sp
		push	ax
		push	ds
		mov	ax,@code
		mov	ds,ax
		mov	ax,[bp+4]
		mov	word ptr cs:kb_hook,ax
		mov	ax,[bp+6]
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
