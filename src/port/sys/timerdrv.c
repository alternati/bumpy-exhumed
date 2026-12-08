/* timerdrv.c: TIMER.ASM (CODE_TEXT 7C02h..808Ch) as readable C, the 500 Hz timer driver,
   in place of the translation (asm2c's src/port/x86/timer.c); the glue table (sys/glue.c, through
   sys/timerdrv.glue) sends every entry point here. (sys/timer.c is something else: the port's tick
   driver, which installs the channels its own way and calls the channel handlers from the game's
   frame wait; it reaches tick_slot_set, timer_chan_stop and tick_counters_tick here.)

   The original reprograms PIT channel 0 to 500 Hz and hooks int 8. The handler, timer_int8 (7C02h),
   adds each of six tick channels' rates (8-byte records at DGROUP:549Ch, reached through the far
   pointer _tick_channels_ptr) to their accumulators; for each that reaches 500 it pushes the
   channel's handler and the trampoline tick_trampoline (7C87h) over the interrupted cs:ip, so that
   after the EOI and the retf each handler runs, through the trampoline (which saves the registers
   and pushes tick_handler_back, 7CB9h), with interrupts on. Channel 0 chains to the old int 8
   (tick_chain_old_int8, 7E7Ah), channel 1 bumps the 16 tick counters (DGROUP:54F6h) and runs the four
   timeout slots (DGROUP:5516h; tick_counters_tick, 7E80h), channels 2-5 belong to the callers
   (_tick_chan_start / _tick_chan_stop, channels 0-3 as 2-5: SPEAKER's effects, MUSIC). The C entries
   take their arguments on the stack; the register entries (_tick_chan_start, _tick_chan_stop,
   _tick_slot_set, _tick_int8_replace) take them in registers.

   Everything a caller can see is left as the original leaves it: every register (those the
   original loses too: BX = channel + 2 when a rate is refused, DX = the remainder of install's
   divide, ...), the flags of each routine's last flag-setting instruction (the xor ax,ax of the
   returns, the add16 of chan_rate, counter_set/get, timeout_cancel and the timeout walk, the cmp of
   tick_delay and pit_measure, the cmp a timeout handler is entered with, the and al,al of the "not
   installed" paths, the flags popf puts back);
   where an instruction's flags are overwritten before anything can test them (the range checks
   before a return's xor, the compares of the int 8 loop before its popf), the C tests the
   condition directly. Every memory write in order (DGROUP through DS as the original addresses
   it; the int 8 handler's cs: save area, CODE_TEXT 7CCEh-7CDDh), every port read and write (PIT
   43h/40h, the PIC's 20h), and the emulated stack: each push, the flags words pushf leaves
   (asm_flags, as the translation did), the return address of each internal near call (the IP after
   the call) and of each far call (_TEXT and the IP after it).

   The int 21h get/set vector calls are asm_int(0x21) with AH/AL set as the original sets them; the
   port's asm_int keeps the vectors in segment 0 as DOS does (x86/dgwin.c's SEG0, before,
   it skipped them). cli and sti are nothing: the port's tick runs only between routines
   (sys/timer.c).

   Control: the int 8 handler's retf, and tick_handler_back's, into a trampoline it queued
   are followed (far_return_follow: the trampoline's body called), and the trampoline's retf into the
   handler is a far call of the handler with tick_handler_back's address as its return, the same
   words on the stack, then tick_handler_back's body; the last retf, into the interrupted code, is a
   plain one. So an int 8 with channels due runs to its end in the port, as in DOS (the fuzz's "int"
   kind, tools/fuzz/parts/timerdrv.py). Before an earlier pass each was returned as the original's retf and
   the runtime, which ends a call at any return at its depth, stopped there.
   TIMER patches no code: there is no self-patching to keep.

   Quirks of the original kept as they are:
   - timer_install clears channels 5..0 with tick_slot_set as it is called: CX (6..1, the loop
     counter) and the caller's DX become each cleared channel's handler offset and segment.
   - timer_install's channel 0 rate is 18 (the BIOS's 18.2 Hz) unless the divisor it measured is in
     951h..F7FFh; then 18 * (65535 / (divisor / 4)) / 4.
   - timer_remove sets up int 21h function 25h for int 0Fh (lds dx; ah = 25h; al = 0Fh) but never
     issues the int: only DX (the old int 0Fh offset) is left of it.
   - _tick_counter_set reads [bp+6] after popping bp (the caller's bp), into AX, which it then
     overwrites: kept as a read of SS:BP+6.
   - _tick_int8_replace does not check the rate index: any AX reads past pit_div_by_rate's 12 words.
   - _tick_sync and _tick_delay wait on counters only the tick changes (in the port: sys/timer.c,
     between routines): called with the counter not yet there, they wait for ever, as the original
     would with interrupts off.
   - _timer_chan_start and _timer_chan_stop fall into _tick_chan_start and _tick_chan_stop; the
     _pit_io_delay levels each call the next and fall into it (7 near calls, 8 rets in all).
   - The far table at DGROUP:5492h (far pointers to the near procs _tick_chan_start and
     _tick_chan_stop) has no reader; a far call through it would return wrongly.
   Dead code left out: _tick_sync's `mov ax,_tick_counters; ret` after its ret (7F13h), and the
   undo of _tick_int8_replace after its ret (8048h-8085h: PIT back to 500 Hz, int 8 and the saved
   int 0Fh written straight into the vector table), which nothing reaches. */
