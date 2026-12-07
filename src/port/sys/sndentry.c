/* sndentry.c: the game's C calls into SPEAKER.ASM and MUSIC.ASM (docs/PORT.md, M5; the
   generated stubs before). The routines are hand-written C reached through glue (sys/speaker.c,
   sys/music.c, musmpu.c, musadlib.c; asm2c's translation before): each
   call here does what the C's call did, the arguments on the emulated stack right to left (a far
   pointer as its segment, then its offset), a near call into segment 0 with DS = DGROUP, and the
   caller's pop; the result is AX. The channels they start run from the port's timer (sys/timer.c).
   One implementation: that C; this file only crosses over. */
#include <stdio.h>
#include <stdlib.h>
#include "x86/asmrt.h"
#include "asmgame.h"

static void w(int v) { push16((uint16_t)v); }
static void p(const void *q) { uint16_t s = 0, o = 0; if (q) bumpy_far(q, &s, &o); push16(s); push16(o); }
static int call(uint16_t off, int words) { bumpy_c_call(off); SP = (uint16_t)(SP + 2 * words); return (int16_t)AX; }

/* SPEAKER.ASM */
void snd_silence(void) { call(0x946E, 0); }
void snd_tone_sweep(int a, int b, int c, int d, int e, int f, int g, int h)
{
    w(h); w(g); w(f); w(e); w(d); w(c); w(b); w(a); call(0x9488, 8);
}
void snd_noise_sweep(int a, int b, int c, int d, int e, int f)
{
    w(f); w(e); w(d); w(c); w(b); w(a); call(0x9502, 6);
}

/* MUSIC.ASM */
int music_detect(void) { return call(0x88E5, 0); }
/* BUMPY_SNDTRACE=1 logs the device the game passes (the sound menu's choice): controls/sndmenu.sh */
void music_set_device(int dev) { if (getenv("BUMPY_SNDTRACE")) fprintf(stderr, "bumpy: music_set_device %04X\n", (unsigned)(uint16_t)dev); w(dev); call(0x891E, 1); }
void music_play(void *song, void *bank, int n) { w(n); p(bank); p(song); call(0x8977, 5); }
void timer_music_poll(void);   /* sys/timer.c: plain play's ticks, by the clock; a session's, by the polls */
int music_playing(void) { timer_music_poll(); return call(0x8999, 0); }
void music_stop(void) { call(0x89A8, 0); }
void midi_drum_on(int a, int b) { w(b); w(a); call(0x8A07, 2); }
