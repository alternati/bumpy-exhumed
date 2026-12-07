/* music.c: MUSIC.ASM's player (CODE_TEXT 80ACh..89E1h and 8A23h) as readable C, the two
   blit wrappers at the module's head, the device dispatchers, the song's tick handler, the timer
   start, the MIDI file parse, the track step and prime, the variable-length reader, the C entries
   (player_detect, player_set_device, player_force_device, player_play, player_playing, player_stop) and
   song_ptr_norm. The device drivers are hand-written C too: sys/musmpu.c (the MPU-401 and the PC
   speaker) and sys/musadlib.c (the AdLib); this file reaches them, and TIMER.ASM's tick channels
   and GFXBLTMM/GFXBLTMP's far blitters, through the runtime at their original addresses (glue).
   MUSIC patches no code.

   The player reads a standard MIDI file from memory: MThd (length 6, any format but 2, 1-16
   tracks, a division in ticks per quarter note), then one MTrk chunk per track. song_parse fills
   song_track_tab (cs:81CCh; per track: +0 a far pointer to its next event, +40h the delta time
   left as a dword, FFFF:FFFF when the track has ended, +80h its channel prefix) and plays the
   events at time 0; song_tick, a far handler on tick channel 0 at division * 10^6 / tempo Hz,
   counts each live track's delta down and plays the events that fall due, then replays the song
   or stops when every track has ended.

   Everything a caller can see is as the original leaves it: the registers (those the comments of
   MUSIC.ASM call lost too), the flags of each routine's last flag-setting instruction, DGROUP's
   variables (written through DS as the original addresses them), the cs: variables in CODE_TEXT,
   the song bytes read through DS:SI (lodsb/lodsw, honouring DF), the port writes of the drivers
   called, and the emulated stack: each push, the flags word song_tick pushes (asm_flags, as the
   translation did), and the return address of each internal call (the IP after the call).

   Quirks of the original kept as they are:
   - midi_read_varlen decodes one- and two-byte numbers right; a three-byte one loses bit 6 of its
     last byte (`shl ax,1` before `shl al,1`: that bit leaves AL through the carry); a four-byte one
     is garbled: `xchg dx,ax` leaves the first two bytes in AX and the last two in DX, the fourth
     byte's bit 7 is not tested, and only DL is shifted into AX.
   - song_track_step drops a data byte where a status byte should be (running status) and the
     byte after it; any status from F1h up but F7h is read as a meta event (type, one-byte length).
   - After an end of track, song_track_step reads two bytes past the meta event (lodsw).
   - song_tick's loop skips ended tracks without counting and has no bound: with a count above the
     live tracks it walks the code segment. A count of 0 or a negative one is the song's end.
   - song_start writes adlib_bank_off/seg through the caller's DS (the C's: DGROUP).
   - song_parse refuses only format 2, accepts a track count of 8000h-FFFFh (a signed test), and
     its time-0 events go to the device as they come; the replay in song_tick does not recompute
     the tick rate.
   - player_detect sets the device word to 1 (AdLib) whether or not an AdLib was found.
   - player_stop's dead code (after its retn: a pause that sets music_detect_ran and a resume that
     restarts the timer) is not reached and is left out; player_play reaches song_start by a jump,
     with player_play's stack. */
#include <stdint.h>
#include "x86/asmrt.h"

#define CS_SEG      ((uint16_t)(0x0000 + PORT_LOAD_SEG))
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* the cs: variables (CODE_TEXT offsets) */
#define CS_SONG_TRACK_TAB   0x81CC   /* 16 tracks, 4 bytes apart: */
#define TRACK_EVENT_OFF     0x00     /*   far pointer to the next event */
#define TRACK_EVENT_SEG     0x02
#define TRACK_DELTA_LO      0x40     /*   delta time left */
#define TRACK_DELTA_HI      0x42     /*   FFFFh: the track has ended */
#define TRACK_PREFIX        0x80     /*   channel prefix (meta 20h) */
#define TRACK_ENTRY_SIZE    4
#define CS_SPK_GATE_ON      0x83EE   /* byte: the speaker's gate is on */
#define CS_SPK_CUR_DIVISOR  0x83EF   /* word: the PIT divisor in use */
#define CS_SONG_PLAYS_LEFT  0x8483
#define CS_SONG_BASE_OFF    0x8485   /* far pointer to the song, for the replay */
#define CS_SONG_BASE_SEG    0x8487
#define CS_SONG_TRACKS_LIVE 0x85A1   /* tracks still playing */
#define CS_SONG_DIVISION    0x85A3   /* ticks per quarter note */
#define CS_SONG_TEMPO_LO    0x85A5   /* microseconds per quarter note, low word */
#define CS_SONG_TEMPO_HI    0x85A7   /* its high byte (read as a word: only the low byte is used) */
#define CS_MUSIC_DEV_WORD   0x85B3   /* the device */

