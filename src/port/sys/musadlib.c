/* musadlib.c: MUSIC.ASM's AdLib (OPL2) driver (CODE_TEXT 8B2Ah..9114h and 9241h..927Bh) as readable
   C, detection (the timer probe), the reset, the patch bank and the 30-byte patches, the
   notes, the channel events the player hands the AdLib, and adlib_sfx. The rest of MUSIC (the
   player, sys/music.c; the MPU-401 and speaker drivers, sys/musmpu.c) reaches these routines through
   the glue rows of sys/musadlib.glue at their original offsets, and this file calls nothing outside
   its own part.

   The OPL2 is reached through two ports: 388h, the register select (and, read, the status), and
   389h, the value. adlib_write keeps a copy of every value written in the cs: shadow
   adlib_reg_shadow (256 bytes, one per register, CODE_TEXT 80CCh), and adlib_note and the 8x event
   read it back. The bank (music_play's second argument, DGROUP adlib_bank_off/seg) is an AdLib .BNK
   image: word +0Ch the offset of its 12-byte entries (the first word of each the patch's index),
   word +10h the offset of its 30-byte patches (struct OPLPATCH below).

   Everything a caller can see is left as the original leaves it: every register (the ones each
   routine keeps and the values it leaves in the ones it loses), the flags of the last
   flag-setting instruction, every write to the shadow, DGROUP and cs:sfx_note_buf, every OUT and
   every IN in order (adlib_write's 6 + 35 status reads are its delay, and are reads all the same),
   and the emulated stack: each push, the flags adlib_write's pushf saves (asm_flags(), as the
   translation pushes them), and the return address of each near call.

   Quirks of the original kept as they are (each commented where it is):
   - adlib_note's level uses DH without loading it (9095h): the level is 20h - ((DH - velocity) >> 4)
     & 3Fh with the caller's DH, so from the song events (DX 0) a louder note is quieter.
   - adlib_note does not check the note against the 96-entry tables (90C9h): notes 96 and up read
     past octavetab into semitonetab and past semitonetab into the DGROUP bytes after it; a note
     below 12 gives block -1, masked to 7.
   - adlib_load_patch computes the key scale bits as (x >> 2) & 0C0h, always 0 (8C14h).
   - adlib_notes_off keys off voices 1-9, not 0-8 (8E2Fh): voice 0 stays on, and voice 9 reads the
     byte after _adlib_op_ofs (59h, fnumtab's first) and writes registers 9Ch, A9h and B9h.
   - a percussion patch (its byte 0 nonzero) is written to operator 1 whatever the voice.
   - the channel event takes channels 0-8 as the voices; channel 0 is replaced by the track's channel
     prefix (song_track_tab + 80h) before that test.
   - adlib_detect's dead code after its retn is left out (8B46h-8B6Ah: patches 1-6 loaded on
     voices 0-5 through adlib_program, then retn; nothing jumps there). */
#include <stdint.h>
#include "x86/asmrt.h"

#define CODE_SEG    ((uint16_t)(0x0000 + PORT_LOAD_SEG))
#define DGROUP_SEG  ((uint16_t)(0x103B + PORT_LOAD_SEG))

/* ports and the values the probe writes and expects */
#define PORT_ADLIB_ADDR      0x388  /* register select; read: the status */
#define PORT_ADLIB_DATA      0x389  /* the value */
#define ADLIB_ADDR_DELAY     6      /* status reads after the register number */
#define ADLIB_DATA_DELAY     35     /* status reads after the value */
#define PROBE_DELAY          0xC7   /* status reads of the probe's wait (199, then the second status) */
#define OPL_STAT_TIMER_MASK  0xE0   /* the status's three timer bits */
#define OPL_STAT_T1_EXPIRED  0xC0   /* interrupt and timer 1 flags: timer 1 ran out */

