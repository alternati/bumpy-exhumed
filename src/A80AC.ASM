; /* target: A80AC */
; /* opts: /ml */
; Linked into the C code's _TEXT (0x80AC-0x927B): a MIDI/AdLib music player.
;  - two C-callable stubs that load dx:ax from the stack and far-call 0AB9h;
;  - a 1.2 KB work area in the code segment (0x80CC-0x85B4): event buffers,
;    channel state, and a note period table (words, high to low);
;  - MPU-401 routines (status 331h, data 330h, timeout 1388h polls) and
;    OPL2 routines (index 388h);
;  - a tick callback (_song_tick) hooked into the timer driver via _tick_chan_start.
; Generated from the EXE bytes by scratch/A80AC/gen2.py: labels Lxxxx are
; _TEXT offsets; the code keeps its state in cs: variables.
		JUMPS
		LOCALS
		.model	compact

		extrn	_tick_chan_start:near
		extrn	_tick_chan_stop:near
		extrn	_blit_mem_to_mem_far:far
		extrn	_blit_mem_to_page_far:far

		.data
_g_557A	db	000h
_g_557B	db	000h
_g_557C	db	001h
_g_557D	db	000h
_g_557E	db	001h
_g_557F	db	000h
_g_5580	db	000h
_g_5581	db	000h
_g_5582	db	000h
_g_5583	db	000h
_g_5584	db	000h
_g_5585	db	000h
_g_5586	dw	0000h			; used as a word (mov word ptr _g_5586)
		db	0B0h,07Bh,000h,0B0h,079h,000h,0B0h,007h	; DS:5588, not referenced by name
		db	000h,001h,000h
; OPL2 operator offset of each of the nine FM channels (mov dl,[bx+_adlib_op_ofs];
; also its address, mov di,offset _adlib_op_ofs)
		public	_adlib_op_ofs
_adlib_op_ofs	db	000h,001h,002h,008h,009h,00Ah,010h,011h,012h
; DS:559C: F-number of each semitone, C..B (the code wrote its address as a number; named
; in an earlier pass after addrscan)
fnumtab		dw	0159h,016Dh,0183h,019Ah,01B2h,01CCh,01E8h,0205h,0223h,0244h,0266h,028Bh
; DS:55B4: block (octave) of each of 96 notes, 12 per octave
octavetab	db	12 dup (0)
		db	12 dup (1)
		db	12 dup (2)
		db	12 dup (3)
		db	12 dup (4)
		db	12 dup (5)
		db	12 dup (6)
		db	12 dup (7)
; DS:5614: semitone (0..11) of each of 96 notes
semitonetab	label	byte
		rept	8
		db	0,1,2,3,4,5,6,7,8,9,10,11
		endm

		.code

		public	_blit_mem_to_mem
_blit_mem_to_mem	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _blit_mem_to_mem_far
		retn
_blit_mem_to_mem	endp

		public	_blit_mem_to_page
_blit_mem_to_page	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	far ptr _blit_mem_to_page_far
		retn
_blit_mem_to_page	endp

; work area in the code segment
L80CC	label	byte
		db	256 dup (0)
L81CC	label	byte
		db	512 dup (0)
L83CC	label	byte
		db	32 dup (0)
L83EC	label	byte
		db	2 dup (0)
L83EE	label	byte
		db	1 dup (0)
L83EF	label	byte
		db	2 dup (0)
L83F1	label	byte
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,048h,030h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,018h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,030h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h
L8473	label	byte
		db	16 dup (0)
L8483	label	byte
		db	2 dup (0)
L8485	label	byte
		db	2 dup (0)
L8487	label	byte
		db	2 dup (0)
L8489	label	byte		; 38 words of 1, then a descending period table
		db	001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h
		db	001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h
		db	001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h
		db	001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h
		db	001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,001h,000h,0CCh,0FDh,08Dh,0EFh
		db	01Bh,0E2h,06Ah,0D5h,070h,0C9h,022h,0BEh,076h,0B3h,063h,0A9h,0E1h,09Fh,0E8h,096h
		db	070h,08Eh,071h,086h,0E6h,07Eh,0C6h,077h,00Dh,071h,0B5h,06Ah,0B8h,064h,011h,05Fh
		db	0BBh,059h,0B1h,054h,0F0h,04Fh,074h,04Bh,038h,047h,038h,043h,073h,03Fh,0E3h,03Bh
		db	086h,038h,05Ah,035h,05Ch,032h,088h,02Fh,0DDh,02Ch,058h,02Ah,0F8h,027h,0BAh,025h
		db	09Ch,023h,09Ch,021h,0B9h,01Fh,0F1h,01Dh,043h,01Ch,0ADh,01Ah,02Eh,019h,0C4h,017h
		db	06Eh,016h,02Ch,015h,0FCh,013h,0DDh,012h,0CEh,011h,0CEh,010h,0DCh,00Fh,0F8h,00Eh
		db	021h,00Eh,056h,00Dh,097h,00Ch,0E2h,00Bh,037h,00Bh,096h,00Ah,0FEh,009h,06Eh,009h
		db	0E7h,008h,067h,008h,0EEh,007h,07Ch,007h,010h,007h,0ABh,006h,04Bh,006h,0F1h,005h
		db	09Bh,005h,04Bh,005h,0FFh,004h,0B7h,004h,073h,004h,033h,004h,0F7h,003h,0BEh,003h
		db	088h,003h,055h,003h,025h,003h,0F8h,002h,0CDh,002h,0A5h,002h,07Fh,002h,05Bh,002h
		db	039h,002h,019h,002h,0FBh,001h,0DFh,001h,0C4h,001h,0AAh,001h,092h,001h,07Ch,001h
		db	066h,001h,052h,001h,03Fh,001h,02Dh,001h,01Ch,001h,00Ch,001h,0FDh,000h,0EFh,000h
		db	0E2h,000h,0D5h,000h,0C9h,000h,0BEh,000h
