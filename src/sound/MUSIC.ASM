; /* target: MUSIC */
; /* opts: /ml */
; Boundary: PROVED by the bytes: the pad byte before it (80ABh) and the zeros after it (9272h-927Bh).
; Neighbours: uses TIMER (2), GFXBLTMM (1), GFXBLTMP (1); used by RPSOUND (6), GAME (5), SFX (3), BALLMOVE (1), GFXSETUP (1), HISCORE (1), STARTUP (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; The music player, linked into the C code's _TEXT (0x80AC-0x927B), after two C wrappers
; (blit_mem_to_mem, blit_mem_to_page) that belong with the stubs of GFXSTUBS.
;
; It plays a standard MIDI file from memory: 'MThd' (length 6, format 0 or 1, 1-16 tracks,
; division in ticks per quarter note; SMPTE division refused) and one 'MTrk' chunk per track.
; Events: channel voice 80h-EFh, F0 sysex, F7 escape; anything else from F1h up is read as a
; meta event (type, one-byte length): 51h tempo, 2Fh end of track, 20h channel prefix, the
; rest skipped. Running status is not decoded (see song_track_step).
;
; Device: the word cs:music_dev_word (copy in music_dev_copy): 0 PC speaker, 4 MPU-401, 1 AdLib (OPL2). The
; four dispatchers music_silence, song_ev_escape, song_ev_sysex and song_ev_channel pick the
; handler of that device; any other value does nothing:
;	                0 speaker        4 MPU-401        1 AdLib
;	music_silence   spk_notes_off    mpu_notes_off    adlib_notes_off
;	song_ev_escape  spk_ev_escape    mpu_ev_escape    adlib_ev_escape
;	song_ev_sysex   spk_ev_sysex     mpu_ev_sysex     adlib_ev_sysex
;	song_ev_channel spk_ev_channel   mpu_ev_channel   adlib_ev_channel
; The MPU-401 gets the MIDI bytes as they are (UART mode); the AdLib plays channels 0-8 on
; its nine FM voices with patches from an instrument bank; the speaker plays the notes of
; channels 1 and 2 in turn.
;
; Two far tick handlers, installed with tick_chan_start (GFXSTUBS: bx = channel, ax = rate in
; Hz, dx:cx = handler):
;	song_tick  channel 0, at the song's tick rate (song_timer_start): counts each track's
;	           delta time down and plays the events that fall due; replays or stops at the end;
;	spk_tick   channel 1, 100 Hz, started by music_force_device when the speaker is chosen:
;	           programs PIT channel 2 with the note of channel 1 or 2, alternating.
;
; C entries: music_detect(), music_set_device(mask), music_force_device(mask),
; music_play(song far ptr, AdLib patch bank far ptr, play count), music_playing(),
; music_stop(), midi_drum_on(note, velocity); adlib_sfx(patch, note, velocity) has no caller.
; The state is kept in cs: variables (labels Lxxxx are _TEXT offsets), so the handlers need
; no DS; DGROUP is loaded by hand where the data segment is used.
; Offers: _adlib_op_ofs, _blit_mem_to_mem, _blit_mem_to_page, _music_silence, _song_ev_escape,
;   _song_ev_sysex, _song_ev_channel, _song_tick, _song_timer_start, _song_timer_restart, _mpu_send_run,
;   _song_track_step, _song_tracks_prime, _song_start, _song_parse, _midi_read_varlen, _music_detect,
;   _music_set_device, _music_force_device, _music_play, _music_playing, _music_stop, _mpu_write,
;   _midi_drum_on, _midi_send_msg3, _song_ptr_norm, _spk_io_delay, _mpu_send_ctrl_7f, _mpu_detect,
;   _mpu_notes_off, _mpu_ev_escape, _mpu_ev_sysex, _mpu_ev_channel, _adlib_detect, _adlib_program,
;   _adlib_bank_patch, _adlib_load_patch, _adlib_notes_off, _adlib_ev_escape, _adlib_ev_sysex,
;   _adlib_ev_channel, _adlib_ev_program, _adlib_ev_note_on, _adlib_reset, _adlib_probe, _adlib_write,
;   _adlib_status, _adlib_note, _spk_notes_off, _spk_tick, _spk_set_divisor, _spk_ev_escape,
;   _spk_ev_sysex, _spk_ev_channel, _spk_ev_program, _adlib_sfx.
; Needs: _tick_chan_start, _tick_chan_stop, _blit_mem_to_mem_far, _blit_mem_to_page_far.
; named constants: MUSIC's remaining literals that the code proves
OPL_NIBBLE_MASK	equ	0Fh	; a 4-bit field of an OPL2 register: _adlib_load_patch masks the patch's attack, decay, sustain, release and multiplier bytes with it
OPL_LEVEL_SILENT	equ	0FFh	; _adlib_reset writes it to the 18 level registers (OPL_REG_LEVEL + operator slot): full attenuation (and the key-scale bits)
OPL_REG_TIMER1	equ	2	; timer 1 count register: adlib_probe writes FFh to it
OPL_REG_TIMER_CTRL	equ	4	; timer control register: adlib_probe masks, resets and starts the timers through it
OPL_TMR_MASK_BOTH	equ	60h	; timer control value: mask both timers (the probe's first write)
OPL_TMR_RESET_FLAGS	equ	80h	; timer control value: reset the timer flags of the status port
OPL_TMR_START_T1	equ	21h	; timer control value: start timer 1 (timer 2 masked); the probe then expects OPL_STAT_T1_EXPIRED
OPL_REG_RHYTHM	equ	0BDh	; rhythm / depth register: _adlib_reset clears it (rhythm mode off)
MIDI_VARLEN_DATA2	equ	7F7Fh	; the 7 data bits of each of two bytes of a variable-length number, before they are joined
TRACK_ENDED	equ	0FFFFh	; both words of a track's delta time once its end-of-track meta event is read

; named constants (each proved by the code that uses it)
BANK_LIST_OFS        	equ	0Ch	; Patch bank header: word offset of the list of 12-byte entries (adlib_bank_patch indexes it by program * 12).
BANK_PATCHES_OFS     	equ	10h	; Patch bank header: word offset of the 30-byte patches (adlib_bank_patch adds index * 30).
MIDI_CC_VOLUME       	equ	7h	; Controller number sent as the second byte of a B0h message by mpu_send_ctrl_7f (07h, channel volume).
MIDI_CHAN_MASK       	equ	0Fh	; Low nibble of a channel status: the channel (tested for 0 to apply the track prefix, used as voice/table index).
MIDI_CHANNELS        	equ	10h	; Loop count over the 16 MIDI channels B0h-BFh.
MIDI_META_CHAN_PREFIX	equ	20h	; Meta type 20h: its data byte is stored as the track channel prefix (+80h).
MIDI_META_EOT        	equ	2Fh	; Meta type 2Fh: the track delta becomes FFFF:FFFF and song_tracks_live is decremented.
MIDI_META_TEMPO      	equ	51h	; Meta type 51h: three bytes stored high first into song_tempo_hi/song_tempo_lo.
MIDI_CC_RESET_CTRLS  	equ	79h	; Controller number sent as the second byte of a B0h message by mpu_send_ctrl_7f (79h, reset all controllers).
MIDI_CC_ALL_NOTES_OFF	equ	7Bh	; Controller number sent as the second byte of a B0h message by mpu_send_ctrl_7f (7Bh, all notes off).
MIDI_DATA_MAX        	equ	7Fh	; Highest MIDI data byte: the controller value sent by mpu_send_ctrl_7f, the first note of the mpu_notes_off loop.
MIDI_DIV_SMPTE       	equ	80h	; Bit 7 of the high byte of the division (SMPTE time code): song_parse refuses the file.
MIDI_NOTE_OFF        	equ	80h	; Message type 8x: the adlib and speaker handlers clear the key-on bit / the stored note.
MIDI_STATUS_BIT      	equ	80h	; Bit 7 set marks a status byte: song_track_step drops the byte (running status) when it is clear.
MIDI_VARLEN_MORE     	equ	80h	; Bit 7 of a variable-length quantity byte: another byte follows (midi_read_varlen).
MIDI_NOTE_OFF_CH10   	equ	89h	; Status in the unreached twin of midi_drum_on: note off, channel 10.
MIDI_NOTE_ON         	equ	90h	; Message type 9x: the adlib and speaker handlers start / store the note.
MIDI_NOTE_ON_CH10    	equ	99h	; Status sent by midi_drum_on before the note and velocity: note on, channel 10.
MIDI_CONTROL         	equ	0B0h	; Status B0h, control change: first of the 16 statuses (inc bh, loop 16) sent with a controller number and a value.
MIDI_PROGRAM         	equ	0C0h	; Message type Cx: one data byte instead of two; goes to adlib_ev_program / spk_ev_program.
MIDI_STATUS_MASK     	equ	0F0h	; High nibble of a channel status: the message type compared with 80h, 90h, C0h.
MIDI_SYSEX           	equ	0F0h	; Status F0h: song_track_step sends it to song_ev_sysex; below it (signed) is a channel voice event.
MIDI_ESCAPE          	equ	0F7h	; Status F7h: song_track_step sends it to song_ev_escape.
MIDI_FORMAT_2_BE     	equ	200h	; Format word 2 as read little-endian from the big-endian file: song_parse refuses it.
MIDI_HDR_LEN_BE      	equ	600h	; Low word of the MThd length as read little-endian from the big-endian file: 6.
MIDI_TAG_MT          	equ	544Dh	; The word 'MT' opening the 'MThd' and 'MTrk' chunk tags checked by song_parse.
MIDI_TAG_HD          	equ	6468h	; The word 'hd' closing the 'MThd' tag checked by song_parse.
MIDI_TAG_RK          	equ	6B72h	; The word 'rk' closing the 'MTrk' tag checked by song_parse.
MPU_CMD_UART         	equ	3Fh	; Command written to the MPU-401 command port after the acknowledge: from then on raw MIDI bytes go to the data port.
MPU_STAT_OUT_BUSY    	equ	40h	; MPU-401 status bit 6: mpu_write and mpu_detect loop while it is set before writing a byte.
MPU_STAT_NO_DATA     	equ	80h	; MPU-401 status bit 7: mpu_detect loops while it is set before reading the data port.
MPU_ACK              	equ	0FEh	; Byte mpu_detect expects on the data port after the reset command.
MPU_CMD_RESET        	equ	0FFh	; Command written to the MPU-401 command port by mpu_detect before it waits for the acknowledge.
MPU_POLL_LIMIT       	equ	1388h	; Number of status polls (cx for loopne) mpu_detect allows in each wait.
MUSIC_DEV_SPEAKER    	equ	0h	; Device word value for the PC speaker: the dispatchers call the spk_ handlers on it; the menu stores it for F6 PC BASE.
MUSIC_DEV_ADLIB      	equ	1h	; Device word value (and detect mask bit) for the AdLib: the dispatchers call the adlib_ handlers on it; F7 ADLIB in the menu.
MUSIC_DEV_MPU        	equ	4h	; Device word value (and detect mask bit) for the MPU-401: the dispatchers call the mpu_ handlers on it; F8 MT32 in the menu.
MUSIC_DEV_NONE       	equ	8000h	; Device word value for no music: music_play returns 0 without playing when music_dev_copy has it; F5 NO SOUND in the menu.
OPL_BLOCK_MASK       	equ	7h	; The 3 block (octave) bits, shifted left 2 into the B0h value.
OPL_LAST_VOICE       	equ	8h	; Highest MIDI channel that has an FM voice: adlib_ev_channel skips channels above 8 (nine voices, adlib_op_ofs has 9 entries).
OPL_REG_KBD_SPLIT    	equ	8h	; OPL2 register 08h, written 0 through adlib_write before a patch or a note is set.
OPL_CHAR_KSR         	equ	10h	; Bit 4 of a 20h register, set when the patch key scale rate byte is nonzero.
OPL_CHAR_SUSTAINED   	equ	20h	; Bit 5 of a 20h register, set when the patch sustained-envelope byte is nonzero.
OPL_KEY_ON           	equ	20h	; Key-on bit of a B0h register: pushed as adlib_note argument when the velocity is nonzero and added to the B0h value.
OPL_REG_CHAR         	equ	20h	; OPL2 register base 20h + operator offset: multiplier | tremolo, vibrato, sustained, key scale rate bits of the modulator.
OPL_REG_CHAR_CAR     	equ	23h	; OPL_REG_CHAR + 3, the carrier operator: written from the carrier half of the patch.
OPL_LEVEL_MASK       	equ	3Fh	; The 6 total level bits of a 40h register.
OPL_CHAR_VIBRATO     	equ	40h	; Bit 6 of a 20h register, set when the patch vibrato byte is nonzero.
OPL_REG_LEVEL        	equ	40h	; OPL2 register base 40h + operator offset: key scale level | total level (6 bits) of the modulator.
OPL_REG_LEVEL_CAR    	equ	43h	; OPL_REG_LEVEL + 3, the carrier operator of the voice: written from the carrier half of the patch and by adlib_note for the volume.
OPL_REG_ATTACK_DECAY 	equ	60h	; OPL2 register base 60h + operator offset: attack << 4 | decay of the modulator.
OPL_REG_ATK_DEC_CAR  	equ	63h	; OPL_REG_ATTACK_DECAY + 3, the carrier operator: written from the carrier half of the patch.
OPL_CHAR_TREMOLO     	equ	80h	; Bit 7 of a 20h register, set when the patch tremolo byte is nonzero.
OPL_REG_SUSTAIN_REL  	equ	80h	; OPL2 register base 80h + operator offset: sustain << 4 | release of the modulator.
OPL_REG_SUS_REL_CAR  	equ	83h	; OPL_REG_SUSTAIN_REL + 3, the carrier operator: written from the carrier half of the patch.
OPL_REG_FNUM_LO      	equ	0A0h	; OPL2 register base A0h + voice: adlib_note writes the low byte of the F-number to it.
OPL_REG_KEY_BLOCK    	equ	0B0h	; OPL2 register base B0h + voice: F-number bits 8-9 | block << 2 | key-on; note off clears its key-on bit from the shadow.
OPL_KSL_MASK         	equ	0C0h	; The 2 key scale level bits (7-6) of a 40h register: kept from the shadow by adlib_note, ORed in by adlib_load_patch.
OPL_REG_FEEDBACK     	equ	0C0h	; OPL2 register base C0h + voice: adlib_load_patch writes feedback << 1 | connection to it.
OPL_STAT_T1_EXPIRED  	equ	0C0h	; Status & E0h expected after timer 1 has run: interrupt and timer 1 flags set (adlib_probe).
OPL_REG_WAVEFORM     	equ	0E0h	; OPL2 register base E0h + operator offset: waveform (2 bits) of the modulator.
OPL_STAT_TIMER_MASK  	equ	0E0h	; The three timer bits (7-5) of the OPL2 status byte kept by adlib_probe.
OPL_REG_WAVEFORM_CAR 	equ	0E3h	; OPL_REG_WAVEFORM + 3, the carrier operator: written from patch byte 1Dh.
OPL_FNUM_MASK        	equ	3FFh	; The 10 bits of an F-number from fnumtab (low byte to A0h, bits 8-9 to B0h).
; A 30-byte AdLib patch of the patch bank: one byte per OPL2 register field, modulator then carrier (a STRUC: the fields are plain offsets)
OPLPATCH		struc
		db	2 dup (?)	; +00: not named
PATCH_MOD_KSL	db	?	; +02: 30-byte patch, modulator byte: shifted and masked into the key scale bits of the 40h register.
PATCH_MOD_MULT	db	?	; +03: 30-byte patch, modulator byte: low 4 bits of the 20h register (multiplier).
PATCH_MOD_FEEDBACK	db	?	; +04: 30-byte patch, modulator byte: 3 bits shifted left 1 into the C0h register (feedback).
PATCH_MOD_ATTACK	db	?	; +05: 30-byte patch, modulator byte: high nibble of the 60h register (attack).
PATCH_MOD_SUSTAIN	db	?	; +06: 30-byte patch, modulator byte: high nibble of the 80h register (sustain level).
PATCH_MOD_SUSTAINED	db	?	; +07: 30-byte patch, modulator byte: nonzero sets bit 5 of the 20h register (sustained envelope).
PATCH_MOD_DECAY	db	?	; +08: 30-byte patch, modulator byte: low nibble of the 60h register (decay).
PATCH_MOD_RELEASE	db	?	; +09: 30-byte patch, modulator byte: low nibble of the 80h register (release).
PATCH_MOD_LEVEL	db	?	; +0A: 30-byte patch, modulator byte: low 6 bits of the 40h register (total level).
PATCH_MOD_TREMOLO	db	?	; +0B: 30-byte patch, modulator byte: nonzero sets bit 7 of the 20h register (tremolo).
PATCH_MOD_VIBRATO	db	?	; +0C: 30-byte patch, modulator byte: nonzero sets bit 6 of the 20h register (vibrato).
PATCH_MOD_KSR	db	?	; +0D: 30-byte patch, modulator byte: nonzero sets bit 4 of the 20h register (key scale rate).
PATCH_MOD_CONNECT	db	?	; +0E: 30-byte patch, modulator byte: bit 0, inverted, into bit 0 of the C0h register (connection).
PATCH_CAR_KSL	db	?	; +0F: 30-byte patch, carrier byte: shifted and masked into the key scale bits of the 43h register.
PATCH_CAR_MULT	db	?	; +10: 30-byte patch, carrier byte: low 4 bits of the 23h register (multiplier).
		db	?	; +11: not named
PATCH_CAR_ATTACK	db	?	; +12: 30-byte patch, carrier byte: high nibble of the 63h register (attack).
PATCH_CAR_SUSTAIN	db	?	; +13: 30-byte patch, carrier byte: high nibble of the 83h register (sustain level).
PATCH_CAR_SUSTAINED	db	?	; +14: 30-byte patch, carrier byte: nonzero sets bit 5 of the 23h register (sustained envelope).
PATCH_CAR_DECAY	db	?	; +15: 30-byte patch, carrier byte: low nibble of the 63h register (decay).
PATCH_CAR_RELEASE	db	?	; +16: 30-byte patch, carrier byte: low nibble of the 83h register (release).
PATCH_CAR_LEVEL	db	?	; +17: 30-byte patch, carrier byte: low 6 bits of the 43h register (total level).
PATCH_CAR_TREMOLO	db	?	; +18: 30-byte patch, carrier byte: nonzero sets bit 7 of the 23h register (tremolo).
PATCH_CAR_VIBRATO	db	?	; +19: 30-byte patch, carrier byte: nonzero sets bit 6 of the 23h register (vibrato).
PATCH_CAR_KSR	db	?	; +1A: 30-byte patch, carrier byte: nonzero sets bit 4 of the 23h register (key scale rate).
		db	?	; +1B: not named
PATCH_MOD_WAVE	db	?	; +1C: 30-byte patch: modulator waveform, 2 bits written to the E0h register.
PATCH_CAR_WAVE	db	?	; +1D: 30-byte patch: carrier waveform, 2 bits written to the E3h register.
OPLPATCH		ends
PIT_CMD_CH2_SQUARE   	equ	0B6h	; PIT command B6h written to 43h before a channel 2 divisor: channel 2, low/high byte, mode 3 square wave.
PORT_PIT_CH2         	equ	42h	; PIT channel 2 data port: the speaker divisor is written low byte then high byte.
PORT_PIT_CMD         	equ	43h	; PIT mode/command port: the command byte is written here before the divisor bytes.
PORT_SPEAKER         	equ	61h	; System port 61h: bits 0-1 gate PIT channel 2 and enable the speaker; read, masked and written back.
PORT_MPU_DATA        	equ	330h	; MPU-401 data port: mpu_detect reads the acknowledge from it (mpu_write reaches it by dec dx from 331h).
PORT_MPU_CMD_STAT    	equ	331h	; MPU-401 command (out) and status (in) port: mpu_write polls it, mpu_detect writes reset and UART mode to it.
PORT_ADLIB_ADDR      	equ	388h	; AdLib register select port (written with the register number by adlib_write) and status port (read by adlib_status); the data port is reached by inc dx.
SONG_MAX_TRACKS      	equ	10h	; song_parse refuses a track count above 16; song_track_tab holds 16 far pointers.
SPK_GATE_BITS        	equ	3h	; Bits 0 (PIT channel 2 gate) and 1 (speaker data) of port 61h, ORed in to turn the speaker on.
SPK_TICK_HZ          	equ	64h	; Rate in ax given to tick_chan_start for spk_tick (100 Hz).
SPK_GATE_OFF_MASK    	equ	0FCh	; AND mask clearing bits 0-1 of port 61h: speaker off.
TICK_CHAN_SONG       	equ	0h	; Tick channel of song_tick: bx for tick_chan_start in song_timer_start, ax for tick_chan_stop.
TICK_CHAN_SPEAKER    	equ	1h	; Tick channel of spk_tick: bx for tick_chan_start in music_force_device.
TRACK_EVENT_SEG      	equ	2h	; song_track_tab entry: segment of the far pointer to the next event (the offset is at +0, read with lds si,cs:[bx]).
TRACK_DELTA_LO       	equ	40h	; song_track_tab entry: low word of the delta time left, counted down by song_tick.
TRACK_DELTA_HI       	equ	42h	; song_track_tab entry: high word of the delta time left; FFFFh marks an ended track.
TRACK_PREFIX         	equ	80h	; song_track_tab entry: channel prefix byte stored by meta 20h and ORed into a status whose channel is 0.

		JUMPS
		LOCALS
		.model	compact

		extrn	_tick_chan_start:near
		extrn	_tick_chan_stop:near
		extrn	_blit_mem_to_mem_far:far
		extrn	_blit_mem_to_page_far:far

		.data
music_state	db	000h	; word: 0 = music_detect not run yet, 1 = detected, 2 = device chosen
music_state_hi	db	000h
mpu_present	db	001h	; word: nonzero = MPU-401 present (cleared by mpu_detect and by an mpu_write timeout)
mpu_present_hi	db	000h
adlib_present	db	001h	; word: nonzero = AdLib present (set by adlib_detect)
adlib_present_hi	db	000h
adlib_bank_off	db	000h	; far pointer (offset, segment) to the AdLib patch bank (music_play's second argument)
adlib_bank_off_hi	db	000h
adlib_bank_seg	db	000h
adlib_bank_seg_hi	db	000h
music_detect_ran	db	000h	; word: set to 1 by music_detect; otherwise used only by the dead code in music_stop
music_detect_ran_hi	db	000h
music_dev_copy	dw	0000h	; word: copy of the device word cs:music_dev_word; music_play does nothing when it is 8000h
; three controller messages (B0 7B 00, B0 79 00, B0 07 00) and a word 1: no reader found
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

; blit_mem_to_mem(two words): dx:ax = the argument ([bp+6]:[bp+4]), calls _blit_mem_to_mem_far.
		public	_blit_mem_to_mem
; stack arguments of _blit_mem_to_mem
a_req	=	4	; far pointer to the blit request block
_blit_mem_to_mem	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_req+2]
		mov	ax,[bp+a_req]
		pop	bp
		call	far ptr _blit_mem_to_mem_far
		retn
_blit_mem_to_mem	endp

; blit_mem_to_page(two words): dx:ax = the argument, calls _blit_mem_to_page_far.
		public	_blit_mem_to_page
; stack arguments of _blit_mem_to_page
a_req	=	4	; far pointer to the blit request block
_blit_mem_to_page	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_req+2]
		mov	ax,[bp+a_req]
		pop	bp
		call	far ptr _blit_mem_to_page_far
		retn
_blit_mem_to_page	endp

; The player's work area in the code segment (0x80CC-0x85B4).
adlib_reg_shadow	label	byte	; AdLib register shadow: last value written to each OPL2 register (adlib_write), indexed by register
		db	256 dup (0)
song_track_tab	label	byte	; track table, indexed by 4*track: +0 far pointer to the track's next event (16 tracks), +40h dword delta time left (FFFF:FFFF = track ended), +80h byte channel prefix (meta 20h); from +0C0h not referenced
		db	512 dup (0)
spk_chan_note	label	byte	; speaker: the note sounding on each MIDI channel, one byte per channel (0 = none)
		db	32 dup (0)
spk_turn	label	byte	; speaker: word toggling 0/1, which of channels 1 and 2 spk_tick plays next
		db	2 dup (0)
spk_gate_on	label	byte	; speaker: byte, nonzero while the speaker gate (port 61h bits 0-1) is on
		db	1 dup (0)
spk_cur_divisor	label	byte	; speaker: word, the PIT divisor now programmed (0 = silent)
		db	2 dup (0)
spk_prog_transp	label	byte	; speaker: byte per program number, added to the note's offset in spk_divisor_tab (a transposition, 2 per semitone)
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,048h,030h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,018h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,030h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h
spk_chan_prog	label	byte	; speaker: program number of each MIDI channel (spk_ev_program)
		db	16 dup (0)
song_plays_left	label	byte	; word: play count left (music_play's third argument; song_tick decrements it at each end of song)
		db	2 dup (0)
song_base_off	label	byte	; far pointer to the start of the song (offset; segment in song_base_seg), for the replay
		db	2 dup (0)
song_base_seg	label	byte	; segment of song_base_off
		db	2 dup (0)
spk_divisor_tab	label	byte	; speaker: PIT divisor words, read at spk_divisor_tab[2*note + 30h + transposition]: 38 words of 1, then a descending period table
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
song_tracks_live	label	byte	; word: number of tracks still playing (from MThd; 0 = song ended, also forced by an mpu_write timeout)
		db	2 dup (0)
song_division	label	byte	; word: division, ticks per quarter note (from MThd)
		db	0C0h,000h
song_tempo_lo	label	byte	; tempo in microseconds per quarter note, low word (meta 51h)
		db	040h,042h
song_tempo_hi	label	byte	; tempo, high byte. song_timer_start loads it as a word, so it also reads the next byte
				; (nothing writes it), but uses only bl: that byte has no effect. The 10 bytes after it are not referenced
		db	00Fh,000h,000h,000h,000h,000h,000h,000h,000h,000h,0FFh,0FFh
music_dev_word	label	byte	; word: the device: 0 PC speaker, 4 MPU-401, 1 AdLib
		db	2 dup (0)

; Silences the current device (all notes off). Keeps bx; the handlers keep or lose the rest
;  (adlib_notes_off loses di).
		public	_music_silence
_music_silence	proc	near
		push	bx
		mov	bx,word ptr cs:music_dev_word
		cmp	bx,MUSIC_DEV_SPEAKER
		jne	short msil_not_spk
		call	_spk_notes_off
		jmp	short msil_done
msil_not_spk:	; not the speaker: the MPU-401?
		cmp	bx,MUSIC_DEV_MPU
		jne	short msil_not_mpu
		call	_mpu_notes_off
		jmp	short msil_done
msil_not_mpu:	; not the MPU-401: the AdLib?
		cmp	bx,MUSIC_DEV_ADLIB
		jne	short msil_done
		call	_adlib_notes_off
		jmp	short msil_done
msil_done:	; restore bx (an unknown device does nothing)
		pop	bx
		retn
_music_silence	endp

; MIDI file F7 (escape) event for the current device. In: ds:si -> its length byte; out: si past the event. Keeps ax.
		public	_song_ev_escape
_song_ev_escape	proc	near
		push	ax
		mov	ax,word ptr cs:music_dev_word
		cmp	ax,MUSIC_DEV_SPEAKER
		jne	short sesc_not_spk
		call	_spk_ev_escape
		jmp	short sesc_done
sesc_not_spk:	; not the speaker: the MPU-401?
		cmp	ax,MUSIC_DEV_MPU
		jne	short sesc_not_mpu
		call	_mpu_ev_escape
		jmp	short sesc_done
sesc_not_mpu:	; not the MPU-401: the AdLib?
		cmp	ax,MUSIC_DEV_ADLIB
		jne	short sesc_done
		call	_adlib_ev_escape
		jmp	short sesc_done
sesc_done:	; restore ax
		pop	ax
		retn
_song_ev_escape	endp

; MIDI file F0 (sysex) event for the current device. In: al = F0h, ch = 0, ds:si -> its length byte; out: si past it. Keeps cx.
		public	_song_ev_sysex
_song_ev_sysex	proc	near
		push	cx
		mov	cx,word ptr cs:music_dev_word
		cmp	cx,MUSIC_DEV_SPEAKER
		jne	short ssyx_not_spk
		call	_spk_ev_sysex
		jmp	short ssyx_done
ssyx_not_spk:	; not the speaker: the MPU-401?
		cmp	cx,MUSIC_DEV_MPU
		jne	short ssyx_not_mpu
		call	_mpu_ev_sysex
		jmp	short ssyx_done
ssyx_not_mpu:	; not the MPU-401: the AdLib?
		cmp	cx,MUSIC_DEV_ADLIB
		jne	short ssyx_done
		call	_adlib_ev_sysex
		jmp	short ssyx_done
ssyx_done:	; restore cx
		pop	cx
		retn
_song_ev_sysex	endp

; Channel voice event (status 80h-EFh) for the current device. In: al = status, ds:si -> data bytes,
; bx = the track's entry in song_track_tab (for the channel prefix at +80h); out: si past the event. Keeps cx.
		public	_song_ev_channel
_song_ev_channel	proc	near
		push	cx
		mov	cx,word ptr cs:music_dev_word
		cmp	cx,MUSIC_DEV_SPEAKER
		jne	short sch_not_spk
		call	_spk_ev_channel
		jmp	short sch_done
sch_not_spk:	; not the speaker: the MPU-401?
		cmp	cx,MUSIC_DEV_MPU
		jne	short sch_not_mpu
		call	_mpu_ev_channel
		jmp	short sch_done
sch_not_mpu:	; not the MPU-401: the AdLib?
		cmp	cx,MUSIC_DEV_ADLIB
		jne	short sch_done
		call	_adlib_ev_channel
		jmp	short sch_done
sch_done:	; restore cx
		pop	cx
		retn
_song_ev_channel	endp

; The song's timer tick: a far handler on tick channel 0 (installed by song_timer_start), one call per MIDI tick.
; Counts every live track's delta time down and plays the events that fall due. All registers kept.
		public	_song_tick
_song_tick	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	si
		push	ds
		mov	cx,word ptr cs:song_tracks_live	; cx = tracks still playing
		mov	ax,cx
		cmp	cx,0
		je	short stick_song_end
		jns	short stick_tracks
; the song has ended: one play less; replay it from the start or stop the timer channel
stick_song_end:
		dec	word ptr cs:song_plays_left
		je	short stick_stop_timer
		lds	si,dword ptr cs:song_base_off	; ds:si = start of the song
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
		call	_song_parse	; parse the file again and play the time-0 events (the timer rate is not recomputed)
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
		mov	cx,word ptr cs:song_tracks_live	; the new track count
		jmp	short stick_tracks
; last play done: stop tick channel 0
stick_stop_timer:
		cli
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,TICK_CHAN_SONG
		call	_tick_chan_stop
		pop	ds
		jmp	short stick_exit
; for each live track (cx of them): 32-bit delta at +40h/+42h
stick_tracks:
		mov	bx,offset song_track_tab
stick_track_loop:	; bx = the track's entry (4 bytes apart)
		mov	ax,cs:[bx+TRACK_DELTA_LO]
		mov	dx,cs:[bx+TRACK_DELTA_HI]
		cmp	dx,-1	; FFFFh in the high word: track ended, skip it without counting
		jne	short stick_count_down
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		jmp	stick_track_loop
; delta - 1; when it reaches 0 play the track's events up to the next nonzero delta
stick_count_down:
		dec	ax
		cmp	ax,0
		je	short stick_low_zero
		cmp	ax,0FFFFh
		jne	short stick_store_delta
		dec	dx	; borrow
		jmp	short stick_store_delta
stick_low_zero:	; low word 0: due only if the high word is 0 too
		cmp	dx,0
		jne	short stick_store_delta
		lds	si,cs:[bx]	; ds:si = the track's next event
		call	_song_track_step	; returns dx:ax = the next delta (FFFF:FFFF at end of track)
		mov	cs:[bx],si
		mov	si,ds
		mov	cs:[bx+TRACK_EVENT_SEG],si
stick_store_delta:	; store the delta and go to the next track
		mov	cs:[bx+TRACK_DELTA_LO],ax
		mov	cs:[bx+TRACK_DELTA_HI],dx
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		loop	stick_track_loop
stick_exit:	; restore and return far
		pop	ds
		pop	si
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retf
_song_tick	endp

; Sets the tick rate and installs song_tick on tick channel 0. Rate = division * 0F42h / (tempo >> 8)
; = division * 1000000 / tempo ticks per second (0F42h * 256 = 999936); with the defaults (division
; 192, tempo 0F4240h) 192 Hz. tick_chan_start refuses a rate of 500 or more. All registers kept.
; Called only when a song starts: a tempo event later in the song is stored but changes nothing.
		public	_song_timer_start
_song_timer_start	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		mov	ax,word ptr cs:song_division	; division
		mov	cx,0F42h
		mul	cx	; dx:ax = division * 3906
		mov	cx,word ptr cs:song_tempo_lo
		mov	bx,word ptr cs:song_tempo_hi
		mov	cl,ch	; cx = tempo >> 8 (bits 8-23 of the 24-bit tempo)
		mov	ch,bl
		div	cx	; ax = ticks per second
		mov	cx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,cx	; ax = rate
		mov	dx,@code	; dx:cx = far handler
		mov	cx,offset _song_tick
		mov	bx,TICK_CHAN_SONG	; bx = tick channel 0
		call	_tick_chan_start
		pop	ds
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_song_timer_start	endp

; song_timer_start with bx, dx, ds, es saved around it; called once, by song_start.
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

; Sends al, then cx bytes from ds:si, to the MPU-401. Out: si past the bytes, cx = 0; ax, dx lost.
; cx = 0 on entry would send 65536 bytes (loop).
		public	_mpu_send_run
_mpu_send_run	proc	near
		mov	ah,al
		call	_mpu_write
msend_loop:	; one data byte
		lodsb
		mov	ah,al
		call	_mpu_write
		loop	msend_loop
		retn
_mpu_send_run	endp

; Plays one track's events until a nonzero delta time. In: ds:si -> the status byte of the next event,
; bx = the track's entry in song_track_tab. Out: dx:ax = delta time to the next event, ds:si -> that event
; (normalised), or dx:ax = FFFF:FFFF at the end of the track. Keeps cx.
		public	_song_track_step
_song_track_step	proc	near
		push	cx
tstep_event:	; one event
		lodsb	; the status byte
; a data byte here would be running status: not decoded, this byte and the next are dropped
		test	al,MIDI_STATUS_BIT
		jne	short tstep_status
		lodsb
		jmp	short tstep_next_delta
tstep_status:	; a status byte: by kind
		xor	ch,ch	; ch = 0 for the handlers' byte counts in cx
		cmp	al,MIDI_SYSEX
		jl	short tstep_channel	; signed: 80h-EFh, a channel voice event
		je	short tstep_sysex	; F0h: sysex
		cmp	al,MIDI_ESCAPE
		jne	short tstep_meta	; F7h: escape; any other status is read as a meta event (FFh is not checked)
		call	_song_ev_escape
		jmp	short tstep_next_delta
tstep_sysex:	; F0h
		call	_song_ev_sysex
		jmp	short tstep_next_delta
tstep_channel:	; 80h-EFh
		call	_song_ev_channel
		jmp	short tstep_next_delta
; meta event: al = type, ah = length (one byte)
tstep_meta:
		lodsw
; 51h tempo: three bytes, high first, into song_tempo_hi (high byte) and song_tempo_lo (low word)
		cmp	al,MIDI_META_TEMPO
		jne	short tstep_not_tempo
		lodsb
		mov	byte ptr cs:song_tempo_hi,al
		lodsw
		xchg	ah,al
		mov	word ptr cs:song_tempo_lo,ax
		jmp	short tstep_next_delta
tstep_not_tempo:	; not a tempo
; 2Fh end of track: the delta becomes FFFF:FFFF and one track less is playing
;  (the lodsw reads two bytes past the event; si is not used again)
		cmp	al,MIDI_META_EOT
		jne	short tstep_not_eot
		lodsw
		mov	ax,TRACK_ENDED
		mov	dx,ax
		dec	word ptr cs:song_tracks_live
		jmp	short tstep_exit
tstep_not_eot:	; not an end of track
; 20h channel prefix: kept per track at +80h, used for events whose status has channel 0
		cmp	al,MIDI_META_CHAN_PREFIX
		jne	short tstep_meta_skip
		lodsb
		mov	cs:[bx+TRACK_PREFIX],al
		jmp	short tstep_next_delta
; any other meta event: skip its data
tstep_meta_skip:
		mov	cl,ah
		add	si,cx
		jmp	short tstep_next_delta
; delta time of the next event: zero = play it now
tstep_next_delta:
		call	_midi_read_varlen
		jne	short tstep_delta_wait
		jmp	tstep_event
tstep_delta_wait:	; a nonzero delta: return it with the pointer normalised
		call	_song_ptr_norm
tstep_exit:	; restore cx
		pop	cx
		retn
_song_track_step	endp

; Starts every track: reads its first delta time, plays its time-0 events, and stores the delta at
; +40h and the pointer at +0 of its song_track_tab entry. Uses song_tracks_live tracks; ax, bx, cx, dx, si, ds lost.
		public	_song_tracks_prime
_song_tracks_prime	proc	near
		mov	cx,word ptr cs:song_tracks_live
		mov	bx,offset song_track_tab
prime_loop:	; one track
		lds	si,cs:[bx]
		call	_midi_read_varlen
		jne	short prime_store
		call	_song_track_step
prime_store:	; store the delta (dx:ax) and the event pointer
		mov	cs:[bx+TRACK_DELTA_LO],ax
		mov	cs:[bx+TRACK_DELTA_HI],dx
		mov	cs:[bx],si
		mov	ax,ds
		mov	cs:[bx+TRACK_EVENT_SEG],ax
		inc	bx
		inc	bx
		inc	bx
		inc	bx
		loop	prime_loop
		retn
_song_tracks_prime	endp

; The body of music_play (reached by jmp, so the arguments are music_play's): [bp+4] far pointer to
; the MIDI file, [bp+8] far pointer to the AdLib patch bank (-> adlib_bank_off), [bp+0Ch] play count (-> song_plays_left).
; Parses the file and starts the timer. Returns ax = 1 if started, 0 if the file was refused.
; (A play count of 0 would be decremented to FFFFh by song_tick: 65536 plays.)
		public	_song_start
; stack arguments of _song_start
a_song	=	4	; far pointer to the MIDI file
a_bank	=	8	; far pointer to the AdLib patch bank
a_plays	=	0Ch	; play count
_song_start	proc	near
		push	bp
		mov	bp,sp
		push	es
		push	ds
		push	si
		push	di
		mov	ax,[bp+a_plays]
		mov	word ptr cs:song_plays_left,ax	; play count
		les	si,[bp+a_bank]
		mov	word ptr adlib_bank_off,si
		mov	si,es	; the patch bank
		mov	word ptr adlib_bank_seg,si
		lds	si,[bp+a_song]
		mov	word ptr cs:song_base_off,si	; the song, kept for the replay
		mov	ax,ds
		mov	word ptr cs:song_base_seg,ax
		call	_song_parse
		and	ax,ax
		je	short sstart_exit
		call	_song_timer_restart
		mov	ax,1
sstart_exit:	; ax = 0 if the file was refused, 1 if the song started
		pop	di
		pop	si
		pop	ds
		pop	es
		pop	bp
		retn
_song_start	endp

; Checks the MIDI file at ds:si and fills the track table. Out: ax = FFFFh if good (tracks primed,
; song_tracks_live = track count, song_division = division), 0 if refused. bx, cx, dx, si, ds lost.
		public	_song_parse
_song_parse	proc	near
		cmp	word ptr [si],MIDI_TAG_MT	; 'MT'
		jne	parse_refused
		inc	si
		inc	si
		cmp	word ptr [si],MIDI_TAG_HD	; 'hd'
		jne	parse_refused
		inc	si
		inc	si
		cmp	word ptr [si],0	; header length, big-endian 00000006: high word
		jne	parse_refused
		inc	si
		inc	si
		cmp	word ptr [si],MIDI_HDR_LEN_BE	; low word (6)
		jne	short parse_refused
		inc	si
		inc	si
		cmp	word ptr [si],MIDI_FORMAT_2_BE	; only format 2 is refused (0 and 1 play, and so would any other word)
		je	short parse_refused
		inc	si
		inc	si
		lodsw
		xchg	ah,al	; number of tracks, big-endian: 1-16 (the test is a signed jg: 8000h-FFFFh pass too)
		cmp	ax,0
		je	short parse_refused
		cmp	ax,SONG_MAX_TRACKS
		jg	short parse_refused
		mov	word ptr cs:song_tracks_live,ax
		lodsw
		xchg	ah,al	; division, big-endian; bit 15 (SMPTE) refused
		test	ah,MIDI_DIV_SMPTE
		jne	short parse_refused
		mov	word ptr cs:song_division,ax
		mov	cx,word ptr cs:song_tracks_live
		mov	bx,offset song_track_tab
; each track chunk: 'MTrk', a length below 64K; the pointer to its data goes into the table
parse_track_loop:
		call	_song_ptr_norm
		lodsw
		cmp	ax,MIDI_TAG_MT	; 'MT'
		jne	short parse_refused
		lodsw
		cmp	ax,MIDI_TAG_RK	; 'rk'
		jne	short parse_refused
		lodsw
		cmp	ax,0	; length, high word: must be 0
		jne	short parse_refused
		lodsw	; length, low word (big-endian)
		mov	cs:[bx],si
		inc	bx
		inc	bx
		mov	cs:[bx],ds	; far pointer to the first delta time
		inc	bx
		inc	bx
		xchg	ah,al
		add	si,ax
		jb	short parse_refused	; a track that wraps the offset is refused
		loop	parse_track_loop
		call	_song_tracks_prime
		mov	ax,0FFFFh
		jmp	short parse_ret
parse_refused:	; ax = 0: refused
		xor	ax,ax
parse_ret:	; ax = 0FFFFh if parsed
		retn
_song_parse	endp

; Reads a MIDI variable-length quantity (1-4 bytes, 7 bits each, high first, bit 7 = more) at ds:si
; into dx:ax; si past it; ZF set if the value is zero. Keeps bx, cx.
		public	_midi_read_varlen
_midi_read_varlen	proc	near
		xor	ax,ax
		mov	dx,ax
		lodsb
		test	al,MIDI_VARLEN_MORE
		je	short varlen_set_zf	; one byte
		mov	ah,al
		lodsb
		test	al,MIDI_VARLEN_MORE
		jne	short varlen_three	; two bytes: ax = (b1 & 7Fh) << 7 | b2
		and	ax,MIDI_VARLEN_DATA2
		shl	al,1
		shr	ax,1
		jmp	short varlen_set_zf
varlen_three:	; a third byte
		xchg	dx,ax
		lodsb
		test	al,MIDI_VARLEN_MORE
		jne	short varlen_four	; three bytes
		xchg	dl,ah
		xchg	dh,dl
		and	dx,MIDI_VARLEN_DATA2
		shl	ax,1
		shl	al,1
		shr	dl,1
		rcr	ax,1
		shr	dl,1
		rcr	ax,1
		jmp	short varlen_set_zf
; four bytes (bit 7 of the fourth is not tested)
varlen_four:
		mov	ah,al
		lodsb
		xchg	dx,ax
		and	dx,MIDI_VARLEN_DATA2
		shl	dl,1
		shr	dx,1
		shl	ax,1
		shl	al,1
		shr	dl,1
		rcr	ax,1
		shr	dl,1
		rcr	ax,1
; ZF = (dx:ax == 0)
varlen_set_zf:
		push	bx
		mov	bx,ax
		or	bx,dx
		pop	bx
		retn
_midi_read_varlen	endp

; music_detect(): once only, probes the MPU-401 and the AdLib. Returns ax = cx = mask of the devices
; found (4 = MPU-401, 1 = AdLib), flags set from it; FFFFh on any later call. Leaves the device word
; (music_dev_word, music_dev_copy) at 1 whether or not an AdLib was found. DS = DGROUP on entry.
		public	_music_detect
_music_detect	proc	near
		mov	cx,0FFFFh
		mov	ax,word ptr music_state
		and	ax,ax
		jne	short mdet_ret
		mov	ax,1
		mov	word ptr music_state,ax	; detection done
		xor	cx,cx
		mov	word ptr music_detect_ran,ax
		push	cx
		call	_mpu_detect
		pop	cx
		mov	ax,MUSIC_DEV_MPU
		je	short mdet_probe_adlib	; ZF from mpu_detect: absent
		or	cx,ax
mdet_probe_adlib:	; cx = the devices found so far; now the AdLib
		push	cx
		call	_adlib_detect
		pop	cx
		mov	ax,MUSIC_DEV_ADLIB
		je	short mdet_set_device	; ZF from adlib_detect: absent
		or	cx,ax
mdet_set_device:	; the device word is set to ax
		mov	word ptr cs:music_dev_word,ax	; ax = 1 here on both paths
		mov	word ptr music_dev_copy,ax
mdet_ret:	; returns the mask of devices found, ZF set if none
		mov	ax,cx
		and	ax,ax
		retn
_music_detect	endp

; music_set_device(mask): music_force_device, but only on the first call after music_detect
; (music_state 1 -> 2); otherwise returns FFFFh. Falls into music_force_device.
		public	_music_set_device
_music_set_device	proc	near
		mov	cx,0FFFFh
		mov	ax,word ptr music_state
		cmp	ax,1
		jne	short mforce_ret
		mov	ax,2
		mov	word ptr music_state,ax
_music_set_device	endp

; music_force_device(mask): the lowest set bit of the mask becomes the device word (music_dev_word, music_dev_copy);
; a mask of 0 chooses the PC speaker (0) and starts spk_tick on tick channel 1 at 100 Hz.
; Returns ax = cx = the device word, flags set from it. DS = DGROUP on entry.
		public	_music_force_device
; stack arguments of _music_force_device
a_mask	=	4	; device mask
_music_force_device	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+a_mask]
		pop	bp
		mov	cx,0
; cx = number of the lowest set bit
mforce_bit_loop:
		shr	ax,1
		jb	short mforce_bit_found
		inc	cx
		cmp	cx,16
		jne	mforce_bit_loop
		xor	ax,ax
		jmp	short mforce_speaker
mforce_bit_found:	; the lowest set bit of the mask
		mov	ax,0
		rcl	ax,1	; ax = 1 (the carry from the shr)
		shl	ax,cl	; ax = 1 << cx
mforce_store:	; that bit alone becomes the device
		mov	word ptr cs:music_dev_word,ax
		mov	word ptr music_dev_copy,ax
		mov	cx,ax
mforce_ret:	; returns the device, ZF set if none
		mov	ax,cx
		and	ax,ax
		retn
; mask 0: the PC speaker
mforce_speaker:
		mov	bx,TICK_CHAN_SPEAKER	; bx = tick channel 1
		mov	ax,SPK_TICK_HZ	; ax = 100 Hz
		mov	dx,@code
		mov	cx,offset _spk_tick	; dx:cx = far handler
		call	_tick_chan_start
		xor	ax,ax
		mov	byte ptr cs:spk_gate_on,al	; speaker gate off
		mov	word ptr cs:spk_cur_divisor,ax	; no divisor programmed
		jmp	mforce_store
_music_force_device	endp

; music_play(song far ptr, patch bank far ptr, play count): stops the song playing, silences the
; device and jumps to song_start with the same stack. Returns 1 if the song started, 0 if the file
; was refused or music_dev_copy is 8000h (no music).
		public	_music_play
_music_play	proc	near
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,word ptr music_dev_copy
		cmp	ax,MUSIC_DEV_NONE
		mov	ax,0
		je	short mplay_no_music
		mov	ax,TICK_CHAN_SONG
		call	_tick_chan_stop	; stop tick channel 0
		pop	ds
		call	_music_silence
		jmp	_song_start
mplay_no_music:	; no music device (MUSIC_DEV_NONE): return ax = 0
		pop	ds
		and	ax,ax
		retn
_music_play	endp

; music_playing(): ax = number of tracks still playing or, if 0, the play count left; ZF set when
; both are 0 (the song is over).
		public	_music_playing
_music_playing	proc	near
		mov	ax,word ptr cs:song_tracks_live
		and	ax,ax
		jne	short mplaying_ret
		mov	ax,word ptr cs:song_plays_left
		and	ax,ax
mplaying_ret:	; ZF set and ax = 0 when nothing plays
		retn
_music_playing	endp

; music_stop(): stops tick channel 0 and silences the device.
		public	_music_stop
_music_stop	proc	near
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,TICK_CHAN_SONG
		call	_tick_chan_stop
		pop	ds
		call	_music_silence
		retn
; Dead code, not reached (after the retn): the same with music_detect_ran set to 1 first (a pause?) ...
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,1
		mov	word ptr music_detect_ran,ax
		mov	ax,TICK_CHAN_SONG
		call	_tick_chan_stop
		pop	ds
		call	_music_silence
		retn
; ... and, dead too: restart the song timer if music_detect_ran is nonzero (a resume?).
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,word ptr music_detect_ran
		and	ax,ax
		je	short mstop_dead_ret
		call	_song_timer_start
mstop_dead_ret:	; restore ds
		pop	ds
		retn
_music_stop	endp

; Writes the byte ah to the MPU-401: waits for status port 331h bit 40h clear (ready for output,
; up to 65536 polls), then data port 330h. On timeout clears mpu_present (MPU present) and the track
; count song_tracks_live, which ends the song. al lost, dx = 330h (331h on timeout); cx kept.
		public	_mpu_write
_mpu_write	proc	near
		push	cx
		xor	cx,cx
		mov	dx,PORT_MPU_CMD_STAT
mpuw_wait:	; poll the status port until the MPU-401 can take a byte (up to 65536 reads)
		in	al,dx
		test	al,MPU_STAT_OUT_BUSY
		loopne	mpuw_wait
		jne	short mpuw_timeout
		dec	dx
		mov	al,ah
		out	dx,al
mpuw_exit:	; restore cx
		pop	cx
		retn
; timeout: cx = 0 here
mpuw_timeout:
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	word ptr mpu_present,cx
		pop	ds
		mov	word ptr cs:song_tracks_live,cx
		jmp	mpuw_exit
_mpu_write	endp

; midi_drum_on(note, velocity): note on, MIDI channel 10 (status 99h), straight to the MPU-401
; whatever the device word is. Jumps into midi_send_msg3 with the same stack.
		public	_midi_drum_on
_midi_drum_on	proc	near
		mov	ah,MIDI_NOTE_ON_CH10
		jmp	short _midi_send_msg3
		mov	ah,MIDI_NOTE_OFF_CH10	; dead code, not reached: 89h = note off on channel 10, would fall into midi_send_msg3
_midi_drum_on	endp

; Sends the 3-byte MIDI message ah, [bp+4], [bp+6] to the MPU-401. Keeps dx; ax lost.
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

; Normalises the far pointer ds:si: si &= 15, ds += si >> 4. Keeps ax, bx.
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

; A short delay between PIT port writes (loop of 4). Keeps cx.
		public	_spk_io_delay
_spk_io_delay	proc	near
		push	cx
		mov	cx,4
spkdly_loop:	; four empty turns
		loop	spkdly_loop
		pop	cx
		retn
; Dead code, not reached (after the retn): ends the song (track count 0) and sends controllers 7Bh
; (all notes off), 79h (reset controllers) and 07h (volume), each with value 7Fh, on the 16 channels B0h-BFh.
		push	cx
		mov	word ptr cs:song_tracks_live,0
		mov	cx,MIDI_CHANNELS
		mov	bh,MIDI_CONTROL
spkdly_dead_chan:	; dead code: one channel
		mov	bl,MIDI_CC_ALL_NOTES_OFF
		call	_mpu_send_ctrl_7f
		mov	bl,MIDI_CC_RESET_CTRLS
		call	_mpu_send_ctrl_7f
		mov	bl,MIDI_CC_VOLUME
		call	_mpu_send_ctrl_7f
		inc	bh
		loop	spkdly_dead_chan
		pop	cx
		retn
_spk_io_delay	endp

; Sends status bh, controller bl, value 7Fh to the MPU-401. Called only from the dead code in spk_io_delay.
		public	_mpu_send_ctrl_7f
_mpu_send_ctrl_7f	proc	near
		mov	ah,bh
		call	_mpu_write
		mov	ah,bl
		call	_mpu_write
		mov	ah,MIDI_DATA_MAX
		call	_mpu_write
		retn
_mpu_send_ctrl_7f	endp

; MPU-401 probe (skipped if mpu_present is already 0): waits for 331h bit 40h clear, writes the reset
; command FFh to 331h, waits (3 tries of 1388h polls) for bit 80h clear and the acknowledge FEh on
; 330h, then writes 3Fh (UART mode) to 331h. Any failure clears mpu_present. Returns ax = mpu_present, ZF set
; if absent; bx, dx kept.
		public	_mpu_detect
_mpu_detect	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		cmp	word ptr mpu_present,0
		je	short mpudet_exit
		mov	cx,MPU_POLL_LIMIT
		mov	dx,PORT_MPU_CMD_STAT
mpudet_wait_cmd:	; poll the status port
		in	al,dx
		test	al,MPU_STAT_OUT_BUSY
		loopne	mpudet_wait_cmd	; wait until the MPU-401 accepts a command
		jne	short mpudet_absent
		mov	al,MPU_CMD_RESET
		out	dx,al	; command FFh: reset
		mov	bx,3
mpudet_ack_try:	; up to three waits for the acknowledge (bx)
		mov	cx,MPU_POLL_LIMIT
		mov	dx,PORT_MPU_CMD_STAT
mpudet_wait_data:	; poll the status port
		in	al,dx
		test	al,MPU_STAT_NO_DATA
		loopne	mpudet_wait_data	; wait for a byte to read
		jne	short mpudet_no_ack
		mov	dx,PORT_MPU_DATA
		in	al,dx
		cmp	al,MPU_ACK	; FEh = acknowledge
		jne	short mpudet_no_ack
		mov	cx,MPU_POLL_LIMIT
		mov	dx,PORT_MPU_CMD_STAT
mpudet_wait_uart:	; poll until the next command can be sent
		in	al,dx
		test	al,MPU_STAT_OUT_BUSY
		loopne	mpudet_wait_uart
		jne	short mpudet_absent
		mov	dx,PORT_MPU_CMD_STAT
		mov	al,MPU_CMD_UART
		out	dx,al	; command 3Fh: UART mode
		jmp	short mpudet_exit
mpudet_no_ack:	; nothing to read in time
		dec	bx	; no acknowledge: wait again (the reset is not sent again)
		jne	mpudet_ack_try
mpudet_absent:	; no MPU-401
		mov	word ptr mpu_present,0
mpudet_exit:	; the pops below do not mirror the pushes: see the next lines
; original bug: pushed ax, bx, cx, dx but pops dx, cx, bx, cx: cx is not restored, it returns the
; caller's ax (ax is reloaded below; music_detect saves its cx itself)
		pop	dx
		pop	cx
		pop	bx
		pop	cx
		mov	ax,word ptr mpu_present
		and	ax,ax
		retn
_mpu_detect	endp

; MPU-401 silence: note on with velocity 0 for notes 7Fh..1 on statuses 99h..91h (MIDI channels 10..2);
; channel 1 (90h) and note 0 are left out. Keeps ax, bx, cx, dx.
		public	_mpu_notes_off
_mpu_notes_off	proc	near
		push	dx
		push	cx
		push	bx
		push	ax
		mov	bx,9009h	; bh = 90h note on, bl = channel 9..1
mpuoff_chan_loop:	; one channel: notes 7Fh down to 1 (cx)
		mov	cx,MIDI_DATA_MAX
mpuoff_note_loop:	; status, note, then the third byte
		mov	ah,bh
		add	ah,bl
		call	_mpu_write
		mov	ah,cl
		call	_mpu_write
		xor	ah,ah
		call	_mpu_write
		loop	mpuoff_note_loop
		dec	bl
		jne	mpuoff_chan_loop
		pop	ax
		pop	bx
		pop	cx
		pop	dx
		retn
_mpu_notes_off	endp

; F7 (escape) event on the MPU-401: a one-byte length, then the bytes sent as they are. In: ds:si ->
; the length; out: si past the event. Keeps ax, cx; dx lost. (A length of 1 leaves cl = 0: 65536 bytes.)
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

; F0 (sysex) event on the MPU-401: sends al = F0h, then the bytes counted by the one-byte length at
; ds:si (ch = 0 from song_track_step). Keeps cx; ax, dx lost.
		public	_mpu_ev_sysex
_mpu_ev_sysex	proc	near
		push	cx
		mov	cl,[si]
		inc	si
		call	_mpu_send_run
		pop	cx
		retn
_mpu_ev_sysex	endp

; Channel event on the MPU-401: the status (if its channel is 0, the track's channel prefix is put in)
; and its data bytes: 1 for Cx, 2 for the rest - so Dx (channel pressure, one data byte) is sent and
; skipped as two, in this handler and in the other two. In: al = status, ds:si, bx = track entry. Keeps cx.
		public	_mpu_ev_channel
_mpu_ev_channel	proc	near
		push	cx
		test	al,MIDI_CHAN_MASK
		jne	short mpuch_have_chan
		or	al,cs:[bx+TRACK_PREFIX]
mpuch_have_chan:	; cx = data bytes: 2, or 1 for a program change
		mov	cx,2
		mov	ah,al
		and	ah,MIDI_STATUS_MASK
		cmp	ah,MIDI_PROGRAM
		jne	short mpuch_send
		dec	cx
mpuch_send:	; send the status and the data
		call	_mpu_send_run
		pop	cx
		retn
_mpu_ev_channel	endp

; AdLib detection: sets adlib_present to 1 if adlib_probe finds an OPL2 (and then resets the chip), else 0.
; Returns ax = adlib_present, ZF set if absent.
		public	_adlib_detect
_adlib_detect	proc	near
		mov	ax,1
		mov	word ptr adlib_present,ax
		call	_adlib_probe
		je	short adet_absent
		call	_adlib_reset
		jmp	short adet_ret
adet_absent:	; the probe failed
		mov	word ptr adlib_present,0
adet_ret:	; returns adlib_present, ZF set if absent
		mov	ax,word ptr adlib_present
		and	ax,ax
		retn
; Dead code, not reached (after the retn): patches 1-6 on voices 0-5 (adlib_program: al = patch, ah = voice).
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

; Loads patch al of the bank on FM voice ah. All registers kept.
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

; Loads program bx of the patch bank (far pointer adlib_bank_off) on FM voice ah. The bank: word [0Ch] =
; offset of a list of 12-byte entries whose first word is the patch's index, word [10h] = offset of
; the 30-byte patches (the layout of an AdLib .BNK instrument bank). ax, bx, cx lost; si, di, ds, es kept.
		public	_adlib_bank_patch
_adlib_bank_patch	proc	near
		push	si
		push	di
		push	ds
		push	es
		mov	si,DGROUP
		mov	ds,si
		lds	si,dword ptr adlib_bank_off
		mov	di,[si+BANK_LIST_OFS]	; di -> the entry list
		add	di,si
		add	bx,bx
		add	bx,bx
		mov	cx,bx
		add	bx,bx
		add	bx,cx	; bx = program * 12
		add	di,bx
		mov	bx,[di]	; bx = the patch's index
		add	bx,bx
		mov	di,bx
		add	bx,bx
		add	bx,bx
		add	bx,bx
		add	bx,bx
		sub	bx,di	; bx = index * 30
		mov	di,[si+BANK_PATCHES_OFS]
		add	di,si
		add	di,bx	; ds:di -> the patch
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

; Writes the 30-byte patch at ds:[bx+di] (bx = 0 from the caller) to FM voice al. Keeps ax, bx, cx, dx.
; Patch bytes: [0] nonzero = percussion, [2..0Eh] the modulator, [0Fh..1Bh] the carrier (same order, +0Dh),
; [1Ch]/[1Dh] their waveforms. Registers: C0+voice, then 40/60/80/20 + operator offset for the modulator,
; +3 for the carrier, then E0. The key scale level bits (patch[2], patch[0Fh]) are computed as
; (x >> 2) & 0C0h, which is always 0. Register 01 (waveform select enable) is left 0 by adlib_reset
; and never set in this file.
		public	_adlib_load_patch
_adlib_load_patch	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	ax
		mov	ah,OPL_REG_KBD_SPLIT	; register 08 = 0
		mov	al,0
		call	_adlib_write
		pop	ax
		mov	dh,[bx+di]
		and	dh,dh
		jne	apatch_perc	; percussion patch: the short form at apatch_perc
apatch_melodic:	; a melodic patch: the full form
; C0+voice: feedback (patch[4]) << 1 | connection (patch[0Eh] bit 0, inverted)
		mov	dl,al
		add	dl,OPL_REG_FEEDBACK
		mov	dh,[bx+di+PATCH_MOD_FEEDBACK]
		and	dh,7
		shl	dh,1
		mov	ah,[bx+di+PATCH_MOD_CONNECT]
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
		mov	di,offset DGROUP:_adlib_op_ofs	; al = operator offset of the voice (adlib_op_ofs[voice])
		add	di,ax
		mov	al,[di]
		pop	di
		pop	ds
; modulator. 40+op: total level (patch[0Ah]); the key scale bits come out 0
		mov	dl,al
		add	dl,OPL_REG_LEVEL
		mov	dh,[bx+di+PATCH_MOD_LEVEL]
		and	dh,OPL_LEVEL_MASK
		mov	ah,[bx+di+PATCH_MOD_KSL]
		shr	ah,1
		shr	ah,1
		and	ah,OPL_KSL_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 60+op: attack (patch[5]) << 4 | decay (patch[8])
		mov	dl,al
		add	dl,OPL_REG_ATTACK_DECAY
		mov	dh,[bx+di+PATCH_MOD_ATTACK]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_MOD_DECAY]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 80+op: sustain (patch[6]) << 4 | release (patch[9])
		mov	dl,al
		add	dl,OPL_REG_SUSTAIN_REL
		mov	dh,[bx+di+PATCH_MOD_SUSTAIN]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_MOD_RELEASE]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 20+op: multiplier (patch[3]) | 80h tremolo ([0Bh]) | 40h vibrato ([0Ch]) | 20h sustained ([7]) | 10h key scale rate ([0Dh])
		mov	dl,al
		add	dl,OPL_REG_CHAR
		mov	dh,[bx+di+PATCH_MOD_MULT]
		and	dh,OPL_NIBBLE_MASK
		mov	ah,[bx+di+PATCH_MOD_TREMOLO]
		and	ah,ah
		je	short apatch_mod_no_trem
		or	dh,OPL_CHAR_TREMOLO
apatch_mod_no_trem:	; modulator: vibrato flag?
		mov	ah,[bx+di+PATCH_MOD_VIBRATO]
		and	ah,ah
		je	short apatch_mod_no_vib
		or	dh,OPL_CHAR_VIBRATO
apatch_mod_no_vib:	; modulator: sustained flag?
		mov	ah,[bx+di+PATCH_MOD_SUSTAINED]
		and	ah,ah
		je	short apatch_mod_no_sus
		or	dh,OPL_CHAR_SUSTAINED
apatch_mod_no_sus:	; modulator: KSR flag?
		mov	ah,[bx+di+PATCH_MOD_KSR]
		and	ah,ah
		je	short apatch_mod_wr20
		or	dh,OPL_CHAR_KSR
apatch_mod_wr20:	; write the modulator's characteristics byte
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; carrier. 43+op: total level (patch[17h])
		mov	dl,al
		add	dl,OPL_REG_LEVEL_CAR
		mov	dh,[bx+di+PATCH_CAR_LEVEL]
		and	dh,OPL_LEVEL_MASK
		mov	ah,[bx+di+PATCH_CAR_KSL]
		shr	ah,1
		shr	ah,1
		and	ah,OPL_KSL_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 63+op: attack (patch[12h]) << 4 | decay (patch[15h])
		mov	dl,al
		add	dl,OPL_REG_ATK_DEC_CAR
		mov	dh,[bx+di+PATCH_CAR_ATTACK]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_CAR_DECAY]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 83+op: sustain (patch[13h]) << 4 | release (patch[16h])
		mov	dl,al
		add	dl,OPL_REG_SUS_REL_CAR
		mov	dh,[bx+di+PATCH_CAR_SUSTAIN]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_CAR_RELEASE]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; 23+op: multiplier (patch[10h]) | tremolo ([18h]) | vibrato ([19h]) | sustained ([14h]) | key scale rate ([1Ah])
		mov	dl,al
		add	dl,OPL_REG_CHAR_CAR
		mov	dh,[bx+di+PATCH_CAR_MULT]
		and	dh,OPL_NIBBLE_MASK
		mov	ah,[bx+di+PATCH_CAR_TREMOLO]
		and	ah,ah
		je	short apatch_car_no_trem
		or	dh,OPL_CHAR_TREMOLO