/* OPL2 registers (+ voice, or + operator offset; the carrier's are +3) and their fields */
#define OPL_REG_TIMER1       0x02
#define OPL_REG_TIMER_CTRL   0x04
#define OPL_REG_KBD_SPLIT    0x08
#define OPL_REG_CHAR         0x20   /* multiplier | tremolo, vibrato, sustained, KSR bits */
#define OPL_REG_LEVEL        0x40   /* key scale level | total level */
#define OPL_REG_ATTACK_DECAY 0x60
#define OPL_REG_SUSTAIN_REL  0x80
#define OPL_REG_FNUM_LO      0xA0
#define OPL_REG_KEY_BLOCK    0xB0   /* F-number bits 8-9 | block << 2 | key on */
#define OPL_REG_RHYTHM       0xBD
#define OPL_REG_FEEDBACK     0xC0
#define OPL_REG_WAVEFORM     0xE0
#define OPL_CARRIER          3      /* the carrier's operator is the modulator's + 3 */
#define OPL_TMR_MASK_BOTH    0x60
#define OPL_TMR_RESET_FLAGS  0x80
#define OPL_TMR_START_T1     0x21
#define OPL_TMR_RESET_VALUE  0x06   /* what adlib_reset leaves in register 04h */
#define OPL_LEVEL_SILENT     0xFF
#define OPL_NIBBLE_MASK      0x0F
#define OPL_LEVEL_MASK       0x3F
#define OPL_KSL_MASK         0xC0
#define OPL_CHAR_TREMOLO     0x80
#define OPL_CHAR_VIBRATO     0x40
#define OPL_CHAR_SUSTAINED   0x20
#define OPL_CHAR_KSR         0x10
#define OPL_KEY_ON           0x20
#define OPL_BLOCK_MASK       0x07
#define OPL_FNUM_MASK        0x03FF
#define OPL_LAST_VOICE       8      /* channels 0-8 have a voice */
#define OPL_PERC_OPERATOR    1      /* a percussion patch's operator offset */
#define LEVEL_BASE           0x20   /* adlib_note's level: 20h - attenuation */

/* MIDI */
#define MIDI_CHAN_MASK       0x0F
#define MIDI_STATUS_MASK     0xF0
#define MIDI_NOTE_OFF        0x80
#define MIDI_NOTE_ON         0x90
#define MIDI_PROGRAM         0xC0

/* cs: variables (CODE_TEXT offsets) */
#define ADLIB_REG_SHADOW     0x80CC /* 256 bytes: the last value written to each register */
#define TRACK_PREFIX         0x80   /* song_track_tab entry (BX) + 80h: the track's channel prefix */
#define SFX_NOTE_BUF         0x9272 /* adlib_sfx's note and velocity bytes (10 bytes, 2 used) */

/* DGROUP variables */
#define ADLIB_PRESENT        0x557E /* word */
#define ADLIB_BANK_OFF       0x5580 /* far pointer to the patch bank: offset, */
#define ADLIB_BANK_SEG       0x5582 /* segment */
#define ADLIB_OP_OFS         0x5593 /* 9 bytes: each voice's operator offset */
#define FNUMTAB              0x559C /* 12 words: F-number of each semitone */
#define OCTAVETAB            0x55B4 /* 96 bytes: block of each note */
#define SEMITONETAB          0x5614 /* 96 bytes: semitone of each note */

/* the patch bank's header words, and the size of an entry and of a patch */
#define BANK_LIST_OFS        0x0C
#define BANK_PATCHES_OFS     0x10
#define BANK_ENTRY_SIZE      12
#define OPLPATCH_SIZE        30

/* OPLPATCH, one byte per field: the modulator's, then the carrier's (same order, +0Dh), then the
   two waveforms. A nonzero flag byte sets its bit. */
enum {
    PATCH_PERCUSSION    = 0x00, /* nonzero: a percussion patch (the short form, operator 1) */
    PATCH_MOD_KSL       = 0x02,
    PATCH_MOD_MULT      = 0x03,
    PATCH_MOD_FEEDBACK  = 0x04,
    PATCH_MOD_ATTACK    = 0x05,
    PATCH_MOD_SUSTAIN   = 0x06,
    PATCH_MOD_SUSTAINED = 0x07,
    PATCH_MOD_DECAY     = 0x08,
    PATCH_MOD_RELEASE   = 0x09,
    PATCH_MOD_LEVEL     = 0x0A,
    PATCH_MOD_TREMOLO   = 0x0B,
    PATCH_MOD_VIBRATO   = 0x0C,
    PATCH_MOD_KSR       = 0x0D,
    PATCH_MOD_CONNECT   = 0x0E, /* bit 0, inverted: the voice's connection */
    PATCH_CAR_KSL       = 0x0F,
    PATCH_CAR_MULT      = 0x10,
    PATCH_CAR_ATTACK    = 0x12,
    PATCH_CAR_SUSTAIN   = 0x13,
    PATCH_CAR_SUSTAINED = 0x14,
    PATCH_CAR_DECAY     = 0x15,
    PATCH_CAR_RELEASE   = 0x16,
    PATCH_CAR_LEVEL     = 0x17,
    PATCH_CAR_TREMOLO   = 0x18,
    PATCH_CAR_VIBRATO   = 0x19,
    PATCH_CAR_KSR       = 0x1A,
    PATCH_MOD_WAVE      = 0x1C,
    PATCH_CAR_WAVE      = 0x1D
};

/* adlib_note's stack arguments ([bp+n]), pushed voice first */
enum { A_KEYON = 4, A_VELOCITY = 6, A_NOTE = 8, A_VOICE = 0x0A };
/* adlib_sfx's */
enum { A_SFX_PATCH = 4, A_SFX_NOTE = 6, A_SFX_VELOCITY = 8 };

