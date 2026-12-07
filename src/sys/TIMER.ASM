; /* target: TIMER */
; /* opts: /ml */
; Boundary: start CHOSEN by us (split from GFXSTUBS); end PROVED (the pad byte at 808Dh).
; Neighbours: uses nothing; used by RPSOUND (3), MUSIC (2), SPEAKER (2), STARTUP (2), GAME (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; TIMER.ASM: the 500 Hz timer driver. Linked into the C code's _TEXT.
; Does: reprograms PIT channel 0 to 500 Hz and hooks int 8. The handler (_timer_int8) runs six tick
; channels, each with a rate out of 500: channel 0 chains to the old int 8 at the BIOS rate, channel 1
; bumps the 16 tick counters and runs four timeout slots, channels 2-5 belong to callers (the speaker
; effects, the music). A channel's handler is called through a trampoline pushed over the interrupted
; cs:ip, so it runs after the EOI with interrupts on. An int 0Fh handler covers the reprogramming.
; Offers: _timer_install, _timer_remove, _timer_chan_start/_stop/_rate (C entries), _tick_chan_start,
; _tick_chan_stop (register entries: bx = channel, ax = rate, dx:cx = handler), _tick_counter_set/_get,
; _tick_sync, _tick_delay, _timeout_set, _timeout_cancel, _pit_measure, _pit_set_500hz, and the tables
; _tick_channels, _tick_counters, _timeout_slots.
; Needs: nothing. DS is loaded with DGROUP by hand; the handlers keep their registers in cs: words.
; Split from GFXSTUBS.ASM: the stubs came first and own no data, the handler starts at an even
; address, so the link is the same; whether the original kept them in one file is not known.
; named constants (each proved by the code that uses it)
DOS_SET_VECTOR    	equ	25h	; int 21h function in ah: sets the vector of interrupt al to ds:dx.
DOS_GET_VECTOR    	equ	35h	; int 21h function in ah: returns the vector of interrupt al in es:bx, saved as the old handler.
INT_TIMER         	equ	8h	; Interrupt number in al for the get/set vector calls: IRQ 0, the timer, hooked by timer_int8.
INT_IRQ7          	equ	0Fh	; Interrupt number in al for the set vector calls of the EOI-only handler int0f_handler / the saved old_int0f vector.
INT_DOS           	equ	21h	; DOS services interrupt, called with ah = 25h/35h (vectors) or 09h (print string).
IVT_INT08_OFF     	equ	20h	; Offset word of the int 8 vector in segment 0 (8 * 4): gets offset _timer_int8.
IVT_INT08_SEG     	equ	22h	; Segment word of the int 8 vector in segment 0 (8 * 4 + 2): gets _TEXT.
IVT_INT0F_OFF     	equ	3Ch	; Offset word of the int 0Fh vector in segment 0 (0Fh * 4): gets old_int0f_off.
IVT_INT0F_SEG     	equ	3Eh	; Segment word of the int 0Fh vector in segment 0 (0Fh * 4 + 2): gets old_int0f_seg.
PIC_EOI           	equ	20h	; End-of-interrupt command written to the interrupt controller port 20h by the handlers.
PIT_CMD_CH0_LATCH 	equ	6h	; PIT command written to 43h by pit_measure before the two reads of port 40h: latch the channel 0 count.
PIT_CMD_CH0_SQUARE	equ	36h	; PIT command 36h written to 43h by pit_set_divisor: channel 0, low/high byte, mode 3.
PIT_DIV_500HZ     	equ	951h	; PIT channel 0 divisor set by pit_set_500hz: 1193182 / 2385 = 500 Hz, the rate the tick channels divide.
PORT_PIC_CMD      	equ	20h	; Master interrupt controller command port: the handlers write the EOI to it.
PORT_PIT_CH0      	equ	40h	; PIT channel 0 data port: the timer divisor is written low then high; pit_measure reads the count from it.
PORT_PIT_CMD      	equ	43h	; PIT mode/command port: the command byte is written here before the divisor bytes.
TICK_CHAN_COUNT   	equ	6h	; Number of 8-byte tick channels walked by timer_int8 and cleared by timer_install.
TICK_BIOS_HZ      	equ	12h	; Default rate of tick channel 0, which chains to the old int 8: 18 per second, the BIOS rate.
TICK_BASE_HZ      	equ	1F4h	; The interrupt rate each tick channel accumulates against: a handler runs when rate + accumulator reaches 500; rates of 500 or more are refused.
; A tick channel: six of them at tick_channels, walked by timer_int8 every 1/500 s (a STRUC;
; the fields are plain offsets, as the equ lines they replace were).
TICKCH		struc
TICKCH_RATE	dw	?	; +0: handler calls per second (0: the channel is free); added to the accumulator each interrupt
TICKCH_ACCUM	dw	?	; +2: accumulator word, rate added each interrupt and kept modulo 500
TICKCH_HANDLER_SEG	dw	?	; +4: segment of the handler (pushed first for the trampoline; stored from dx)
TICKCH_HANDLER_OFF	dw	?	; +6: offset of the handler (pushed second; stored from cx)
TICKCH		ends
TICKCH_SIZE	equ	size TICKCH	; 8: bx advances by it in the timer_int8 loop
; A timeout slot: four of them at _timeout_slots, counted by channel 0's handler every tick.
TMOSLOT		struc
TMO_COUNT	dw	?	; +0: ticks counted so far; FFFFh: the slot is free (not counting)
TMO_LIMIT	dw	?	; +2: the handler is called when the count reaches it
TMO_HANDLER	dd	?	; +4: far pointer to the handler, called with call dword ptr
TMOSLOT		ends

		JUMPS
		LOCALS
		.model	compact

		.data
		public	_tick_channels, _timeout_slots, _tick_channels_ptr, _tick_counters
; The data segment opens with far pointers to the two channel setters and the 500 Hz
; divisor 0951h: unlabelled, no reader found.
		dd	_tick_chan_start	; the two channel setters (near procs, far pointers)
		dd	_tick_chan_stop
		dw	PIT_DIV_500HZ
_tick_channels		dw	24 dup (0)	; 6 tick channels of 8 bytes: rate, accumulator, handler (segment at +4, offset at +6)
_tick_channels_ptr	dd	_tick_channels		; far pointer to the channel table
old_int8_off	dw	0000h	; old int 8 vector (offset, segment)
old_int8_seg	dw	0000h
timer_installed	db	00h	; nonzero while the timer driver is installed
int8_depth	db	00h	; int 8 reentry depth
pit_div_measured	dw	0000h	; PIT divisor measured at install
old_int0f_off	dw	0000h	; old int 0Fh vector (offset, segment)
old_int0f_seg	dw	0000h
pit_div_in_use	dw	0000h	; PIT divisor in use
pit_div_by_rate	dw	00EFh	; PIT divisors by rate index
pit_div_by_rate_1	dw	009Fh
pit_div_by_rate_2	dw	0077h
pit_div_by_rate_3	dw	0050h
pit_div_by_rate_4	dw	003Eh
pit_div_by_rate_5	dw	003Eh
pit_div_by_rate_6	dw	003Eh
pit_div_by_rate_7	dw	003Eh
pit_div_by_rate_8	dw	003Eh
pit_div_by_rate_9	dw	003Ch
pit_div_by_rate_10	dw	003Ch
pit_div_by_rate_11	dw	003Ch
_tick_counters	dw	0000h	; tick counter 0 (of the 16-word counter table)
tick_counter_1	dw	0000h	; tick counter 1
		dw	14 dup (0)	; tick counters 2-15
_timeout_slots		dw	16 dup (0)	; 4 timeout slots of 8 bytes: count (-1 off), limit, callback (far)

		.code
		public	_timer_int8
; int 8 handler: advance the six tick channels; for each channel whose accumulator reaches
; 500, push its handler's address and the trampoline tick_trampoline above the interrupted cs:ip.
; Then EOI, restore the flags and retf: through each tick_trampoline in turn (the last channel
; queued runs first) and at the end into the interrupted code.
_timer_int8:
		pop	word ptr cs:int8_ret_off
		pop	word ptr cs:int8_ret_seg
		pop	word ptr cs:int8_save_flags
		push	word ptr cs:int8_ret_seg
		push	word ptr cs:int8_ret_off
		mov	cs:int8_save_ax,ax
		mov	cs:int8_save_bx,bx
		mov	cs:int8_save_cx,cx
		mov	cs:int8_save_dx,dx
		mov	ax,ds
		mov	cs:int8_save_ds,ax
		mov	ax,DGROUP
		mov	ds,ax
		lds	bx,dword ptr _tick_channels_ptr
		mov	cx,TICK_CHAN_COUNT
int8_chan_loop:	; one channel: its rate is added to its accumulator; at TICK_BASE_HZ or more the base is taken off and the handler's far address is pushed, with tick_trampoline's far address on top of it
		mov	ax,[bx]
		add	ax,[bx+TICKCH_ACCUM]
		cmp	ax,TICK_BASE_HZ
		jl	short int8_chan_next
		sub	ax,TICK_BASE_HZ
		push	word ptr [bx+TICKCH_HANDLER_SEG]
		push	word ptr [bx+TICKCH_HANDLER_OFF]
		mov	dx,_TEXT
		push	dx
		mov	dx,offset tick_trampoline
		push	dx
int8_chan_next:	; store the accumulator; the next channel
		mov	[bx+TICKCH_ACCUM],ax
		add	bx,TICKCH_SIZE
		loop	int8_chan_loop
		mov	ax,cs:int8_save_ds
		mov	ds,ax
		mov	bx,cs:int8_save_bx
		mov	cx,cs:int8_save_cx
		mov	dx,cs:int8_save_dx
		mov	al,PIC_EOI
		out	PORT_PIC_CMD,al
		mov	ax,cs:int8_save_flags
		push	ax
		popf
		mov	ax,cs:int8_save_ax
		retf
; Trampoline, runs BEFORE each queued handler: pops the handler's address, saves flags and
; registers, pushes the return to tick_handler_back and retfs into the handler with DS = DGROUP.
tick_trampoline:
		cli
		pop	word ptr cs:int8_ret_off
		pop	word ptr cs:int8_ret_seg
		pushf
		push	di
		push	si
		push	bp
		push	ds
		push	es
		push	ax
		push	bx
		push	cx
		push	dx
		mov	dx,_TEXT
		push	dx
		mov	dx,offset tick_handler_back
		push	dx
		push	word ptr cs:int8_ret_seg
		push	word ptr cs:int8_ret_off
		mov	ax,DGROUP
		mov	ds,ax
		sti
		inc	byte ptr int8_depth
		retf
; The handlers return here: restore what tick_trampoline saved, then retf to the next trampoline
; or to the interrupted code.
tick_handler_back:
		mov	ax,DGROUP
		mov	ds,ax
		dec	byte ptr int8_depth
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		popf
		sti
		retf
; cs: save area of the int 8 handler
int8_save_ax	dw	0000h	; ax
int8_save_bx	dw	0000h	; bx
int8_save_cx	dw	0000h	; cx
int8_save_dx	dw	0000h	; dx
int8_save_ds	dw	0000h	; ds
int8_save_flags	dw	0000h	; flags
int8_ret_off	dw	0000h	; offset: the interrupted ip in _timer_int8, the handler's in tick_trampoline
int8_ret_seg	dw	0000h	; segment, likewise

; Install the timer driver: measure the PIT, clear the channels, set the
; old-int-8 chain (channel 0) and the counter tick (channel 1), hook int 8.
		public	_timer_install
_timer_install	proc	near
		mov	al,timer_installed
		xor	ah,ah
		and	al,al
		je	short tinst_do
		jmp	tinst_done
tinst_do:	; not installed yet: measure the PIT divisor
		call	_pit_measure
		mov	pit_div_measured,ax
		mov	cx,6
tinst_clear_chans:	; channels 5 down to 0: rate 0
		push	cx
		mov	ax,0
		mov	bx,cx
		dec	bx
		call	_tick_slot_set
		pop	cx
		loop	tinst_clear_chans
		mov	bx,offset DGROUP:_tick_counters
		mov	cx,10h
		xor	ax,ax
tinst_clear_counters:	; the 16 counters to 0
		mov	[bx],ax
		add	bx,2
		loop	tinst_clear_counters
		mov	bx,offset DGROUP:_timeout_slots
		mov	cx,10h
		mov	ax,0FFFFh
tinst_clear_timeouts:	; 16 words of _timeout_slots to FFFFh
		mov	[bx],ax
		add	bx,2
		loop	tinst_clear_timeouts
		mov	cx,TICK_BIOS_HZ
		mov	ax,pit_div_measured
		and	ax,ax
		je	short tinst_set_chans
		cmp	ax,0F800h
		jae	short tinst_set_chans
		cmp	ax,PIT_DIV_500HZ
		jb	short tinst_set_chans
		mov	cx,ax
		shr	cx,1
		shr	cx,1
		mov	ax,0FFFFh
		xor	dx,dx
		div	cx
		add	ax,ax
		mov	cx,ax
		add	ax,ax
		add	ax,ax
		add	ax,ax
		add	ax,cx
		shr	ax,1
		shr	ax,1
		mov	cx,ax
tinst_set_chans:	; cx = the rate of channel 0, which chains to the old int 8; channel 1, the counters, gets 32h (50) a second
		mov	ax,cx
		mov	bx,0
		mov	dx,_TEXT
		mov	cx,offset tick_chain_old_int8
		call	_tick_slot_set
		mov	ax,32h
		mov	bx,1
		mov	dx,_TEXT
		mov	cx,offset tick_counters_tick
		call	_tick_slot_set
		push	es
		mov	ah,DOS_GET_VECTOR
		mov	al,INT_TIMER
		int	INT_DOS
		mov	old_int8_off,bx
		mov	bx,es
		mov	old_int8_seg,bx
		pop	es
		mov	ax,1
		mov	timer_installed,al
		pushf
		cli
		push	ds
		mov	ax,_TEXT
		mov	ds,ax
		mov	dx,offset _timer_int8
		mov	ah,DOS_SET_VECTOR
		mov	al,INT_TIMER
		int	INT_DOS
		pop	ds
		popf
		call	_pit_set_500hz
		push	es
		mov	ax,350Fh
		int	INT_DOS
		mov	old_int0f_off,bx
		mov	bx,es
		mov	old_int0f_seg,bx
		pop	es
		mov	ax,1
tinst_done:	; return: ax = 1 after an install, the flag itself if it was installed already
		ret
_timer_install	endp

; Program PIT channel 0 with divisor 0951h.
		public	_pit_set_500hz
_pit_set_500hz	proc	near
		mov	ax,PIT_DIV_500HZ
		call	_pit_set_divisor
		ret
_pit_set_500hz	endp

; Remove the timer driver: restore int 0Fh (note: the original never issues
; the int 21h for it), the PIT divisor and int 8.
		public	_timer_remove
_timer_remove	proc	near
		mov	al,timer_installed
		xor	ah,ah
		and	al,al
		je	short tremove_done
		push	ds
		lds	dx,dword ptr old_int0f_off
		mov	ah,DOS_SET_VECTOR
		mov	al,INT_IRQ7
		pop	ds
		mov	ax,pit_div_measured
		call	_pit_set_divisor
		push	ds
		lds	dx,dword ptr old_int8_off
		mov	ah,DOS_SET_VECTOR
		mov	al,INT_TIMER
		int	INT_DOS
		pop	ds
		mov	ax,0
		mov	timer_installed,al
		mov	ax,1
tremove_done:	; return
		ret
_timer_remove	endp

; C entry of _tick_chan_start: (channel, rate, far handler).
		public	_timer_chan_start
; stack arguments of _timer_chan_start
a_channel	=	4	; tick channel number
a_rate	=	6	; handler calls per second
a_handler	=	8	; far pointer to the handler
_timer_chan_start	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+a_channel]
		mov	ax,[bp+a_rate]
		push	ds
		lds	cx,[bp+a_handler]
		mov	dx,ds
		pop	ds
		pop	bp