L85A1	label	byte
		db	2 dup (0)
L85A3	label	byte
		db	0C0h,000h
L85A5	label	byte
		db	040h,042h
L85A7	label	byte
		db	00Fh,000h,000h,000h,000h,000h,000h,000h,000h,000h,0FFh,0FFh
L85B3	label	byte
		db	2 dup (0)

		public	_music_silence
_music_silence	proc	near
		push	bx
		mov	bx,word ptr cs:L85B3
		cmp	bx,0
		jne	short L85C5
		call	_spk_notes_off
		jmp	short L85D9
L85C5:
		cmp	bx,4
		jne	short L85CF
		call	_mpu_notes_off
		jmp	short L85D9
L85CF:
		cmp	bx,1
		jne	short L85D9
		call	_adlib_notes_off
		jmp	short L85D9
L85D9:
		pop	bx
		retn
_music_silence	endp

		public	_song_ev_escape
_song_ev_escape	proc	near
		push	ax
		mov	ax,word ptr cs:L85B3
		cmp	ax,0
		jne	short L85EA
		call	_spk_ev_escape
		jmp	short L85FE
L85EA:
		cmp	ax,4
		jne	short L85F4
		call	_mpu_ev_escape
		jmp	short L85FE
L85F4:
		cmp	ax,1
		jne	short L85FE
		call	_adlib_ev_escape
		jmp	short L85FE
L85FE:
		pop	ax
		retn
_song_ev_escape	endp

		public	_song_ev_sysex
_song_ev_sysex	proc	near
		push	cx
		mov	cx,word ptr cs:L85B3
		cmp	cx,0
		jne	short L8610
		call	_spk_ev_sysex
		jmp	short L8624
L8610:
		cmp	cx,4
		jne	short L861A
		call	_mpu_ev_sysex
		jmp	short L8624
L861A:
		cmp	cx,1
		jne	short L8624
		call	_adlib_ev_sysex
		jmp	short L8624
L8624:
		pop	cx
		retn
_song_ev_sysex	endp

		public	_song_ev_channel
_song_ev_channel	proc	near
		push	cx
		mov	cx,word ptr cs:L85B3
		cmp	cx,0
		jne	short L8636
		call	_spk_ev_channel
		jmp	short L864A
L8636:
		cmp	cx,4
		jne	short L8640
		call	_mpu_ev_channel
		jmp	short L864A
L8640:
		cmp	cx,1
		jne	short L864A
		call	_adlib_ev_channel
		jmp	short L864A
L864A:
		pop	cx
		retn
_song_ev_channel	endp

; the song's timer tick (was a local label in _song_ev_channel), hooked by song_timer_start
		public	_song_tick
_song_tick	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	si
		push	ds
		mov	cx,word ptr cs:L85A1
		mov	ax,cx
		cmp	cx,0
		je	short L8660
		jns	short L869C
L8660:
		dec	word ptr cs:L8483
		je	short L868C
		lds	si,dword ptr cs:L8485
		pushf
		cli
		push	ax
		push	bx
		push	cx
		push	dx
		push	si
		push	di
		push	es
		push	bp
		call	_song_parse
		call	_music_silence
		pop	bp
		pop	es
		pop	di
		pop	si
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		popf
		mov	cx,word ptr cs:L85A1
		jmp	short L869C
L868C:
		cli
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,0
		call	_tick_chan_stop
		pop	ds
		jmp	short L86E2
L869C:
		mov	bx,offset L81CC
L869F:
		mov	ax,cs:[bx+40h]
		mov	dx,cs:[bx+42h]
		cmp	dx,-1
		jne	short L86B2
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		jmp	L869F
L86B2:
		dec	ax
		cmp	ax,0
		je	short L86C0
		cmp	ax,0FFFFh
		jne	short L86D4
		dec	dx
		jmp	short L86D4
L86C0:
		cmp	dx,0
		jne	short L86D4
		lds	si,cs:[bx]
		call	_song_track_step
		mov	cs:[bx],si
		mov	si,ds
		mov	cs:[bx+2],si
L86D4:
		mov	cs:[bx+40h],ax
		mov	cs:[bx+42h],dx
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		loop	L869F
L86E2:
		pop	ds
		pop	si
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retf
_song_tick	endp

		public	_song_timer_start
_song_timer_start	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		mov	ax,word ptr cs:L85A3
		mov	cx,0F42h
		mul	cx
		mov	cx,word ptr cs:L85A5
		mov	bx,word ptr cs:L85A7
		mov	cl,ch
		mov	ch,bl
		div	cx
		mov	cx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,cx
		mov	dx,@code
		mov	cx,offset _song_tick
		mov	bx,0
		call	_tick_chan_start
		pop	ds
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_song_timer_start	endp

		public	_song_timer_restart
