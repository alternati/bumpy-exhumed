; /* target: S0AB9 */
; /* opts: /ml */
; Graphics driver: the whole far code segment at paragraph 0AB9h (hand-written).
; EGA/VGA planar output (sequencer map mask at 3C4h, graphics controller at
; 3CEh, video memory at 0A000h, mode set through int 10h). Most entries are far
; routines called from the C wrappers in _TEXT (A93B8, A97A4, A7B4A); the
; drawing mode is set by patching opcodes in place: the stores of 21h, 09h and
; 31h make an `es: and/or/xor` instruction of a blit loop, and 9090h / 0D0F7h
; turn a `not ax` on and off. Per-mode handlers are called through near-offset
; tables in DGROUP (_g_4DDA, _g_5435 ...). DGROUP data are named _g_<offset>.
; Generated from the EXE bytes (scratch/S0AB9/gen.py) and then named; the
; listing-style labels Lxxxx are segment offsets.
		JUMPS

_DATA		segment word public 'DATA'
		public	_g_4DCC, _g_4DDA, _g_4DE6
; handler offsets in this segment, per video mode
_g_4DCC		dw	0002Bh,00178h,000C6h,0011Dh,00115h,00125h,00072h
_g_4DDA		dw	001AEh,00000h,00000h,001AFh,001B0h,00000h
_g_4DE6		dw	00000h,00001h,00002h,00003h,00005h,00F07h,0FF08h,00002h

_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		extrn	_g_529C:word
		extrn	_g_52B4:word
		extrn	_g_530E:word
		extrn	_g_530F:word
		extrn	_g_5310:word
		extrn	_g_5311:word
		extrn	_g_5313:word
		extrn	_g_5315:word
		extrn	_g_5415:word
		extrn	_g_5417:word
		extrn	_g_541D:word
		extrn	_g_541F:word
		extrn	_g_5420:word
		extrn	_g_5421:word
		extrn	_g_5423:word
		extrn	_g_5425:word
		extrn	_g_5427:word
		extrn	_g_5429:word
		extrn	_g_542B:word
		extrn	_g_542D:word
		extrn	_g_542F:word
		extrn	_g_5431:word
		extrn	_g_5433:word
		extrn	_g_5435:word
		extrn	_g_5441:word
		extrn	_g_545D:word
		extrn	_g_5469:word
		extrn	_g_5475:word
		extrn	_g_5481:word
		extrn	_g_548B:word
		extrn	_g_5536:word
		extrn	_g_5544:word
		extrn	_g_5550:word
		extrn	_g_555E:word
		extrn	_g_556A:word
		extrn	_g_568A:word
		extrn	_g_5698:word
		extrn	_g_56A4:word
		extrn	_g_56B4:word
		extrn	_g_56C2:word
		extrn	_g_56CE:word
		extrn	_g_68A2:word
		extrn	_g_68A4:word
		extrn	_g_68A6:word
		extrn	_g_68AE:word
		extrn	_g_68B6:word
		extrn	_g_6936:word
		extrn	_g_6938:word
		extrn	_g_693A:word
		extrn	_g_693C:word
		extrn	_g_693E:word
		extrn	_g_6940:word
		extrn	_g_6942:word
		extrn	_g_6944:word
		extrn	_g_6946:word
		extrn	_g_6952:word
		extrn	_g_695E:word
_DATA		ends

		extrn	_sub_1CD50:far		; 0CD5:0000
		extrn	_sub_1CE29:far		; 0CDA:0089
		extrn	_sub_17BFA:far		; 0000:7BFA (near proc in _TEXT, called far)
		extrn	_sub_17BFE:far		; 0000:7BFE
		extrn	_sub_1FBD5:far		; 0CEC:2D15

S0AB9_TEXT	segment para public 'CODE'
		assume	cs:S0AB9_TEXT, ds:DGROUP

		public	_sub_1AB90
_sub_1AB90	proc	far
		mov	si,offset DGROUP:_g_4DE6
		call	near ptr _sub_1B1DD
		mov	cx,2
		call	near ptr _sub_1AFB7
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		push	es
		call	near ptr _sub_1B0BD
		pop	ds
		mov	si,bx
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_g_4DCC]
		pop	ds
		call	ax
		retn
		mov	bx,101h
L002E:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _sub_1B15F
		call	near ptr _sub_1ABD7
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0071
		jmp	L002E
_sub_1AB90	endp

		public	_sub_1ABD7
_sub_1ABD7	proc	far
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L005D:
		cmp	dl,ch
		je	short L006F
		dec	dl
		shr	cx,1
		rep	stosw
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L005D
L006F:
		pop	di
		retn
L0071:
		retn
		mov	bx,101h
L0075:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _sub_1B15F
		jmp	short L008D
L0082:
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L00C5
		jmp	L0075
L008D:
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		mov	si,ax
		not	si
L00A7:
		cmp	dl,ch
		je	short L00C2
		dec	dl
		shr	cx,1
L00AF:
		and	es:[di],si
		or	es:[di],ax
		add	di,2
		loop	L00AF
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L00A7
L00C2:
		pop	di
		jmp	L0082
L00C5:
		retn
		mov	bx,101h
L00C9:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _sub_1B15F
		not	ax
		call	near ptr _sub_1AC74
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0114
		jmp	L00C9
_sub_1ABD7	endp

		public	_sub_1AC74
_sub_1AC74	proc	far
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L00FA:
		cmp	dl,ch
		je	short L0112
		dec	dl
		shr	cx,1
L0102:
		and	es:[di],ax
		add	di,2
		loop	L0102
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L00FA
L0112:
		pop	di
		retn
L0114:
		retn
		mov	byte ptr cs:L0165+1,21h		; patch opcode: and
		jmp	short L012B
		mov	byte ptr cs:L0165+1,9		; patch opcode: or
		jmp	short L012B
		mov	byte ptr cs:L0165+1,31h		; patch opcode: xor
L012B:
		mov	bx,101h
L012E:
		mov	dx,3C4h
		mov	ah,bh
		mov	al,2
		out	dx,ax
		call	near ptr _sub_1B15F
		call	L0147
		inc	bl
		shl	bh,1
		cmp	bh,8
		jg	short L0177
		jmp	L012E
L0147:
		push	di
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L015D:
		cmp	dl,ch
		je	short L0175
		dec	dl
		shr	cx,1
L0165:
		and	es:[di],ax
		add	di,2
		loop	L0165
		mov	cl,dh
		sub	di,cx
		add	di,bp
		jmp	L015D
L0175:
		pop	di
		retn
L0177:
		retn
		retn
_sub_1AC74	endp

		public	_sub_1AD09
_sub_1AD09	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	word ptr es:[di+18h],14h
		mov	word ptr es:[di+1Ah],19h
		mov	byte ptr ds:_g_541F,2
		mov	byte ptr ds:_g_5420,1
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_4DDA]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		retn
		retn
		retn
		db	15 dup(0)
_sub_1AD09	endp

		public	_sub_1AD50