#define GLUE(seg, off, fn, name) uint32_t fn(void);
#include "musadlib.glue"
#undef GLUE

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* a near call to a routine of this part (none calls outside it), the original's return address
   on the stack */
static void near_call(uint32_t (*routine)(void), uint16_t ret)
{
    push16(ret);
    routine();
}

/* lodsb */
static void lodsb(void)
{
    AL = rb(pDS, SI);
    SI = (uint16_t)(SI + STEP(1));
}

/* the shadow's byte of register reg, read as the original does: push ds, push bx; DS = the code
   segment, BX = adlib_reg_shadow + reg; mov al,[bx]; pop bx, pop ds */
static void shadow_read(uint8_t reg)
{
    push16(asm_ds);
    push16(BX);
    AL = rb(CODE_TEXT, (uint16_t)(ADLIB_REG_SHADOW + reg));
    BX = pop16();
    SET_DS(pop16());
}

/* ---- the chip ---------------------------------------------------------------------------------- */

/* _adlib_write (9007h): value AL to register AH, the copy to the shadow, the status read as the
   delay after each OUT; interrupts off meanwhile (the port's timer ticks only between routines).
   All registers and flags kept. */
uint32_t musadlib_adlib_write(void)
{
    int i;
    push16(asm_flags());                          /* pushf; cli */
    push16(AX);
    push16(DX);
    push16(asm_ds);
    push16(BX);
    wb(CODE_TEXT, (uint16_t)(ADLIB_REG_SHADOW + AH), AL);
    BX = pop16();
    SET_DS(pop16());
    /* the reads go to AL, swapped with AH around them (xchg al,ah); the pops below give AX back */
    DX = PORT_ADLIB_ADDR;
    asm_out8(DX, AH);                             /* the register number */
    for (i = 0; i < ADLIB_ADDR_DELAY; i++)
        (void)asm_in8(DX);
    DX = PORT_ADLIB_DATA;
    asm_out8(DX, AL);                             /* the value */
    DX = PORT_ADLIB_ADDR;
    for (i = 0; i < ADLIB_DATA_DELAY; i++)
        (void)asm_in8(DX);
    DX = pop16();
    AX = pop16();
    asm_set_flags(pop16());                       /* popf */
    return near_return();
}

/* _adlib_status (9056h): AL = the status port. Keeps DX and the flags. */
uint32_t musadlib_adlib_status(void)
{
    push16(DX);
    AL = asm_in8(PORT_ADLIB_ADDR);
    DX = pop16();
    return near_return();
}

/* register reg = value, through adlib_write (AX lost as the original's mov ax does) */
static void write_reg(uint8_t reg, uint8_t value, uint16_t ret)
{
    AX = (uint16_t)(reg << 8 | value);
    near_call(musadlib_adlib_write, ret);
}

/* _adlib_probe (8FB6h): the timer test. Timers masked and their flags reset, a first status read;
   timer 1 started with count FFh, 199 status reads as the wait, a second status; timers masked and
   reset again. An OPL2 answers when the first status & E0h is 0 and the second's is C0h: ZF clear
   (AH 1), else ZF set. Keeps AX, CX, DX. */
uint32_t musadlib_adlib_probe(void)
{
    push16(AX);
    push16(CX);
    push16(DX);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_MASK_BOTH, 0x8FBF);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_RESET_FLAGS, 0x8FC5);
    near_call(musadlib_adlib_status, 0x8FC8);     /* the first status */
    push16(AX);
    write_reg(OPL_REG_TIMER1, 0xFF, 0x8FCF);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_START_T1, 0x8FD5);
    CX = PROBE_DELAY;
    do
        near_call(musadlib_adlib_status, 0x8FDB);
    while (--CX);                                 /* loop */
    near_call(musadlib_adlib_status, 0x8FE0);     /* the second status */
    push16(AX);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_MASK_BOTH, 0x8FE7);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_RESET_FLAGS, 0x8FED);
    AX = pop16();                                 /* AL = the second status */
    DX = pop16();                                 /* DL = the first */
    AH = 0;
    AL = logic8((uint8_t)(AL & OPL_STAT_TIMER_MASK));
    DL = logic8((uint8_t)(DL & OPL_STAT_TIMER_MASK));
    sub8(AL, OPL_STAT_T1_EXPIRED, 0);
    if (ZF) {
        sub8(DL, 0, 0);
        if (ZF)
            AH = 1;
    }
    logic8(AH);                                   /* and ah,ah: ZF clear when present */
    DX = pop16();
    CX = pop16();
    AX = pop16();
    return near_return();
}

/* _adlib_reset (8EEBh): every operator's total level FFh (silent), the modulators' then the
   carriers'; registers 01h-3Fh and 60h-F5h zeroed; register 04h = 06h; BDh = 0 (rhythm mode off).
   Keeps AX; the flags are those of the last cmp ah,0F6h. */
