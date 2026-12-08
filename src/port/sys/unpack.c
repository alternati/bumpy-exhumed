/* unpack.c: UNPACK.ASM (the far code segment 0C28h, CODE_UNPACK) as readable C, the
   in-place unpacker of the game's packed files, by layered passes. One far entry,
   _unpack_chunks_far, and five near routines: the header check, the move of the packed data to the
   top of the buffer, and the pass handlers (type 4 RLE, type 12 bitmask, the empty handler of every
   other type). UNPACK patches no code: its handlers are reached through the DGROUP table
   _upk_handlers (`call bp`), which this C reads as the original does, each time, and calls through
   the runtime at the offset it holds (an offset that is no routine's entry stops the port: the
   original would run whatever is there).

   A pass header is 12 bytes, big-endian: +0 the unpacked size (a long, at most 0FFFFFh), +4 a long
   only folded into the check, +8 the type (low six bits index _upk_type_ok, a negative entry is
   refused; bits 8-14 must be clear; bit 15 marks the last pass), +0Ah the check, the XOR of the five
   words before it. The far entry checks the header at the start of the buffer, calls the handler of
   (type & 7FFFh) - 1, and goes on while the type is positive.
   - Type 4, RLE: byte +0Ch is the escape key; key,key is the key itself; key,value,count a run (a
     count of 0 is 256). The packed data is moved up to end at the buffer + the unpacked size, its
     last 400h bytes into _upk_tail_buf (DGROUP), and decoded from the buffer's start upwards.
   - Type 12, bitmask: word +0Ch (big-endian) is the fill byte; then one bit per output byte, in
     big-endian longs from the top bit (the size rounded up to 32 bits): 1 the fill byte, 0 the next
     literal; then the literals. The mask goes to the top of the buffer, the packed data below it
     (_upk_move_to_top), the output runs from the buffer's start; its last 400h bytes go through
     _upk_tail_buf and are copied into place at the end.

   All the state is in the public DGROUP words _upk_* (4DF6h-4E35h), read and written through DS
   as the original does (DS is DGROUP there, or what the caller left in it: _upk_move_to_top). The
   huge-pointer arithmetic is HUGEPTR's (_farptr_add_far, _farptr_sub_far, _farptr_norm_far: ES:DI
   +/- BX:AX -> DX:AX), called far through the runtime with the original's return addresses.

   Everything a caller can see is as the original leaves it: AX (3 for a bad header, else the low
   word of the last pass's size), BX, CX, DX as the last routine leaves them, DI, SI, BP, DS, ES
   saved; every DGROUP word; every byte of the buffer, in the same order; the emulated stack (each
   push, the words the bitmask handler keeps there across its loop, the return addresses); and the
   flags of each routine's last flag-setting instruction (the carry of _upk_check_header).

   Quirks of the original kept as they are:
   - The handler's AX is lost: a pass that overruns or comes out the wrong length is not noticed
     (the far entry returns _upk_outlen_lo).
   - _upk_move_to_top counts its copy in CX:BX like a segment:offset pair (a borrow adds 16 and takes
     1 from CX): a block of 64 KB or more is copied short; a size of 0 (n = 0) borrows to
     FFFFh:000Eh and the copy runs down through the whole megabyte.
   - _upk_type4_rle steps _upk_src past the key with `inc _upk_src_off`, unnormalised: with the
     key byte the last of a paragraph ((buffer offset + 12) mod 16 = 15) _upk_src is xxxx:0010h, which
     the copy loop's normalised pointer never equals, and the copy runs on down through memory. An
     RLE pass with no data byte after the key does the same. (The game's buffers start a paragraph.)
   - The bitmask loop stops only on a literal that reaches the end of the literals: a pass with no
     literal, or with fewer 0 bits than literals, reads on past its mask.
   - _upk_check_header's size test `cmp bx,-1; ja` can never be true; its table test lets index 30
     through, which reads the first word of _upk_tail_buf as the entry.
   - A type past the 18 handlers ((type & 7FFFh) - 1 of 18 or more) takes its handler from the words
     after _upk_handlers (_upk_type_ok's).
   - The bitmask handler's fill loop stores one fill byte before it tests the count, and does not
     reload ES:DI when the output has moved into _upk_tail_buf. */
#include <stdint.h>
#include "x86/asmrt.h"

#define UPK_SEG     0x0C28
#define UPK_CS      ((uint16_t)(UPK_SEG + PORT_LOAD_SEG))
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))
#define HUGEPTR_SEG 0x0CDA

/* DGROUP: UNPACK's own words */
#define UPK_PTR_A_OFF   0x4DF6
#define UPK_PTR_A_SEG   0x4DF8
#define UPK_PTR_B_OFF   0x4DFA
#define UPK_PTR_B_SEG   0x4DFC
#define UPK_PTR_C_OFF   0x4DFE
#define UPK_PTR_C_SEG   0x4E00
#define UPK_SRCEND_OFF  0x4E02
#define UPK_SRCEND_SEG  0x4E04
#define UPK_SRC_OFF     0x4E06
#define UPK_SRC_SEG     0x4E08
#define UPK_LIMIT_OFF   0x4E0A
#define UPK_LIMIT_SEG   0x4E0C
#define UPK_BUF_OFF     0x4E0E
#define UPK_BUF_SEG     0x4E10
#define UPK_N_LO        0x4E12
#define UPK_N_HI        0x4E14
#define UPK_TMP_LO      0x4E16
#define UPK_TMP_HI      0x4E18
#define UPK_WRAP_LO     0x4E1A
#define UPK_WRAP_HI     0x4E1C
#define UPK_AUX_LO      0x4E1E
#define UPK_AUX_HI      0x4E20
#define UPK_KEY         0x4E22
#define UPK_SIZE_LO     0x4E24
#define UPK_SIZE_HI     0x4E26
#define UPK_INLEN_LO    0x4E28
#define UPK_INLEN_HI    0x4E2A
#define UPK_CUR_BYTE    0x4E2C   /* byte */
#define UPK_STOP_OFF    0x4E2D
#define UPK_STOP_SEG    0x4E2F
#define UPK_TYPE        0x4E31
#define UPK_OUTLEN_LO   0x4E33
#define UPK_OUTLEN_HI   0x4E35
#define UPK_HANDLERS    0x4E37   /* 18 near offsets in 0C28h */
#define UPK_TYPE_OK     0x4E5B   /* 30 words, byte-swapped when read */
#define UPK_TAIL_BUF    0x4E97   /* 400h bytes used (1029 reserved) */