/* DGROUP: MUSIC's .data */
#define DG_MUSIC_STATE      0x557A   /* 0 not detected, 1 detected, 2 device chosen */
#define DG_ADLIB_BANK_OFF   0x5580   /* far pointer to the AdLib patch bank */
#define DG_ADLIB_BANK_SEG   0x5582
#define DG_MUSIC_DETECT_RAN 0x5584
#define DG_MUSIC_DEV_COPY   0x5586

/* the device word */
#define MUSIC_DEV_SPEAKER   0x0000
#define MUSIC_DEV_ADLIB     0x0001
#define MUSIC_DEV_MPU       0x0004
#define MUSIC_DEV_NONE      0x8000

/* MIDI */
#define MIDI_TAG_MT         0x544D   /* 'MT' as a little-endian word */
#define MIDI_TAG_HD         0x6468   /* 'hd' */
#define MIDI_TAG_RK         0x6B72   /* 'rk' */
#define MIDI_HDR_LEN_BE     0x0600   /* the header length's low word, 6, big-endian */
#define MIDI_FORMAT_2_BE    0x0200
#define MIDI_DIV_SMPTE      0x80     /* in the division's high byte */
#define MIDI_STATUS_BIT     0x80
#define MIDI_VARLEN_MORE    0x80
#define MIDI_SYSEX          0xF0
#define MIDI_ESCAPE         0xF7
#define MIDI_META_TEMPO     0x51
#define MIDI_META_EOT       0x2F
#define MIDI_META_CHAN_PREFIX 0x20
#define SONG_MAX_TRACKS     16
#define TRACK_ENDED         0xFFFF
#define TEMPO_SCALE         0x0F42   /* 3906: 10^6 / 256, the tempo is taken >> 8 */

/* tick channels (TIMER.ASM) */
#define TICK_CHAN_SONG      0
#define TICK_CHAN_SPEAKER   1
#define SPK_TICK_HZ         100

/* routines elsewhere, reached through the runtime */
#define TICK_CHAN_START     0x7DF9   /* TIMER: bx = channel, ax = rate, dx:cx = handler */
#define TICK_CHAN_STOP      0x7E1F   /* TIMER: ax = channel */
#define GFX_SEG             0x0AB9
#define BLIT_MEM_TO_MEM_FAR  0x0A73
#define BLIT_MEM_TO_PAGE_FAR 0x0D77
#define SPK_NOTES_OFF       0x9115   /* sys/musmpu.c */
#define SPK_EV_ESCAPE       0x91CF
#define SPK_EV_SYSEX        0x91D7
#define SPK_EV_CHANNEL      0x91DF
#define SPK_TICK            0x9136
#define MPU_NOTES_OFF       0x8AD0
#define MPU_EV_ESCAPE       0x8AF6
#define MPU_EV_SYSEX        0x8B04
#define MPU_EV_CHANNEL      0x8B0D
#define MPU_DETECT          0x8A75
#define ADLIB_NOTES_OFF     0x8E2F   /* sys/musadlib.c */
#define ADLIB_EV_ESCAPE     0x8E48
#define ADLIB_EV_SYSEX      0x8E50
#define ADLIB_EV_CHANNEL    0x8E58
#define ADLIB_DETECT        0x8B2A
#define SONG_TICK           0x864C   /* this file's tick handler, installed as dx:cx */

/* the return addresses of the calls (IP after each) */
#define RET_WRAP_MEM_TO_MEM   0x80BB
#define RET_WRAP_MEM_TO_PAGE  0x80CB
#define RET_TICK_PARSE        0x8679
#define RET_TICK_SILENCE      0x867C
#define RET_TICK_CHAN_STOP    0x8699
#define RET_TICK_TRACK_STEP   0x86CB
#define RET_TIMER_CHAN_START  0x871C
#define RET_RESTART_TIMER     0x8729
#define RET_STEP_ESCAPE       0x8754
#define RET_STEP_SYSEX        0x8759
#define RET_STEP_CHANNEL      0x875E
#define RET_STEP_VARLEN       0x8799
#define RET_STEP_PTR_NORM     0x87A0
#define RET_PRIME_VARLEN      0x87B0
#define RET_PRIME_TRACK_STEP  0x87B5
#define RET_START_PARSE       0x87F9
#define RET_START_RESTART     0x8800
#define RET_PARSE_PTR_NORM    0x8861
#define RET_PARSE_PRIME       0x8889
#define RET_DETECT_MPU        0x88FE
#define RET_DETECT_ADLIB      0x890A
#define RET_FORCE_CHAN_START  0x896B
#define RET_PLAY_CHAN_STOP    0x898E
#define RET_PLAY_SILENCE      0x8992
#define RET_STOP_CHAN_STOP    0x89B4
#define RET_STOP_SILENCE      0x89B8

