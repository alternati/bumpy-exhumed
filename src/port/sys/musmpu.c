/* musmpu.c: MUSIC.ASM's MPU-401 and PC speaker drivers (segment 0, _TEXT) as readable C:
   offsets 872Eh-873Bh (mpu_send_run), 89E2h-8A22h (mpu_write, midi_drum_on, midi_send_msg3),
   8A3Bh-8B29h (spk_io_delay, mpu_send_ctrl_7f, mpu_detect, the MPU-401's event handlers) and
   9115h-9240h (the speaker's notes-off, tick handler, divisor and event handlers). The rest of
   MUSIC is the player (sys/music.c) and the AdLib driver (sys/musadlib.c); the glue rows
   (sys/musmpu.glue) send every call and jump to these offsets here.

   Callers: the player's dispatchers music_silence and song_ev_escape / _sysex / _channel (by the
   device word cs:music_dev_word: 0 speaker, 4 MPU-401) call the *_notes_off and *_ev_* handlers;
   music_detect calls mpu_detect; the C calls midi_drum_on (sys/sndentry.c); TIMER calls spk_tick
   (a far handler on tick channel 1, 100 Hz, installed by music_force_device).

   The MPU-401 is driven in UART mode: a byte goes to the data port 330h once bit 40h of the
   status port 331h reads clear. The speaker is PIT channel 2 (command 43h, divisor 42h), gated by
   port 61h bits 0-1; spk_tick plays the note of MIDI channel 1 or 2 in turn.

   Everything a caller can see is as the original leaves it: every register (those a routine
   keeps, and the values it leaves in those it loses), the flags of the last flag-setting
   instruction, every write to DGROUP (mpu_present) and to the cs: variables (CODE_TEXT at the
   original's offsets), every port read and write in order (a wait polls as many times as the
   original), and the emulated stack: each push, and the return address each internal near call
   pushes (the IP after the call).

   Quirks of the original kept as they are:
   - mpu_write (89E2h) polls 65536 times; on a timeout it clears mpu_present and song_tracks_live
     (the song ends) and returns with DX = 331h and AX = DGROUP.
   - mpu_send_run (872Eh) with CX = 0 sends 65536 bytes (loop); so does mpu_ev_escape (8AF6h) for a
     length of 1 (CL = length - 1 = 0) with CH = 0; the escape and sysex handlers take CH as
     the caller leaves it.
   - mpu_detect (8A75h) pushes AX, BX, CX, DX but pops DX, CX, BX, CX: CX returns the caller's AX
     (AX is reloaded from mpu_present). The acknowledge is waited for three times, the reset is
     sent once.
   - mpu_notes_off (8AD0h) sends note on, velocity 0, for notes 7Fh..1 on statuses 99h..91h:
     channel 1 (90h) and note 0 are left out.
   - spk_notes_off (9115h) clears channels 0-14 of spk_chan_note, not 15.
   - spk_tick (9136h) reads any word in spk_turn (a value above 1 restarts at 0), and reads
     spk_prog_transp and spk_divisor_tab at whatever offset the program and the note give (a
     note of 80h or more reads past the table).
   - spk_ev_channel (91DFh) skips every message but 8x, 9x and Cx as two data bytes (Dx too).
   - spk_io_delay (8A3Bh) has dead code after its retn (8A43h-8A64h: song_tracks_live cleared and
     controllers 7Bh, 79h, 07h sent with value 7Fh on the 16 channels through mpu_send_ctrl_7f):
     no path reaches it, it is left out. mpu_send_ctrl_7f (8A65h), called only from there, is
     written all the same.
   - midi_drum_on (8A07h) has a dead `mov ah,89h` (note off, channel 10) after its jump into
     midi_send_msg3: left out. */
#include <stdint.h>
#include "x86/asmrt.h"