_song_timer_restart	proc	near
		push	bx
		push	dx
		push	ds
		push	es
		call	_song_timer_start
		pop	es
		pop	ds
		pop	dx
		pop	bx
		retn
_song_timer_restart	endp

		public	_mpu_send_run
_mpu_send_run	proc	near
		mov	ah,al
		call	_mpu_write
L8733:
		lodsb
		mov	ah,al
		call	_mpu_write
		loop	L8733
		retn
_mpu_send_run	endp

		public	_song_track_step
_song_track_step	proc	near
		push	cx
L873D:
		lodsb
		test	al,80h
		jne	short L8745
		lodsb
		jmp	short L8796
L8745:
		xor	ch,ch
		cmp	al,0F0h
		jl	short L875B
		je	short L8756
		cmp	al,0F7h
		jne	short L8760
		call	_song_ev_escape
		jmp	short L8796
L8756:
		call	_song_ev_sysex
		jmp	short L8796
L875B:
		call	_song_ev_channel
		jmp	short L8796
L8760:
		lodsw
		cmp	al,51h
		jne	short L8773
		lodsb
		mov	byte ptr cs:L85A7,al
		lodsw
		xchg	ah,al
		mov	word ptr cs:L85A5,ax
		jmp	short L8796
L8773:
		cmp	al,2Fh
		jne	short L8784
		lodsw
		mov	ax,0FFFFh
		mov	dx,ax
		dec	word ptr cs:L85A1
		jmp	short L87A0
L8784:
		cmp	al,20h
		jne	short L8790
		lodsb
		mov	cs:[bx+80h],al
		jmp	short L8796
L8790:
		mov	cl,ah
		add	si,cx
		jmp	short L8796
L8796:
		call	_midi_read_varlen
		jne	short L879D
		jmp	L873D
L879D:
		call	_song_ptr_norm
L87A0:
		pop	cx
		retn
_song_track_step	endp

		public	_song_tracks_prime
_song_tracks_prime	proc	near
		mov	cx,word ptr cs:L85A1
		mov	bx,offset L81CC
L87AA:
		lds	si,cs:[bx]
		call	_midi_read_varlen
		jne	short L87B5
		call	_song_track_step
L87B5:
		mov	cs:[bx+40h],ax
		mov	cs:[bx+42h],dx
		mov	cs:[bx],si
		mov	ax,ds
		mov	cs:[bx+2],ax
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		loop	L87AA
		retn
_song_tracks_prime	endp

		public	_song_start
_song_start	proc	near
		push	bp
		mov	bp,sp
		push	es
		push	ds
		push	si
		push	di
		mov	ax,[bp+0Ch]
		mov	word ptr cs:L8483,ax
		les	si,[bp+8]
		mov	word ptr _g_5580,si
		mov	si,es
		mov	word ptr _g_5582,si
		lds	si,[bp+4]
		mov	word ptr cs:L8485,si
		mov	ax,ds
		mov	word ptr cs:L8487,ax
		call	_song_parse
		and	ax,ax
		je	short L8803
		call	_song_timer_restart
		mov	ax,1
L8803:
		pop	di
		pop	si
		pop	ds
		pop	es
		pop	bp
		retn
_song_start	endp

		public	_song_parse
_song_parse	proc	near
		cmp	word ptr [si],544Dh
		jne	L888E
		inc	si
		inc	si
		cmp	word ptr [si],6468h
		jne	L888E
		inc	si
		inc	si
		cmp	word ptr [si],0
		jne	L888E
		inc	si
		inc	si
		cmp	word ptr [si],600h
		jne	short L888E
		inc	si
		inc	si
		cmp	word ptr [si],200h
		je	short L888E
		inc	si
		inc	si
		lodsw
		xchg	ah,al
		cmp	ax,0
		je	short L888E
		cmp	ax,10h
		jg	short L888E
		mov	word ptr cs:L85A1,ax
		lodsw
		xchg	ah,al
		test	ah,80h
		jne	short L888E
		mov	word ptr cs:L85A3,ax
		mov	cx,word ptr cs:L85A1
		mov	bx,offset L81CC
L885E:
		call	_song_ptr_norm
		lodsw
		cmp	ax,544Dh
		jne	short L888E
		lodsw
		cmp	ax,6B72h
		jne	short L888E
		lodsw
		cmp	ax,0
		jne	short L888E
		lodsw
		mov	cs:[bx],si
		inc	bx
		inc	bx
		mov	cs:[bx],ds
		inc	bx
		inc	bx
		xchg	ah,al
		add	si,ax
		jb	short L888E
		loop	L885E
		call	_song_tracks_prime
		mov	ax,0FFFFh
		jmp	short L8890
L888E:
		xor	ax,ax
L8890:
		retn
_song_parse	endp

		public	_midi_read_varlen
_midi_read_varlen	proc	near
		xor	ax,ax
		mov	dx,ax
		lodsb
		test	al,80h
		je	short L88DE
		mov	ah,al
		lodsb
		test	al,80h
		jne	short L88AA
		and	ax,7F7Fh
		shl	al,1
		shr	ax,1
		jmp	short L88DE
L88AA:
		xchg	dx,ax
		lodsb
		test	al,80h
		jne	short L88C6
		xchg	dl,ah
		xchg	dh,dl
		and	dx,7F7Fh
		shl	ax,1
		shl	al,1
		shr	dl,1
		rcr	ax,1
		shr	dl,1
		rcr	ax,1
		jmp	short L88DE