apatch_car_no_trem:	; carrier: vibrato flag?
		mov	ah,[bx+di+PATCH_CAR_VIBRATO]
		and	ah,ah
		je	short apatch_car_no_vib
		or	dh,OPL_CHAR_VIBRATO
apatch_car_no_vib:	; carrier: sustained flag?
		mov	ah,[bx+di+PATCH_CAR_SUSTAINED]
		and	ah,ah
		je	short apatch_car_no_sus
		or	dh,OPL_CHAR_SUSTAINED
apatch_car_no_sus:	; carrier: KSR flag?
		mov	ah,[bx+di+PATCH_CAR_KSR]
		and	ah,ah
		je	short apatch_car_wr23
		or	dh,OPL_CHAR_KSR
apatch_car_wr23:	; write the carrier's characteristics byte
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
; E0+op, E3+op: waveforms (patch[1Ch], patch[1Dh])
		mov	dl,al
		add	dl,OPL_REG_WAVEFORM
		mov	dh,[bx+di+PATCH_MOD_WAVE]
		and	dh,3
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,OPL_REG_WAVEFORM_CAR
		mov	dh,[bx+di+PATCH_CAR_WAVE]
		and	dh,3
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
apatch_exit:	; restore and return
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
; percussion patch (patch[0] nonzero): only the modulator fields, to operator offset 1 (41h, 61h, 81h, 21h)
apatch_perc:
		mov	al,1
		mov	dl,al
		add	dl,OPL_REG_LEVEL
		mov	dh,[bx+di+PATCH_MOD_LEVEL]
		and	dh,OPL_LEVEL_MASK
		mov	ah,[bx+di+PATCH_MOD_KSL]
		shr	ah,1
		shr	ah,1
		and	ah,OPL_KSL_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,OPL_REG_ATTACK_DECAY
		mov	dh,[bx+di+PATCH_MOD_ATTACK]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_MOD_DECAY]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,OPL_REG_SUSTAIN_REL
		mov	dh,[bx+di+PATCH_MOD_SUSTAIN]
		and	dh,OPL_NIBBLE_MASK
		shl	dh,1
		shl	dh,1
		shl	dh,1
		shl	dh,1
		mov	ah,[bx+di+PATCH_MOD_RELEASE]
		and	ah,OPL_NIBBLE_MASK
		or	dh,ah
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		mov	dl,al
		add	dl,OPL_REG_CHAR
		mov	dh,[bx+di+PATCH_MOD_MULT]
		and	dh,OPL_NIBBLE_MASK
		mov	ah,[bx+di+PATCH_MOD_TREMOLO]
		and	ah,ah
		je	short apatch_prc_no_trem
		or	dh,OPL_CHAR_TREMOLO