uint32_t musadlib_adlib_reset(void)
{
    static const uint8_t op_ofs[9] = { 0x00, 0x01, 0x02, 0x08, 0x09, 0x0A, 0x10, 0x11, 0x12 };
    int i;
    push16(AX);
    for (i = 0; i < 18; i++) {
        push16(AX);
        AH = (uint8_t)(OPL_REG_LEVEL + op_ofs[i % 9] + (i < 9 ? 0 : OPL_CARRIER));
        AL = OPL_LEVEL_SILENT;
        near_call(musadlib_adlib_write, (uint16_t)(0x8EF4 + 9 * i));
        AX = pop16();
    }
    AX = 0x0100;                                  /* registers 01h-3Fh = 0 */
    do {
        near_call(musadlib_adlib_write, 0x8F94);
        AH++;
    } while (sub8(AH, 0x40, 0), !ZF);
    AX = 0x6000;                                  /* registers 60h-F5h = 0 */
    do {
        near_call(musadlib_adlib_write, 0x8FA1);
        AH++;
    } while (sub8(AH, 0xF6, 0), !ZF);
    write_reg(OPL_REG_TIMER_CTRL, OPL_TMR_RESET_VALUE, 0x8FAE);
    write_reg(OPL_REG_RHYTHM, 0, 0x8FB4);
    AX = pop16();
    return near_return();
}

/* _adlib_detect (8B2Ah): adlib_present = 1, then the probe: present, the chip reset; absent,
   adlib_present = 0. Returns AX = adlib_present, ZF set when absent. (Dead code after its retn,
   left out: patches 1-6 on voices 0-5.) */
uint32_t musadlib_adlib_detect(void)
{
    AX = 1;
    ww(pDS, ADLIB_PRESENT, AX);
    near_call(musadlib_adlib_probe, 0x8B33);
    if (ZF)
        ww(pDS, ADLIB_PRESENT, 0);
    else
        near_call(musadlib_adlib_reset, 0x8B38);
    AX = logic16(rw(pDS, ADLIB_PRESENT));
    return near_return();
}

/* ---- patches ----------------------------------------------------------------------------------- */

/* the patch's byte at field (DS:[BX+DI+field]) */
static uint8_t patch(unsigned field)
{
    return rb(pDS, (uint16_t)(BX + DI + field));
}

/* writes DH to register DL as adlib_load_patch does: push ax; mov ah,dl; mov al,dh; call; pop ax */
static void write_field(uint16_t ret)
{
    push16(AX);
    AH = DL;
    AL = DH;
    near_call(musadlib_adlib_write, ret);
    AX = pop16();
}

/* register base + operator AL: the total level and the key scale bits ((ksl >> 2) & 0C0h, always 0:
   kept as the original) */
static void field_level(uint8_t base, unsigned level, unsigned ksl, uint16_t ret)
{
    DL = (uint8_t)(AL + base);
    DH = (uint8_t)(patch(level) & OPL_LEVEL_MASK);
    AH = (uint8_t)((patch(ksl) >> 2) & OPL_KSL_MASK);
    DH = logic8((uint8_t)(DH | AH));
    write_field(ret);
}

/* register base + operator AL: high nibble << 4 | low nibble (attack/decay, sustain/release) */
static void field_nibbles(uint8_t base, unsigned high, unsigned low, uint16_t ret)
{
    DL = (uint8_t)(AL + base);
    DH = (uint8_t)((patch(high) & OPL_NIBBLE_MASK) << 4);
    AH = (uint8_t)(patch(low) & OPL_NIBBLE_MASK);
    DH = logic8((uint8_t)(DH | AH));
    write_field(ret);
}

/* register base + operator AL: the multiplier and the four flag bits (each flag byte is read
   into AH and tested) */
static void field_char(uint8_t base, unsigned mult, unsigned trem, unsigned vib, unsigned sus,
                       unsigned ksr, uint16_t ret)
{
    static const uint8_t bit[4] = { OPL_CHAR_TREMOLO, OPL_CHAR_VIBRATO, OPL_CHAR_SUSTAINED, OPL_CHAR_KSR };
    unsigned flag[4];
    int i;
    flag[0] = trem; flag[1] = vib; flag[2] = sus; flag[3] = ksr;
    DL = (uint8_t)(AL + base);
    DH = logic8((uint8_t)(patch(mult) & OPL_NIBBLE_MASK));
    for (i = 0; i < 4; i++) {
        AH = logic8(patch(flag[i]));
        if (!ZF)
            DH = logic8((uint8_t)(DH | bit[i]));
    }
    write_field(ret);
}

/* register base + operator AL: a waveform (2 bits) */
static void field_wave(uint8_t base, unsigned wave, uint16_t ret)
{
    DL = (uint8_t)(AL + base);
    DH = logic8((uint8_t)(patch(wave) & 3));
    write_field(ret);
}

