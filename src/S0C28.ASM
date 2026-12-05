; /* target: S0C28 */
; /* opts: /ml */
; Unpacker for chunked, big-endian data: the whole far code segment at paragraph 0C28h.
; _sub_1C280 walks the chunks of the block at DI:SI; _sub_1CC89 checks each header
; (length, size, type word, XOR checksum) and the type word picks a handler from the
; DGROUP table _g_4E37 (near offsets into this segment). Pointers go through the
; huge-pointer routines of segment 0CDAh. State lives in DGROUP words _g_4DF6.._g_4E35.
; DGROUP data are named _g_<offset> by extern; _sub_1CC89 is the probe TA0C28.ASM
; verbatim, which still writes its DGROUP addresses as numbers.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_g_4DF6, _g_4DF8, _g_4DFA, _g_4DFC, _g_4DFE, _g_4E00
		public	_g_4E02, _g_4E04, _g_4E06, _g_4E08, _g_4E0A, _g_4E0C
		public	_g_4E0E, _g_4E10, _g_4E12, _g_4E14, _g_4E16, _g_4E18
		public	_g_4E1A, _g_4E1C, _g_4E1E, _g_4E20, _g_4E22, _g_4E24
		public	_g_4E26, _g_4E28, _g_4E2A, _g_4E2C, _g_4E2D, _g_4E2F
		public	_g_4E31, _g_4E33, _g_4E35, _g_4E37, _g_4E5B, _g_4E97
_g_4DF6		dw	00000h
_g_4DF8		dw	00000h
_g_4DFA		dw	00000h
_g_4DFC		dw	00000h
_g_4DFE		dw	00000h
_g_4E00		dw	00000h
_g_4E02		dw	00000h
_g_4E04		dw	00000h
_g_4E06		dw	00000h
_g_4E08		dw	00000h
_g_4E0A		dw	00000h
_g_4E0C		dw	00000h
_g_4E0E		dw	00000h
_g_4E10		dw	00000h
_g_4E12		dw	00000h
_g_4E14		dw	00000h
_g_4E16		dw	00000h
_g_4E18		dw	00000h
_g_4E1A		dw	00000h
_g_4E1C		dw	00000h
_g_4E1E		dw	00000h
_g_4E20		dw	00000h
_g_4E22		dw	00000h
_g_4E24		dw	00000h
_g_4E26		dw	00000h
_g_4E28		dw	00000h
_g_4E2A		dw	00000h
_g_4E2C		db	000h
_g_4E2D		dw	00001h
_g_4E2F		dw	00000h
_g_4E31		dw	00000h
_g_4E33		dw	00000h
_g_4E35		dw	00000h
; chunk handler offsets into S0C28_TEXT, one per chunk type
_g_4E37		dw	00193h,00193h,00193h,00194h,00193h,00193h,00193h,00193h
		dw	00193h,00193h,00193h,004B0h,00193h,00193h,00193h,00193h
		dw	00193h,00193h
; big-endian words read by the chunk-header check
_g_4E5B		dw	0FFFFh,00000h,00000h,00000h,00000h,00000h,00000h,00001h
		dw	00001h,00001h,00002h,00002h,00000h,00001h,00003h,00003h
		dw	0FFFFh,0FFFFh,00001h,0FFFFh,0FFFFh,0FFFFh,0FFFFh,0FFFFh
		dw	0FFFFh,00003h,0FFFFh,0FFFFh,00003h,00003h
; work buffer
_g_4E97		db	1029 dup (0)

_DATA		ends

		extrn	_farptr_add_far:far
		extrn	_farptr_sub_far:far
		extrn	_farptr_norm_far:far

S0C28_TEXT	segment para public 'CODE'
		assume	cs:S0C28_TEXT, ds:DGROUP


; Unpack the chunk list at DI:SI (AX, BX, CX, DX: further arguments, kept in DGROUP).
; Returns AX = 3 when a chunk header fails _sub_1CC89; loops while the type word is positive.
		public	_sub_1C280
_sub_1C280	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	_g_4E10,di
		mov	_g_4E0C,di
		mov	_g_4E0E,si
		mov	_g_4E0A,si
		mov	es,di
		mov	di,si
		mov	_g_4E14,bx
		mov	_g_4E2A,bx
		mov	_g_4E12,ax
		mov	_g_4E28,ax
		mov	bx,dx
		mov	ax,cx
		call	far ptr _farptr_add_far
		mov	_g_4E0C,dx
		mov	_g_4E0A,ax
