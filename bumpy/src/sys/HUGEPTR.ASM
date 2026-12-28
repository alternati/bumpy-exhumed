; /* target: HUGEPTR */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 0CDAh).
; Neighbours: uses nothing; used by PTRSTUBS (3), UNPACK (3), GFXBLTMM (1), GFXBLTMP (1), GFXBLTPM (1), GFXMODE (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Huge-pointer arithmetic for the C code: the whole far code segment at paragraph 0CDAh.
; A far pointer is ES:DI on entry and DX:AX on return, normalized (offset 0..15).
; The routines save DI, SI, BP, DS and ES and point DS at DGROUP, though none touches data.
; Offers: _farptr_add_far, _farptr_sub_far, _farptr_norm_far.
; Needs: nothing from other modules.
; named constants (each proved by the code that uses it)
PARA_OFFSET_MASK	equ	0Fh	; keeps the offset within a paragraph (0..15) of a normalized far pointer
PARA_SIZE       	equ	10h	; bytes in a paragraph: added back to the offset when a paragraph is borrowed from the segment

		JUMPS

; DGROUP data of the graphics driver (used only by segment 0AB9h): placed here by
; link order, between GFXSTUBS's _DATA (to 5535) and MUSIC's (from 557A).
_DATA		segment word public 'DATA'
; S0AB9_TEXT handler offsets per video mode

_DATA		ends
DGROUP		group	_DATA

S0CDA_TEXT	segment para public 'CODE'
		assume	cs:S0CDA_TEXT, ds:DGROUP

; DX:AX = ES:DI + BX:AX (a signed 32-bit byte count), normalized.
		public	_farptr_add_far
_farptr_add_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		push	ax
		push	bx
		push	cs			; ES:DI normalized first
		call	near ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	bx
		pop	ax
		mov	cx,ax
		shr	bx,1			; BX:AX >>= 4: paragraphs to add
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		mov	bx,cx			; offset = (count & 15) + normalized offset
		and	bx,PARA_OFFSET_MASK
		add	bx,di
		mov	dx,bx
		mov	bx,es
		add	ax,bx
		xchg	ax,dx
		cmp	ax,0Fh			; carry a sixteenth byte into the segment
		jle	short add_done
		and	ax,PARA_OFFSET_MASK
		inc	dx
add_done:	pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_farptr_add_far	endp

; DX:AX = ES:DI - BX:AX (a 32-bit byte count), normalized.
		public	_farptr_sub_far
_farptr_sub_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		push	ax
		push	bx
		push	cs
		call	near ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		pop	bx
		pop	ax
		mov	cx,ax
		shr	bx,1			; BX:AX >>= 4: paragraphs to subtract
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		shr	bx,1
		rcr	ax,1
		mov	bx,cx
		and	bx,PARA_OFFSET_MASK
		sub	di,bx			; borrow a paragraph if the offset goes below 0
		jae	short sub_nob
		add	di,PARA_SIZE
		inc	ax
sub_nob:	mov	dx,di
		mov	bx,es
		sub	bx,ax
		mov	ax,bx
		xchg	ax,dx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_farptr_sub_far	endp

; DX:AX = ES:DI normalized: DX = ES + DI/16, AX = DI & 15.
		public	_farptr_norm_far
_farptr_norm_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,di
		and	di,PARA_OFFSET_MASK
		shr	ax,1
		shr	ax,1
		shr	ax,1
		shr	ax,1
		mov	bx,es
		add	ax,bx
		mov	dx,ax
		mov	ax,di
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_farptr_norm_far	endp

S0CDA_TEXT	ends
		end