/* the pass header (big-endian words) */
#define UPKHDR_SIZE_HI      0x00
#define UPKHDR_SIZE_LO      0x02
#define UPKHDR_AUX_LO       0x04
#define UPKHDR_AUX_HI       0x06
#define UPKHDR_TYPE         0x08
#define UPKHDR_CHECK        0x0A
#define UPK_HEADER_SIZE     0x0C
#define UPK_SIZE_HI_MAX     0x0F
#define UPK_TYPE_INDEX_MASK 0x3F
#define UPK_TYPE_INDEX_LAST 0x1E     /* 30: one past the table (see the quirks) */
#define UPK_TYPE_RESERVED   0x7F00
#define UPK_TYPE_MASK       0x7FFF
#define UPK_TAIL_SIZE       0x400
#define UPK_ERR_HEADER      3
#define BM_FILL_WORD_SIZE   2
#define BM_LITERALS_SKIP    0x0E     /* the header and the fill word */

/* HUGEPTR's far routines: ES:DI +/- BX:AX -> DX:AX, ES:DI normalised -> DX:AX */
#define FARPTR_ADD   0x0000
#define FARPTR_SUB   0x0045
#define FARPTR_NORM  0x0089

/* this module's routines (offsets in 0C28h) */
#define OFF_MOVE_TO_TOP   0x007E

/* the return addresses of the calls (IP after each) */
#define RET_ENTRY_LIMIT      0x0035
#define RET_ENTRY_CHECK      0x003F
#define RET_ENTRY_HANDLER    0x0060
#define RET_MT_SRC           0x00C9
#define RET_MT_PTR_B         0x00E2
#define RET_MT_PTR_A         0x00FE
#define RET_MT_PTR_C         0x0113
#define RET_RLE_SRC          0x01AC
#define RET_RLE_PTR_A        0x01D6
#define RET_RLE_PTR_B        0x01E9
#define RET_RLE_TAIL_END     0x0202
#define RET_RLE_READ_BYTE    0x02E7
#define RET_RLE_READ_VALUE   0x0348
#define RET_RLE_READ_COUNT   0x03A9
#define RET_RLE_RUN_STORE    0x03F5
#define RET_RLE_LIT_STORE    0x0433
#define RET_RLE_SIZE_NORM    0x047E
#define RET_BM_END           0x04CA
#define RET_BM_FILL_WORD     0x04EB
#define RET_BM_MASK_TOP      0x055E
#define RET_BM_MASK_SRC      0x05B5
#define RET_BM_MASK_DST      0x05C6
#define RET_BM_MASK_COUNT    0x05E4
#define RET_BM_MOVE          0x0642
#define RET_BM_SRCEND        0x0698
#define RET_BM_LIT_SKIP_MASK 0x06AB
#define RET_BM_LIT_SKIP_HDR  0x06B9
#define RET_BM_TAIL_START    0x06DA
#define RET_BM_MASK_LONG     0x0750
#define RET_BM_LIT_SRC       0x07B1
#define RET_BM_LIT_DST       0x07C2
#define RET_BM_FILL          0x08EE
#define RET_BM_PAD           0x095A
#define RET_BM_TAIL_SRC      0x09EB
#define RET_BM_TAIL_DST      0x09FA

/* the DGROUP words, through DS as the original's `mov _upk_x` */
#define V(v)        rw(pDS, (v))
#define SETV(v, x)  ww(pDS, (v), (uint16_t)(x))
#define VB(v)       rb(pDS, (v))
#define SETVB(v, x) wb(pDS, (v), (uint8_t)(x))

#define CALL(x) do { uint32_t c_ = (x); if (c_) return c_; } while (0)

uint32_t unpack_chunks_far(void);
uint32_t unpack_move_to_top(void);
uint32_t unpack_type_nop(void);
uint32_t unpack_type4_rle(void);
uint32_t unpack_type12_bitmask(void);
uint32_t unpack_check_header(void);

static uint16_t swap16(uint16_t v) { return (uint16_t)(v << 8 | v >> 8); }

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

static uint32_t call_near(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(retip);
    c = fn();
    return c == ASM_RET ? 0 : c;
}

/* `call far ptr _farptr_*_far` */
static uint32_t huge(uint16_t routine, uint16_t retip)
{
    return asm_callf(ASM_JMP(HUGEPTR_SEG, routine), UPK_CS, retip);
}

/* ES:DI normalised with DS:SI as the pointer: `push di; push bp; push es; mov ax,ds; mov es,ax;
   mov di,si; call norm; mov ds,dx; mov si,ax; pop es; pop bp; pop di` */
static uint32_t ds_si_norm(uint16_t retip)
{
    push16(DI); push16(BP); push16(asm_es);
    AX = asm_ds;
    SET_ES(AX);
    DI = SI;
    CALL(huge(FARPTR_NORM, retip));
    SET_DS(DX);
    SI = AX;
    SET_ES(pop16()); BP = pop16(); DI = pop16();
    return 0;
}

/* `call norm; mov es,dx; mov di,ax`: ES:DI normalised */
static uint32_t es_di_norm(uint16_t retip)
{
    CALL(huge(FARPTR_NORM, retip));
    SET_ES(DX);
    DI = AX;
    return 0;
}

/* a pointer stepped down n bytes, a borrow taking a paragraph from the segment (16 more in the
   offset) */
static void ds_si_down(uint16_t n)
{
    SI = sub16(SI, n, 0);
    if (CF) {
        SI = add16(SI, 16, 0);
        AX = dec16(asm_ds);
        SET_DS(AX);
    }
}

static void es_di_down(uint16_t n)
{
    DI = sub16(DI, n, 0);
    if (CF) {
        DI = add16(DI, 16, 0);
        AX = dec16(asm_es);
        SET_ES(AX);
    }
}

/* a 32-bit DGROUP counter (lo, hi) plus one */
static void count_up(uint16_t lo, uint16_t hi)
{
    SETV(lo, add16(V(lo), 1, 0));
    if (CF) SETV(hi, inc16(V(hi)));
}

/* `cmp dx,seg; jne x; cmp ax,off; jne x`: 1 if DX:AX is the far pointer (off, seg) */
static int at(uint16_t seg_v, uint16_t off_v)
{
    sub16(DX, V(seg_v), 0);
    if (!ZF) return 0;
    sub16(AX, V(off_v), 0);
    return ZF;
}

/* ---- the far entry ------------------------------------------------------------------------- */

/* _unpack_chunks_far (0C28:0000): DI:SI = the buffer, BX:AX = the packed length, DX:CX = the
   buffer's capacity. Passes until a type that is not positive; AX = 3 for a bad header. */