#define cs_rb(v)      rb(CODE_TEXT, (uint16_t)(v))
#define cs_rw(v)      rw(CODE_TEXT, (uint16_t)(v))
#define cs_wb(v, x)   wb(CODE_TEXT, (uint16_t)(v), (uint8_t)(x))
#define cs_ww(v, x)   ww(CODE_TEXT, (uint16_t)(v), (uint16_t)(x))

uint32_t player_blit_mem_to_mem(void);
uint32_t player_blit_mem_to_page(void);
uint32_t player_silence(void);
uint32_t player_song_ev_escape(void);
uint32_t player_song_ev_sysex(void);
uint32_t player_song_ev_channel(void);
uint32_t player_song_tick(void);
uint32_t player_song_timer_start(void);
uint32_t player_song_timer_restart(void);
uint32_t player_song_track_step(void);
uint32_t player_song_tracks_prime(void);
uint32_t player_song_start(void);
uint32_t player_song_parse(void);
uint32_t player_midi_read_varlen(void);
uint32_t player_detect(void);
uint32_t player_set_device(void);
uint32_t player_force_device(void);
uint32_t player_play(void);
uint32_t player_playing(void);
uint32_t player_stop(void);
uint32_t player_song_ptr_norm(void);

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* a near call to one of this file's routines: push the return address, run it (it pops it) */
static uint32_t call_near(uint32_t (*fn)(void), uint16_t retip)
{
    uint32_t c;
    push16(retip);
    c = fn();
    return c == ASM_RET ? 0 : c;
}

/* a near call to a routine of segment 0 outside this file */
static uint32_t call_text(uint16_t off, uint16_t retip)
{
    return asm_call(ASM_JMP(0x0000, off), retip);
}

static uint8_t lodsb(void)
{
    uint8_t v = rb(pDS, SI);
    SI = (uint16_t)(SI + STEP(1));
    return v;
}

static uint16_t lodsw(void)
{
    uint16_t v = rw(pDS, SI);
    SI = (uint16_t)(SI + STEP(2));
    return v;
}

static uint16_t swap16(uint16_t v) { return (uint16_t)(v << 8 | v >> 8); }

/* `inc bx` four times: the next track's entry (the flags of the last inc stay) */
static void next_track(void)
{
    BX = inc16(BX); BX = inc16(BX); BX = inc16(BX); BX = inc16(BX);
}

/* `lds si,cs:[bx]`: the track's next event */
static void track_event_load(void)
{
    SI = cs_rw(BX + TRACK_EVENT_OFF);
    SET_DS(cs_rw(BX + TRACK_EVENT_SEG));
}

/* ---- the two blit wrappers (they belong with GFXSTUBS; the port's C calls the far blitters
   directly, sys/gfxentry.c): dx:ax = the far pointer argument, then the far blitter ------------ */

static uint32_t blit_wrapper(uint16_t target, uint16_t retip)
{
    uint32_t c;
    push16(BP);
    BP = SP;
    DX = rw(pSS, (uint16_t)(BP + 6));
    AX = rw(pSS, (uint16_t)(BP + 4));
    BP = pop16();
    if ((c = asm_callf(ASM_JMP(GFX_SEG, target), CS_SEG, retip)) != 0) return c;
    return near_return();
}

/* _blit_mem_to_mem (80ACh) */
uint32_t player_blit_mem_to_mem(void) { return blit_wrapper(BLIT_MEM_TO_MEM_FAR, RET_WRAP_MEM_TO_MEM); }

/* _blit_mem_to_page (80BCh) */
uint32_t player_blit_mem_to_page(void) { return blit_wrapper(BLIT_MEM_TO_PAGE_FAR, RET_WRAP_MEM_TO_PAGE); }

/* ---- the device dispatchers ---------------------------------------------------------------- */

/* the handler of the device word for the speaker, the MPU-401 and the AdLib (tested in that
   order, `cmp`), called with the device word in *reg (the register the original loads it in);
   any other device calls nothing */
static uint32_t dev_dispatch(uint16_t *reg, const uint16_t handler[3], const uint16_t retip[3])
{
    static const uint16_t devices[3] = { MUSIC_DEV_SPEAKER, MUSIC_DEV_MPU, MUSIC_DEV_ADLIB };
    int i;
    *reg = cs_rw(CS_MUSIC_DEV_WORD);
    for (i = 0; i < 3; i++) {
        sub16(*reg, devices[i], 0);
        if (ZF) return call_text(handler[i], retip[i]);
    }
    return 0;
}

/* _music_silence (85B5h): the device's notes off. BX kept. */
uint32_t player_silence(void)
{
    static const uint16_t h[3] = { SPK_NOTES_OFF, MPU_NOTES_OFF, ADLIB_NOTES_OFF };
    static const uint16_t r[3] = { 0x85C3, 0x85CD, 0x85D7 };
    uint32_t c;
    push16(BX);
    if ((c = dev_dispatch(&BX, h, r)) != 0) return c;
    BX = pop16();
    return near_return();
}

