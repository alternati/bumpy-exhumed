; /* target: A97A4 */
; /* opts: /ml */
; Call stubs linked into the C code's _TEXT, just before the C library:
; near entries to the far segments 102Ch and 1036h, far entries to two
; near keyboard routines (for the far segment 102Ch), and C-callable near
; wrappers that load register arguments from the stack for the far routines
; of segment 0AB9h.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_sub_202C0:far		; 102C:0000 text-mode title and menu
		extrn	_sub_20360:far		; 1036:0000
		extrn	_sub_1BE40:far		; 0AB9:12B0
		extrn	_sub_1BE65:far		; 0AB9:12D5
		extrn	_sub_1BEA1:far		; 0AB9:1311
		extrn	_sub_1BEBB:far		; 0AB9:132B
		extrn	_sub_1BEE5:far		; 0AB9:1355
		extrn	_sub_1BEF8:far		; 0AB9:1368
		extrn	_sub_1BF0B:far		; 0AB9:137B
		extrn	_sub_1BF4C:far		; 0AB9:13BC
		extrn	_sub_1BF7C:far		; 0AB9:13EC
		extrn	_sub_1BF99:far		; 0AB9:1409
		extrn	_sub_1BFB2:far		; 0AB9:1422
		extrn	_sub_1BFD1:far		; 0AB9:1441
		extrn	_sub_1BFE8:far		; 0AB9:1458
		extrn	_sub_1BFFB:far		; 0AB9:146B

		.data

		.code
		extrn	_sub_17ABB:near		; AL = scan code; ZF clear when that key is down
		extrn	_sub_17B01:near

; Near entry to the far start-up screen at 102C:0000.
		public	_sub_197A4
_sub_197A4	proc	near
		call	_sub_202C0
		ret
_sub_197A4	endp

; Far entries to the near keyboard routines, for the far segment 102Ch.
		public	_sub_197AA
_sub_197AA	proc	far
		call	_sub_17ABB
		ret
_sub_197AA	endp

		public	_sub_197AE
_sub_197AE	proc	far
		call	_sub_17B01
		ret
_sub_197AE	endp

; C-callable wrappers for segment 0AB9h: the arguments go in registers
; (a byte in AL, a word in AX or BX, a long in DX:AX).
		public	_sub_197B2
_sub_197B2	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+4]
		pop	bp
		call	_sub_1BE40
		ret
_sub_197B2	endp

		public	_sub_197BF
_sub_197BF	proc	near
		call	_sub_1BE65
		ret
_sub_197BF	endp

		public	_sub_197C5
_sub_197C5	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		mov	dx,[bp+6]
		pop	bp
		call	_sub_1BEA1
		ret
_sub_197C5	endp

		public	_sub_197D5
_sub_197D5	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1BEBB
		ret
_sub_197D5	endp

		public	_sub_197E5
_sub_197E5	proc	near
		call	_sub_1BEE5
		ret
_sub_197E5	endp

		public	_sub_197EB
_sub_197EB	proc	near
		call	_sub_1BEF8
		ret
_sub_197EB	endp

		public	_sub_197F1
_sub_197F1	proc	near
		call	_sub_1BF0B
		ret
_sub_197F1	endp

		public	_sub_197F7
_sub_197F7	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+4]
		pop	bp
		call	_sub_1BF4C
		ret
_sub_197F7	endp

		public	_sub_19804
_sub_19804	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1BF7C
		ret
_sub_19804	endp

		public	_sub_19814
_sub_19814	proc	near
		push	bp
		mov	bp,sp
		mov	bx,[bp+4]
		pop	bp
		call	_sub_1BF99
		ret
_sub_19814	endp

		public	_sub_19821
_sub_19821	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		mov	bx,[bp+6]
		mov	cx,[bp+8]
		mov	dx,[bp+0Ah]
		pop	bp
		call	_sub_1BFB2
		ret
_sub_19821	endp

		public	_sub_19837
_sub_19837	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+4]
		mov	dx,[bp+6]
		pop	bp
		call	_sub_1BFD1
		ret
_sub_19837	endp

		public	_sub_19847
_sub_19847	proc	near
		push	bp
		mov	bp,sp
		mov	al,[bp+4]
		pop	bp
		call	_sub_1BFE8
		ret
_sub_19847	endp

		public	_sub_19854
_sub_19854	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]
		mov	ax,[bp+4]
		pop	bp
		call	_sub_1BFFB
		ret
_sub_19854	endp

; Near entry to the far routine at 1036:0000.
		public	_sub_19864
_sub_19864	proc	near
		call	_sub_20360
		ret
_sub_19864	endp

		end