L003C:
		call	_sub_1CC89
		jae	short L0046
		mov	ax,3
		jmp	short L0078
L0046:
		push	si
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	si,_g_4E31
		and	si,7FFFh
		dec	si
		shl	si,1
		mov	bp,_g_4E37[si]
		pop	ds
		pop	si
		call	bp
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4E35
		mov	_g_4E2A,ax
		mov	ax,_g_4E33
		mov	_g_4E28,ax
		cmp	_g_4E31,0
		jg	L003C
L0078:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1C280	endp

; Round the chunk size up to paragraphs, set up the output pointers and copy the
; packed data to the end of the buffer, backwards, so it can be unpacked in place.
; Result in _g_4E14:_g_4E12: 0:2 when the data does not fit, 0:1 when done.
		public	_sub_1C2FE
_sub_1C2FE	proc	near
L007E:
		mov	dx,_g_4E26
		mov	_g_4E14,dx
		mov	ax,_g_4E24
		mov	_g_4E12,ax
		and	byte ptr _g_4E12,0F0h
		cmp	dx,_g_4E14
		jne	short L009D
		cmp	ax,_g_4E12
		je	short L00A8
L009D:
		add	_g_4E12,16
		jae	short L00A8
		inc	_g_4E14
L00A8:
		mov	ax,_g_4E0C
		mov	_g_4E18,ax
		mov	ax,_g_4E0A
		mov	_g_4E16,ax
		mov	ax,_g_4E18
		mov	es,ax
		mov	di,_g_4E16
		mov	bx,_g_4E14
		mov	ax,_g_4E12
		call	far ptr _farptr_sub_far
		and	al,0FEh
		mov	_g_4E08,dx
		mov	_g_4E06,ax
		mov	es,dx
		mov	di,ax
		mov	bx,_g_4E14
		mov	ax,_g_4E12
		call	far ptr _farptr_add_far
		mov	_g_4DFC,dx
		mov	_g_4DFA,ax
		mov	ax,_g_4E10
		mov	es,ax
		mov	di,_g_4E0E
		mov	bx,_g_4E14
		mov	ax,_g_4E12
		call	far ptr _farptr_add_far
		mov	_g_4DF8,dx
		mov	_g_4DF6,ax
		mov	es,dx
		mov	di,ax
		xor	bx,bx
		mov	ax,10h
		call	far ptr _farptr_add_far
		mov	_g_4E00,dx
		mov	_g_4DFE,ax
		cmp	dx,_g_4DFC
		jb	short L0135
		jne	short L0128
		cmp	ax,_g_4DFA
		jbe	short L0135
L0128:
		mov	_g_4E14,0
		mov	_g_4E12,2
		retn
L0135:
		mov	cx,_g_4E14
		mov	bx,_g_4E12
		mov	ax,_g_4DFC
		mov	es,ax
		mov	di,_g_4DFA
		mov	si,_g_4DF6
		mov	ax,_g_4DF8
		mov	ds,ax
L014F:
		sub	si,2
		jae	short L015C
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
L015C:
		sub	di,2
		jae	short L0169
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L0169:
		mov	ax,[si]
		mov	es:[di],ax
		sub	bx,2
		jae	short L0177
		add	bx,16
		dec	cx
L0177:
		cmp	cx,0
		jne	L014F
		cmp	bx,0
		jne	L014F
		mov	ax,DGROUP
		mov	ds,ax
		mov	_g_4E14,0
		mov	_g_4E12,1
		retn
_sub_1C2FE	endp

; Handler for the block types this module ignores (_g_4E37 table).
		public	_sub_1C413
_sub_1C413	proc	near
		retn
_sub_1C413	endp

; Handler for block type 4 (_g_4E37 table entry 3).
		public	_sub_1C414
