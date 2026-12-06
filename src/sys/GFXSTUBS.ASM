; /* target: GFXSTUBS */
; /* opts: /ml */
; Linked into the C code's _TEXT (0x7B4A-0x808C):
;  - C-callable stubs: stack arguments loaded into registers, then a far call
;    into segment 0AB9h (and one into 0C28h);
;  - a PIT timer driver: an int 8 handler that runs six tick channels
;    (0: chain to the old int 8, 1: the 16-word counter table and four
;    timeout slots, 2-5: set by callers with _tick_chan_start/_tick_chan_stop);
;  - an int 0Fh handler used while the PIT is reprogrammed.
; DS is loaded with DGROUP by hand; the handlers keep their registers in cs: words.
		JUMPS
		LOCALS
		.model	compact

		extrn	_key_test:near
		extrn	_kbd_flush:near
		extrn	_rect_fill_far:far
		extrn	_gfx_nop_far:far
		extrn	_rect_queue_clear_far:far
		extrn	_palette_store_far:far
		extrn	_gfx_mode_set_far:far
		extrn	_palette_table_set_far:far
		extrn	_screen_pages_init_far:far
		extrn	_palette_apply_far:far
		extrn	_video_menu_far:far
		extrn	_page_flip_far:far
		extrn	_rect_queue_add_far:far
		extrn	_unpack_chunks_far:far

		.data
		public	_tick_channels, _timeout_slots, _tick_channels_ptr, _tick_counters
; The data segment opens with far pointers to the two channel setters and the 500 Hz
; divisor 0951h: unlabelled, no reader found.
		dd	_tick_chan_start	; the two channel setters (near procs, far pointers)
		dd	_tick_chan_stop
		dw	0951h
_tick_channels		dw	24 dup (0)	; 6 tick channels of 8 bytes: rate, accumulator, handler (segment at +4, offset at +6)
_tick_channels_ptr	dd	_tick_channels		; far pointer to the channel table
_g_54D0	dw	0000h	; old int 8 vector (offset, segment)
_g_54D2	dw	0000h
_g_54D4	db	00h	; nonzero while the timer driver is installed
_g_54D5	db	00h	; int 8 reentry depth
_g_54D6	dw	0000h	; PIT divisor measured at install
_g_54D8	dw	0000h	; old int 0Fh vector (offset, segment)
_g_54DA	dw	0000h
_g_54DC	dw	0000h	; PIT divisor in use
_g_54DE	dw	00EFh	; PIT divisors by rate index
_g_54E0	dw	009Fh
_g_54E2	dw	0077h
_g_54E4	dw	0050h
_g_54E6	dw	003Eh
_g_54E8	dw	003Eh
_g_54EA	dw	003Eh
_g_54EC	dw	003Eh
_g_54EE	dw	003Eh
_g_54F0	dw	003Ch
_g_54F2	dw	003Ch
_g_54F4	dw	003Ch
_tick_counters	dw	0000h	; tick counter 0 (of the 16-word counter table)
_g_54F8	dw	0000h	; tick counter 1
		dw	14 dup (0)	; tick counters 2-15
_timeout_slots		dw	16 dup (0)	; 4 timeout slots of 8 bytes: count (-1 off), limit, callback (far)

		.code
; Stubs: C arguments into registers, then the far routine of segment 0AB9h (0C28h for _unpack_chunks).
; rect_fill(two words): dx:ax = the argument, calls _rect_fill_far.
		public	_rect_fill
_rect_fill	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _rect_fill_far
		ret
_rect_fill	endp

; unpack_chunks(three two-word arguments): di:si, bx:ax, dx:cx, calls UNPACK's _unpack_chunks_far.
		public	_unpack_chunks
_unpack_chunks	proc	near
		push	bp
		mov	bp,sp
		mov	di,[bp+6]
		mov	si,[bp+4]
		mov	bx,[bp+0Ah]
		mov	ax,[bp+8]
		mov	dx,[bp+0Eh]
		mov	cx,[bp+0Ch]
		pop	bp
		call	far ptr _unpack_chunks_far
		ret
_unpack_chunks	endp

; gfx_nop(two words): dx:ax = the argument, calls _gfx_nop_far.
		public	_gfx_nop
_gfx_nop	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _gfx_nop_far
		ret
_gfx_nop	endp

; rect_queue_clear(n): bx = the argument, calls _rect_queue_clear_far.
		public	_rect_queue_clear
_rect_queue_clear	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _rect_queue_clear_far
		ret
_rect_queue_clear	endp

; palette_store(two words, n): dx:ax and bx, calls _palette_store_far. The second ret is never reached.
		public	_palette_store
_palette_store	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		mov	bx,[bp+8]
		pop	bp
		call	far ptr _palette_store_far
		ret
		ret
_palette_store	endp