_sub_1AD50	proc	far
		ret
_sub_1AD50	endp

		public	_sub_1AD51
_sub_1AD51	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short L01DB
		cmp	bx,1
		jg	short L01DB
		mov	ax,DGROUP
		mov	ds,ax
		dec	bx
		mov	byte ptr [bx+_g_5310],0
L01DB:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AD51	endp

		public	_sub_1AD71
_sub_1AD71	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	es,bp
		mov	bp,ds:_g_541D
		shl	bp,1
		call	word ptr ds:[bp+_g_5435]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		ret
_sub_1AD71	endp

		public	_sub_1AD8F
_sub_1AD8F	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,ds:_g_541D
		shl	bx,1
		jmp	word ptr [bx+_g_545D]
		mov	ax,0Dh
		int	10h
		jmp	short L0215
L0215:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AD8F	endp

		public	_sub_1ADAB
_sub_1ADAB	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_g_5313,dx
		mov	ds:_g_5311,ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1ADAB	endp

		public	_sub_1ADC2
_sub_1ADC2	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	cl,0
		jne	short L023E
		jmp	short L02AB
L023E:
		cmp	cl,2
		jg	short L02AB
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		push	cx
		mov	di,offset DGROUP:_g_5310
		mov	cx,1
		cld
		xor	al,al
		rep	stosb
		pop	cx
		mov	si,offset DGROUP:_g_5415
		xor	ch,ch
		dec	cl
		mov	bx,ds:_g_541D
		shl	bx,1
		jmp	word ptr [bx+_g_5469]
		mov	word ptr [si+2],0A000h
		mov	word ptr [si],0
		cmp	word ptr ds:_g_541D,5
		jne	short L0287
		mov	word ptr [si+6],0A400h
		mov	word ptr [si+4],0
		call	L05CE
		jmp	short L02AB
L0287:
		mov	word ptr [si+6],0A200h
		mov	word ptr [si+4],0
		jmp	short L02AB
		cmp	cl,1
		jl	short L02AB
L0298:
		push	ax
		push	dx
		call	far ptr _sub_1CD50
		mov	[si+2],dx
		mov	[si],ax
		add	si,4
		pop	dx
		pop	ax
		loop	L0298
L02AB:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1ADC2	endp

		public	_sub_1AE41
_sub_1AE41	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	es,ax
		mov	bp,ds:_g_541D
		shl	bp,1
		call	word ptr ds:[bp+_g_5441]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AE41	endp

		public	_sub_1AE5E
_sub_1AE5E	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,2
		int	10h
		mov	si,offset DGROUP:_g_529C
		xor	bh,bh
		mov	dx,101h
		mov	ah,2
		int	10h
		mov	ah,9
		mov	dx,si
		int	21h
		mov	si,offset DGROUP:_g_52B4
		mov	di,offset DGROUP:_g_548B
		mov	bh,0
		mov	cx,6
		mov	dx,0A21h
L02FD:
		cmp	byte ptr [di],1
		jne	short L0310
		mov	ah,2
		int	10h
		push	dx
		mov	ah,9
		mov	dx,si
		int	21h
		pop	dx
		inc	dh
L0310:
		add	si,15
		inc	di
		loop	L02FD
L0316:
		mov	al,3Ch
		call	far ptr _sub_17BFA
		jne	short L032A
		mov	al,3Dh
		call	far ptr _sub_17BFA
		jne	short L0338
		jmp	L0316
L032A:
		mov	word ptr ds:_g_541D,1
		mov	word ptr ds:_g_530E,40h
		jmp	short L034B
L0338:
		mov	word ptr ds:_g_541D,2
		mov	word ptr ds:_g_530E,40h
		jmp	short L034B
		call	far ptr _sub_17BFE
L034B:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AE5E	endp

		public	_sub_1AEE1
_sub_1AEE1	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,0
		je	short L037E
		cmp	bx,1
		jg	short L037E
		mov	ax,DGROUP
		mov	ds,ax
		xor	cx,cx
		xchg	cl,byte ptr [bx+_g_530F]
		mov	si,offset DGROUP:_g_5415
		mov	bp,ds:_g_541D
		shl	bp,1
		jmp	word ptr ds:[bp+_g_5475]
		call	near ptr _sub_1B251
		jmp	short L037E
L037E:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AEE1	endp

		public	_sub_1AF14
_sub_1AF14	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	si,offset DGROUP:_g_5315
		mov	bx,es:[di]
		cmp	bx,0
		je	L0421
L03A0:
		cmp	bx,1
		jg	L0421
		dec	bx
		mov	ax,bx
		mov	dx,100h
		push	dx
L03AF:
		shr	dx,1
		je	short L03B7
		shl	ax,1
		jmp	L03AF
L03B7:
		pop	dx
		add	si,ax
		xor	ax,ax
		mov	al,byte ptr [bx+_g_5310]
		shl	ax,1
		shl	ax,1
		shl	ax,1
		add	si,ax
		inc	byte ptr [bx+_g_5310]
		mov	bx,ds:_g_541D
		shl	bx,1
		jmp	word ptr [bx+_g_5481]
		mov	bx,2
		jmp	short L03DB
L03DB:
		mov	ax,es:[di+2]
		push	bx
L03E0:
		shr	bx,1
		je	short L03E8
		shl	ax,1
		jmp	L03E0
L03E8:
		pop	bx
		mov	[si],ax
		mov	ax,es:[di+6]
		push	bx
L03F0:
		shr	bx,1
		je	short L03F8
		shl	ax,1
		jmp	L03F0
L03F8:
		pop	bx
		mov	[si+4],ax
		mov	bx,8
		mov	ax,es:[di+4]
		push	bx
L0404:
		shr	bx,1
		je	short L040C
		shl	ax,1
		jmp	L0404
L040C:
		pop	bx
		mov	[si+2],ax
		mov	ax,es:[di+8]
		push	bx
L0415:
		shr	bx,1
		je	short L041D
		shl	ax,1
		jmp	L0415
L041D:
		pop	bx
		mov	[si+6],ax
L0421:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1AF14	endp

		public	_sub_1AFB7
_sub_1AFB7	proc	far
		mov	ax,es:[di+6]
		push	cx
L042C:
		shr	cx,1
		je	short L0434
		shl	ax,1
		jmp	L042C
L0434:
		pop	cx
		test	word ptr es:[di+1Ch],200h
		je	short L0444
		inc	ax
		and	word ptr es:[di+1Ch],0FDFFh
L0444:
		mov	ds:_g_5423,ax
		mov	ax,14h
		cmp	byte ptr ds:_g_541F,1
		je	short L0455
		mov	ax,es:[di+0Ah]
L0455:
		push	cx
L0456:
		shr	cx,1
		je	short L045E
		shl	ax,1
		jmp	L0456
L045E:
		pop	cx
		mov	ds:_g_542B,ax
		mov	ax,es:[di+14h]
		push	cx
L0467:
		shr	cx,1
		je	short L046F
		shl	ax,1
		jmp	L0467
