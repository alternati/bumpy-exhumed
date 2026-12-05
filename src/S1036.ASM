; /* target: S1036 */
; /* opts: /ml */
; Wait for a vertical retrace: the whole far code segment at paragraph 1036h.
; _sub_20360 dispatches through a near table in DGROUP (one entry per video
; adapter type, indexed by _video_mode) to the routine for that adapter.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		extrn	_video_mode:word		; video adapter type
		public	_g_6976
; DS:68A2-6975: referenced only by S0AB9 (graphics segment); placed here by link order
; (see scratch/data11 report). 693A/693C = 319/199, the last pixel column and row.
; near offsets of S0AB9 routines, one per adapter type (as _g_6976 below)
; near table of retrace waits, by adapter type (_video_mode)
_g_6976		dw	offset _sub_20375, offset _sub_20375, offset _sub_20375
		dw	offset _sub_20383, offset _sub_20384, offset _sub_20375
_DATA		ends

S1036_TEXT	segment para public 'CODE'
		assume	cs:S1036_TEXT, ds:DGROUP

		public	_sub_20360
_sub_20360	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,_video_mode
		shl	bx,1
		call	_g_6976[bx]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_20360	endp

; Colour adapters: wait for a whole vertical retrace to pass.
		public	_sub_20375
_sub_20375	proc	near
		mov	dx,3DAh			; colour input status register
in_display:	in	al,dx
		test	al,8
		jz	in_display		; wait until retrace begins ...
in_retrace:	in	al,dx
		test	al,8
		jnz	in_retrace		; ... and until it ends
		ret
_sub_20375	endp

; Adapters with nothing to wait for.
		public	_sub_20383
_sub_20383	proc	near
		ret
_sub_20383	endp

		public	_sub_20384
_sub_20384	proc	near
		ret
_sub_20384	endp

; Monochrome adapter: bit 7 of the MDA status port.  Not in the table.
		public	_sub_20385
_sub_20385	proc	near
		mov	dx,3BAh			; monochrome input status register
mono_wait1:	in	al,dx
		and	al,80h
		jnz	mono_wait1
mono_wait2:	in	al,dx
		and	al,80h
		jz	mono_wait2
		ret
_sub_20385	endp

S1036_TEXT	ends
		end
