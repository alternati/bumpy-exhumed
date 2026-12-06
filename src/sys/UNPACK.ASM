; /* target: UNPACK */
; /* opts: /ml */
; Unpacker, in place, by layered passes: the whole far code segment at paragraph 0C28h.
; _unpack_chunks_far runs passes over the buffer at DI:SI; each pass starts with a 12-byte
; big-endian header (long unpacked size, a long folded only into the check, type word, XOR
; check word) that _upk_check_header validates; the type word picks a handler from the
; DGROUP table _upk_handlers (near offsets into this segment): 4 is RLE with an escape byte,
; 12 a bitmask (1 = the fill byte, 0 = the next literal); bit 15 marks the last pass.
; Pointers go through the huge-pointer routines of segment 0CDAh. State lives in DGROUP
; words _upk_ptr_a_off.._upk_outlen_hi (_upk_ptr_a_off.._upk_ptr_c_seg: three far pointers, a role per routine).
; DGROUP data are named _g_<offset> by extern; _upk_check_header is the probe ASMPROBE.ASM
; verbatim, which still writes its DGROUP addresses as numbers.
		JUMPS

_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

_DATA		segment
		public	_upk_ptr_a_off, _upk_ptr_a_seg, _upk_ptr_b_off, _upk_ptr_b_seg, _upk_ptr_c_off, _upk_ptr_c_seg
		public	_upk_srcend_off, _upk_srcend_seg, _upk_src_off, _upk_src_seg, _upk_limit_off, _upk_limit_seg
		public	_upk_buf_off, _upk_buf_seg, _upk_n_lo, _upk_n_hi, _upk_tmp_lo, _upk_tmp_hi
		public	_upk_wrap_lo, _upk_wrap_hi, _upk_aux_lo, _upk_aux_hi, _upk_key, _upk_size_lo
		public	_upk_size_hi, _upk_inlen_lo, _upk_inlen_hi, _upk_cur_byte, _upk_stop_off, _upk_stop_seg
		public	_upk_type, _upk_outlen_lo, _upk_outlen_hi, _upk_handlers, _upk_type_ok, _upk_tail_buf
_upk_ptr_a_off		dw	00000h
_upk_ptr_a_seg		dw	00000h
_upk_ptr_b_off		dw	00000h
_upk_ptr_b_seg		dw	00000h
_upk_ptr_c_off		dw	00000h
_upk_ptr_c_seg		dw	00000h
_upk_srcend_off		dw	00000h
_upk_srcend_seg		dw	00000h
_upk_src_off		dw	00000h
_upk_src_seg		dw	00000h
_upk_limit_off		dw	00000h
_upk_limit_seg		dw	00000h
_upk_buf_off		dw	00000h
_upk_buf_seg		dw	00000h
_upk_n_lo		dw	00000h
_upk_n_hi		dw	00000h
_upk_tmp_lo		dw	00000h
_upk_tmp_hi		dw	00000h
_upk_wrap_lo		dw	00000h
_upk_wrap_hi		dw	00000h
_upk_aux_lo		dw	00000h
_upk_aux_hi		dw	00000h
_upk_key		dw	00000h
_upk_size_lo		dw	00000h
_upk_size_hi		dw	00000h
_upk_inlen_lo		dw	00000h
_upk_inlen_hi		dw	00000h
_upk_cur_byte		db	000h
_upk_stop_off		dw	00001h
_upk_stop_seg		dw	00000h
_upk_type		dw	00000h
_upk_outlen_lo		dw	00000h
_upk_outlen_hi		dw	00000h
; pass handler offsets into S0C28_TEXT, one per type ((type & 7FFFh) - 1)
_upk_handlers		dw	00193h,00193h,00193h,00194h,00193h,00193h,00193h,00193h
		dw	00193h,00193h,00193h,004B0h,00193h,00193h,00193h,00193h
		dw	00193h,00193h
