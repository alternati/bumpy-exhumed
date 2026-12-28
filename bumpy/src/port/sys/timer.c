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
#include <time.h>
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

void sound_frame(unsigned long ticks);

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
    sound_frame(ticks);         /* sys/sound.c: the devices' clock is the ticks; renders up to here */
    {   /* BUMPY_TICKS=1: every 10,000th tick, the tick and counter 0 (TIMER.ASM's channel 1 has run) */
        static int trace = -1;
        if (trace < 0) trace = getenv("BUMPY_TICKS") != NULL;
        if (trace && ticks % 10000 == 0) fprintf(stderr, "bumpy: tick %lu, counter 0 = %u\n", ticks, dgw(TICK_COUNTERS));
    }
}

/* Called once a frame wait (gfxentry.c's vsync_wait). Under record or replay: the ticks of one
   70 Hz frame, so the tick order is the recording's. In plain play: the ticks the host's
   clock says are due (timer_poll), 500 a second whatever the frame rate, so the music and the effects keep
   their tempo; still only on the game's thread. At most 250 at once (a stall is not caught up). */
int timer_session;                      /* main.c: --record or --replay was given (rp_request itself is also
                                           set in plain play, by the black box) */

static uint64_t host_ms(void)
{
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (uint64_t)t.tv_sec * 1000u + (uint64_t)(t.tv_nsec / 1000000);
}

/* Plain play: the ticks due by the host's clock. Called from the frame wait and from the game's
   polls (key_down, joy_test, music_playing: sys/input.c, sys/sndentry.c), since the title and the
   map wait for a key without a frame wait and the original's interrupt ticks there too. Nothing
   under record or replay. */
void timer_poll(void)
{
    static uint64_t t0, done;
    uint64_t due, n;
    if (!installed || timer_session) return;
    if (!t0) t0 = host_ms();
    due = (host_ms() - t0) / 2;
    n = due - done;
    if (n > 250) { done = due - 250; n = 250; }
    while (n-- > 0) { timer_tick(); done++; }
}

/* The title's music. title_music (GAME.C) waits in a loop of music_playing and joy_test
   with no frame wait, so under record or replay, where the ticks go by the frame, its tune never
   moved (sessions 8 and 10 gave the same AdLib writes). Under record or replay one tick is run
   every MUSIC_POLLS_PER_TICK calls of music_playing: session 10's recording has 2,443,248 polls
   (one music_playing and one joy_test a turn) in its 60 s on the title, 41 turns a 500 Hz tick on
   the machine it was recorded on. The replay DOS build does the same with RPSOUND
   (src/replay/RPSOUND.C's rp_music_playing). Plain play: the host's clock, as before. */
#define MUSIC_POLLS_PER_TICK 41
void timer_music_poll(void)
{
    static unsigned polls;
    if (!timer_session) { timer_poll(); return; }
    if (installed && ++polls >= MUSIC_POLLS_PER_TICK) { polls = 0; timer_tick(); }
}

void port_pause_wait(void);         /* the runtime's sys/pit.c */

void timer_frame(void)
{
    port_pause_wait();              /* The frame wait is BUMPY's clock read: a pause waits here, and an
                                       input script's "fault" event (the black box's check) faults here, on
                                       the game's thread */
    if (!installed) return;
    if (timer_session) {
        frame_acc += TICK_BASE_HZ;
        while (frame_acc >= FRAME_HZ) { frame_acc -= FRAME_HZ; timer_tick(); }
    } else timer_poll();
}