_sub_1C414	proc	near
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4E10
		mov	es,ax
		mov	di,_g_4E0E
		xor	bx,bx
		mov	ax,0Ch
		call	far ptr _farptr_add_far
		mov	_g_4E08,dx
		mov	_g_4E06,ax
		mov	es,dx
		mov	di,ax
		mov	al,es:[di]
		mov	byte ptr _g_4E22,al
		inc	_g_4E06
		mov	ax,_g_4E10
		mov	es,ax
		mov	di,_g_4E0E
		mov	bx,_g_4E26
		mov	ax,_g_4E24
		call	far ptr _farptr_add_far
		mov	_g_4DF8,dx
		mov	_g_4DF6,ax
		mov	bx,_g_4E2A
		mov	ax,_g_4E28
		call	far ptr _farptr_add_far
		mov	_g_4DFC,dx
		mov	_g_4DFA,ax
		mov	ax,DGROUP
		mov	es,ax
		mov	di,offset DGROUP:_g_4E97
		xor	bx,bx
		mov	ax,400h
		call	far ptr _farptr_add_far
		mov	_g_4E04,dx
		mov	_g_4E02,ax
		mov	es,dx
		mov	di,ax
		mov	_g_4E2F,dx
		mov	_g_4E2D,ax
		mov	si,_g_4DFA
		mov	ax,_g_4DFC
		mov	ds,ax
		mov	cx,400h
L0220:
		sub	si,1
		jae	short L022D
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
L022D:
		sub	di,1
		jae	short L023A
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L023A:
		mov	al,[si]
		mov	es:[di],al
		mov	ax,ds
		mov	bp,cx
		mov	bx,DGROUP
		mov	ds,bx
		mov	dx,_g_4E08
		mov	cx,_g_4E06
		mov	ds,ax
		cmp	ax,dx
		jne	short L025A
		cmp	si,cx
		je	short L02AF
L025A:
		mov	cx,bp
		loop	L0220
		mov	bp,ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4DF8
		mov	_g_4E04,ax
		mov	di,_g_4DF6
		mov	_g_4E02,di
		mov	es,ax
		mov	ds,bp
L0277:
		sub	si,1
		jae	short L0284
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
L0284:
		sub	di,1
		jae	short L0291
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L0291:
		mov	al,[si]
		mov	es:[di],al
		mov	ax,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	dx,_g_4E08
		mov	cx,_g_4E06
		mov	ds,ax
		cmp	ax,dx
		jne	L0277
		cmp	si,cx
		jne	L0277
L02AF:
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4E10
		mov	_g_4E00,ax
		mov	ax,_g_4E0E
		mov	_g_4DFE,ax
		mov	ax,es
		mov	ds,ax
		mov	si,di
L02C6:
		mov	al,[si]
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	byte ptr _g_4E2C,al
		mov	ds,bp
		mov	bp,bx
		add	si,1
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		mov	bx,ds
		mov	ds,bp
		mov	dx,_g_4DF8
		mov	cx,_g_4DF6
		mov	ds,bx
		cmp	bx,dx
		jne	short L0315
		cmp	si,cx
		jne	short L0315
		mov	ds,bp
		mov	ax,DGROUP
		mov	_g_4E04,ax
		mov	si,offset DGROUP:_g_4E97
		mov	_g_4E02,si
		mov	ds,ax
L0315:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _g_4E22
		mov	ah,byte ptr _g_4E2C
		mov	ds,bp
		cmp	al,ah
		jne	L0415
L032C:
		mov	al,[si]
		mov	ds,bx
		mov	byte ptr _g_4E1E,al
		mov	ds,bp
		mov	bp,bx
		add	si,1
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		mov	bx,ds
		mov	ds,bp
		mov	dx,_g_4DF8
		mov	cx,_g_4DF6
		mov	ds,bx
		cmp	bx,dx
		jne	short L0376
		cmp	si,cx
		jne	short L0376
		mov	ds,bp
		mov	ax,DGROUP
		mov	_g_4E04,ax
		mov	si,offset DGROUP:_g_4E97
		mov	_g_4E02,si
		mov	ds,ax
L0376:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _g_4E22
		mov	ah,byte ptr _g_4E1E
		mov	ds,bp
		cmp	al,ah
		je	L0415
L038D:
		mov	al,[si]
		mov	ds,bx
		mov	byte ptr _g_4E16,al
		mov	ds,bp
		mov	bp,bx
		add	si,1
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		mov	bx,ds
		mov	ds,bp
		mov	dx,_g_4DF8
		mov	cx,_g_4DF6
		mov	ds,bx
		cmp	bx,dx
		jne	short L03D7
		cmp	si,cx
		jne	short L03D7
		mov	ds,bp
		mov	ax,DGROUP
		mov	_g_4E04,ax
		mov	si,offset DGROUP:_g_4E97
		mov	_g_4E02,si
		mov	ds,ax
