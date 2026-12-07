/* main.c: the port's main and the diagnostics the runtime calls (runtime/port/port.h). Milestone M3
   of docs/PORT.md: the platform backend opens the window and runs the game's main
   (STARTUP.C's, renamed game_main by compat.h) on a thread of its own; the scan-out hook is the
   runtime's emulated VGA, the key hook fills the key-down table (sys/input.c). No sound and no
   replay yet. The first link stub the game reaches stops it with its name (port_halt). */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "portgame.h"
#include "port.h"
#include "plat.h"

int port_trace;

void port_log(const char *fmt, ...)
{
    va_list ap;
    if (!port_trace) return;
    va_start(ap, fmt);
    fputs(PORT_NAME ": ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
}

void port_fatal(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fputs(PORT_NAME ": fatal: ", stderr);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
    va_end(ap);
    exit(2);
}

/* A stub or an unported path: the message, then the game's thread parks and the window stays up
   with the last screen; with --exit-on-halt (tests) the program ends with status 3 instead. */
static int exit_on_halt;

void port_halt(const char *why)
{
    fprintf(stderr, PORT_NAME ": halt: %s\n", why);
    fflush(stderr);
    if (exit_on_halt) plat_game_exit(3);
    plat_game_park();
}

void port_on_flip(void)
{
}

/* BUMPY's link takes nothing from the EXE (docs/PORT.md section 1): nothing to load. */
int port_load_exe(const char *path)
{
    (void)path;
    return 0;
}

int port_check_exe(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) return -1;
    fclose(f);
    return 0;
}

/* What DOS reads at DS:0 and in the vector table through a null pointer: milestone M6. */
void port_game_nulls(unsigned char *ds0, unsigned char *ivt)
{
    (void)ds0; (void)ivt;
}

int PORT_GAME_MAIN(int argc, char *argv[]);
void port_key(uint8_t scancode);    /* sys/input.c */

void pit_start(void);            /* the runtime's sys/pit.c: the BIOS clock an input script is timed by */

static int game_thread(void *arg)
{
    char *args[2] = { "BUMPY.EXE", NULL };

    (void)arg;
    pit_start();
    fprintf(stderr, PORT_NAME ": running the game's main\n");
    PORT_GAME_MAIN(1, args);   /* void in the original: its return value is not used (portable.h, GAME_MAIN) */
    fprintf(stderr, PORT_NAME ": the game's main returned\n");
    return 0;
}

/* Options: -v trace; --hidden no visible window; --exit-on-halt end at a stub (status 3);
   --exit-after MS; --exe PATH the user's BUMPY.EXE; --input-script FILE; --shot PATH (with --shot-after MS, default 1000): the screen as a PNG. */
#include "asmgame.h"
#include "sys/inscript.h"
extern int16_t rp_request;              /* runtime/replay/replay.c */

/* BUMPY_VGASTAT=MS: once, MS milliseconds of ticks in, how much of the emulated VGA is not zero */
static void vga_stat_tick(void)
{
    static int passes, done;
    static void (*next)(void);
    extern void inscript_tick(void);
    const char *e = getenv("BUMPY_VGASTAT");
    (void)next;
    if (getenv("BUMPY_SCRIPTED")) inscript_tick();
    if (!e || done || ++passes < atoi(e)) return;
    done = 1;
    {
        uint8_t dac[768]; int p, i, n;
        vga_get_dac(dac);
        for (n = 0, i = 0; i < 768; i++) n += dac[i] != 0;
        fprintf(stderr, PORT_NAME ": vga: DAC nonzero %d, CRTC start %02X%02X", n, vga_reg_crtc(0x0C), vga_reg_crtc(0x0D));
        for (p = 0; p < 4; p++) {
            const uint8_t *pl = vga_plane(p);
            for (n = 0, i = 0; i < 0x10000; i++) n += pl[i] != 0;
            fprintf(stderr, ", plane %d nonzero %d", p, n);
        }
        fputc('\n', stderr);
        {
            const uint8_t *pl = vga_plane(0);
            for (p = 0; p < 8; p++) {
                for (n = 0, i = 0; i < 0x2000; i++) n += pl[p * 0x2000 + i] != 0;
                fprintf(stderr, " p0[%04X]=%d", p * 0x2000, n);
            }
            fprintf(stderr, "\n dac:");
            for (i = 0; i < 48; i++) fprintf(stderr, " %02X", dac[i]);
            fputc('\n', stderr);
        }
    }
}

int main(int argc, char *argv[])
{
    PlatConfig cfg;
    PlatHooks hooks;
    int i;
    const char *exe = getenv("BUMPY_EXE");
    char exebuf[1024];
    const char *script = NULL;

    memset(&cfg, 0, sizeof cfg); memset(&hooks, 0, sizeof hooks);
    cfg.title = "Bumpy"; cfg.scale = 3; cfg.integer_scale = 1; cfg.aspect = 1;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-v")) port_trace = 1;
        else if (!strcmp(argv[i], "--hidden")) cfg.hidden = 1;
        else if (!strcmp(argv[i], "--exit-on-halt")) exit_on_halt = 1;
        else if (!strcmp(argv[i], "--exit-after") && i + 1 < argc) cfg.exit_after_ms = atol(argv[++i]);
        else if (!strcmp(argv[i], "--shot") && i + 1 < argc) { cfg.screenshot_path = argv[++i]; if (!cfg.screenshot_after_ms) cfg.screenshot_after_ms = 1000; }
        else if (!strcmp(argv[i], "--exe") && i + 1 < argc) exe = argv[++i];
        else if (!strcmp(argv[i], "--input-script") && i + 1 < argc) script = argv[++i];
        else if (!strcmp(argv[i], "--shot-after") && i + 1 < argc) cfg.screenshot_after_ms = atol(argv[++i]);
        else { fprintf(stderr, PORT_NAME ": unknown option %s\n", argv[i]); return 2; }
    }
    /* the user's BUMPY.EXE: the translated assembly's code blocks and DGROUP's bytes (x86/dgwin.c);
       --exe, $BUMPY_EXE, else beside the game's folder ($BUMPY_DATA/../BUMPY.EXE) */
    if (!exe && getenv(PORT_DATA_ENV)) { snprintf(exebuf, sizeof exebuf, "%s/../BUMPY.EXE", getenv(PORT_DATA_ENV)); exe = exebuf; }
    if (!exe || bumpy_asm_init(exe) != 0) { fprintf(stderr, PORT_NAME ": cannot read BUMPY.EXE (%s): give --exe PATH\n", exe ? exe : "none"); return 2; }
    vga_window_init();          /* A000:0000 in the paragraph map: the emulated VGA (gfx/vga.c) */
    vga_set_mode(3);            /* as DOS starts a program: text mode */
    hooks.scanout = vga_scanout;
    hooks.key = port_key;
    if (script) {               /* keys at set times, for tests (the runtime's sys/inscript.c) */
        if (inscript_load(script, port_key, NULL) != 0) return 2;
        hooks.tick = inscript_tick;
    }
    if (getenv("BUMPY_VGASTAT")) { if (script) setenv("BUMPY_SCRIPTED", "1", 1); hooks.tick = vga_stat_tick; }
    rp_request = 0;                     /* RP_OFF: neither --record nor --replay yet (M4, with the first screen) */
    return plat_run(&cfg, &hooks, game_thread, NULL);
}
