; /* target: S0CEC */
; /* opts: /ml */
; Bit-plane and sound routines: the whole far code segment at paragraph 0CECh.
; Code is decoded in the entries A93B8 calls far; the rest (tables, mostly in
; _sub_1DFA1) is still bytes. DGROUP segment fixups are 'dw DGROUP' or mov reg,DGROUP.
		JUMPS
_DATA		segment word public 'DATA'
_DATA		ends
DGROUP		group	_DATA

S0CEC_TEXT	segment para public 'CODE'
		assume	cs:S0CEC_TEXT, ds:DGROUP

_DATA		segment
		extrn	_g_541D:word
		extrn	_g_5415:word
		extrn	_g_56DE:dword
		extrn	_g_56E0:word
		extrn	_g_56E2:word
		extrn	_g_56E4:word
		extrn	_g_56E6:word
		extrn	_g_56E8:word
		extrn	_g_56EE:word
		extrn	_g_6809:dword
		extrn	_g_680B:word
		extrn	_g_680D:word
		extrn	_g_680F:word
		extrn	_g_6811:word
		extrn	_g_6813:word
		extrn	_g_6815:word
		extrn	_g_6817:word
		extrn	_g_6819:word
		extrn	_g_681B:word
		extrn	_g_681D:word
		extrn	_g_681F:word
		extrn	_g_6821:word
		extrn	_g_6823:word
		extrn	_g_6825:word
		extrn	_g_6827:word
		extrn	_g_682D:word
		extrn	_g_682F:word
		extrn	_g_6831:word
		extrn	_g_6833:word
		extrn	_g_6835:word
		extrn	_g_6837:word
		extrn	_g_683A:word
		extrn	_g_683B:word
		extrn	_g_683C:word
_DATA		ends

		public	_sub_1FBAD
		public	_sub_1FBD5
		public	_sub_1FC03
		public	_sub_1FC2D
		public	_sub_1FC68
		public	_sub_1FC92
		public	_sub_1FCAD
		public	_sub_1FFF7
		public	_sub_20077

_sub_1CEC0	label	far
		db	08Bh,04Eh,006h,0D1h,0E9h,0D1h,0E9h,083h,0C1h,001h,083h,0E1h,0FEh,08Bh,07Eh,004h
		db	0D1h,0EFh,0D1h,0EFh,083h,0E7h,0FEh,02Bh,0CFh,083h,0C1h,001h,0D1h,0E9h,08Bh,05Eh
		db	008h,083h,0E3h,0FEh,08Bh,056h,00Ah,02Bh,0D3h,0D1h,0EAh,0B8h,000h,0B8h,08Eh,0C0h
		db	0B0h,028h,0F6h,0E3h,08Bh,0D9h,0BEh,0E2h,056h,003h,0F7h,003h,0F8h,003h,0C0h,003h
		db	0F0h,08Bh,0C3h,003h,0C0h,0BDh,050h,000h,08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h
		db	081h,0C7h,000h,010h,003h,0F5h,08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h,081h,0EFh
		db	000h,010h,003h,0FDh,003h,0F5h,04Ah,075h,0DFh,0C3h
L006A:
		db	08Ch,0C0h,026h,08Bh,01Dh,086h,0FBh,0D1h,0CBh,0D1h,0CBh,0D1h,0CBh,0D1h,0CBh,003h
		db	0C3h,08Bh,0CBh,026h,08Bh,05Dh,002h,00Bh,0CBh,074h,024h,086h,0FBh,08Bh,0CBh,083h
		db	0E1h,00Fh,081h,0C1h,000h,008h,083h,0E3h,0F0h,0D1h,0EBh,0D1h,0EBh,0D1h,0EBh,0D1h
		db	0EBh,003h,0C3h,026h,089h,045h,002h,026h,089h,00Dh,083h,0C7h,004h,0EBh,0C1h,0C3h
		db	055h,08Bh,0ECh,057h,056h,055h,01Eh,006h,0C5h,076h,004h,0C4h,07Eh,008h,08Bh,044h
		db	0FCh,08Bh,05Ch,0FEh,0F7h,0E3h,0D1h,0E8h,0D1h,0E8h,08Bh,0C8h,051h,026h,08Ah,005h
		db	026h,08Ah,065h,002h,026h,08Ah,05Dh,004h,026h,08Ah,07Dh,006h,0B9h,008h,000h,033h
		db	0F6h,033h,0D2h,033h,0EDh,0D0h,0E7h,0D1h,0D5h,0D0h,0E3h,0D1h,0D5h,0D0h,0E4h,0D1h
		db	0D5h,0D0h,0E0h,0D1h,0D5h,081h,0C5h,0F9h,067h,0D1h,0E6h,0D1h,0E6h,0D1h,0E2h,0D1h
		db	0E2h,081h,0FDh,0F9h,067h,08Bh,06Eh,000h,074h,007h,083h,0E5h,003h,00Bh,0F5h,0EBh
		db	005h,083h,0E5h,003h,00Bh,0D5h,0E2h,0CBh,026h,08Ah,045h,001h,026h,08Ah,065h,003h
		db	026h,08Ah,05Dh,005h,026h,08Ah,07Dh,007h,026h,089h,035h,0F7h,0D2h,026h,089h,055h
		db	002h,0B9h,008h,000h,033h,0F6h,033h,0D2h,033h,0EDh,0D0h,0E7h,0D1h,0D5h,0D0h,0E3h
		db	0D1h,0D5h,0D0h,0E4h,0D1h,0D5h,0D0h,0E0h,0D1h,0D5h,081h,0C5h,0F9h,067h,0D1h,0E6h
		db	0D1h,0E6h,0D1h,0E2h,0D1h,0E2h,081h,0FDh,0F9h,067h,08Bh,06Eh,000h,074h,007h,083h
		db	0E5h,003h,00Bh,0F5h,0EBh,005h,083h,0E5h,003h,00Bh,0D5h,0E2h,0CBh,026h,089h,075h
		db	004h,0F7h,0D2h,026h,089h,055h,006h,083h,0C7h,008h,059h,049h,074h,003h,0E9h,04Bh
		db	0FFh,007h,01Fh,05Dh,05Eh,05Fh,05Dh,0C3h,055h,08Bh,0ECh,057h,056h,055h,01Eh,006h
		db	0C5h,076h,004h,0C4h,07Eh,008h,08Bh,0DEh,08Ah,044h,0FCh,08Ah,064h,0FEh,0F6h,0E4h
		db	0D1h,0E8h,0D1h,0E8h,003h,0F0h,08Bh,0C8h,051h,08Ah,027h,043h,0B9h,008h,000h,032h
		db	0C0h,0D0h,0E4h,073h,001h,0ACh,0AAh,0E2h,0F6h,059h,0E2h,0ECh,007h,01Fh,05Dh,05Eh
		db	05Fh,05Dh,0C3h,055h,08Bh,0ECh,057h,056h,055h,01Eh,006h,0C4h,07Eh,004h,0C5h,076h
		db	008h,08Bh,0DFh,026h,08Ah,045h,0FCh,026h,08Ah,065h,0FEh,0F6h,0E4h,0D1h,0E8h,0D1h
		db	0E8h,003h,0F8h,08Bh,0C8h,051h,053h,08Bh,004h,08Bh,05Ch,002h,08Bh,04Ch,004h,08Bh
		db	054h,006h,088h,04Ch,001h,088h,064h,002h,088h,06Ch,003h,088h,05Ch,004h,088h,054h
		db	005h,088h,07Ch,006h,05Bh,033h,0C0h,0B9h,008h,000h,0D0h,0E4h,0ACh,00Ah,0C0h,074h
		db	004h,0AAh,080h,0CCh,001h,0E2h,0F3h,026h,088h,027h,043h,059h,0E2h,0C7h,08Bh,076h
		db	004h,02Bh,0FEh,08Bh,0C7h,033h,0D2h,007h,01Fh,05Dh,05Eh,05Fh,05Dh,0C3h
L0228:
		db	08Bh,04Eh,006h,0D1h,0E9h,0D1h,0E9h,083h,0C1h,001h,083h,0E1h,0FEh,08Bh,07Eh,004h
		db	0D1h,0EFh,0D1h,0EFh,083h,0E7h,0FEh,089h,00Eh,015h,068h,02Bh,0CFh,089h,03Eh,00Dh
		db	068h,089h,00Eh,00Fh,068h,08Bh,07Eh,008h,089h,03Eh,011h,068h,08Bh,04Eh,00Ah,089h
		db	00Eh,017h,068h,02Bh,0CFh,089h,00Eh,013h,068h,0C3h
L0262:
		db	0C4h,05Eh,004h,00Bh,0DBh,074h,003h,0E8h,001h,000h,0CBh

_sub_1D12D	label	far
		mov	word ptr _g_6809,bx
		mov	si,es
		mov	word ptr _g_680B,si
		mov	ax,bx
		or	ax,si
		je	short L0280
		call	near ptr _sub_1D141