L88C6:
		mov	ah,al
		lodsb
		xchg	dx,ax
		and	dx,7F7Fh
		shl	dl,1
		shr	dx,1
		shl	ax,1
		shl	al,1
		shr	dl,1
		rcr	ax,1
		shr	dl,1
		rcr	ax,1
L88DE:
		push	bx
		mov	bx,ax
		or	bx,dx
		pop	bx
		retn
_midi_read_varlen	endp

		public	_music_detect
_music_detect	proc	near
		mov	cx,0FFFFh
		mov	ax,word ptr _g_557A
		and	ax,ax
		jne	short L8919
		mov	ax,1
		mov	word ptr _g_557A,ax
		xor	cx,cx
		mov	word ptr _g_5584,ax
		push	cx
		call	_mpu_detect
		pop	cx
		mov	ax,4
		je	short L8906
		or	cx,ax
L8906:
		push	cx
		call	_adlib_detect
		pop	cx
		mov	ax,1
		je	short L8912
		or	cx,ax
L8912:
		mov	word ptr cs:L85B3,ax
		mov	word ptr _g_5586,ax
L8919:
		mov	ax,cx
		and	ax,ax
		retn
_music_detect	endp

		public	_music_set_device
_music_set_device	proc	near
		mov	cx,0FFFFh
		mov	ax,word ptr _g_557A
		cmp	ax,1
		jne	short L8957
		mov	ax,2
		mov	word ptr _g_557A,ax
_music_set_device	endp

		public	_music_force_device
_music_force_device	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
		mov	cx,0
L8939:
		shr	ax,1
		jb	short L8947
		inc	cx
		cmp	cx,16
		jne	L8939
		xor	ax,ax
		jmp	short L895C
L8947:
		mov	ax,0
		rcl	ax,1
		shl	ax,cl
L894E:
		mov	word ptr cs:L85B3,ax
		mov	word ptr _g_5586,ax
		mov	cx,ax
L8957:
		mov	ax,cx
		and	ax,ax
		retn
L895C:
		mov	bx,1
		mov	ax,64h
		mov	dx,@code
		mov	cx,offset _spk_tick
		call	_tick_chan_start
		xor	ax,ax
		mov	byte ptr cs:L83EE,al
		mov	word ptr cs:L83EF,ax
		jmp	L894E
_music_force_device	endp

		public	_music_play
_music_play	proc	near
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,word ptr _g_5586
		cmp	ax,8000h
		mov	ax,0
		je	short L8995
		mov	ax,0
		call	_tick_chan_stop
		pop	ds
		call	_music_silence
		jmp	_song_start
L8995:
		pop	ds
		and	ax,ax
		retn
_music_play	endp

		public	_music_playing
_music_playing	proc	near
		mov	ax,word ptr cs:L85A1
		and	ax,ax
		jne	short L89A7
		mov	ax,word ptr cs:L8483
		and	ax,ax
L89A7:
		retn
_music_playing	endp

		public	_music_stop
_music_stop	proc	near
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,0
		call	_tick_chan_stop
		pop	ds
		call	_music_silence
		retn
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,1
		mov	word ptr _g_5584,ax
		mov	ax,0
		call	_tick_chan_stop
		pop	ds
		call	_music_silence
		retn
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,word ptr _g_5584
		and	ax,ax
		je	short L89E0
		call	_song_timer_start
L89E0:
		pop	ds
		retn
_music_stop	endp

		public	_mpu_write
_mpu_write	proc	near
		push	cx
		xor	cx,cx
		mov	dx,331h
L89E8:
		in	al,dx
		test	al,40h
		loopne	L89E8
		jne	short L89F5
		dec	dx
		mov	al,ah
		out	dx,al
L89F3:
		pop	cx
		retn
L89F5:
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	word ptr _g_557C,cx
		pop	ds
		mov	word ptr cs:L85A1,cx
		jmp	L89F3
_mpu_write	endp

		public	_midi_drum_on
_midi_drum_on	proc	near
		mov	ah,99h
		jmp	short _midi_send_msg3
		mov	ah,89h
_midi_drum_on	endp

		public	_midi_send_msg3
_midi_send_msg3	proc	near
		push	bp
		mov	bp,sp
		push	dx
		call	_mpu_write
		mov	ah,[bp+4]
		call	_mpu_write
		mov	ah,[bp+6]
		call	_mpu_write
		pop	dx
		pop	bp
		retn
_midi_send_msg3	endp

		public	_song_ptr_norm
_song_ptr_norm	proc	near
		push	ax
		push	bx
		mov	ax,si
		and	si,15
		shr	ax,1
		shr	ax,1
		shr	ax,1
		shr	ax,1
		mov	bx,ds
		add	ax,bx
		mov	ds,ax
		pop	bx
		pop	ax
		retn
_song_ptr_norm	endp

		public	_spk_io_delay
_spk_io_delay	proc	near
		push	cx
		mov	cx,4
L8A3F:
		loop	L8A3F
		pop	cx
		retn
		push	cx
		mov	word ptr cs:L85A1,0
		mov	cx,10h
		mov	bh,0B0h
L8A50:
		mov	bl,7Bh
		call	_mpu_send_ctrl_7f
		mov	bl,79h
		call	_mpu_send_ctrl_7f
		mov	bl,7
		call	_mpu_send_ctrl_7f
		inc	bh
		loop	L8A50
		pop	cx
		retn
