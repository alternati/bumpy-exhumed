; /* target: VSYNC */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 1036h).
; Neighbours: uses GFXMODE (1); used by FARSTUBS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Wait for a vertical retrace: the whole far code segment at paragraph 1036h.
; _vsync_wait_far dispatches through a near table in DGROUP (one entry per video
; adapter type, indexed by _video_mode) to the routine for that adapter.
; Offers: _vsync_wait_jt, _vsync_wait_far, _vsync_wait_crt, _vsync_none_tandy, _vsync_none_mcga,
;   _vsync_wait_mono.
; Needs: _video_mode.
; named constants (each proved by the code that uses it)
MONO_STATUS_VSYNC 	equ	80h	; bit 7 of the monochrome status port: the wait loops until it is clear, then until it is set
PORT_MONO_STATUS  	equ	3BAh	; monochrome adapter status port, polled by _vsync_wait_mono
PORT_INPUT_STATUS1	equ	3DAh	; colour adapter input status register, polled for the vertical retrace bit
STATUS_VRETRACE   	equ	8h	; bit 3 of the input status register: the wait loops until it is set, then until it is clear

		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		extrn	_video_mode:word		; video adapter type
		public	_vsync_wait_jt
; DS:68A2-6975: referenced only by GFXRECT (graphics segment); placed here by link order
; (see scratch/data11 report). 693A/693C = 319/199, the last pixel column and row.
; near offsets of GFXRECT routines, one per adapter type (as _vsync_wait_jt below)
; near table of retrace waits, by adapter type (_video_mode)
_vsync_wait_jt		dw	offset _vsync_wait_crt, offset _vsync_wait_crt, offset _vsync_wait_crt
		dw	offset _vsync_none_tandy, offset _vsync_none_mcga, offset _vsync_wait_crt
_DATA		ends

S1036_TEXT	segment para public 'CODE'
		assume	cs:S1036_TEXT, ds:DGROUP

		public	_vsync_wait_far
_vsync_wait_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,_video_mode
		shl	bx,1
		call	_vsync_wait_jt[bx]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_vsync_wait_far	endp

; Colour adapters: wait for a whole vertical retrace to pass.
		public	_vsync_wait_crt
_vsync_wait_crt	proc	near
		mov	dx,PORT_INPUT_STATUS1			; colour input status register
in_display:	in	al,dx
		test	al,STATUS_VRETRACE
		jz	in_display		; wait until retrace begins ...
in_retrace:	in	al,dx
		test	al,STATUS_VRETRACE
		jnz	in_retrace		; ... and until it ends
		ret
_vsync_wait_crt	endp

; Adapters with nothing to wait for.
		public	_vsync_none_tandy
_vsync_none_tandy	proc	near
		ret
_vsync_none_tandy	endp

		public	_vsync_none_mcga
_vsync_none_mcga	proc	near
		ret
_vsync_none_mcga	endp

; Monochrome adapter: bit 7 of the MDA status port.  Not in the table.
		public	_vsync_wait_mono
_vsync_wait_mono	proc	near
		mov	dx,PORT_MONO_STATUS			; monochrome input status register
mono_wait1:	in	al,dx
		and	al,MONO_STATUS_VSYNC
		jnz	mono_wait1
mono_wait2:	in	al,dx
		and	al,MONO_STATUS_VSYNC
		jz	mono_wait2
		ret
_vsync_wait_mono	endp

S1036_TEXT	ends
		end
