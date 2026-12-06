; /* target: ANIMSLOT */
; /* opts: /ml */
; Boundary: partly PROVED: an assembly module with an empty word-aligned _TEXT stood here (the pad byte at 711Fh); that it held exactly this data is our choice (see below).
; Neighbours: uses nothing; used by GAME (9), BOARDFX (2), STARTUP (1).
; Animation slot records (12 bytes each) and the two far-pointer tables over them that GAME
; and STEPS walk (struct s_animslot in their C: state, cell, script, frame, pad, dy, spr).
;
; An assembly module, not C: the 00 byte at code offset 0x711F, between STEPS's code
; and DISKIO's, is the alignment of this module's empty _TEXT. TASM's .model gives _TEXT word
; alignment; every Turbo C byte-aligns it, and no compiler at hand gives DISKIO's bytes with a
; word-aligned _TEXT. GAMEDAT1 or GAMEDAT2 in this role would link the same: open which.
; Offers: _tanim_slot0, _tanim_slot1, _tanim_slot2, _tanim_slot_end, _tanim_slots, _wanim_slot0,
;   _wanim_slot1, _wanim_slot2, _wanim_slot3, _wanim_slot_end, _wanim_slots, _joy0_def.
; Needs: nothing from other modules.
		.model	compact
		.code
		.data
		public	_tanim_slot0, _tanim_slot1, _tanim_slot2, _tanim_slot_end, _tanim_slots
		public	_wanim_slot0, _wanim_slot1, _wanim_slot2, _wanim_slot3, _wanim_slot_end, _wanim_slots, _joy0_def
_tanim_slot0		db	12 dup (0)
_tanim_slot1		db	12 dup (0)
_tanim_slot2		db	12 dup (0)
_tanim_slot_end		db	0FFh, 11 dup (0)
_tanim_slots		dd	DGROUP:_tanim_slot0, DGROUP:_tanim_slot1, DGROUP:_tanim_slot2, DGROUP:_tanim_slot_end
_wanim_slot0		db	12 dup (0)
_wanim_slot1		db	12 dup (0)
_wanim_slot2		db	12 dup (0)
_wanim_slot3		db	12 dup (0)
_wanim_slot_end		db	0FFh, 11 dup (0)
_wanim_slots		dd	DGROUP:_wanim_slot0, DGROUP:_wanim_slot1, DGROUP:_wanim_slot2, DGROUP:_wanim_slot3, DGROUP:_wanim_slot_end
_joy0_def		db	000h,0FEh,001h,048h,0FDh,002h,050h,0FDh,004h,04Bh,0FDh,008h	; logical joystick 0: stick 0, then keys: 1 up (48h), 2 down (50h), 4 left (4Bh),
								; 8 right (4Dh), 10h fire (1Ch Enter, 74h, 39h Space)
		db	04Dh,0FDh,010h,01Ch,074h,039h,0FDh,0FEh,0FFh,000h
		end