L0280:
		retn

_sub_1D141	label	far
		les	bx,dword ptr _g_6809
L0285:
		push	es
		les	di,es:[bx]
		mov	ax,es
		or	ax,di
		je	short L0295
		push	bx
		mov	si,56E2h
		jmp	short L029B
L0295:
		jmp	L0313
L0298:
		jmp	L030B
L029B:
		mov	al,es:[di+0Ah]
		test	al,80h
		je	L0298
		mov	ax,es:[di]
		sub	ax,es:[di+14h]
		mov	bx,ax
		and	bx,3
		add	bx,bx
		mov	byte ptr _g_683B,bl
		sar	ax,1
		sar	ax,1
		mov	word ptr _g_6821,ax
		mov	ax,es:[di+2]
		sub	ax,es:[di+16h]
		mov	word ptr _g_6823,ax
		mov	dx,word ptr _g_6817
		mov	ax,word ptr _g_6823
		cmp	dx,ax
		jle	short L0309
		mov	dx,word ptr _g_6815
		mov	ax,word ptr _g_6821
		cmp	dx,ax
		jle	short L0309
		mov	dx,ax
		mov	ax,es:[di+10h]
		add	dx,ax
		js	L0298
		mov	ax,word ptr _g_680D
		cmp	dx,ax
		jle	short L0309
		mov	ax,word ptr _g_6823
		mov	dx,ax
		mov	ax,es:[di+12h]
		add	dx,ax
		js	short L0309
		mov	ax,word ptr _g_6811
		cmp	dx,ax
		jle	short L0309
		push	bx
		push	di
		call	near ptr _sub_1D2E6
		pop	di
		pop	bx
L0309:
		jmp	L0298
L030B:
		pop	bx
		pop	es
		add	bx,4
		jmp	L0285
L0313:
		pop	es
		retn
		test	byte ptr es:[di+0Ah],80h
		jne	short L031F
L031C:
		jmp	L0395
L031F:
		mov	ax,word ptr _g_6821
		add	ax,es:[di+10h]
		js	L031C
		cmp	ax,word ptr _g_680D
		jle	L031C
		mov	ax,word ptr _g_6823
		add	ax,es:[di+12h]
		js	short L0395
		cmp	ax,word ptr _g_6811
		jle	short L0395
		cmp	ax,word ptr _g_6821
		jle	short L0395
		mov	ax,word ptr _g_6817
		cmp	ax,word ptr _g_6823
		jle	short L0395

_sub_1D20C	label	far
		mov	byte ptr _g_683C,0
		mov	word ptr _g_6819,0
		mov	ax,word ptr _g_680D
		sub	ax,word ptr _g_6821
		jns	short L0367
		neg	ax
		mov	word ptr _g_6819,ax
		xor	ax,ax
L0367:
		mov	word ptr _g_681F,ax
		and	ax,ax
		je	short L0373
		or	byte ptr _g_683C,2
L0373:
		mov	ax,word ptr _g_6815
		sub	ax,word ptr _g_6821
		js	short L0398
		sub	ax,es:[di+10h]
		js	short L0398
		or	byte ptr _g_683C,1
		mov	ax,word ptr _g_681F
		neg	ax
		add	ax,es:[di+10h]
		mov	word ptr _g_6835,ax
		jmp	short L03AA
L0395:
		xor	ax,ax
		retn
L0398:
		or	byte ptr _g_683C,1
		mov	ax,word ptr _g_681F
		neg	ax
		add	ax,word ptr _g_6815
		sub	ax,word ptr _g_6821
L03AA:
		mov	word ptr _g_6835,ax
		mov	word ptr _g_681B,0
		mov	ax,word ptr _g_6811
		sub	ax,word ptr _g_6823
		jns	short L03C3
		neg	ax
		mov	word ptr _g_681B,ax
		xor	ax,ax
L03C3:
		mov	word ptr _g_681D,ax
		mov	ax,word ptr _g_6817
		sub	ax,word ptr _g_6823
		js	short L03E0
		sub	ax,es:[di+12h]
		js	short L03E0
		mov	ax,word ptr _g_681D
		neg	ax
		add	ax,es:[di+12h]
		jmp	short L03ED
L03E0:
		mov	ax,word ptr _g_681D
		neg	ax
		add	ax,word ptr _g_6817
		sub	ax,word ptr _g_6823
L03ED:
		mov	word ptr _g_6837,ax
		mov	ax,word ptr _g_681B
		add	ax,word ptr _g_6811
		db	085h,0C0h	; test ax,ax
		je	short L03FF
		mov	bl,50h
		mul	bl
L03FF:
		add	ax,si
		add	ax,word ptr _g_6819
		add	ax,word ptr _g_680D
		mov	word ptr _g_56E8,ax
		cmp	word ptr _g_6835,0FFFFh
		je	short L0423
		js	short L0423
		test	word ptr _g_6837,0FFFFh
		je	short L0423
		js	short L0423
		or	ax,1
		retn
L0423:
		jmp	L0395

_sub_1D2E6	label	far
		db	0E8h,023h,0FFh,0A1h,01Dh,068h,085h,0C0h,074h,006h,026h,08Ah,05Dh,010h,0F6h,0E3h
		db	003h,006h,01Fh,068h,0A3h,0E6h,056h,0A1h,037h,068h,0A3h,037h,068h,0A1h,035h,068h
		db	026h,08Bh,055h,010h,089h,016h,031h,068h,0B9h,050h,000h,089h,00Eh,033h,068h,0A3h
		db	035h,068h,0C4h,07Dh,00Ch,08Ch,0C0h,0A3h,027h,068h,02Bh,045h,008h,003h,006h,0ECh
		db	056h,0A3h,02Bh,068h,003h,03Eh,0E6h,056h,089h,03Eh,025h,068h,089h,03Eh,029h,068h
		db	08Bh,036h,0E8h,056h,089h,036h,02Dh,068h,08Ch,0D8h,0A3h,02Fh,068h,0BEh,025h,068h
		db	006h,057h,0E8h,003h,000h,05Fh,007h,0C3h
L048E:
		db	08Bh,044h,012h,048h,02Eh,0A3h,013h,032h,08Ah,044h,017h,02Eh,0A2h,015h,032h,08Bh
		db	05Ch,00Ch,08Bh,044h,010h,02Bh,0D8h,02Eh,089h,01Eh,011h,032h,08Bh,05Ch,00Eh,02Bh
		db	0D8h,02Eh,089h,01Eh,00Fh,032h,0A9h,001h,000h,0BBh,022h,005h,075h,003h,0BBh,03Eh
		db	005h,02Eh,089h,01Eh,01Eh,005h,0A9h,001h,000h,0BBh,0BAh,008h,075h,003h,0BBh,0D6h
		db	008h,02Eh,089h,01Eh,0B6h,008h,093h,083h,0E3h,0FEh,02Eh,08Bh,087h,017h,032h,02Eh
		db	0A3h,03Fh,005h,02Eh,08Bh,087h,04Fh,032h,02Eh,0A3h,0D7h,008h,02Eh,0FFh,036h,013h
		db	032h,01Eh,056h,0C4h,06Ch,004h,08Ah,05Ch,016h,08Ah,0CBh,032h,0FFh,02Eh,08Bh,0BFh
		db	087h,032h,0C5h,074h,008h,08Bh,0D7h,0F7h,0D2h,02Eh,0A0h,015h,032h,0A8h,002h,074h
		db	00Eh,026h,08Ah,056h,0FFh,0B6h,0FFh,0D3h,0CAh,0F7h,0D7h,023h,0D7h,0F7h,0D7h,0B8h
		db	000h,000h,0FFh,0E0h,026h,08Ah,066h,000h,0B0h,0FFh,0D3h,0C8h,08Bh,0D8h,023h,0C7h
		db	00Bh,0C2h,020h,024h,046h,045h,0F7h,0D7h,086h,0FBh,023h,0DFh,08Bh,0D3h,0F7h,0D7h
		db	0B8h,000h,000h,0FFh,0E0h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,021h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,02Eh
		db	0A0h,015h,032h,024h,001h,075h,004h,00Bh,0D7h,020h,034h,02Eh,0FFh,00Eh,013h,032h
		db	078h,00Dh,02Eh,003h,02Eh,011h,032h,02Eh,003h,036h,00Fh,032h,0E9h,076h,0FCh,05Eh
		db	01Fh,02Eh,08Fh,006h,013h,032h,08Ah,04Ch,016h,0C4h,02Ch,0C5h,074h,008h,0BAh,000h
		db	000h,02Eh,0A0h,015h,032h,0A8h,002h,074h,00Eh,026h,08Ah,056h,0FFh,032h,0F6h,0D3h
		db	0CAh,0F7h,0D7h,023h,0D7h,0F7h,0D7h,0B8h,000h,000h,0FFh,0E0h,026h,08Ah,066h,000h
		db	032h,0C0h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,008h,024h,046h,045h,0F7h,0D7h
		db	086h,0FBh,023h,0DFh,08Bh,0D3h,0F7h,0D7h,0B8h,000h,000h,0FFh,0E0h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh
		db	0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h
		db	0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h
		db	0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh
		db	0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh
		db	0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h
		db	0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h
		db	0C4h,009h,004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h
		db	08Bh,046h,000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h
		db	004h,046h,046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h
		db	000h,086h,0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h
		db	046h,045h,045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h
		db	0C4h,0D3h,0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h
		db	045h,0F7h,0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,026h,08Bh,046h,000h,086h,0C4h,0D3h
		db	0C8h,08Bh,0D8h,023h,0C7h,00Bh,0C2h,086h,0C4h,009h,004h,046h,046h,045h,045h,0F7h
		db	0D7h,023h,0DFh,08Bh,0D3h,0F7h,0D7h,02Eh,0A0h,015h,032h,024h,001h,075h,002h,008h
		db	034h,02Eh,0FFh,00Eh,013h,032h,078h,00Dh,02Eh,003h,02Eh,011h,032h,02Eh,003h,036h
		db	00Fh,032h,0E9h,079h,0FCh,0C3h