; gfx_mode_set(): calls _gfx_mode_set_far, no arguments.
		public	_gfx_mode_set
_gfx_mode_set	proc	near
		call	far ptr _gfx_mode_set_far
		ret
_gfx_mode_set	endp

; palette_table_set(two words): dx:ax = the argument, calls _palette_table_set_far.
		public	_palette_table_set
_palette_table_set	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _palette_table_set_far
		ret
_palette_table_set	endp

; screen_pages_init(n): cl = the argument's low byte, calls _screen_pages_init_far.
		public	_screen_pages_init
_screen_pages_init	proc	near
		push	bp
		mov	bp,sp
		mov	cl,[bp+4]
		pop	bp
		call	far ptr _screen_pages_init_far
		ret
_screen_pages_init	endp

; palette_apply(n): bx = the argument, calls _palette_apply_far.
		public	_palette_apply
_palette_apply	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _palette_apply_far
		ret
_palette_apply	endp

; video_menu(): calls _video_menu_far, no arguments.
		public	_video_menu
_video_menu	proc	near
		call	far ptr _video_menu_far
		ret
_video_menu	endp

; page_flip(n): bx = the argument, calls _page_flip_far.
		public	_page_flip
_page_flip	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	far ptr _page_flip_far
		ret
_page_flip	endp

; rect_queue_add(two words): dx:ax = the argument, calls _rect_queue_add_far.
		public	_rect_queue_add
_rect_queue_add	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _rect_queue_add_far
		ret
_rect_queue_add	endp

; Far entries for the keyboard routines of JOYKEY: _key_test here, _kbd_flush below.
		public	_key_test_retf
_key_test_retf	proc	near
		call	_key_test
		retf
_key_test_retf	endp

; Far entry of _kbd_flush. The int 8 handler and its trampolines follow inside this proc.
		public	_kbd_flush_retf
_kbd_flush_retf	proc	near
		call	_kbd_flush
		retf
; int 8 handler: advance the six tick channels; for each channel whose accumulator reaches
; 500, push its handler's address and the trampoline tick_trampoline above the interrupted cs:ip.
; Then EOI, restore the flags and retf: through each tick_trampoline in turn (the last channel
; queued runs first) and at the end into the interrupted code.
int8_handler:
		pop	word ptr cs:v_7CDA
		pop	word ptr cs:v_7CDC
		pop	word ptr cs:v_7CD8
		push	word ptr cs:v_7CDC
		push	word ptr cs:v_7CDA
		mov	cs:v_7CCE,ax
		mov	cs:v_7CD0,bx
		mov	cs:v_7CD2,cx
		mov	cs:v_7CD4,dx
		mov	ax,ds
		mov	cs:v_7CD6,ax
		mov	ax,DGROUP
		mov	ds,ax
		lds	bx,dword ptr _tick_channels_ptr
		mov	cx,6
int8_chan_loop:
		mov	ax,[bx]
		add	ax,[bx+2]
		cmp	ax,1F4h
		jl	short int8_chan_next
		sub	ax,1F4h
		push	word ptr [bx+4]
		push	word ptr [bx+6]
		mov	dx,_TEXT
		push	dx
		mov	dx,offset tick_trampoline
		push	dx
int8_chan_next:
		mov	[bx+2],ax
		add	bx,8
		loop	int8_chan_loop
		mov	ax,cs:v_7CD6
		mov	ds,ax
		mov	bx,cs:v_7CD0
		mov	cx,cs:v_7CD2
		mov	dx,cs:v_7CD4
		mov	al,20h
		out	20h,al
		mov	ax,cs:v_7CD8
		push	ax
		popf
		mov	ax,cs:v_7CCE
		retf
; Trampoline, runs BEFORE each queued handler: pops the handler's address, saves flags and
; registers, pushes the return to tick_handler_back and retfs into the handler with DS = DGROUP.
tick_trampoline:
		cli
		pop	word ptr cs:v_7CDA
		pop	word ptr cs:v_7CDC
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
		push	word ptr cs:v_7CDC
		push	word ptr cs:v_7CDA
		mov	ax,DGROUP
		mov	ds,ax
		sti
		inc	byte ptr _g_54D5
		retf
; The handlers return here: restore what tick_trampoline saved, then retf to the next trampoline
; or to the interrupted code.
tick_handler_back:
		mov	ax,DGROUP
		mov	ds,ax
		dec	byte ptr _g_54D5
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
v_7CCE	dw	0000h	; ax
v_7CD0	dw	0000h	; bx
v_7CD2	dw	0000h	; cx
v_7CD4	dw	0000h	; dx
v_7CD6	dw	0000h	; ds
v_7CD8	dw	0000h	; flags
v_7CDA	dw	0000h	; offset: the interrupted ip in int8_handler, the handler's in tick_trampoline
v_7CDC	dw	0000h	; segment, likewise
_kbd_flush_retf	endp

