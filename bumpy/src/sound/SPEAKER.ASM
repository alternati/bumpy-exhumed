; /* target: SPEAKER */
; /* opts: /ml */
; Boundary: start CHOSEN by us (split from BLITSTUB); end PROVED (the zeros before 97A4h).
; Neighbours: uses TIMER (2); used by RPSOUND (3), SFX (2), GAME (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; SPEAKER.ASM: the PC-speaker sound driver. Linked into the C code's _TEXT.
; Does: speaker on/off through port 61h, the PIT channel 2 divisor through ports 42h/43h, and three
; timer-tick handlers (tone sweep, noise, noise sweep) whose state lives in cs: variables at the module's end.
; Offers: _snd_tone_sweep, _snd_noise_sweep, _snd_noise, _snd_silence, _snd_priority_claim, _snd_spk_on,
; _snd_spk_off, _snd_off_test, _snd_io_delay, and the word _snd_disabled.
; Needs: _tick_chan_start and _tick_chan_stop of GFXSTUBS.ASM (tick channel 2).
SPK_DATA_BIT	equ	2	; bit 1 of port 61h, the speaker data bit: the noise handlers clear it or leave it by the noise bit
; named constants (each proved by the code that uses it)
PIT_CMD_CH2_RATE  	equ	0B4h	; PIT command B4h written to 43h before a channel 2 divisor in the noise handlers: channel 2, low/high byte, mode 2.
PIT_CMD_CH2_SQUARE	equ	0B6h	; PIT command B6h written to 43h before a channel 2 divisor: channel 2, low/high byte, mode 3 square wave.
PORT_PIT_CH2      	equ	42h	; PIT channel 2 data port: the speaker divisor is written low byte then high byte.
PORT_PIT_CMD      	equ	43h	; PIT mode/command port: the command byte is written here before the divisor bytes.
PORT_SPEAKER      	equ	61h	; System port 61h: bits 0-1 gate PIT channel 2 and enable the speaker; read, masked and written back.
SND_PRIO_IDLE     	equ	0FFh	; Priority value meaning no sound playing: the initial value of priority; given to snd_priority_claim it always resets it.
SPK_GATE_BITS     	equ	3h	; Bits 0 (PIT channel 2 gate) and 1 (speaker data) of port 61h, ORed in to turn the speaker on.
SPK_GATE_OFF_MASK 	equ	0FCh	; AND mask clearing bits 0-1 of port 61h: speaker off.
TICK_CHAN_SFX     	equ	2h	; Tick channel of the speaker effects: bx for tick_chan_start, ax for tick_chan_stop.

		JUMPS
		LOCALS
		.model	compact

		.data
		public	_snd_disabled
_snd_disabled		dw	0		; nonzero: sound switched off


		.code
		extrn	_tick_chan_start:near		; ax = rate, bx = 2, dx:cx = tick handler
		extrn	_tick_chan_stop:near		; ax = 2: stop the tick handler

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
		in	al,PORT_SPEAKER
		or	al,SPK_GATE_BITS
		call	_snd_io_delay
		out	PORT_SPEAKER,al
		ret
_snd_spk_on	endp

; Speaker off: clear the gate and data bits of port 61h.
		public	_snd_spk_off
_snd_spk_off	proc	near
		in	al,PORT_SPEAKER
		and	al,SPK_GATE_OFF_MASK
		call	_snd_io_delay
		out	PORT_SPEAKER,al
		ret
_snd_spk_off	endp

; Priority of the sound playing; lower numbers win, 0FFh is idle. ax = 0FFh resets it;
; otherwise CF set (refused) when ax is above the current one, else ax becomes current.
		public	_snd_priority_claim
_snd_priority_claim	proc	near
		cmp	ax,SND_PRIO_IDLE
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
		mov	ax,SND_PRIO_IDLE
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
; stack arguments of _snd_tone_sweep
a_priority	=	4
a_count	=	6
a_freq	=	8
a_steps	=	0Ah
a_fstep	=	0Ch
a_rate	=	0Eh
a_period	=	10h
a_rstep	=	12h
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
		mov	ax,[bp+a_priority]
		call	_snd_priority_claim
		mov	ax,-1
		jb	short @@done
		mov	ax,[bp+a_count]
		mov	cs:count,ax
		mov	ax,[bp+a_freq]
		mov	cs:freq,ax
		mov	ax,[bp+a_steps]
		mov	cs:steps,ax
		mov	cs:steps0,ax
		mov	ax,[bp+a_fstep]
		mov	cs:fstep,ax
		mov	ax,[bp+a_rate]
		mov	cs:rate,ax
		mov	ax,[bp+a_period]
		mov	cs:period0,ax
		mov	cs:period,ax
		mov	ax,[bp+a_rstep]
		mov	cs:rstep,ax
		mov	byte ptr cs:tick,0Fh
		mov	cx,offset sweep_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_tone_sweep
		mov	cs:isr_seg,dx
		mov	ax,[bp+a_rate]
		mov	bx,TICK_CHAN_SFX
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
; stack arguments of _snd_noise_sweep
a_priority	=	4
a_count	=	6
a_freq	=	8
a_rate	=	0Ah
a_period	=	0Ch
a_rstep	=	0Eh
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
		mov	ax,[bp+a_priority]
		call	_snd_priority_claim
		mov	ax,-1
		jb	short @@done
		mov	ax,[bp+a_count]
		mov	cs:count,ax
		mov	ax,[bp+a_freq]
		mov	cs:freq,ax
		mov	ax,[bp+a_rate]
		mov	ax,[bp+a_rate]		; (sic) loaded twice
		mov	cs:rate,ax
		mov	ax,[bp+a_period]
		mov	cs:period0,ax
		mov	cs:period,ax
		mov	ax,[bp+a_rstep]
		mov	cs:rstep,ax
		mov	byte ptr cs:tick,0Fh
		mov	cx,offset nsweep_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_noise_sweep
		mov	cs:isr_seg,dx
		mov	ax,[bp+a_rate]
		mov	bx,TICK_CHAN_SFX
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
; stack arguments of _snd_noise
a_priority	=	4
a_freq	=	6
a_rate	=	8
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
		mov	ax,[bp+a_priority]
		call	_snd_priority_claim
		mov	ax,-1
		jb	short @@done
		mov	byte ptr cs:tick,0Fh
		mov	ax,[bp+a_freq]
		mov	cs:freq,ax
		mov	cx,offset noise_isr
		mov	cs:isr_off,cx
		mov	dx,seg _snd_noise
		mov	cs:isr_seg,dx
		mov	ax,[bp+a_rate]
		mov	bx,TICK_CHAN_SFX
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
		mov	al,PIT_CMD_CH2_RATE
		out	PORT_PIT_CMD,al
		call	_snd_io_delay
		mov	ax,cs:freq
		out	PORT_PIT_CH2,al
		call	_snd_io_delay
		xchg	al,ah
		out	PORT_PIT_CH2,al
@@toggle:	mov	ax,word ptr cs:seed
		rol	ax,1
		mov	word ptr cs:seed,ax
		in	al,PORT_SPEAKER
		and	ah,2
		or	ah,1
		and	al,0FFh-SPK_DATA_BIT
		or	al,ah
		out	PORT_SPEAKER,al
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
		mov	bx,TICK_CHAN_SFX
		call	_tick_chan_start
@@freq:		dec	cs:steps
		jne	short @@exit
		dec	cs:count
		jne	short @@next
		mov	ax,SND_PRIO_IDLE
		call	_snd_priority_claim
		mov	ax,TICK_CHAN_SFX
		call	_tick_chan_stop
		call	_snd_spk_off
		jmp	short @@exit
@@next:		mov	ax,cs:steps0
		mov	cs:steps,ax
		mov	ax,cs:freq
		add	ax,cs:fstep
		mov	cs:freq,ax
		mov	al,PIT_CMD_CH2_SQUARE
		out	PORT_PIT_CMD,al
		call	_snd_io_delay
		mov	ax,cs:freq
		out	PORT_PIT_CH2,al
		call	_snd_io_delay
		xchg	al,ah
		out	PORT_PIT_CH2,al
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
		mov	al,PIT_CMD_CH2_RATE
		out	PORT_PIT_CMD,al
		call	_snd_io_delay
		mov	ax,cs:freq
		out	PORT_PIT_CH2,al
		call	_snd_io_delay
		xchg	al,ah
		out	PORT_PIT_CH2,al
@@rate:		dec	cs:period
		jne	short @@toggle
		dec	cs:count
		jne	short @@next
		mov	ax,SND_PRIO_IDLE
		call	_snd_priority_claim
		mov	ax,TICK_CHAN_SFX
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
		mov	bx,TICK_CHAN_SFX
		call	_tick_chan_start
@@toggle:	mov	ax,word ptr cs:seed
		rol	ax,1
		mov	word ptr cs:seed,ax
		in	al,PORT_SPEAKER
		and	ah,2
		or	ah,1
		and	al,0FFh-SPK_DATA_BIT
		or	al,ah
		out	PORT_SPEAKER,al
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