uint32_t unpack_chunks_far(void)
{
    push16(DI); push16(SI); push16(BP); push16(asm_ds); push16(asm_es);
    BP = DGROUP_SEG;
    SET_DS(BP);
    SETV(UPK_BUF_SEG, DI);
    SETV(UPK_LIMIT_SEG, DI);
    SETV(UPK_BUF_OFF, SI);
    SETV(UPK_LIMIT_OFF, SI);
    SET_ES(DI);
    DI = SI;
    SETV(UPK_N_HI, BX);
    SETV(UPK_INLEN_HI, BX);
    SETV(UPK_N_LO, AX);
    SETV(UPK_INLEN_LO, AX);
    BX = DX;
    AX = CX;
    CALL(huge(FARPTR_ADD, RET_ENTRY_LIMIT));       /* the limit: the buffer + its capacity */
    SETV(UPK_LIMIT_SEG, DX);
    SETV(UPK_LIMIT_OFF, AX);
    for (;;) {
        CALL(call_near(unpack_check_header, RET_ENTRY_CHECK));
        if (CF) {
            AX = UPK_ERR_HEADER;
            break;
        }
        /* the pass's handler, _upk_handlers[(type & 7FFFh) - 1], called near (its AX is lost) */
        push16(SI); push16(asm_ds);
        BP = DGROUP_SEG;
        SET_DS(BP);
        SI = V(UPK_TYPE);
        SI = logic16((uint16_t)(SI & UPK_TYPE_MASK));
        SI = dec16(SI);
        SI = shl16(SI, 1);
        BP = V((uint16_t)(UPK_HANDLERS + SI));
        SET_DS(pop16()); SI = pop16();
        CALL(asm_call(ASM_JMP(UPK_SEG, BP), RET_ENTRY_HANDLER));
        AX = DGROUP_SEG;
        SET_DS(AX);
        AX = V(UPK_OUTLEN_HI);
        SETV(UPK_INLEN_HI, AX);
        AX = V(UPK_OUTLEN_LO);
        SETV(UPK_INLEN_LO, AX);
        sub16(V(UPK_TYPE), 0, 0);
        if (ZF || SF != OF) break;                 /* the last pass: bit 15 set (or 0) */
    }
    SET_ES(pop16()); SET_DS(pop16()); BP = pop16(); SI = pop16(); DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- the header -------------------------------------------------------------------------------- */

/* _upk_check_header (0A09h): reads the header at the buffer into _upk_size, _upk_outlen, _upk_aux,
   _upk_type; carry set when it is bad. _upk_inlen, _upk_limit and _upk_buf are saved on the stack
   at the entry and put back at the end (the carry kept). AX = _upk_inlen_hi at the end. */
uint32_t unpack_check_header(void)
{
    int bad = 1;
    AX = V(UPK_INLEN_HI); push16(AX);
    AX = V(UPK_INLEN_LO); push16(AX);
    AX = V(UPK_LIMIT_SEG); push16(AX);
    AX = V(UPK_LIMIT_OFF); push16(AX);
    AX = V(UPK_BUF_SEG); SET_ES(AX); push16(AX);
    AX = V(UPK_BUF_OFF); DI = AX; push16(AX);
    AX = swap16(rw(pES, DI));                                   /* the size, high word first */
    BX = swap16(rw(pES, (uint16_t)(DI + UPKHDR_SIZE_LO)));
    SETV(UPK_SIZE_HI, AX);
    SETV(UPK_SIZE_LO, BX);
    SETV(UPK_OUTLEN_HI, AX);
    SETV(UPK_OUTLEN_LO, BX);
    do {
        sub16(AX, UPK_SIZE_HI_MAX, 0);
        if (!CF && !ZF) break;                                  /* above 0FFFFFh */
        sub16(AX, UPK_SIZE_HI_MAX, 0);
        if (ZF) {
            sub16(BX, 0xFFFF, 0);                               /* kept as the original: never above */
            if (!CF && !ZF) break;
        }
        AX = swap16(rw(pES, (uint16_t)(DI + UPKHDR_AUX_HI)));   /* the second long */
        BX = swap16(rw(pES, (uint16_t)(DI + UPKHDR_AUX_LO)));
        SETV(UPK_AUX_HI, AX);
        SETV(UPK_AUX_LO, BX);
        AX = swap16(rw(pES, (uint16_t)(DI + UPKHDR_TYPE)));
        SETV(UPK_TYPE, AX);
        SI = AX;
        SI = logic16((uint16_t)(SI & UPK_TYPE_INDEX_MASK));
        sub16(SI, UPK_TYPE_INDEX_LAST, 0);
        if (!CF && !ZF) break;
        SI = add16(SI, SI, 0);
        BX = swap16(V((uint16_t)(SI + UPK_TYPE_OK)));
        sub16(BX, 0, 0);
        if (SF != OF) break;                                    /* a refused type */
        SI = AX;
        SI = logic16((uint16_t)(SI & UPK_TYPE_RESERVED));
        if (!ZF) break;
        /* the check: the XOR of the five words */
        BX = V(UPK_SIZE_HI);
        AX = V(UPK_SIZE_LO);
        SI = V(UPK_TYPE);
        SI = logic16((uint16_t)(SI ^ BX));
        SI = logic16((uint16_t)(SI ^ AX));
        SETV(UPK_SIZE_HI, BX);
        SETV(UPK_SIZE_LO, AX);
        AX = V(UPK_AUX_HI);
        BX = V(UPK_AUX_LO);
        SI = logic16((uint16_t)(SI ^ BX));
        SI = logic16((uint16_t)(SI ^ AX));
        AX = swap16(rw(pES, (uint16_t)(DI + UPKHDR_CHECK)));
        sub16(SI, AX, 0);
        bad = !ZF;
    } while (0);
    if (bad) CF = 1;                                            /* stc */
    AX = pop16(); SETV(UPK_BUF_OFF, AX);
    AX = pop16(); SETV(UPK_BUF_SEG, AX);
    AX = pop16(); SETV(UPK_LIMIT_OFF, AX);
    AX = pop16(); SETV(UPK_LIMIT_SEG, AX);
    AX = pop16(); SETV(UPK_INLEN_LO, AX);
    AX = pop16(); SETV(UPK_INLEN_HI, AX);
    return near_return();
}

/* ---- the move to the top ---------------------------------------------------------------------- */

/* _upk_move_to_top (007Eh, mt_entry): n = _upk_size rounded up to 16; _upk_src = the limit - n
   (made even), _upk_ptr_b = _upk_src + n, _upk_ptr_a = the buffer + n, _upk_ptr_c = _upk_ptr_a + 16;
   with _upk_ptr_c above _upk_ptr_b, _upk_n = 0:2 (no room); else the n bytes below _upk_ptr_a are
   copied, a word at a time downwards, to end at _upk_ptr_b, DS = DGROUP, and _upk_n = 0:1. */
uint32_t unpack_move_to_top(void)
{
    DX = V(UPK_SIZE_HI);
    SETV(UPK_N_HI, DX);
    AX = V(UPK_SIZE_LO);
    SETV(UPK_N_LO, AX);
    SETVB(UPK_N_LO, logic8((uint8_t)(VB(UPK_N_LO) & 0xF0)));
    if (!at(UPK_N_HI, UPK_N_LO)) {                       /* not a multiple of 16: 16 more */
        SETV(UPK_N_LO, add16(V(UPK_N_LO), 16, 0));
        if (CF) SETV(UPK_N_HI, inc16(V(UPK_N_HI)));
    }
    AX = V(UPK_LIMIT_SEG);
    SETV(UPK_TMP_HI, AX);
    AX = V(UPK_LIMIT_OFF);
    SETV(UPK_TMP_LO, AX);
    AX = V(UPK_TMP_HI);
    SET_ES(AX);
    DI = V(UPK_TMP_LO);
    BX = V(UPK_N_HI);
    AX = V(UPK_N_LO);
    CALL(huge(FARPTR_SUB, RET_MT_SRC));
    AL = logic8((uint8_t)(AL & 0xFE));
    SETV(UPK_SRC_SEG, DX);
    SETV(UPK_SRC_OFF, AX);
    SET_ES(DX);
    DI = AX;
    BX = V(UPK_N_HI);
    AX = V(UPK_N_LO);
    CALL(huge(FARPTR_ADD, RET_MT_PTR_B));
    SETV(UPK_PTR_B_SEG, DX);
    SETV(UPK_PTR_B_OFF, AX);
    AX = V(UPK_BUF_SEG);
    SET_ES(AX);
    DI = V(UPK_BUF_OFF);
    BX = V(UPK_N_HI);
    AX = V(UPK_N_LO);
    CALL(huge(FARPTR_ADD, RET_MT_PTR_A));
    SETV(UPK_PTR_A_SEG, DX);
    SETV(UPK_PTR_A_OFF, AX);
    SET_ES(DX);
    DI = AX;
    BX = logic16(0);
    AX = 0x10;
    CALL(huge(FARPTR_ADD, RET_MT_PTR_C));
    SETV(UPK_PTR_C_SEG, DX);
    SETV(UPK_PTR_C_OFF, AX);
    /* _upk_ptr_c above _upk_ptr_b: no room */
    sub16(DX, V(UPK_PTR_B_SEG), 0);
    if (!CF && (!ZF || (sub16(AX, V(UPK_PTR_B_OFF), 0), !CF && !ZF))) {
        SETV(UPK_N_HI, 0);
        SETV(UPK_N_LO, 2);
        return near_return();
    }
    /* the copy: CX:BX = n, ES:DI = _upk_ptr_b, DS:SI = _upk_ptr_a, downwards a word at a time. The
       count is stepped like the pointers (kept as the original: 16 per unit of CX, not 65536) */
    CX = V(UPK_N_HI);
    BX = V(UPK_N_LO);
    AX = V(UPK_PTR_B_SEG);
    SET_ES(AX);
    DI = V(UPK_PTR_B_OFF);
    SI = V(UPK_PTR_A_OFF);
    AX = V(UPK_PTR_A_SEG);
    SET_DS(AX);
    for (;;) {
        ds_si_down(2);
        es_di_down(2);
        AX = rw(pDS, SI);
        ww(pES, DI, AX);
        BX = sub16(BX, 2, 0);
        if (CF) {
            BX = add16(BX, 16, 0);
            CX = dec16(CX);
        }
        sub16(CX, 0, 0);
        if (!ZF) continue;
        sub16(BX, 0, 0);
        if (ZF) break;
    }
    AX = DGROUP_SEG;
    SET_DS(AX);
    SETV(UPK_N_HI, 0);
    SETV(UPK_N_LO, 1);
    return near_return();
}

/* _upk_type_nop (0193h): the handler of every type this module does not unpack */
uint32_t unpack_type_nop(void)
{
    return near_return();
}

/* ---- type 4: RLE ------------------------------------------------------------------------------ */

/* one packed byte at DS:SI into the DGROUP byte `var`, the pointer stepped and normalised; when it
   reaches _upk_ptr_a (the end of the moved data) the reading goes on in _upk_tail_buf. Leaves
   BX = BP = DGROUP, as the original's three copies of this step do. */
static uint32_t rle_read(uint16_t var, uint16_t retip)
{
    AL = rb(pDS, SI);
    BP = asm_ds;
    BX = DGROUP_SEG;
    SET_DS(BX);
    SETVB(var, AL);
    SET_DS(BP);
    BP = BX;
    SI = add16(SI, 1, 0);
    CALL(ds_si_norm(retip));
    BX = asm_ds;
    SET_DS(BP);
    DX = V(UPK_PTR_A_SEG);
    CX = V(UPK_PTR_A_OFF);
    SET_DS(BX);
    sub16(BX, DX, 0);
    if (ZF) {
        sub16(SI, CX, 0);
        if (ZF) {
            SET_DS(BP);
            AX = DGROUP_SEG;
            SETV(UPK_SRCEND_SEG, AX);
            SI = UPK_TAIL_BUF;
            SETV(UPK_SRCEND_OFF, SI);
            SET_DS(AX);
        }
    }
    return 0;
}

/* `cmp` of the key with the DGROUP byte `var`, DS kept: 1 when they are equal */
static int rle_is_key(uint16_t var)
{
    BP = asm_ds;
    BX = DGROUP_SEG;
    SET_DS(BX);
    AL = VB(UPK_KEY);
    AH = VB(var);
    SET_DS(BP);
    sub8(AL, AH, 0);
    return ZF;
}

/* the DGROUP byte `var` stored at _upk_ptr_c, which steps on (normalised); DS = DGROUP after */
static uint32_t rle_put(uint16_t var, uint16_t retip)
{
    AX = V(UPK_PTR_C_SEG);
    SET_ES(AX);
    DI = V(UPK_PTR_C_OFF);
    AL = VB(var);
    wb(pES, DI, AL);
    DI = add16(DI, 1, 0);
    CALL(es_di_norm(retip));
    SETV(UPK_PTR_C_SEG, DX);
    SETV(UPK_PTR_C_OFF, AX);
    return 0;
}

/* the decoded output has caught up with the packed bytes still to read */
static int rle_overrun(uint16_t seg)
{
    sub16(seg, DX, 0);
    if (!ZF) return 0;
    sub16(SI, DI, 0);
    return ZF;
}

/* `mov ax,ds; ... mov dx,_upk_x_seg; mov cx,_upk_x_off; mov ds,ax; cmp ax,dx; jne; cmp si,cx`:
   1 when DS:SI is the DGROUP far pointer (off, seg) */
static int ds_si_at(uint16_t seg_v, uint16_t off_v)
{
    AX = asm_ds;
    BX = DGROUP_SEG;
    SET_DS(BX);
    DX = V(seg_v);
    CX = V(off_v);
    SET_DS(AX);
    sub16(AX, DX, 0);
    if (!ZF) return 0;
    sub16(SI, CX, 0);
    return ZF;
}

/* _upk_type4_rle (0194h): moves the packed data up (its last 400h bytes into _upk_tail_buf) and
   decodes it from the buffer's start. AX = 1 when the output's length is the header's size; on an
   overrun or a wrong length AX is left as it is. */
uint32_t unpack_type4_rle(void)
{
    int at_src = 0;
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = V(UPK_BUF_SEG);
    SET_ES(AX);
    DI = V(UPK_BUF_OFF);
    BX = logic16(0);
    AX = UPK_HEADER_SIZE;
    CALL(huge(FARPTR_ADD, RET_RLE_SRC));             /* _upk_src: the escape key, then the data */
    SETV(UPK_SRC_SEG, DX);
    SETV(UPK_SRC_OFF, AX);
    SET_ES(DX);
    DI = AX;
    AL = rb(pES, DI);
    SETVB(UPK_KEY, AL);
    SETV(UPK_SRC_OFF, inc16(V(UPK_SRC_OFF)));
    AX = V(UPK_BUF_SEG);
    SET_ES(AX);
    DI = V(UPK_BUF_OFF);
    BX = V(UPK_SIZE_HI);
    AX = V(UPK_SIZE_LO);
    CALL(huge(FARPTR_ADD, RET_RLE_PTR_A));           /* _upk_ptr_a = the buffer + the unpacked size */
    SETV(UPK_PTR_A_SEG, DX);
    SETV(UPK_PTR_A_OFF, AX);
    BX = V(UPK_INLEN_HI);
    AX = V(UPK_INLEN_LO);
    CALL(huge(FARPTR_ADD, RET_RLE_PTR_B));           /* _upk_ptr_b = the buffer + the packed length */
    SETV(UPK_PTR_B_SEG, DX);
    SETV(UPK_PTR_B_OFF, AX);
    AX = DGROUP_SEG;
    SET_ES(AX);
    DI = UPK_TAIL_BUF;
    BX = logic16(0);
    AX = UPK_TAIL_SIZE;
    CALL(huge(FARPTR_ADD, RET_RLE_TAIL_END));        /* the end of _upk_tail_buf: _upk_stop */
    SETV(UPK_SRCEND_SEG, DX);
    SETV(UPK_SRCEND_OFF, AX);
    SET_ES(DX);
    DI = AX;
    SETV(UPK_STOP_SEG, DX);
    SETV(UPK_STOP_OFF, AX);
    SI = V(UPK_PTR_B_OFF);
    AX = V(UPK_PTR_B_SEG);
    SET_DS(AX);
    /* the last 400h packed bytes, backwards, into the tail buffer; done early if the source comes
       down to _upk_src (all the data fits there) */
    for (CX = UPK_TAIL_SIZE; ; ) {
        ds_si_down(1);
        es_di_down(1);
        AL = rb(pDS, SI);
        wb(pES, DI, AL);
        BP = CX;
        if (ds_si_at(UPK_SRC_SEG, UPK_SRC_OFF)) { at_src = 1; break; }
        CX = BP;
        if (--CX == 0) break;                         /* loop */
    }
    if (!at_src) {
        /* the rest, backwards, to end at _upk_ptr_a */
        BP = asm_ds;
        AX = DGROUP_SEG;
        SET_DS(AX);
        AX = V(UPK_PTR_A_SEG);
        SETV(UPK_SRCEND_SEG, AX);
        DI = V(UPK_PTR_A_OFF);
        SETV(UPK_SRCEND_OFF, DI);
        SET_ES(AX);
        SET_DS(BP);
        do {
            ds_si_down(1);
            es_di_down(1);
            AL = rb(pDS, SI);
            wb(pES, DI, AL);
        } while (!ds_si_at(UPK_SRC_SEG, UPK_SRC_OFF));
    }
    /* the decoding: output _upk_ptr_c from the buffer's start, input DS:SI = the moved data */
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = V(UPK_BUF_SEG);
    SETV(UPK_PTR_C_SEG, AX);
    AX = V(UPK_BUF_OFF);
    SETV(UPK_PTR_C_OFF, AX);
    AX = asm_es;
    SET_DS(AX);
    SI = DI;
    for (;;) {
        int run = 0;
        CALL(rle_read(UPK_CUR_BYTE, RET_RLE_READ_BYTE));
        if (rle_is_key(UPK_CUR_BYTE)) {
            CALL(rle_read(UPK_AUX_LO, RET_RLE_READ_VALUE));
            run = !rle_is_key(UPK_AUX_LO);           /* key, key: the key itself */
        }
        if (run) {                                   /* key, value, count (0 = 256) */
            CALL(rle_read(UPK_TMP_LO, RET_RLE_READ_COUNT));
            do {
                BP = asm_ds;
                BX = DGROUP_SEG;
                SET_DS(BX);
                CALL(rle_put(UPK_AUX_LO, RET_RLE_RUN_STORE));
                if (rle_overrun(BP)) return near_return();
                SETVB(UPK_TMP_LO, dec8(VB(UPK_TMP_LO)));
                SET_DS(BP);
            } while (!ZF);
        } else {
            BP = asm_ds;
            AX = DGROUP_SEG;
            SET_DS(AX);
            CALL(rle_put(UPK_CUR_BYTE, RET_RLE_LIT_STORE));
            SET_DS(BP);
        }
        BP = asm_ds;
        DX = asm_es;
        if (rle_overrun(BP)) return near_return();
        /* the source at _upk_stop (the end of the tail buffer): done */
        BX = DGROUP_SEG;
        SET_DS(BX);
        DX = V(UPK_STOP_SEG);
        CX = V(UPK_STOP_OFF);
        SET_DS(BP);
        sub16(BP, DX, 0);
        if (!ZF) continue;
        sub16(SI, CX, 0);
        if (ZF) break;
    }
    /* the output's length against the header's size (normalised through _farptr_norm_far) */
    AX = DGROUP_SEG;
    SET_DS(AX);
    push16(DI); push16(asm_es);
    AX = V(UPK_SIZE_HI);
    SET_ES(AX);
    DI = V(UPK_SIZE_LO);
    CALL(huge(FARPTR_NORM, RET_RLE_SIZE_NORM));
    SETV(UPK_SIZE_HI, DX);
    SETV(UPK_SIZE_LO, AX);
    SET_ES(pop16()); DI = pop16();
    AX = V(UPK_BUF_OFF);
    DI = sub16(DI, AX, 0);
    if (CF) {
        DI = add16(DI, 16, 0);
        AX = dec16(asm_es);
        SET_ES(AX);
    }
    BX = V(UPK_BUF_SEG);
    AX = asm_es;
    AX = sub16(AX, BX, 0);
    sub16(AX, V(UPK_SIZE_HI), 0);
    if (!ZF) return near_return();
    sub16(DI, V(UPK_SIZE_LO), 0);
    if (!ZF) return near_return();
    AX = 1;
    return near_return();
}

/* ---- type 12: bitmask ------------------------------------------------------------------------ */

/* the output _upk_ptr_a has reached _upk_ptr_c (the limit - 400h): it goes on in _upk_tail_buf */
static void bm_wrap_check(void)
{
    DX = V(UPK_PTR_C_SEG);
    AX = V(UPK_PTR_C_OFF);
    if (at(UPK_PTR_A_SEG, UPK_PTR_A_OFF)) {
        AX = DGROUP_SEG;
        SETV(UPK_PTR_A_SEG, AX);
        AX = UPK_TAIL_BUF;
        SETV(UPK_PTR_A_OFF, AX);
        SETV(UPK_WRAP_HI, 0);
        SETV(UPK_WRAP_LO, 1);
    }
}

/* 4 bytes from DS:SI to ES:DI (the high word first), DS:SI stepped and normalised (the caller steps
   ES:DI) */
static uint32_t bm_copy4(uint16_t ret_src)
{
    AX = rw(pDS, (uint16_t)(SI + 2));
    ww(pES, (uint16_t)(DI + 2), AX);
    AX = rw(pDS, SI);
    ww(pES, DI, AX);
    SI = add16(SI, 4, 0);
    return ds_si_norm(ret_src);
}

/* the six words `push ax` saves from DGROUP, in order */
static void push_vars(const uint16_t v[6])
{
    int i;
    for (i = 0; i < 6; i++) { AX = V(v[i]); push16(AX); }
}

/* and back, last first */
static void pop_vars(const uint16_t v[6])
{
    int i;
    for (i = 5; i >= 0; i--) { AX = pop16(); SETV(v[i], AX); }
}

/* the next big-endian long of the mask, read at _upk_limit (which steps 4 bytes on), into
   _upk_size_hi:_upk_size_lo; 32 bits to go */
static uint32_t bm_mask_long(void)
{
    BP = asm_ds;
    SI = V(UPK_LIMIT_OFF);
    AX = V(UPK_LIMIT_SEG);
    SET_DS(AX);
    DX = swap16(rw(pDS, (uint16_t)(SI + 2)));
    AX = swap16(rw(pDS, SI));
    push16(AX); push16(DX);
    SI = add16(SI, 4, 0);
    CALL(ds_si_norm(RET_BM_MASK_LONG));
    DX = pop16(); AX = pop16();
    CX = asm_ds;
    SET_DS(BP);
    SETV(UPK_LIMIT_SEG, CX);
    SETV(UPK_LIMIT_OFF, SI);
    SETV(UPK_TMP_LO, 0x1F);
    SETV(UPK_SIZE_HI, AX);
    SETV(UPK_SIZE_LO, DX);
    return 0;
}

/* one literal from _upk_src to _upk_ptr_a, both stepped and normalised, counted in _upk_n */
static uint32_t bm_put_literal(void)
{
    AX = V(UPK_PTR_A_SEG);
    SET_ES(AX);
    DI = V(UPK_PTR_A_OFF);
    SI = V(UPK_SRC_OFF);
    AX = V(UPK_SRC_SEG);
    SET_DS(AX);
    AL = rb(pDS, SI);
    wb(pES, DI, AL);
    SI = add16(SI, 1, 0);
    CALL(ds_si_norm(RET_BM_LIT_SRC));
    BP = asm_ds;
    DI = add16(DI, 1, 0);
    CALL(es_di_norm(RET_BM_LIT_DST));
    AX = DGROUP_SEG;
    SET_DS(AX);
    SETV(UPK_SRC_SEG, BP);
    SETV(UPK_SRC_OFF, SI);
    AX = asm_es;
    SETV(UPK_PTR_A_SEG, AX);
    SETV(UPK_PTR_A_OFF, DI);
    count_up(UPK_N_LO, UPK_N_HI);
    return 0;
}

/* the fill byte at ES:DI (stepped and normalised), counted in _upk_n */
static uint32_t bm_put_fill_at_es_di(uint16_t retip)
{
    AL = VB(UPK_KEY);
    wb(pES, DI, AL);
    DI = add16(DI, 1, 0);
    CALL(es_di_norm(retip));
    return 0;
}

/* the output has come up to the literals not yet read (and is not in the tail buffer): they are
   moved up, backwards, to end at _upk_limit (the mask's read pointer) */
static void bm_relocate(void)
{
    AX = V(UPK_LIMIT_SEG);
    SETV(UPK_PTR_B_SEG, AX);
    AX = V(UPK_LIMIT_OFF);
    SETV(UPK_PTR_B_OFF, AX);
    DX = V(UPK_SRC_SEG);
    CX = V(UPK_SRC_OFF);
    AX = V(UPK_PTR_B_SEG);
    SET_ES(AX);
    DI = V(UPK_PTR_B_OFF);
    SI = V(UPK_SRCEND_OFF);
    AX = V(UPK_SRCEND_SEG);
    SET_DS(AX);
    for (;;) {
        ds_si_down(1);
        es_di_down(1);
        AL = rb(pDS, SI);
        wb(pES, DI, AL);
        AX = asm_ds;
        sub16(DX, AX, 0);
        if (!ZF) continue;
        sub16(CX, SI, 0);
        if (ZF) break;
    }
    AX = DGROUP_SEG;
    SET_DS(AX);
    SETV(UPK_SRCEND_SEG, BP);                        /* overwritten just below, as in the original */
    SETV(UPK_SRCEND_OFF, SI);
    AX = asm_es;
    SETV(UPK_PTR_B_SEG, AX);
    SETV(UPK_PTR_B_OFF, DI);
    AX = V(UPK_PTR_B_SEG);
    SETV(UPK_SRC_SEG, AX);
    AX = V(UPK_PTR_B_OFF);
    SETV(UPK_SRC_OFF, AX);
    AX = V(UPK_LIMIT_SEG);
    SETV(UPK_SRCEND_SEG, AX);
    AX = V(UPK_LIMIT_OFF);
    SETV(UPK_SRCEND_OFF, AX);
}

/* the collision test after each output byte: 1 when the literals must be moved */
static int bm_collides(void)
{
    DX = V(UPK_SRC_SEG);
    AX = V(UPK_SRC_OFF);
    sub16(DX, V(UPK_PTR_A_SEG), 0);
    if (!CF && !ZF) return 0;                        /* the source's segment above the output's */
    if (ZF) {
        sub16(AX, V(UPK_PTR_A_OFF), 0);
        if (!CF && !ZF) return 0;
    }
    sub16(V(UPK_WRAP_HI), 0, 0);
    if (!ZF) return 0;                               /* not once the output is in the tail buffer */
    sub16(V(UPK_WRAP_LO), 0, 0);
    return ZF;
}

/* _upk_type12_bitmask (04B0h): refused (AX as it is) when the unpacked size does not fit below the
   limit or the packed data does not fit below the mask; else the output is written from the
   buffer's start, its last 400h bytes through _upk_tail_buf, and AX = 1. */
uint32_t unpack_type12_bitmask(void)
{
    static const uint16_t move_saved[6] = { UPK_SIZE_HI, UPK_SIZE_LO, UPK_PTR_B_SEG, UPK_PTR_B_OFF,
                                            UPK_LIMIT_SEG, UPK_LIMIT_OFF };
    static const uint16_t loop_saved[6] = { UPK_SIZE_HI, UPK_SIZE_LO, UPK_INLEN_HI, UPK_INLEN_LO,
                                            UPK_LIMIT_SEG, UPK_LIMIT_OFF };
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = V(UPK_BUF_SEG);
    SET_ES(AX);
    DI = V(UPK_BUF_OFF);
    BX = V(UPK_SIZE_HI);
    AX = V(UPK_SIZE_LO);
    CALL(huge(FARPTR_ADD, RET_BM_END));               /* the buffer + the size, against the limit */
    sub16(DX, V(UPK_LIMIT_SEG), 0);
    if (!CF && !ZF) return near_return();
    if (ZF) {
        sub16(AX, V(UPK_LIMIT_OFF), 0);
        if (!CF && !ZF) return near_return();
    }
    /* the fill byte (a big-endian word after the header); _upk_ptr_a = the mask, after it */
    AX = V(UPK_BUF_SEG);
    SET_ES(AX);
    DI = V(UPK_BUF_OFF);
    BX = logic16(0);
    AX = UPK_HEADER_SIZE;
    CALL(huge(FARPTR_ADD, RET_BM_FILL_WORD));
    SETV(UPK_PTR_A_SEG, DX);
    SETV(UPK_PTR_A_OFF, AX);
    SET_ES(DX);
    DI = AX;
    AX = swap16(rw(pES, DI));
    SETV(UPK_KEY, AX);
    SETV(UPK_PTR_A_OFF, add16(V(UPK_PTR_A_OFF), BM_FILL_WORD_SIZE, 0));
    /* the mask's length: the size rounded up to 32 bits, / 8 (_upk_aux) */
    DX = V(UPK_SIZE_HI);
    SETV(UPK_AUX_HI, DX);
    AX = V(UPK_SIZE_LO);
    SETV(UPK_AUX_LO, AX);
    SETVB(UPK_AUX_LO, logic8((uint8_t)(VB(UPK_AUX_LO) & 0xE0)));
    sub16(DX, V(UPK_AUX_HI), 0);
    if (ZF) {
        sub16(AX, V(UPK_AUX_LO), 0);
        if (!ZF) { DX = V(UPK_AUX_HI); AX = V(UPK_AUX_LO); }
    }
    if (!ZF) {
        AX = add16(AX, 0x20, 0);
        if (CF) DX = inc16(DX);
    }
    DX = shr16(DX, 1); AX = rcr16(AX, 1);
    DX = shr16(DX, 1); AX = rcr16(AX, 1);
    DX = shr16(DX, 1); AX = rcr16(AX, 1);
    SETV(UPK_AUX_HI, DX);
    SETV(UPK_AUX_LO, AX);
    /* the mask goes to the top: _upk_ptr_b = _upk_ptr_c = the limit - its length, made even */
    AX = V(UPK_LIMIT_SEG);
    SETV(UPK_TMP_HI, AX);
    DI = V(UPK_LIMIT_OFF);
    SETV(UPK_TMP_LO, DI);
    SET_ES(AX);
    BX = V(UPK_AUX_HI);
    AX = V(UPK_AUX_LO);
    CALL(huge(FARPTR_SUB, RET_BM_MASK_TOP));
    SETV(UPK_TMP_HI, DX);
    SETV(UPK_TMP_LO, AX);
    SETVB(UPK_TMP_LO, logic8((uint8_t)(VB(UPK_TMP_LO) & 0xFE)));
    DX = V(UPK_TMP_HI);
    SETV(UPK_PTR_B_SEG, DX);
    AX = V(UPK_TMP_LO);
    SETV(UPK_PTR_B_OFF, AX);
    SETV(UPK_PTR_C_SEG, DX);
    SETV(UPK_PTR_C_OFF, AX);
    SET_ES(DX);
    DI = AX;
    AX = V(UPK_AUX_HI);
    SETV(UPK_TMP_HI, AX);
    AX = V(UPK_AUX_LO);
    SETV(UPK_TMP_LO, AX);
    SI = V(UPK_PTR_A_OFF);
    AX = V(UPK_PTR_A_SEG);
    SET_DS(AX);
    do {                                             /* 4 bytes a turn, the length counted down */
        CALL(bm_copy4(RET_BM_MASK_SRC));
        BP = asm_ds;
        DI = add16(DI, 4, 0);
        CALL(es_di_norm(RET_BM_MASK_DST));
        AX = DGROUP_SEG;
        SET_DS(AX);
        push16(DI); push16(asm_es);
        AX = V(UPK_TMP_HI);
        SET_ES(AX);
        DI = V(UPK_TMP_LO);
        BX = logic16(0);
        AX = 4;
        CALL(huge(FARPTR_SUB, RET_BM_MASK_COUNT));
        SET_ES(pop16()); DI = pop16();
        SETV(UPK_TMP_HI, DX);
        SETV(UPK_TMP_LO, AX);
        SET_DS(BP);
        sub16(DX, 0, 0);
        if (ZF) sub16(AX, 0, 0);
    } while (!ZF);
    AX = DGROUP_SEG;
    SET_DS(AX);
    SETV(UPK_PTR_A_SEG, BP);
    SETV(UPK_PTR_A_OFF, SI);
    AX = asm_es;
    SETV(UPK_PTR_C_SEG, AX);
    SETV(UPK_PTR_C_OFF, DI);
    /* the packed data below the mask: _upk_move_to_top with the mask's start for the limit and the
       packed length for the size, both put back after */
    push_vars(move_saved);
    AX = V(UPK_PTR_B_SEG);
    SETV(UPK_LIMIT_SEG, AX);
    AX = V(UPK_PTR_B_OFF);
    SETV(UPK_LIMIT_OFF, AX);
    AX = V(UPK_INLEN_HI);
    SETV(UPK_SIZE_HI, AX);
    AX = V(UPK_INLEN_LO);
    SETV(UPK_SIZE_LO, AX);
    CALL(call_near(unpack_move_to_top, RET_BM_MOVE));
    pop_vars(move_saved);
    sub16(V(UPK_N_HI), 0, 0);
    if (ZF) {
        sub16(V(UPK_N_LO), 2, 0);
        if (ZF) return near_return();                /* no room */
    }
    /* the literals: from the moved data + the mask's length + 0Eh to the moved data + the packed
       length; _upk_ptr_c = the limit - 400h; _upk_limit now reads the mask copy; the output
       _upk_ptr_a from the buffer's start. Six words stay on the stack until the literals are used. */
    push_vars(loop_saved);
    AX = V(UPK_SRC_SEG);
    SET_ES(AX);
    DI = V(UPK_SRC_OFF);
    BX = V(UPK_INLEN_HI);
    AX = V(UPK_INLEN_LO);
    CALL(huge(FARPTR_ADD, RET_BM_SRCEND));
    SETV(UPK_SRCEND_SEG, DX);
    SETV(UPK_SRCEND_OFF, AX);
    BX = V(UPK_AUX_HI);
    AX = V(UPK_AUX_LO);
    CALL(huge(FARPTR_ADD, RET_BM_LIT_SKIP_MASK));
    SET_ES(DX);
    DI = AX;
    BX = logic16(0);
    AX = BM_LITERALS_SKIP;
    CALL(huge(FARPTR_ADD, RET_BM_LIT_SKIP_HDR));
    SETV(UPK_SRC_SEG, DX);
    SETV(UPK_SRC_OFF, AX);
    AX = V(UPK_LIMIT_SEG);
    SETV(UPK_PTR_C_SEG, AX);
    DI = V(UPK_LIMIT_OFF);
    SETV(UPK_PTR_C_OFF, DI);
    SET_ES(AX);
    BX = logic16(0);
    AX = UPK_TAIL_SIZE;
    CALL(huge(FARPTR_SUB, RET_BM_TAIL_START));
    SETV(UPK_PTR_C_SEG, DX);
    SETV(UPK_PTR_C_OFF, AX);
    AX = V(UPK_PTR_B_SEG);
    SETV(UPK_LIMIT_SEG, AX);
    AX = V(UPK_PTR_B_OFF);
    SETV(UPK_LIMIT_OFF, AX);
    AX = V(UPK_BUF_SEG);
    SETV(UPK_PTR_A_SEG, AX);
    AX = V(UPK_BUF_OFF);
    SETV(UPK_PTR_A_OFF, AX);
    SETV(UPK_WRAP_HI, 0);
    SETV(UPK_WRAP_LO, 0);
    SETV(UPK_N_HI, 0);
    SETV(UPK_N_LO, 0);
    SETV(UPK_TMP_HI, 0);
    SETV(UPK_TMP_LO, 0);
    /* one output byte a turn, its mask bit from the top of _upk_size_hi:_upk_size_lo */
    for (;;) {
        SETV(UPK_TMP_LO, sub16(V(UPK_TMP_LO), 1, 0));
        sub16(V(UPK_TMP_LO), 0, 0);
        if (SF) CALL(bm_mask_long());                /* every 32 bits */
        DX = V(UPK_SIZE_HI);
        AX = V(UPK_SIZE_LO);
        AX = shl16(AX, 1);
        DX = rcl16(DX, 1);
        SETV(UPK_SIZE_HI, DX);
        SETV(UPK_SIZE_LO, AX);
        if (CF) {                                    /* 1: the fill byte */
            AX = V(UPK_PTR_A_SEG);
            SET_ES(AX);
            DI = V(UPK_PTR_A_OFF);
            CALL(bm_put_fill_at_es_di(RET_BM_FILL));
            AX = asm_es;
            SETV(UPK_PTR_A_SEG, AX);
            SETV(UPK_PTR_A_OFF, DI);
            count_up(UPK_N_LO, UPK_N_HI);
            bm_wrap_check();
        } else {                                     /* 0: the next literal */
            CALL(bm_put_literal());
            bm_wrap_check();
            DX = V(UPK_SRC_SEG);
            AX = V(UPK_SRC_OFF);
            if (at(UPK_SRCEND_SEG, UPK_SRCEND_OFF)) break;   /* the literals are used up */
        }
        if (bm_collides()) bm_relocate();
    }
    /* the rest of the output is fill, up to the size (one byte stored before the first test) */
    pop_vars(loop_saved);
    for (;;) {
        CALL(bm_put_fill_at_es_di(RET_BM_PAD));
        count_up(UPK_N_LO, UPK_N_HI);
        bm_wrap_check();                             /* kept as the original: ES:DI not reloaded */
        DX = V(UPK_SIZE_HI);
        AX = V(UPK_SIZE_LO);
        sub16(DX, V(UPK_N_HI), 0);
        if (!CF && !ZF) continue;                    /* the size's high word above the count's */
        if (!ZF) break;
        sub16(AX, V(UPK_N_LO), 0);
        if (CF || ZF) break;
    }
    /* the 400h bytes of _upk_tail_buf to _upk_ptr_c, the last 400h bytes below the limit */
    AX = DGROUP_SEG;
    SETV(UPK_PTR_A_SEG, AX);
    AX = UPK_TAIL_BUF;
    SETV(UPK_PTR_A_OFF, AX);
    CX = UPK_TAIL_SIZE;
    CX = shr16(CX, 1);
    CX = shr16(CX, 1);
    AX = V(UPK_PTR_C_SEG);
    SET_ES(AX);
    DI = V(UPK_PTR_C_OFF);
    SI = V(UPK_PTR_A_OFF);
    AX = V(UPK_PTR_A_SEG);
    SET_DS(AX);
    do {
        CALL(bm_copy4(RET_BM_TAIL_SRC));
        DI = add16(DI, 4, 0);
        CALL(es_di_norm(RET_BM_TAIL_DST));
    } while (--CX);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = 1;
    return near_return();
}