#define DGROUP_SEG          ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* ports and their values */
#define PORT_MPU_DATA       0x330  /* MPU-401 data: MIDI bytes out, the acknowledge in */
#define PORT_MPU_CMD_STAT   0x331  /* MPU-401 command (out) and status (in) */
#define MPU_STAT_OUT_BUSY   0x40   /* status: not ready for a byte */
#define MPU_STAT_NO_DATA    0x80   /* status: nothing to read */
#define MPU_CMD_RESET       0xFF
#define MPU_CMD_UART        0x3F
#define MPU_ACK             0xFE
#define MPU_POLL_LIMIT      0x1388 /* polls in each of mpu_detect's waits */
#define PORT_PIT_CH2        0x42
#define PORT_PIT_CMD        0x43
#define PORT_SPEAKER        0x61
#define PIT_CMD_CH2_SQUARE  0xB6   /* channel 2, low then high byte, mode 3 square wave */
#define SPK_GATE_BITS       0x03   /* port 61h: PIT channel 2 gate and speaker data */
#define SPK_GATE_OFF_MASK   0xFC

/* MIDI */
#define MIDI_CHAN_MASK      0x0F
#define MIDI_STATUS_MASK    0xF0
#define MIDI_NOTE_OFF       0x80
#define MIDI_NOTE_ON        0x90
#define MIDI_PROGRAM        0xC0
#define MIDI_DATA_MAX       0x7F
#define MIDI_NOTE_ON_CH10   0x99   /* midi_drum_on's status */
#define SPK_NOTE_MIN        0x0A   /* spk_tick: a lower note is silence */
#define SPK_TAB_BIAS        0x30   /* spk_tick: added to 2 * note in spk_divisor_tab */

/* DGROUP (MUSIC's .data) */
#define MPU_PRESENT         0x557C /* word: nonzero while the MPU-401 is taken as present */

/* the cs: work area (CODE_TEXT offsets) */
#define SONG_TRACK_TAB      0x81CC /* 16 tracks; a track entry's channel prefix at +80h */
#define TRACK_PREFIX        0x80
#define SPK_CHAN_NOTE       0x83CC /* byte per MIDI channel: its note, 0 = none */
#define SPK_TURN            0x83EC /* word: 0/1, channel 1 or 2 next */
#define SPK_GATE_ON         0x83EE /* byte: nonzero while the gate is open */
#define SPK_CUR_DIVISOR     0x83EF /* word: the divisor programmed, 0 = silent */
#define SPK_PROG_TRANSP     0x83F1 /* byte per program: the transposition (2 per semitone) */
#define SPK_CHAN_PROG       0x8473 /* byte per MIDI channel: its program */
#define SPK_DIVISOR_TAB     0x8489 /* PIT divisor words */
#define SONG_TRACKS_LIVE    0x85A1 /* word: tracks still playing */

/* the return addresses of the internal calls (the IP after each call) */
#define RET_SEND_RUN_FIRST  0x8733
#define RET_SEND_RUN_LOOP   0x8739
#define RET_MSG3_STATUS     0x8A14
#define RET_MSG3_DATA1      0x8A1A
#define RET_MSG3_DATA2      0x8A20
#define RET_CTRL_STATUS     0x8A6A
#define RET_CTRL_NUMBER     0x8A6F
#define RET_CTRL_VALUE      0x8A74
#define RET_OFF_STATUS      0x8AE1
#define RET_OFF_NOTE        0x8AE6
#define RET_OFF_VELOCITY    0x8AEB
#define RET_ESCAPE_RUN      0x8B01
#define RET_SYSEX_RUN       0x8B0B
#define RET_CHANNEL_RUN     0x8B28
#define RET_TICK_DIVISOR    0x918F
#define RET_DIV_CMD         0x91C1
#define RET_DIV_LOW         0x91C7
#define RET_DIV_HIGH        0x91CE
#define RET_CHAN_PROGRAM    0x922A

#define cs_rb(v)      rb(CODE_TEXT, (v))
#define cs_wb(v, x)   wb(CODE_TEXT, (v), (x))
#define cs_rw(v)      rw(CODE_TEXT, (v))
#define cs_ww(v, x)   ww(CODE_TEXT, (v), (x))