/* _adlib_load_patch (8BC8h): the 30-byte patch at DS:[BX+DI] on voice AL. Register 08h = 0 first.
   A melodic patch: C0h + voice (feedback << 1 | the connection bit inverted), then for the
   modulator (operator offset _adlib_op_ofs[voice]) 40h, 60h, 80h, 20h, for the carrier (+3) 43h,
   63h, 83h, 23h, then the waveforms E0h, E3h. A percussion patch: the modulator's 40h, 60h, 80h, 20h
   fields on operator 1 (41h, 61h, 81h, 21h). Keeps AX, BX, CX, DX. */
uint32_t musadlib_adlib_load_patch(void)
{
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    push16(AX);
    AH = OPL_REG_KBD_SPLIT;
    AL = 0;
    near_call(musadlib_adlib_write, 0x8BD4);
    AX = pop16();
    DH = logic8(patch(PATCH_PERCUSSION));
    if (ZF) {
        /* C0h + voice: feedback (3 bits) << 1 | connection (bit 0, inverted) */
        DL = (uint8_t)(AL + OPL_REG_FEEDBACK);
        DH = (uint8_t)((patch(PATCH_MOD_FEEDBACK) & 7) << 1);
        AH = (uint8_t)((patch(PATCH_MOD_CONNECT) & 1) ^ 1);
        DH = logic8((uint8_t)(DH | AH));
        write_field(0x8BFE);
        AH = logic8(0);
        /* AL = the voice's operator offset: _adlib_op_ofs[voice], read with DS = DGROUP */
        push16(asm_ds);
        push16(DI);
        CX = DGROUP_SEG;
        SET_DS(CX);
        DI = (uint16_t)(ADLIB_OP_OFS + AX);
        AL = rb(pDS, DI);
        DI = pop16();
        SET_DS(pop16());
        field_level(OPL_REG_LEVEL, PATCH_MOD_LEVEL, PATCH_MOD_KSL, 0x8C30);
        field_nibbles(OPL_REG_ATTACK_DECAY, PATCH_MOD_ATTACK, PATCH_MOD_DECAY, 0x8C54);
        field_nibbles(OPL_REG_SUSTAIN_REL, PATCH_MOD_SUSTAIN, PATCH_MOD_RELEASE, 0x8C78);
        field_char(OPL_REG_CHAR, PATCH_MOD_MULT, PATCH_MOD_TREMOLO, PATCH_MOD_VIBRATO,
                   PATCH_MOD_SUSTAINED, PATCH_MOD_KSR, 0x8CB4);
        field_level(OPL_REG_LEVEL + OPL_CARRIER, PATCH_CAR_LEVEL, PATCH_CAR_KSL, 0x8CD4);
        field_nibbles(OPL_REG_ATTACK_DECAY + OPL_CARRIER, PATCH_CAR_ATTACK, PATCH_CAR_DECAY, 0x8CF8);
        field_nibbles(OPL_REG_SUSTAIN_REL + OPL_CARRIER, PATCH_CAR_SUSTAIN, PATCH_CAR_RELEASE, 0x8D1C);
        field_char(OPL_REG_CHAR + OPL_CARRIER, PATCH_CAR_MULT, PATCH_CAR_TREMOLO, PATCH_CAR_VIBRATO,
                   PATCH_CAR_SUSTAINED, PATCH_CAR_KSR, 0x8D58);
        field_wave(OPL_REG_WAVEFORM, PATCH_MOD_WAVE, 0x8D6C);
        field_wave(OPL_REG_WAVEFORM + OPL_CARRIER, PATCH_CAR_WAVE, 0x8D80);
    } else {
        /* percussion: the modulator's fields only, on operator 1 whatever the voice (kept as the
           original) */
        AL = OPL_PERC_OPERATOR;
        field_level(OPL_REG_LEVEL, PATCH_MOD_LEVEL, PATCH_MOD_KSL, 0x8DA7);
        field_nibbles(OPL_REG_ATTACK_DECAY, PATCH_MOD_ATTACK, PATCH_MOD_DECAY, 0x8DCB);
        field_nibbles(OPL_REG_SUSTAIN_REL, PATCH_MOD_SUSTAIN, PATCH_MOD_RELEASE, 0x8DEF);
        field_char(OPL_REG_CHAR, PATCH_MOD_MULT, PATCH_MOD_TREMOLO, PATCH_MOD_VIBRATO,
                   PATCH_MOD_SUSTAINED, PATCH_MOD_KSR, 0x8E2B);
    }
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
    return near_return();
}