L0C24:
		db	050h,0B8h,003h,000h,0CDh,010h,058h,08Ah,0D0h,0B4h,002h,0CDh,021h,0CDh,020h
L0C33:
		db	0C3h
L0C34:
		db	08Ch,0C0h,026h,08Bh,01Dh,086h,0FBh,0D1h,0CBh,0D1h,0CBh,0D1h,0CBh,0D1h,0CBh,003h
		db	0C3h,08Bh,0CBh,026h,08Bh,05Dh,002h,00Bh,0CBh,074h,027h,086h,0FBh,08Bh,0CBh,083h
		db	0E1h,00Fh,081h,0C1h,000h,008h,083h,0E3h,0F0h,0D1h,0EBh,0D1h,0EBh,0D1h,0EBh,0D1h
		db	0EBh,003h,0C3h,026h,089h,045h,002h,026h,089h,00Dh,0E8h,006h,000h,083h,0C7h,004h
		db	0EBh,0BEh,0C3h

_sub_1DB37	label	far
		push	ds
		push	di
		push	si
		push	ax
		push	cx
		mov	ax,word ptr _g_541D
		db	02Eh,0A3h,0EDh,00Dh	; mov cs:[0DEDh],ax
		lds	di,es:[di]
		mov	cx,[di-2]
		xchg	ch,cl
		mov	[di-2],cx
		and	cx,cx
		js	short L0C96
		je	short L0C96
		jmp	short L0C99
L0C96:
		jmp	L0DE7
L0C99:
		mov	ax,[di-4]
		xchg	ah,al
		mov	[di-4],ax
		mov	ax,[di-6]
		xchg	ah,al
		mov	[di-6],ax
		mov	ax,[di-8]
		xchg	ah,al
		mov	[di-8],ax
		mov	ax,[di-0Ch]
		xchg	ah,al
		mov	[di-0Ch],ax
		mov	ax,[di-0Ah]
		xchg	al,ah
		mov	[di-0Ah],ax
		and	al,0C0h
		jne	L0C96
		mov	si,di
		db	02Eh,0A1h,0EDh,00Dh	; mov ax,cs:[0DEDh]
		cmp	ax,0
		jne	L0DAC
L0CD3:
		mov	ax,[di-4]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	L0C96
		je	L0C96
L0CE2:
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		mov	ax,[si]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si],bx
		mov	ax,[si+4]
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		shl	al,1
		rcl	bx,1
		shl	ah,1
		rcl	bx,1
		xchg	bh,bl
		mov	[si+4],bx
		xor	ax,ax
		mov	[si+2],ax
		mov	[si+6],ax
		add	si,8
		dec	dx
		jne	short L0DA6
		db	0E2h,005h	; loop 0DA9h
		jmp	short L0DE7
L0DA6:
		jmp	L0CE2
L0DA9:
		jmp	L0CD3
L0DAC:
		mov	ax,[di-4]
		shr	ax,1
		shr	ax,1
		mov	dx,ax
		and	dx,dx
		js	short L0DE7
		je	short L0DE7
L0DBB:
		mov	al,[si+2]
		mov	ah,[si+1]
		mov	[si+1],al
		mov	al,[si+4]
		mov	[si+4],ah
		mov	[si+2],al
		mov	al,[si+6]
		mov	ah,[si+3]
		mov	[si+3],al
		mov	al,[si+5]
		mov	[si+5],ah
		mov	[si+6],al
		add	si,8
		dec	dx
		jne	L0DBB
		loop	L0DAC
L0DE7:
		pop	cx
		pop	ax
		pop	si
		pop	di
		pop	ds
		retn
		add	[bx+si],al
L0DEF:
		mov	ax,[bp+4]
		shr	ax,1
		shr	ax,1
		shr	ax,1
		and	ax,0FFFEh
		mov	word ptr _g_680D,ax
		mov	dx,[bp+8]
		inc	dx
		shr	dx,1
		shr	dx,1
		shr	dx,1
		and	dx,-2
		mov	word ptr _g_680F,dx
		sub	dx,ax
		mov	word ptr _g_6815,dx
		mov	ax,[bp+6]
		mov	word ptr _g_6811,ax
		mov	dx,[bp+0Ah]
		mov	word ptr _g_6813,dx
		sub	dx,ax
		mov	word ptr _g_6817,dx
		retn
L0E29:
		les	bx,[bp+4]
		or	bx,bx
		je	short L0E33
		call	near ptr _sub_1DCF4
L0E33:
		retn

_sub_1DCF4	label	far
		mov	word ptr _g_6809,bx
		mov	si,es
		mov	word ptr _g_680B,si
		mov	ax,bx
		or	ax,si
		je	short L0E47
		call	near ptr _sub_1DD08
L0E47:
		retn

_sub_1DD08	label	far
		db	0C4h,01Eh,009h,068h,006h,026h,0C4h,03Fh,08Ch,0C0h,00Bh,0C7h,074h,003h,053h,0EBh
		db	006h,0E9h,0A3h,000h,0E9h,098h,000h,026h,08Ah,045h,00Ah,0A8h,080h,074h,0F5h,026h
		db	08Bh,005h,026h,0F6h,045h,00Ah,020h,074h,010h,026h,08Bh,05Dh,010h,0D1h,0E3h,0D1h
		db	0E3h,02Bh,0C3h,026h,003h,045h,014h,0EBh,004h,026h,02Bh,045h,014h,026h,0F6h,045h
		db	00Ah,001h,074h,006h,005h,004h,000h,025h,0F8h,0FFh,08Bh,0D8h,083h,0E3h,007h,02Eh
		db	088h,01Eh,016h,032h,0D1h,0F8h,0D1h,0F8h,0D1h,0F8h,0A3h,021h,068h,026h,08Bh,045h
		db	002h,026h,02Bh,045h,016h,0A3h,023h,068h,08Bh,016h,013h,068h,0A1h,023h,068h,03Bh
		db	0D0h,07Eh,0A1h,08Bh,016h,00Fh,068h,0A1h,021h,068h,03Bh,0D0h,07Eh,096h,08Bh,0D0h
		db	026h,08Bh,045h,010h,0D1h,0E8h,003h,0D0h,078h,08Ah,0A1h,00Dh,068h,03Bh,0D0h,07Ch
		db	083h,0A1h,023h,068h,08Bh,0D0h,026h,08Bh,045h,012h,003h,0D0h,078h,011h,0A1h,011h
		db	068h,03Bh,0D0h,07Ch,00Ah,053h,057h,0E8h,04Bh,001h,05Fh,05Bh,0E9h,065h,0FFh,05Bh
		db	007h,083h,0C3h,004h,0E9h,04Dh,0FFh,007h,0C3h,026h,0F6h,045h,00Ah,080h,075h,003h
		db	0E9h,093h,000h,026h,08Bh,045h,010h,0D1h,0E8h,003h,006h,021h,068h,078h,0F1h,03Bh
		db	006h,00Dh,068h,07Eh,0EBh,026h,08Bh,045h,012h,03Dh,064h,000h,07Dh,0E2h,003h,006h
		db	023h,068h,078h,072h,090h,090h,090h,03Bh,006h,011h,068h,07Eh,069h,090h,090h,090h
		db	0A1h,00Fh,068h,03Bh,006h,021h,068h,07Eh,05Dh,0A1h,011h,068h,003h,006h,013h,068h
		db	078h,054h,03Bh,006h,023h,068h,07Eh,04Eh

_sub_1DE10	label	far
		mov	byte ptr _g_683C,0
		mov	word ptr _g_6819,0
		mov	ax,word ptr _g_680D
		sub	ax,word ptr _g_6821
		jns	short L0F6B
		neg	ax
		mov	word ptr _g_6819,ax
		xor	ax,ax
