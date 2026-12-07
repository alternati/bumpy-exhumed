/* sound.c: the port's sound devices (docs/PORT.md, M5): what the translated SPEAKER and MUSIC
   find at their ports. Through asmrt's asm_out_hook and asm_in_hook (Exhume), so the translated
   code is untouched; the log of sys/portlog.c is called from here.

   - The PC speaker: the PIT's channel 2 (43h = B6h, then the divisor's two bytes at 42h) and port B's
     bits 0-1 (61h, the gate and the speaker): a tone of 1193182 / divisor Hz while both bits are set
     (the runtime's audio_speaker, a square wave).
   - The AdLib: an OPL2 at 388h/389h. The index latch and the registers go to Nuked OPL3 (the
     runtime's audio.c, when built with it: tools/nuked-opl3, fetched by Exhume's setup-sound.sh,
     never committed). The status port answers the timer test of adlib_probe: timer 1 or 2, started
     and not masked, has expired at the next read (C0h, A0h); register 4's bit 7 clears the flags.
     Real time does not enter: a replay reads the same every time.
   - The MPU-401 at 330h/331h: always ready for output; a command (FFh reset, 3Fh UART) queues the
     acknowledge FEh, read at 330h. Its MIDI bytes go to the runtime's audio_mpu_byte, which
     plays them only in a build with libmt32emu and the user's MT-32 ROMs: silent here.

   Time is the timer's ticks (sys/timer.c: 2 ms each), not the host's clock: sound_frame renders
   up to the ticks run so far, once a frame wait. With no audio device and no WAV (--hidden, a
   replay) nothing is synthesised. */
#include <stdio.h>
#include <stdlib.h>
#include "x86/asmrt.h"
#include "sound/audio.h"
#include "sound/aildrv.h"

void portlog_out(uint16_t port, uint8_t v);     /* sys/portlog.c */
void audio_speaker(unsigned hz, uint64_t t_us);

static uint64_t now_us;                 /* the ticks run so far, in microseconds */
static int on;

/* the speaker */
static uint8_t pit_cmd, pit_phase; static uint16_t pit_div; static uint8_t port_b;
static void spk_update(void)
{
    unsigned hz = (port_b & 3) == 3 && pit_div > 1 ? 1193182u / pit_div : 0;
    audio_speaker(hz > 20000 ? 0 : hz, now_us);
}

/* the OPL2 */
static uint8_t opl_index, opl_t_ctrl, opl_status;

/* the MPU-401 */
static uint8_t mpu_q[8]; static int mpu_n; static int mpu_uart;

static void snd_out(uint16_t port, uint8_t v)
{
    portlog_out(port, v);
    switch (port) {
    case 0x43: if ((v & 0xC0) == 0x80) { pit_cmd = v; pit_phase = 0; } break;
    case 0x42:
        if (!pit_phase) { pit_div = (uint16_t)((pit_div & 0xFF00) | v); pit_phase = 1; }
        else { pit_div = (uint16_t)((pit_div & 0x00FF) | v << 8); pit_phase = 0; spk_update(); }
        break;
    case 0x61: port_b = v; spk_update(); break;
    case 0x388: opl_index = v; break;
    case 0x389:
        if (opl_index == 4) {
            if (v & 0x80) opl_status = 0;       /* reset the flags; the other bits are not taken */
            else {
                opl_t_ctrl = v;
                if ((v & 0x01) && !(v & 0x40)) opl_status |= 0xC0;      /* timer 1 started, not masked */
                if ((v & 0x02) && !(v & 0x20)) opl_status |= 0xA0;      /* timer 2 */
            }
        }
        if (on) audio_opl_write(0, opl_index, v);
        break;
    case 0x331:
        if (v == 0xFF) { mpu_uart = 0; mpu_n = 0; mpu_q[mpu_n++] = 0xFE; }
        else if (v == 0x3F) { mpu_uart = 1; if (mpu_n < 8) mpu_q[mpu_n++] = 0xFE; }
        break;
    case 0x330: if (on) audio_mpu_byte(v); break;
    }
}

static int snd_in(uint16_t port)
{
    switch (port) {
    case 0x61: return port_b;
    case 0x388: return opl_status;
    case 0x331: return mpu_n ? 0x00 : 0x80;     /* bit 6 clear: ready for output; bit 7 clear: a byte to read */
    case 0x330: { int v = mpu_n ? mpu_q[0] : 0xFF, i; for (i = 1; i < mpu_n; i++) mpu_q[i - 1] = mpu_q[i]; if (mpu_n) mpu_n--; return v; }
    }
    return -1;      /* the runtime's own (the VGA) */
}

void sound_init(int device, const char *wav)
{
    asm_out_hook = snd_out;
    asm_in_hook = snd_in;
    if (!device && !wav) return;        /* the devices answer, nothing is rendered */
    audio_config(wav, NULL, device);
    audio_start();
    audio_music_device(DRV_ADLIB);      /* one OPL chip */
    on = 1;
}

/* sys/timer.c, once a frame wait: the ticks run since the last call */
void sound_frame(unsigned long ticks)
{
    now_us = (uint64_t)ticks * 2000u;
    if (on) audio_render_to(now_us);
}
