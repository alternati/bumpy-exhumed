; /* target: A93B8 */
; /* opts: /ml */
; C-callable wrappers for the far routines of segments 0AB9h and 0CECh, and
; the PC-speaker sound driver: speaker on/off through port 61h, the PIT
; channel 2 divisor through ports 42h/43h, and three timer-tick handlers
; (tone sweep, noise, noise sweep) whose state lives in cs: variables at the
; module's end. Linked into the C code's _TEXT.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_sub_1BBB8:far
		extrn	_sub_1BDFE:far
		extrn	_sub_1FBAD:far
		extrn	_sub_1FBD5:far
		extrn	_sub_1FC03:far
		extrn	_sub_1FC2D:far
		extrn	_sub_1FC68:far
		extrn	_sub_1FC92:far
		extrn	_sub_1FCAD:far
		extrn	_sub_1FFF7:far
		extrn	_sub_20077:far

		.data
		public	_g_683E
_g_683E		dw	0		; nonzero: sound switched off


		.code
		extrn	_sub_17DF9:near		; ax = rate, bx = 2, dx:cx = tick handler
		extrn	_sub_17E1F:near		; ax = 2: stop the tick handler

; Wrappers: pass a far pointer (two words) in dx:ax, or nothing.
		public	_blit_page_to_mem
_blit_page_to_mem	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1BBB8
		ret
_blit_page_to_mem	endp

		public	_blit_page_to_page
_blit_page_to_page	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1BDFE
		ret
_blit_page_to_page	endp

		public	_sprite_bank_fixup
_sprite_bank_fixup	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FBAD
		pop	bp
		ret
_sprite_bank_fixup	endp

		public	_sub_193E2
_sub_193E2	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1FBD5
		ret
_sub_193E2	endp

		public	_sub_193F2
_sub_193F2	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FC03
		pop	bp
		ret
_sub_193F2	endp

		public	_sub_193FC
_sub_193FC	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FC2D
		pop	bp
		ret
_sub_193FC	endp

		public	_clip_rect_set
_clip_rect_set	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FC68
		pop	bp
		ret
_clip_rect_set	endp

		public	_draw_page_set
_draw_page_set	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FC92
		pop	bp
		ret
_draw_page_set	endp

		public	_sub_1941A
_sub_1941A	proc	near
		push	bp
		mov	bp,sp
		call	_sub_1FCAD
		pop	bp
		ret
_sub_1941A	endp

		public	_flip_table_init
_flip_table_init	proc	near
		call	_sub_1FFF7
		ret
_flip_table_init	endp

		public	_sprite_draw
_sprite_draw	proc	near
		push	bp
		mov	bp,sp
		call	_sub_20077
		pop	bp
		ret
_sprite_draw	endp

; I/O delay between port accesses.
		public	_sub_19434
_sub_19434	proc	near
		jmp	short $+2
		jmp	short $+2
		ret
_sub_19434	endp

; ZF set when sound is enabled (g_683E == 0).
		public	_sub_19439
_sub_19439	proc	near
		mov	ax,_g_683E
		cmp	ax,0
		ret
_sub_19439	endp

; Speaker on (gate and data bits of port 61h), unless sound is off;
; _sub_19451 is the speaker-off entry.
		public	_sub_19440
_sub_19440	proc	near
		cmp	_g_683E,0
		jne	short _sub_19451
		in	al,61h
		or	al,3
		call	_sub_19434
		out	61h,al
		ret
_sub_19440	endp

		public	_sub_19451
_sub_19451	proc	near
		in	al,61h
		and	al,0FCh
		call	_sub_19434
		out	61h,al
		ret
_sub_19451	endp

; Priority of the sound playing: ax = 0FFh resets it, otherwise CF set
; (refused) when ax is below the current one, else ax becomes current.
		public	_sub_1945B
_sub_1945B	proc	near
		cmp	ax,0FFh
		je	short @@take
		cmp	cs:priority,ax
		jb	short @@done
@@take:		mov	cs:priority,ax
@@done:		ret
priority	dw	0FFh
_sub_1945B	endp

; Silence: reset the priority, and switch the speaker off if sound is on.
		public	_snd_silence
