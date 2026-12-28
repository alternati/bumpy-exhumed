/* speaker.c: SPEAKER.ASM (CODE_TEXT 9434h..97A4h) as readable C, M7: the PC-speaker
   sound effects, moved from the translation (asm2c's src/port/x86/speaker.c, now gone) to
   hand-written C; the module is out of src/port/asm2c_spec.py's MODULES, and the glue table
   (src/port/sys/glue.c) reaches these routines.

   The speaker is PIT channel 2 (command port 43h, divisor port 42h) gated through port 61h.
   Three effects (tone sweep, noise, noise sweep) start here and run on tick channel 2 of TIMER.ASM
   (_tick_chan_start / _tick_chan_stop, called through the runtime), whose handlers (the far
   procs noise_isr, sweep_isr, nsweep_isr) are at the end of this file. Their state lives in the
   code segment (cs: variables after the handlers), which the port keeps in CODE_TEXT at the
   original's offsets.

   Every routine ends as the original's ret (near) or retf (the tick handlers) does. Registers,
   the flags a caller tests (ZF of off_test, CF of priority_claim), the emulated stack (the
   return addresses the original's near calls push, the saved registers), DGROUP, the cs:
   variables and the port reads and writes are as the original's. A near call between two
   routines of this module is a C call that pushes the original's return address first. */
#include <stdint.h>
#include "x86/asmrt.h"

/* ports and their values */
#define PORT_PIT_CH2        0x42   /* PIT channel 2 divisor: low byte, then high byte */
#define PORT_PIT_CMD        0x43   /* PIT command */
#define PORT_SPEAKER        0x61   /* bits 0 (channel 2 gate) and 1 (speaker data) */
#define PIT_CMD_CH2_RATE    0xB4   /* channel 2, low/high byte, mode 2 (the noise handlers) */
#define PIT_CMD_CH2_SQUARE  0xB6   /* channel 2, low/high byte, mode 3 square wave (tone sweep) */
#define SPK_GATE_BITS       0x03   /* gate and data bits: speaker on */
#define SPK_GATE_OFF_MASK   0xFC   /* clears them: speaker off */
#define SPK_DATA_BIT        0x02   /* the data bit the noise handlers drive from the seed */
#define SND_PRIO_IDLE       0x00FF /* priority when nothing plays */
#define TICK_CHAN_SFX       2      /* TIMER's tick channel for these effects */
#define TICK_RELOAD_BIT     0x10   /* noise: the divisor is reloaded when tick reaches 16 */
#define TICK_START          0x0F   /* so the first tick reloads it */

/* the DGROUP word _snd_disabled: nonzero when sound is switched off */
#define SND_DISABLED        0x683E

/* other modules (TIMER.ASM), reached through the runtime */
#define TICK_CHAN_START     ASM_JMP(0x0000, 0x7DF9)  /* ax = rate, bx = channel, dx:cx = handler */
#define TICK_CHAN_STOP      ASM_JMP(0x0000, 0x7E1F)  /* ax = channel */

/* the tick handlers' offsets (installed as dx:cx, the code segment as the program is loaded) */
#define NOISE_ISR_OFF       0x95B5
#define SWEEP_ISR_OFF       0x9631
#define NSWEEP_ISR_OFF      0x96C4
#define SPEAKER_SEG         ((uint16_t)(0x0000 + PORT_LOAD_SEG))

/* the cs: variables (CODE_TEXT offsets) */
#define V_PRIORITY  0x946C  /* priority of the sound playing; lower wins, 0FFh idle */
#define V_COUNT     0x9788  /* sweeps left */
#define V_FREQ      0x978A  /* PIT channel 2 divisor */
#define V_STEPS0    0x978C  /* ticks per frequency step */
#define V_FSTEP     0x978E  /* divisor added per step */
#define V_RATE      0x9790  /* tick handler rate */
#define V_PERIOD0   0x9792  /* ticks per rate step */
#define V_RSTEP     0x9794  /* rate added per step */
#define V_STEPS     0x9796  /* ticks to the next frequency step */
#define V_PERIOD    0x9798  /* ticks to the next rate step */
#define V_TICK      0x979A  /* noise: ticks since the divisor was reloaded (byte) */
#define V_SEED      0x979B  /* noise: 4 bytes of random state, read as overlapping words */
#define V_ISR_SEG   0x979F  /* the tick handler, far pointer */
#define V_ISR_OFF   0x97A1

#define cs_rw(v)      rw(CODE_TEXT, (v))
#define cs_ww(v, x)   ww(CODE_TEXT, (v), (x))

