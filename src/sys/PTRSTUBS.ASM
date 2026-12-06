; /* target: PTRSTUBS */
; /* opts: /ml */
; Boundary: start CHOSEN by us (split from MOUSE); end PROVED (the pad byte at 93B7h).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; PTRSTUBS.ASM: C-callable near stubs, in _TEXT, for the huge-pointer routines of HUGEPTR.ASM (segment
; 0CDAh) and the random numbers of RANDOM.ASM (segment 0CE5h).
; Offers: _farptr_add, _farptr_sub, _farptr_norm (a far pointer argument goes into ES:DI, a long into
; BX:AX; the result comes back in DX:AX), _rnd_seed, _rnd_word.
; Needs: the far entries named below. No data.
; Split from MOUSE.ASM: the stubs follow the mouse routines at an even address and own no
; data, so the link is the same; whether the original kept them in the mouse file is not known.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_farptr_add_far:far
		extrn	_farptr_sub_far:far
		extrn	_farptr_norm_far:far
		extrn	_rnd_seed_far:far
		extrn	_rnd_word_far:far

		.code

; C wrappers: far pointer argument into ES:DI, a long into BX:AX.
		public	_farptr_add
_farptr_add	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		mov	bx,[bp+10]
		mov	ax,[bp+8]
		call	_farptr_add_far
		pop	di
		pop	bp
		ret
_farptr_add	endp

		public	_farptr_sub
_farptr_sub	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		mov	bx,[bp+10]
		mov	ax,[bp+8]
		call	_farptr_sub_far
		pop	di
		pop	bp
		ret
_farptr_sub	endp

		public	_farptr_norm
_farptr_norm	proc	near
		push	bp
		mov	bp,sp
		push	di
		mov	ax,[bp+6]
		mov	es,ax
		mov	di,[bp+4]
		call	_farptr_norm_far
		pop	di
		pop	bp
		ret
_farptr_norm	endp

; Pass the int argument in AX.
		public	_rnd_seed
_rnd_seed	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		pop	bp
		call	_rnd_seed_far
		ret
_rnd_seed	endp

		public	_rnd_word
_rnd_word	proc	near
		call	_rnd_word_far
		ret
_rnd_word	endp

		end