L046F:
		pop	cx
		test	word ptr es:[di+1Ch],400h
		je	short L047F
		inc	ax
		and	word ptr es:[di+1Ch],0FBFFh
L047F:
		mov	ds:_g_5421,ax
		mov	ax,14h
		cmp	byte ptr ds:_g_5420,1
		je	short L0490
		mov	ax,es:[di+18h]
L0490:
		push	cx
L0491:
		shr	cx,1
		je	short L0499
		shl	ax,1
		jmp	L0491
L0499:
		pop	cx
		mov	ds:_g_5429,ax
		mov	ax,es:[di+1Eh]
		push	cx
L04A2:
		shr	cx,1
		je	short L04AA
		shl	ax,1
		jmp	L04A2
L04AA:
		pop	cx
		mov	ds:_g_5431,ax
		mov	cx,8
		mov	ax,es:[di+8]
		push	cx
L04B6:
		shr	cx,1
		je	short L04BE
		shl	ax,1
		jmp	L04B6
L04BE:
		pop	cx
		test	word ptr es:[di+1Ch],100h
		je	short L04D1
		add	ax,es:[di+26h]
		and	word ptr es:[di+1Ch],0FEh
L04D1:
		mov	ds:_g_542F,ax
		mov	ax,19h
		cmp	byte ptr ds:_g_541F,1
		je	short L04E2
		mov	ax,es:[di+0Ch]
L04E2:
		push	cx
L04E3:
		shr	cx,1
		je	short L04EB
		shl	ax,1
		jmp	L04E3
L04EB:
		pop	cx
		mov	ds:_g_5427,ax
		mov	ax,es:[di+16h]
		push	cx
L04F4:
		shr	cx,1
		je	short L04FC
		shl	ax,1
		jmp	L04F4
L04FC:
		pop	cx
		mov	ds:_g_542D,ax
		mov	ax,19h
		cmp	byte ptr ds:_g_5420,1
		je	short L050E
		mov	ax,es:[di+1Ah]
L050E:
		push	cx
L050F:
		shr	cx,1
		je	short L0517
		shl	ax,1
		jmp	L050F
L0517:
		pop	cx
		mov	ds:_g_5425,ax
		mov	ax,es:[di+20h]
		push	cx
L0520:
		shr	cx,1
		je	short L0528
		shl	ax,1
		jmp	L0520
L0528:
		pop	cx
		mov	ds:_g_5433,ax
		retn
_sub_1AFB7	endp

		public	_sub_1B0BD
_sub_1B0BD	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		mov	bx,di
		cmp	byte ptr ds:_g_541F,2
		je	short L0576
		mov	ax,ds:_g_542F
		mul	word ptr ds:_g_542B
		add	ax,ds:_g_5423
		mov	si,ax
		cmp	byte ptr ds:_g_541F,1
		jne	short L055D
		mov	bp,es:[bx]
		shl	bp,1
		shl	bp,1
		lds	ax,dword ptr ds:[bp+_g_5415]
		jmp	short L0561
L055D:
		lds	ax,es:[bx+2]
L0561:
		add	si,ax
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		push	bx
		call	far ptr _sub_1CE29
		pop	bx
		mov	ds,dx
		mov	si,ax
		pop	es
L0576:
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_g_542D
		mul	word ptr ds:_g_5429
		add	ax,ds:_g_5421
		mov	di,ax
		cmp	byte ptr ds:_g_5420,1
		jne	short L05A0
		mov	bp,es:[bx+0Eh]
		shl	bp,1
		shl	bp,1
		les	ax,dword ptr ds:[bp+_g_5415]
		pop	ds
		jmp	short L05B0
L05A0:
		les	ax,es:[bx+10h]
		pop	ds
		add	di,ax
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
L05B0:
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_sub_1B0BD	endp

		public	_sub_1B146
_sub_1B146	proc	far
		mov	dx,bx
		shl	dx,1
		shl	dx,1
		mov	ax,dx
		shl	ax,1
		shl	ax,1
		shl	ax,1
		add	dx,ax
		shl	ax,1
		add	ax,dx
		sub	ax,bx
		retn
		retn
L05CE:
		retn
_sub_1B146	endp

		public	_sub_1B15F
_sub_1B15F	proc	far
		xor	ax,ax
		mov	dl,[si+22h]
		test	dl,bh
		je	short L05DA
		mov	al,1
L05DA:
		mov	dl,[si+23h]
		test	dl,bh
		je	short L05E3
		or	al,2
L05E3:
		mov	dl,[si+24h]
		test	dl,bh
		je	short L05EC
		or	al,4
L05EC:
		mov	dl,[si+25h]
		test	dl,bh
		je	short L05F5
		or	al,8
L05F5:
		mov	dl,al
		shl	dl,1
		shl	dl,1
		shl	dl,1
		shl	dl,1
		or	al,dl
		mov	ah,al
		retn
		retn
		retn
_sub_1B15F	endp

		public	_sub_1B196
_sub_1B196	proc	far
		mov	di,offset DGROUP:_g_5311
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _sub_1B146
		add	di,ax
		add	di,35
		add	si,35
		mov	cx,8
		rep	movsw
		retn
_sub_1B196	endp

		public	_sub_1B1B0
_sub_1B1B0	proc	far
		mov	di,offset DGROUP:_g_5311
		les	di,[di]
		mov	si,ax
		mov	ds,dx
		call	near ptr _sub_1B146
		add	di,ax
		add	di,51
		add	si,51
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		cmp	word ptr ds:_g_541D,5
		jne	short L0644
		add	di,48
L0644:
		pop	ds
		mov	cx,18h
		rep	movsw
		retn
		retn
		retn
_sub_1B1B0	endp

		public	_sub_1B1DD
_sub_1B1DD	proc	far
		mov	dx,3CEh
		mov	cx,7
L0653:
		lodsw
		out	dx,ax
		loop	L0653
		mov	dx,3C4h
		mov	ax,[si]
		out	dx,ax
		retn
		retn
L065F:
		retn
		retn
		retn
_sub_1B1DD	endp

		public	_sub_1B1F2
_sub_1B1F2	proc	far
		mov	si,offset DGROUP:_g_5311
		les	si,[si]
		call	near ptr _sub_1B146
		add	si,ax
		add	si,35
		mov	dx,si
		mov	ax,1002h
		int	10h
		retn
_sub_1B1F2	endp

		public	_sub_1B207
_sub_1B207	proc	far
		mov	si,offset DGROUP:_g_5311
		les	si,[si]
		call	near ptr _sub_1B146
		add	si,ax
		add	si,51
		mov	dx,3C8h
		mov	al,0
		out	dx,al
		inc	dx
		mov	cx,8
L068E:
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	L068E
		dec	dx
		mov	al,10h
		out	dx,al
		inc	dx
		mov	cx,8
L06A9:
		mov	al,es:[si]
		out	dx,al
		mov	al,es:[si+1]
		out	dx,al
		mov	al,es:[si+2]
		out	dx,al
		add	si,3
		loop	L06A9
		retn
		retn
		retn
		retn
		retn