uint32_t speaker_io_delay(void);
uint32_t speaker_off_test(void);
uint32_t speaker_spk_on(void);
uint32_t speaker_spk_off(void);
uint32_t speaker_priority_claim(void);
uint32_t speaker_silence(void);
uint32_t speaker_tone_sweep(void);
uint32_t speaker_noise_sweep(void);
uint32_t speaker_noise(void);
uint32_t speaker_noise_isr(void);
uint32_t speaker_sweep_isr(void);
uint32_t speaker_nsweep_isr(void);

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

/* a near call to a routine of this module, the original's return address on the stack */
static void near_call(uint32_t (*routine)(void), uint16_t ret)
{
    push16(ret);
    routine();
}

/* _snd_io_delay (9434h): two short jumps, the delay between port accesses */
uint32_t speaker_io_delay(void)
{
    return near_return();
}

/* _snd_off_test (9439h): AX = _snd_disabled; ZF set when sound is on */
uint32_t speaker_off_test(void)
{
    AX = rw(pDS, SND_DISABLED);
    sub16(AX, 0, 0);
    return near_return();
}

/* _snd_spk_off (9451h): speaker off, gate and data bits of port 61h cleared */
uint32_t speaker_spk_off(void)
{
    AL = asm_in8(PORT_SPEAKER);
    AL = (uint8_t)(AL & SPK_GATE_OFF_MASK);
    near_call(speaker_io_delay, 0x9458);
    asm_out8(PORT_SPEAKER, AL);
    return near_return();
}

/* _snd_spk_on (9440h): speaker on, unless sound is off (then it turns it off) */
uint32_t speaker_spk_on(void)
{
    sub16(rw(pDS, SND_DISABLED), 0, 0);
    if (!ZF)
        return speaker_spk_off();                 /* jne _snd_spk_off */
    AL = asm_in8(PORT_SPEAKER);
    AL = (uint8_t)(AL | SPK_GATE_BITS);
    near_call(speaker_io_delay, 0x944E);
    asm_out8(PORT_SPEAKER, AL);
    return near_return();
}

/* _snd_priority_claim (945Bh): AX = 0FFh resets the priority to idle; otherwise CF set
   (refused) when AX is above the current priority, else AX becomes the current one. */
uint32_t speaker_priority_claim(void)
{
    sub16(AX, SND_PRIO_IDLE, 0);
    if (!ZF) {
        sub16(cs_rw(V_PRIORITY), AX, 0);
        if (CF)
            return near_return();                 /* refused, CF set */
    }
    cs_ww(V_PRIORITY, AX);
    return near_return();
}

/* _snd_silence (946Eh). Sound on: priority back to idle and speaker off. Sound off: priority 0,
   which refuses every later request but priority 0; the speaker is not touched. */
uint32_t speaker_silence(void)
{
    AX = rw(pDS, SND_DISABLED);
    sub16(AX, 0, 0);
    AX = SND_PRIO_IDLE;
    if (ZF) {
        near_call(speaker_priority_claim, 0x9484);
        near_call(speaker_spk_off, 0x9487);
    } else {
        AX = 0;
        near_call(speaker_priority_claim, 0x947F);
    }
    return near_return();
}

/* The three starters share their frame: push bp; mov bp,sp; push di, si, bp, ds, es; pushf;
   cli. The arguments are at [bp+4] on. They return AX = 0, or -1 when a sound of higher
   priority (a lower number) plays; the frame is popped in reverse. */
static void starter_enter(void)
{
    push16(BP);
    BP = SP;
    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    push16(asm_flags());
    /* cli: the port's timer ticks only between routines */
}

static uint32_t starter_leave(void)
{
    asm_set_flags(pop16());
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    BP = pop16();
    return near_return();
}

static uint16_t arg(unsigned off)
{
    return rw(pSS, (uint16_t)(BP + off));
}

/* installs the tick handler at handler_off on channel 2 at the given rate, and turns the
   speaker on; ret_start and ret_on are the original's return addresses of the two calls */
static uint32_t start_effect(uint16_t handler_off, uint16_t rate, uint16_t ret_start, uint16_t ret_on)
{
    uint32_t c;
    CX = handler_off;
    cs_ww(V_ISR_OFF, CX);
    DX = SPEAKER_SEG;
    cs_ww(V_ISR_SEG, DX);
    AX = rate;
    BX = TICK_CHAN_SFX;
    if ((c = asm_call(TICK_CHAN_START, ret_start)) != 0) return c;
    near_call(speaker_spk_on, ret_on);
    AX = 0;
    return 0;
}