/* _song_ev_escape (85DBh): an F7h event, DS:SI at its length byte. AX kept. */
uint32_t player_song_ev_escape(void)
{
    static const uint16_t h[3] = { SPK_EV_ESCAPE, MPU_EV_ESCAPE, ADLIB_EV_ESCAPE };
    static const uint16_t r[3] = { 0x85E8, 0x85F2, 0x85FC };
    uint32_t c;
    push16(AX);
    if ((c = dev_dispatch(&AX, h, r)) != 0) return c;
    AX = pop16();
    return near_return();
}

/* _song_ev_sysex (8600h): an F0h event. CX kept. */
uint32_t player_song_ev_sysex(void)
{
    static const uint16_t h[3] = { SPK_EV_SYSEX, MPU_EV_SYSEX, ADLIB_EV_SYSEX };
    static const uint16_t r[3] = { 0x860E, 0x8618, 0x8622 };
    uint32_t c;
    push16(CX);
    if ((c = dev_dispatch(&CX, h, r)) != 0) return c;
    CX = pop16();
    return near_return();
}

/* _song_ev_channel (8626h): a channel event (AL = status, BX = the track's entry). CX kept. */
uint32_t player_song_ev_channel(void)
{
    static const uint16_t h[3] = { SPK_EV_CHANNEL, MPU_EV_CHANNEL, ADLIB_EV_CHANNEL };
    static const uint16_t r[3] = { 0x8634, 0x863E, 0x8648 };
    uint32_t c;
    push16(CX);
    if ((c = dev_dispatch(&CX, h, r)) != 0) return c;
    CX = pop16();
    return near_return();
}

/* ---- the song's tick ----------------------------------------------------------------------- */

/* the song has ended: one play less; replay it from the start, or stop tick channel 0. Returns
   1 when the tick goes on with the tracks (CX = the new count), 0 when it stops, or the runtime's
   stop code. */
static uint32_t tick_song_end(int *go_on)
{
    uint32_t c;
    *go_on = 0;
    cs_ww(CS_SONG_PLAYS_LEFT, dec16(cs_rw(CS_SONG_PLAYS_LEFT)));
    if (ZF) {
        /* the last play: stop the channel (cli: the port's ticks are not interrupts) */
        push16(asm_ds);
        AX = DGROUP_SEG;
        SET_DS(AX);
        AX = TICK_CHAN_SONG;
        if ((c = call_text(TICK_CHAN_STOP, RET_TICK_CHAN_STOP)) != 0) return c;
        SET_DS(pop16());
        return 0;
    }
    /* parse the file again (its time-0 events are played) and silence the device; the tick rate
       is not recomputed. pushf; cli; the registers saved around it. */
    SI = cs_rw(CS_SONG_BASE_OFF);
    SET_DS(cs_rw(CS_SONG_BASE_SEG));
    push16(asm_flags());
    push16(AX); push16(BX); push16(CX); push16(DX);
    push16(SI); push16(DI); push16(asm_es); push16(BP);
    if ((c = call_near(player_song_parse, RET_TICK_PARSE)) != 0) return c;
    if ((c = call_near(player_silence, RET_TICK_SILENCE)) != 0) return c;
    BP = pop16(); SET_ES(pop16()); DI = pop16(); SI = pop16();
    DX = pop16(); CX = pop16(); BX = pop16(); AX = pop16();
    asm_set_flags(pop16());
    CX = cs_rw(CS_SONG_TRACKS_LIVE);
    *go_on = 1;
    return 0;
}

/* _song_tick (864Ch), a far handler on tick channel 0: each live track's delta time counted
   down; a track whose delta reaches 0 plays its events up to the next nonzero delta. All
   registers kept. */
uint32_t player_song_tick(void)
{
    uint32_t c;
    int go_on = 1;
    push16(AX); push16(BX); push16(CX); push16(DX); push16(SI); push16(asm_ds);
    CX = cs_rw(CS_SONG_TRACKS_LIVE);
    AX = CX;
    sub16(CX, 0, 0);
    if (ZF || SF) {                      /* no live track (or a negative count): the end */
        if ((c = tick_song_end(&go_on)) != 0) return c;
    }
    if (go_on) {
        BX = CS_SONG_TRACK_TAB;
        do {
            AX = cs_rw(BX + TRACK_DELTA_LO);
            DX = cs_rw(BX + TRACK_DELTA_HI);
            sub16(DX, TRACK_ENDED, 0);
            if (ZF) {                    /* an ended track: skipped, not counted */
                next_track();
                continue;
            }
            /* the delta minus 1, as a dword */
            AX = dec16(AX);
            sub16(AX, 0, 0);
            if (!ZF) {
                sub16(AX, 0xFFFF, 0);
                if (ZF) DX = dec16(DX);  /* the borrow */
            } else {
                sub16(DX, 0, 0);
                if (ZF) {                /* due: play the track's events */
                    track_event_load();
                    if ((c = call_near(player_song_track_step, RET_TICK_TRACK_STEP)) != 0) return c;
                    cs_ww(BX + TRACK_EVENT_OFF, SI);
                    SI = asm_ds;
                    cs_ww(BX + TRACK_EVENT_SEG, SI);
                }
            }
            cs_ww(BX + TRACK_DELTA_LO, AX);
            cs_ww(BX + TRACK_DELTA_HI, DX);
            next_track();
            CX = (uint16_t)(CX - 1);     /* loop */
            if (CX == 0) break;
        } while (1);
    }
    SET_DS(pop16()); SI = pop16(); DX = pop16(); CX = pop16(); BX = pop16(); AX = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}