_timer_chan_start	endp

; Start channel bx (0-3, as 2-5) at rate ax (<500) with handler dx:cx.
		public	_tick_chan_start
_tick_chan_start	proc	near
		and	bx,bx
		js	short chstart_done
		cmp	bx,4
		jge	short chstart_done
		add	bx,2
		and	ax,ax
		js	short chstart_done
		cmp	ax,TICK_BASE_HZ
		jge	short chstart_done
		call	_tick_slot_set
		mov	ax,1
		ret
chstart_done:	; a channel or a rate out of range: return 0
		xor	ax,ax
		ret
_tick_chan_start	endp

; C entry of _tick_chan_stop.
		public	_timer_chan_stop
; stack arguments of _timer_chan_stop
a_channel	=	4	; tick channel number
_timer_chan_stop	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_channel]
		pop	bp
_timer_chan_stop	endp

; Stop channel ax (0-3).
		public	_tick_chan_stop
_tick_chan_stop	proc	near
		mov	bx,ax
		and	bx,bx
		js	short chstop_done
		cmp	bx,4
		jge	short chstop_done
		add	bx,2
		xor	ax,ax
		mov	cx,ax
		mov	dx,ax
		call	_tick_slot_set
		mov	ax,1
		ret
chstop_done:	; a channel out of range: return 0
		xor	ax,ax
		ret