L0F6B:
		mov	word ptr _g_681F,ax
		and	ax,ax
		je	short L0F77
		or	byte ptr _g_683C,2
L0F77:
		mov	ax,word ptr _g_680F
		sub	ax,word ptr _g_6821
		js	short L0FA1
		mov	bx,es:[di+10h]
		shr	bx,1
		inc	bx
		sub	ax,bx
		js	short L0FA1
		mov	ax,es:[di+10h]
		shr	ax,1
		sub	ax,word ptr _g_681F
		jns	short L0F99
		xor	ax,ax
L0F99:
		mov	word ptr _g_6835,ax
		jmp	short L0FB3
L0F9E:
		xor	ax,ax
		retn
L0FA1:
		mov	ax,word ptr _g_681F
		neg	ax
		add	ax,word ptr _g_680F
		sub	ax,word ptr _g_6821
		or	byte ptr _g_683C,1
L0FB3:
		mov	word ptr _g_6835,ax
		mov	word ptr _g_681B,0
		mov	ax,word ptr _g_6811
		sub	ax,word ptr _g_6823
		jns	short L0FCC
		neg	ax
		mov	word ptr _g_681B,ax
		xor	ax,ax
L0FCC:
		mov	word ptr _g_681D,ax
		mov	ax,word ptr _g_6811
		add	ax,word ptr _g_6817
		sub	ax,word ptr _g_6823
		js	short L0FED
		sub	ax,es:[di+12h]
		js	short L0FED
		mov	ax,word ptr _g_681D
		neg	ax
		add	ax,es:[di+12h]
		jmp	short L0FFE
L0FED:
		mov	ax,word ptr _g_681D
		neg	ax
		add	ax,word ptr _g_6811
		add	ax,word ptr _g_6817
		sub	ax,word ptr _g_6823
L0FFE:
		mov	word ptr _g_6837,ax
		mov	ax,word ptr _g_681B
		add	ax,word ptr _g_6811
		db	085h,0C0h	; test ax,ax
		je	short L1010
		mov	bl,28h
		mul	bl
L1010:
		add	ax,word ptr _g_56E2
		add	ax,word ptr _g_6819
		add	ax,word ptr _g_680D
		mov	word ptr _g_56E8,ax
		mov	ax,word ptr _g_6835
		and	ax,ax
		je	short L103A
		js	short L103A
		mov	ax,word ptr _g_6837
		and	ax,ax
		je	short L103A
		js	short L103A
		cmp	ax,64h
		jge	short L103A
		or	ax,1
		retn
L103A:
		jmp	L0F9E

_sub_1DEFD	label	far
		call	near ptr _sub_1DE10
		mov	ax,word ptr _g_681D
		db	085h,0C0h	; test ax,ax
		je	short L104F
		mov	bl,es:[di+10h]
		add	bl,bl
		mul	bl
L104F:
		add	ax,word ptr _g_681F
		add	ax,word ptr _g_681F
		add	ax,word ptr _g_681F
		add	ax,word ptr _g_681F
		mov	word ptr _g_56E6,ax
		mov	ax,word ptr _g_6835
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,28h
		sub	cl,al
		xor	ch,ch
		mov	dh,ch
		mov	byte ptr _g_683A,0
		jmp	short L10A6
		mov	ax,word ptr _g_681D
		db	085h,0C0h	; test ax,ax
		je	short L1087
		mov	bl,es:[di+10h]
		mul	bl
L1087:
		add	ax,word ptr _g_681F
		add	ax,word ptr _g_681F
		mov	word ptr _g_56E6,ax
		mov	ax,word ptr _g_6835
		mov	dx,es:[di+10h]
		shr	dx,1
		mov	cl,28h
		sub	cl,al
		xor	ch,ch
		mov	byte ptr _g_683A,1
L10A6:
		push	es
		push	di
		db	02Eh,0A0h,016h,032h	; mov al,cs:[3216h]
		mov	byte ptr _g_683B,al
		les	bp,es:[di+0Ch]
		add	bp,word ptr _g_56E6
		mov	word ptr _g_6825,bp
		mov	ax,es
		mov	word ptr _g_6827,ax
		mov	si,word ptr _g_56E8
		mov	word ptr _g_682D,si
		mov	ax,word ptr _g_56E4
		mov	word ptr _g_682F,ax
		mov	word ptr _g_6833,28h
		mov	word ptr _g_6831,dx
		mov	si,6825h
		call	near ptr _sub_1DFA1
		pop	di
		pop	es
		retn

