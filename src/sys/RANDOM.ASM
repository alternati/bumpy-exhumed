; /* target: RANDOM */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 0CE5h).
; Neighbours: uses nothing; used by PTRSTUBS (2).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Pseudo-random number generator: the whole far code segment at paragraph 0CE5h.
; The state is three DGROUP words; both routines save DI, SI, BP, DS and ES.
; Offers: _rnd_value, _rnd_mix_b, _rnd_mix_c, _rnd_seed_far, _rnd_word_far.
; Needs: nothing from other modules.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_rnd_value, _rnd_mix_b, _rnd_mix_c
_rnd_value		dw	0			; seed / last result
_rnd_mix_b		dw	0			; second state word
_rnd_mix_c		dw	0			; third state word
_DATA		ends

S0CE5_TEXT	segment para public 'CODE'
		assume	cs:S0CE5_TEXT, ds:DGROUP

; Seed the generator with AX and clear the rest of the state.
		public	_rnd_seed_far
_rnd_seed_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	_rnd_value,ax
		mov	_rnd_mix_b,0
		mov	_rnd_mix_c,0
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rnd_seed_far	endp

; Step the generator; AX = the next pseudo-random word (also kept in _rnd_value).
		public	_rnd_word_far
_rnd_word_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,_rnd_mix_b
		mov	bp,_rnd_mix_c
		mov	ax,bp			; BP = (c + 2432h) ^ b ^ seed
		add	ax,2432h
		xor	ax,bx
		xor	ax,_rnd_value
		mov	bp,ax
		ror	ax,1			; BX = mixed from BP, seed and b
		sub	ax,_rnd_value
		xor	ax,bx
		add	ax,1C12h
		xor	ax,bp
		ror	ax,1
		add	ax,bp
		rcr	ax,1
		mov	bx,ax
		mov	ax,_rnd_value		; new seed = (seed + BP) ^ 3812h ^ BX
		add	ax,bp
		xor	ax,3812h
		xor	ax,bx
		mov	_rnd_value,ax
		mov	_rnd_mix_b,bx
		mov	_rnd_mix_c,bp
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_rnd_word_far	endp

S0CE5_TEXT	ends
		end