_tick_chan_stop	endp

; Rate of channel (arg) 0-3.
		public	_timer_chan_rate
; stack arguments of _timer_chan_rate
a_channel	=	4	; tick channel number, 0-3
_timer_chan_rate	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_channel]
		pop	bp
		mov	bx,ax
		and	bx,bx
		js	short chrate_done
		cmp	bx,4
		jge	short chrate_done
		add	bx,2
		add	bx,bx
		add	bx,bx
		add	bx,bx
		add	bx,offset DGROUP:_tick_channels
		mov	ax,[bx]
		ret
chrate_done:	; a channel out of range: return 0
		xor	ax,ax
		ret
_timer_chan_rate	endp

; Set channel bx: rate ax, count 0, handler dx:cx.
		public	_tick_slot_set
_tick_slot_set	proc	near
		add	bx,bx
		add	bx,bx
		add	bx,bx
		add	bx,offset DGROUP:_tick_channels
		mov	[bx+TICKCH_RATE],ax
		xor	ax,ax
		mov	[bx+TICKCH_ACCUM],ax
		mov	[bx+TICKCH_HANDLER_OFF],cx
		mov	[bx+TICKCH_HANDLER_SEG],dx
		ret
; Channel 0 handler: chain to the old int 8.
tick_chain_old_int8:
		pushf
		call	dword ptr old_int8_off
		retf