_sub_1DFA1	label	far
		db	01Eh,08Ah,044h,017h,02Eh,0A2h,015h,032h,08Ah,044h,016h,02Eh,0A2h,016h,032h,08Bh
		db	044h,012h,048h,02Eh,0A3h,013h,032h,079h,003h,0E9h,03Ch,010h,08Bh,05Ch,010h,08Bh
		db	044h,00Eh,02Bh,0C3h,02Eh,0A3h,00Fh,032h,08Bh,04Ch,00Ch,02Bh,0CBh,08Ah,044h,015h
		db	052h,050h,0BAh,0CEh,003h,0B0h,005h,0EEh,0EBh,000h,0EBh,000h,042h,0B0h,000h,0EEh
		db	058h,05Ah,052h,050h,0BAh,0CEh,003h,0B0h,003h,0EEh,0EBh,000h,0EBh,000h,042h,0B0h
		db	000h,0EEh,058h,05Ah,052h,050h,0BAh,0C4h,003h,0B0h,002h,0EEh,0EBh,000h,0EBh,000h
		db	042h,0B0h,00Fh,0EEh,058h,05Ah,003h,0DBh,032h,0E4h,003h,0C0h,08Bh,0D0h,003h,0C0h
		db	003h,0C2h,0BDh,08Fh,032h,003h,0E8h,02Eh,08Bh,056h,004h,02Eh,08Bh,07Eh,000h,02Eh
		db	08Bh,001h,02Eh,0A3h,0E2h,025h,02Eh,08Bh,046h,002h,050h,053h,02Eh,0A0h,00Eh,032h
		db	0BBh,0DAh,011h,024h,040h,074h,003h,0BBh,0E2h,011h,02Eh,08Bh,007h,02Eh,0A3h,0D5h
		db	011h,02Eh,08Ah,047h,002h,02Eh,0A2h,0D7h,011h,02Eh,08Ah,047h,004h,02Eh,0A2h,0D8h
		db	011h,02Eh,08Ah,047h,006h,02Eh,0A2h,0D9h,011h,05Bh,058h,0C4h,02Ch,0C5h,074h,008h
		db	02Eh,08Ah,01Eh,016h,032h,032h,0FFh,003h,0DBh,02Eh,08Bh,0BFh,025h,033h,083h,0FAh
		db	004h,074h,016h,083h,0FAh,002h,074h,013h,083h,0FAh,001h,074h,00Ah,083h,0FAh,003h
		db	074h,005h,0B4h,001h,0E9h,05Ch,0FAh,0EBh,0F9h,003h,0C9h,003h,0C9h,02Eh,089h,00Eh
		db	011h,032h,0FFh,0E0h,000h,000h,000h,000h,000h,002h,001h,002h,000h,004h,000h,008h
		db	000h,002h,001h,002h,000h,008h,000h,004h,000h,026h,08Bh,046h,000h,026h,08Bh,056h
		db	002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h
		db	052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h
		db	08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh
		db	088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh
		db	086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h
		db	083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h
		db	023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh
		db	003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah
		db	024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h
		db	00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h
		db	0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h
		db	0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h
		db	0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h
		db	0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h
		db	088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch
		db	02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h
		db	023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h
		db	004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h
		db	023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h
		db	008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h
		db	01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh
		db	0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h
		db	0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h
		db	051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h
		db	0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h
		db	0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch
		db	02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h
		db	0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh
		db	023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h
		db	02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h
		db	00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh
		db	0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh
		db	0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h
		db	011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h
		db	0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh
		db	08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh
		db	0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh
		db	0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h
		db	0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h
		db	0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh
		db	0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah
		db	00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h
		db	00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h
		db	003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h
		db	011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh
		db	088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h
		db	0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh
		db	016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh
		db	0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h
		db	02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h
		db	0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h
		db	02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h
		db	026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h
		db	032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh
		db	08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh
		db	0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh
		db	088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch
		db	046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h
		db	08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h
		db	0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh
		db	0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h
		db	0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h
		db	03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h
		db	059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh
		db	046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h
		db	0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h
		db	00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h
		db	011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch
		db	02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h
		db	05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h
		db	000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h
		db	0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh
		db	0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h
		db	0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh
		db	0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh
		db	0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h
		db	026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h
		db	0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h
		db	00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh
		db	08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h
		db	0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h
		db	0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h
		db	08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh
		db	059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah
		db	0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah
		db	0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h
		db	011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h
		db	086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh
		db	056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h
		db	050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h
		db	0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h
		db	042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h
		db	0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h
		db	0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h
		db	002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h
		db	052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h
		db	08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh
		db	088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh
		db	086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h
		db	083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h
		db	023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh
		db	003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah
		db	024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h
		db	00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h
		db	0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h
		db	0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h
		db	0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h
		db	0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h
		db	088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch
		db	02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h
		db	023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h
		db	004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h
		db	023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h
		db	008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h
		db	01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh
		db	0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h
		db	0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h
		db	051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h
		db	0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h
		db	0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch
		db	02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h
		db	0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh
		db	023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h
		db	02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h
		db	00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh
		db	0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh
		db	0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h
		db	011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h
		db	0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh
		db	08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh
		db	0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh
		db	0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h
		db	0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h
		db	0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh
		db	0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah
		db	00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h
		db	00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h
		db	003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h
		db	011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh
		db	088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h
		db	0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh
		db	016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh
		db	0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h
		db	02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h
		db	0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h
		db	02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h
		db	026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h
		db	032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh
		db	08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh
		db	0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh
		db	088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch
		db	046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h
		db	08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h
		db	0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh
		db	0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h
		db	0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h
		db	03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h
		db	059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh
		db	046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h
		db	0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h
		db	00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h
		db	011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch
		db	02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h
		db	05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h
		db	000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h
		db	0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh
		db	0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h
		db	0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh
		db	0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh
		db	0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h
		db	026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h
		db	0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h
		db	00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh
		db	08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h
		db	0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h
		db	0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h
		db	08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh
		db	059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah
		db	0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah
		db	0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h
		db	011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h
		db	086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh
		db	056h,002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h
		db	050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h
		db	0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h
		db	042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h
		db	0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h
		db	0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h
		db	002h,083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h
		db	052h,023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h
		db	08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh
		db	088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh
		db	086h,0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h
		db	083h,0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h
		db	023h,0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh
		db	003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah
		db	024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h
		db	00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h
		db	0E9h,023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h
		db	0C5h,004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h
		db	0C7h,023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h
		db	0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h
		db	088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch
		db	02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h
		db	023h,0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h
		db	004h,051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h
		db	023h,0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h
		db	008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h
		db	01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh
		db	0A0h,0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h
		db	0DFh,023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h
		db	051h,02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h
		db	0D7h,00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h
		db	0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch
		db	02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h
		db	0D9h,011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh
		db	023h,0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h
		db	02Eh,08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h
		db	00Bh,0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh
		db	0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh
		db	0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h
		db	011h,0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h
		db	0CFh,0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh
		db	08Ah,00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh
		db	0D8h,00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh
		db	0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h
		db	0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h
		db	0EEh,088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh
		db	0F7h,0D7h,026h,08Bh,046h,000h,026h,08Bh,056h,002h,083h,0C5h,004h,051h,02Eh,08Ah
		db	00Eh,016h,032h,0D3h,0C8h,0D3h,0CAh,059h,050h,052h,023h,0C7h,023h,0D7h,00Bh,0D8h
		db	00Bh,0CAh,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h
		db	003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h,08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h
		db	011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh,088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh
		db	088h,02Ch,046h,059h,05Bh,0F7h,0D7h,086h,0FBh,086h,0E9h,023h,0DFh,023h,0CFh,0F7h
		db	0D7h,02Eh,0A0h,015h,032h,024h,001h,075h,030h,08Bh,0C3h,00Bh,0C1h,00Ah,0E0h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,02Eh,0A1h,0D5h,011h,0EFh,08Ah,0C4h,042h
		db	08Ah,024h,088h,01Ch,02Eh,0A0h,0D7h,011h,0EEh,088h,03Ch,02Eh,0A0h,0D8h,011h,0EEh
		db	088h,00Ch,02Eh,0A0h,0D9h,011h,0EEh,088h,02Ch,02Eh,0FFh,00Eh,013h,032h,078h,038h
		db	02Eh,003h,02Eh,011h,032h,02Eh,003h,036h,00Fh,032h,033h,0DBh,033h,0C9h,02Eh,0A0h
		db	015h,032h,024h,002h,074h,01Fh,026h,08Bh,05Eh,0FCh,026h,08Bh,046h,0FEh,02Eh,08Ah
		db	00Eh,016h,032h,0D3h,0CBh,0D3h,0C8h,08Bh,0C8h,0F7h,0D7h,086h,0FBh,086h,0E9h,023h
		db	0DFh,023h,0CFh,0F7h,0D7h,0E9h,0A8h,004h,0BAh,0CEh,003h,0B8h,008h,0FFh,0EFh,01Fh
		db	0C3h,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h
		db	0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h
		db	008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h
		db	08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h
		db	003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h
		db	003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h
		db	0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh
		db	042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h
		db	046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh
		db	003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch
		db	0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h
		db	000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh
		db	0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch
		db	0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h
		db	083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h
		db	0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h
		db	000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h
		db	01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh
		db	046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh
		db	0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h
		db	03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah
		db	0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h
		db	004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h
		db	004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h
		db	0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h
		db	088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h
		db	08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h
		db	0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh
		db	088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h
		db	00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h
		db	002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh
		db	0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h
		db	052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah
		db	024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah
		db	026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h
		db	008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h
		db	0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh
		db	0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h
		db	0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h
		db	0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h
		db	002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h
		db	08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h
		db	05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h
		db	0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h
		db	008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h
		db	08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h
		db	003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h
		db	003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h
		db	0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh
		db	042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h
		db	046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh
		db	003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch
		db	0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h
		db	000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh
		db	0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch
		db	0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h
		db	083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h
		db	0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h
		db	000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh
		db	0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h
		db	01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh
		db	046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh
		db	0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h
		db	03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah
		db	0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h
		db	004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h
		db	004h,000h,046h,05Ah,026h,08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h
		db	0BAh,0CEh,003h,0B0h,008h,0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h
		db	088h,01Ch,0B0h,008h,0EEh,088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,026h
		db	08Bh,046h,000h,08Bh,0D8h,00Ah,0E0h,083h,0C5h,002h,052h,0BAh,0CEh,003h,0B0h,008h
		db	0EFh,0BAh,0C4h,003h,0B8h,002h,004h,0EFh,042h,08Ah,024h,088h,01Ch,0B0h,008h,0EEh
		db	088h,03Ch,0B0h,003h,0EEh,0C6h,004h,000h,046h,05Ah,02Eh,0FFh,00Eh,013h,032h,078h
		db	00Ch,02Eh,003h,02Eh,011h,032h,02Eh,003h,036h,00Fh,032h,0EBh,003h,0E9h,058h,0FBh
		db	0B8h,000h,000h,0FFh,0E0h
L25E6:
		db	08Bh,04Eh,006h,0D1h,0E9h,083h,0C1h,001h,083h,0E1h,0FEh,08Bh,07Eh,004h,0D1h,0EFh
		db	083h,0E7h,0FEh,02Bh,0CFh,083h,0C1h,001h,0D1h,0E9h,08Bh,05Eh,008h,083h,0E3h,0FCh
		db	08Bh,056h,00Ah,02Bh,0D3h,0D1h,0EAh,0D1h,0EAh,0B8h,000h,0B8h,08Eh,0C0h,0B0h,028h
		db	0F6h,0E3h,08Bh,0D9h,0BEh,0E2h,056h,003h,0F7h,003h,0F8h,003h,0C0h,003h,0F0h,08Bh
		db	0C3h,003h,0C0h,0BDh,0A0h,000h,08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h,081h,0C7h
		db	000h,020h,003h,0F5h,08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h,081h,0C7h,000h,020h
		db	003h,0F5h,08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h,081h,0C7h,000h,020h,003h,0F5h
		db	08Bh,0CBh,0F3h,0A5h,02Bh,0F0h,02Bh,0F8h,081h,0EFh,000h,060h,003h,0FDh,003h,0F5h
		db	04Ah,075h,0C3h,0C3h,01Eh,057h,056h,050h,053h,051h,052h,026h,0C5h,03Dh,08Bh,04Dh
		db	0DCh,086h,0E9h,023h,0C9h,078h,006h,074h,004h,08Bh,0F7h,0EBh,003h,0E9h,068h,001h
		db	08Bh,045h,0DEh,086h,0E0h,0D1h,0E8h,0D1h,0E8h,08Bh,0D0h,023h,0D2h,078h,0EEh,074h
		db	0ECh,08Bh,045h,0EAh,086h,0E0h,03Dh,003h,000h,074h,003h,0E9h,04Ch,001h,051h,052h
		db	057h,08Bh,004h,08Bh,05Ch,002h,08Bh,04Ch,004h,08Bh,054h,006h,086h,0C4h,086h,0DFh
		db	086h,0CDh,086h,0D6h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h
		db	0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h
		db	0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h
		db	0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h
		db	0D1h,0D0h,0D1h,0D7h,097h,086h,0C4h,089h,004h,097h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h
		db	0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h
		db	0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h
		db	0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h
		db	0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,097h,086h,0C4h,089h,044h,002h
		db	097h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h
		db	0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h
		db	0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h
		db	0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h,0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h
		db	0D7h,097h,086h,0C4h,089h,044h,004h,097h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h
		db	0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h
		db	0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h
		db	0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,0D1h,0D2h,0D1h,0D7h,0D1h,0D1h,0D1h,0D7h
		db	0D1h,0D3h,0D1h,0D7h,0D1h,0D0h,0D1h,0D7h,097h,086h,0C4h,089h,044h,006h,097h,05Fh
		db	05Ah,059h,083h,0C6h,008h,04Ah,075h,00Dh,0E2h,008h,05Ah,059h,05Bh,058h,05Eh,05Fh
		db	01Fh,0C3h,0E9h,09Bh,0FEh,0E9h,0B6h,0FEh,0EBh,0F0h,0EBh,0EEh
