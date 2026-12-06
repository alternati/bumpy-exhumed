; /* target: SPEAKER */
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

		.data
		public	_snd_disabled
_snd_disabled		dw	0		; nonzero: sound switched off


		.code
		extrn	_tick_chan_start:near		; ax = rate, bx = 2, dx:cx = tick handler
		extrn	_tick_chan_stop:near		; ax = 2: stop the tick handler

; Wrappers for the far entries of GFXRECT and SPRITES: a far pointer argument goes in dx:ax;
; those that only set up bp leave the C arguments for the far routine to read at [bp+4].
; blit_page_to_mem(far ptr): dx:ax = the pointer, calls _blit_page_to_mem_far.
		public	_blit_page_to_mem
_blit_page_to_mem	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_blit_page_to_mem_far
		ret
_blit_page_to_mem	endp

; blit_page_to_page(far ptr): dx:ax = the pointer, calls _blit_page_to_page_far.
		public	_blit_page_to_page
_blit_page_to_page	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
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
_blit_desc_draw	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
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

; I/O delay between port accesses.
		public	_snd_io_delay
_snd_io_delay	proc	near
		jmp	short $+2
		jmp	short $+2
		ret
_snd_io_delay	endp

; ZF set when sound is enabled (snd_disabled == 0).
		public	_snd_off_test
_snd_off_test	proc	near
		mov	ax,_snd_disabled
		cmp	ax,0
		ret
_snd_off_test	endp

; Speaker on (gate and data bits of port 61h), unless sound is off;
; _snd_spk_off is the speaker-off entry.
		public	_snd_spk_on
_snd_spk_on	proc	near
		cmp	_snd_disabled,0
		jne	short _snd_spk_off
		in	al,61h
		or	al,3
		call	_snd_io_delay
		out	61h,al
		ret
_snd_spk_on	endp

; Speaker off: clear the gate and data bits of port 61h.
		public	_snd_spk_off
_snd_spk_off	proc	near
		in	al,61h
		and	al,0FCh
		call	_snd_io_delay
		out	61h,al
		ret
_snd_spk_off	endp

; Priority of the sound playing; lower numbers win, 0FFh is idle. ax = 0FFh resets it;
; otherwise CF set (refused) when ax is above the current one, else ax becomes current.
		public	_snd_priority_claim
_snd_priority_claim	proc	near
		cmp	ax,0FFh
		je	short @@take
		cmp	cs:priority,ax
		jb	short @@done
@@take:		mov	cs:priority,ax
@@done:		ret
priority	dw	0FFh
_snd_priority_claim	endp

; Silence. Sound on: priority back to 0FFh (idle) and speaker off. Sound off: priority 0,
; which refuses every later request but priority 0; the speaker is not touched.
		public	_snd_silence
_snd_silence	proc	near
		mov	ax,_snd_disabled
		cmp	ax,0
		mov	ax,0FFh
		je	short @@off
		mov	ax,0
		call	_snd_priority_claim
		jmp	short @@done
@@off:		call	_snd_priority_claim
		call	_snd_spk_off
@@done:		ret
_snd_silence	endp

; Start a tone sweep: (priority, count, freq, steps, fstep, rate, period, rstep).
; Returns 0, or -1 when a sound of higher priority (a lower number) is playing.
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
		call	_snd_priority_claim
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
		call	_tick_chan_start
		call	_snd_spk_on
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
		call	_snd_priority_claim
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
		call	_tick_chan_start
		call	_snd_spk_on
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
		public	_snd_noise
_snd_noise	proc	near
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
		call	_snd_priority_claim
		mov	ax,-1
		jb	short @@done
		mov	byte ptr cs:tick,0Fh
		mov	ax,[bp+6]
		mov	cs:freq,ax
		mov	cx,offset noise_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_noise
		mov	cs:isr_seg,dx
		mov	ax,[bp+8]
		mov	bx,2
		call	_tick_chan_start
		call	_snd_spk_on
		xor	ax,ax
@@done:		popf
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		pop	bp
		ret
_snd_noise	endp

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
		call	_snd_off_test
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
		call	_snd_io_delay
		mov	ax,cs:freq
		out	42h,al
		call	_snd_io_delay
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
		call	_snd_off_test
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
		call	_tick_chan_start
@@freq:		dec	cs:steps
		jne	short @@exit
		dec	cs:count
		jne	short @@next
		mov	ax,0FFh
		call	_snd_priority_claim
		mov	ax,2
		call	_tick_chan_stop
		call	_snd_spk_off
		jmp	short @@exit
@@next:		mov	ax,cs:steps0
		mov	cs:steps,ax
		mov	ax,cs:freq
		add	ax,cs:fstep
		mov	cs:freq,ax
		mov	al,0B6h
		out	43h,al
		call	_snd_io_delay
		mov	ax,cs:freq
		out	42h,al
		call	_snd_io_delay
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
		call	_snd_off_test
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
		call	_snd_io_delay
		mov	ax,cs:freq
		out	42h,al
		call	_snd_io_delay
		xchg	al,ah
		out	42h,al
@@rate:		dec	cs:period
		jne	short @@toggle
		dec	cs:count
		jne	short @@next
		mov	ax,0FFh
		call	_snd_priority_claim
		mov	ax,2
		call	_tick_chan_stop
		call	_snd_spk_off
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
		call	_tick_chan_start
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