L03D7:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	ax,_g_4E00
		mov	es,ax
		mov	di,_g_4DFE
		mov	al,byte ptr _g_4E1E
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	_g_4E00,dx
		mov	_g_4DFE,ax
		cmp	bp,dx
		jne	short L040B
		cmp	si,di
		je	L04AE
L040B:
		dec	byte ptr _g_4E16
		mov	ds,bp
		jne	L03D7
		jmp	short L0440
L0415:
		mov	bp,ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4E00
		mov	es,ax
		mov	di,_g_4DFE
		mov	al,byte ptr _g_4E2C
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	_g_4E00,dx
		mov	_g_4DFE,ax
		mov	ds,bp
L0440:
		mov	bp,ds
		mov	dx,es
		cmp	bp,dx
		jne	short L044C
		cmp	si,di
		je	short L04AE
L044C:
		mov	bx,DGROUP
		mov	ds,bx
		mov	dx,_g_4E2F
		mov	cx,_g_4E2D
		mov	ds,bp
		cmp	bp,dx
		je	short L0462
		jmp	L02C6
L0462:
		cmp	si,cx
		je	short L0469
		jmp	L02C6
L0469:
		mov	ax,DGROUP
		mov	ds,ax
		push	di
		push	es
		mov	ax,_g_4E26
		mov	es,ax
		mov	di,_g_4E24
		call	far ptr _farptr_norm_far
		mov	_g_4E26,dx
		mov	_g_4E24,ax
		pop	es
		pop	di
		mov	ax,_g_4E0E
		sub	di,ax
		jae	short L0496
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L0496:
		mov	bx,_g_4E10
		mov	ax,es
		sub	ax,bx
		cmp	ax,_g_4E26
		jne	short L04AF
		cmp	di,_g_4E24
		jne	short L04AF
		mov	ax,1
		retn
L04AE:
		retn
L04AF:
		retn
_sub_1C414	endp

; Handler for block type 12 (_g_4E37 table entry 11).
		public	_sub_1C730
_sub_1C730	proc	near
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_g_4E10
		mov	es,ax
		mov	di,_g_4E0E
		mov	bx,_g_4E26
		mov	ax,_g_4E24
		call	far ptr _farptr_add_far
		cmp	dx,_g_4E0C
		ja	L04AE
		jne	short L04D8
		cmp	ax,_g_4E0A
		ja	L04AE
L04D8:
		mov	ax,_g_4E10
		mov	es,ax
		mov	di,_g_4E0E
		xor	bx,bx
		mov	ax,0Ch
		call	far ptr _farptr_add_far
		mov	_g_4DF8,dx
		mov	_g_4DF6,ax
		mov	es,dx
		mov	di,ax
		mov	ax,es:[di]
		xchg	ah,al
		mov	_g_4E22,ax
		add	_g_4DF6,2
		mov	dx,_g_4E26
		mov	_g_4E20,dx
		mov	ax,_g_4E24
		mov	_g_4E1E,ax
		and	byte ptr _g_4E1E,0E0h
		cmp	dx,_g_4E20
		jne	short L0529
		cmp	ax,_g_4E1E
		je	short L052F
		mov	dx,_g_4E20
		mov	ax,_g_4E1E
L0529:
		add	ax,20h
		jae	short L052F
		inc	dx
L052F:
		shr	dx,1
		rcr	ax,1
		shr	dx,1
		rcr	ax,1
		shr	dx,1
		rcr	ax,1
		mov	_g_4E20,dx
		mov	_g_4E1E,ax
		mov	ax,_g_4E0C
		mov	_g_4E18,ax
		mov	di,_g_4E0A
		mov	_g_4E16,di
		mov	es,ax
		mov	bx,_g_4E20
		mov	ax,_g_4E1E
		call	far ptr _farptr_sub_far
		mov	_g_4E18,dx
		mov	_g_4E16,ax
		and	byte ptr _g_4E16,0FEh
		mov	dx,_g_4E18
		mov	_g_4DFC,dx
		mov	ax,_g_4E16
		mov	_g_4DFA,ax
		mov	_g_4E00,dx
		mov	_g_4DFE,ax
		mov	es,dx
		mov	di,ax
		mov	ax,_g_4E20
		mov	_g_4E18,ax
		mov	ax,_g_4E1E
		mov	_g_4E16,ax
		mov	si,_g_4DF6
		mov	ax,_g_4DF8
		mov	ds,ax
