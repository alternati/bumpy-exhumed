; bltcall.asm: the DOS driver's far call into the original blitter code (tools/bltvga/bltvga.c).
; TASM 2.0, large model.
;
;   void far blt_call(unsigned off, unsigned seg, unsigned reqoff, unsigned reqseg, unsigned far *out);
;
; Calls seg:off far with DX:AX = the request block, as BLITSTUB and MUSIC call the four
; _blit_*_far entries; BX, CX, SI, DI, BP hold fixed values (the entries take none of them) and DF
; is clear (the C's state). Stores AX, BX, CX, DX, SI, DI, DS, ES, BP and the flags as the call
; leaves them into out[0..9].
		.MODEL	LARGE
		.CODE
		PUBLIC	_blt_call
tgt		dd	0

_blt_call	PROC	FAR
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		push	es
		mov	ax,[bp+6]
		mov	word ptr cs:tgt,ax
		mov	ax,[bp+8]
		mov	word ptr cs:tgt+2,ax
		mov	ax,[bp+10]
		mov	dx,[bp+12]
		push	bp
		mov	bx,1111h
		mov	cx,2222h
		mov	si,3333h
		mov	di,4444h
		mov	bp,5555h
		cld
		call	dword ptr cs:tgt
		pushf
		push	bp
		push	es
		push	ds
		push	bx
		mov	bx,sp
		mov	bp,ss:[bx+10]		; the frame's BP, pushed before the call
		lds	bx,[bp+14]		; out
		mov	[bx],ax
		pop	ax
		mov	[bx+2],ax		; BX
		mov	[bx+4],cx
		mov	[bx+6],dx
		mov	[bx+8],si
		mov	[bx+10],di
		pop	ax
		mov	[bx+12],ax		; DS
		pop	ax
		mov	[bx+14],ax		; ES
		pop	ax
		mov	[bx+16],ax		; BP
		pop	ax
		mov	[bx+18],ax		; flags
		pop	bp
		pop	es
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret
_blt_call	ENDP

; unsigned long far crc_block(unsigned off, unsigned seg, unsigned n, unsigned long crc,
;                             unsigned long far *table);
; the CRC-32 (reflected, poly EDB88320h) of n bytes at seg:off (n = 0: 65536), continuing crc
; (pass FFFFFFFFh first; the caller inverts the result). Returns DX:AX.
		PUBLIC	_crc_block
_crc_block	PROC	FAR
		push	bp
		mov	bp,sp
		push	si
		push	di
		push	ds
		push	es
		lds	si,[bp+6]		; data
		mov	cx,[bp+10]		; n
		mov	ax,[bp+12]		; crc low
		mov	dx,[bp+14]		; crc high
		les	di,[bp+16]		; table
crc_loop:
		mov	bl,[si]
		inc	si
		xor	bl,al
		xor	bh,bh
		shl	bx,1
		shl	bx,1
		mov	al,ah			; crc >> 8
		mov	ah,dl
		mov	dl,dh
		xor	dh,dh
		xor	ax,es:[di+bx]
		xor	dx,es:[di+bx+2]
		loop	crc_loop
		pop	es
		pop	ds
		pop	di
		pop	si
		pop	bp
		ret
_crc_block	ENDP
		END