; per-type validity words: the header check rejects a type whose entry is negative
_upk_type_ok		dw	0FFFFh,00000h,00000h,00000h,00000h,00000h,00000h,00001h
		dw	00001h,00001h,00002h,00002h,00000h,00001h,00003h,00003h
		dw	0FFFFh,0FFFFh,00001h,0FFFFh,0FFFFh,0FFFFh,0FFFFh,0FFFFh
		dw	0FFFFh,00003h,0FFFFh,0FFFFh,00003h,00003h
; work buffer
_upk_tail_buf		db	1029 dup (0)

_DATA		ends

		extrn	_farptr_add_far:far
		extrn	_farptr_sub_far:far
		extrn	_farptr_norm_far:far

S0C28_TEXT	segment para public 'CODE'
		assume	cs:S0C28_TEXT, ds:DGROUP


; Unpack the chunk list at DI:SI (AX, BX, CX, DX: further arguments, kept in DGROUP).
; Returns AX = 3 when a chunk header fails _upk_check_header; loops while the type word is positive.
		public	_unpack_chunks_far
_unpack_chunks_far	proc	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bp,DGROUP
		mov	ds,bp
		mov	_upk_buf_seg,di
		mov	_upk_limit_seg,di
		mov	_upk_buf_off,si
		mov	_upk_limit_off,si
		mov	es,di
		mov	di,si
		mov	_upk_n_hi,bx
		mov	_upk_inlen_hi,bx
		mov	_upk_n_lo,ax
		mov	_upk_inlen_lo,ax
		mov	bx,dx
		mov	ax,cx
		call	far ptr _farptr_add_far
		mov	_upk_limit_seg,dx
		mov	_upk_limit_off,ax
L003C:
		call	_upk_check_header
		jae	short L0046
		mov	ax,3
		jmp	short L0078
L0046:
		push	si
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	si,_upk_type
		and	si,7FFFh
		dec	si
		shl	si,1
		mov	bp,_upk_handlers[si]
		pop	ds
		pop	si
		call	bp
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_outlen_hi
		mov	_upk_inlen_hi,ax
		mov	ax,_upk_outlen_lo
		mov	_upk_inlen_lo,ax
		cmp	_upk_type,0
		jg	L003C
L0078:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		ret
_unpack_chunks_far	endp

; Round the chunk size up to paragraphs, set up the output pointers and copy the
; packed data to the end of the buffer, backwards, so it can be unpacked in place.
; Result in _upk_n_hi:_upk_n_lo: 0:2 when the data does not fit, 0:1 when done.
		public	_upk_move_to_top
_upk_move_to_top	proc	near
L007E:
		mov	dx,_upk_size_hi
		mov	_upk_n_hi,dx
		mov	ax,_upk_size_lo
		mov	_upk_n_lo,ax
		and	byte ptr _upk_n_lo,0F0h
		cmp	dx,_upk_n_hi
		jne	short L009D
		cmp	ax,_upk_n_lo
		je	short L00A8
L009D:
		add	_upk_n_lo,16
		jae	short L00A8
		inc	_upk_n_hi
L00A8:
		mov	ax,_upk_limit_seg
		mov	_upk_tmp_hi,ax
		mov	ax,_upk_limit_off
		mov	_upk_tmp_lo,ax
		mov	ax,_upk_tmp_hi
		mov	es,ax
		mov	di,_upk_tmp_lo
		mov	bx,_upk_n_hi
		mov	ax,_upk_n_lo
		call	far ptr _farptr_sub_far
		and	al,0FEh
		mov	_upk_src_seg,dx
		mov	_upk_src_off,ax
		mov	es,dx
		mov	di,ax
		mov	bx,_upk_n_hi
		mov	ax,_upk_n_lo
		call	far ptr _farptr_add_far
		mov	_upk_ptr_b_seg,dx
		mov	_upk_ptr_b_off,ax
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		mov	bx,_upk_n_hi
		mov	ax,_upk_n_lo
		call	far ptr _farptr_add_far
		mov	_upk_ptr_a_seg,dx
		mov	_upk_ptr_a_off,ax
		mov	es,dx
		mov	di,ax
		xor	bx,bx
		mov	ax,10h
		call	far ptr _farptr_add_far
		mov	_upk_ptr_c_seg,dx
		mov	_upk_ptr_c_off,ax
		cmp	dx,_upk_ptr_b_seg
		jb	short L0135
		jne	short L0128
		cmp	ax,_upk_ptr_b_off
		jbe	short L0135
