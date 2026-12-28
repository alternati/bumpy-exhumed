; /* target: MEMSTUBS */
; /* opts: /ml */
; Boundary: PROVED by the bytes: pad bytes before it (808Dh) and after it (80ABh).
; Neighbours: uses DOSMEM (2); used by STARTUP (2).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; C-callable near wrappers in _TEXT for the DOS memory routines of the far
; segment 0CD5h: the arguments go from the stack into registers.
; Offers: _dosmem_alloc, _dosmem_free.
; Needs: _dosmem_alloc_far, _dosmem_free_far.
		JUMPS
		LOCALS
		.model	compact

; far routines of other segments: declared outside any segment, so each fixup takes
; its frame from the target (inside .data they took DGROUP and overflowed at link time)
		extrn	_dosmem_alloc_far:far		; 0CD5:0000 allocate DX:AX bytes
		extrn	_dosmem_free_far:far		; 0CD5:0032 free block at segment AX

		.data

		.code

; void far *dosmem_alloc(long size): allocate size bytes from DOS.
; Returns DX:AX = block:0, or a null pointer.
		public	_dosmem_alloc
; stack arguments of _dosmem_alloc
a_size	=	4	; long: bytes wanted
_dosmem_alloc	proc	near
		push	bp
		mov	bp,sp
		mov	dx,[bp+a_size+2]		; size, high word
		mov	ax,[bp+a_size]		; size, low word
		pop	bp
		call	_dosmem_alloc_far
		ret
_dosmem_alloc	endp

; void dosmem_free(void far *block): give a block back to DOS (only its
; segment is passed on).
		public	_dosmem_free
_dosmem_free	proc	near
		push	bp
		mov	bp,sp
		mov	ax,[bp+6]		; segment of the block
		pop	bp
		call	_dosmem_free_far
		ret
_dosmem_free	endp

		end
