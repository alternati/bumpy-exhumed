/* RPSOUND.C: the DOS side of M5's port-write log (docs/PORT.md, M5). Compiled into the
   replay DOS build only ([port] shared: the port compiles it too, empty: everything here is
   Turbo C's). hookgame.h renames the game's calls of vsync_wait, timer_install, timer_remove and
   of SPEAKER's and MUSIC's entries to the rp_ functions below in the replay build (the exact build
   is untouched: the macros are under __TURBOC__ && REPLAY).

   With RPSOUND set in DOS's environment (replaydos.mjs --env RPSOUND), the replay build:
   - ticks as the port does (src/port/sys/timer.c): IRQ 0 is masked once TIMER is installed, its
     channel 0 (the chain to the BIOS's int 8) is turned off, and the int 8 handler is called from
     the frame wait, 500 times for every 70 calls, before the wait; so the handlers run at the same
     places in the game as in the port;
   - logs every OUT to a sound device that the ticks and the sound calls make, single-stepping them
     with the trap flag: an int 1 handler looks at the instruction about to run, and an OUT (E6, E7,
     EE, EF) to 42h, 43h, 61h, 388h, 389h, 330h or 331h goes to a buffer, written to PORTS.LOG
     after each frame's ticks and each sound call, as "DEVICE PORT VALUE" (the port's format,
     src/port/sys/portlog.c; tools/portlog.py compares the two).
   Without RPSOUND every rp_ function only calls the game's. */
/* Boundary: none: not in the original; the replay DOS build's own file. */
/* Neighbours: uses MUSIC (6), SPEAKER (3), TIMER (3), FARSTUBS (1); used by nothing. */
#ifdef __TURBOC__
#include <dos.h>
#include <stdio.h>
#include <io.h>
#include <stdlib.h>
#include "bumpy.h"
#include "music.h"
#include "sys.h"

/* hookgame.h's renames are for the game's calls: here the names are the game's own routines */
#undef vsync_wait
#undef timer_install
#undef timer_remove
#undef snd_tone_sweep
#undef snd_noise_sweep
#undef snd_silence
#undef music_detect
#undef music_set_device
#undef music_play
#undef music_playing
#undef music_stop
#undef midi_drum_on

static int on = -1, installed;
static unsigned acc;
static int lf = -1;            /* a DOS handle, not a FILE: see active() */
static char line[24];
#define NLOG 4096
static unsigned logport[NLOG];
static unsigned char logval[NLOG];
static int nlog, lost;
static unsigned long ntrap;    /* the trap handler's calls (for a debugger) */

static void put(unsigned port, unsigned char v)
{
    if (port != 0x42 && port != 0x43 && port != 0x61 && port != 0x388 && port != 0x389 && port != 0x330 && port != 0x331) return;
    if (nlog < NLOG) { logport[nlog] = port; logval[nlog] = v; nlog++; } else lost++;
}

static void interrupt trap(unsigned bp, unsigned di, unsigned si, unsigned ds, unsigned es, unsigned dx,
                           unsigned cx, unsigned bx, unsigned ax, unsigned ip, unsigned cs, unsigned flags)
{
    unsigned char far *p = (unsigned char far *)MK_FP(cs, ip);
    ntrap++;
    switch (p[0]) {
    case 0xE6: put(p[1], (unsigned char)ax); break;
    case 0xE7: put(p[1], (unsigned char)ax); put(p[1] + 1, (unsigned char)(ax >> 8)); break;
    case 0xEE: put(dx, (unsigned char)ax); break;
    case 0xEF: put(dx, (unsigned char)ax); put(dx + 1, (unsigned char)(ax >> 8)); break;
    }
}

static void flush(void)
{
    int i;
    for (i = 0; i < nlog; i++) {
        unsigned p = logport[i];
        _write(lf, line, sprintf(line, "%s %X %02X\r\n", p == 0x388 || p == 0x389 ? "adlib" : p == 0x330 || p == 0x331 ? "mpu" : "spk", p, logval[i]));
    }
    nlog = 0;
    if (lost) { _write(lf, line, sprintf(line, "lost %X 00\r\n", lost)); lost = 0; }
    /* written through at once: the replay may end without atexit's functions running */
}

