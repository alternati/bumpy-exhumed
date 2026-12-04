; /* target: S0CDA */
; /* opts: /ml */
; Huge-pointer arithmetic for the C code: the whole far code segment at paragraph 0CDAh.
; A far pointer is ES:DI on entry and DX:AX on return, normalized (offset 0..15).
; The routines save DI, SI, BP, DS and ES and point DS at DGROUP, though none touches data.
		JUMPS

; DGROUP data of the graphics driver (used only by segment 0AB9h): placed here by
; link order, between A7B4A's _DATA (to 5535) and A80AC's (from 557A).
_DATA		segment word public 'DATA'
		public	_g_5536, _g_5544, _g_5550, _g_555E, _g_556A
; S0AB9_TEXT handler offsets per video mode
_g_5536		dw	00823h,00990h,0091Eh,00927h,0091Fh,0092Fh,00892h
_g_5544		dw	00991h,007F0h,007F0h,00997h,00998h,00999h
_g_5550		dw	00AD0h,00C7Fh,00B3Ch,00C05h,00BFDh,00C0Dh,00B33h
_g_555E		dw	00C80h,00AA0h,00AA0h,00C86h,00C87h,00C88h
_g_556A		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h

_DATA		ends
DGROUP		group	_DATA

S0CDA_TEXT	segment para public 'CODE'
		assume	cs:S0CDA_TEXT, ds:DGROUP

; DX:AX = ES:DI + BX:AX (a signed 32-bit byte count), normalized.
		public	_sub_1CDA0
_sub_1CDA0	proc	far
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
		call	near ptr _sub_1CE29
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
		and	bx,0Fh
		add	bx,di
		mov	dx,bx
		mov	bx,es
		add	ax,bx
		xchg	ax,dx
		cmp	ax,0Fh			; carry a sixteenth byte into the segment
		jle	short add_done
		and	ax,0Fh
		inc	dx
add_done:	pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1CDA0	endp

; DX:AX = ES:DI - BX:AX (a 32-bit byte count), normalized.
		public	_sub_1CDE5
_sub_1CDE5	proc	far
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
		call	near ptr _sub_1CE29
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
		and	bx,0Fh
		sub	di,bx			; borrow a paragraph if the offset goes below 0
		jae	short sub_nob
		add	di,10h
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
_sub_1CDE5	endp

; DX:AX = ES:DI normalized: DX = ES + DI/16, AX = DI & 15.
		public	_sub_1CE29
_sub_1CE29	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,di
		and	di,0Fh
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
_sub_1CE29	endp

S0CDA_TEXT	ends
		end