L0128:
		mov	_upk_n_hi,0
		mov	_upk_n_lo,2
		retn
L0135:
		mov	cx,_upk_n_hi
		mov	bx,_upk_n_lo
		mov	ax,_upk_ptr_b_seg
		mov	es,ax
		mov	di,_upk_ptr_b_off
		mov	si,_upk_ptr_a_off
		mov	ax,_upk_ptr_a_seg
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
		mov	_upk_n_hi,0
		mov	_upk_n_lo,1
		retn
_upk_move_to_top	endp

; Handler for the block types this module ignores (_upk_handlers table).
		public	_upk_type_nop
_upk_type_nop	proc	near
		retn
_upk_type_nop	endp

; Handler for block type 4 (_upk_handlers table entry 3).
		public	_upk_type4_rle
_upk_type4_rle	proc	near
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		xor	bx,bx
		mov	ax,0Ch
		call	far ptr _farptr_add_far
		mov	_upk_src_seg,dx
		mov	_upk_src_off,ax
		mov	es,dx
		mov	di,ax
		mov	al,es:[di]
		mov	byte ptr _upk_key,al
		inc	_upk_src_off
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		mov	bx,_upk_size_hi
		mov	ax,_upk_size_lo
		call	far ptr _farptr_add_far
		mov	_upk_ptr_a_seg,dx
		mov	_upk_ptr_a_off,ax
		mov	bx,_upk_inlen_hi
		mov	ax,_upk_inlen_lo
		call	far ptr _farptr_add_far
		mov	_upk_ptr_b_seg,dx
		mov	_upk_ptr_b_off,ax
		mov	ax,DGROUP
		mov	es,ax
		mov	di,offset DGROUP:_upk_tail_buf
		xor	bx,bx
		mov	ax,400h
		call	far ptr _farptr_add_far
		mov	_upk_srcend_seg,dx
		mov	_upk_srcend_off,ax
		mov	es,dx
		mov	di,ax
		mov	_upk_stop_seg,dx
		mov	_upk_stop_off,ax
		mov	si,_upk_ptr_b_off
		mov	ax,_upk_ptr_b_seg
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
		mov	dx,_upk_src_seg
		mov	cx,_upk_src_off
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
		mov	ax,_upk_ptr_a_seg
		mov	_upk_srcend_seg,ax
		mov	di,_upk_ptr_a_off
		mov	_upk_srcend_off,di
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
		mov	dx,_upk_src_seg
		mov	cx,_upk_src_off
		mov	ds,ax
		cmp	ax,dx
		jne	L0277
		cmp	si,cx
		jne	L0277
L02AF:
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_buf_seg
		mov	_upk_ptr_c_seg,ax
		mov	ax,_upk_buf_off
		mov	_upk_ptr_c_off,ax
		mov	ax,es
		mov	ds,ax
		mov	si,di
L02C6:
		mov	al,[si]
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	byte ptr _upk_cur_byte,al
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
		mov	dx,_upk_ptr_a_seg
		mov	cx,_upk_ptr_a_off
		mov	ds,bx
		cmp	bx,dx
		jne	short L0315
		cmp	si,cx
		jne	short L0315
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
L0315:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _upk_key
		mov	ah,byte ptr _upk_cur_byte
		mov	ds,bp
		cmp	al,ah
		jne	L0415