_spk_io_delay	endp

		public	_mpu_send_ctrl_7f
_mpu_send_ctrl_7f	proc	near
		mov	ah,bh
		call	_mpu_write
		mov	ah,bl
		call	_mpu_write
		mov	ah,7Fh
		call	_mpu_write
		retn
_mpu_send_ctrl_7f	endp

		public	_mpu_detect
_mpu_detect	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		cmp	word ptr _g_557C,0
		je	short L8AC6
		mov	cx,1388h
		mov	dx,331h
L8A86:
		in	al,dx
		test	al,40h
		loopne	L8A86
		jne	short L8AC0
		mov	al,0FFh
		out	dx,al
		mov	bx,3
L8A93:
		mov	cx,1388h
		mov	dx,331h
L8A99:
		in	al,dx
		test	al,80h
		loopne	L8A99
		jne	short L8ABD
		mov	dx,330h
		in	al,dx
		cmp	al,0FEh
		jne	short L8ABD
		mov	cx,1388h
		mov	dx,331h
L8AAE:
		in	al,dx
		test	al,40h
		loopne	L8AAE
		jne	short L8AC0
		mov	dx,331h
		mov	al,3Fh
		out	dx,al
		jmp	short L8AC6
L8ABD:
		dec	bx
		jne	L8A93
L8AC0:
		mov	word ptr _g_557C,0
L8AC6:
		pop	dx
		pop	cx
		pop	bx
		pop	cx
		mov	ax,word ptr _g_557C
		and	ax,ax
		retn
_mpu_detect	endp

		public	_mpu_notes_off
_mpu_notes_off	proc	near
		push	dx
		push	cx
		push	bx
		push	ax
		mov	bx,9009h
L8AD7:
		mov	cx,7Fh
L8ADA:
		mov	ah,bh
		add	ah,bl
		call	_mpu_write
		mov	ah,cl
		call	_mpu_write
		xor	ah,ah
		call	_mpu_write
		loop	L8ADA
		dec	bl
		jne	L8AD7
		pop	ax
		pop	bx
		pop	cx
		pop	dx
		retn
_mpu_notes_off	endp

		public	_mpu_ev_escape
_mpu_ev_escape	proc	near
		push	ax
		push	cx
		lodsb
		mov	cl,al
		lodsb
		dec	cl
		call	_mpu_send_run
		pop	cx
		pop	ax
		retn
_mpu_ev_escape	endp

		public	_mpu_ev_sysex
_mpu_ev_sysex	proc	near
		push	cx
		mov	cl,[si]
		inc	si
		call	_mpu_send_run
		pop	cx
		retn
_mpu_ev_sysex	endp

		public	_mpu_ev_channel
_mpu_ev_channel	proc	near
		push	cx
		test	al,0Fh
		jne	short L8B17
		or	al,cs:[bx+80h]
L8B17:
		mov	cx,2
		mov	ah,al
		and	ah,0F0h
		cmp	ah,0C0h
		jne	short L8B25
		dec	cx
L8B25:
		call	_mpu_send_run
		pop	cx
		retn
_mpu_ev_channel	endp

		public	_adlib_detect
_adlib_detect	proc	near
		mov	ax,1
		mov	word ptr _g_557E,ax
		call	_adlib_probe
		je	short L8B3A
		call	_adlib_reset
		jmp	short L8B40
L8B3A:
		mov	word ptr _g_557E,0
L8B40:
		mov	ax,word ptr _g_557E
		and	ax,ax
		retn
		mov	ax,1
		call	_adlib_program
		mov	ax,102h
		call	_adlib_program
		mov	ax,203h
		call	_adlib_program
		mov	ax,304h
		call	_adlib_program
		mov	ax,405h
		call	_adlib_program
		mov	ax,506h
		call	_adlib_program
		retn
_adlib_detect	endp

		public	_adlib_program
_adlib_program	proc	near
		push	ax
		push	di
		push	si
		push	cx
		push	ds
		push	bx
		push	es
		mov	bl,al
		xor	bh,bh
		call	_adlib_bank_patch
		pop	es
		pop	bx
		pop	ds
		pop	cx
		pop	si
		pop	di
		pop	ax
		retn
_adlib_program	endp

		public	_adlib_bank_patch
_adlib_bank_patch	proc	near
		push	si
		push	di
		push	ds
		push	es
		mov	si,DGROUP
		mov	ds,si
		lds	si,dword ptr _g_5580
		mov	di,[si+0Ch]
		add	di,si
		add	bx,bx
		add	bx,bx
		mov	cx,bx
		add	bx,bx
		add	bx,cx
		add	di,bx
		mov	bx,[di]
		add	bx,bx
		mov	di,bx
		add	bx,bx
		add	bx,bx
		add	bx,bx
		add	bx,bx
		sub	bx,di
		mov	di,[si+10h]
		add	di,si
		add	di,bx
		xor	bx,bx
		push	ds
		push	di
		mov	al,ah
		pop	di
		pop	ds
		xor	ah,ah
		call	_adlib_load_patch
		pop	es
		pop	ds
		pop	di
		pop	si
		retn
_adlib_bank_patch	endp

		public	_adlib_load_patch
