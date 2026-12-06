; /* target: DOSMEM */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 0CD5h).
; Neighbours: uses nothing; used by MEMSTUBS (2), GFXMODE (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; DOS memory blocks for the C code: the whole far code segment at paragraph 0CD5h.
; The routines save DI, SI, BP, DS and ES; none touches data.
; Offers: _dosmem_alloc_far, _dosmem_free_far.
; Needs: nothing from other modules.
; named constants (each proved by the code that uses it)
DOS_ALLOC	equ	48h	; AH for int 21h: allocate BX paragraphs; AX = the block's segment, carry on failure
DOS_FREE 	equ	49h	; AH for int 21h: free the memory block whose segment is in ES
INT_DOS  	equ	21h	; the DOS function interrupt, called with AH = function

		JUMPS

; DGROUP data of the graphics driver (used only by segment 0AB9h): placed here by
; link order, between UNPACK's _DATA (to 529B) and GFXSTUBS's (from 5492).
_DATA		segment word public 'DATA'
; mode menu, printed with int 21h/09h
; S0AB9_TEXT handler offsets per video mode

_DATA		ends
DGROUP		group	_DATA

S0CD5_TEXT	segment para public 'CODE'
		assume	cs:S0CD5_TEXT, ds:DGROUP

; Allocate DX:AX bytes from DOS (rounded up to paragraphs).
; Returns DX:AX = segment:0 of the block, or 0:0 on failure.
		public	_dosmem_alloc_far
_dosmem_alloc_far	proc	far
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
		mov	ah,DOS_ALLOC			; DOS allocate memory
		int	INT_DOS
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
_dosmem_alloc_far	endp

; Free the DOS memory block whose segment is in AX.
		public	_dosmem_free_far
_dosmem_free_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	es,ax
		mov	ah,DOS_FREE			; DOS free memory
		int	INT_DOS
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_dosmem_free_far	endp

S0CD5_TEXT	ends
		end