L032C:
		mov	al,[si]
		mov	ds,bx
		mov	byte ptr _upk_aux_lo,al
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
		mov	dx,_upk_ptr_a_seg
		mov	cx,_upk_ptr_a_off
		mov	ds,bx
		cmp	bx,dx
		jne	short L0376
		cmp	si,cx
		jne	short L0376
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
L0376:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _upk_key
		mov	ah,byte ptr _upk_aux_lo
		mov	ds,bp
		cmp	al,ah
		je	L0415
L038D:
		mov	al,[si]
		mov	ds,bx
		mov	byte ptr _upk_tmp_lo,al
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
		mov	dx,_upk_ptr_a_seg
		mov	cx,_upk_ptr_a_off
		mov	ds,bx
		cmp	bx,dx
		jne	short L03D7
		cmp	si,cx
		jne	short L03D7
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
L03D7:
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	ax,_upk_ptr_c_seg
		mov	es,ax
		mov	di,_upk_ptr_c_off
		mov	al,byte ptr _upk_aux_lo
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	_upk_ptr_c_seg,dx
		mov	_upk_ptr_c_off,ax
		cmp	bp,dx
		jne	short L040B
		cmp	si,di
		je	L04AE
L040B:
		dec	byte ptr _upk_tmp_lo
		mov	ds,bp
		jne	L03D7
		jmp	short L0440
L0415:
		mov	bp,ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_ptr_c_seg
		mov	es,ax
		mov	di,_upk_ptr_c_off
		mov	al,byte ptr _upk_cur_byte
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	_upk_ptr_c_seg,dx
		mov	_upk_ptr_c_off,ax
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
		mov	dx,_upk_stop_seg
		mov	cx,_upk_stop_off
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
		mov	ax,_upk_size_hi
		mov	es,ax
		mov	di,_upk_size_lo
		call	far ptr _farptr_norm_far
		mov	_upk_size_hi,dx
		mov	_upk_size_lo,ax
		pop	es
		pop	di
		mov	ax,_upk_buf_off
		sub	di,ax
		jae	short L0496
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
L0496:
		mov	bx,_upk_buf_seg
		mov	ax,es
		sub	ax,bx
		cmp	ax,_upk_size_hi
		jne	short L04AF
		cmp	di,_upk_size_lo
		jne	short L04AF
		mov	ax,1
		retn
L04AE:
		retn
L04AF:
		retn
_upk_type4_rle	endp

; Handler for block type 12 (_upk_handlers table entry 11).
		public	_upk_type12_bitmask
_upk_type12_bitmask	proc	near
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		mov	bx,_upk_size_hi
		mov	ax,_upk_size_lo
		call	far ptr _farptr_add_far
		cmp	dx,_upk_limit_seg
		ja	L04AE
		jne	short L04D8
		cmp	ax,_upk_limit_off
		ja	L04AE