; Channel 1 handler: bump the 16 counters and run the timeout slots.
tick_counters_tick:
		mov	bx,offset DGROUP:_tick_counters
		mov	cx,10h
ctick_counter_next:	; one more on each of the 16 counters
		inc	word ptr [bx]
		add	bx,2
		loop	ctick_counter_next
		mov	cx,4
		mov	bx,offset DGROUP:_timeout_slots
ctick_timeout_loop:	; four timeout slots. A count of FFFFh is a slot not armed; else the count goes up by one, and the slot fires when the count before was at its limit or past it
		mov	ax,[bx+TMO_COUNT]
		cmp	ax,0FFFFh
		je	short ctick_timeout_next
		inc	word ptr [bx+TMO_COUNT]
		cmp	ax,[bx+TMO_LIMIT]
		jge	short ctick_timeout_fire
ctick_timeout_next:	; the next slot
		add	bx,size TMOSLOT
		loop	ctick_timeout_loop
		retf
ctick_timeout_fire:	; disarm the slot (count FFFFh) and call its handler far
		mov	ax,0FFFFh
		mov	[bx+TMO_COUNT],ax
		push	cx
		push	bx
		call	dword ptr [bx+TMO_HANDLER]
		pop	bx
		pop	cx
		jmp	ctick_timeout_next
