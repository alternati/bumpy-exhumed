; /* target: A808E */
; /* opts: /ml */
; C-callable near wrappers in _TEXT for the DOS memory routines of the far
; segment 0CD5h: the arguments go from the stack into registers.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_sub_1CD50:far		; 0CD5:0000 allocate DX:AX bytes
		extrn	_sub_1CD82:far		; 0CD5:0032 free block at segment AX

		.data

		.code

; void far *sub_1808E(long size): allocate size bytes from DOS.
; Returns DX:AX = block:0, or a null pointer.
		public	_sub_1808E
_sub_1808E	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+6]		; size, high word
		mov	ax,[bp+4]		; size, low word
		pop	bp
		call	_sub_1CD50
		ret
_sub_1808E	endp

; void sub_1809E(void far *block): give a block back to DOS (only its
; segment is passed on).
		public	_sub_1809E
_sub_1809E	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+6]		; segment of the block
		pop	bp
		call	_sub_1CD82
		ret
_sub_1809E	endp

		end