L04D8:
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		xor	bx,bx
		mov	ax,0Ch
		call	far ptr _farptr_add_far
		mov	_upk_ptr_a_seg,dx
		mov	_upk_ptr_a_off,ax
		mov	es,dx
		mov	di,ax
		mov	ax,es:[di]
		xchg	ah,al
		mov	_upk_key,ax
		add	_upk_ptr_a_off,2
		mov	dx,_upk_size_hi
		mov	_upk_aux_hi,dx
		mov	ax,_upk_size_lo
		mov	_upk_aux_lo,ax
		and	byte ptr _upk_aux_lo,0E0h
		cmp	dx,_upk_aux_hi
		jne	short L0529
		cmp	ax,_upk_aux_lo
		je	short L052F
		mov	dx,_upk_aux_hi
		mov	ax,_upk_aux_lo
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
		mov	_upk_aux_hi,dx
		mov	_upk_aux_lo,ax
		mov	ax,_upk_limit_seg
		mov	_upk_tmp_hi,ax
		mov	di,_upk_limit_off
		mov	_upk_tmp_lo,di
		mov	es,ax
		mov	bx,_upk_aux_hi
		mov	ax,_upk_aux_lo
		call	far ptr _farptr_sub_far
		mov	_upk_tmp_hi,dx
		mov	_upk_tmp_lo,ax
		and	byte ptr _upk_tmp_lo,0FEh
		mov	dx,_upk_tmp_hi
		mov	_upk_ptr_b_seg,dx
		mov	ax,_upk_tmp_lo
		mov	_upk_ptr_b_off,ax
		mov	_upk_ptr_c_seg,dx
		mov	_upk_ptr_c_off,ax
		mov	es,dx
		mov	di,ax
		mov	ax,_upk_aux_hi
		mov	_upk_tmp_hi,ax
		mov	ax,_upk_aux_lo
		mov	_upk_tmp_lo,ax
		mov	si,_upk_ptr_a_off
		mov	ax,_upk_ptr_a_seg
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
		mov	ax,_upk_tmp_hi
		mov	es,ax
		mov	di,_upk_tmp_lo
		xor	bx,bx
		mov	ax,4
		call	far ptr _farptr_sub_far
		pop	es
		pop	di
		mov	_upk_tmp_hi,dx
		mov	_upk_tmp_lo,ax
		mov	ds,bp
		cmp	dx,0
		jne	L0598
		cmp	ax,0
		jne	L0598
		mov	ax,DGROUP
		mov	ds,ax
		mov	_upk_ptr_a_seg,bp
		mov	_upk_ptr_a_off,si
		mov	ax,es
		mov	_upk_ptr_c_seg,ax
		mov	_upk_ptr_c_off,di
		mov	ax,_upk_size_hi
		push	ax
		mov	ax,_upk_size_lo
		push	ax
		mov	ax,_upk_ptr_b_seg
		push	ax
		mov	ax,_upk_ptr_b_off
		push	ax
		mov	ax,_upk_limit_seg
		push	ax
		mov	ax,_upk_limit_off
		push	ax
		mov	ax,_upk_ptr_b_seg
		mov	_upk_limit_seg,ax
		mov	ax,_upk_ptr_b_off
		mov	_upk_limit_off,ax
		mov	ax,_upk_inlen_hi
		mov	_upk_size_hi,ax
		mov	ax,_upk_inlen_lo
		mov	_upk_size_lo,ax
		call	L007E
		pop	ax
		mov	_upk_limit_off,ax
		pop	ax
		mov	_upk_limit_seg,ax
		pop	ax
		mov	_upk_ptr_b_off,ax
		pop	ax
		mov	_upk_ptr_b_seg,ax
		pop	ax
		mov	_upk_size_lo,ax
		pop	ax
		mov	_upk_size_hi,ax
		cmp	_upk_n_hi,0
		jne	short L066B
		cmp	_upk_n_lo,2
		jne	short L066B
		jmp	L04AE
L066B:
		mov	ax,_upk_size_hi
		push	ax
		mov	ax,_upk_size_lo
		push	ax
		mov	ax,_upk_inlen_hi
		push	ax
		mov	ax,_upk_inlen_lo
		push	ax
		mov	ax,_upk_limit_seg
		push	ax
		mov	ax,_upk_limit_off
		push	ax
		mov	ax,_upk_src_seg
		mov	es,ax
		mov	di,_upk_src_off
		mov	bx,_upk_inlen_hi
		mov	ax,_upk_inlen_lo
		call	far ptr _farptr_add_far
		mov	_upk_srcend_seg,dx
		mov	_upk_srcend_off,ax
		mov	bx,_upk_aux_hi
		mov	ax,_upk_aux_lo
		call	far ptr _farptr_add_far
		mov	es,dx
		mov	di,ax
		xor	bx,bx
		mov	ax,0Eh
		call	far ptr _farptr_add_far
		mov	_upk_src_seg,dx
		mov	_upk_src_off,ax
		mov	ax,_upk_limit_seg
		mov	_upk_ptr_c_seg,ax
		mov	di,_upk_limit_off
		mov	_upk_ptr_c_off,di
		mov	es,ax
		xor	bx,bx
		mov	ax,400h
		call	far ptr _farptr_sub_far
		mov	_upk_ptr_c_seg,dx
		mov	_upk_ptr_c_off,ax
		mov	ax,_upk_ptr_b_seg
		mov	_upk_limit_seg,ax
		mov	ax,_upk_ptr_b_off
		mov	_upk_limit_off,ax
		mov	ax,_upk_buf_seg
		mov	_upk_ptr_a_seg,ax
		mov	ax,_upk_buf_off
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,0
		mov	_upk_n_hi,0
		mov	_upk_n_lo,0
		mov	_upk_tmp_hi,0
		mov	_upk_tmp_lo,0