_tick_slot_set	endp

; Set counter (arg) 0-13 (as 2-15) to value.
		public	_tick_counter_set
; stack arguments of _tick_counter_set
a_counter	=	4	; counter number, 0-13
a_value	=	6	; the value to store
_tick_counter_set	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_counter]
		mov	cx,[bp+a_value]
		pop	bp
		and	ax,ax
		js	short cset_done
		cmp	ax,0Eh
		jge	short cset_done
		add	ax,2
		add	ax,ax
		mov	bx,offset DGROUP:_tick_counters
		add	bx,ax
; original's bug: bp was popped above, so this reads through the caller's bp; harmless,
; ax is overwritten below.
		mov	ax,[bp+a_value]
		mov	[bx],cx
		mov	ax,1
		ret
cset_done:	; a counter out of range: return 0
		xor	ax,ax
		ret
_tick_counter_set	endp

; Read counter (arg) 0-13.
		public	_tick_counter_get
; stack arguments of _tick_counter_get
a_counter	=	4	; counter number, 0-13
_tick_counter_get	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_counter]
		pop	bp
		and	ax,ax
		js	short cget_done
		cmp	ax,0Eh
		jge	short cget_done
		add	ax,2
		add	ax,ax
		mov	bx,offset DGROUP:_tick_counters
		add	bx,ax
		mov	ax,[bx]
		ret