/* _adlib_bank_patch (8B81h): program BX of the bank on voice AH. The bank's entry BX (12 bytes,
   at bank + word [bank + 0Ch]) gives the patch's index; the patch is at bank + word [bank + 10h]
   + index * 30. All in 16 bits: a program past the list, or an index past the patches, wraps in
   the bank's segment. AX (AL = voice, AH = 0), BX (0) and CX (program * 4) are lost; SI, DI, DS, ES
   kept. */
uint32_t musadlib_adlib_bank_patch(void)
{
    uint16_t bank_seg;
    push16(SI);
    push16(DI);
    push16(asm_ds);
    push16(asm_es);
    SI = DGROUP_SEG;
    SET_DS(SI);
    bank_seg = rw(pDS, ADLIB_BANK_SEG);           /* lds si,adlib_bank_off */
    SI = rw(pDS, ADLIB_BANK_OFF);
    SET_DS(bank_seg);
    DI = (uint16_t)(rw(pDS, (uint16_t)(SI + BANK_LIST_OFS)) + SI);
    CX = (uint16_t)(BX * 4);
    BX = (uint16_t)(BX * BANK_ENTRY_SIZE);
    DI = (uint16_t)(DI + BX);
    BX = rw(pDS, DI);                             /* the patch's index */
    DI = (uint16_t)(BX * 2);
    BX = (uint16_t)(BX * 32 - DI);                /* index * 30 */
    DI = (uint16_t)(rw(pDS, (uint16_t)(SI + BANK_PATCHES_OFS)) + SI + BX);
    BX = logic16(0);
    push16(asm_ds);                               /* push ds; push di; ...; pop di; pop ds */
    push16(DI);
    SP = (uint16_t)(SP + 4);
    AL = AH;
    AH = logic8(0);
    near_call(musadlib_adlib_load_patch, 0x8BC3);
    SET_ES(pop16());
    SET_DS(pop16());
    DI = pop16();
    SI = pop16();
    return near_return();
}

/* _adlib_program (8B6Bh): patch AL of the bank on voice AH. All registers kept. */
uint32_t musadlib_adlib_program(void)
{
    push16(AX);
    push16(DI);
    push16(SI);
    push16(CX);
    push16(asm_ds);
    push16(BX);
    push16(asm_es);
    BL = AL;
    BH = logic8(0);
    near_call(musadlib_adlib_bank_patch, 0x8B79);
    SET_ES(pop16());
    BX = pop16();
    SET_DS(pop16());
    CX = pop16();
    SI = pop16();
    DI = pop16();
    AX = pop16();
    return near_return();
}

/* ---- notes ------------------------------------------------------------------------------------- */

/* _adlib_note (905Dh): adlib_note(voice, note, velocity, key-on), pushed in that order (words; the
   voice and key-on are used as bytes, the note as a word). Register 08h = 0; the carrier's level
   (43h + operator offset, its key scale bits kept from the shadow); A0h + voice the F-number's low
   byte; B0h + voice its bits 8-9 | block << 2 | key-on. Keeps BX, CX, DX, DS; AX (the B0h value,
   AH 0) and DI (fnumtab) lost. */
