; /* target: DATA4C40 */
; /* opts: /ml */
; Animation slot records (12 bytes each) and the two far-pointer tables over them that T0BF9
; and T5C87 walk (struct s_animslot in their C: state, cell, script, frame, pad, dy, spr).
;
; An assembly module, not C: the 00 byte at code offset 0x711F, between T5C87's code
; and T7120's, is the alignment of this module's empty _TEXT. TASM's .model gives _TEXT word
; alignment; every Turbo C byte-aligns it, and no compiler at hand gives T7120's bytes with a
; word-aligned _TEXT. DATA25AE or DATA37BE in this role would link the same: open which.
		.model	compact
		.code
		.data
		public	_g_4C40, _g_4C4C, _g_4C58, _g_4C64, _tanim_slots
		public	_g_4C80, _g_4C8C, _g_4C98, _g_4CA4, _g_4CB0, _wanim_slots, _g_4CD0
_g_4C40		db	12 dup (0)
_g_4C4C		db	12 dup (0)
_g_4C58		db	12 dup (0)
_g_4C64		db	0FFh, 11 dup (0)
_tanim_slots		dd	DGROUP:_g_4C40, DGROUP:_g_4C4C, DGROUP:_g_4C58, DGROUP:_g_4C64
_g_4C80		db	12 dup (0)
_g_4C8C		db	12 dup (0)
_g_4C98		db	12 dup (0)
_g_4CA4		db	12 dup (0)
_g_4CB0		db	0FFh, 11 dup (0)
_wanim_slots		dd	DGROUP:_g_4C80, DGROUP:_g_4C8C, DGROUP:_g_4C98, DGROUP:_g_4CA4, DGROUP:_g_4CB0
_g_4CD0		db	000h,0FEh,001h,048h,0FDh,002h,050h,0FDh,004h,04Bh,0FDh,008h
		db	04Dh,0FDh,010h,01Ch,074h,039h,0FDh,0FEh,0FFh,000h
		end