cget_done:	; a counter out of range: return 0
		xor	ax,ax
		ret
_tick_counter_get	endp

; Wait until counter 0 is above (arg) (unsigned), then clear it.
		public	_tick_sync
; stack arguments of _tick_sync
a_ticks	=	4	; wait until counter 0 is above this
_tick_sync	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_ticks]
		pop	bp
tsync_wait:	; wait while counter 0 is not above the argument
		mov	bx,_tick_counters
		cmp	ax,bx
		jae	tsync_wait
		xor	ax,ax
		mov	_tick_counters,ax
		ret
; dead code: nothing reaches this (it would return counter 0).
		mov	ax,_tick_counters
		ret
_tick_sync	endp

; Clear counter 1 and wait until it reaches (arg) (signed compare).
		public	_tick_delay
; stack arguments of _tick_delay
a_ticks	=	4	; wait until counter 1 reaches this
_tick_delay	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_ticks]
		pop	bp
		xor	bx,bx
		mov	tick_counter_1,bx
tdelay_wait:	; wait while the argument is greater than counter 1 (a signed compare)
		cmp	ax,tick_counter_1
		jg	tdelay_wait
		ret
_tick_delay	endp

; Arm timeout slot (arg) 0-3 with a limit and a far callback.
		public	_timeout_set
; stack arguments of _timeout_set
a_slot	=	4	; timeout slot number, 0-3
a_limit	=	6	; ticks until the handler is called
a_handler	=	8	; far pointer to the handler
_timeout_set	proc	near
		push	bp
		mov	bp,sp
		mov	bx,offset DGROUP:_timeout_slots
		mov	ax,[bp+a_slot]
		and	ax,ax
		js	short tmo_set_fail
		cmp	ax,4
		jge	short tmo_set_fail
		add	ax,ax
		add	ax,ax
		add	ax,ax
		add	bx,ax
		mov	ax,[bp+a_limit]
		mov	[bx+TMO_LIMIT],ax
		xor	ax,ax
		mov	[bx+TMO_COUNT],ax
		push	es
		les	ax,[bp+a_handler]
		mov	word ptr [bx+TMO_HANDLER],ax
		mov	ax,es
		mov	word ptr [bx+TMO_HANDLER+2],ax
		pop	es
		mov	ax,1
		pop	bp
		ret
tmo_set_fail:	; return 0: not armed
		xor	ax,ax
		pop	bp
		ret
_timeout_set	endp

; Disarm timeout slot (arg).
		public	_timeout_cancel
; stack arguments of _timeout_cancel
a_slot	=	4	; timeout slot number
_timeout_cancel	proc	near
		push	bp
		mov	bp,sp
		mov	bx,offset DGROUP:_timeout_slots
		mov	ax,[bp+a_slot]
		and	ax,ax
		js	short tmo_cancel_fail
		cmp	ax,4
		jge	short tmo_cancel_fail
		add	ax,ax
		add	ax,ax
		add	ax,ax
		add	bx,ax
		mov	ax,0FFFFh
		mov	[bx+TMO_LIMIT],ax
		mov	[bx+TMO_COUNT],ax
		mov	ax,1
		pop	bp
		ret
tmo_cancel_fail:	; return 0: nothing disarmed
		xor	ax,ax
		pop	bp
		ret
_timeout_cancel	endp

; I/O delay: nested calls.
		public	_pit_io_delay
_pit_io_delay	proc	near
		call	_pit_io_delay_2
_pit_io_delay	endp

; Second level of the I/O delay: calls the third, then falls into it.
		public	_pit_io_delay_2
_pit_io_delay_2	proc	near
		call	_pit_io_delay_3
_pit_io_delay_2	endp

; Third level of the I/O delay: calls the ret below, then falls into it.
		public	_pit_io_delay_3
_pit_io_delay_3	proc	near
		call	_pit_io_delay_ret
_pit_io_delay_3	endp

; The bare ret that ends every level of the I/O delay.
		public	_pit_io_delay_ret
_pit_io_delay_ret	proc	near
		ret