; Install the timer driver: measure the PIT, clear the channels, set the
; old-int-8 chain (channel 0) and the counter tick (channel 1), hook int 8.
		public	_timer_install
_timer_install	proc	near
		mov	al,_g_54D4
		xor	ah,ah
		and	al,al
		je	short tinst_do
		jmp	tinst_done
tinst_do:
		call	_pit_measure
		mov	_g_54D6,ax
		mov	cx,6
tinst_clear_chans:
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
tinst_clear_counters:
		mov	[bx],ax
		add	bx,2
		loop	tinst_clear_counters
		mov	bx,offset DGROUP:_timeout_slots
		mov	cx,10h
		mov	ax,0FFFFh
tinst_clear_timeouts:
		mov	[bx],ax
		add	bx,2
		loop	tinst_clear_timeouts
		mov	cx,12h
		mov	ax,_g_54D6
		and	ax,ax
		je	short tinst_set_chans
		cmp	ax,0F800h
		jae	short tinst_set_chans
		cmp	ax,951h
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
tinst_set_chans:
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
		mov	ah,35h
		mov	al,8
		int	21h
		mov	_g_54D0,bx
		mov	bx,es
		mov	_g_54D2,bx
		pop	es
		mov	ax,1
		mov	_g_54D4,al
		pushf
		cli
		push	ds
		mov	ax,_TEXT
		mov	ds,ax
		mov	dx,offset int8_handler
		mov	ah,25h
		mov	al,8
		int	21h
		pop	ds
		popf
		call	_pit_set_500hz
		push	es
		mov	ax,350Fh
		int	21h
		mov	_g_54D8,bx
		mov	bx,es
		mov	_g_54DA,bx
		pop	es
		mov	ax,1
tinst_done:
		ret
_timer_install	endp

; Program PIT channel 0 with divisor 0951h.
		public	_pit_set_500hz
_pit_set_500hz	proc	near
		mov	ax,951h
		call	_pit_set_divisor
		ret
_pit_set_500hz	endp

; Remove the timer driver: restore int 0Fh (note: the original never issues
; the int 21h for it), the PIT divisor and int 8.
		public	_timer_remove
_timer_remove	proc	near
		mov	al,_g_54D4
		xor	ah,ah
		and	al,al
		je	short tremove_done
		push	ds
		lds	dx,dword ptr _g_54D8
		mov	ah,25h
		mov	al,0Fh
		pop	ds
		mov	ax,_g_54D6
		call	_pit_set_divisor
		push	ds
		lds	dx,dword ptr _g_54D0
		mov	ah,25h
		mov	al,8
		int	21h
		pop	ds
		mov	ax,0
		mov	_g_54D4,al
		mov	ax,1
tremove_done:
		ret
_timer_remove	endp

; C entry of _tick_chan_start: (channel, rate, far handler).
		public	_timer_chan_start
_timer_chan_start	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		mov	ax,[bp+6]
		push	ds
		lds	cx,[bp+8]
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
		cmp	ax,1F4h
		jge	short chstart_done
		call	_tick_slot_set
		mov	ax,1
		ret
chstart_done:
		xor	ax,ax
		ret
_tick_chan_start	endp

; C entry of _tick_chan_stop.
		public	_timer_chan_stop
_timer_chan_stop	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
chstop_done:
		xor	ax,ax
		ret
_tick_chan_stop	endp

; Rate of channel (arg) 0-3.
		public	_timer_chan_rate
_timer_chan_rate	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
chrate_done:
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
		mov	[bx],ax
		xor	ax,ax
		mov	[bx+2],ax
		mov	[bx+6],cx
		mov	[bx+4],dx
		ret
; Channel 0 handler: chain to the old int 8.
tick_chain_old_int8:
		pushf
		call	dword ptr _g_54D0
		retf
; Channel 1 handler: bump the 16 counters and run the timeout slots.
tick_counters_tick:
		mov	bx,offset DGROUP:_tick_counters
		mov	cx,10h
ctick_counter_next:
		inc	word ptr [bx]
		add	bx,2
		loop	ctick_counter_next
		mov	cx,4
		mov	bx,offset DGROUP:_timeout_slots
ctick_timeout_loop:
		mov	ax,[bx]
		cmp	ax,0FFFFh
		je	short ctick_timeout_next
		inc	word ptr [bx]
		cmp	ax,[bx+2]
		jge	short ctick_timeout_fire
ctick_timeout_next:
		add	bx,8
		loop	ctick_timeout_loop
		retf
ctick_timeout_fire:
		mov	ax,0FFFFh
		mov	[bx],ax
		push	cx
		push	bx
		call	dword ptr [bx+4]
		pop	bx
		pop	cx
		jmp	ctick_timeout_next
