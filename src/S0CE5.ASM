; /* target: S0CE5 */
; /* opts: /ml */
; Pseudo-random number generator: the whole far code segment at paragraph 0CE5h.
; The state is three DGROUP words; both routines save DI, SI, BP, DS and ES.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_g_5676, _g_5678, _g_567A
_g_5676		dw	0			; seed / last result
_g_5678		dw	0			; second state word
_g_567A		dw	0			; third state word
_DATA		ends

S0CE5_TEXT	segment para public 'CODE'
		assume	cs:S0CE5_TEXT, ds:DGROUP

; Seed the generator with AX and clear the rest of the state.
		public	_sub_1CE50
_sub_1CE50	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	_g_5676,ax
		mov	_g_5678,0
		mov	_g_567A,0
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1CE50	endp

; Step the generator; AX = the next pseudo-random word (also kept in _g_5676).
		public	_sub_1CE6F
_sub_1CE6F	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,_g_5678
		mov	bp,_g_567A
		mov	ax,bp			; BP = (c + 2432h) ^ b ^ seed
		add	ax,2432h
		xor	ax,bx
		xor	ax,_g_5676
		mov	bp,ax
		ror	ax,1			; BX = mixed from BP, seed and b
		sub	ax,_g_5676
		xor	ax,bx
		add	ax,1C12h
		xor	ax,bp
		ror	ax,1
		add	ax,bp
		rcr	ax,1
		mov	bx,ax
		mov	ax,_g_5676		; new seed = (seed + BP) ^ 3812h ^ BX
		add	ax,bp
		xor	ax,3812h
		xor	ax,bx
		mov	_g_5676,ax
		mov	_g_5678,bx
		mov	_g_567A,bp
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1CE6F	endp

S0CE5_TEXT	ends
		end