apatch_prc_no_trem:	; percussion: vibrato flag?
		mov	ah,[bx+di+PATCH_MOD_VIBRATO]
		and	ah,ah
		je	short apatch_prc_no_vib
		or	dh,OPL_CHAR_VIBRATO
apatch_prc_no_vib:	; percussion: sustained flag?
		mov	ah,[bx+di+PATCH_MOD_SUSTAINED]
		and	ah,ah
		je	short apatch_prc_no_sus
		or	dh,OPL_CHAR_SUSTAINED
apatch_prc_no_sus:	; percussion: KSR flag?
		mov	ah,[bx+di+PATCH_MOD_KSR]
		and	ah,ah
		je	short apatch_prc_wr21
		or	dh,OPL_CHAR_KSR
apatch_prc_wr21:	; write the percussion operator's characteristics byte
		push	ax
		mov	ah,dl
		mov	al,dh
		call	_adlib_write
		pop	ax
		jmp	apatch_exit
_adlib_load_patch	endp

; AdLib silence: adlib_note(voice, 0, 0, 0) - key off - for voices 1..9. Keeps ax; bx, di lost.
; Original bug: the channel events use voices 0..8, so voice 0 is never keyed off, and voice 9 reads
; the byte after adlib_op_ofs (59h, the first of fnumtab) and writes registers 9Ch, A9h and B9h.
		public	_adlib_notes_off