_snd_silence	proc	near
		mov	ax,_g_683E
		cmp	ax,0
		mov	ax,0FFh
		je	short @@off
		mov	ax,0
		call	_sub_1945B
		jmp	short @@done
@@off:		call	_sub_1945B
		call	_sub_19451
@@done:		ret
_snd_silence	endp

; Start a tone sweep: (priority, count, freq, steps, fstep, rate, period, rstep).
; Returns 0, or -1 when a sound of higher priority is playing.
		public	_snd_tone_sweep
_snd_tone_sweep	proc	near
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		pushf
		cli
		mov	ax,[bp+4]
		call	_sub_1945B
		mov	ax,-1
		jb	short @@done
		mov	ax,[bp+6]
		mov	cs:count,ax
		mov	ax,[bp+8]
		mov	cs:freq,ax
		mov	ax,[bp+0Ah]
		mov	cs:steps,ax
		mov	cs:steps0,ax
		mov	ax,[bp+0Ch]
		mov	cs:fstep,ax
		mov	ax,[bp+0Eh]
		mov	cs:rate,ax
		mov	ax,[bp+10h]
		mov	cs:period0,ax
		mov	cs:period,ax
		mov	ax,[bp+12h]
		mov	cs:rstep,ax
		mov	byte ptr cs:tick,0Fh
		mov	cx,offset sweep_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_tone_sweep
		mov	cs:isr_seg,dx
		mov	ax,[bp+0Eh]
		mov	bx,2
		call	_sub_17DF9
		call	_sub_19440
		xor	ax,ax
@@done:		popf
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		ret
_snd_tone_sweep	endp

; Start a noise sweep: (priority, count, freq, rate, period, rstep).
		public	_snd_noise_sweep
_snd_noise_sweep	proc	near
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		pushf
		cli
		mov	ax,[bp+4]
		call	_sub_1945B
		mov	ax,-1
		jb	short @@done
		mov	ax,[bp+6]
		mov	cs:count,ax
		mov	ax,[bp+8]
		mov	cs:freq,ax
		mov	ax,[bp+0Ah]
		mov	ax,[bp+0Ah]		; (sic) loaded twice
		mov	cs:rate,ax
		mov	ax,[bp+0Ch]
		mov	cs:period0,ax
		mov	cs:period,ax
		mov	ax,[bp+0Eh]
		mov	cs:rstep,ax
		mov	byte ptr cs:tick,0Fh
		mov	cx,offset nsweep_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_noise_sweep
		mov	cs:isr_seg,dx
		mov	ax,[bp+0Ah]
		mov	bx,2
		call	_sub_17DF9
		call	_sub_19440
		xor	ax,ax
@@done:		popf
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		ret
_snd_noise_sweep	endp

; Start noise: (priority, freq, rate). The tick handlers follow.
		public	_sub_1956D
_sub_1956D	proc	near
		push	bp
		mov	bp,sp
		push	di
		push	si
		push	bp
		push	ds
		push	es
		pushf
		cli
		mov	ax,[bp+4]
		call	_sub_1945B
		mov	ax,-1
		jb	short @@done
		mov	byte ptr cs:tick,0Fh
		mov	ax,[bp+6]
		mov	cs:freq,ax
		mov	cx,offset noise_isr
		mov	cs:isr_off,cx
		mov	dx,seg _sub_1956D
		mov	cs:isr_seg,dx
		mov	ax,[bp+8]
		mov	bx,2
		call	_sub_17DF9
		call	_sub_19440
		xor	ax,ax
@@done:		popf
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		ret
_sub_1956D	endp

; Noise tick: every 16 ticks stir the random seed and reload the PIT divisor;
; every tick toggle the speaker data bit from the seed's top bit.
noise_isr	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		call	_sub_19439
		jne	short @@exit
		inc	byte ptr cs:tick
		test	byte ptr cs:tick,10h
		je	short @@toggle
		xor	ax,word ptr cs:seed
		add	ax,2345h
		xor	ax,word ptr cs:seed+1
		xor	ax,word ptr cs:seed+2
		and	ax,0DB6Dh
		mov	word ptr cs:seed,ax
		add	ax,4567h
		xor	ax,word ptr cs:seed+1
		mov	word ptr cs:seed+2,ax
		xor	ax,ax
		mov	cs:tick,al
		mov	al,0B4h
		out	43h,al
		call	_sub_19434
		mov	ax,cs:freq
		out	42h,al
		call	_sub_19434
		xchg	al,ah
		out	42h,al