uint32_t musmpu_mpu_send_run(void);
uint32_t musmpu_mpu_write(void);
uint32_t musmpu_midi_drum_on(void);
uint32_t musmpu_midi_send_msg3(void);
uint32_t musmpu_spk_io_delay(void);
uint32_t musmpu_mpu_send_ctrl_7f(void);
uint32_t musmpu_mpu_detect(void);
uint32_t musmpu_mpu_notes_off(void);
uint32_t musmpu_mpu_ev_escape(void);
uint32_t musmpu_mpu_ev_sysex(void);
uint32_t musmpu_mpu_ev_channel(void);
uint32_t musmpu_spk_notes_off(void);
uint32_t musmpu_spk_tick(void);
uint32_t musmpu_spk_set_divisor(void);
uint32_t musmpu_spk_ev_escape(void);
uint32_t musmpu_spk_ev_sysex(void);
uint32_t musmpu_spk_ev_channel(void);
uint32_t musmpu_spk_ev_program(void);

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

/* a near call to a routine of this file, the original's return address on the stack (they call
   nothing outside it, and all return) */
static void near_call(uint32_t (*routine)(void), uint16_t ret)
{
    push16(ret);
    routine();
}

/* lodsb */
static uint8_t lodsb(void)
{
    AL = rb(pDS, SI);
    SI = (uint16_t)(SI + STEP(1));
    return AL;
}

/* in al,dx / test al,bit / loopne: polls DX until the bit reads clear or CX runs out (CX = 0 on
   entry: 65536 polls). Returns ZF: 1 when the bit read clear (on the last poll too). */
static int mpu_poll(uint8_t bit)
{
    do {
        AL = asm_in8(DX);
        logic8((uint8_t)(AL & bit));
    } while (--CX && !ZF);
    return ZF;
}

/* ---- the MPU-401 ------------------------------------------------------------------------- */

/* _mpu_write (89E2h): AH to the data port once the status reads ready (up to 65536 polls).
   On a timeout mpu_present and song_tracks_live are cleared (CX = 0 then). AL lost; DX = 330h
   (331h on a timeout); CX kept. */
uint32_t musmpu_mpu_write(void)
{
    push16(CX);
    CX = 0;
    DX = PORT_MPU_CMD_STAT;
    if (mpu_poll(MPU_STAT_OUT_BUSY)) {
        DX = dec16(DX);                           /* the data port */
        AL = AH;
        asm_out8(DX, AL);
    } else {
        push16(asm_ds);
        AX = DGROUP_SEG;
        SET_DS(AX);
        ww(pDS, MPU_PRESENT, CX);
        SET_DS(pop16());
        cs_ww(SONG_TRACKS_LIVE, CX);
    }
    CX = pop16();
    return near_return();
}

/* _mpu_send_run (872Eh): AL, then CX bytes from DS:SI, to the MPU-401. SI past them, CX = 0;
   AX, DX lost. */
uint32_t musmpu_mpu_send_run(void)
{
    AH = AL;
    near_call(musmpu_mpu_write, RET_SEND_RUN_FIRST);
    do {
        AH = lodsb();
        near_call(musmpu_mpu_write, RET_SEND_RUN_LOOP);
    } while (--CX);
    return near_return();
}

/* _midi_send_msg3 (8A0Dh): the message AH, [bp+4], [bp+6] (the C arguments) to the MPU-401.
   DX kept, AX lost. */
uint32_t musmpu_midi_send_msg3(void)
{
    push16(BP);
    BP = SP;
    push16(DX);
    near_call(musmpu_mpu_write, RET_MSG3_STATUS);
    AH = rb(pSS, (uint16_t)(BP + 4));
    near_call(musmpu_mpu_write, RET_MSG3_DATA1);
    AH = rb(pSS, (uint16_t)(BP + 6));
    near_call(musmpu_mpu_write, RET_MSG3_DATA2);
    DX = pop16();
    BP = pop16();
    return near_return();
}

/* _midi_drum_on (8A07h), midi_drum_on(note, velocity): note on, channel 10, whatever the device:
   jumps into midi_send_msg3 with the same stack. */
uint32_t musmpu_midi_drum_on(void)
{
    AH = MIDI_NOTE_ON_CH10;
    return musmpu_midi_send_msg3();
}

/* _mpu_send_ctrl_7f (8A65h): status BH, controller BL, value 7Fh to the MPU-401 (called only
   from the dead code after spk_io_delay's retn). */
uint32_t musmpu_mpu_send_ctrl_7f(void)
{
    AH = BH;
    near_call(musmpu_mpu_write, RET_CTRL_STATUS);
    AH = BL;
    near_call(musmpu_mpu_write, RET_CTRL_NUMBER);
    AH = MIDI_DATA_MAX;
    near_call(musmpu_mpu_write, RET_CTRL_VALUE);
    return near_return();
}