_adlib_load_patch	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	ax
		mov	ah,8
		mov	al,0
		call	_adlib_write
		pop	ax
		mov	dh,[bx+di]
		and	dh,dh
		jne	L8D86
L8BDE:
		mov	dl,al
		add	dl,0C0h
		mov	dh,[bx+di+4]
		and	dh,7
		shl	dh,1
		mov	ah,[bx+di+0Eh]
		and	ah,1
		xor	ah,1
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		xor	ah,ah
		push	ds
		push	di
		mov	cx,DGROUP
		mov	ds,cx
		mov	di,offset DGROUP:_adlib_op_ofs
		add	di,ax
		mov	al,[di]
		pop	di
		pop	ds
		mov	dl,al
		add	dl,40h
		mov	dh,[bx+di+0Ah]
		and	dh,3Fh
		mov	ah,[bx+di+2]
		shr	ah,1
		shr	ah,1
		and	ah,0C0h
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,60h
		mov	dh,[bx+di+5]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+8]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,80h
		mov	dh,[bx+di+6]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+9]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,20h
		mov	dh,[bx+di+3]
		and	dh,0Fh
		mov	ah,[bx+di+0Bh]
		and	ah,ah
		je	short L8C8E
		or	dh,80h
L8C8E:
		mov	ah,[bx+di+0Ch]
		and	ah,ah
		je	short L8C98
		or	dh,40h
L8C98:
		mov	ah,[bx+di+7]
		and	ah,ah
		je	short L8CA2
		or	dh,20h
L8CA2:
		mov	ah,[bx+di+0Dh]
		and	ah,ah
		je	short L8CAC
		or	dh,10h
L8CAC:
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,43h
		mov	dh,[bx+di+17h]
		and	dh,3Fh
		mov	ah,[bx+di+0Fh]
		shr	ah,1
		shr	ah,1
		and	ah,0C0h
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,63h
		mov	dh,[bx+di+12h]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+15h]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,83h
		mov	dh,[bx+di+13h]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+16h]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,23h
		mov	dh,[bx+di+10h]
		and	dh,0Fh
		mov	ah,[bx+di+18h]
		and	ah,ah
		je	short L8D32
		or	dh,80h
L8D32:
		mov	ah,[bx+di+19h]
		and	ah,ah
		je	short L8D3C
		or	dh,40h
L8D3C:
		mov	ah,[bx+di+14h]
		and	ah,ah
		je	short L8D46
		or	dh,20h
L8D46:
		mov	ah,[bx+di+1Ah]
		and	ah,ah
		je	short L8D50
		or	dh,10h
L8D50:
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,0E0h
		mov	dh,[bx+di+1Ch]
		and	dh,3
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,0E3h
		mov	dh,[bx+di+1Dh]
		and	dh,3
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
L8D81:
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
L8D86:
		mov	al,1
		mov	dl,al
		add	dl,40h
		mov	dh,[bx+di+0Ah]
		and	dh,3Fh
		mov	ah,[bx+di+2]
		shr	ah,1
		shr	ah,1
		and	ah,0C0h
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,60h
		mov	dh,[bx+di+5]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+8]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,80h
		mov	dh,[bx+di+6]
		and	dh,0Fh
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+9]
		and	ah,0Fh
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,20h
		mov	dh,[bx+di+3]
		and	dh,0Fh
		mov	ah,[bx+di+0Bh]
		and	ah,ah
		je	short L8E05
		or	dh,80h
L8E05:
		mov	ah,[bx+di+0Ch]
		and	ah,ah
		je	short L8E0F
		or	dh,40h
L8E0F:
		mov	ah,[bx+di+7]
		and	ah,ah
		je	short L8E19
		or	dh,20h
L8E19:
		mov	ah,[bx+di+0Dh]
		and	ah,ah
		je	short L8E23
		or	dh,10h
L8E23:
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		jmp	L8D81
_adlib_load_patch	endp

		public	_adlib_notes_off
_adlib_notes_off	proc	near
		push	ax
		mov	bx,1
L8E33:
		push	bx
		xor	ax,ax
		push	ax
		push	ax
		push	ax
		call	_adlib_note
		pop	ax
		pop	ax
		pop	ax
		pop	bx
		inc	bx
		cmp	bx,9
		jle	L8E33
		pop	ax
		retn
_adlib_notes_off	endp

		public	_adlib_ev_escape
_adlib_ev_escape	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_adlib_ev_escape	endp

		public	_adlib_ev_sysex
_adlib_ev_sysex	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_adlib_ev_sysex	endp

		public	_adlib_ev_channel
_adlib_ev_channel	proc	near
		push	bx
		push	cx
		test	al,0Fh
		jne	short L8E63
		or	al,cs:[bx+80h]
L8E63:
		mov	ah,al
		and	ah,0Fh
		cmp	ah,8
		jle	short L8E6F
		jmp	short L8E83
L8E6F:
		mov	ah,al
		and	ah,0F0h
		cmp	ah,0C0h
		je	short L8E8E
		cmp	ah,90h
		je	short L8E9E
		cmp	ah,80h
		je	short L8EC7
L8E83:
		inc	si
		and	al,0F0h
		cmp	al,0C0h
		je	short L8E8B
		inc	si
L8E8B:
		pop	cx
		pop	bx
		retn
L8E8E:
		call	_adlib_ev_program
		jmp	L8E8B
_adlib_ev_channel	endp

		public	_adlib_ev_program