L071D:
		sub	_upk_tmp_lo,1
		cmp	_upk_tmp_lo,0
		jns	short L0772
		mov	bp,ds
		mov	si,_upk_limit_off
		mov	ax,_upk_limit_seg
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
		mov	_upk_limit_seg,cx
		mov	_upk_limit_off,si
		mov	_upk_tmp_lo,1Fh
		mov	_upk_size_hi,ax
		mov	_upk_size_lo,dx
L0772:
		mov	dx,_upk_size_hi
		mov	ax,_upk_size_lo
		shl	ax,1
		rcl	dx,1
		mov	_upk_size_hi,dx
		mov	_upk_size_lo,ax
		jb	L08D7
L0789:
		mov	ax,_upk_ptr_a_seg
		mov	es,ax
		mov	di,_upk_ptr_a_off
		mov	si,_upk_src_off
		mov	ax,_upk_src_seg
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
		mov	_upk_src_seg,bp
		mov	_upk_src_off,si
		mov	ax,es
		mov	_upk_ptr_a_seg,ax
		mov	_upk_ptr_a_off,di
		add	_upk_n_lo,1
		jae	short L07E7
		inc	_upk_n_hi
L07E7:
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short L0812
		cmp	ax,_upk_ptr_a_off
		jne	short L0812
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
L0812:
		mov	dx,_upk_src_seg
		mov	ax,_upk_src_off
		cmp	dx,_upk_srcend_seg
		jne	short L0828
		cmp	ax,_upk_srcend_off
		je	L0934
L0828:
		mov	dx,_upk_src_seg
		mov	ax,_upk_src_off
		cmp	dx,_upk_ptr_a_seg
		jbe	short L0838
		jmp	L071D
L0838:
		jne	short L0843
		cmp	ax,_upk_ptr_a_off
		jbe	short L0843
		jmp	L071D
L0843:
		cmp	_upk_wrap_hi,0
		je	short L084D
		jmp	L071D
L084D:
		cmp	_upk_wrap_lo,0
		je	short L0857
		jmp	L071D
L0857:
		mov	ax,_upk_limit_seg
		mov	_upk_ptr_b_seg,ax
		mov	ax,_upk_limit_off
		mov	_upk_ptr_b_off,ax
		mov	dx,_upk_src_seg
		mov	cx,_upk_src_off
		mov	ax,_upk_ptr_b_seg
		mov	es,ax
		mov	di,_upk_ptr_b_off
		mov	si,_upk_srcend_off
		mov	ax,_upk_srcend_seg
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
		mov	_upk_srcend_seg,bp
		mov	_upk_srcend_off,si
		mov	ax,es
		mov	_upk_ptr_b_seg,ax
		mov	_upk_ptr_b_off,di
		mov	ax,_upk_ptr_b_seg
		mov	_upk_src_seg,ax
		mov	ax,_upk_ptr_b_off
		mov	_upk_src_off,ax
		mov	ax,_upk_limit_seg
		mov	_upk_srcend_seg,ax
		mov	ax,_upk_limit_off
		mov	_upk_srcend_off,ax
		jmp	L071D
