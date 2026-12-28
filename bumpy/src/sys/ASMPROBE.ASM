; /* target: ASMPROBE */
; /* opts: /ml */
; Boundary: NOT a file of the original: the last routine of UNPACK's segment on its own, the fingerprint proof of TASM 2.0.
; Neighbours: uses nothing; used by nothing.
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; Fingerprint probe for the assembler: the last routine of the code segment at paragraph 0C28h.
; JUMPS is proven: without it the first forward jcc loses its three padding nops.
; Offers: _upk_check_header.
; Needs: nothing from other modules.
; named constants (each proved by the code that uses it)
UPK_SIZE_HI_MAX    	equ	0Fh	; largest high word of the unpacked size the header check accepts (size at most 0FFFFFh)
UPK_TYPE_INDEX_MASK	equ	3Fh	; low six bits of the type word: the index into _upk_type_ok
UPK_TYPE_RESERVED  	equ	7F00h	; bits 8-14 of the type word: the header is rejected when any is set
UPKHDR_SIZE_LO     	equ	2h	; pass header: low word of the big-endian unpacked size (byte-swapped into _upk_size_lo)
UPKHDR_AUX_LO      	equ	4h	; pass header: the word byte-swapped into _upk_aux_lo (named by where it goes; the size's words lie the other way round, high first)
UPKHDR_AUX_HI      	equ	6h	; pass header: the word byte-swapped into _upk_aux_hi
UPKHDR_TYPE        	equ	8h	; pass header: type word (byte-swapped into _upk_type)
UPKHDR_CHECK       	equ	0Ah	; pass header: check word, compared with the XOR of the five words before it

		JUMPS

PROBE_TEXT	segment byte public 'CODE'
		assume	cs:PROBE_TEXT, ds:nothing

		public	_upk_check_header
_upk_check_header	proc	near
		mov	ax,ds:[4E2Ah]
		push	ax
		mov	ax,ds:[4E28h]
		push	ax
		mov	ax,ds:[4E0Ch]
		push	ax
		mov	ax,ds:[4E0Ah]
		push	ax
		mov	ax,ds:[4E10h]
		mov	es,ax
		push	ax
		mov	ax,ds:[4E0Eh]
		mov	di,ax
		push	ax
		mov	ax,es:[di]
		xchg	ah,al
		mov	bx,es:[di+UPKHDR_SIZE_LO]
		xchg	bh,bl
		mov	ds:[4E26h],ax
		mov	ds:[4E24h],bx
		mov	ds:[4E35h],ax
		mov	ds:[4E33h],bx
		cmp	ax,UPK_SIZE_HI_MAX
		ja	bad
		cmp	ax,UPK_SIZE_HI_MAX
		jne	short ok1
		cmp	bx,-1
		ja	short bad
ok1:		mov	ax,es:[di+UPKHDR_AUX_HI]
		xchg	ah,al
		mov	bx,es:[di+UPKHDR_AUX_LO]
		xchg	bh,bl
		mov	ds:[4E20h],ax
		mov	ds:[4E1Eh],bx
		mov	ax,es:[di+UPKHDR_TYPE]
		xchg	ah,al
		mov	ds:[4E31h],ax
		mov	si,ax
		and	si,UPK_TYPE_INDEX_MASK
		cmp	si,1Eh
		ja	short bad
		add	si,si
		mov	bx,[si+4E5Bh]
		xchg	bh,bl
		cmp	bx,0
		jl	short bad
		mov	si,ax
		and	si,UPK_TYPE_RESERVED
		jne	short bad
		mov	bx,ds:[4E26h]
		mov	ax,ds:[4E24h]
		mov	si,ds:[4E31h]
		xor	si,bx
		xor	si,ax
		mov	ds:[4E26h],bx
		mov	ds:[4E24h],ax
		mov	ax,ds:[4E20h]
		mov	bx,ds:[4E1Eh]
		xor	si,bx
		xor	si,ax
		mov	ax,es:[di+UPKHDR_CHECK]
		xchg	ah,al
		cmp	si,ax
		je	short done
bad:		stc
done:		pop	ax
		mov	ds:[4E0Eh],ax
		pop	ax
		mov	ds:[4E10h],ax
		pop	ax
		mov	ds:[4E0Ah],ax
		pop	ax
		mov	ds:[4E0Ch],ax
		pop	ax
		mov	ds:[4E28h],ax
		pop	ax
		mov	ds:[4E2Ah],ax
		retn
_upk_check_header	endp

PROBE_TEXT	ends
		end