_adlib_ev_program	proc	near
		and	al,0Fh
		mov	ah,al
		mov	al,[si]
		call	_adlib_program
		inc	si
		retn
L8E9E:
		call	_adlib_ev_note_on
		jmp	L8E8B
_adlib_ev_program	endp

		public	_adlib_ev_note_on
_adlib_ev_note_on	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	di
		push	es
		and	al,0Fh
		xor	ah,ah
		push	ax
		lodsb
		push	ax
		lodsb
		push	ax
		and	ax,ax
		je	short L8EB9
		mov	ax,20h
L8EB9:
		push	ax
		call	_adlib_note
		add	sp,8
		pop	es
		pop	di
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
L8EC7:
		push	ax
		and	al,0Fh
		add	al,0B0h
		mov	ah,al
		push	ds
		push	bx
		mov	bx,@code
		mov	ds,bx
		mov	bx,offset L80CC
		add	bl,ah
		adc	bh,0
		mov	al,[bx]
		pop	bx
		pop	ds
		and	al,0DFh
		call	_adlib_write
		lodsb
		lodsb
		pop	ax
		jmp	L8E8B
_adlib_ev_note_on	endp

		public	_adlib_reset
_adlib_reset	proc	near
		push	ax
		push	ax
		mov	ah,40h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,41h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,42h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,48h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,49h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,4Ah
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,50h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,51h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,52h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,43h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,44h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,45h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,4Bh
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,4Ch
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,4Dh
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,53h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,54h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,55h
		mov	al,0FFh
		call	_adlib_write
		pop	ax
		mov	ax,100h
L8F91:
		call	_adlib_write
		inc	ah
		cmp	ah,40h
		jne	L8F91
		mov	ax,6000h
L8F9E:
		call	_adlib_write
		inc	ah
		cmp	ah,0F6h
		jne	L8F9E
		mov	ax,406h
		call	_adlib_write
		mov	ax,0BD00h
		call	_adlib_write
		pop	ax
		retn
_adlib_reset	endp

		public	_adlib_probe
_adlib_probe	proc	near
		push	ax
		push	cx
		push	dx
		mov	ax,460h
		call	_adlib_write
		mov	ax,480h
		call	_adlib_write
		call	_adlib_status
		push	ax
		mov	ax,2FFh
		call	_adlib_write
		mov	ax,421h
		call	_adlib_write
		mov	cx,0C7h
L8FD8:
		call	_adlib_status
		loop	L8FD8
		call	_adlib_status
		push	ax
		mov	ax,460h
		call	_adlib_write
		mov	ax,480h
		call	_adlib_write
		pop	ax
		pop	dx
		mov	ah,0
		and	al,0E0h
		and	dl,0E0h
		cmp	al,0C0h
		jne	short L9001
		cmp	dl,0
		jne	short L9001
		mov	ah,1
L9001:
		and	ah,ah
		pop	dx
		pop	cx
		pop	ax
		retn
_adlib_probe	endp

		public	_adlib_write
_adlib_write	proc	near
		pushf
		cli
		push	ax
		push	dx
		push	ds
		push	bx
		mov	bx,@code
		mov	ds,bx
		mov	bx,offset L80CC
		add	bl,ah
		adc	bh,0
		mov	[bx],al
		pop	bx
		pop	ds
		mov	dx,388h
		xchg	al,ah
		out	dx,al
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		inc	dx
		xchg	al,ah
		out	dx,al
		dec	dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		pop	dx
		pop	ax
		popf
		retn
_adlib_write	endp

		public	_adlib_status
_adlib_status	proc	near
		push	dx
		mov	dx,388h
		in	al,dx
		pop	dx
		retn
_adlib_status	endp

		public	_adlib_note
_adlib_note	proc	near
		push	bp
		mov	bp,sp
		push	bx
		push	cx
		push	dx
		push	ds
		push	ax
		mov	ah,8
		mov	al,0
		call	_adlib_write
		pop	ax
		push	bx
		push	ds
		push	ax
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,[bp+0Ah]
		xor	bh,bh
		mov	dl,[bx+_adlib_op_ofs]
		add	dl,43h
		mov	ah,dl
		push	ds
		push	bx
		mov	bx,@code
		mov	ds,bx
		mov	bx,offset L80CC
		add	bl,ah
		adc	bh,0
		mov	al,[bx]
		pop	bx
		pop	ds
		mov	ah,20h
		sub	dh,[bp+6]
		shr	dh,1
		shr	dh,1
		shr	dh,1
		shr	dh,1
		and	dh,3Fh
		sub	ah,dh
		mov	dh,ah
		and	dh,3Fh
		and	al,0C0h
		or	dh,al
		push	dx
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		pop	dx
		pop	ax
		pop	ds
		pop	bx
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,[bp+8]
		mov	di,offset DGROUP:octavetab
		mov	cl,[bx+di]
		dec	cl
		mov	di,offset DGROUP:semitonetab
		mov	al,[bx+di]
		xor	ah,ah
		mov	bx,ax
		add	bx,bx
		mov	di,offset DGROUP:fnumtab
		mov	ax,[bx+di]
		and	ax,3FFh
		push	ax
		mov	ah,al
		mov	al,0A0h
		add	al,[bp+0Ah]
		xchg	ah,al
		call	_adlib_write
		pop	ax
		pop	ds
		mov	al,ah
		and	al,3
		and	cl,7
		shl	cl,1
		shl	cl,1
		add	al,cl
		add	al,[bp+4]
		xor	ah,ah
		push	ax
		mov	ah,al
		mov	al,0B0h
		add	al,[bp+0Ah]
		xchg	al,ah
		call	_adlib_write
		pop	ax
		pop	dx
		pop	cx
		pop	bx
		pop	bp
		retn