/* _snd_tone_sweep (9488h): (priority, count, freq, steps, fstep, rate, period, rstep) */
uint32_t speaker_tone_sweep(void)
{
    enum { A_PRIORITY = 4, A_COUNT = 6, A_FREQ = 8, A_STEPS = 0x0A, A_FSTEP = 0x0C,
           A_RATE = 0x0E, A_PERIOD = 0x10, A_RSTEP = 0x12 };
    uint32_t c;
    starter_enter();
    AX = arg(A_PRIORITY);
    near_call(speaker_priority_claim, 0x9498);
    AX = 0xFFFF;
    if (!CF) {
        cs_ww(V_COUNT, arg(A_COUNT));
        cs_ww(V_FREQ, arg(A_FREQ));
        AX = arg(A_STEPS);
        cs_ww(V_STEPS, AX);
        cs_ww(V_STEPS0, AX);
        cs_ww(V_FSTEP, arg(A_FSTEP));
        cs_ww(V_RATE, arg(A_RATE));
        AX = arg(A_PERIOD);
        cs_ww(V_PERIOD0, AX);
        cs_ww(V_PERIOD, AX);
        cs_ww(V_RSTEP, arg(A_RSTEP));
        wb(CODE_TEXT, V_TICK, TICK_START);
        if ((c = start_effect(SWEEP_ISR_OFF, arg(A_RATE), 0x94F5, 0x94F8)) != 0) return c;
    }
    return starter_leave();
}

/* _snd_noise_sweep (9502h): (priority, count, freq, rate, period, rstep) */
uint32_t speaker_noise_sweep(void)
{
    enum { A_PRIORITY = 4, A_COUNT = 6, A_FREQ = 8, A_RATE = 0x0A, A_PERIOD = 0x0C, A_RSTEP = 0x0E };
    uint32_t c;
    starter_enter();
    AX = arg(A_PRIORITY);
    near_call(speaker_priority_claim, 0x9512);
    AX = 0xFFFF;
    if (!CF) {
        cs_ww(V_COUNT, arg(A_COUNT));
        cs_ww(V_FREQ, arg(A_FREQ));
        cs_ww(V_RATE, arg(A_RATE));
        AX = arg(A_PERIOD);
        cs_ww(V_PERIOD0, AX);
        cs_ww(V_PERIOD, AX);
        cs_ww(V_RSTEP, arg(A_RSTEP));
        wb(CODE_TEXT, V_TICK, TICK_START);
        if ((c = start_effect(NSWEEP_ISR_OFF, arg(A_RATE), 0x9560, 0x9563)) != 0) return c;
    }
    return starter_leave();
}

/* _snd_noise (956Dh): (priority, freq, rate) */
uint32_t speaker_noise(void)
{
    enum { A_PRIORITY = 4, A_FREQ = 6, A_RATE = 8 };
    uint32_t c;
    starter_enter();
    AX = arg(A_PRIORITY);
    near_call(speaker_priority_claim, 0x957D);
    AX = 0xFFFF;
    if (!CF) {
        wb(CODE_TEXT, V_TICK, TICK_START);
        cs_ww(V_FREQ, arg(A_FREQ));
        if ((c = start_effect(NOISE_ISR_OFF, arg(A_RATE), 0x95A8, 0x95AB)) != 0) return c;
    }
    return starter_leave();
}

/* ---- the tick handlers (far procs, called by TIMER's tick through the runtime) ---- */

/* each saves ax, bx, cx, dx, bp, di, si, ds, es and restores them before its retf */
static void isr_enter(void)
{
    push16(AX); push16(BX); push16(CX); push16(DX); push16(BP);
    push16(DI); push16(SI); push16(asm_ds); push16(asm_es);
}

static uint32_t isr_leave(void)
{
    SET_ES(pop16()); SET_DS(pop16());
    SI = pop16(); DI = pop16(); BP = pop16();
    DX = pop16(); CX = pop16(); BX = pop16(); AX = pop16();
    return far_return();
}

/* PIT channel 2 divisor = cs:freq, after the command byte cmd */
static void load_divisor(uint8_t cmd, uint16_t ret1, uint16_t ret2)
{
    uint8_t t;
    AL = cmd;
    asm_out8(PORT_PIT_CMD, AL);
    near_call(speaker_io_delay, ret1);
    AX = cs_rw(V_FREQ);
    asm_out8(PORT_PIT_CH2, AL);
    near_call(speaker_io_delay, ret2);
    t = AH; AH = AL; AL = t;                      /* xchg al,ah */
    asm_out8(PORT_PIT_CH2, AL);
}

/* noise: every 16th tick, stir the seed (AX comes in as it is) and reload the divisor;
   the and with 0DB6Dh is noise_isr's, not nsweep_isr's */
