/* timer.c: TIMER.ASM's interrupt for the port (docs/PORT.md, M5; M3's empty install before).
   The original hooks int 8 at 500 Hz; each tick adds each of the six channels' rates to their
   accumulators and runs the handler of each channel that reaches 500 (TIMER.ASM's _timer_int8, last
   queued first). The channel table, the counters, the timeout slots and the handlers are the
   translated TIMER, SPEAKER and MUSIC (x86/timer.c, speaker.c, music.c): this file only installs the
   channels and drives the tick.

   The tick order is fixed: the port ticks only from the game's frame wait (vsync_wait, gfxentry.c),
   500 ticks for every 70 frames (a 70 Hz VGA frame), spread evenly; never from a host thread. A replay
   therefore runs every handler at the same place in the game's code each time. DOS's ticks come at
   other places (the PIT is not the frame), so what the handlers write must not reach a dump; with
   the sessions' sound off, they write only the tick counters, which no game code reads.

   Channel 0, the chain to the BIOS's own int 8 (tick_chain_old_int8), is left off: the port has no
   BIOS clock to keep. Channel 1, the counters (tick_counters_tick, 50 a second), is set as the
   original's install sets it. timer_remove stops the tick; the vector the original restores does
   not exist here. */
#include <stdio.h>
#include <stdlib.h>
#include "x86/asmrt.h"
#include "port.h"
#include "portgame.h"
#include "asmgame.h"

#define DGROUP_SEG ((uint16_t)(PORT_DGROUP_PARA + PORT_LOAD_SEG))
#define TEXT_SEG ((uint16_t)(0x0000 + PORT_LOAD_SEG))
enum {
    TICK_CHANNELS = 0x549C,     /* DGROUP: 6 channels of 8 bytes: rate, accumulator, handler seg, off */
    TICK_COUNTERS = 0x54F6,     /* 16 words */
    TIMEOUT_SLOTS = 0x5516,     /* 16 words, FFFFh = off */
    TICK_SLOT_SET = 0x7E62,     /* _TEXT: BX channel, AX rate, DX:CX handler */
    TIMER_CHAN_STOP = 0x7E18,   /* _TEXT: the C entry, channel on the stack */
    TICK_COUNTERS_TICK = 0x7E80,/* _TEXT: channel 1's handler */
    TICK_BASE_HZ = 500, FRAME_HZ = 70, NCHAN = 6
};

static int installed;
static unsigned frame_acc;     /* ticks owed, in 1/70ths */
static unsigned long ticks;    /* ticks run since install (for a trace) */

static uint16_t dgw(uint16_t off) { return (uint16_t)(asm_dg_read(off) | asm_dg_read((uint16_t)(off + 1)) << 8); }
static void dgww(uint16_t off, uint16_t v) { asm_dg_write(off, (uint8_t)v); asm_dg_write((uint16_t)(off + 1), (uint8_t)(v >> 8)); }

static void slot_set(uint16_t ch, uint16_t rate, uint16_t seg, uint16_t off)
{
    BX = ch; AX = rate; DX = seg; CX = off;
    bumpy_c_call(TICK_SLOT_SET);
}

void timer_install(void)
{
    uint16_t i;
    if (installed) return;
    for (i = NCHAN; i-- > 0;) slot_set(i, 0, 0, 0);
    for (i = 0; i < 16; i++) dgww((uint16_t)(TICK_COUNTERS + 2 * i), 0);
    for (i = 0; i < 16; i++) dgww((uint16_t)(TIMEOUT_SLOTS + 2 * i), 0xFFFF);
    slot_set(1, 50, TEXT_SEG, TICK_COUNTERS_TICK);
    installed = 1; frame_acc = 0; ticks = 0;
}

void timer_remove(void) { installed = 0; }

void timer_chan_stop(int chan)
{
    push16((uint16_t)chan); bumpy_c_call(TIMER_CHAN_STOP); SP = (uint16_t)(SP + 2);
}

/* One 500 Hz tick: TIMER.ASM's int 8 loop, then the queued handlers, the last queued first. */
static void timer_tick(void)
{
    uint16_t seg[NCHAN], off[NCHAN];
    int n = 0, c;
    for (c = 0; c < NCHAN; c++) {
        uint16_t b = (uint16_t)(TICK_CHANNELS + 8 * c);
        int16_t a = (int16_t)(dgw(b) + dgw((uint16_t)(b + 2)));
        if (a >= TICK_BASE_HZ) {
            a = (int16_t)(a - TICK_BASE_HZ);
            seg[n] = dgw((uint16_t)(b + 4)); off[n] = dgw((uint16_t)(b + 6)); n++;
        }
        dgww((uint16_t)(b + 2), (uint16_t)a);
    }
    while (n-- > 0) {
        struct asm_state s;
        asm_save(&s);
        SET_DS(DGROUP_SEG);
        asm_run_far((uint16_t)(seg[n] - PORT_LOAD_SEG), off[n]);   /* the table holds the relocated segment; modules are by EXE paragraph */
        asm_restore(&s);
    }
    ticks++;
    {   /* BUMPY_TICKS=1: every 10,000th tick, the tick and counter 0 (TIMER.ASM's channel 1 has run) */
        static int trace = -1;
        if (trace < 0) trace = getenv("BUMPY_TICKS") != NULL;
        if (trace && ticks % 10000 == 0) fprintf(stderr, "bumpy: tick %lu, counter 0 = %u\n", ticks, dgw(TICK_COUNTERS));
    }
}

/* Called once a frame wait (gfxentry.c's vsync_wait): the ticks of one 70 Hz frame. */
void timer_frame(void)
{
    if (!installed) return;
    frame_acc += TICK_BASE_HZ;
    while (frame_acc >= FRAME_HZ) { frame_acc -= FRAME_HZ; timer_tick(); }
}