/* mpu_detect's probe: the reset command once the MPU-401 takes a command, the acknowledge FEh
   (three waits for a byte to read, each byte read that is not FEh costs a wait), then the
   UART mode command. Returns 0 when it fails. */
static int mpu_probe(void)
{
    CX = MPU_POLL_LIMIT;
    DX = PORT_MPU_CMD_STAT;
    if (!mpu_poll(MPU_STAT_OUT_BUSY))
        return 0;
    AL = MPU_CMD_RESET;
    asm_out8(DX, AL);
    BX = 3;
    for (;;) {
        CX = MPU_POLL_LIMIT;
        DX = PORT_MPU_CMD_STAT;
        if (mpu_poll(MPU_STAT_NO_DATA)) {
            DX = PORT_MPU_DATA;
            AL = asm_in8(DX);
            sub8(AL, MPU_ACK, 0);
            if (ZF)
                break;
        }
        BX = dec16(BX);                           /* the reset is not sent again */
        if (ZF)
            return 0;
    }
    CX = MPU_POLL_LIMIT;
    DX = PORT_MPU_CMD_STAT;
    if (!mpu_poll(MPU_STAT_OUT_BUSY))
        return 0;
    DX = PORT_MPU_CMD_STAT;
    AL = MPU_CMD_UART;
    asm_out8(DX, AL);
    return 1;
}

/* _mpu_detect (8A75h): the probe, skipped when mpu_present is already 0; a failure clears
   mpu_present. Returns AX = mpu_present, ZF set when absent; BX, DX kept, CX = the caller's AX. */
uint32_t musmpu_mpu_detect(void)
{
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    sub16(rw(pDS, MPU_PRESENT), 0, 0);
    if (!ZF && !mpu_probe())
        ww(pDS, MPU_PRESENT, 0);
    /* mpudet_exit: kept as the original: the pops do not mirror the pushes, CX gets the AX pushed */
    DX = pop16();
    CX = pop16();
    BX = pop16();
    CX = pop16();
    AX = logic16(rw(pDS, MPU_PRESENT));
    return near_return();
}

/* _mpu_notes_off (8AD0h): note on with velocity 0 for notes 7Fh..1 on statuses 99h..91h
   (kept as the original: channel 1 and note 0 are left out). AX, BX, CX, DX kept. */
uint32_t musmpu_mpu_notes_off(void)
{
    push16(DX);
    push16(CX);
    push16(BX);
    push16(AX);
    BH = MIDI_NOTE_ON;
    BL = 9;                                       /* channels 9..1 above 90h */
    do {
        CX = MIDI_DATA_MAX;                       /* notes 7Fh..1 */
        do {
            AH = (uint8_t)(BH + BL);
            near_call(musmpu_mpu_write, RET_OFF_STATUS);
            AH = CL;
            near_call(musmpu_mpu_write, RET_OFF_NOTE);
            AH = 0;
            near_call(musmpu_mpu_write, RET_OFF_VELOCITY);
        } while (--CX);
        BL = dec8(BL);
    } while (!ZF);
    AX = pop16();
    BX = pop16();
    CX = pop16();
    DX = pop16();
    return near_return();
}

/* _mpu_ev_escape (8AF6h): F7: the length byte at DS:SI, then the bytes sent as they are (the
   first through AL, CL = length - 1 after it, CH the caller's). SI past them; AX, CX kept, DX lost. */
uint32_t musmpu_mpu_ev_escape(void)
{
    push16(AX);
    push16(CX);
    CL = lodsb();
    lodsb();
    CL = (uint8_t)(CL - 1);
    near_call(musmpu_mpu_send_run, RET_ESCAPE_RUN);
    CX = pop16();
    AX = pop16();
    return near_return();
}

/* _mpu_ev_sysex (8B04h): F0: AL (F0h), then the bytes counted by the length byte at DS:SI (into
   CL; CH the caller's, 0 from song_track_step). CX kept; AX, DX lost. */