static int noise_tick(int masked, uint16_t ret1, uint16_t ret2)
{
    wb(CODE_TEXT, V_TICK, (uint8_t)(rb(CODE_TEXT, V_TICK) + 1));
    logic8((uint8_t)(rb(CODE_TEXT, V_TICK) & TICK_RELOAD_BIT));
    if (ZF)
        return 0;
    AX = (uint16_t)(AX ^ cs_rw(V_SEED));
    AX = (uint16_t)(AX + 0x2345);
    AX = (uint16_t)(AX ^ cs_rw(V_SEED + 1));
    AX = (uint16_t)(AX ^ cs_rw(V_SEED + 2));
    if (masked)
        AX = (uint16_t)(AX & 0xDB6D);
    cs_ww(V_SEED, AX);
    AX = (uint16_t)(AX + 0x4567);
    AX = (uint16_t)(AX ^ cs_rw(V_SEED + 1));
    cs_ww(V_SEED + 2, AX);
    AX = 0;
    wb(CODE_TEXT, V_TICK, AL);
    load_divisor(PIT_CMD_CH2_RATE, ret1, ret2);
    return 1;
}

/* noise, every tick: rotate the seed and drive the speaker data bit from its top bit
   (gate on) */
static void noise_toggle(void)
{
    AX = rol16(cs_rw(V_SEED), 1);
    cs_ww(V_SEED, AX);
    AL = asm_in8(PORT_SPEAKER);
    AH = (uint8_t)(AH & SPK_DATA_BIT);
    AH = (uint8_t)(AH | 1);
    AL = (uint8_t)(AL & (0xFF - SPK_DATA_BIT));
    AL = logic8((uint8_t)(AL | AH));
    asm_out8(PORT_SPEAKER, AL);
}

/* the effect ends: priority idle, the tick channel stopped, the speaker off */
static uint32_t effect_end(uint16_t ret_claim, uint16_t ret_stop, uint16_t ret_off)
{
    uint32_t c;
    AX = SND_PRIO_IDLE;
    near_call(speaker_priority_claim, ret_claim);
    AX = TICK_CHAN_SFX;
    if ((c = asm_call(TICK_CHAN_STOP, ret_stop)) != 0) return c;
    near_call(speaker_spk_off, ret_off);
    return 0;
}

/* the rate steps: period back to period0, rate += rstep, the handler restarted at it */
static uint32_t rate_step(uint16_t ret)
{
    AX = cs_rw(V_PERIOD0);
    cs_ww(V_PERIOD, AX);
    AX = (uint16_t)(cs_rw(V_RATE) + cs_rw(V_RSTEP));
    cs_ww(V_RATE, AX);
    CX = cs_rw(V_ISR_OFF);
    DX = cs_rw(V_ISR_SEG);
    AX = cs_rw(V_RATE);
    BX = TICK_CHAN_SFX;
    return asm_call(TICK_CHAN_START, ret);
}

/* noise_isr (95B5h): noise, until another effect or silence replaces it */
uint32_t speaker_noise_isr(void)
{
    isr_enter();
    near_call(speaker_off_test, 0x95C1);
    if (ZF) {
        noise_tick(1, 0x9602, 0x960B);
        noise_toggle();
    }
    return isr_leave();
}

/* sweep_isr (9631h): the rate steps every period ticks; the frequency steps every steps ticks
   (square wave), and after count frequency steps the sweep ends */
uint32_t speaker_sweep_isr(void)
{
    uint32_t c;
    isr_enter();
    near_call(speaker_off_test, 0x963D);
    if (ZF) {
        cs_ww(V_PERIOD, dec16(cs_rw(V_PERIOD)));
        if (ZF && (c = rate_step(0x9672)) != 0) return c;
        cs_ww(V_STEPS, dec16(cs_rw(V_STEPS)));
        if (ZF) {
            cs_ww(V_COUNT, dec16(cs_rw(V_COUNT)));
            if (ZF) {
                if ((c = effect_end(0x9686, 0x968C, 0x968F)) != 0) return c;
            } else {
                AX = cs_rw(V_STEPS0);
                cs_ww(V_STEPS, AX);
                AX = (uint16_t)(cs_rw(V_FREQ) + cs_rw(V_FSTEP));
                cs_ww(V_FREQ, AX);
                load_divisor(PIT_CMD_CH2_SQUARE, 0x96AD, 0x96B6);
            }
        }
    }
    return isr_leave();
}

/* nsweep_isr (96C4h): noise (seed unmasked), with the rate stepped every period ticks; after
   count rate steps the sweep ends */
uint32_t speaker_nsweep_isr(void)
{
    uint32_t c;
    isr_enter();
    near_call(speaker_off_test, 0x96D0);
    if (ZF) {
        noise_tick(0, 0x9711, 0x971A);
        cs_ww(V_PERIOD, dec16(cs_rw(V_PERIOD)));
        if (ZF) {
            cs_ww(V_COUNT, dec16(cs_rw(V_COUNT)));
            if (ZF) {
                if ((c = effect_end(0x9732, 0x9738, 0x973B)) != 0) return c;
                return isr_leave();
            }
            if ((c = rate_step(0x9766)) != 0) return c;
        }
        noise_toggle();
    }
    return isr_leave();
}