uint32_t musadlib_adlib_note(void)
{
    push16(BP);
    BP = SP;
    push16(BX);
    push16(CX);
    push16(DX);
    push16(asm_ds);
    push16(AX);
    AH = OPL_REG_KBD_SPLIT;
    AL = 0;
    near_call(musadlib_adlib_write, 0x906C);
    AX = pop16();

    /* the carrier's level register: 43h + _adlib_op_ofs[voice]; AL = its shadow value */
    push16(BX);
    push16(asm_ds);
    push16(AX);
    BX = DGROUP_SEG;
    SET_DS(BX);
    BX = rw(pSS, (uint16_t)(BP + A_VOICE));
    BH = logic8(0);
    DL = add8(rb(pDS, (uint16_t)(BX + ADLIB_OP_OFS)), OPL_REG_LEVEL + OPL_CARRIER, 0);
    AH = DL;
    shadow_read(AH);
    /* level = 20h - (((DH - velocity) >> 4) & 3Fh): DH is never loaded, the caller's (kept as the
       original: from the song events DX is 0, so the louder the velocity, the quieter) */
    AH = LEVEL_BASE;
    DH = sub8(DH, rb(pSS, (uint16_t)(BP + A_VELOCITY)), 0);
    DH = shr8(DH, 1);
    DH = shr8(DH, 1);
    DH = shr8(DH, 1);
    DH = shr8(DH, 1);
    DH = logic8((uint8_t)(DH & OPL_LEVEL_MASK));
    AH = sub8(AH, DH, 0);
    DH = AH;
    DH = logic8((uint8_t)(DH & OPL_LEVEL_MASK));
    AL = logic8((uint8_t)(AL & OPL_KSL_MASK));
    DH = logic8((uint8_t)(DH | AL));
    push16(DX);
    push16(AX);
    AH = DL;
    AL = DH;
    near_call(musadlib_adlib_write, 0x90BA);
    AX = pop16();
    DX = pop16();
    AX = pop16();
    SET_DS(pop16());
    BX = pop16();

    /* the pitch: block = octavetab[note] - 1 (a note below 12 gives -1, 7 once masked), F-number =
       fnumtab[semitonetab[note]]; the note is not checked against the 96-entry tables (kept as the
       original) */
    AX = DGROUP_SEG;
    SET_DS(AX);
    BX = rw(pSS, (uint16_t)(BP + A_NOTE));
    DI = OCTAVETAB;
    CL = dec8(rb(pDS, (uint16_t)(BX + DI)));
    DI = SEMITONETAB;
    AL = rb(pDS, (uint16_t)(BX + DI));
    AH = logic8(0);
    BX = add16(AX, AX, 0);
    DI = FNUMTAB;
    AX = logic16((uint16_t)(rw(pDS, (uint16_t)(BX + DI)) & OPL_FNUM_MASK));
    /* A0h + voice: the F-number's low byte */
    push16(AX);
    AH = AL;
    AL = add8(OPL_REG_FNUM_LO, rb(pSS, (uint16_t)(BP + A_VOICE)), 0);
    { uint8_t t = AL; AL = AH; AH = t; }
    near_call(musadlib_adlib_write, 0x90EE);
    AX = pop16();
    SET_DS(pop16());                              /* the caller's DS, pushed at the entry */
    /* B0h + voice: F-number bits 8-9 | block << 2 | the key-on bits */
    AL = logic8((uint8_t)(AH & 3));
    CL = logic8((uint8_t)(CL & OPL_BLOCK_MASK));
    CL = shl8(CL, 1);
    CL = shl8(CL, 1);
    AL = add8(AL, CL, 0);
    AL = add8(AL, rb(pSS, (uint16_t)(BP + A_KEYON)), 0);
    AH = logic8(0);
    push16(AX);
    AH = AL;
    AL = add8(OPL_REG_KEY_BLOCK, rb(pSS, (uint16_t)(BP + A_VOICE)), 0);
    { uint8_t t = AL; AL = AH; AH = t; }
    near_call(musadlib_adlib_write, 0x910F);
    AX = pop16();
    DX = pop16();
    CX = pop16();
    BX = pop16();
    BP = pop16();
    return near_return();
}

/* _adlib_notes_off (8E2Fh): adlib_note(voice, 0, 0, 0), key off, for voices 1 to 9 (kept as the
   original: voice 0 is never keyed off, voice 9 has no voice: the byte after _adlib_op_ofs, and
   registers 9Ch, A9h, B9h). Keeps AX; BX (10) and DI lost. */
uint32_t musadlib_adlib_notes_off(void)
{
    push16(AX);
    BX = 1;
    do {
        push16(BX);
        AX = logic16(0);
        push16(AX);
        push16(AX);
        push16(AX);
        near_call(musadlib_adlib_note, 0x8E3C);
        AX = pop16();
        AX = pop16();
        AX = pop16();
        BX = pop16();
        BX++;
        sub16(BX, 9, 0);
    } while (ZF || SF != OF);                     /* jle */
    AX = pop16();
    return near_return();
}

/* ---- the channel events ------------------------------------------------------------------------ */

/* escape (F7h) and sysex (F0h) events: skipped, a one-byte length at DS:SI then the data. Keeps AX;
   the flags of the add. */
static uint32_t skip_event(void)
{
    push16(AX);
    lodsb();
    AH = 0;
    SI = add16(SI, AX, 0);
    AX = pop16();
    return near_return();
}

/* _adlib_ev_escape (8E48h) */
uint32_t musadlib_adlib_ev_escape(void)
{
    return skip_event();
}

/* _adlib_ev_sysex (8E50h) */
uint32_t musadlib_adlib_ev_sysex(void)
{
    return skip_event();
}

/* _adlib_ev_program (8E93h): patch [SI] of the bank on voice AL & 0Fh; SI past the byte. AX lost. */
uint32_t musadlib_adlib_ev_program(void)
{
    AL = logic8((uint8_t)(AL & MIDI_CHAN_MASK));
    AH = AL;
    AL = rb(pDS, SI);
    near_call(musadlib_adlib_program, 0x8E9C);
    SI = inc16(SI);
    return near_return();
}

/* _adlib_ev_note_on (8EA3h): adlib_note(voice AL & 0Fh, note [SI], velocity [SI+1], key-on 20h, or 0
   when the velocity is 0); SI past the two bytes. Keeps AX, BX, CX, DX, DI, ES; the flags of the add
   that drops the arguments. */