L27F2:
		db	0C4h,07Eh,004h,08Ch,0C0h,026h,08Bh,01Dh,083h,0FBh,0FFh,074h,038h,086h,0FBh,0D1h
		db	0CBh,0D1h,0CBh,0D1h,0CBh,0D1h,0CBh,003h,0C3h,08Bh,0CBh,026h,08Bh,05Dh,002h,00Bh
		db	0CBh,074h,027h,086h,0FBh,08Bh,0CBh,083h,0E1h,00Fh,081h,0C1h,000h,008h,083h,0E3h
		db	0F0h,0D1h,0EBh,0D1h,0EBh,0D1h,0EBh,0D1h,0EBh,003h,0C3h,026h,089h,045h,002h,026h
		db	089h,00Dh,0E8h,033h,0FEh,083h,0C7h,004h,0EBh,0B9h,0C3h
L283D:
		db	08Bh,04Eh,006h,0D1h,0E9h,083h,0C1h,001h,083h,0E1h,0FEh,08Bh,07Eh,004h,0D1h,0EFh
		db	083h,0E7h,0FEh,02Bh,0CFh,089h,03Eh,00Dh,068h,089h,00Eh,00Fh,068h,08Bh,07Eh,008h
		db	089h,03Eh,011h,068h,08Bh,04Eh,00Ah,02Bh,0CFh,089h,00Eh,013h,068h,0C3h
L286B:
		db	0C4h,05Eh,004h,00Bh,0DBh,074h,003h,0E8h,001h,000h,0C3h,089h,01Eh,009h,068h,08Ch
		db	0C6h,089h,036h,00Bh,068h,08Bh,0C3h,00Bh,0C6h,074h,003h,0E8h,001h,000h,0C3h,0C4h
		db	01Eh,009h,068h,006h,026h,0C4h,03Fh,08Ch,0C0h,00Bh,0C7h,074h,003h,053h,0EBh,006h
		db	0E9h,08Fh,000h,0E9h,084h,000h,026h,08Ah,045h,00Ah,0A8h,080h,074h,0F5h,026h,08Bh
		db	005h,026h,02Bh,045h,014h,08Bh,0D8h,080h,0E3h,001h,002h,0DBh,002h,0DBh,02Eh,088h
		db	01Eh,016h,032h,0D1h,0F8h,0A3h,021h,068h,026h,08Bh,045h,002h,026h,02Bh,045h,016h
		db	0A3h,023h,068h,026h,08Bh,045h,010h,0D1h,0E8h,074h,0C8h,026h,08Bh,045h,012h,023h
		db	0C0h,074h,0C0h,08Bh,016h,017h,068h,0A1h,023h,068h,03Bh,0D0h,07Eh,0B5h,08Bh,016h
		db	015h,068h,0A1h,021h,068h,03Bh,0D0h,07Eh,0AAh,08Bh,0D0h,026h,08Bh,045h,010h,0D1h
		db	0E8h,003h,0D0h,078h,09Eh,0A1h,00Dh,068h,03Bh,0D0h,07Eh,097h,0A1h,023h,068h,08Bh
		db	0D0h,026h,08Bh,045h,012h,003h,0D0h,078h,011h,0A1h,011h,068h,03Bh,0D0h,07Eh,00Ah
		db	053h,057h,0E8h,039h,001h,05Fh,05Bh,0E9h,079h,0FFh,05Bh,007h,083h,0C3h,004h,0E9h
		db	061h,0FFh,007h,0C3h,026h,0F6h,045h,00Ah,080h,075h,003h,0E9h,08Ah,000h,026h,08Bh
		db	045h,010h,0D1h,0E8h,003h,006h,021h,068h,078h,0F1h,03Bh,006h,00Dh,068h,07Eh,0EBh
		db	026h,08Bh,045h,012h,03Dh,064h,000h,07Dh,0E2h,003h,006h,023h,068h,078h,069h,090h
		db	090h,090h,03Bh,006h,011h,068h,07Eh,060h,0A1h,015h,068h,03Bh,006h,021h,068h,07Eh
		db	057h,0A1h,017h,068h,03Bh,006h,023h,068h,07Eh,04Eh,0C6h,006h,03Ch,068h,000h,0C7h
		db	006h,019h,068h,000h,000h,0A1h,00Dh,068h,02Bh,006h,021h,068h,079h,007h,0F7h,0D8h
		db	0A3h,019h,068h,033h,0C0h,0A3h,01Fh,068h,023h,0C0h,074h,005h,080h,00Eh,03Ch,068h
		db	002h,0A1h,015h,068h,02Bh,006h,021h,068h,078h,021h,026h,08Bh,05Dh,010h,0D1h,0EBh
		db	043h,02Bh,0C3h,078h,016h,026h,08Bh,045h,010h,0D1h,0E8h,02Bh,006h,01Fh,068h,079h
		db	002h,033h,0C0h,0A3h,035h,068h,0EBh,015h,033h,0C0h,0C3h,0A1h,01Fh,068h,0F7h,0D8h
		db	003h,006h,015h,068h,02Bh,006h,021h,068h,080h,00Eh,03Ch,068h,001h,0A3h,035h,068h
		db	0C7h,006h,01Bh,068h,000h,000h,0A1h,011h,068h,02Bh,006h,023h,068h,079h,007h,0F7h
		db	0D8h,0A3h,01Bh,068h,033h,0C0h,0A3h,01Dh,068h,0A1h,017h,068h,02Bh,006h,023h,068h
		db	078h,011h,026h,02Bh,045h,012h,078h,00Bh,0A1h,01Dh,068h,0F7h,0D8h,026h,003h,045h
		db	012h,0EBh,00Dh,0A1h,01Dh,068h,0F7h,0D8h,003h,006h,017h,068h,02Bh,006h,023h,068h
		db	0A3h,037h,068h,0A1h,01Bh,068h,003h,006h,011h,068h,085h,0C0h,074h,004h,0B3h,0A0h
		db	0F6h,0E3h,005h,0E2h,056h,003h,006h,019h,068h,003h,006h,00Dh,068h,0A3h,0E8h,056h
		db	0A1h,035h,068h,023h,0C0h,074h,014h,078h,012h,0A1h,037h,068h,023h,0C0h,074h,00Bh
		db	078h,009h,03Dh,064h,000h,07Dh,004h,00Dh,001h,000h,0C3h,0E9h,06Ah,0FFh,0E8h,019h
		db	0FFh,0A1h,01Dh,068h,085h,0C0h,074h,008h,026h,08Ah,05Dh,010h,0D0h,0EBh,0F6h,0E3h
		db	003h,006h,01Fh,068h,0A3h,0E6h,056h,0A1h,035h,068h,026h,08Bh,055h,010h,0D1h,0EAh
		db	0B1h,0A0h,02Ah,0C8h,032h,0EDh,08Ah,0F5h,0C6h,006h,03Ah,068h,000h,0EBh,02Ch,0A1h
		db	01Dh,068h,085h,0C0h,074h,006h,026h,08Ah,05Dh,010h,0F6h,0E3h,003h,006h,01Fh,068h
		db	003h,006h,01Fh,068h,0A3h,0E6h,056h,0A1h,035h,068h,026h,08Bh,055h,010h,0D1h,0EAh
		db	0B1h,0A0h,02Ah,0C8h,032h,0EDh,0C6h,006h,03Ah,068h,001h,006h,057h,02Eh,0A0h,016h
		db	032h,0A2h,03Bh,068h,0C4h,06Dh,00Ch,003h,02Eh,0E6h,056h,089h,02Eh,025h,068h,08Ch
		db	0C0h,0A3h,027h,068h,08Bh,036h,0E8h,056h,089h,036h,02Dh,068h,0B8h
		dw	DGROUP
		db	0A3h,02Fh,068h,0C7h,006h,033h,068h,0A0h,000h,089h,016h,031h,068h,0BEh,025h,068h
		db	0E8h,003h,000h,05Fh,007h,0C3h