/* ---- the timer ------------------------------------------------------------------------------ */

/* _song_timer_start (86E9h): rate = division * 3906 / (tempo >> 8), song_tick on tick channel 0
   (TIMER refuses a rate of 500 or more). A quotient over 65535 is a divide fault, as in DOS. All
   registers kept. */
uint32_t player_song_timer_start(void)
{
    uint32_t c;
    push16(AX); push16(BX); push16(CX); push16(DX);
    AX = cs_rw(CS_SONG_DIVISION);
    CX = TEMPO_SCALE;
    mul16(CX);                           /* dx:ax = division * 3906 */
    CX = cs_rw(CS_SONG_TEMPO_LO);
    BX = cs_rw(CS_SONG_TEMPO_HI);
    CX = (uint16_t)((BX & 0xFF) << 8 | CX >> 8);   /* cx = tempo >> 8 (bits 8-23) */
    if (asm_div16(CX) && (c = asm_divfault(0x0000, 0x8704, 2)) != 0) return c;
    CX = AX;
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = CX;                             /* the rate */
    DX = CS_SEG;                         /* dx:cx = song_tick */
    CX = SONG_TICK;
    BX = TICK_CHAN_SONG;
    if ((c = call_text(TICK_CHAN_START, RET_TIMER_CHAN_START)) != 0) return c;
    SET_DS(pop16());
    DX = pop16(); CX = pop16(); BX = pop16(); AX = pop16();
    return near_return();
}

/* _song_timer_restart (8722h): song_timer_start with BX, DX, DS, ES saved around it */
uint32_t player_song_timer_restart(void)
{
    uint32_t c;
    push16(BX); push16(DX); push16(asm_ds); push16(asm_es);
    if ((c = call_near(player_song_timer_start, RET_RESTART_TIMER)) != 0) return c;
    SET_ES(pop16()); SET_DS(pop16()); DX = pop16(); BX = pop16();
    return near_return();
}

/* ---- the track step and prime --------------------------------------------------------------- */

/* a meta event (FFh, or any status from F1h up but F7h): AL = type, AH = length. Returns 1 at an
   end of track (DX:AX = FFFF:FFFF, one live track less), else 0. */
static int track_meta(void)
{
    AX = lodsw();
    sub8(AL, MIDI_META_TEMPO, 0);
    if (ZF) {                            /* tempo: three bytes, high first */
        AL = lodsb();
        cs_wb(CS_SONG_TEMPO_HI, AL);
        AX = swap16(lodsw());
        cs_ww(CS_SONG_TEMPO_LO, AX);
        return 0;
    }
    sub8(AL, MIDI_META_EOT, 0);
    if (ZF) {                            /* end of track (the lodsw reads two bytes past it) */
        AX = lodsw();
        AX = TRACK_ENDED;
        DX = AX;
        cs_ww(CS_SONG_TRACKS_LIVE, dec16(cs_rw(CS_SONG_TRACKS_LIVE)));
        return 1;
    }
    sub8(AL, MIDI_META_CHAN_PREFIX, 0);
    if (ZF) {                            /* channel prefix, kept per track */
        AL = lodsb();
        cs_wb(BX + TRACK_PREFIX, AL);
        return 0;
    }
    CL = AH;                             /* any other: skipped (CH = 0) */
    SI = add16(SI, CX, 0);
    return 0;
}

/* _song_track_step (873Ch): plays one track's events (DS:SI at a status byte, BX = the track's
   entry) until a nonzero delta time. Out: DX:AX = that delta, DS:SI at the next event
   (normalised), or DX:AX = FFFF:FFFF at the end of the track. CX kept. */
uint32_t player_song_track_step(void)
{
    uint32_t c;
    push16(CX);
    for (;;) {
        AL = lodsb();
        logic8((uint8_t)(AL & MIDI_STATUS_BIT));
        if (ZF) {
            AL = lodsb();                /* running status: not decoded, this byte and the next dropped */
        } else {
            CH = 0;
            sub8(AL, MIDI_SYSEX, 0);
            if (SF != OF) {              /* 80h-EFh (signed below F0h): a channel event */
                if ((c = call_near(player_song_ev_channel, RET_STEP_CHANNEL)) != 0) return c;
            } else if (ZF) {             /* F0h */
                if ((c = call_near(player_song_ev_sysex, RET_STEP_SYSEX)) != 0) return c;
            } else {
                sub8(AL, MIDI_ESCAPE, 0);
                if (ZF) {                /* F7h */
                    if ((c = call_near(player_song_ev_escape, RET_STEP_ESCAPE)) != 0) return c;
                } else if (track_meta()) {
                    CX = pop16();        /* the end of the track: no pointer normalised */
                    return near_return();
                }
            }
        }
        /* the next event's delta time: zero, play it now */
        if ((c = call_near(player_midi_read_varlen, RET_STEP_VARLEN)) != 0) return c;
        if (!ZF) break;
    }
    if ((c = call_near(player_song_ptr_norm, RET_STEP_PTR_NORM)) != 0) return c;
    CX = pop16();
    return near_return();
}