_sub_1B207	endp

		public	_sub_1B251
_sub_1B251	proc	far
		cli
		mov	dx,3D4h
		mov	al,0Ch
		out	dx,al
		inc	dx
		in	al,dx
		mov	ah,20h
		xor	al,ah
		out	dx,al
		sti
		shl	bx,1
		shl	bx,1
		mov	ax,[si+2]
		xchg	ax,[bx+si+2]
		mov	[si+2],ax
		retn
		retn
		retn
		retn
L06E1	label	byte		; bit-reversal table: L06E1[i] = i with bits 7..0 reversed, then 15 bytes of padding
		db	000h,080h,040h,0C0h,020h,0A0h,060h,0E0h
		db	010h,090h,050h,0D0h,030h,0B0h,070h,0F0h
		db	008h,088h,048h,0C8h,028h,0A8h,068h,0E8h
		db	018h,098h,058h,0D8h,038h,0B8h,078h,0F8h
		db	004h,084h,044h,0C4h,024h,0A4h,064h,0E4h
		db	014h,094h,054h,0D4h,034h,0B4h,074h,0F4h
		db	00Ch,08Ch,04Ch,0CCh,02Ch,0ACh,06Ch,0ECh
		db	01Ch,09Ch,05Ch,0DCh,03Ch,0BCh,07Ch,0FCh
		db	002h,082h,042h,0C2h,022h,0A2h,062h,0E2h
		db	012h,092h,052h,0D2h,032h,0B2h,072h,0F2h
		db	00Ah,08Ah,04Ah,0CAh,02Ah,0AAh,06Ah,0EAh
		db	01Ah,09Ah,05Ah,0DAh,03Ah,0BAh,07Ah,0FAh
		db	006h,086h,046h,0C6h,026h,0A6h,066h,0E6h
		db	016h,096h,056h,0D6h,036h,0B6h,076h,0F6h
		db	00Eh,08Eh,04Eh,0CEh,02Eh,0AEh,06Eh,0EEh
		db	01Eh,09Eh,05Eh,0DEh,03Eh,0BEh,07Eh,0FEh
		db	001h,081h,041h,0C1h,021h,0A1h,061h,0E1h
		db	011h,091h,051h,0D1h,031h,0B1h,071h,0F1h
		db	009h,089h,049h,0C9h,029h,0A9h,069h,0E9h
		db	019h,099h,059h,0D9h,039h,0B9h,079h,0F9h
		db	005h,085h,045h,0C5h,025h,0A5h,065h,0E5h
		db	015h,095h,055h,0D5h,035h,0B5h,075h,0F5h
		db	00Dh,08Dh,04Dh,0CDh,02Dh,0ADh,06Dh,0EDh
		db	01Dh,09Dh,05Dh,0DDh,03Dh,0BDh,07Dh,0FDh
		db	003h,083h,043h,0C3h,023h,0A3h,063h,0E3h
		db	013h,093h,053h,0D3h,033h,0B3h,073h,0F3h
		db	00Bh,08Bh,04Bh,0CBh,02Bh,0ABh,06Bh,0EBh
		db	01Bh,09Bh,05Bh,0DBh,03Bh,0BBh,07Bh,0FBh
		db	007h,087h,047h,0C7h,027h,0A7h,067h,0E7h
		db	017h,097h,057h,0D7h,037h,0B7h,077h,0F7h
		db	00Fh,08Fh,04Fh,0CFh,02Fh,0AFh,06Fh,0EFh
		db	01Fh,09Fh,05Fh,0DFh,03Fh,0BFh,07Fh,0FFh
		db	000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h
_sub_1B251	endp

		public	_sub_1B380
_sub_1B380	proc	far
		mov	cx,2
		call	near ptr _sub_1AFB7
		mov	ax,ds:_g_542B
		mul	word ptr ds:_g_5427
		mov	bp,ax
		mov	ax,ds:_g_5429
		mul	word ptr ds:_g_5425
		mov	bx,ax
		mov	ax,es:[di+1Ch]
		call	near ptr _sub_1B0BD
		push	bx
		push	ds
		mov	bx,ax
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_g_5536]
		pop	ds
		pop	bx
		call	ax
		retn
_sub_1B380	endp

		public	_sub_1B3B3
_sub_1B3B3	proc	far
		cld
		xor	ax,ax
L0826:
		call	near ptr _sub_1B3E8
		inc	ah
		cmp	ah,3
		jg	short L0891
		add	si,bp
		add	di,bx
		push	ax
		push	bx
		push	dx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _sub_1CE29
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0826
_sub_1B3B3	endp

		public	_sub_1B3E8
_sub_1B3E8	proc	far
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_542B
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0875:
		cmp	dl,0
		je	short L088C
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0875
L088C:
		pop	di
		pop	si
		pop	bp
		pop	bx
		retn
L0891:
		retn
_sub_1B3E8	endp

		public	_sub_1B422
_sub_1B422	proc	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_g_5429
		mov	word ptr cs:L0A9C,ax
		mov	ax,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L091D
L08AF:
		cmp	dl,0
		je	short L091D
		dec	dl
		shr	cx,1
		push	ax
		push	dx
L08BA:
		mov	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		add	si,bp
		add	di,bx
		or	dx,[si]
		not	dx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		sub	si,bp
		sub	di,bx
		mov	ax,es:[di]
		and	ax,dx
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	L08BA
		pop	dx
		pop	ax
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,ax
		add	di,word ptr cs:L0A9C
		jmp	L08AF
L091D:
		retn
		retn
_sub_1B422	endp

		public	_sub_1B4AF
_sub_1B4AF	proc	far
		mov	byte ptr cs:L0972+1,21h		; patch opcode: and
		jmp	short L0935
_sub_1B4AF	endp

		public	_sub_1B4B7
_sub_1B4B7	proc	far
		mov	byte ptr cs:L0972+1,9		; patch opcode: or
		jmp	short L0935
_sub_1B4B7	endp

		public	_sub_1B4BF
_sub_1B4BF	proc	far
		mov	byte ptr cs:L0972+1,31h		; patch opcode: xor
L0935:
		xor	ax,ax
L0937:
		call	L0947
		inc	ah
		cmp	ah,3
		jg	short L098F
		add	si,bp
		add	di,bx
		jmp	L0937
L0947:
		push	ax
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_542B
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L0989
L0967:
		cmp	dl,0
		je	short L0989
		dec	dl
		shr	cx,1
L0970:
		mov	ax,[si]
L0972:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0970
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0967
L0989:
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		retn
L098F:
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		cld
		xor	ax,ax
L099D:
		jmp	short L09CE
L099F:
		inc	ah
		cmp	ah,3
		jg	short L0A07
		add	si,bp
		add	di,bx
		push	ax
		push	bx
		push	dx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _sub_1CE29
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L099D
L09CE:
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_542B
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L09EB:
		cmp	dl,ch
		je	short L0A01
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L09EB
L0A01:
		pop	di
		pop	si
		pop	bp
		pop	bx
		jmp	L099F
