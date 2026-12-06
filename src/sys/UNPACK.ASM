; /* target: UNPACK */
; /* opts: /ml */
; Boundary: PROVED by the bytes: a far code segment of its own (paragraph 0C28h). ASMPROBE.ASM is its last routine once more, kept as the proof of the assembler.
; Neighbours: uses HUGEPTR (3); used by GFXSTUBS (1).
; Assembly in the original too (no compiler emits this code); this text is rebuilt from the bytes, the original text is lost.
; UNPACK.ASM: the data unpacker, in place, by layered passes; the whole far code segment at paragraph 0C28h.
; Packed format, as the code reads it: each pass starts with a 12-byte big-endian header: +0 long unpacked
; size (at most 0FFFFFh), +4 long that is only folded into the check, +8 type word, +0Ah check word = XOR
; of the five words before it. The low six bits of the type index _upk_type_ok (negative entry = rejected),
; bits 8..14 must be clear, bit 15 marks the last pass; (type & 7FFFh) - 1 indexes _upk_handlers.
;   type 4, RLE: byte +0Ch is the escape key; key,key is a literal key; key,value,count is a run.
;   type 12, bitmask: word +0Ch holds the fill byte (low byte); then one mask bit per output byte, in
;     big-endian longs taken from the top bit (size rounded up to 32 bits), then the literals; bit 1 = the
;     fill byte, bit 0 = the next literal.
;   every other type has the empty handler _upk_type_nop.
; Each handler first moves the packed data to the top of the buffer and unpacks downwards from its start;
; the last 400h bytes go through _upk_tail_buf in DGROUP.
; Public entry: _unpack_chunks_far (far). In: DI:SI = buffer, BX:AX = packed length, DX:CX = buffer
;   capacity (added to DI:SI for the limit). Out: AX = 3 when a header fails the check; otherwise AX is
;   not a status (low word of the last unpacked size). Saves DI, SI, BP, DS, ES; loads DS itself.
; Near publics, for the table and the tools: _upk_move_to_top, _upk_type_nop, _upk_type4_rle,
;   _upk_type12_bitmask, _upk_check_header (carry set = bad header); state in the public _upk_* words.
; Depends on (extrn, far): _farptr_add_far and _farptr_sub_far (ES:DI +/- BX:AX -> DX:AX) and
;   _farptr_norm_far (ES:DI -> DX:AX normalized), the huge-pointer routines.
; Offers: _upk_ptr_a_off, _upk_ptr_a_seg, _upk_ptr_b_off, _upk_ptr_b_seg, _upk_ptr_c_off, _upk_ptr_c_seg,
;   _upk_srcend_off, _upk_srcend_seg, _upk_src_off, _upk_src_seg, _upk_limit_off, _upk_limit_seg,
;   _upk_buf_off, _upk_buf_seg, _upk_n_lo, _upk_n_hi, _upk_tmp_lo, _upk_tmp_hi, _upk_wrap_lo,
;   _upk_wrap_hi, _upk_aux_lo, _upk_aux_hi, _upk_key, _upk_size_lo, _upk_size_hi, _upk_inlen_lo,
;   _upk_inlen_hi, _upk_cur_byte, _upk_stop_off, _upk_stop_seg, _upk_type, _upk_outlen_lo, _upk_outlen_hi,
;   _upk_handlers, _upk_type_ok, _upk_tail_buf, _unpack_chunks_far, _upk_move_to_top, _upk_type_nop,
;   _upk_type4_rle, _upk_type12_bitmask, _upk_check_header.
; Needs: _farptr_add_far, _farptr_sub_far, _farptr_norm_far.
; named constants (each proved by the code that uses it)
UPK_ERR_HEADER     	equ	3h	; AX returned by _unpack_chunks_far when _upk_check_header sets carry
UPK_HEADER_SIZE    	equ	0Ch	; size of the pass header: the packed data starts this many bytes after the buffer start
UPK_SIZE_HI_MAX    	equ	0Fh	; largest high word of the unpacked size the header check accepts (size at most 0FFFFFh)
UPK_TYPE_INDEX_MASK	equ	3Fh	; low six bits of the type word: the index into _upk_type_ok
UPK_TAIL_SIZE      	equ	400h	; size of _upk_tail_buf: the last bytes of a pass go through it
UPK_TYPE_RESERVED  	equ	7F00h	; bits 8-14 of the type word: the header is rejected when any is set
UPK_TYPE_MASK      	equ	7FFFh	; drops bit 15 (the last-pass mark) of the type word before it indexes _upk_handlers
UPKHDR_SIZE_LO     	equ	2h	; pass header: low word of the big-endian unpacked size (byte-swapped into _upk_size_lo)
UPKHDR_AUX_LO      	equ	4h	; pass header: the word byte-swapped into _upk_aux_lo (named by where it goes; the size's words lie the other way round, high first)
UPKHDR_AUX_HI      	equ	6h	; pass header: the word byte-swapped into _upk_aux_hi
UPKHDR_TYPE        	equ	8h	; pass header: type word (byte-swapped into _upk_type)
UPKHDR_CHECK       	equ	0Ah	; pass header: check word, compared with the XOR of the five words before it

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
_upk_handlers		dw	offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type4_rle	; types 1-4
		dw	offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop	; 5-8
		dw	offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type12_bitmask	; 9-12
		dw	offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop,offset _upk_type_nop	; 13-18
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
uc_pass_loop:	; one pass: check the header at the start of the buffer
		call	_upk_check_header
		jae	short uc_header_ok
		mov	ax,UPK_ERR_HEADER
		jmp	short uc_exit
uc_header_ok:	; bp = the handler of the type, _upk_handlers[(type & 7FFFh) - 1], called near
		push	si
		push	ds
		mov	bp,DGROUP
		mov	ds,bp
		mov	si,_upk_type
		and	si,UPK_TYPE_MASK
		dec	si
		shl	si,1
		mov	bp,_upk_handlers[si]
		pop	ds
		pop	si
		call	bp
; Read from the code: the handler's AX is lost here. The handlers set AX = 1 only when the
; whole block came out right and return with AX as it was on an overrun or a bad length (the bare
; retn at rle_overrun_ret and rle_badlen_ret), but nothing reads it: a failed block is not noticed,
; and the far entry returns _upk_outlen_lo in AX, or UPK_ERR_HEADER for a bad header.
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_outlen_hi
		mov	_upk_inlen_hi,ax
		mov	ax,_upk_outlen_lo
		mov	_upk_inlen_lo,ax
		cmp	_upk_type,0
		jg	uc_pass_loop
uc_exit:	; restore and return far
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
mt_entry:	; _upk_n = the unpacked size with its low 4 bits cleared
		mov	dx,_upk_size_hi
		mov	_upk_n_hi,dx
		mov	ax,_upk_size_lo
		mov	_upk_n_lo,ax
		and	byte ptr _upk_n_lo,0F0h
		cmp	dx,_upk_n_hi
		jne	short mt_round_up
		cmp	ax,_upk_n_lo
		je	short mt_rounded
mt_round_up:	; the size was not a multiple of 16: 16 more
		add	_upk_n_lo,16
		jae	short mt_rounded
		inc	_upk_n_hi
mt_rounded:	; _upk_src = the limit - n, made even; _upk_ptr_b = _upk_src + n; _upk_ptr_a = the buffer + n; _upk_ptr_c = _upk_ptr_a + 16. With _upk_ptr_c above _upk_ptr_b there is no room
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
		jb	short mt_copy_setup
		jne	short mt_no_room
		cmp	ax,_upk_ptr_b_off
		jbe	short mt_copy_setup
mt_no_room:	; result 0:2: no room
		mov	_upk_n_hi,0
		mov	_upk_n_lo,2
		retn
mt_copy_setup:	; cx:bx = n; es:di = _upk_ptr_b, ds:si = _upk_ptr_a: copy downwards, a word at a time
		mov	cx,_upk_n_hi
		mov	bx,_upk_n_lo
		mov	ax,_upk_ptr_b_seg
		mov	es,ax
		mov	di,_upk_ptr_b_off
		mov	si,_upk_ptr_a_off
		mov	ax,_upk_ptr_a_seg
		mov	ds,ax
mt_copy_loop:	; the source down 2 bytes; a borrow goes to the segment (16 more in the offset, one paragraph less)
		sub	si,2
		jae	short mt_src_stepped
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
mt_src_stepped:	; the same for the destination
		sub	di,2
		jae	short mt_copy_word
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
mt_copy_word:	; one word
		mov	ax,[si]
		mov	es:[di],ax
; Read from the code: the count cx:bx is stepped like the two pointers (a borrow adds 16 to
; the low word and takes 1 from the high word), but it is a 32-bit number, not segment:offset. With
; cx = 0 (under 64 KB) the loop stops exactly at bx = 0; with cx > 0 each unit of cx stands for 16
; bytes, not 65536, so a larger block is copied short. An original bug, harmless for the game's files
; if none unpacks 64 KB or more in one chunk (not measured).
		sub	bx,2
		jae	short mt_count_test
		add	bx,16
		dec	cx
mt_count_test:	; until the count is 0; then ds = DGROUP and result 0:1
		cmp	cx,0
		jne	mt_copy_loop
		cmp	bx,0
		jne	mt_copy_loop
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
		mov	ax,UPK_HEADER_SIZE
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
		mov	ax,UPK_TAIL_SIZE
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
		mov	cx,UPK_TAIL_SIZE
rle_tail_loop:	; the last 400h packed bytes go to _upk_tail_buf, copied backwards from the end of the packed data (_upk_ptr_b = the buffer + the packed length): the source down one byte
		sub	si,1
		jae	short rle_tail_src_ok
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
rle_tail_src_ok:	; the destination down one byte
		sub	di,1
		jae	short rle_tail_store
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
rle_tail_store:	; copy the byte. If the source has come down to the first packed byte (_upk_src), all the data is in the tail buffer: decode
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
		jne	short rle_tail_next
		cmp	si,cx
		je	short rle_decode_start
rle_tail_next:	; 400h bytes; then the rest is moved up to end at _upk_ptr_a, the buffer + the unpacked size
		mov	cx,bp
		loop	rle_tail_loop
		mov	bp,ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_ptr_a_seg
		mov	_upk_srcend_seg,ax
		mov	di,_upk_ptr_a_off
		mov	_upk_srcend_off,di
		mov	es,ax
		mov	ds,bp
rle_body_loop:	; the source down one byte
		sub	si,1
		jae	short rle_body_src_ok
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
rle_body_src_ok:	; the destination down one byte
		sub	di,1
		jae	short rle_body_store
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
rle_body_store:	; copy the byte, until the source is down at _upk_src
		mov	al,[si]
		mov	es:[di],al
		mov	ax,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	dx,_upk_src_seg
		mov	cx,_upk_src_off
		mov	ds,ax
		cmp	ax,dx
		jne	rle_body_loop
		cmp	si,cx
		jne	rle_body_loop
rle_decode_start:	; the output pointer _upk_ptr_c starts at the buffer; ds:si = the moved packed data
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,_upk_buf_seg
		mov	_upk_ptr_c_seg,ax
		mov	ax,_upk_buf_off
		mov	_upk_ptr_c_off,ax
		mov	ax,es
		mov	ds,ax
		mov	si,di
rle_next_byte:	; read a byte into _upk_cur_byte and normalise the pointer; at _upk_ptr_a the reading goes on in _upk_tail_buf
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
		jne	short rle_test_escape
		cmp	si,cx
		jne	short rle_test_escape
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
rle_test_escape:	; is it the key? if not, a literal
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _upk_key
		mov	ah,byte ptr _upk_cur_byte
		mov	ds,bp
		cmp	al,ah
		jne	rle_put_literal
rle_read_value:	; the byte after the key, into _upk_aux_lo, with the same step and the same switch to the tail buffer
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
		jne	short rle_test_literal
		cmp	si,cx
		jne	short rle_test_literal
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
rle_test_literal:	; key, key: the key itself, as a literal
		mov	bp,ds
		mov	bx,DGROUP
		mov	ds,bx
		mov	al,byte ptr _upk_key
		mov	ah,byte ptr _upk_aux_lo
		mov	ds,bp
		cmp	al,ah
		je	rle_put_literal
rle_read_count:	; the run length, into _upk_tmp_lo, read the same way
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
		jne	short rle_run_loop
		cmp	si,cx
		jne	short rle_run_loop
		mov	ds,bp
		mov	ax,DGROUP
		mov	_upk_srcend_seg,ax
		mov	si,offset DGROUP:_upk_tail_buf
		mov	_upk_srcend_off,si
		mov	ds,ax
rle_run_loop:	; store the value at _upk_ptr_c; an output pointer that reaches the source pointer is an overrun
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
		jne	short rle_run_dec
		cmp	si,di
		je	rle_overrun_ret
rle_run_dec:	; count down (a count byte of 0 gives 256)
		dec	byte ptr _upk_tmp_lo
		mov	ds,bp
		jne	rle_run_loop
		jmp	short rle_test_overrun
rle_put_literal:	; store _upk_cur_byte at _upk_ptr_c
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
rle_test_overrun:	; the output has reached the source: give up
		mov	bp,ds
		mov	dx,es
		cmp	bp,dx
		jne	short rle_test_stop
		cmp	si,di
		je	short rle_overrun_ret
rle_test_stop:	; has the source reached _upk_stop, the end of the tail buffer? the segments first
		mov	bx,DGROUP
		mov	ds,bx
		mov	dx,_upk_stop_seg
		mov	cx,_upk_stop_off
		mov	ds,bp
		cmp	bp,dx
		je	short rle_test_stop_off
		jmp	rle_next_byte
rle_test_stop_off:	; then the offsets; if not, the next byte
		cmp	si,cx
		je	short rle_finished
		jmp	rle_next_byte
rle_finished:	; the header's size goes through _farptr_norm_far and back; di = the output offset - the buffer's offset (a borrow takes a paragraph)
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
		jae	short rle_len_compare
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
rle_len_compare:	; ax = 1 only if the output length is the header's size
		mov	bx,_upk_buf_seg
		mov	ax,es
		sub	ax,bx
		cmp	ax,_upk_size_hi
		jne	short rle_badlen_ret
		cmp	di,_upk_size_lo
		jne	short rle_badlen_ret
		mov	ax,1
		retn
rle_overrun_ret:	; overrun: return with ax as it is
		retn
rle_badlen_ret:	; wrong length: return with ax as it is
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
		ja	rle_overrun_ret
		jne	short bm_fits
		cmp	ax,_upk_limit_off
		ja	rle_overrun_ret
bm_fits:	; the unpacked size fits below the limit. The fill byte: the big-endian word after the header, into _upk_key; _upk_ptr_a = the mask, 2 bytes further. Then the mask length: the size rounded up to a multiple of 32, / 8
		mov	ax,_upk_buf_seg
		mov	es,ax
		mov	di,_upk_buf_off
		xor	bx,bx
		mov	ax,UPK_HEADER_SIZE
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
		jne	short bm_round_up
		cmp	ax,_upk_aux_lo
		je	short bm_rounded
		mov	dx,_upk_aux_hi
		mov	ax,_upk_aux_lo
bm_round_up:	; 32 more
		add	ax,20h
		jae	short bm_rounded
		inc	dx
bm_rounded:	; dx:ax / 8 = the mask bytes (_upk_aux). The mask goes to the top: _upk_ptr_b = _upk_ptr_c = the limit - that length, made even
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
bm_mask_loop:	; copy the mask, 4 bytes a turn, both pointers normalised, until its length is counted down. Then mt_entry moves the packed data up below the mask: the mask's start stands in for the limit and the packed length for the size, both put back after the call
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
		jne	bm_mask_loop
		cmp	ax,0
		jne	bm_mask_loop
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
		call	mt_entry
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
		jne	short bm_moved_ok
		cmp	_upk_n_lo,2
		jne	short bm_moved_ok
		jmp	rle_overrun_ret
bm_moved_ok:	; the literals start at the moved data + the mask length + 0Eh (the header and the fill word) and end at the moved data + the packed length. _upk_ptr_c = the limit - 400h; _upk_limit now reads the mask copy; the output _upk_ptr_a starts at the buffer; the counters are cleared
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
		mov	ax,UPK_TAIL_SIZE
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
bm_bit_loop:	; one output byte. Every 32 bits the next big-endian long of the mask is loaded into _upk_size_hi:_upk_size_lo (the header's size is on the stack meanwhile) and _upk_limit steps 4 bytes on
		sub	_upk_tmp_lo,1
		cmp	_upk_tmp_lo,0
		jns	short bm_shift_bit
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
bm_shift_bit:	; the top bit comes out: 1 = the fill byte, 0 = a literal
		mov	dx,_upk_size_hi
		mov	ax,_upk_size_lo
		shl	ax,1
		rcl	dx,1
		mov	_upk_size_hi,dx
		mov	_upk_size_lo,ax
		jb	bm_put_fill
bm_put_literal:	; copy one byte from _upk_src to _upk_ptr_a, both pointers normalised, and count it in _upk_n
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
		jae	short bm_lit_counted
		inc	_upk_n_hi
bm_lit_counted:	; when the output reaches _upk_ptr_c (the limit - 400h) it goes on in _upk_tail_buf, and _upk_wrap is set to 1
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short bm_test_src_end
		cmp	ax,_upk_ptr_a_off
		jne	short bm_test_src_end
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
bm_test_src_end:	; all the literals are read: the rest of the output is fill
		mov	dx,_upk_src_seg
		mov	ax,_upk_src_off
		cmp	dx,_upk_srcend_seg
		jne	short bm_test_collide
		cmp	ax,_upk_srcend_off
		je	bm_src_done
bm_test_collide:	; has the output come up to the literals not yet read? the segments first
		mov	dx,_upk_src_seg
		mov	ax,_upk_src_off
		cmp	dx,_upk_ptr_a_seg
		jbe	short bm_collide_off
		jmp	bm_bit_loop
bm_collide_off:	; then the offsets
		jne	short bm_test_wrap_hi
		cmp	ax,_upk_ptr_a_off
		jbe	short bm_test_wrap_hi
		jmp	bm_bit_loop
bm_test_wrap_hi:	; not once the output is in the tail buffer (_upk_wrap not 0)
		cmp	_upk_wrap_hi,0
		je	short bm_test_wrap_lo
		jmp	bm_bit_loop
bm_test_wrap_lo:	; the low word of _upk_wrap
		cmp	_upk_wrap_lo,0
		je	short bm_relocate
		jmp	bm_bit_loop
bm_relocate:	; the output has reached the source: the literals not yet read (_upk_src to _upk_srcend) are moved up to end at _upk_limit, the mask read pointer, copied backwards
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
bm_reloc_loop:	; the source down one byte
		sub	si,1
		jae	short bm_reloc_src_ok
		add	si,16
		mov	ax,ds
		dec	ax
		mov	ds,ax
bm_reloc_src_ok:	; the destination down one byte
		sub	di,1
		jae	short bm_reloc_store
		add	di,16
		mov	ax,es
		dec	ax
		mov	es,ax
bm_reloc_store:	; copy the byte, down to _upk_src; then _upk_src = the moved literals and _upk_srcend = _upk_limit
		mov	al,[si]
		mov	es:[di],al
		mov	ax,ds
		cmp	dx,ax
		jne	bm_reloc_loop
		cmp	cx,si
		jne	bm_reloc_loop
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
		jmp	bm_bit_loop
bm_put_fill:	; store the fill byte at _upk_ptr_a and count it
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
		jae	short bm_fill_counted
		inc	_upk_n_hi
bm_fill_counted:	; when the output reaches _upk_ptr_c (the limit - 400h) it goes on in _upk_tail_buf, and _upk_wrap is set to 1
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short bm_fill_done
		cmp	ax,_upk_ptr_a_off
		jne	short bm_fill_done
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
bm_fill_done:	; on to the collision test
		jmp	bm_test_collide
bm_src_done:	; the literals are used up: the limit, the packed length and the size come back from the stack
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
bm_pad_loop:	; store the fill byte at es:di and count it
		mov	al,byte ptr _upk_key
		mov	es:[di],al
		add	di,1
		call	far ptr _farptr_norm_far
		mov	es,dx
		mov	di,ax
		add	_upk_n_lo,1
		jae	short bm_pad_counted
		inc	_upk_n_hi
bm_pad_counted:	; the same test against _upk_ptr_c; it sets _upk_ptr_a, and es:di is not reloaded
		mov	dx,_upk_ptr_c_seg
		mov	ax,_upk_ptr_c_off
		cmp	dx,_upk_ptr_a_seg
		jne	short bm_pad_test
		cmp	ax,_upk_ptr_a_off
		jne	short bm_pad_test
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	_upk_wrap_hi,0
		mov	_upk_wrap_lo,1
bm_pad_test:	; until the count _upk_n has reached the size
		mov	dx,_upk_size_hi
		mov	ax,_upk_size_lo
		cmp	dx,_upk_n_hi
		ja	bm_pad_loop
		jne	short bm_tail_setup
		cmp	ax,_upk_n_lo
		ja	bm_pad_loop
bm_tail_setup:	; the 400h bytes of _upk_tail_buf are copied to _upk_ptr_c, the last 400h bytes below the limit
		mov	ax,DGROUP
		mov	_upk_ptr_a_seg,ax
		mov	ax,offset DGROUP:_upk_tail_buf
		mov	_upk_ptr_a_off,ax
		mov	cx,UPK_TAIL_SIZE
		shr	cx,1
		shr	cx,1
		mov	ax,_upk_ptr_c_seg
		mov	es,ax
		mov	di,_upk_ptr_c_off
		mov	si,_upk_ptr_a_off
		mov	ax,_upk_ptr_a_seg
		mov	ds,ax
bm_tail_loop:	; 4 bytes a turn, 100h turns; then ax = 1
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
		loop	bm_tail_loop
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
		mov	bx,es:[di+UPKHDR_SIZE_LO]
		xchg	bh,bl
		mov	_upk_size_hi,ax
		mov	_upk_size_lo,bx
		mov	_upk_outlen_hi,ax
		mov	_upk_outlen_lo,bx
		cmp	ax,UPK_SIZE_HI_MAX
		ja	bad
		cmp	ax,UPK_SIZE_HI_MAX
		jne	short ok1
		cmp	bx,-1
		ja	short bad
ok1:		mov	ax,es:[di+UPKHDR_AUX_HI]	; the size is in range: the second long, into _upk_aux
		xchg	ah,al
		mov	bx,es:[di+UPKHDR_AUX_LO]
		xchg	bh,bl
		mov	_upk_aux_hi,ax
		mov	_upk_aux_lo,bx
		mov	ax,es:[di+UPKHDR_TYPE]
		xchg	ah,al
		mov	_upk_type,ax
		mov	si,ax
		and	si,UPK_TYPE_INDEX_MASK
; The table has 30 entries (0-29) and this test lets 30 through: type 30 reads the first word of
; _upk_tail_buf as its entry (byte-swapped below; negative = rejected).
		cmp	si,1Eh
		ja	short bad
		add	si,si
		mov	bx,[si+_upk_type_ok]
		xchg	bh,bl
		cmp	bx,0
		jl	short bad
		mov	si,ax
		and	si,UPK_TYPE_RESERVED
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
		mov	ax,es:[di+UPKHDR_CHECK]
		xchg	ah,al
		cmp	si,ax
		je	short done
bad:		stc	; carry set: a bad header
done:		pop	ax	; the six words pushed at the entry come back; pop and mov leave the carry as it is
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