#include <stdint.h>
#include "x86/asmrt.h"

#define TEXT_SEG    ((uint16_t)(0x0000 + PORT_LOAD_SEG))
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* ports and their values */
#define PORT_PIC_CMD        0x20    /* master interrupt controller */
#define PIC_EOI             0x20
#define PORT_PIT_CH0        0x40    /* PIT channel 0 data: divisor low, high; the count's latch */
#define PORT_PIT_CMD        0x43
#define PIT_CMD_CH0_LATCH   0x06    /* latch channel 0's count */
#define PIT_CMD_CH0_SQUARE  0x36    /* channel 0, low/high byte, mode 3 */
#define PIT_DIV_500HZ       0x0951  /* 1193182 / 2385 */
#define PIT_MEASURE_READS   0x19    /* 25 */

/* DOS */
#define INT_DOS             0x21
#define DOS_SET_VECTOR      0x25
#define DOS_GET_VECTOR      0x35
#define INT_TIMER           0x08
#define INT_IRQ7            0x0F

/* the tick channels (TICKCH, 8 bytes) and the timeout slots (TMOSLOT, 8 bytes) */
#define TICK_CHAN_COUNT     6
#define TICK_CALLER_CHANS   4       /* the callers' channels 0-3 are 2-5 */
#define TICK_CALLER_FIRST   2
#define TICK_BASE_HZ        500
#define TICK_BIOS_HZ        0x12
#define TICK_COUNTERS_HZ    0x32    /* channel 1, the counters: 50 a second */
#define TICKCH_RATE         0
#define TICKCH_ACCUM        2
#define TICKCH_HANDLER_SEG  4
#define TICKCH_HANDLER_OFF  6
#define TICKCH_SIZE         8
#define TICK_COUNTERS       16
#define TICK_COUNTER_ARGS   14      /* the C's counters 0-13 are 2-15 */
#define TIMEOUT_SLOTS       4
#define TMO_COUNT           0       /* FFFFh: the slot is off */
#define TMO_LIMIT           2
#define TMO_HANDLER_OFF     4
#define TMO_HANDLER_SEG     6
#define TMOSLOT_SIZE        8
#define TMO_OFF             0xFFFF

/* DGROUP: TIMER's .data */
#define DG_TICK_CHANNELS    0x549C
#define DG_TICK_CHANNELS_PTR 0x54CC  /* far pointer to the channel table */
#define DG_OLD_INT8_OFF     0x54D0
#define DG_OLD_INT8_SEG     0x54D2
#define DG_TIMER_INSTALLED  0x54D4  /* byte */
#define DG_INT8_DEPTH       0x54D5  /* byte */
#define DG_PIT_DIV_MEASURED 0x54D6
#define DG_OLD_INT0F_OFF    0x54D8
#define DG_OLD_INT0F_SEG    0x54DA
#define DG_PIT_DIV_IN_USE   0x54DC
#define DG_PIT_DIV_BY_RATE  0x54DE  /* 12 words */
#define DG_TICK_COUNTERS    0x54F6  /* 16 words */
#define DG_TICK_COUNTER_1   0x54F8
#define DG_TIMEOUT_SLOTS    0x5516

/* the int 8 handler's cs: save area (CODE_TEXT) */
#define CS_INT8_SAVE_AX     0x7CCE
#define CS_INT8_SAVE_BX     0x7CD0
#define CS_INT8_SAVE_CX     0x7CD2
#define CS_INT8_SAVE_DX     0x7CD4
#define CS_INT8_SAVE_DS     0x7CD6
#define CS_INT8_SAVE_FLAGS  0x7CD8
#define CS_INT8_RET_OFF     0x7CDA  /* the interrupted ip (int 8), the handler's (trampoline) */
#define CS_INT8_RET_SEG     0x7CDC

/* code offsets in _TEXT stored or pushed as addresses */
#define TIMER_INT8          0x7C02
#define TICK_TRAMPOLINE     0x7C87
#define TICK_HANDLER_BACK   0x7CB9
#define TICK_CHAIN_OLD_INT8 0x7E7A
#define TICK_COUNTERS_TICK  0x7E80
#define INT0F_HANDLER       0x8086

#define cs_rw(v)      rw(CODE_TEXT, (v))
#define cs_ww(v, x)   ww(CODE_TEXT, (v), (x))