L0A07:
		retn
		cld
		xor	ax,ax
L0A0B:
		jmp	short L0A1A
L0A0D:
		inc	ah
		cmp	ah,3
		jg	short L0A6F
		add	si,bp
		add	di,bx
		jmp	L0A0B
L0A1A:
		push	ax
		push	bx
		push	bp
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_g_542B
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0A38:
		cmp	dl,ch
		je	short L0A68
		dec	dl
L0A3E:
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short L0A49
		or	ah,0Fh
L0A49:
		test	ah,0F0h
		je	short L0A51
		or	ah,0F0h
L0A51:
		not	ah
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	L0A3E
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,bp
		jmp	L0A38
L0A68:
		pop	di
		pop	si
		pop	bp
		pop	bx
		pop	ax
		jmp	L0A0D
L0A6F:
		retn
		retn
		retn
		retn
_sub_1B4BF	endp

		public	_sub_1B603
_sub_1B603	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	byte ptr ds:_g_541F,0
		mov	byte ptr ds:_g_5420,0
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_5544]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
L0A9C	dw	0		; self-modified word
		db	2 dup(0)
_sub_1B603	endp

		public	_sub_1B630
_sub_1B630	proc	far
		mov	si,offset DGROUP:_g_556A
		call	near ptr _sub_1B1DD
		mov	cx,2
		call	near ptr _sub_1AFB7
		mov	ax,ds:_g_542B
		mul	word ptr ds:_g_5427
		mov	bp,ax
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		call	near ptr _sub_1B0BD
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_g_5550]
		pop	ds
		call	ax
		retn
_sub_1B630	endp

		public	_sub_1B660
_sub_1B660	proc	far
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0AD9:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0B00
L0ADF:
		shl	al,1
		cmp	al,8
		jg	short L0B32
		add	si,bp
		push	ax
		push	bx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _sub_1CE29
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		pop	bx
		pop	ax
		jmp	L0AD9
L0B00:
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0B17:
		cmp	dl,ch
		je	short L0B2E
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0B17
L0B2E:
		pop	di
		pop	si
		jmp	L0ADF
L0B32:
		retn
_sub_1B660	endp

		public	_sub_1B6C3
_sub_1B6C3	proc	far
		mov	word ptr cs:L0B81,9090h	; patch: nop nop
		jmp	short L0B43
_sub_1B6C3	endp

		public	_sub_1B6CC
_sub_1B6CC	proc	far
		mov	word ptr cs:L0B81,0D0F7h	; patch: not ax
L0B43:
		mov	dx,3C4h
		mov	ax,2
		out	dx,ax
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L0B63
		jmp	short L0B66
L0B63:
		jmp	L0BFC
L0B66:
		cmp	dl,ch
		je	L0BFC
L0B6D:
		dec	dl
		shr	cx,1
		push	dx
L0B72:
		mov	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		add	si,bp
		or	ax,[si]
		push	si
L0B81:
		nop
		nop
		mov	ch,ah
		mov	ah,al
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	al,es:[di]
		mov	dx,3C5h
		mov	al,8
		out	dx,al
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		movsb
		mov	ah,ch
		pop	si
		inc	si
		mov	dx,3CEh
		mov	al,8
		out	dx,ax
		mov	al,es:[di]
		mov	dx,3C5h
		mov	al,8
		out	dx,al
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		mov	ah,[si]
		mov	es:[di],ah
		shr	al,1
		out	dx,al
		sub	si,bp
		movsb
		dec	cl
		jne	L0B72
		pop	dx
		xor	ch,ch
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0B66
L0BFC:
		retn
_sub_1B6CC	endp

		public	_sub_1B78D
_sub_1B78D	proc	far
		mov	byte ptr cs:L0C62+1,21h		; patch opcode: and
		jmp	short L0C13
_sub_1B78D	endp

		public	_sub_1B795
_sub_1B795	proc	far
		mov	byte ptr cs:L0C62+1,9		; patch opcode: or
		jmp	short L0C13
_sub_1B795	endp

		public	_sub_1B79D
_sub_1B79D	proc	far
		mov	byte ptr cs:L0C62+1,31h		; patch opcode: xor
L0C13:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,0
		mov	ah,1
L0C23:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		call	L0C3E
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L0C7E
		add	si,bp
		jmp	L0C23
L0C3E:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L0C7A
L0C58:
		cmp	dl,ch
		je	short L0C7A
		dec	dl
		shr	cx,1
L0C60:
		mov	ax,[si]
L0C62:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0C60
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,bx
		add	di,40
		jmp	L0C58
L0C7A:
		pop	di
		pop	si
		pop	ax
		retn
L0C7E:
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0C92:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0CB9
L0C98:
		shl	al,1
		cmp	al,8
		jg	short L0D00
		add	si,bp
		push	ax
		push	bx
		push	di
		push	es
		mov	ax,ds
		mov	es,ax
		mov	di,si
		call	far ptr _sub_1CE29
		mov	ds,dx
		mov	si,ax
		pop	es
		pop	di
		pop	bx
		pop	ax
		jmp	L0C92
L0CB9:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0CD2:
		cmp	dl,ch
		je	short L0CFA
		dec	dl
L0CD8:
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		stosw
		loop	L0CD8
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	L0CD2
L0CFA:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0C98
L0D00:
		retn
		cld
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,1
L0D0A:
		mov	dx,3C5h
		out	dx,al
		jmp	short L0D1A
L0D10:
		shl	al,1
		cmp	al,8
		jg	short L0D73
		add	si,bp
		jmp	L0D0A
L0D1A:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_g_542B
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0D33:
		cmp	dl,ch
		je	short L0D6D
		dec	dl
L0D39:
		lodsb
		mov	ah,al
		and	al,0Fh
		shr	ah,1
		shr	ah,1
		shr	ah,1
		shr	ah,1
		add	ax,0
		cmp	al,0
		je	short L0D50
		mov	es:[di],al
L0D50:
		cmp	ah,0
		je	short L0D59
		mov	es:[di+1],ah
L0D59:
		add	di,2
		loop	L0D39
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		sub	di,cx
		add	si,bp
		add	di,80
		jmp	L0D33
L0D6D:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0D10
L0D73:
		retn
		retn
		retn
		retn
_sub_1B79D	endp

		public	_sub_1B907
_sub_1B907	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bp,es:[di+0Eh]
		cmp	bp,1
		jg	short L0DA2
		mov	byte ptr ds:_g_541F,0
		mov	byte ptr ds:_g_5420,1
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_555E]
L0DA2:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		db	8 dup(0)
_sub_1B907	endp

		public	_sub_1B940
_sub_1B940	proc	far
		mov	si,offset DGROUP:_g_56A4
		call	near ptr _sub_1B1DD
		mov	cx,2
		call	near ptr _sub_1AFB7
		mov	ax,ds:_g_5429
		mul	word ptr ds:_g_5425
		mov	bp,ax
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		call	near ptr _sub_1B0BD
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_g_568A]
		pop	ds
		call	ax
		retn