L0598:
		mov	ax,[si+2]
		mov	es:[di+2],ax
		mov	ax,[si]
		mov	es:[di],ax
		add	si,4
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		mov	bp,ds
		add	di,4
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	ax,DGROUP
		mov	ds,ax
		push	di
		push	es
		mov	ax,_g_4E18
		mov	es,ax
		mov	di,_g_4E16
		xor	bx,bx
		mov	ax,4
		call	far ptr _farptr_sub_far
		pop	es
		pop	di
		mov	_g_4E18,dx
		mov	_g_4E16,ax
		mov	ds,bp
		cmp	dx,0
		jne	L0598
		cmp	ax,0
		jne	L0598
		mov	ax,DGROUP
		mov	ds,ax
		mov	_g_4DF8,bp
		mov	_g_4DF6,si
		mov	ax,es
		mov	_g_4E00,ax
		mov	_g_4DFE,di
		mov	ax,_g_4E26
		push	ax
		mov	ax,_g_4E24
		push	ax
		mov	ax,_g_4DFC
		push	ax
		mov	ax,_g_4DFA
		push	ax
		mov	ax,_g_4E0C
		push	ax
		mov	ax,_g_4E0A
		push	ax
		mov	ax,_g_4DFC
		mov	_g_4E0C,ax
		mov	ax,_g_4DFA
		mov	_g_4E0A,ax
		mov	ax,_g_4E2A
		mov	_g_4E26,ax
		mov	ax,_g_4E28
		mov	_g_4E24,ax
		call	L007E
		pop	ax
		mov	_g_4E0A,ax
		pop	ax
		mov	_g_4E0C,ax
		pop	ax
		mov	_g_4DFA,ax
		pop	ax
		mov	_g_4DFC,ax
		pop	ax
		mov	_g_4E24,ax
		pop	ax
		mov	_g_4E26,ax
		cmp	_g_4E14,0
		jne	short L066B
		cmp	_g_4E12,2
		jne	short L066B
		jmp	L04AE
L066B:
		mov	ax,_g_4E26
		push	ax
		mov	ax,_g_4E24
		push	ax
		mov	ax,_g_4E2A
		push	ax
		mov	ax,_g_4E28
		push	ax
		mov	ax,_g_4E0C
		push	ax
		mov	ax,_g_4E0A
		push	ax
		mov	ax,_g_4E08
		mov	es,ax
		mov	di,_g_4E06
		mov	bx,_g_4E2A
		mov	ax,_g_4E28
		call	far ptr _farptr_add_far
		mov	_g_4E04,dx
		mov	_g_4E02,ax
		mov	bx,_g_4E20
		mov	ax,_g_4E1E
		call	far ptr _farptr_add_far
		mov	es,dx
		mov	di,ax
		xor	bx,bx
		mov	ax,0Eh
		call	far ptr _farptr_add_far
		mov	_g_4E08,dx
		mov	_g_4E06,ax
		mov	ax,_g_4E0C
		mov	_g_4E00,ax
		mov	di,_g_4E0A
		mov	_g_4DFE,di
		mov	es,ax
		xor	bx,bx
		mov	ax,400h
		call	far ptr _farptr_sub_far
		mov	_g_4E00,dx
		mov	_g_4DFE,ax
		mov	ax,_g_4DFC
		mov	_g_4E0C,ax
		mov	ax,_g_4DFA
		mov	_g_4E0A,ax
		mov	ax,_g_4E10
		mov	_g_4DF8,ax
		mov	ax,_g_4E0E
		mov	_g_4DF6,ax
		mov	_g_4E1C,0
		mov	_g_4E1A,0
		mov	_g_4E14,0
		mov	_g_4E12,0
		mov	_g_4E18,0
		mov	_g_4E16,0