uint32_t timerdrv_timer_int8(void);
uint32_t timerdrv_tick_trampoline(void);
uint32_t timerdrv_tick_handler_back(void);
uint32_t timerdrv_timer_install(void);
uint32_t timerdrv_pit_set_500hz(void);
uint32_t timerdrv_timer_remove(void);
uint32_t timerdrv_timer_chan_start(void);
uint32_t timerdrv_tick_chan_start(void);
uint32_t timerdrv_timer_chan_stop(void);
uint32_t timerdrv_tick_chan_stop(void);
uint32_t timerdrv_timer_chan_rate(void);
uint32_t timerdrv_tick_slot_set(void);
uint32_t timerdrv_tick_chain_old_int8(void);
uint32_t timerdrv_tick_counters_tick(void);
uint32_t timerdrv_tick_counter_set(void);
uint32_t timerdrv_tick_counter_get(void);
uint32_t timerdrv_tick_sync(void);
uint32_t timerdrv_tick_delay(void);
uint32_t timerdrv_timeout_set(void);
uint32_t timerdrv_timeout_cancel(void);
uint32_t timerdrv_pit_io_delay(void);
uint32_t timerdrv_pit_io_delay_2(void);
uint32_t timerdrv_pit_io_delay_3(void);
uint32_t timerdrv_pit_io_delay_ret(void);
uint32_t timerdrv_pit_set_divisor(void);
uint32_t timerdrv_pit_measure(void);
uint32_t timerdrv_timer_int8_replace(void);
uint32_t timerdrv_tick_int8_replace(void);
uint32_t timerdrv_int0f_handler(void);

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