L08D7:
		mov	ax,_upk_ptr_a_seg
		mov	es,ax
		mov	di,_upk_ptr_a_off
		mov	al,byte ptr _upk_key
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		mov	ax,es
		mov	_upk_ptr_a_seg,ax
		mov	_upk_ptr_a_off,di
		add	_upk_n_lo,1
		jae	short L0906
		inc	_upk_n_hi
L0906:
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short L0931
		cmp	ax,_upk_ptr_a_off
		jne	short L0931
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
L0931:
		jmp	L0828
L0934:
		pop	ax
		mov	_upk_limit_off,ax
		pop	ax
		mov	_upk_limit_seg,ax
		pop	ax
		mov	_upk_inlen_lo,ax
		pop	ax
		mov	_upk_inlen_hi,ax
		pop	ax
		mov	_upk_size_lo,ax
		pop	ax
		mov	_upk_size_hi,ax
L094C:
		mov	al,byte ptr _upk_key
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		add	_upk_n_lo,1
		jae	short L0969
		inc	_upk_n_hi
L0969:
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short L0994
		cmp	ax,_upk_ptr_a_off
		jne	short L0994
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
L0994:
		mov	dx,_upk_size_hi
		mov	ax,_upk_size_lo
		cmp	dx,_upk_n_hi
		ja	L094C
		jne	short L09A9
		cmp	ax,_upk_n_lo
		ja	L094C
L09A9:
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	cx,400h
		shr	cx,1
		shr	cx,1
		mov	ax,_upk_ptr_c_seg
		mov	es,ax
		mov	di,_upk_ptr_c_off
		mov	si,_upk_ptr_a_off
		mov	ax,_upk_ptr_a_seg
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
_upk_type12_bitmask	endp

		public	_upk_check_header
_upk_check_header	proc	near
		mov	ax,_upk_inlen_hi
		push	ax
		mov	ax,_upk_inlen_lo
		push	ax
		mov	ax,_upk_limit_seg
		push	ax
		mov	ax,_upk_limit_off
		push	ax
		mov	ax,_upk_buf_seg
		mov	es,ax
		push	ax
		mov	ax,_upk_buf_off
		mov	di,ax
		push	ax
		mov	ax,es:[di]
		xchg	ah,al
		mov	bx,es:[di+2]
		xchg	bh,bl
		mov	_upk_size_hi,ax
		mov	_upk_size_lo,bx
		mov	_upk_outlen_hi,ax
		mov	_upk_outlen_lo,bx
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
		mov	_upk_aux_hi,ax
		mov	_upk_aux_lo,bx
		mov	ax,es:[di+8]
		xchg	ah,al
		mov	_upk_type,ax
		mov	si,ax
		and	si,3Fh
		cmp	si,1Eh
		ja	short bad
		add	si,si
		mov	bx,[si+_upk_type_ok]
		xchg	bh,bl
		cmp	bx,0
		jl	short bad
		mov	si,ax
		and	si,7F00h
		jne	short bad
		mov	bx,_upk_size_hi
		mov	ax,_upk_size_lo
		mov	si,_upk_type
		xor	si,bx
		xor	si,ax
		mov	_upk_size_hi,bx
		mov	_upk_size_lo,ax
		mov	ax,_upk_aux_hi
		mov	bx,_upk_aux_lo
		xor	si,bx
		xor	si,ax
		mov	ax,es:[di+0Ah]
		xchg	ah,al
		cmp	si,ax
		je	short done
bad:		stc
done:		pop	ax
		mov	_upk_buf_off,ax
		pop	ax
		mov	_upk_buf_seg,ax
		pop	ax
		mov	_upk_limit_off,ax
		pop	ax
		mov	_upk_limit_seg,ax
		pop	ax
		mov	_upk_inlen_lo,ax
		pop	ax
		mov	_upk_inlen_hi,ax
		retn
_upk_check_header	endp

S0C28_TEXT	ends
		end