L071D:
		sub	_g_4E16,1
		cmp	_g_4E16,0
		jns	short L0772
		mov	bp,ds
		mov	si,_g_4E0A
		mov	ax,_g_4E0C
		mov	ds,ax
		mov	dx,[si+2]
		xchg	dh,dl
		mov	ax,[si]
		xchg	ah,al
		push	ax
		push	dx
		add	si,4
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		pop	dx
		pop	ax
		mov	cx,ds
		mov	ds,bp
		mov	_g_4E0C,cx
		mov	_g_4E0A,si
		mov	_g_4E16,1Fh
		mov	_g_4E26,ax
		mov	_g_4E24,dx
L0772:
		mov	dx,_g_4E26
		mov	ax,_g_4E24
		shl	ax,1
		rcl	dx,1
		mov	_g_4E26,dx
		mov	_g_4E24,ax
		jb	L08D7
L0789:
		mov	ax,_g_4DF8
		mov	es,ax
		mov	di,_g_4DF6
		mov	si,_g_4E06
		mov	ax,_g_4E08
		mov	ds,ax
		mov	al,[si]
		mov	es:[di],al
		add	si,1
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		mov	bp,ds
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	ax,DGROUP
		mov	ds,ax
		mov	_g_4E08,bp
		mov	_g_4E06,si
		mov	ax,es
		mov	_g_4DF8,ax
		mov	_g_4DF6,di
		add	_g_4E12,1
		jae	short L07E7
		inc	_g_4E14
L07E7:
		mov	dx,_g_4E00
		mov	ax,_g_4DFE
		cmp	dx,_g_4DF8
		jne	short L0812
		cmp	ax,_g_4DF6
		jne	short L0812
		mov	ax,DGROUP
		mov	_g_4DF8,ax
		mov	ax,offset DGROUP:_g_4E97
		mov	_g_4DF6,ax
		mov	_g_4E1C,0
		mov	_g_4E1A,1
L0812:
		mov	dx,_g_4E08
		mov	ax,_g_4E06
		cmp	dx,_g_4E04
		jne	short L0828
		cmp	ax,_g_4E02
		je	L0934
L0828:
		mov	dx,_g_4E08
		mov	ax,_g_4E06
		cmp	dx,_g_4DF8
		jbe	short L0838
		jmp	L071D
L0838:
		jne	short L0843
		cmp	ax,_g_4DF6
		jbe	short L0843
		jmp	L071D
L0843:
		cmp	_g_4E1C,0
		je	short L084D
		jmp	L071D
L084D:
		cmp	_g_4E1A,0
		je	short L0857
		jmp	L071D
L0857:
		mov	ax,_g_4E0C
		mov	_g_4DFC,ax
		mov	ax,_g_4E0A
		mov	_g_4DFA,ax
		mov	dx,_g_4E08
		mov	cx,_g_4E06
		mov	ax,_g_4DFC
		mov	es,ax
		mov	di,_g_4DFA
		mov	si,_g_4E02
		mov	ax,_g_4E04
		mov	ds,ax
L087D:
		sub	si,1
		jae	short L088A
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
L088A:
		sub	di,1
		jae	short L0897
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L0897:
		mov	al,[si]
		mov	es:[di],al
		mov	ax,ds
		cmp	dx,ax
		jne	L087D
		cmp	cx,si
		jne	L087D
		mov	ax,DGROUP
		mov	ds,ax
		mov	_g_4E04,bp
		mov	_g_4E02,si
		mov	ax,es
		mov	_g_4DFC,ax
		mov	_g_4DFA,di
		mov	ax,_g_4DFC
		mov	_g_4E08,ax
		mov	ax,_g_4DFA
		mov	_g_4E06,ax
		mov	ax,_g_4E0C
		mov	_g_4E04,ax
		mov	ax,_g_4E0A
		mov	_g_4E02,ax
		jmp	L071D
L08D7:
		mov	ax,_g_4DF8
		mov	es,ax
		mov	di,_g_4DF6
		mov	al,byte ptr _g_4E22
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	ax,es
		mov	_g_4DF8,ax
		mov	_g_4DF6,di
		add	_g_4E12,1
		jae	short L0906
		inc	_g_4E14
L0906:
		mov	dx,_g_4E00
		mov	ax,_g_4DFE
		cmp	dx,_g_4DF8
		jne	short L0931
		cmp	ax,_g_4DF6
		jne	short L0931
		mov	ax,DGROUP
		mov	_g_4DF8,ax
		mov	ax,offset DGROUP:_g_4E97
		mov	_g_4DF6,ax
		mov	_g_4E1C,0
		mov	_g_4E1A,1