_adlib_notes_off	proc	near
		push	ax
		mov	bx,1
aoff_voice_loop:	; one voice (bx)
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
		jle	aoff_voice_loop
		pop	ax
		retn
_adlib_notes_off	endp

; F7 (escape) event on the AdLib: skipped (one-byte length at ds:si, then the data). Keeps ax.
		public	_adlib_ev_escape
_adlib_ev_escape	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_adlib_ev_escape	endp

; F0 (sysex) event on the AdLib: skipped the same way. Keeps ax.
		public	_adlib_ev_sysex
_adlib_ev_sysex	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_adlib_ev_sysex	endp

; Channel event on the AdLib. In: al = status (channel 0 replaced by the track's channel prefix),
; ds:si -> data, bx = track entry. Channels 0-8 only, channel = FM voice: Cx program change, 9x note on,
; 8x note off (at ach_note_off, in adlib_ev_note_on); everything else is skipped (1 data byte for Cx, else 2).
; Keeps bx, cx. The two procs below return through its exit ach_exit.
		public	_adlib_ev_channel
_adlib_ev_channel	proc	near
		push	bx
		push	cx
		test	al,MIDI_CHAN_MASK
		jne	short ach_have_chan
		or	al,cs:[bx+TRACK_PREFIX]
ach_have_chan:	; al = status with its channel
		mov	ah,al
		and	ah,MIDI_CHAN_MASK
		cmp	ah,OPL_LAST_VOICE
		jle	short ach_voice_ok	; channels 0-8 have a voice
		jmp	short ach_skip_data	; channels 9-15: skip the event
ach_voice_ok:	; by the kind of event
		mov	ah,al
		and	ah,MIDI_STATUS_MASK
		cmp	ah,MIDI_PROGRAM
		je	short ach_program
		cmp	ah,MIDI_NOTE_ON
		je	short ach_note_on
		cmp	ah,MIDI_NOTE_OFF
		je	short ach_note_off
; skip the data bytes
ach_skip_data:
		inc	si
		and	al,MIDI_STATUS_MASK
		cmp	al,MIDI_PROGRAM
		je	short ach_exit
		inc	si
ach_exit:	; restore and return
		pop	cx
		pop	bx
		retn
ach_program:	; Cx: program change
		call	_adlib_ev_program
		jmp	ach_exit
_adlib_ev_channel	endp

; Cx on the AdLib: patch [si] of the bank on voice = channel (al low nibble). ax lost, si past the byte.
		public	_adlib_ev_program
_adlib_ev_program	proc	near
		and	al,MIDI_CHAN_MASK
		mov	ah,al
		mov	al,[si]
		call	_adlib_program
		inc	si
		retn
; (the 9x branch of adlib_ev_channel)
ach_note_on:
		call	_adlib_ev_note_on
		jmp	ach_exit
_adlib_ev_program	endp

; 9x on the AdLib: adlib_note(voice = channel, note, velocity, key-on 20h or 0 if the velocity is 0).
; In: al = status or channel, ds:si -> note, velocity; si past them. Keeps ax, bx, cx, dx, di, es.
		public	_adlib_ev_note_on
_adlib_ev_note_on	proc	near
		push	ax
		push	bx
		push	cx
		push	dx
		push	di
		push	es
		and	al,MIDI_CHAN_MASK
		xor	ah,ah
		push	ax	; voice
		lodsb
		push	ax	; note
		lodsb
		push	ax	; velocity
		and	ax,ax
		je	short anon_push_keyon
		mov	ax,OPL_KEY_ON	; key-on bit of B0+voice
anon_push_keyon:	; the key-on argument: 0 for velocity 0, else OPL_KEY_ON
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
; the 8x branch of adlib_ev_channel: clears the key-on bit (20h) of B0+channel from its shadow value
;  and skips the two data bytes
ach_note_off:
		push	ax
		and	al,MIDI_CHAN_MASK
		add	al,OPL_REG_KEY_BLOCK
		mov	ah,al
		push	ds
		push	bx
		mov	bx,@code
		mov	ds,bx
		mov	bx,offset adlib_reg_shadow
		add	bl,ah
		adc	bh,0
		mov	al,[bx]
		pop	bx
		pop	ds
		and	al,0FFh-OPL_KEY_ON
		call	_adlib_write
		lodsb
		lodsb
		pop	ax
		jmp	ach_exit
_adlib_ev_note_on	endp

; OPL2 reset: total level FFh (silent) on the 18 operators (40-42, 48-4A, 50-52 and 43-45, 4B-4D, 53-55),
; registers 01-3Fh and 60-F5h zeroed, register 04 = 06h, BDh = 0 (rhythm mode off). Keeps ax.
		public	_adlib_reset
_adlib_reset	proc	near
		push	ax
		push	ax
		mov	ah,OPL_REG_LEVEL
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+1
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+2
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+8
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+9
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+0Ah
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+10h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+11h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+12h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+3
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+4
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+5
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+0Bh
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+0Ch
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+0Dh
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+13h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+14h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
		push	ax
		mov	ah,OPL_REG_LEVEL+15h
		mov	al,OPL_LEVEL_SILENT
		call	_adlib_write
		pop	ax
; registers 01h-3Fh = 0
		mov	ax,100h
areset_zero_lo:	; one register (ah)
		call	_adlib_write
		inc	ah
		cmp	ah,40h
		jne	areset_zero_lo
; registers 60h-F5h = 0
		mov	ax,6000h
areset_zero_hi:	; one register (ah)
		call	_adlib_write
		inc	ah
		cmp	ah,0F6h
		jne	areset_zero_hi
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or 06h
		call	_adlib_write
		mov	ax,OPL_REG_RHYTHM shl 8
		call	_adlib_write
		pop	ax
		retn
_adlib_reset	endp

; The usual AdLib timer test on port 388h. ZF clear if an OPL2 answers, set if not. Keeps ax, cx, dx.
		public	_adlib_probe
_adlib_probe	proc	near
		push	ax
		push	cx
		push	dx
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_MASK_BOTH	; reg 04 = 60h: mask both timers
		call	_adlib_write
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_RESET_FLAGS	; reg 04 = 80h: reset the timer flags
		call	_adlib_write
		call	_adlib_status	; first status
		push	ax
		mov	ax,(OPL_REG_TIMER1 shl 8) or 0FFh	; reg 02 = FFh: timer 1 count
		call	_adlib_write
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_START_T1	; reg 04 = 21h: start timer 1
		call	_adlib_write
		mov	cx,0C7h	; a delay of 199 status reads (200 with the one read after the loop)
aprobe_delay:	; one status read
		call	_adlib_status
		loop	aprobe_delay
		call	_adlib_status	; second status
		push	ax
; timers off again; present if the second status & E0h is C0h (timer 1 expired) and the first is 0
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_MASK_BOTH
		call	_adlib_write
		mov	ax,(OPL_REG_TIMER_CTRL shl 8) or OPL_TMR_RESET_FLAGS
		call	_adlib_write
		pop	ax	; al = second status
		pop	dx	; dl = first status
		mov	ah,0
		and	al,OPL_STAT_TIMER_MASK
		and	dl,OPL_STAT_TIMER_MASK
		cmp	al,OPL_STAT_T1_EXPIRED
		jne	short aprobe_set_zf
		cmp	dl,0
		jne	short aprobe_set_zf
		mov	ah,1
aprobe_set_zf:	; ZF from ah
		and	ah,ah
		pop	dx
		pop	cx
		pop	ax
		retn
_adlib_probe	endp

; Writes value al to OPL2 register ah: keeps a copy in the shadow cs:adlib_reg_shadow[ah], register number to
; port 388h, 6 status reads as delay, value to 389h, 35 reads as delay. Interrupts off meanwhile.
; All registers and flags kept.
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
		mov	bx,offset adlib_reg_shadow
		add	bl,ah
		adc	bh,0
		mov	[bx],al	; the shadow copy
		pop	bx
		pop	ds
		mov	dx,PORT_ADLIB_ADDR
		xchg	al,ah
		out	dx,al	; register number
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		in	al,dx
		inc	dx
		xchg	al,ah
		out	dx,al	; value, to 389h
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

; Reads the OPL2 status port 388h into al. Keeps dx.
		public	_adlib_status
_adlib_status	proc	near
		push	dx
		mov	dx,PORT_ADLIB_ADDR
		in	al,dx
		pop	dx
		retn
_adlib_status	endp

; Sets a voice's level, pitch and key-on. Stack (pushed in this order): voice [bp+0Ah], note [bp+8],
; velocity [bp+6], key-on bits [bp+4] (20h on, 0 off). Keeps bx, cx, dx, ds; ax, di lost.
; The note (0-95) is not range-checked against octavetab/semitonetab.
		public	_adlib_note
; stack arguments of _adlib_note
a_voice	=	0Ah
a_note	=	8
a_velocity	=	6
a_keyon	=	4	; key-on bits (20h on, 0 off)
_adlib_note	proc	near
		push	bp
		mov	bp,sp
		push	bx
		push	cx
		push	dx
		push	ds
		push	ax
		mov	ah,OPL_REG_KBD_SPLIT	; register 08 = 0
		mov	al,0
		call	_adlib_write
		pop	ax
; carrier total level: 43h + operator offset; the key scale bits are kept from the shadow value
		push	bx
		push	ds
		push	ax
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,[bp+a_voice]
		xor	bh,bh
		mov	dl,[bx+_adlib_op_ofs]
		add	dl,OPL_REG_LEVEL_CAR
		mov	ah,dl
		push	ds
		push	bx
		mov	bx,@code
		mov	ds,bx
		mov	bx,offset adlib_reg_shadow
		add	bl,ah
		adc	bh,0
		mov	al,[bx]
		pop	bx
		pop	ds
; level = 20h - ((dh - velocity) >> 4): dh is used without being loaded (original bug). From the song
; events dx is 0 (the zero delta just read), which gives 11h-18h for velocities 1-7Fh: the louder the
; velocity, the higher the attenuation.
		mov	ah,20h
		sub	dh,[bp+a_velocity]
		shr	dh,1
		shr	dh,1
		shr	dh,1
		shr	dh,1
		and	dh,OPL_LEVEL_MASK
		sub	ah,dh
		mov	dh,ah
		and	dh,OPL_LEVEL_MASK
		and	al,OPL_KSL_MASK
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
; pitch: block = octavetab[note] - 1 (a note below 12 gives -1, masked to 7 below), F-number = fnumtab[semitonetab[note]]
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,[bp+a_note]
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
		and	ax,OPL_FNUM_MASK
; A0+voice: F-number low byte
		push	ax
		mov	ah,al
		mov	al,OPL_REG_FNUM_LO
		add	al,[bp+a_voice]
		xchg	ah,al
		call	_adlib_write
		pop	ax
		pop	ds
; B0+voice: F-number bits 8-9 | block << 2 | the key-on bits
		mov	al,ah
		and	al,3
		and	cl,OPL_BLOCK_MASK
		shl	cl,1
		shl	cl,1
		add	al,cl
		add	al,[bp+a_keyon]
		xor	ah,ah
		push	ax
		mov	ah,al
		mov	al,OPL_REG_KEY_BLOCK
		add	al,[bp+a_voice]
		xchg	al,ah
		call	_adlib_write
		pop	ax
		pop	dx
		pop	cx
		pop	bx
		pop	bp
		retn
_adlib_note	endp

; PC speaker silence: clears the notes of channels 0-14 in spk_chan_note and turns the speaker gate off
; (port 61h bits 0-1). al lost; bx, cx kept.
		public	_spk_notes_off
_spk_notes_off	proc	near
		push	ax
		push	bx
		push	cx
		mov	bx,offset spk_chan_note
		mov	cx,0Fh
		xor	al,al
spkoff_clear_loop:	; one byte of spk_chan_note
		mov	cs:[bx],al
		inc	bx
		loop	spkoff_clear_loop
		pop	cx
		pop	bx
		pop	ax
		xor	al,al
		mov	byte ptr cs:spk_gate_on,al
		in	al,PORT_SPEAKER
		and	al,SPK_GATE_OFF_MASK
		out	PORT_SPEAKER,al
		retn
_spk_notes_off	endp

; The PC speaker's timer tick: a far handler on tick channel 1 at 100 Hz (installed by music_force_device).
; Each tick takes MIDI channel 1 or 2 in turn: its note in spk_chan_note, transposed by its program (spk_chan_prog ->
; spk_prog_transp), gives a divisor from spk_divisor_tab for PIT channel 2; notes below 0Ah count as silence. ax, bx, cx lost.
		public	_spk_tick
_spk_tick	proc	near
		xor	cx,cx
		mov	bx,offset spk_chan_note	; (bx is reloaded below)
		mov	ax,word ptr cs:spk_turn
		inc	ax
		cmp	ax,2
		jb	short spkt_turn_store
		xor	ax,ax
spkt_turn_store:	; the turn alternates between 0 and 1
		mov	word ptr cs:spk_turn,ax
		inc	ax	; ax = channel 1 or 2
		mov	bx,offset spk_chan_prog
		add	bx,ax
		mov	cl,cs:[bx]
		mov	bx,offset spk_prog_transp
		add	bl,cl
		adc	bh,0
		mov	cl,cs:[bx]	; cx = the program's transposition
		xor	ch,ch
		mov	bx,offset spk_chan_note
		add	bx,ax
		mov	al,cs:[bx]	; al = the channel's note
		cmp	al,0Ah
		jae	short spkt_note_ok
		xor	al,al
spkt_note_ok:	; a note below 0Ah counts as none (0); then ax = 2 * note
		xor	ah,ah
		add	ax,ax
		and	ax,ax
		je	short spkt_silence	; no note: speaker off
		add	ax,30h
		add	ax,cx
		mov	bx,offset spk_divisor_tab
		add	bx,ax
		mov	ax,cs:[bx]	; ax = the PIT divisor
		cmp	ax,word ptr cs:spk_cur_divisor
		je	short spkt_divisor_set	; already programmed
		push	ax
		call	_spk_set_divisor
		pop	ax
spkt_divisor_set:	; remember the divisor in use
		mov	word ptr cs:spk_cur_divisor,ax
; open the speaker gate if it is closed: port 61h bits 0 (PIT channel 2 gate) and 1 (speaker data)
		mov	al,byte ptr cs:spk_gate_on
		and	al,al
		jne	short spkt_ret
		inc	al
		mov	byte ptr cs:spk_gate_on,al
		in	al,PORT_SPEAKER
		or	al,SPK_GATE_BITS
spkt_gate_out:	; write port 61h
		out	PORT_SPEAKER,al
spkt_ret:	; return far (a tick handler)
		retf
; silence: gate off
spkt_silence:
		xor	ax,ax
		mov	byte ptr cs:spk_gate_on,al
		mov	word ptr cs:spk_cur_divisor,ax
		in	al,PORT_SPEAKER
		and	al,SPK_GATE_OFF_MASK
		jmp	spkt_gate_out
_spk_tick	endp

; Programs PIT channel 2 with the divisor ax: control port 43h = B6h (channel 2, low then high byte,
; square wave), then port 42h low, high. al lost.
		public	_spk_set_divisor
_spk_set_divisor	proc	near
		push	ax
		mov	al,PIT_CMD_CH2_SQUARE
		out	PORT_PIT_CMD,al
		call	_spk_io_delay
		pop	ax
		out	PORT_PIT_CH2,al
		call	_spk_io_delay
		mov	al,ah
		out	PORT_PIT_CH2,al
		call	_spk_io_delay
		retn
_spk_set_divisor	endp

; F7 (escape) event on the speaker: skipped (one-byte length at ds:si, then the data). Keeps ax.
		public	_spk_ev_escape
_spk_ev_escape	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_spk_ev_escape	endp

; F0 (sysex) event on the speaker: skipped the same way. Keeps ax.
		public	_spk_ev_sysex
_spk_ev_sysex	proc	near
		push	ax
		lodsb
		mov	ah,0
		add	si,ax
		pop	ax
		retn
_spk_ev_sysex	endp

; Channel event on the speaker. In: al = status, ds:si -> data, bx = track entry. 9x stores the note
; in spk_chan_note[channel] (0 if the velocity is 0), 8x clears it, Cx goes to spk_ev_program (without the
; channel prefix), the rest is skipped as two data bytes. Keeps ax, bx.
		public	_spk_ev_channel
_spk_ev_channel	proc	near
		push	ax
		push	bx
		mov	ah,al
		and	ah,MIDI_STATUS_MASK
		cmp	ah,MIDI_PROGRAM
		je	short spkch_program
		test	al,MIDI_CHAN_MASK
		jne	short spkch_have_chan
		or	al,cs:[bx+TRACK_PREFIX]	; channel 0: the track's channel prefix
spkch_have_chan:	; bx = the channel's byte of spk_chan_note
		mov	bx,offset spk_chan_note
		mov	ah,al
		and	ah,MIDI_CHAN_MASK
		add	bl,ah
		adc	bh,0
		and	al,MIDI_STATUS_MASK
		cmp	al,MIDI_NOTE_ON
		je	short spkch_note_on
		cmp	al,MIDI_NOTE_OFF
		je	short spkch_note_off
		lodsb
		lodsb
spkch_exit:	; restore and return
		pop	bx
		pop	ax
		retn
; 8x note off
spkch_note_off:
		lodsb
		lodsb
		xor	al,al
spkch_store_note:	; the channel's note (0 = none)
		mov	cs:[bx],al
		jmp	spkch_exit
; 9x note on: al = velocity, ah = note
spkch_note_on:
		lodsb
		mov	ah,al
		lodsb
		cmp	al,0
		je	short spkch_vel_zero
		mov	al,ah
		jmp	spkch_store_note
spkch_vel_zero:	; velocity 0: al = 0, no note
		jmp	spkch_store_note
spkch_program:	; Cx: program change
		call	_spk_ev_program
		jmp	spkch_exit
_spk_ev_channel	endp

; Cx on the speaker: stores the program number [si] in spk_chan_prog[channel]; spk_tick uses it to transpose.
; ax lost, bx kept, si past the byte.
		public	_spk_ev_program
_spk_ev_program	proc	near
		and	al,MIDI_CHAN_MASK
		mov	ah,al
		mov	al,[si]
		push	bx
		mov	bx,offset spk_chan_prog
		add	bl,ah
		adc	bh,0
		mov	cs:[bx],al
		pop	bx
		inc	si
		retn
_spk_ev_program	endp

; adlib_sfx(patch, note, velocity): loads the bank patch on FM voice 1 and plays the note on it through
; adlib_ev_note_on, with the two data bytes put at cs:sfx_note_buf. No caller in src/.
		public	_adlib_sfx
; stack arguments of _adlib_sfx
a_patch	=	4
a_note	=	6
a_velocity	=	8
_adlib_sfx	proc	near
		push	bp
		mov	bp,sp
		push	ds
		push	si
		mov	ax,@code
		mov	ds,ax
		mov	si,offset sfx_note_buf
		mov	bx,[bp+a_patch]
		mov	ah,1	; voice 1
		call	_adlib_bank_patch
		mov	ax,@code
		mov	ds,ax
		mov	si,offset sfx_note_buf
		mov	al,[bp+a_note]
		mov	[si],al
		mov	al,[bp+a_velocity]
		mov	[si+1],al
		mov	al,1	; channel 1
		call	_adlib_ev_note_on
		pop	si
		pop	ds
		pop	bp
		retn
_adlib_sfx	endp
sfx_note_buf	label	byte	; adlib_sfx's note and velocity bytes (10 bytes, 2 used)
		db	10 dup (0)
		end
