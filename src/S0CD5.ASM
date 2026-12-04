; /* target: S0CD5 */
; /* opts: /ml */
; DOS memory blocks for the C code: the whole far code segment at paragraph 0CD5h.
; The routines save DI, SI, BP, DS and ES; none touches data.
		JUMPS

; DGROUP data of the graphics driver (used only by segment 0AB9h): placed here by
; link order, between S0C28's _DATA (to 529B) and A7B4A's (from 5492).
_DATA		segment word public 'DATA'
		public	_g_529C, _g_52B4, _g_530E, _g_530F, _g_5310, _g_5311
		public	_g_5313, _g_5315, _g_5415, _g_5417, _g_541D, _g_541F
		public	_g_5420, _g_5421, _g_5423, _g_5425, _g_5427, _g_5429
		public	_g_542B, _g_542D, _g_542F, _g_5431, _g_5433, _g_5435
		public	_g_5441, _g_545D, _g_5469, _g_5475, _g_5481, _g_548B
; mode menu, printed with int 21h/09h
_g_529C		db	'BUMPY (C) LORICIEL 1992$'
_g_52B4		db	'< F1 >: CGA   $'
		db	'< F2 >: EGA   $'
		db	'< F3 >: VGA   $'
		db	'< F4 >: TANDY $'
		db	'< F5 >: MCGA  $'
		db	'< F6 >: VGA256$'
_g_530E		db	000h
_g_530F		db	000h
_g_5310		db	000h
_g_5311		dw	00000h
_g_5313		dw	00000h
_g_5315		dw	128 dup (0)
_g_5415		dw	00000h
_g_5417		dw	00000h,00000h,00000h
_g_541D		dw	00000h
_g_541F		db	000h
_g_5420		db	000h
_g_5421		dw	00000h
_g_5423		dw	00000h
_g_5425		dw	00000h
_g_5427		dw	00000h
_g_5429		dw	00000h
_g_542B		dw	00000h
_g_542D		dw	00000h
_g_542F		dw	00000h
_g_5431		dw	00000h
_g_5433		dw	00000h
; S0AB9_TEXT handler offsets per video mode
_g_5435		dw	00605h,00606h,00620h,0064Bh,0064Ch,00620h
_g_5441		dw	00661h,00662h,00677h,006BDh,006BEh,006BFh
		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h
_g_545D		dw	0020Eh,0020Eh,0020Eh,00215h,00215h,00215h
_g_5469		dw	00268h,00268h,00268h,00293h,00293h,00268h
_g_5475		dw	00379h,00379h,00379h,0037Eh,0037Eh,00379h
_g_5481		dw	003D6h,003D6h,003D6h,003DBh,003DBh
_g_548B		db	0,1,1,0,0,0	; mode available flags, one per menu line
		db	0

_DATA		ends
DGROUP		group	_DATA

S0CD5_TEXT	segment para public 'CODE'
		assume	cs:S0CD5_TEXT, ds:DGROUP

; Allocate DX:AX bytes from DOS (rounded up to paragraphs).
; Returns DX:AX = segment:0 of the block, or 0:0 on failure.
		public	_sub_1CD50
_sub_1CD50	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		add	ax,0Fh			; round up to a whole paragraph
		jae	short alloc_shift
		inc	dx
alloc_shift:	shr	dx,1			; DX:AX >>= 4: paragraphs wanted
		rcr	ax,1
		shr	dx,1
		rcr	ax,1
		shr	dx,1
		rcr	ax,1
		shr	dx,1
		rcr	ax,1
		mov	bx,ax
		mov	ah,48h			; DOS allocate memory
		int	21h
		jc	short alloc_fail
		xor	dx,dx			; DX = segment, AX = 0
		xchg	ax,dx
		jmp	short alloc_done
alloc_fail:	xor	dx,dx			; null pointer
		xor	ax,ax
alloc_done:	pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1CD50	endp

; Free the DOS memory block whose segment is in AX.
		public	_sub_1CD82
_sub_1CD82	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	es,ax
		mov	ah,49h			; DOS free memory
		int	21h
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1CD82	endp

S0CD5_TEXT	ends
		end