static void endlog(void) { flush(); _close(lf); }

static int active(void)
{
    if (on < 0) {
        on = getenv("RPSOUND") != NULL;
        if (on) {
            /* A DOS handle and sprintf into a static line, not stdio: fopen's FILE takes a
               buffer from the heap, and the game leaves none (since RPMENU.C made the
               image larger, fopen failed with ENOMEM and the log stayed empty) */
            lf = _creat("PORTS.LOG", 0);
            if (lf < 0) on = 0;
            else { setvect(1, trap); atexit(endlog); }
        }
    }
    return on;
}

/* push ax; pushf; pop ax; or ax,0100h / and ax,0FEFFh; push ax; popf; pop ax. AX is kept: the
   compiler does not know these bytes use it, and may hold a value there (tick's handler address
   from getvect, in DX:AX: an earlier pass's first DOS logs were empty because the call went elsewhere). */
#define TF_ON()  __emit__(0x50, 0x9C, 0x58, 0x0D, 0x00, 0x01, 0x50, 0x9D, 0x58)
#define TF_OFF() __emit__(0x50, 0x9C, 0x58, 0x25, 0xFF, 0xFE, 0x50, 0x9D, 0x58)

static void tick(void)
{
    void interrupt (*h)(void) = getvect(8);
    TF_ON();
    (*h)();
    TF_OFF();
}

void rp_vsync_wait(void)
{
    if (active() && installed) {
        acc += 500;
        while (acc >= 70) { acc -= 70; tick(); }
        flush();
    }
    vsync_wait();
}

void rp_timer_install(void)
{
    int was = installed;
    timer_install();
    if (active() && !was) {
        outportb(0x21, inportb(0x21) | 1);
        tick_channels[0] = 0; tick_channels[1] = 0;
        installed = 1; acc = 0;
    }
}

void rp_timer_remove(void)
{
    timer_remove();
    if (active() && installed) { installed = 0; outportb(0x21, inportb(0x21) & ~1); }
}

void rp_snd_tone_sweep(int a, int b, int c, int d, int e, int f, int g, int h)
{
    if (!active()) { snd_tone_sweep(a, b, c, d, e, f, g, h); return; }
    TF_ON(); snd_tone_sweep(a, b, c, d, e, f, g, h); TF_OFF(); flush();
}
void rp_snd_noise_sweep(int a, int b, int c, int d, int e, int f)
{
    if (!active()) { snd_noise_sweep(a, b, c, d, e, f); return; }
    TF_ON(); snd_noise_sweep(a, b, c, d, e, f); TF_OFF(); flush();
}
void rp_snd_silence(void)
{
    if (!active()) { snd_silence(); return; }
    TF_ON(); snd_silence(); TF_OFF(); flush();
}
int rp_music_detect(void)
{
    int r;
    if (!active()) return music_detect();
    TF_ON(); r = music_detect(); TF_OFF(); flush();
    return r;
}
void rp_music_set_device(int d)
{
    if (!active()) { music_set_device(d); return; }
    TF_ON(); music_set_device(d); TF_OFF(); flush();
}
void rp_music_play(void *s, void *b, int n)
{
    if (!active()) { music_play(s, b, n); return; }
    TF_ON(); music_play(s, b, n); TF_OFF(); flush();
}
/* title_music (GAME.C) waits on music_playing with no frame wait, so the tune never moved
   with the ticks by the frame alone. One tick every 41 calls, as the port's timer_music_poll does
   (src/port/sys/timer.c, where the number is explained). */
int rp_music_playing(void)
{
    static unsigned polls;
    if (active() && installed && ++polls >= 41) { polls = 0; tick(); flush(); }
    return music_playing();
}
void rp_music_stop(void)
{
    if (!active()) { music_stop(); return; }
    TF_ON(); music_stop(); TF_OFF(); flush();
}
void rp_midi_drum_on(int a, int b)
{
    if (!active()) { midi_drum_on(a, b); return; }
    TF_ON(); midi_drum_on(a, b); TF_OFF(); flush();
}
#else
typedef int rpsound_empty;     /* the port: nothing (ISO C wants a declaration) */
#endif