_adlib_note	endp

		public	_spk_notes_off
_spk_notes_off	proc	near
		push	ax
		push	bx
		push	cx
		mov	bx,offset L83CC
		mov	cx,0Fh
		xor	al,al
L9120:
		mov	cs:[bx],al
		inc	bx
		loop	L9120
		pop	cx
		pop	bx
		pop	ax
		xor	al,al
		mov	byte ptr cs:L83EE,al
		in	al,61h
		and	al,0FCh
		out	61h,al
		retn
_spk_notes_off	endp

; the PC speaker's timer tick (was a local label in _spk_notes_off)
		public	_spk_tick
_spk_tick	proc	near
		xor	cx,cx
		mov	bx,offset L83CC
		mov	ax,word ptr cs:L83EC
		inc	ax
		cmp	ax,2
		jb	short L9147
		xor	ax,ax
L9147:
		mov	word ptr cs:L83EC,ax
		inc	ax
		mov	bx,offset L8473
		add	bx,ax
		mov	cl,cs:[bx]
		mov	bx,offset L83F1
		add	bl,cl
		adc	bh,0
		mov	cl,cs:[bx]
		xor	ch,ch
		mov	bx,offset L83CC
		add	bx,ax
		mov	al,cs:[bx]
		cmp	al,0Ah
		jae	short L916F
		xor	al,al
L916F:
		xor	ah,ah
		add	ax,ax
		and	ax,ax
		je	short L91A9
		add	ax,30h
		add	ax,cx
		mov	bx,offset L8489
		add	bx,ax
		mov	ax,cs:[bx]
		cmp	ax,word ptr cs:L83EF
		je	short L9190
		push	ax
		call	_spk_set_divisor
		pop	ax
L9190:
		mov	word ptr cs:L83EF,ax
		mov	al,byte ptr cs:L83EE
		and	al,al
		jne	short L91A8
		inc	al
		mov	byte ptr cs:L83EE,al
		in	al,61h
		or	al,3
L91A6:
		out	61h,al
L91A8:
		retf
L91A9:
		xor	ax,ax
		mov	byte ptr cs:L83EE,al
		mov	word ptr cs:L83EF,ax
		in	al,61h
		and	al,0FCh
		jmp	L91A6
_spk_tick	endp

		public	_spk_set_divisor
_spk_set_divisor	proc	near
		push	ax
		mov	al,0B6h
		out	43h,al
		call	_spk_io_delay
		pop	ax
		out	42h,al
		call	_spk_io_delay
		mov	al,ah
		out	42h,al
		call	_spk_io_delay
		retn
_spk_set_divisor	endp

		public	_spk_ev_escape
_spk_ev_escape	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_spk_ev_escape	endp

		public	_spk_ev_sysex
_spk_ev_sysex	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_spk_ev_sysex	endp

		public	_spk_ev_channel
_spk_ev_channel	proc	near
		push	ax
		push	bx
		mov	ah,al
		and	ah,0F0h
		cmp	ah,0C0h
		je	short L9227
		test	al,0Fh
		jne	short L91F4
		or	al,cs:[bx+80h]
L91F4:
		mov	bx,offset L83CC
		mov	ah,al
		and	ah,0Fh
		add	bl,ah
		adc	bh,0
		and	al,0F0h
		cmp	al,90h
		je	short L9219
		cmp	al,80h
		je	short L9210
		lodsb
		lodsb
L920D:
		pop	bx
		pop	ax
		retn
L9210:
		lodsb
		lodsb
		xor	al,al
L9214:
		mov	cs:[bx],al
		jmp	L920D
L9219:
		lodsb
		mov	ah,al
		lodsb
		cmp	al,0
		je	short L9225
		mov	al,ah
		jmp	L9214
L9225:
		jmp	L9214
L9227:
		call	_spk_ev_program
		jmp	L920D
_spk_ev_channel	endp

		public	_spk_ev_program
_spk_ev_program	proc	near
		and	al,0Fh
		mov	ah,al
		mov	al,[si]
		push	bx
		mov	bx,offset L8473
		add	bl,ah
		adc	bh,0
		mov	cs:[bx],al
		pop	bx
		inc	si
		retn
_spk_ev_program	endp

		public	_adlib_sfx
_adlib_sfx	proc	near
		push	bp
		mov	bp,sp
		push	ds
		push	si
		mov	ax,@code
		mov	ds,ax
		mov	si,offset L9272
		mov	bx,[bp+4]
		mov	ah,1
		call	_adlib_bank_patch
		mov	ax,@code
		mov	ds,ax
		mov	si,offset L9272
		mov	al,[bp+6]
		mov	[si],al
		mov	al,[bp+8]
		mov	[si+1],al
		mov	al,1
		call	_adlib_ev_note_on
		pop	si
		pop	ds
		pop	bp
		retn
_adlib_sfx	endp
L9272	label	byte		; message bytes are stored here before sending
		db	10 dup (0)
		end