_sub_1B940	endp

		public	_sub_1B970
_sub_1B970	proc	far
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0DE9:
		mov	dx,3CFh
		out	dx,al
		call	near ptr _sub_1B999
		inc	al
		cmp	al,3
		jg	short L0E3B
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0DE9
_sub_1B970	endp

		public	_sub_1B999
_sub_1B999	proc	far
		push	si
		push	di
		push	ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0E20:
		cmp	dl,0
		je	short L0E38
		dec	dl
		shr	cx,1
		rep	movsw
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0E20
L0E38:
		pop	di
		pop	si
		retn
L0E3B:
		retn
_sub_1B999	endp

		public	_sub_1B9CC
_sub_1B9CC	proc	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L0EC2
L0E53:
		cmp	dl,0
		je	short L0EC2
		dec	dl
		shr	cx,1
		push	bx
		push	dx
		mov	dx,3CEh
L0E61:
		push	di
		mov	ax,805h
		out	dx,ax
		mov	bx,[si]
		mov	ax,5
		out	dx,ax
		mov	ax,4
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,104h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,204h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		add	di,bp
		mov	ax,304h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bx
		or	ax,[si]
		mov	es:[di],ax
		pop	di
		add	si,2
		add	di,2
		loop	L0E61
		pop	dx
		pop	bx
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0E53
L0EC2:
		retn
		retn
_sub_1B9CC	endp

		public	_sub_1BA54
_sub_1BA54	proc	far
		mov	byte ptr cs:L0F18+1,21h		; patch opcode: and
		jmp	short L0EDA
_sub_1BA54	endp

		public	_sub_1BA5C
_sub_1BA5C	proc	far
		mov	byte ptr cs:L0F18+1,9		; patch opcode: or
		jmp	short L0EDA
_sub_1BA5C	endp

		public	_sub_1BA64
_sub_1BA64	proc	far
		mov	byte ptr cs:L0F18+1,31h		; patch opcode: xor
L0EDA:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0EE2:
		mov	dx,3CFh
		out	dx,al
		call	L0EF3
		inc	al
		cmp	al,3
		jg	short L0F34
		add	di,bp
		jmp	L0EE2
L0EF3:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
		jcxz	short L0F30
L0F0D:
		cmp	dl,0
		je	short L0F30
		dec	dl
		shr	cx,1
L0F16:
		mov	ax,[si]
L0F18:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L0F16
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,bx
		jmp	L0F0D
L0F30:
		pop	di
		pop	si
		pop	ax
		retn
L0F34:
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0F48:
		mov	dx,3CFh
		out	dx,al
		jmp	short L0F67
L0F4E:
		inc	al
		cmp	al,3
		jg	short L0FA9
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0F48
L0F67:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0F80:
		cmp	dl,ch
		je	short L0FA3
		dec	dl
L0F86:
		lodsw
		shl	ah,1
		shl	ah,1
		shl	ah,1
		shl	ah,1
		or	al,ah
		stosb
		loop	L0F86
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	L0F80
L0FA3:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0F4E
L0FA9:
		retn
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
L0FB3:
		mov	dx,3CFh
		out	dx,al
		jmp	short L0FD2
L0FB9:
		inc	al
		cmp	al,3
		jg	short L1024
		add	di,bp
		push	ax
		push	bx
		push	dx
		call	far ptr _sub_1CE29
		mov	es,dx
		mov	di,ax
		pop	dx
		pop	bx
		pop	ax
		jmp	L0FB3
L0FD2:
		push	ax
		push	si
		push	di
		push	bp
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bp,ds:_g_5429
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L0FEB:
		cmp	dl,ch
		je	short L101E
		dec	dl
L0FF1:
		lodsb
		mov	ah,al
		test	ah,0Fh
		je	short L0FFC
		or	ah,0Fh
L0FFC:
		test	ah,0F0h
		je	short L1004
		or	ah,0F0h
L1004:
		not	ah
		and	es:[di],ah
		or	es:[di],al
		inc	di
		loop	L0FF1
		mov	cl,dh
		sub	si,cx
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,bp
		jmp	L0FEB
L101E:
		pop	bp
		pop	di
		pop	si
		pop	ax
		jmp	L0FB9
L1024:
		retn
		retn
		retn
		retn
_sub_1BA64	endp

		public	_sub_1BBB8
_sub_1BBB8	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bp,es:[di]
		cmp	bp,1
		jg	short L1052
		mov	byte ptr ds:_g_541F,1
		mov	byte ptr ds:_g_5420,0
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_5698]
L1052:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		db	8 dup(0)
_sub_1BBB8	endp

		public	_sub_1BBF0
_sub_1BBF0	proc	far
		mov	si,offset DGROUP:_g_56CE
		call	near ptr _sub_1B1DD
		mov	cx,2
		call	near ptr _sub_1AFB7
		mov	bx,es:[di+1Ch]
		push	bx
		mov	bx,di
		call	near ptr _sub_1B0BD
		pop	bx
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		shl	bx,1
		mov	ax,word ptr [bx+_g_56B4]
		pop	ds
		call	ax
		retn
_sub_1BBF0	endp

		public	_sub_1BC17
_sub_1BC17	proc	far
		cld
		mov	dx,3C4h
		mov	ax,0F02h
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L10A0:
		cmp	dl,0
		je	short L10B7
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L10A0
L10B7:
		retn
_sub_1BC17	endp

		public	_sub_1BC48
_sub_1BC48	proc	far
		mov	dx,3CEh
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	bh,cl
		pop	ds
		jcxz	short L10D0
		jmp	short L10D3
L10D0:
		jmp	L1155
L10D3:
		mov	dx,3CEh
L10D6:
		cmp	bl,0
		je	short L1155
		dec	bl
		shr	cx,1
L10DF:
		mov	ax,805h
		out	dx,ax
		mov	ax,[si]
		mov	bp,ax
		mov	ax,5
		out	dx,ax
		mov	ax,4
		out	dx,ax
		mov	dx,3C4h
		mov	ax,102h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,202h
		out	dx,ax
		mov	dx,3CEh
		mov	ax,104h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,204h
		out	dx,ax
		mov	dx,3C4h
		mov	ax,402h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		mov	ax,802h
		out	dx,ax
		mov	dx,3CEh
		mov	ax,304h
		out	dx,ax
		mov	ax,es:[di]
		and	ax,bp
		or	ax,[si]
		mov	es:[di],ax
		add	si,2
		add	di,2
		loop	L10DF
		mov	cl,bh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L10D6
L1155:
		retn
		retn
_sub_1BC48	endp

		public	_sub_1BCE7
_sub_1BCE7	proc	far
		mov	byte ptr cs:L11B7+1,21h		; patch opcode: and
		jmp	short L116D
_sub_1BCE7	endp

		public	_sub_1BCEF
_sub_1BCEF	proc	far
		mov	byte ptr cs:L11B7+1,9		; patch opcode: or
		jmp	short L116D