_sub_1F9B0	label	far
		db	01Eh,08Ah,044h,017h,02Eh,0A2h,015h,032h,08Ah,044h,016h,02Eh,0A2h,016h,032h,08Bh
		db	044h,012h,048h,02Eh,0A3h,013h,032h,079h,003h,0E9h,0D3h,000h,08Bh,05Ch,010h,08Bh
		db	044h,00Eh,02Bh,0C3h,02Eh,0A3h,00Fh,032h,08Bh,04Ch,00Ch,02Bh,0CBh,08Ah,044h,015h
		db	08Ah,0F3h,003h,0DBh,032h,0E4h,003h,0C0h,08Bh,0F8h,003h,0C0h,003h,0C7h,0BDh,035h
		db	033h,003h,0E8h,02Eh,08Bh,07Eh,000h,02Eh,08Bh,001h,02Eh,0A3h,0E4h,02Bh,02Eh,08Bh
		db	046h,002h,0C4h,02Ch,0C5h,074h,008h,02Eh,08Ah,01Eh,016h,032h,032h,0FFh,0D1h,0FBh
		db	0D1h,0FBh,02Eh,08Ah,097h,0FBh,033h,02Eh,089h,00Eh,011h,032h,0FFh,0E0h,052h,022h
		db	0C9h,075h,018h,026h,08Ah,05Eh,000h,045h,032h,0FFh,02Eh,08Ah,001h,022h,004h,00Ah
		db	0C3h,088h,004h,046h,0FEh,0CEh,075h,0EBh,05Ah,0EBh,033h,026h,08Ah,046h,000h,045h
		db	02Eh,08Ah,00Eh,016h,032h,0D2h,0C8h,08Ah,0E0h,022h,0C2h,00Ah,0D8h,032h,0FFh,08Ah
		db	004h,02Eh,022h,001h,00Ah,0C3h,088h,004h,046h,08Ah,0DCh,0F6h,0D2h,022h,0DAh,0F6h
		db	0D2h,0FEh,0CEh,075h,0D6h,05Ah,02Eh,0A0h,015h,032h,024h,001h,075h,000h,02Eh,0FFh
		db	00Eh,013h,032h,078h,02Ah,02Eh,003h,02Eh,011h,032h,02Eh,003h,036h,00Fh,032h,02Eh
		db	08Ah,00Eh,016h,032h,0BFh,0E8h,02Bh,032h,0DBh,02Eh,0A0h,015h,032h,024h,002h,074h
		db	00Ch,026h,08Ah,05Eh,0FFh,0D2h,0CBh,0F6h,0D2h,022h,0DAh,0F6h,0D2h,0EBh,004h,01Fh
		db	0C3h,0EBh,0FCh,0B8h,000h,000h,0FFh,0E0h,0FFh,0F0h,0F0h,0F0h,0F0h,0F0h,0F0h,0F0h
		db	0F0h,0F0h,0F0h,0F0h,0F0h,0F0h,0F0h,0F0h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h,00Fh,000h,000h,000h,000h,000h,000h,000h
		db	000h,000h,000h,000h,000h,000h,000h,000h
L2CE8:
		db	0C3h
L2CE9:
		db	0C3h
L2CEA:
		db	0C3h
L2CEB:
		db	0C3h
L2CEC:
		db	0C3h

_sub_1FBAD	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,offset T2D09
		mov	di,word ptr _g_541D
		add	di,di
		mov	ax,cs:[bx+di]
		les	di,[bp+4]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D09	dw	L006A,L0C34,L0C34,L27F2,L0C24,L2CE8

_sub_1FBD5	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	bx,DGROUP
		mov	ds,bx
		mov	ds,dx
		mov	si,ax
		mov	bx,offset T2D37
		mov	di,word ptr _g_541D
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D37	dw	L048E,_sub_1DFA1,_sub_1DFA1,_sub_1F9B0,L0C24,L2CE9

_sub_1FC03	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset T2D61
		mov	di,word ptr _g_541D
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D61	dw	_sub_1CEC0,L0C33,L0C33,L25E6,L0C24,L2CEA

_sub_1FC2D	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		push	ds
		lds	si,dword ptr _g_56DE
		lds	si,[si]
		mov	ax,ds
		pop	ds
		mov	word ptr _g_56E2,si
		mov	word ptr _g_56E4,ax
		mov	bx,offset T2D9C
		mov	di,word ptr _g_541D
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2D9C	dw	L0262,L0E29,L0E29,L286B,L0C24,L2CEB

_sub_1FC68	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,offset T2DC6
		mov	di,word ptr _g_541D
		add	di,di
		mov	ax,cs:[bx+di]
		call	ax
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
T2DC6	dw	L0228,L0DEF,L0DEF,L283D,L0C24,L2CEC

_sub_1FC92	label	far
		push	ds
		mov	ax,DGROUP
		mov	ds,ax
		mov	ax,[bp+4]
		shl	ax,1
		shl	ax,1
		add	ax,offset _g_5415	; table of far pointers
		mov	word ptr _g_56DE,ax
		mov	ax,DGROUP
		mov	word ptr _g_56E0,ax
		pop	ds
		retf

_sub_1FCAD	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		les	si,[bp+4]
		mov	word ptr _g_56EE,56F0h
L2E00:
		push	es
		les	bx,es:[si]
		mov	ax,es
		or	ax,bx
		jne	short L2E11
		pop	es
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf
L2E11:
		mov	ax,es:[bx+4]
		shl	ax,1
		shl	ax,1
		mov	di,DGROUP
		mov	ds,di
		lds	di,es:[bx+6]
		add	di,ax
		lds	di,[di]
		mov	es:[bx+0Ch],di
		mov	ax,ds
		mov	es:[bx+0Eh],ax
		or	ax,di
		jne	short L2E3A
		mov	word ptr es:[bx+0Ah],0
L2E3A:
		mov	ax,[di-2]
		mov	es:[bx+12h],ax
		mov	ax,[di-4]
		mov	es:[bx+10h],ax
		mov	ax,[di-6]
		mov	es:[bx+14h],ax
		mov	ax,[di-8]
		mov	es:[bx+16h],ax
		mov	ax,[di-0Ch]
		mov	es:[bx+18h],ax
		cmp	ax,3
		jb	short L2E65
		mov	ax,3
L2E65:
		mov	es:[bx+18h],ax
		or	ax,ax
		je	short L2E90
		push	ds
		push	di
		push	es
		push	si
		push	cx
		mov	cx,ax
		lea	si,[di-0Ch]
		lea	di,[bx+1Ah]
L2E7A:
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		dec	si
		dec	si
		movsw
		dec	si
		dec	si
		loop	L2E7A
		pop	cx
		pop	si
		pop	es
		pop	di
		pop	ds
L2E90:
		mov	al,[di-0Ah]
		mov	es:[bx+0Bh],al
		and	al,0C0h
		jne	short L2EA2
L2E9B:
		add	si,4
		pop	es
		jmp	L2E00
L2EA2:
		test	al,40h
		je	L3068
L2EA9:
		push	si
		push	di
		mov	dh,es:[bx+0Ah]
		db	026h,0A1h,0EEh,056h	; mov ax,es:[56EEh]
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,0Ch
		mov	es:[bx+0Ch],ax
		mov	ax,DGROUP
		mov	es:[bx+0Eh],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	bx,si
		mov	al,[si-4]
		shr	al,1
		shr	al,1
		mov	ah,[si-2]
		mul	ah
		add	si,ax
		mov	cx,ax
		test	dh,20h
		je	L3003
L2EE9:
		mov	cx,[bx-4]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[bx-2]
L2EF8:
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
L2F07:
		push	cx
		mov	cl,[bx]
		inc	bx
		push	bx
		xor	ah,ah
		xor	al,al
		test	cl,80h
		je	short L2F20
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F20:
		mov	ch,al
		xor	al,al
		test	cl,40h
		je	short L2F34
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F34:
		stosb
		xor	al,al
		test	cl,20h
		je	short L2F47
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F47:
		mov	dl,al
		xor	al,al
		test	cl,10h
		je	short L2F5B
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F5B:
		stosb
		xor	al,al
		test	cl,8
		je	short L2F6E
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F6E:
		mov	dh,al
		xor	al,al
		test	cl,4
		je	short L2F82
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F82:
		stosb
		xor	al,al
		test	cl,2
		je	short L2F95
		mov	al,[si]
		mov	bx,66F0h
		add	bx,ax
		mov	al,es:[bx]
		inc	si
L2F95:
		mov	ah,al
		xor	al,al
		test	cl,1
		je	short L2FAC
		mov	al,[si]
		mov	bx,66F0h
		add	bl,al
		adc	bh,0
		mov	al,es:[bx]
		inc	si
L2FAC:
		stosb
		mov	cl,ah
		db	02Eh,0A1h,0EDh,00Dh	; mov ax,cs:[0DEDh]
		cmp	ax,0
		jne	short L2FD0
		mov	ax,es:[di-2]
		xchg	ah,al
		mov	es:[di-2],ax
		mov	ax,es:[di-4]
		xchg	ah,al
		mov	es:[di-4],ax
		xchg	ch,dl
		xchg	dh,cl