L0931:
		jmp	L0828
L0934:
		pop	ax
		mov	_g_4E0A,ax
		pop	ax
		mov	_g_4E0C,ax
		pop	ax
		mov	_g_4E28,ax
		pop	ax
		mov	_g_4E2A,ax
		pop	ax
		mov	_g_4E24,ax
		pop	ax
		mov	_g_4E26,ax
L094C:
		mov	al,byte ptr _g_4E22
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		add	_g_4E12,1
		jae	short L0969
		inc	_g_4E14
L0969:
		mov	dx,_g_4E00
		mov	ax,_g_4DFE
		cmp	dx,_g_4DF8
		jne	short L0994
		cmp	ax,_g_4DF6
		jne	short L0994
		mov	ax,DGROUP
		mov	_g_4DF8,ax
		mov	ax,offset DGROUP:_g_4E97
		mov	_g_4DF6,ax
		mov	_g_4E1C,0
		mov	_g_4E1A,1
L0994:
		mov	dx,_g_4E26
		mov	ax,_g_4E24
		cmp	dx,_g_4E14
		ja	L094C
		jne	short L09A9
		cmp	ax,_g_4E12
		ja	L094C
L09A9:
		mov	ax,DGROUP
		mov	_g_4DF8,ax
		mov	ax,offset DGROUP:_g_4E97
		mov	_g_4DF6,ax
		mov	cx,400h
		shr	cx,1
		shr	cx,1
		mov	ax,_g_4E00
		mov	es,ax
		mov	di,_g_4DFE
		mov	si,_g_4DF6
		mov	ax,_g_4DF8
		mov	ds,ax
L09CE:
		mov	ax,[si+2]
		mov	es:[di+2],ax
		mov	ax,[si]
		mov	es:[di],ax
		add	si,4
		push	di
		push	bp
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _farptr_norm_far
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	bp
		pop	di
		add	di,4
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		loop	L09CE
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,1
		retn
_sub_1C730	endp

		public	_sub_1CC89
_sub_1CC89	proc	near
		mov	ax,_g_4E2A
		push	ax
		mov	ax,_g_4E28
		push	ax
		mov	ax,_g_4E0C
		push	ax
		mov	ax,_g_4E0A
		push	ax
		mov	ax,_g_4E10
		mov	es,ax
		push	ax
		mov	ax,_g_4E0E
		mov	di,ax
		push	ax
		mov	ax,es:[di]
		xchg	ah,al
		mov	bx,es:[di+2]
		xchg	bh,bl
		mov	_g_4E26,ax
		mov	_g_4E24,bx
		mov	_g_4E35,ax
		mov	_g_4E33,bx
		cmp	ax,0Fh
		ja	bad
		cmp	ax,0Fh
		jne	short ok1
		cmp	bx,-1
		ja	short bad
ok1:		mov	ax,es:[di+6]
		xchg	ah,al
		mov	bx,es:[di+4]
		xchg	bh,bl
		mov	_g_4E20,ax
		mov	_g_4E1E,bx
		mov	ax,es:[di+8]
		xchg	ah,al
		mov	_g_4E31,ax
		mov	si,ax
		and	si,3Fh
		cmp	si,1Eh
		ja	short bad
		add	si,si
		mov	bx,[si+_g_4E5B]
		xchg	bh,bl
		cmp	bx,0
		jl	short bad
		mov	si,ax
		and	si,7F00h
		jne	short bad
		mov	bx,_g_4E26
		mov	ax,_g_4E24
		mov	si,_g_4E31
		xor	si,bx
		xor	si,ax
		mov	_g_4E26,bx
		mov	_g_4E24,ax
		mov	ax,_g_4E20
		mov	bx,_g_4E1E
		xor	si,bx
		xor	si,ax
		mov	ax,es:[di+0Ah]
		xchg	ah,al
		cmp	si,ax
		je	short done
bad:		stc
done:		pop	ax
		mov	_g_4E0E,ax
		pop	ax
		mov	_g_4E10,ax
		pop	ax
		mov	_g_4E0A,ax
		pop	ax
		mov	_g_4E0C,ax
		pop	ax
		mov	_g_4E28,ax
		pop	ax
		mov	_g_4E2A,ax
		retn
_sub_1CC89	endp

S0C28_TEXT	ends
		end