_sub_1BCEF	endp

		public	_sub_1BCF7
_sub_1BCF7	proc	far
		mov	byte ptr cs:L11B7+1,31h		; patch opcode: xor
L116D:
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	dx,3C4h
		mov	al,2
		out	dx,al
		mov	al,0
		mov	ah,1
L117D:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		call	L1196
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L11D4
		jmp	L117D
L1196:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		jcxz	short L11D0
		pop	ds
L11AC:
		cmp	dl,0
		je	short L11D0
		dec	dl
		shr	cx,1
L11B5:
		mov	ax,[si]
L11B7:
		and	es:[di],ax
		add	si,2
		add	di,2
		loop	L11B5
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,40
		add	di,40
		jmp	L11AC
L11D0:
		pop	di
		pop	si
		pop	ax
		retn
L11D4:
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		retn
		cld
		mov	dx,3C4h
		mov	ax,0F02h
		out	dx,ax
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L11F8:
		cmp	dl,ch
		je	short L120E
		dec	dl
		rep	movsb
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	L11F8
L120E:
		retn
		cld
		mov	dx,3CEh
		mov	al,4
		out	dx,al
		mov	al,0
		mov	ah,1
L121A:
		mov	dx,3CFh
		out	dx,al
		xchg	al,ah
		mov	dx,3C5h
		out	dx,al
		xchg	ah,al
		jmp	short L1232
L1228:
		inc	al
		shl	ah,1
		cmp	al,3
		jg	short L126A
		jmp	L121A
L1232:
		push	ax
		push	si
		push	di
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	dx,ds:_g_5433
		mov	cx,ds:_g_5431
		mov	dh,cl
		pop	ds
L1246:
		cmp	dl,ch
		je	short L1265
		dec	dl
L124C:
		lodsb
		cmp	al,ch
		je	short L1254
		mov	es:[di],al
L1254:
		inc	di
		loop	L124C
		mov	cl,dh
		sub	si,cx
		sub	di,cx
		add	si,80
		add	di,80
		jmp	L1246
L1265:
		pop	di
		pop	si
		pop	ax
		jmp	L1228
L126A:
		retn
		retn
		retn
		retn
_sub_1BCF7	endp

		public	_sub_1BDFE
_sub_1BDFE	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	es,dx
		mov	di,ax
		mov	bx,es:[di]
		cmp	bx,1
		jg	short L12A1
		mov	bp,es:[di+0Eh]
		cmp	bp,1
		jg	short L12A1
		mov	byte ptr ds:_g_541F,1
		mov	byte ptr ds:_g_5420,1
		mov	si,ds:_g_541D
		shl	si,1
		call	word ptr [si+_g_56C2]
L12A1:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
		db	9 dup(0)
_sub_1BDFE	endp

		public	_sub_1BE40
_sub_1BE40	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_g_68A2
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		call	near ptr _sub_1C063
		xor	ax,ax
		mov	al,[si]
		add	al,es:[di+4]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BE40	endp

		public	_sub_1BE65
_sub_1BE65	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_g_68A2
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		xor	dl,dl
		mov	al,es:[di]
		mov	cl,al
L12F1:
		mov	dh,al
		push	cs
		call	near ptr _sub_1BE40
		cmp	al,dl
		jbe	short L12FF
		mov	dl,al
		mov	cl,dh
L12FF:
		mov	al,dh
		inc	al
		cmp	al,es:[di+1]
		jbe	L12F1
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		mov	al,cl
		ret
_sub_1BE65	endp

		public	_sub_1BEA1
_sub_1BEA1	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_6946]
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BEA1	endp

		public	_sub_1BEBB
_sub_1BEBB	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_g_68A4,dx
		mov	ds:_g_68A2,ax
		mov	di,offset DGROUP:_g_68A2
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		mov	al,es:[di+3]
		add	al,2
		mov	byte ptr ds:_g_693E,al
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BEBB	endp

		public	_sub_1BEE5
_sub_1BEE5	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_g_6942
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BEE5	endp

		public	_sub_1BEF8
_sub_1BEF8	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,ds:_g_6944
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BEF8	endp

		public	_sub_1BF0B
_sub_1BF0B	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,0Ah
		mov	dx,0Ah
		push	cs
		call	near ptr _sub_1BFD1
		mov	ax,0
		mov	bx,0
		mov	cx,13Fh
		mov	dx,0C7h
		push	cs
		call	near ptr _sub_1BFB2
		mov	bx,0
		push	cs
		call	near ptr _sub_1BF99
		mov	al,8
		push	cs
		call	near ptr _sub_1BFE8
		mov	ax,0Fh
		mov	dx,0
		push	cs
		call	near ptr _sub_1BEA1
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BF0B	endp

		public	_sub_1BF4C
_sub_1BF4C	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	bx,DGROUP
		mov	ds,bx
		mov	di,offset DGROUP:_g_68A2
		mov	bx,[di+2]
		mov	es,bx
		mov	di,[di]
		cmp	al,es:[di]
		jb	short L13E6
		cmp	al,es:[di+1]
		jae	short L13E6
		mov	bx,ds:_g_541D
		shl	bx,1
		call	word ptr [bx+_g_6952]
L13E6:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BF4C	endp

		public	_sub_1BF7C
_sub_1BF7C	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	ds,dx
		mov	si,ax
L13F6:
		mov	al,[si]
		cmp	al,0
		je	short L1403
		push	cs
		call	near ptr _sub_1BF4C
		inc	si
		jmp	L13F6
L1403:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BF7C	endp

		public	_sub_1BF99
_sub_1BF99	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cmp	bx,1
		jg	short L141C
		mov	ax,DGROUP
		mov	ds,ax
		mov	ds:_g_6940,bx
L141C:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BF99	endp

		public	_sub_1BFB2
_sub_1BFB2	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	ds:_g_6936,ax
		mov	ds:_g_6938,bx
		mov	ds:_g_693A,cx
		mov	ds:_g_693C,dx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BFB2	endp

		public	_sub_1BFD1
_sub_1BFD1	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds:_g_6944,dx
		mov	ds:_g_6942,ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BFD1	endp

		public	_sub_1BFE8
_sub_1BFE8	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	byte ptr ds:_g_693E,al
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BFE8	endp

		public	_sub_1BFFB
_sub_1BFFB	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		cld
		mov	ds,dx
		mov	si,ax
		xor	cx,cx
L1477:
		mov	al,[si]
		cmp	al,0
		je	short L1486
		push	cs
		call	near ptr _sub_1BE40
		add	cx,ax
		inc	si
		jmp	L1477
L1486:
		mov	ax,cx
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_sub_1BFFB	endp

		public	_sub_1C01E