L2FD0:
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		mov	al,dh
		stosb
		mov	al,cl
		stosb
		sub	di,16
		pop	bx
		pop	cx
		dec	cx
		or	cx,cx
		je	short L2FE9
		jmp	L2F07
L2FE9:
		pop	cx
		dec	cx
		or	cx,cx
		je	short L2FF2
		jmp	L2EF8
L2FF2:
		shl	bp,1
		add	di,bp
		add	di,8
		db	026h,089h,03Eh,0EEh,056h	; mov es:[56EEh],di
		pop	di
		pop	si
		jmp	L2E9B
L3003:
		push	cx
		mov	cl,[bx]
		inc	bx
		xor	ax,ax
		shl	cx,1
		jae	short L3010
		mov	al,[si]
		inc	si
L3010:
		stosb
		shl	cx,1
		jae	short L3018
		mov	ah,[si]
		inc	si
L3018:
		xor	al,al
		shl	cx,1
		jae	short L3021
		mov	al,[si]
		inc	si
L3021:
		stosb
		xor	ch,ch
		shl	cx,1
		jae	short L302B
		mov	ch,[si]
		inc	si
L302B:
		xor	al,al
		shl	cx,1
		jae	short L3034
		mov	al,[si]
		inc	si
L3034:
		stosb
		xor	dl,dl
		shl	cx,1
		jae	short L303E
		mov	dl,[si]
		inc	si
L303E:
		xor	al,al
		shl	cx,1
		jae	short L3047
		mov	al,[si]
		inc	si
L3047:
		stosb
		mov	al,ah
		stosb
		mov	al,ch
		stosb
		mov	al,dl
		stosb
		xor	al,al
		shl	cx,1
		jae	short L305A
		mov	al,[si]
		inc	si
L305A:
		stosb
		pop	cx
		loop	L3003
		db	026h,089h,03Eh,0EEh,056h	; mov es:[56EEh],di
		pop	di
		pop	si
		jmp	L2E9B
L3068:
		jmp	L2E9B
		push	si
		push	di
		db	026h,0A1h,0EEh,056h	; mov ax,es:[56EEh]
		mov	si,di
		sub	si,12
		mov	di,ax
		add	ax,0Ch
		mov	es:[bx+0Ch],ax
		mov	ax,DGROUP
		mov	es:[bx+0Eh],ax
		mov	es,ax
		mov	cx,6
		rep	movsw
		mov	cx,[si-4]
		mov	bp,cx
		shl	cx,1
		sub	di,cx
		sub	di,8
		mov	cx,[si-2]
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		mov	bx,66F0h
L30A7:
		push	cx
		mov	cx,bp
		shl	cx,1
		shl	cx,1
		add	di,cx
		mov	cx,bp
		shr	cx,1
		shr	cx,1
L30B6:
		push	cx
		mov	al,es:[si]
		inc	si
		xlatb
		mov	cl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	ch,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dl,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	dh,al
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		mov	al,es:[si]
		inc	si
		xlatb
		mov	[di],al
		inc	di
		db	02Eh,0A1h,0EDh,00Dh	; mov ax,cs:[0DEDh]
		cmp	ax,0
		jne	short L3110
		mov	ax,[di-2]
		xchg	ah,al
		mov	[di-2],ax
		mov	ax,[di-4]
		xchg	ah,al
		mov	[di-4],ax
		xchg	dh,dl
		xchg	ch,cl
L3110:
		mov	[di],cx
		mov	[di+2],dx
		sub	di,12
		pop	cx
		loop	L30B6
		pop	cx
		loop	L30A7
		mov	ax,es
		mov	dx,ds
		mov	es,dx
		mov	ds,ax
		shl	bp,1
		add	di,bp
		add	di,8
		db	026h,089h,03Eh,0EEh,056h	; mov es:[56EEh],di
		pop	di
		pop	si
		jmp	L2E9B

_sub_1FFF7	label	far
		push	di
		push	si
		push	bp
		push	ds
		push	es
		mov	ax,DGROUP
		mov	ds,ax
		mov	bx,66F0h
		mov	cx,0
		mov	ax,word ptr _g_541D
		cmp	ax,0
		jne	short L3185
L314F:
		mov	dl,cl
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		shr	dl,1
		rcr	al,1
		shr	dl,1
		rcl	ah,1
		shl	ax,1
		mov	[bx],ah
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	L314F
		jmp	short L31B1
L3185:
		mov	ah,cl
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		shr	ah,1
		rcl	al,1
		mov	[bx],al
		inc	bx
		inc	cx
		cmp	cx,0FFh
		jle	L3185
L31B1:
		pop	es
		pop	ds
		pop	bp
		pop	si
		pop	di
		retf

_sub_20077	label	far
		db	057h,056h,055h,01Eh,006h,0B8h
		dw	DGROUP
		db	08Eh,0D8h,08Bh,046h,004h,0A3h,0F0h,067h,08Bh,056h,006h,089h,016h,0F2h,067h,08Eh
		db	0C2h,08Bh,0F8h,026h,08Ah,045h,00Ah,02Eh,0A2h,00Eh,032h,08Bh,0ECh,0B8h
		dw	DGROUP
		db	050h,0B8h,0F0h,067h,050h,055h,08Bh,0ECh,083h,0EDh,002h,00Eh,0E8h,0FFh,0FBh,05Dh
		db	08Bh,0E5h,08Bh,0ECh,0B8h
		dw	DGROUP
		db	050h,0B8h,0F0h,067h,050h,055h,08Bh,0ECh,083h,0EDh,002h,00Eh,0E8h,068h,0FBh,05Dh
		db	08Bh,0E5h,007h,01Fh,05Dh,05Eh,05Fh,0CBh,000h,000h,000h,000h,000h,000h,000h,000h
		db	000h,079h,008h,04Fh,008h,031h,008h,013h,008h,0F5h,007h,0D7h,007h,0B9h,007h,09Bh
		db	007h,07Dh,007h,05Fh,007h,041h,007h,023h,007h,005h,007h,0E7h,006h,0C9h,006h,0ABh
		db	006h,08Dh,006h,06Fh,006h,051h,006h,033h,006h,015h,006h,0F7h,005h,0D9h,005h,0BBh
		db	005h,09Dh,005h,07Fh,005h,061h,005h,043h,005h,00Fh,00Ch,0E7h,00Bh,0C9h,00Bh,0ABh
		db	00Bh,08Dh,00Bh,06Fh,00Bh,051h,00Bh,033h,00Bh,015h,00Bh,0F7h,00Ah,0D9h,00Ah,0BBh
		db	00Ah,09Dh,00Ah,07Fh,00Ah,061h,00Ah,043h,00Ah,025h,00Ah,007h,00Ah,0E9h,009h,0CBh
		db	009h,0ADh,009h,08Fh,009h,071h,009h,053h,009h,035h,009h,017h,009h,0F9h,008h,0DBh
		db	008h,0FFh,0FFh,0FFh,03Fh,0FFh,00Fh,0FFh,003h,09Bh,032h,00Bh,021h,004h,000h,0EDh
		db	032h,0DCh,025h,002h,000h,0FAh,020h,063h,020h,004h,020h,0A5h,01Fh,046h,01Fh,0E7h
		db	01Eh,088h,01Eh,029h,01Eh,0CAh,01Dh,06Bh,01Dh,00Ch,01Dh,0ADh,01Ch,04Eh,01Ch,0EFh
		db	01Bh,090h,01Bh,031h,01Bh,0D2h,01Ah,073h,01Ah,014h,01Ah,0B5h,019h,056h,019h,0F7h
		db	018h,098h,018h,039h,018h,0DAh,017h,07Bh,017h,01Ch,017h,0BDh,016h,05Eh,016h,0FFh
		db	015h,0A0h,015h,041h,015h,0E2h,014h,083h,014h,024h,014h,0C5h,013h,066h,013h,007h
		db	013h,0A8h,012h,049h,012h,0EAh,011h,0CBh,025h,0A0h,025h,075h,025h,04Ah,025h,01Fh
		db	025h,0F4h,024h,0C9h,024h,09Eh,024h,073h,024h,048h,024h,01Dh,024h,0F2h,023h,0C7h
		db	023h,09Ch,023h,071h,023h,046h,023h,01Bh,023h,0F0h,022h,0C5h,022h,09Ah,022h,06Fh
		db	022h,044h,022h,019h,022h,0EEh,021h,0C3h,021h,098h,021h,06Dh,021h,042h,021h,0FFh
		db	0FFh,07Fh,07Fh,03Fh,03Fh,01Fh,01Fh,00Fh,00Fh,007h,007h,003h,003h,001h,001h,03Bh
		db	033h,0BFh,02Bh,004h,000h,0AEh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh,02Bh,05Eh
		db	02Bh,05Eh,02Bh,05Eh,02Bh,0FFh,00Fh

S0CEC_TEXT	ends
		end