uint32_t musadlib_adlib_ev_note_on(void)
{
    push16(AX);
    push16(BX);
    push16(CX);
    push16(DX);
    push16(DI);
    push16(asm_es);
    AL = logic8((uint8_t)(AL & MIDI_CHAN_MASK));
    AH = logic8(0);
    push16(AX);                                   /* voice */
    lodsb();
    push16(AX);                                   /* note */
    lodsb();
    push16(AX);                                   /* velocity */
    AX = logic16(AX);
    if (!ZF)
        AX = OPL_KEY_ON;
    push16(AX);                                   /* key-on */
    near_call(musadlib_adlib_note, 0x8EBD);
    SP = add16(SP, 8, 0);
    SET_ES(pop16());
    DI = pop16();
    DX = pop16();
    CX = pop16();
    BX = pop16();
    AX = pop16();
    return near_return();
}

/* ach_note_off (8EC7h, inside adlib_ev_note_on, jumped to from adlib_ev_channel): the key-on bit
   cleared from B0h + channel's shadow value and written; the two data bytes skipped. Keeps AX. */
static void channel_note_off(void)
{
    push16(AX);
    AL = (uint8_t)((AL & MIDI_CHAN_MASK) + OPL_REG_KEY_BLOCK);
    AH = AL;
    shadow_read(AH);
    AL = logic8((uint8_t)(AL & (0xFF - OPL_KEY_ON)));
    near_call(musadlib_adlib_write, 0x8EE6);
    lodsb();
    lodsb();
    AX = pop16();
}

/* _adlib_ev_channel (8E58h): a channel event, AL the status (channel 0 replaced by the track's
   channel prefix, cs:[BX + 80h]), DS:SI its data, BX the track entry. Channels 0-8 are the voices:
   Cx program (ach_program), 9x note on (ach_note_on), 8x note off (ach_note_off); anything else, and
   any event on channels 9-15, is skipped (one data byte for Cx, else two). The three are the bodies
   the original jumps to across its procs; each returns through ach_exit. Keeps BX, CX. */
uint32_t musadlib_adlib_ev_channel(void)
{
    push16(BX);
    push16(CX);
    logic8((uint8_t)(AL & MIDI_CHAN_MASK));
    if (ZF)
        AL = logic8((uint8_t)(AL | rb(CODE_TEXT, (uint16_t)(BX + TRACK_PREFIX))));
    AH = logic8((uint8_t)(AL & MIDI_CHAN_MASK));
    sub8(AH, OPL_LAST_VOICE, 0);
    if (ZF || SF != OF) {                         /* jle: a voice */
        AH = logic8((uint8_t)(AL & MIDI_STATUS_MASK));
        if (sub8(AH, MIDI_PROGRAM, 0), ZF) {
            near_call(musadlib_adlib_ev_program, 0x8E91);     /* ach_program */
            goto ach_exit;
        }
        if (sub8(AH, MIDI_NOTE_ON, 0), ZF) {
            near_call(musadlib_adlib_ev_note_on, 0x8EA1);     /* ach_note_on */
            goto ach_exit;
        }
        if (sub8(AH, MIDI_NOTE_OFF, 0), ZF) {
            channel_note_off();                               /* ach_note_off */
            goto ach_exit;
        }
    }
    /* ach_skip_data */
    SI = inc16(SI);
    AL = logic8((uint8_t)(AL & MIDI_STATUS_MASK));
    sub8(AL, MIDI_PROGRAM, 0);
    if (!ZF)
        SI = inc16(SI);
ach_exit:
    CX = pop16();
    BX = pop16();
    return near_return();
}

/* _adlib_sfx (9241h): adlib_sfx(patch, note, velocity): bank program `patch` on voice 1, then the
   note through adlib_ev_note_on on channel 1, its two data bytes put at cs:sfx_note_buf. No caller
   in the game. AX, BX, CX lost as adlib_bank_patch leaves them (AX then 1). */
uint32_t musadlib_adlib_sfx(void)
{
    push16(BP);
    BP = SP;
    push16(asm_ds);
    push16(SI);
    AX = CODE_SEG;
    SET_DS(AX);
    SI = SFX_NOTE_BUF;
    BX = rw(pSS, (uint16_t)(BP + A_SFX_PATCH));
    AH = 1;                                       /* voice 1 */
    near_call(musadlib_adlib_bank_patch, 0x9256);
    AX = CODE_SEG;
    SET_DS(AX);
    SI = SFX_NOTE_BUF;
    AL = rb(pSS, (uint16_t)(BP + A_SFX_NOTE));
    wb(pDS, SI, AL);
    AL = rb(pSS, (uint16_t)(BP + A_SFX_VELOCITY));
    wb(pDS, (uint16_t)(SI + 1), AL);
    AL = 1;                                       /* channel 1 */
    near_call(musadlib_adlib_ev_note_on, 0x926E);
    SI = pop16();
    SET_DS(pop16());
    BP = pop16();
    return near_return();
}