/* _song_tracks_prime (87A2h): each of song_tracks_live tracks: its first delta read, its time-0
   events played, the delta and the event pointer stored. AX, BX, CX, DX, SI, DS lost. (A count
   of 0 runs 65536 times, as the original's loop.) */
uint32_t player_song_tracks_prime(void)
{
    uint32_t c;
    CX = cs_rw(CS_SONG_TRACKS_LIVE);
    BX = CS_SONG_TRACK_TAB;
    do {
        track_event_load();
        if ((c = call_near(player_midi_read_varlen, RET_PRIME_VARLEN)) != 0) return c;
        if (ZF && (c = call_near(player_song_track_step, RET_PRIME_TRACK_STEP)) != 0) return c;
        cs_ww(BX + TRACK_DELTA_LO, AX);
        cs_ww(BX + TRACK_DELTA_HI, DX);
        cs_ww(BX + TRACK_EVENT_OFF, SI);
        AX = asm_ds;
        cs_ww(BX + TRACK_EVENT_SEG, AX);
        next_track();
        CX = (uint16_t)(CX - 1);
    } while (CX != 0);
    return near_return();
}

/* ---- the MIDI file ----------------------------------------------------------------------------- */

/* _song_start (87CDh), player_play's body (reached by a jump: player_play's arguments): [bp+4] the
   song, [bp+8] the AdLib patch bank, [bp+0Ch] the play count. AX = 1 if the song started, 0 if
   the file was refused. */
uint32_t player_song_start(void)
{
    uint32_t c;
    push16(BP);
    BP = SP;
    push16(asm_es); push16(asm_ds); push16(SI); push16(DI);
    AX = rw(pSS, (uint16_t)(BP + 0x0C));
    cs_ww(CS_SONG_PLAYS_LEFT, AX);
    SI = rw(pSS, (uint16_t)(BP + 8));                 /* les si: the patch bank */
    SET_ES(rw(pSS, (uint16_t)(BP + 10)));
    ww(pDS, DG_ADLIB_BANK_OFF, SI);                   /* through the caller's DS */
    SI = asm_es;
    ww(pDS, DG_ADLIB_BANK_SEG, SI);
    SI = rw(pSS, (uint16_t)(BP + 4));                 /* lds si: the song, kept for the replay */
    SET_DS(rw(pSS, (uint16_t)(BP + 6)));
    cs_ww(CS_SONG_BASE_OFF, SI);
    AX = asm_ds;
    cs_ww(CS_SONG_BASE_SEG, AX);
    if ((c = call_near(player_song_parse, RET_START_PARSE)) != 0) return c;
    logic16(AX);
    if (!ZF) {
        if ((c = call_near(player_song_timer_restart, RET_START_RESTART)) != 0) return c;
        AX = 1;
    }
    DI = pop16(); SI = pop16(); SET_DS(pop16()); SET_ES(pop16()); BP = pop16();
    return near_return();
}

/* `cmp word ptr [si],tag` then `inc si` twice: 1 if the word is the tag */
static int header_word_is(uint16_t tag)
{
    sub16(rw(pDS, SI), tag, 0);
    if (!ZF) return 0;
    SI = inc16(SI);
    SI = inc16(SI);
    return 1;
}

static uint32_t parse_refused(void)
{
    AX = logic16(0);                     /* xor ax,ax */
    return near_return();
}

/* _song_parse (8809h): checks the MIDI file at DS:SI and fills the track table; plays the time-0
   events. AX = FFFFh if good, 0 if refused. BX, CX, DX, SI, DS lost. */