_tick_slot_set	endp

; Set counter (arg) 0-13 (as 2-15) to value.
		public	_tick_counter_set
_tick_counter_set	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		mov	cx,[bp+6]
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
		mov	ax,[bp+6]
		mov	[bx],cx
		mov	ax,1
		ret
cset_done:
		xor	ax,ax
		ret
_tick_counter_set	endp

; Read counter (arg) 0-13.
		public	_tick_counter_get
_tick_counter_get	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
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
cget_done:
		xor	ax,ax
		ret
_tick_counter_get	endp

; Wait until counter 0 is above (arg) (unsigned), then clear it.
		public	_tick_sync
_tick_sync	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
tsync_wait:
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
_tick_delay	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
		xor	bx,bx
		mov	_g_54F8,bx
tdelay_wait:
		cmp	ax,_g_54F8
		jg	tdelay_wait
		ret
_tick_delay	endp

; Arm timeout slot (arg) 0-3 with a limit and a far callback.
		public	_timeout_set
_timeout_set	proc	near
		push	bp
		mov	bp,sp
		mov	bx,offset DGROUP:_timeout_slots
		mov	ax,[bp+4]
		and	ax,ax
		js	short tmo_set_fail
		cmp	ax,4
		jge	short tmo_set_fail
		add	ax,ax
		add	ax,ax
		add	ax,ax
		add	bx,ax
		mov	ax,[bp+6]
		mov	[bx+2],ax
		xor	ax,ax
		mov	[bx],ax
		push	es
		les	ax,[bp+8]
		mov	[bx+4],ax
		mov	ax,es
		mov	[bx+6],ax
		pop	es
		mov	ax,1
		pop	bp
		ret
tmo_set_fail:
		xor	ax,ax
		pop	bp
		ret
_timeout_set	endp

; Disarm timeout slot (arg).
		public	_timeout_cancel
_timeout_cancel	proc	near
		push	bp
		mov	bp,sp
		mov	bx,offset DGROUP:_timeout_slots
		mov	ax,[bp+4]
		and	ax,ax
		js	short tmo_cancel_fail
		cmp	ax,4
		jge	short tmo_cancel_fail
		add	ax,ax
		add	ax,ax
		add	ax,ax
		add	bx,ax
		mov	ax,0FFFFh
		mov	[bx+2],ax
		mov	[bx],ax
		mov	ax,1
		pop	bp
		ret
tmo_cancel_fail:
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
		mov	al,36h
		out	43h,al
		call	_pit_io_delay
		pop	ax
		out	40h,al
		call	_pit_io_delay
		mov	al,ah
		out	40h,al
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
		mov	al,6
		out	43h,al
		call	_pit_io_delay
pitm_read:
		cli
		in	al,40h
		mov	ah,al
		call	_pit_io_delay
		in	al,40h
		sti
		cmp	al,bh
		jb	pitm_read
		jne	short pitm_keep_high
		cmp	bl,ah
		jae	short pitm_next
pitm_keep_high:
		mov	bl,ah
pitm_next:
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
		mov	al,_g_54D4
		and	al,al
		pop	ax
		je	short int8rep_done
		pushf
		cli
		push	ax
		push	ds
		mov	ds,dx
		mov	dx,cx
		mov	ah,25h
		mov	al,8
		int	21h
		pop	ds
		mov	ax,350Fh
		int	21h
		mov	_g_54D8,bx
		mov	bx,es
		mov	_g_54DA,bx
		push	ds
		mov	ax,_TEXT
		mov	ds,ax
		mov	dx,offset int0f_handler
		mov	ah,25h
		mov	al,0Fh
		int	21h
		pop	ds
		pop	ax
		mov	bx,offset DGROUP:_g_54DE
		add	ax,ax
		add	bx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,[bx]
		pop	ds
		mov	_g_54DC,ax
		call	_pit_set_divisor
		popf
int8rep_done:
		pop	ds
		pop	es
		ret
; dead code: nothing reaches this. It undoes _tick_int8_replace: PIT back to 500 Hz, and
; int 8 (int8_handler) and the saved int 0Fh vector written straight into the vector table.
		pushf
		cli
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		call	_pit_set_500hz
		xor	bx,bx
		mov	ds,bx
		mov	ax,_TEXT
		mov	[bx+22h],ax
		mov	ax,offset int8_handler
		mov	[bx+20h],ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_54D8
		xor	bx,bx
		mov	ds,bx
		mov	[bx+3Ch],ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_54DA
		xor	bx,bx
		mov	ds,bx
		mov	[bx+3Eh],ax
		xor	bx,bx
		pop	ds
		popf
		ret
; int 0Fh handler: EOI only.
int0f_handler:
		push	ax
		mov	al,20h
		out	20h,al
		pop	ax
		iret
_tick_int8_replace	endp
		end