_pit_io_delay_ret	endp

; Program PIT channel 0, mode 3, with divisor ax.
		public	_pit_set_divisor
_pit_set_divisor	proc	near
		push	ax
		mov	al,PIT_CMD_CH0_SQUARE
		out	PORT_PIT_CMD,al
		call	_pit_io_delay
		pop	ax
		out	PORT_PIT_CH0,al
		call	_pit_io_delay
		mov	al,ah
		out	PORT_PIT_CH0,al
		call	_pit_io_delay
		ret
_pit_set_divisor	endp

; Measure PIT channel 0: highest count seen over 25 reads.
		public	_pit_measure
_pit_measure	proc	near
		push	bx
		push	cx
		mov	cx,19h
		xor	bx,bx
		mov	al,PIT_CMD_CH0_LATCH
		out	PORT_PIT_CMD,al
		call	_pit_io_delay
pitm_read:	; read channel 0, the low byte (ah) then the high byte (al), 25 times; a high byte below the last one is read again without counting
		cli
		in	al,PORT_PIT_CH0
		mov	ah,al
		call	_pit_io_delay
		in	al,PORT_PIT_CH0
		sti
		cmp	al,bh
		jb	pitm_read
		jne	short pitm_keep_high
		cmp	bl,ah
		jae	short pitm_next
pitm_keep_high:	; bl = this low byte: when the high byte has changed, or the low byte is above the one kept
		mov	bl,ah
pitm_next:	; bh = this high byte; at the end ax = bx
		mov	bh,al
		loop	pitm_read
		mov	ax,bx
		pop	cx
		pop	bx
		ret
_pit_measure	endp

; C entry of _tick_int8_replace: (rate index, far int 8 handler).
		public	_timer_int8_replace
_timer_int8_replace	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		mov	dx,[bp+8]
		mov	cx,[bp+6]
		call	_tick_int8_replace
		pop	bp
		ret
_timer_int8_replace	endp

; Replace int 8 with dx:cx and run the PIT at rate index ax; the int 0Fh vector is
; saved and pointed at int0f_handler. Does nothing unless the timer driver is installed.
		public	_tick_int8_replace
_tick_int8_replace	proc	near
		push	es
		push	ds
		push	ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	al,timer_installed
		and	al,al
		pop	ax
		je	short int8rep_done
		pushf
		cli
		push	ax
		push	ds
		mov	ds,dx
		mov	dx,cx
		mov	ah,DOS_SET_VECTOR
		mov	al,INT_TIMER
		int	INT_DOS
		pop	ds
		mov	ax,350Fh
		int	INT_DOS
		mov	old_int0f_off,bx
		mov	bx,es
		mov	old_int0f_seg,bx
		push	ds
		mov	ax,_TEXT
		mov	ds,ax
		mov	dx,offset int0f_handler
		mov	ah,DOS_SET_VECTOR
		mov	al,INT_IRQ7
		int	INT_DOS
		pop	ds
		pop	ax
		mov	bx,offset DGROUP:pit_div_by_rate
		add	ax,ax
		add	bx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,[bx]
		pop	ds
		mov	pit_div_in_use,ax
		call	_pit_set_divisor
		popf
int8rep_done:	; restore and return
		pop	ds
		pop	es
		ret
; dead code: nothing reaches this. It undoes _tick_int8_replace: PIT back to 500 Hz, and
; int 8 (_timer_int8) and the saved int 0Fh vector written straight into the vector table.
		pushf
		cli
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		call	_pit_set_500hz
		xor	bx,bx
		mov	ds,bx
		mov	ax,_TEXT
		mov	[bx+IVT_INT08_SEG],ax
		mov	ax,offset _timer_int8
		mov	[bx+IVT_INT08_OFF],ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,old_int0f_off
		xor	bx,bx
		mov	ds,bx
		mov	[bx+IVT_INT0F_OFF],ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,old_int0f_seg
		xor	bx,bx
		mov	ds,bx
		mov	[bx+IVT_INT0F_SEG],ax
		xor	bx,bx
		pop	ds
		popf
		ret
; int 0Fh handler: EOI only.
int0f_handler:
		push	ax
		mov	al,PIC_EOI
		out	PORT_PIC_CMD,al
		pop	ax
		iret
_tick_int8_replace	endp
		end