uint32_t player_song_parse(void)
{
    uint32_t c;
    if (!header_word_is(MIDI_TAG_MT) || !header_word_is(MIDI_TAG_HD)
        || !header_word_is(0) || !header_word_is(MIDI_HDR_LEN_BE))      /* the length, 6 */
        return parse_refused();
    sub16(rw(pDS, SI), MIDI_FORMAT_2_BE, 0);                            /* only format 2 refused */
    if (ZF) return parse_refused();
    SI = inc16(SI);
    SI = inc16(SI);
    AX = swap16(lodsw());                /* the track count, 1-16 (a signed test) */
    sub16(AX, 0, 0);
    if (ZF) return parse_refused();
    sub16(AX, SONG_MAX_TRACKS, 0);
    if (!ZF && SF == OF) return parse_refused();
    cs_ww(CS_SONG_TRACKS_LIVE, AX);
    AX = swap16(lodsw());                /* the division; SMPTE refused */
    logic8((uint8_t)(AH & MIDI_DIV_SMPTE));
    if (!ZF) return parse_refused();
    cs_ww(CS_SONG_DIVISION, AX);
    CX = cs_rw(CS_SONG_TRACKS_LIVE);
    BX = CS_SONG_TRACK_TAB;
    do {                                 /* each track: 'MTrk', a length below 64 KB */
        if ((c = call_near(player_song_ptr_norm, RET_PARSE_PTR_NORM)) != 0) return c;
        AX = lodsw();
        sub16(AX, MIDI_TAG_MT, 0);
        if (!ZF) return parse_refused();
        AX = lodsw();
        sub16(AX, MIDI_TAG_RK, 0);
        if (!ZF) return parse_refused();
        AX = lodsw();
        sub16(AX, 0, 0);                 /* the length's high word */
        if (!ZF) return parse_refused();
        AX = lodsw();                    /* its low word, big-endian */
        cs_ww(BX, SI);                   /* the track's first delta time */
        BX = inc16(BX); BX = inc16(BX);
        cs_ww(BX, asm_ds);
        BX = inc16(BX); BX = inc16(BX);
        AX = swap16(AX);
        SI = add16(SI, AX, 0);
        if (CF) return parse_refused();  /* a track that wraps the offset */
        CX = (uint16_t)(CX - 1);
    } while (CX != 0);
    if ((c = call_near(player_song_tracks_prime, RET_PARSE_PRIME)) != 0) return c;
    AX = 0xFFFF;
    return near_return();
}

/* _midi_read_varlen (8891h): a variable-length number (bit 7 = more) at DS:SI into DX:AX, SI past
   it, ZF set if it is 0 (the flags of `or bx,dx`). BX, CX kept. The three- and four-byte forms
   are computed as the original computes them (see the header's quirks). */
uint32_t player_midi_read_varlen(void)
{
    uint8_t b1, b2, mid, last;
    uint16_t hi;
    DX = 0;
    b1 = lodsb();
    if (!(b1 & MIDI_VARLEN_MORE)) {
        AX = b1;
    } else {
        b2 = lodsb();
        if (!(b2 & MIDI_VARLEN_MORE)) {
            AX = (uint16_t)((b1 & 0x7F) << 7 | b2);
        } else {
            mid = lodsb();
            if (!(mid & MIDI_VARLEN_MORE)) {          /* three bytes: b1 in DX, b2 b3 in AX */
                hi = b1 & 0x7F;
                last = mid; mid = b2;
            } else {                                  /* four bytes: `xchg dx,ax` leaves b1 b2 in */
                last = lodsb();                       /* AX and b3 b4 in DX: the halves swapped */
                hi = (uint16_t)((mid & 0x7F) << 7 | (last & 0x7F));
                mid = b1; last = b2;
            }
            /* shl ax,1; shl al,1: the last byte's bit 6 is lost, its bit 7 lands in bit 8 */
            AX = (uint16_t)((mid & 0x7F) << 9 | (last & 0x80) << 1 | (last & 0x3F) << 2);
            /* shr dl,1; rcr ax,1, twice: DL's two low bits into AX's top, DH untouched */
            AX = (uint16_t)(AX >> 2 | (hi & 3) << 14);
            DX = (uint16_t)((hi & 0xFF00) | (hi & 0xFF) >> 2);
        }
    }
    /* ZF from `push bx; mov bx,ax; or bx,dx; pop bx` */
    push16(BX);
    logic16((uint16_t)(AX | DX));
    BX = pop16();
    return near_return();
}

/* ---- the C entries ------------------------------------------------------------------------- */

/* _music_detect (88E5h): once only, the MPU-401 and the AdLib probed; AX = CX = the mask of the
   devices found (4 MPU-401, 1 AdLib), flags from it; FFFFh on any later call. The device word
   becomes 1 either way. DS = DGROUP. */
uint32_t player_detect(void)
{
    uint32_t c;
    CX = 0xFFFF;
    AX = rw(pDS, DG_MUSIC_STATE);
    logic16(AX);
    if (ZF) {
        AX = 1;
        ww(pDS, DG_MUSIC_STATE, AX);     /* detection done */
        CX = 0;
        ww(pDS, DG_MUSIC_DETECT_RAN, AX);
        push16(CX);
        if ((c = call_text(MPU_DETECT, RET_DETECT_MPU)) != 0) return c;
        CX = pop16();
        AX = MUSIC_DEV_MPU;
        if (!ZF) CX = logic16((uint16_t)(CX | AX));
        push16(CX);
        if ((c = call_text(ADLIB_DETECT, RET_DETECT_ADLIB)) != 0) return c;
        CX = pop16();
        AX = MUSIC_DEV_ADLIB;
        if (!ZF) CX = logic16((uint16_t)(CX | AX));
        cs_ww(CS_MUSIC_DEV_WORD, AX);    /* 1 on both paths */
        ww(pDS, DG_MUSIC_DEV_COPY, AX);
    }
    AX = CX;
    logic16(AX);
    return near_return();
}