_sub_1C01E	proc	far
		mov	si,offset DGROUP:_g_695E
		mov	word ptr [si],offset DGROUP:_g_68B6
		mov	[si+2],ds
		mov	bp,ds:_g_6940
		shl	bp,1
		shl	bp,1
		add	ax,word ptr ds:[bp+_g_5415]
		mov	[si+8],ax
		mov	ax,word ptr ds:[bp+_g_5417]
		mov	[si+0Ah],ax
		xor	ax,ax
		mov	al,bl
		mov	[si+0Ch],ax
		mov	al,bh
		mov	[si+0Eh],ax
		mov	al,cl
		mov	[si+10h],ax
		mov	al,ch
		mov	[si+12h],ax
		mov	[si+16h],dl
		mov	dx,ds
		mov	ax,si
		call	far ptr _sub_1FBD5
		retn
_sub_1C01E	endp

		public	_sub_1C063
_sub_1C063	proc	far
		sub	al,es:[di]
		xor	ah,ah
		shl	ax,1
		mov	bx,es
		mov	ds,bx
		mov	si,di
		add	si,6
		add	si,ax
		mov	ax,[si]
		xchg	ah,al
		add	ax,di
		mov	si,ax
		retn
		retn
_sub_1C063	endp

		public	_sub_1C07F
_sub_1C07F	proc	far
		mov	si,offset DGROUP:_g_68A6
		call	near ptr _sub_1C08F
		mov	si,offset DGROUP:_g_68AE
		mov	ax,dx
		call	near ptr _sub_1C08F
		jmp	short L152D
_sub_1C07F	endp

		public	_sub_1C08F
_sub_1C08F	proc	far
		mov	word ptr [si],0
		mov	word ptr [si+2],0
		test	ax,1
		je	short L1510
		mov	byte ptr [si],0FFh
L1510:
		test	ax,2
		je	short L1519
		mov	byte ptr [si+1],0FFh
L1519:
		test	ax,4
		je	short L1524
		mov	byte ptr [si+2],0FFh
		je	short L1524
L1524:
		test	ax,8
		je	short L152D
		mov	byte ptr [si+3],0FFh
L152D:
		retn
		retn
		retn
_sub_1C08F	endp

		public	_sub_1C0C0
_sub_1C0C0	proc	far
		push	ax
		push	dx
		cmp	ax,ds:_g_6936
		jl	short L155B
		add	al,bh
		jae	short L153E
		inc	ah
L153E:
		dec	ax
		cmp	ax,ds:_g_693A
		jg	short L155B
		cmp	dx,ds:_g_6938
		jl	short L155B
		add	dl,bl
		jae	short L1551
		inc	dh
L1551:
		dec	dx
		cmp	dx,ds:_g_693C
		jg	short L155B
		clc
		jmp	short L155C
L155B:
		stc
L155C:
		pop	dx
		pop	ax
		retn
_sub_1C0C0	endp

		public	_sub_1C0EF
_sub_1C0EF	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		mov	si,offset DGROUP:_g_68AE
		mov	di,offset DGROUP:_g_68B6
		mov	cx,80h
		shr	cx,1
		shr	cx,1
L1575:
		mov	ax,[si]
		mov	[di],ax
		mov	ax,[si+2]
		mov	[di+2],ax
		add	di,4
		loop	L1575
		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
_sub_1C0EF	endp

		public	_sub_1C11E
_sub_1C11E	proc	far
		call	near ptr _sub_1C0EF
		call	near ptr _sub_1C063
		mov	al,es:[di+2]
		mov	bl,es:[di+3]
		mov	bh,[si]
		mov	cl,bh
		add	bh,es:[di+4]
		mov	dl,[si+1]
		mov	dh,[si+2]
		add	si,3
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	es,bp
		mov	bp,offset DGROUP:_g_68A6
		mov	di,offset DGROUP:_g_68B6
		pop	ds
		retn
_sub_1C11E	endp

		public	_sub_1C14D
_sub_1C14D	proc	far
		push	ax
		push	bx
		push	cx
		push	dx
		push	bp
		push	di
		push	si
		push	ds
		push	es
		xor	ch,ch
		shr	cx,1
		shr	cx,1
		shr	cx,1
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cl,bh
		and	cl,7
		xor	al,al
		jcxz	short L15FC
L15DD:
		stc
		rcr	al,1
		loop	L15DD
		mov	cx,4
L15E5:
		cmp	bl,0
		je	short L15FC
		dec	bl
L15EC:
		and	es:[di],al
		inc	di
		loop	L15EC
		mov	cx,4
		sub	di,cx
		add	di,8
		jmp	L15E5
L15FC:
		pop	es
		pop	ds
		pop	si
		pop	di
		pop	bp
		pop	dx
		pop	cx
		pop	bx
		pop	ax
		retn
		retn
_sub_1C14D	endp

		public	_sub_1C197
_sub_1C197	proc	far
		call	near ptr _sub_1C11E
		cmp	cl,0
		je	L16DD
L1612:
		push	ax
		call	near ptr _sub_1C14D
		mov	al,8
		mul	dh
		xor	ah,ah
		add	di,ax
		xor	ch,ch
		dec	cl
		shr	cx,1
		shr	cx,1
		shr	cx,1
		inc	cx
		mov	dh,cl
		push	bx
L162C:
		cmp	dl,0
		je	short L168A
		dec	dl
		push	di
		push	dx
L1635:
		mov	al,[si]
		mov	bl,al
		mov	bh,al
		mov	ax,es:[bp]
		and	ax,bx
		mov	dx,ax
		mov	ax,es:[bp+2]
		and	ax,bx
		or	dx,ax
		or	dh,dl
		mov	dl,dh
		not	dx
		cmp	dx,-1
		je	short L1672
		mov	ax,es:[bp]
		and	ax,bx
		and	es:[di],dx
		or	es:[di],ax
		mov	ax,es:[bp+2]
		and	ax,bx
		and	es:[di+2],dx
		or	es:[di+2],ax
		jmp	short L167B
L1672:
		not	bx
		and	es:[di],bx
		and	es:[di+2],bx
L167B:
		inc	si
		add	di,4
		loop	L1635
		pop	dx
		mov	cl,dh
		pop	di
		add	di,8
		jmp	L162C
L168A:
		pop	bx
		mov	ax,DGROUP
		mov	ds,ax
		pop	dx
		xor	dh,dh
		neg	dx
		add	dx,ds:_g_6944
		mov	ax,ds:_g_6942
		add	byte ptr ds:_g_6942,bh
		jae	short L16A8
		add	word ptr ds:_g_6942,100h
L16A8:
		call	near ptr _sub_1C0C0
		jb	short L16DD
		shl	dx,1
		shl	dx,1
		shl	dx,1
		mov	cx,dx
		shl	cx,1
		shl	cx,1
		add	cx,dx
		mov	dx,ax
		and	dx,7
		shr	ax,1
		shr	ax,1
		shr	ax,1
		add	ax,cx
		dec	bh
		shr	bh,1
		shr	bh,1
		shr	bh,1
		inc	bh
		mov	cl,bh
		mov	ch,bl
		mov	bl,2
		mov	bh,28h
		call	near ptr _sub_1C01E
L16DD:
		call	L065F
		retn
		retn
		retn
_sub_1C197	endp

S0AB9_TEXT	ends
		end