static uint32_t far_return(void)
{
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

#define FLAG_IF 0x0200u                     /* the interrupt flag in a pushed flags word */

/* The retf of the int 8 handler and of tick_handler_back, followed: into a trampoline the
   handler queued (a C call of its body: the runtime ends a call at any return at the call's depth,
   and these return into frames that are not the caller's), or else a plain retf (the interrupted
   code: the int 8's caller sees its frame gone, flags and all, as fuzzhost's "int" kind takes it) */
static uint32_t far_return_follow(void)
{
    if (rw(pSS, SP) == TICK_TRAMPOLINE && rw(pSS, (uint16_t)(SP + 2)) == TEXT_SEG) {
        SP = (uint16_t)(SP + 4);
        return timerdrv_tick_trampoline();
    }
    return far_return();
}

/* a near call to a routine of this file that calls nothing outside it (it always comes back), the
   original's return address on the stack */
static void near_call(uint32_t (*routine)(void), uint16_t ret)
{
    push16(ret);
    routine();
}

/* xor ax,ax: the "refused" return value, ZF set, CF OF SF clear */
static void ax_zero(void)
{
    AX = logic16(0);
}

/* push bp; mov bp,sp: the C entries' frame; their arguments at [bp+4] on */
static void frame_enter(void)
{
    push16(BP);
    BP = SP;
}

static uint16_t arg(unsigned off)
{
    return rw(pSS, (uint16_t)(BP + off));
}

/* a far pointer in DGROUP's (or any DS:) table, called far with _TEXT:ret as the return address */
static uint32_t call_far_at(uint16_t off_word, uint16_t ret)
{
    uint16_t off = rw(pDS, off_word), seg = rw(pDS, (uint16_t)(off_word + 2));
    return asm_callf(ASM_JMP((uint16_t)(seg - PORT_LOAD_SEG), off), TEXT_SEG, ret);
}

/* ---- the int 8 handler, the trampoline, the way back ---- */

/* _timer_int8 (7C02h): the interrupt frame's ip, cs and flags are taken off (the ip and cs put
   back, the flags kept in cs:); each channel's rate is added to its accumulator, and a channel
   reaching 500 (signed) loses 500 and gets its handler's far address pushed, the trampoline's on
   top. Then the EOI, the flags back, and a retf: into the last trampoline queued, or the
   interrupted code. */
uint32_t timerdrv_timer_int8(void)
{
    uint16_t off, seg;
    cs_ww(CS_INT8_RET_OFF, pop16());
    cs_ww(CS_INT8_RET_SEG, pop16());
    cs_ww(CS_INT8_SAVE_FLAGS, pop16());
    push16(cs_rw(CS_INT8_RET_SEG));
    push16(cs_rw(CS_INT8_RET_OFF));
    cs_ww(CS_INT8_SAVE_AX, AX);
    cs_ww(CS_INT8_SAVE_BX, BX);
    cs_ww(CS_INT8_SAVE_CX, CX);
    cs_ww(CS_INT8_SAVE_DX, DX);
    AX = asm_ds;
    cs_ww(CS_INT8_SAVE_DS, AX);
    AX = DGROUP_SEG;
    SET_DS(AX);
    off = rw(pDS, DG_TICK_CHANNELS_PTR);            /* lds bx,_tick_channels_ptr */
    seg = rw(pDS, DG_TICK_CHANNELS_PTR + 2);
    BX = off;
    SET_DS(seg);
    CX = TICK_CHAN_COUNT;
    do {
        AX = (uint16_t)(rw(pDS, BX + TICKCH_RATE) + rw(pDS, (uint16_t)(BX + TICKCH_ACCUM)));
        if ((int16_t)AX >= TICK_BASE_HZ) {          /* cmp ax,500; jl (popf below overwrites the flags) */
            AX = (uint16_t)(AX - TICK_BASE_HZ);
            push16(rw(pDS, (uint16_t)(BX + TICKCH_HANDLER_SEG)));
            push16(rw(pDS, (uint16_t)(BX + TICKCH_HANDLER_OFF)));
            DX = TEXT_SEG;
            push16(DX);
            DX = TICK_TRAMPOLINE;
            push16(DX);
        }
        ww(pDS, (uint16_t)(BX + TICKCH_ACCUM), AX);
        BX = (uint16_t)(BX + TICKCH_SIZE);
    } while (--CX);
    AX = cs_rw(CS_INT8_SAVE_DS);
    SET_DS(AX);
    BX = cs_rw(CS_INT8_SAVE_BX);
    CX = cs_rw(CS_INT8_SAVE_CX);
    DX = cs_rw(CS_INT8_SAVE_DX);
    AL = PIC_EOI;
    asm_out8(PORT_PIC_CMD, AL);
    AX = cs_rw(CS_INT8_SAVE_FLAGS);
    push16(AX);                                     /* push ax; popf */
    asm_set_flags(pop16());
    AX = cs_rw(CS_INT8_SAVE_AX);
    return far_return_follow();
}

/* tick_trampoline (7C87h): takes the handler's far address off the stack, saves the flags and
   di, si, bp, ds, es, ax, bx, cx, dx, pushes tick_handler_back as the handler's return and the
   handler's address, and retfs into the handler with DS = DGROUP and int8_depth one up. */
uint32_t timerdrv_tick_trampoline(void)
{
    uint32_t c;
    uint16_t hoff, hseg;
    /* cli */
    cs_ww(CS_INT8_RET_OFF, pop16());
    cs_ww(CS_INT8_RET_SEG, pop16());
    push16((uint16_t)(asm_flags() & ~FLAG_IF));     /* pushf after the cli: IF clear (the int 8 fuzz) */
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    DX = TEXT_SEG;
    push16(DX);
    DX = TICK_HANDLER_BACK;
    push16(DX);
    push16(cs_rw(CS_INT8_RET_SEG));
    push16(cs_rw(CS_INT8_RET_OFF));
    AX = DGROUP_SEG;
    SET_DS(AX);
    /* sti */
    wb(pDS, DG_INT8_DEPTH, inc8(rb(pDS, DG_INT8_DEPTH)));
    /* retf into the handler, which returns into tick_handler_back: run here as a far call of the
       handler with that return address (the same two words, at the same place on the stack), and
       tick_handler_back's body after it */
    hoff = pop16();
    hseg = pop16();
    SP = (uint16_t)(SP + 4);
    if ((c = asm_callf(ASM_JMP((uint16_t)(hseg - PORT_LOAD_SEG), hoff), TEXT_SEG, TICK_HANDLER_BACK)) != 0) return c;
    return timerdrv_tick_handler_back();
}

/* tick_handler_back (7CB9h): a handler's return; int8_depth one down, what the trampoline saved
   put back (the flags by popf), and a retf into the next trampoline or the interrupted code */
uint32_t timerdrv_tick_handler_back(void)
{
    AX = DGROUP_SEG;
    SET_DS(AX);
    wb(pDS, DG_INT8_DEPTH, (uint8_t)(rb(pDS, DG_INT8_DEPTH) - 1));   /* dec (popf overwrites the flags) */
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    asm_set_flags(pop16());
    /* sti */
    return far_return_follow();
}

/* ---- install, remove ---- */

/* the "installed" test of timer_install and timer_remove: AX = 00:flag byte, ZF set when 0 */
static int installed_test(void)
{
    AL = rb(pDS, DG_TIMER_INSTALLED);
    AH = 0;
    AL = logic8(AL);
    return !ZF;
}

/* _timer_install (7CDEh): returns AX = the flag byte when installed already. Else: the PIT divisor
   measured, the six channels cleared (rate 0), the 16 counters 0, the 16 words of the timeout
   slots FFFFh, channel 0 the chain to the old int 8 (at the BIOS's rate), channel 1 the counters
   (50 a second), the old int 8 saved and int 8 hooked, the PIT at 500 Hz, the old int 0Fh saved;
   AX = 1. */
uint32_t timerdrv_timer_install(void)
{
    if (installed_test())
        return near_return();
    near_call(timerdrv_pit_measure, 0x7CED);
    ww(pDS, DG_PIT_DIV_MEASURED, AX);
    CX = TICK_CHAN_COUNT;
    do {                                            /* channels 5..0: rate 0; handler DX:CX as they are */
        push16(CX);
        AX = 0;
        BX = (uint16_t)(CX - 1);
        near_call(timerdrv_tick_slot_set, 0x7CFD);
        CX = pop16();
    } while (--CX);
    BX = DG_TICK_COUNTERS;
    CX = TICK_COUNTERS;
    AX = 0;
    do {
        ww(pDS, BX, AX);
        BX = (uint16_t)(BX + 2);
    } while (--CX);
    BX = DG_TIMEOUT_SLOTS;
    CX = TIMEOUT_SLOTS * TMOSLOT_SIZE / 2;
    AX = TMO_OFF;
    do {
        ww(pDS, BX, AX);
        BX = (uint16_t)(BX + 2);
    } while (--CX);
    CX = TICK_BIOS_HZ;
    AX = rw(pDS, DG_PIT_DIV_MEASURED);
    if (AX != 0 && AX < 0xF800 && AX >= PIT_DIV_500HZ) {
        /* channel 0's rate from the BIOS's divisor: 18 * (65535 / (divisor / 4)) / 4. The divisor
           is 951h or more: CX >= 254h, no divide fault, no overflow. */
        CX = (uint16_t)(AX >> 2);
        AX = 0xFFFF;
        DX = 0;
        DX = (uint16_t)(0xFFFFu % CX);              /* div cx */
        AX = (uint16_t)(0xFFFFu / CX);
        AX = (uint16_t)(AX + AX);
        CX = AX;
        AX = (uint16_t)(AX * 8 + CX);
        AX = (uint16_t)(AX >> 2);
        CX = AX;
    }
    AX = CX;
    BX = 0;
    DX = TEXT_SEG;
    CX = TICK_CHAIN_OLD_INT8;
    near_call(timerdrv_tick_slot_set, 0x7D60);
    AX = TICK_COUNTERS_HZ;
    BX = 1;
    DX = TEXT_SEG;
    CX = TICK_COUNTERS_TICK;
    near_call(timerdrv_tick_slot_set, 0x7D6F);
    push16(asm_es);                                 /* the old int 8: ES:BX */
    AH = DOS_GET_VECTOR;
    AL = INT_TIMER;
    asm_int(INT_DOS);
    ww(pDS, DG_OLD_INT8_OFF, BX);
    BX = asm_es;
    ww(pDS, DG_OLD_INT8_SEG, BX);
    SET_ES(pop16());
    AX = 1;
    wb(pDS, DG_TIMER_INSTALLED, AL);
    push16(asm_flags());                            /* pushf; cli */
    push16(asm_ds);
    AX = TEXT_SEG;                                  /* int 8 = _TEXT:_timer_int8 */
    SET_DS(AX);
    DX = TIMER_INT8;
    AH = DOS_SET_VECTOR;
    AL = INT_TIMER;
    asm_int(INT_DOS);
    SET_DS(pop16());
    asm_set_flags(pop16());
    near_call(timerdrv_pit_set_500hz, 0x7D9D);
    push16(asm_es);                                 /* the old int 0Fh: ES:BX */
    AX = DOS_GET_VECTOR << 8 | INT_IRQ7;
    asm_int(INT_DOS);
    ww(pDS, DG_OLD_INT0F_OFF, BX);
    BX = asm_es;
    ww(pDS, DG_OLD_INT0F_SEG, BX);
    SET_ES(pop16());
    AX = 1;
    return near_return();
}

/* _pit_set_500hz (7DB2h) */
uint32_t timerdrv_pit_set_500hz(void)
{
    AX = PIT_DIV_500HZ;
    near_call(timerdrv_pit_set_divisor, 0x7DB8);
    return near_return();
}

/* _timer_remove (7DB9h): when installed, the measured divisor back in the PIT and the old int 8
   back; AX = 1. Not installed: AX = 0, ZF set. */
uint32_t timerdrv_timer_remove(void)
{
    uint16_t off, seg;
    if (!installed_test())
        return near_return();
    push16(asm_ds);
    off = rw(pDS, DG_OLD_INT0F_OFF);                /* lds dx,old_int0f */
    seg = rw(pDS, DG_OLD_INT0F_SEG);
    DX = off;
    SET_DS(seg);
    AH = DOS_SET_VECTOR;                            /* kept as the original: no int 21h follows */
    AL = INT_IRQ7;
    SET_DS(pop16());
    AX = rw(pDS, DG_PIT_DIV_MEASURED);
    near_call(timerdrv_pit_set_divisor, 0x7DD2);
    push16(asm_ds);
    off = rw(pDS, DG_OLD_INT8_OFF);                 /* lds dx,old_int8 */
    seg = rw(pDS, DG_OLD_INT8_SEG);
    DX = off;
    SET_DS(seg);
    AH = DOS_SET_VECTOR;
    AL = INT_TIMER;
    asm_int(INT_DOS);
    SET_DS(pop16());
    AX = 0;
    wb(pDS, DG_TIMER_INSTALLED, AL);
    AX = 1;
    return near_return();
}

/* ---- the channels ---- */

/* _timer_chan_start (7DE8h): (channel, rate, far handler) into BX, AX, DX:CX, then
   _tick_chan_start */
uint32_t timerdrv_timer_chan_start(void)
{
    enum { A_CHANNEL = 4, A_RATE = 6, A_HANDLER = 8 };
    frame_enter();
    BX = arg(A_CHANNEL);
    AX = arg(A_RATE);
    push16(asm_ds);                                 /* lds cx,[bp+a_handler]; mov dx,ds */
    CX = arg(A_HANDLER);
    SET_DS(arg(A_HANDLER + 2));
    DX = asm_ds;
    SET_DS(pop16());
    BP = pop16();
    return timerdrv_tick_chan_start();              /* falls into it */
}

/* _tick_chan_start (7DF9h): channel BX (0-3, as 2-5) at rate AX (0-499) with handler DX:CX;
   AX = 1, or 0 when the channel or the rate is out of range (BX is then 2 up if the channel was
   in range) */
uint32_t timerdrv_tick_chan_start(void)
{
    if ((int16_t)BX >= 0 && (int16_t)BX < TICK_CALLER_CHANS) {
        BX = (uint16_t)(BX + TICK_CALLER_FIRST);
        if ((int16_t)AX >= 0 && (int16_t)AX < TICK_BASE_HZ) {
            near_call(timerdrv_tick_slot_set, 0x7E11);
            AX = 1;
            return near_return();
        }
    }
    ax_zero();
    return near_return();
}

/* _timer_chan_stop (7E18h): (channel) into AX, then _tick_chan_stop */
uint32_t timerdrv_timer_chan_stop(void)
{
    enum { A_CHANNEL = 4 };
    frame_enter();
    AX = arg(A_CHANNEL);
    BP = pop16();
    return timerdrv_tick_chan_stop();               /* falls into it */
}

/* _tick_chan_stop (7E1Fh): channel AX (0-3) to rate 0, handler 0:0; AX = 1, or 0 (BX = AX) */
uint32_t timerdrv_tick_chan_stop(void)
{
    BX = AX;
    if ((int16_t)BX >= 0 && (int16_t)BX < TICK_CALLER_CHANS) {
        BX = (uint16_t)(BX + TICK_CALLER_FIRST);
        AX = 0;
        CX = AX;
        DX = AX;
        near_call(timerdrv_tick_slot_set, 0x7E36);
        AX = 1;
        return near_return();
    }
    ax_zero();
    return near_return();
}

/* _timer_chan_rate (7E3Dh): (channel 0-3) -> its rate, or 0 */
uint32_t timerdrv_timer_chan_rate(void)
{
    enum { A_CHANNEL = 4 };
    frame_enter();
    AX = arg(A_CHANNEL);
    BP = pop16();
    BX = AX;
    if ((int16_t)BX >= 0 && (int16_t)BX < TICK_CALLER_CHANS) {
        BX = (uint16_t)((BX + TICK_CALLER_FIRST) * TICKCH_SIZE);
        BX = add16(BX, DG_TICK_CHANNELS, 0);
        AX = rw(pDS, BX + TICKCH_RATE);
        return near_return();
    }
    ax_zero();
    return near_return();
}

/* _tick_slot_set (7E62h): channel BX (any: no check): rate AX, accumulator 0, handler DX:CX
   (offset written first); AX = 0 (xor), BX = the record's offset */
uint32_t timerdrv_tick_slot_set(void)
{
    BX = (uint16_t)(BX * TICKCH_SIZE + DG_TICK_CHANNELS);
    ww(pDS, BX + TICKCH_RATE, AX);
    ax_zero();
    ww(pDS, (uint16_t)(BX + TICKCH_ACCUM), AX);
    ww(pDS, (uint16_t)(BX + TICKCH_HANDLER_OFF), CX);
    ww(pDS, (uint16_t)(BX + TICKCH_HANDLER_SEG), DX);
    return near_return();
}

/* tick_chain_old_int8 (7E7Ah): channel 0's handler: pushf and a far call of the old int 8, as an
   interrupt (its iret takes the flags) */
uint32_t timerdrv_tick_chain_old_int8(void)
{
    uint32_t c;
    push16(asm_flags());
    if ((c = call_far_at(DG_OLD_INT8_OFF, 0x7E7F)) != 0) return c;
    return far_return();
}

/* tick_counters_tick (7E80h): channel 1's handler: each of the 16 counters one up; then each
   timeout slot that is on (count not FFFFh) counts one up, and when its count before was at or past
   its limit (signed) it is turned off and its far handler called (cx and bx kept on the stack) */
uint32_t timerdrv_tick_counters_tick(void)
{
    uint32_t c;
    BX = DG_TICK_COUNTERS;
    CX = TICK_COUNTERS;
    do {
        ww(pDS, BX, (uint16_t)(rw(pDS, BX) + 1));
        BX = (uint16_t)(BX + 2);
    } while (--CX);
    CX = TIMEOUT_SLOTS;
    BX = DG_TIMEOUT_SLOTS;
    do {
        AX = rw(pDS, BX + TMO_COUNT);
        if (AX != TMO_OFF) {
            ww(pDS, BX + TMO_COUNT, (uint16_t)(rw(pDS, BX + TMO_COUNT) + 1));
            sub16(AX, rw(pDS, (uint16_t)(BX + TMO_LIMIT)), 0);  /* cmp ax,[bx+TMO_LIMIT]: the handler is
                                                                   entered with these flags */
            if (SF == OF) {                                     /* jge: at or past the limit */
                AX = TMO_OFF;
                ww(pDS, BX + TMO_COUNT, AX);
                push16(CX);
                push16(BX);
                if ((c = call_far_at((uint16_t)(BX + TMO_HANDLER_OFF), 0x7EB1)) != 0) return c;
                BX = pop16();
                CX = pop16();
            }
        }
        BX = add16(BX, TMOSLOT_SIZE, 0);
    } while (--CX);
    return far_return();
}

/* ---- the counters, the waits, the timeouts ---- */

/* the C's counter n (0-13) is counter n + 2: 1 with its offset in BX (add bx,ax: the flags), 0 when
   n is out of range */
static int counter_at(void)
{
    if ((int16_t)AX < 0 || (int16_t)AX >= TICK_COUNTER_ARGS) return 0;
    AX = (uint16_t)((AX + 2) * 2);
    BX = DG_TICK_COUNTERS;
    BX = add16(BX, AX, 0);
    return 1;
}

/* _tick_counter_set (7EB5h): (n, value): AX = 1, or 0 when n is not 0-13 */
uint32_t timerdrv_tick_counter_set(void)
{
    enum { A_COUNTER = 4, A_VALUE = 6 };
    frame_enter();
    AX = arg(A_COUNTER);
    CX = arg(A_VALUE);
    BP = pop16();
    if (counter_at()) {
        AX = arg(A_VALUE);                          /* kept as the original: bp is the caller's here */
        ww(pDS, BX, CX);
        AX = 1;
        return near_return();
    }
    ax_zero();
    return near_return();
}

/* _tick_counter_get (7EDEh): (n) -> counter n + 2, or 0 */
uint32_t timerdrv_tick_counter_get(void)
{
    enum { A_COUNTER = 4 };
    frame_enter();
    AX = arg(A_COUNTER);
    BP = pop16();
    if (counter_at()) {
        AX = rw(pDS, BX);
        return near_return();
    }
    ax_zero();
    return near_return();
}

/* _tick_sync (7EFEh): (n): waits while counter 0 is not above n (unsigned), then clears it; AX = 0 */
uint32_t timerdrv_tick_sync(void)
{
    enum { A_TICKS = 4 };
    frame_enter();
    AX = arg(A_TICKS);
    BP = pop16();
    do
        BX = rw(pDS, DG_TICK_COUNTERS);
    while (AX >= BX);                               /* cmp ax,bx; jae */
    ax_zero();
    ww(pDS, DG_TICK_COUNTERS, AX);
    return near_return();
}

/* _tick_delay (7F17h): (n): counter 1 cleared, then waits while n is above it (signed) */
uint32_t timerdrv_tick_delay(void)
{
    enum { A_TICKS = 4 };
    frame_enter();
    AX = arg(A_TICKS);
    BP = pop16();
    BX = 0;
    ww(pDS, DG_TICK_COUNTER_1, BX);
    do
        sub16(AX, rw(pDS, DG_TICK_COUNTER_1), 0);   /* cmp ax,tick_counter_1 */
    while (!ZF && SF == OF);                        /* jg */
    return near_return();
}

/* _timeout_set (7F2Bh): (slot 0-3, limit, far handler): count 0; AX = 1, or 0 */
uint32_t timerdrv_timeout_set(void)
{
    enum { A_SLOT = 4, A_LIMIT = 6, A_HANDLER = 8 };
    frame_enter();
    BX = DG_TIMEOUT_SLOTS;
    AX = arg(A_SLOT);
    if ((int16_t)AX >= 0 && (int16_t)AX < TIMEOUT_SLOTS) {
        AX = (uint16_t)(AX * TMOSLOT_SIZE);
        BX = (uint16_t)(BX + AX);
        AX = arg(A_LIMIT);
        ww(pDS, BX + TMO_LIMIT, AX);
        ax_zero();
        ww(pDS, BX + TMO_COUNT, AX);
        push16(asm_es);                             /* les ax,[bp+a_handler] */
        AX = arg(A_HANDLER);
        SET_ES(arg(A_HANDLER + 2));
        ww(pDS, BX + TMO_HANDLER_OFF, AX);
        AX = asm_es;
        ww(pDS, BX + TMO_HANDLER_SEG, AX);
        SET_ES(pop16());
        AX = 1;
    } else {
        ax_zero();
    }
    BP = pop16();
    return near_return();
}

/* _timeout_cancel (7F65h): (slot 0-3): count and limit FFFFh; AX = 1, or 0 */
uint32_t timerdrv_timeout_cancel(void)
{
    enum { A_SLOT = 4 };
    frame_enter();
    BX = DG_TIMEOUT_SLOTS;
    AX = arg(A_SLOT);
    if ((int16_t)AX >= 0 && (int16_t)AX < TIMEOUT_SLOTS) {
        AX = (uint16_t)(AX * TMOSLOT_SIZE);
        BX = add16(BX, AX, 0);
        AX = TMO_OFF;
        ww(pDS, BX + TMO_LIMIT, AX);
        ww(pDS, BX + TMO_COUNT, AX);
        AX = 1;
    } else {
        ax_zero();
    }
    BP = pop16();
    return near_return();
}

/* ---- the PIT ---- */

/* _pit_io_delay_ret (7F99h): the bare ret every level ends in */
uint32_t timerdrv_pit_io_delay_ret(void)
{
    return near_return();
}

/* _pit_io_delay_3 (7F96h): calls the ret, then falls into it */
uint32_t timerdrv_pit_io_delay_3(void)
{
    near_call(timerdrv_pit_io_delay_ret, 0x7F99);
    return timerdrv_pit_io_delay_ret();
}

/* _pit_io_delay_2 (7F93h): calls the third level, then falls into it */
uint32_t timerdrv_pit_io_delay_2(void)
{
    near_call(timerdrv_pit_io_delay_3, 0x7F96);
    return timerdrv_pit_io_delay_3();
}

/* _pit_io_delay (7F90h): calls the second level, then falls into it */
uint32_t timerdrv_pit_io_delay(void)
{
    near_call(timerdrv_pit_io_delay_2, 0x7F93);
    return timerdrv_pit_io_delay_2();
}

/* _pit_set_divisor (7F9Ah): PIT channel 0, mode 3, divisor AX (AX = divisor >> 8 : divisor >> 8 after) */
uint32_t timerdrv_pit_set_divisor(void)
{
    push16(AX);
    AL = PIT_CMD_CH0_SQUARE;
    asm_out8(PORT_PIT_CMD, AL);
    near_call(timerdrv_pit_io_delay, 0x7FA2);
    AX = pop16();
    asm_out8(PORT_PIT_CH0, AL);
    near_call(timerdrv_pit_io_delay, 0x7FA8);
    AL = AH;
    asm_out8(PORT_PIT_CH0, AL);
    near_call(timerdrv_pit_io_delay, 0x7FAF);
    return near_return();
}

/* _pit_measure (7FB0h): channel 0's count latched once, then 25 reads of the low byte (AH) and the
   high byte (AL): a high byte below the one kept is read again, not counted; a higher one is kept
   with its low byte, an equal one keeps the higher low byte. AX = the count kept (BX, CX kept). */
uint32_t timerdrv_pit_measure(void)
{
    push16(BX);
    push16(CX);
    CX = PIT_MEASURE_READS;
    BX = 0;
    AL = PIT_CMD_CH0_LATCH;
    asm_out8(PORT_PIT_CMD, AL);
    near_call(timerdrv_pit_io_delay, 0x7FBE);
    do {
        do {
            /* cli */
            AL = asm_in8(PORT_PIT_CH0);
            AH = AL;
            near_call(timerdrv_pit_io_delay, 0x7FC6);
            AL = asm_in8(PORT_PIT_CH0);
            /* sti */
            sub8(AL, BH, 0);                        /* cmp al,bh */
        } while (CF);                               /* jb: read again */
        if (ZF) {
            sub8(BL, AH, 0);                        /* cmp bl,ah */
            if (CF) BL = AH;                        /* jae keeps BL */
        } else {
            BL = AH;
        }
        BH = AL;
    } while (--CX);
    AX = BX;
    CX = pop16();
    BX = pop16();
    return near_return();
}

/* ---- int 8 replaced ---- */

/* _timer_int8_replace (7FDEh): (rate index, far handler) into AX, DX:CX, then _tick_int8_replace */
uint32_t timerdrv_timer_int8_replace(void)
{
    enum { A_RATE = 4, A_HANDLER = 6 };
    frame_enter();
    AX = arg(A_RATE);
    DX = arg(A_HANDLER + 2);
    CX = arg(A_HANDLER);
    near_call(timerdrv_tick_int8_replace, 0x7FED);
    BP = pop16();
    return near_return();
}

/* _tick_int8_replace (7FEFh): when the driver is installed: int 8 = DX:CX, the old int 0Fh saved
   and int 0Fh = int0f_handler, the PIT at pit_div_by_rate[AX] (no range check), the flags as they
   were; DS and ES kept */
uint32_t timerdrv_tick_int8_replace(void)
{
    push16(asm_es);
    push16(asm_ds);
    push16(AX);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AL = logic8(rb(pDS, DG_TIMER_INSTALLED));
    AX = pop16();
    if (!ZF) {
        push16(asm_flags());                        /* pushf; cli */
        push16(AX);
        push16(asm_ds);
        SET_DS(DX);                                 /* int 8 = DX:CX */
        DX = CX;
        AH = DOS_SET_VECTOR;
        AL = INT_TIMER;
        asm_int(INT_DOS);
        SET_DS(pop16());
        AX = DOS_GET_VECTOR << 8 | INT_IRQ7;        /* the old int 0Fh: ES:BX */
        asm_int(INT_DOS);
        ww(pDS, DG_OLD_INT0F_OFF, BX);
        BX = asm_es;
        ww(pDS, DG_OLD_INT0F_SEG, BX);
        push16(asm_ds);
        AX = TEXT_SEG;                              /* int 0Fh = _TEXT:int0f_handler */
        SET_DS(AX);
        DX = INT0F_HANDLER;
        AH = DOS_SET_VECTOR;
        AL = INT_IRQ7;
        asm_int(INT_DOS);
        SET_DS(pop16());
        AX = pop16();
        BX = DG_PIT_DIV_BY_RATE;
        AX = (uint16_t)(AX + AX);
        BX = (uint16_t)(BX + AX);
        push16(asm_ds);
        AX = DGROUP_SEG;
        SET_DS(AX);
        AX = rw(pDS, BX);
        SET_DS(pop16());
        ww(pDS, DG_PIT_DIV_IN_USE, AX);
        near_call(timerdrv_pit_set_divisor, 0x8044);
        asm_set_flags(pop16());
    }
    SET_DS(pop16());
    SET_ES(pop16());
    return near_return();
}

/* int0f_handler (8086h): the EOI, and an iret (ip, cs, flags) */
uint32_t timerdrv_int0f_handler(void)
{
    push16(AX);
    AL = PIC_EOI;
    asm_out8(PORT_PIC_CMD, AL);
    AX = pop16();
    SP = (uint16_t)(SP + 4);
    asm_set_flags(pop16());
    return ASM_IRET;
}