@@toggle:	mov	ax,word ptr cs:seed
		rol	ax,1
		mov	word ptr cs:seed,ax
		in	al,61h
		and	ah,2
		or	ah,1
		and	al,0FDh
		or	al,ah
		out	61h,al
@@exit:		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		ret
noise_isr	endp

; Tone sweep tick: step the tick rate every period ticks, and the frequency
; every steps ticks until count runs out.
sweep_isr	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		call	_sub_19439
		jne	@@exit
		dec	cs:period
		jne	short @@freq
		mov	ax,cs:period0
		mov	cs:period,ax
		mov	ax,cs:rate
		add	ax,cs:rstep
		mov	cs:rate,ax
		mov	cx,cs:isr_off
		mov	dx,cs:isr_seg
		mov	ax,cs:rate
		mov	bx,2
		call	_sub_17DF9
@@freq:		dec	cs:steps
		jne	short @@exit
		dec	cs:count
		jne	short @@next
		mov	ax,0FFh
		call	_sub_1945B
		mov	ax,2
		call	_sub_17E1F
		call	_sub_19451
		jmp	short @@exit
@@next:		mov	ax,cs:steps0
		mov	cs:steps,ax
		mov	ax,cs:freq
		add	ax,cs:fstep
		mov	cs:freq,ax
		mov	al,0B6h
		out	43h,al
		call	_sub_19434
		mov	ax,cs:freq
		out	42h,al
		call	_sub_19434
		xchg	al,ah
		out	42h,al
@@exit:		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		ret
sweep_isr	endp

; Noise sweep tick: noise as above, with the tick rate stepped every period
; ticks until count runs out.
nsweep_isr	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		call	_sub_19439
		jne	@@exit
		inc	byte ptr cs:tick
		test	byte ptr cs:tick,10h
		je	short @@rate
		xor	ax,word ptr cs:seed
		add	ax,2345h
		xor	ax,word ptr cs:seed+1
		xor	ax,word ptr cs:seed+2
		mov	word ptr cs:seed,ax
		add	ax,4567h
		xor	ax,word ptr cs:seed+1
		mov	word ptr cs:seed+2,ax
		xor	ax,ax
		mov	cs:tick,al
		mov	al,0B4h
		out	43h,al
		call	_sub_19434
		mov	ax,cs:freq
		out	42h,al
		call	_sub_19434
		xchg	al,ah
		out	42h,al
@@rate:		dec	cs:period
		jne	short @@toggle
		dec	cs:count
		jne	short @@next
		mov	ax,0FFh
		call	_sub_1945B
		mov	ax,2
		call	_sub_17E1F
		call	_sub_19451
		jmp	short @@exit
@@next:		mov	ax,cs:period0
		mov	cs:period,ax
		mov	ax,cs:rate
		add	ax,cs:rstep
		mov	cs:rate,ax
		mov	cx,cs:isr_off
		mov	dx,cs:isr_seg
		mov	ax,cs:rate
		mov	bx,2
		call	_sub_17DF9
@@toggle:	mov	ax,word ptr cs:seed
		rol	ax,1
		mov	word ptr cs:seed,ax
		in	al,61h
		and	ah,2
		or	ah,1
		and	al,0FDh
		or	al,ah
		out	61h,al
@@exit:		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		ret
nsweep_isr	endp

; Sound state, addressed through cs:.
count		dw	0		; sweeps left
freq		dw	0		; PIT channel 2 divisor
steps0		dw	0		; ticks per frequency step
fstep		dw	0		; divisor added per step
rate		dw	0		; tick handler rate
period0		dw	0		; ticks per rate step
rstep		dw	0		; rate added per step
steps		dw	0		; ticks to the next frequency step
period		dw	0		; ticks to the next rate step
tick		db	0		; noise: ticks since the divisor was reloaded
seed		db	4 dup (0)	; noise: random state, read as overlapping words
isr_seg		dw	0		; tick handler, far pointer
isr_off		dw	0
		db	0

		end
