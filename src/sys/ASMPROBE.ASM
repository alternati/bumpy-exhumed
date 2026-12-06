; /* target: ASMPROBE */
; /* opts: /ml */
; Fingerprint probe for the assembler: the last routine of the code segment at paragraph 0C28h.
; JUMPS is proven: without it the first forward jcc loses its three padding nops.
; Offers: _upk_check_header.
; Needs: nothing from other modules.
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
		mov	bx,es:[di+2]
		xchg	bh,bl
		mov	ds:[4E26h],ax
		mov	ds:[4E24h],bx
		mov	ds:[4E35h],ax
		mov	ds:[4E33h],bx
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
		mov	ds:[4E20h],ax
		mov	ds:[4E1Eh],bx
		mov	ax,es:[di+8]
		xchg	ah,al
		mov	ds:[4E31h],ax
		mov	si,ax
		and	si,3Fh
		cmp	si,1Eh
		ja	short bad
		add	si,si
		mov	bx,[si+4E5Bh]
		xchg	bh,bl
		cmp	bx,0
		jl	short bad
		mov	si,ax
		and	si,7F00h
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
		mov	ax,es:[di+0Ah]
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