uint32_t musmpu_mpu_ev_sysex(void)
{
    push16(CX);
    CL = rb(pDS, SI);
    SI = (uint16_t)(SI + 1);
    near_call(musmpu_mpu_send_run, RET_SYSEX_RUN);
    CX = pop16();
    return near_return();
}

/* _mpu_ev_channel (8B0Dh): the status AL (channel 0: the track's channel prefix at cs:[BX+80h]
   ORed in) and its data bytes, 1 for Cx, else 2. CX kept; AX, DX lost. */
uint32_t musmpu_mpu_ev_channel(void)
{
    push16(CX);
    logic8((uint8_t)(AL & MIDI_CHAN_MASK));
    if (ZF)
        AL = (uint8_t)(AL | cs_rb((uint16_t)(BX + TRACK_PREFIX)));
    CX = 2;
    AH = (uint8_t)(AL & MIDI_STATUS_MASK);
    sub8(AH, MIDI_PROGRAM, 0);
    if (ZF)
        CX = 1;
    near_call(musmpu_mpu_send_run, RET_CHANNEL_RUN);
    CX = pop16();
    return near_return();
}

/* ---- the PC speaker ---------------------------------------------------------------------- */

/* _spk_io_delay (8A3Bh): a loop of 4 between PIT writes. CX kept. (Its dead code is left out:
   see the header.) */
uint32_t musmpu_spk_io_delay(void)
{
    push16(CX);
    for (CX = 4; --CX != 0; )
        ;
    CX = pop16();
    return near_return();
}

/* _spk_set_divisor (91B9h): PIT channel 2, square wave, divisor AX (low byte, then high).
   AL lost. */
uint32_t musmpu_spk_set_divisor(void)
{
    push16(AX);
    AL = PIT_CMD_CH2_SQUARE;
    asm_out8(PORT_PIT_CMD, AL);
    near_call(musmpu_spk_io_delay, RET_DIV_CMD);
    AX = pop16();
    asm_out8(PORT_PIT_CH2, AL);
    near_call(musmpu_spk_io_delay, RET_DIV_LOW);
    AL = AH;
    asm_out8(PORT_PIT_CH2, AL);
    near_call(musmpu_spk_io_delay, RET_DIV_HIGH);
    return near_return();
}

/* port 61h read, masked or set, written back */
static void spk_gate(int on)
{
    AL = asm_in8(PORT_SPEAKER);
    AL = logic8((uint8_t)(on ? AL | SPK_GATE_BITS : AL & SPK_GATE_OFF_MASK));
    asm_out8(PORT_SPEAKER, AL);
}

/* _spk_notes_off (9115h): the notes of channels 0-14 cleared (kept as the original: not 15),
   the gate closed. AL = port 61h's value written; AH, BX, CX kept. */
uint32_t musmpu_spk_notes_off(void)
{
    push16(AX);
    push16(BX);
    push16(CX);
    AL = 0;
    for (BX = SPK_CHAN_NOTE, CX = 15; CX != 0; BX++, CX--)
        cs_wb(BX, AL);
    CX = pop16();
    BX = pop16();
    AX = pop16();
    AL = 0;
    cs_wb(SPK_GATE_ON, AL);
    spk_gate(0);
    return near_return();
}

/* _spk_tick (9136h), far, tick channel 1 at 100 Hz: MIDI channel 1 or 2 in turn; its note,
   transposed by its program, gives the PIT divisor (programmed when it changes) and opens the
   gate; no note (or one below 0Ah) closes it. AX, BX, CX lost. */