/* player_force_device's end: AX = CX, flags from it */
static uint32_t device_return(void)
{
    AX = CX;
    logic16(AX);
    return near_return();
}

/* _music_force_device (892Fh): the lowest set bit of the mask [bp+4] becomes the device word
   (cs: and DGROUP's copy); a mask of 0 chooses the PC speaker and starts spk_tick on tick channel
   1 at 100 Hz. AX = CX = the device, flags from it. DS = DGROUP. */
uint32_t player_force_device(void)
{
    uint32_t c;
    push16(BP);
    BP = SP;
    AX = rw(pSS, (uint16_t)(BP + 4));
    BP = pop16();
    for (CX = 0;;) {                     /* CX = the number of the lowest set bit */
        AX = shr16(AX, 1);
        if (CF) break;
        CX = inc16(CX);
        sub16(CX, 16, 0);
        if (ZF) break;
    }
    if (CF) {
        AX = rcl16(0, 1);                /* 1, from the carry */
        AX = shl16(AX, CL);
    } else {                             /* no bit: the speaker */
        AX = logic16(0);
        BX = TICK_CHAN_SPEAKER;
        AX = SPK_TICK_HZ;
        DX = CS_SEG;
        CX = SPK_TICK;
        if ((c = call_text(TICK_CHAN_START, RET_FORCE_CHAN_START)) != 0) return c;
        AX = logic16(0);
        cs_wb(CS_SPK_GATE_ON, AL);       /* the gate off */
        cs_ww(CS_SPK_CUR_DIVISOR, AX);   /* no divisor programmed */
    }
    cs_ww(CS_MUSIC_DEV_WORD, AX);
    ww(pDS, DG_MUSIC_DEV_COPY, AX);
    CX = AX;
    return device_return();
}

/* _music_set_device (891Eh): player_force_device on the first call after player_detect (state
   1 -> 2), into which it falls; otherwise AX = CX = FFFFh */
uint32_t player_set_device(void)
{
    CX = 0xFFFF;
    AX = rw(pDS, DG_MUSIC_STATE);
    sub16(AX, 1, 0);
    if (!ZF) return device_return();
    AX = 2;
    ww(pDS, DG_MUSIC_STATE, AX);
    return player_force_device();
}

/* _music_play (8977h): with a music device (music_dev_copy is not 8000h), stops tick channel 0,
   silences the device and jumps to song_start with the same stack; else AX = 0. */
uint32_t player_play(void)
{
    uint32_t c;
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = rw(pDS, DG_MUSIC_DEV_COPY);
    sub16(AX, MUSIC_DEV_NONE, 0);
    AX = 0;
    if (ZF) {
        SET_DS(pop16());
        logic16(AX);
        return near_return();
    }
    AX = TICK_CHAN_SONG;
    if ((c = call_text(TICK_CHAN_STOP, RET_PLAY_CHAN_STOP)) != 0) return c;
    SET_DS(pop16());
    if ((c = call_near(player_silence, RET_PLAY_SILENCE)) != 0) return c;
    return player_song_start();
}

/* _music_playing (8999h): AX = the live tracks or, if 0, the plays left; ZF set when both are 0 */
uint32_t player_playing(void)
{
    AX = cs_rw(CS_SONG_TRACKS_LIVE);
    logic16(AX);
    if (ZF) {
        AX = cs_rw(CS_SONG_PLAYS_LEFT);
        logic16(AX);
    }
    return near_return();
}

/* _music_stop (89A8h): tick channel 0 stopped, the device silenced. (The dead code after its
   retn, 89BAh-89E1h, is left out: see the header.) */
uint32_t player_stop(void)
{
    uint32_t c;
    push16(asm_ds);
    AX = DGROUP_SEG;
    SET_DS(AX);
    AX = TICK_CHAN_SONG;
    if ((c = call_text(TICK_CHAN_STOP, RET_STOP_CHAN_STOP)) != 0) return c;
    SET_DS(pop16());
    if ((c = call_near(player_silence, RET_STOP_SILENCE)) != 0) return c;
    return near_return();
}

/* _song_ptr_norm (8A23h): DS:SI normalised (SI &= 15, DS += SI >> 4); flags of the add. AX, BX
   kept. */
uint32_t player_song_ptr_norm(void)
{
    push16(AX);
    push16(BX);
    AX = (uint16_t)(SI >> 4);
    SI = logic16((uint16_t)(SI & 15));
    BX = asm_ds;
    AX = add16(AX, BX, 0);
    SET_DS(AX);
    BX = pop16();
    AX = pop16();
    return near_return();
}