uint32_t musmpu_spk_tick(void)
{
    uint16_t chan;

    CX = 0;
    /* (the original loads BX with spk_chan_note here and reloads it below) */
    AX = (uint16_t)(cs_rw(SPK_TURN) + 1);
    if (AX >= 2)
        AX = 0;
    cs_ww(SPK_TURN, AX);
    AX = chan = (uint16_t)(AX + 1);               /* channel 1 or 2 */
    BX = (uint16_t)(SPK_CHAN_PROG + chan);
    CL = cs_rb(BX);
    BX = (uint16_t)(SPK_PROG_TRANSP + CL);
    CL = cs_rb(BX);                               /* CX = the program's transposition */
    CH = 0;
    BX = (uint16_t)(SPK_CHAN_NOTE + chan);
    AL = cs_rb(BX);                               /* the channel's note */
    if (AL < SPK_NOTE_MIN)
        AL = 0;
    AH = 0;
    AX = (uint16_t)(AX + AX);
    if (AX == 0) {                                /* silence: gate closed, no divisor */
        AX = 0;
        cs_wb(SPK_GATE_ON, AL);
        cs_ww(SPK_CUR_DIVISOR, AX);
        spk_gate(0);
        return far_return();
    }
    AX = (uint16_t)(AX + SPK_TAB_BIAS + CX);
    BX = (uint16_t)(SPK_DIVISOR_TAB + AX);
    AX = cs_rw(BX);                               /* the PIT divisor */
    if (AX != cs_rw(SPK_CUR_DIVISOR)) {
        push16(AX);
        near_call(musmpu_spk_set_divisor, RET_TICK_DIVISOR);
        AX = pop16();
    }
    cs_ww(SPK_CUR_DIVISOR, AX);
    AL = logic8(cs_rb(SPK_GATE_ON));
    if (ZF) {                                     /* the gate is closed: open it */
        AL = 1;
        cs_wb(SPK_GATE_ON, AL);
        spk_gate(1);
    }
    return far_return();
}

/* spk_ev_escape and spk_ev_sysex: the event skipped, SI past the length byte and its data.
   AX kept. */
static uint32_t spk_skip_event(void)
{
    push16(AX);
    lodsb();
    AH = 0;
    SI = add16(SI, AX, 0);
    AX = pop16();
    return near_return();
}

/* _spk_ev_escape (91CFh): F7 skipped */
uint32_t musmpu_spk_ev_escape(void)
{
    return spk_skip_event();
}

/* _spk_ev_sysex (91D7h): F0 skipped */
uint32_t musmpu_spk_ev_sysex(void)
{
    return spk_skip_event();
}

/* _spk_ev_program (922Ch): the program [SI] stored for channel AL & 0Fh in spk_chan_prog.
   AX lost (AH = the channel, AL = the program), BX kept, SI past the byte. */
uint32_t musmpu_spk_ev_program(void)
{
    AL = (uint8_t)(AL & MIDI_CHAN_MASK);
    AH = AL;
    AL = rb(pDS, SI);
    push16(BX);
    BX = (uint16_t)(SPK_CHAN_PROG + AH);
    CF = 0;                                       /* add bl,ah / adc bh,0: never a carry out */
    cs_wb(BX, AL);
    BX = pop16();
    SI = inc16(SI);
    return near_return();
}

/* _spk_ev_channel (91DFh): status AL, data at DS:SI, track entry BX. 9x stores the note in
   spk_chan_note[channel] (0 for velocity 0), 8x clears it, Cx goes to spk_ev_program (without
   the channel prefix); the rest is skipped as two data bytes. AX, BX kept; SI past the event. */
uint32_t musmpu_spk_ev_channel(void)
{
    push16(AX);
    push16(BX);
    AH = (uint8_t)(AL & MIDI_STATUS_MASK);
    sub8(AH, MIDI_PROGRAM, 0);
    if (ZF) {
        near_call(musmpu_spk_ev_program, RET_CHAN_PROGRAM);
    } else {
        if ((AL & MIDI_CHAN_MASK) == 0)
            AL = (uint8_t)(AL | cs_rb((uint16_t)(BX + TRACK_PREFIX)));
        AH = (uint8_t)(AL & MIDI_CHAN_MASK);
        BX = (uint16_t)(SPK_CHAN_NOTE + AH);      /* the channel's byte */
        AL = (uint8_t)(AL & MIDI_STATUS_MASK);
        sub8(AL, MIDI_NOTE_ON, 0);
        if (ZF) {
            AH = lodsb();                         /* the note */
            lodsb();                              /* the velocity */
            sub8(AL, 0, 0);
            if (!ZF)
                AL = AH;                          /* velocity 0: AL = 0, no note */
            cs_wb(BX, AL);
        } else {
            sub8(AL, MIDI_NOTE_OFF, 0);
            lodsb();
            lodsb();
            if (ZF) {
                AL = logic8(0);
                cs_wb(BX, AL);
            }
        }
    }
    BX = pop16();
    AX = pop16();
    return near_return();
}
