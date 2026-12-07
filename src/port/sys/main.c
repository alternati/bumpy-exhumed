/* main.c: the port's main and the diagnostics the runtime calls (runtime/port/port.h). Milestone M3
   of docs/PORT.md: the platform backend opens the window and runs the game's main
   (STARTUP.C's, renamed game_main by compat.h) on a thread of its own; the scan-out hook is the
   runtime's emulated VGA, the key hook fills the key-down table (sys/input.c). No sound and no
   replay yet. The first link stub the game reaches stops it with its name (port_halt). */
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32                   /* MinGW's C library has _putenv_s, not setenv */
#define setenv(name, value, overwrite) _putenv_s(name, value)
#endif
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
void textmode_scanout(uint8_t *pix, int *w, int *h, uint8_t rgb6[768]);   /* sys/textmode.c */

/* Whether DIR holds NAME (any case: a folder copied from DOS is upper case), and the
   folder the program is in */
static int file_exists(const char *dir, const char *name)
{
    char p[1200];
    FILE *f;
    snprintf(p, sizeof p, "%s/%s", dir, name);
    if ((f = fopen(p, "rb")) != NULL) { fclose(f); return 1; }
    return 0;
}

/* --check-files: the files the game reads (sys/datafiles.c, made by tools/datafiles.py from
   the game's file tables and file_open calls), each looked for as the port's diskio.c opens it (the
   name, else in lower case). Returns how many are missing and lists them in out. */
extern const char *const port_datafiles[];
static int data_missing(const char *dir, char *out, size_t n)
{
    int k, miss = 0;
    size_t used = 0;
    out[0] = 0;
    for (k = 0; port_datafiles[k]; k++) {
        char low[64]; size_t i;
        for (i = 0; port_datafiles[k][i] && i < sizeof low - 1; i++) low[i] = (char)tolower((unsigned char)port_datafiles[k][i]);
        low[i] = 0;
        if (file_exists(dir, port_datafiles[k]) || file_exists(dir, low)) continue;
        miss++;
        if (used + strlen(port_datafiles[k]) + 3 < n) used += (size_t)snprintf(out + used, n - used, "%s%s", miss > 1 ? ", " : "", port_datafiles[k]);
    }
    return miss;
}

#ifdef _WIN32   /* kernel32's, declared here: windows.h's mouse_event is also a name of the game's */
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void *module, char *name, unsigned long size);
#endif
static int program_dir(const char *argv0, char *out, size_t n)
{
    char *s;
#ifdef _WIN32
    unsigned long k = GetModuleFileNameA(NULL, out, (unsigned long)n);
    (void)argv0;
    if (k == 0 || k >= n) return -1;
#else
    ssize_t k = readlink("/proc/self/exe", out, n - 1);
    if (k > 0) out[k] = 0;
    else { if (!argv0 || strlen(argv0) >= n) return -1; strcpy(out, argv0); }
#endif
    s = strrchr(out, '/');
#ifdef _WIN32
    { char *b = strrchr(out, '\\'); if (!s || (b && b > s)) s = b; }
#endif
    if (!s) return -1;
    *s = 0;
    return 0;
}
void port_key(uint8_t scancode);    /* sys/input.c */

void pit_start(void);            /* the runtime's sys/pit.c: the BIOS clock an input script is timed by */

void portlog_init(void);
int port_blackbox_start(const char *home);   /* the runtime's sys/blackbox.c */
void port_blackbox_close(int crashed);
extern int timer_session;
void sound_init(int device, const char *wav);   /* sys/sound.c (M5) */

static int game_thread(void *arg)
{
    char *args[2] = { "BUMPY.EXE", NULL };

    (void)arg;
    portlog_init();             /* sys/portlog.c: BUMPY_PORTLOG (M5) */
    pit_start();
    fprintf(stderr, PORT_NAME ": running the game's main\n");
    PORT_GAME_MAIN(1, args);   /* void in the original: its return value is not used (portable.h, GAME_MAIN) */
    fprintf(stderr, PORT_NAME ": the game's main returned\n");
    return 0;
}

/* Options: -v trace; --hidden no visible window; --exit-on-halt end at a stub (status 3);
   --exit-after MS; --exe PATH the user's BUMPY.EXE; --input-script FILE; --shot PATH (with --shot-after MS, default 1000): the screen as a PNG;
   --no-recording: no black box; --no-audio: no audio device; --audio-wav FILE: everything rendered, as a WAV (works with --hidden).
   Both off by default: --skip-protection, no copy-protection question (as if answered right);
   --check-files, every file the game reads looked for in its folder first, the missing ones named (exit 4). */
#include "asmgame.h"
#include "sys/inscript.h"
#pragma pack(push, 1)
struct fileent { char *name; unsigned char drive; char pad; int32_t size; };   /* bumpy.h's, packed as the game's */
#pragma pack(pop)
extern struct fileent levelfiles[10], gamefiles[19];
#pragma pack(push, 1)
struct s_hs { char *name; uint32_t score; };                               /* bumpy.h's */
#pragma pack(pop)
extern struct s_hs hiscores[7];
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
    int rp_mode = 0, no_audio = 0, no_recording = 0, skip_protection = 0, check_files = 0;
    const char *wav = NULL, *rec = NULL, *home = NULL;

    memset(&cfg, 0, sizeof cfg); memset(&hooks, 0, sizeof hooks);
    cfg.title = "Bumpy"; cfg.scale = 3; cfg.integer_scale = 1; cfg.aspect = 1;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-v")) port_trace = 1;
        else if (!strcmp(argv[i], "--hidden")) cfg.hidden = 1;
        else if (!strcmp(argv[i], "--exit-on-halt")) exit_on_halt = 1;
        else if (!strcmp(argv[i], "--exit-after") && i + 1 < argc) cfg.exit_after_ms = atol(argv[++i]);
        else if (!strcmp(argv[i], "--shot") && i + 1 < argc) { cfg.screenshot_path = argv[++i]; if (!cfg.screenshot_after_ms) cfg.screenshot_after_ms = 1000; }
        else if (!strcmp(argv[i], "--exe") && i + 1 < argc) exe = argv[++i];
        else if (!strcmp(argv[i], "--no-audio")) no_audio = 1;
        else if (!strcmp(argv[i], "--no-recording")) no_recording = 1;
        else if (!strcmp(argv[i], "--audio-wav") && i + 1 < argc) wav = argv[++i];
        else if (!strcmp(argv[i], "--record")) rp_mode = 1;
        else if (!strcmp(argv[i], "--replay")) {    /* --replay: REPLAY.IN in the current directory; --replay FILE (Exhume's replay.py): that file */
            rp_mode = 2;
            if (i + 1 < argc && argv[i + 1][0] != '-') rec = argv[++i];
        }
        else if (!strcmp(argv[i], "--data") && i + 1 < argc) setenv(PORT_DATA_ENV, argv[++i], 1);   /* the game's folder, as $BUMPY_DATA */
        else if (!strcmp(argv[i], "--home") && i + 1 < argc) home = argv[++i];                      /* where RECORD.OUT, REPLAY.IN and STATE.OUT go */
        else if (!strcmp(argv[i], "--input-script") && i + 1 < argc) script = argv[++i];
        else if (!strcmp(argv[i], "--shot-after") && i + 1 < argc) cfg.screenshot_after_ms = atol(argv[++i]);
        else if (!strcmp(argv[i], "--skip-protection")) skip_protection = 1;
        else if (!strcmp(argv[i], "--check-files")) check_files = 1;
        else { fprintf(stderr, PORT_NAME ": unknown option %s\n", argv[i]); return 2; }
    }
    if (home && chdir(home) != 0) { fprintf(stderr, PORT_NAME ": --home %s: no such directory\n", home); return 2; }
    if (rec) {                  /* a copy as REPLAY.IN, where the replay looks for it */
        FILE *a = fopen(rec, "rb"), *b = a ? fopen("REPLAY.IN", "wb") : NULL;
        char buf[65536]; size_t n;
        if (!b) { fprintf(stderr, PORT_NAME ": --replay %s: cannot copy it to REPLAY.IN\n", rec); return 2; }
        while ((n = fread(buf, 1, sizeof buf, a)) > 0) fwrite(buf, 1, n, b);
        fclose(a); fclose(b);
    }
    /* the user's BUMPY.EXE: the translated assembly's code blocks and DGROUP's bytes (x86/dgwin.c);
       --exe, $BUMPY_EXE, else beside the game's folder ($BUMPY_DATA/../BUMPY.EXE) */
    /* Started with no game named (a double-click on Windows): the folder "game" beside
       the program, holding BUMPY.EXE and its files as they were in DOS */
    if (!exe && !getenv(PORT_DATA_ENV)) {
        char dir[1024], gdir[1100];
        if (program_dir(argv[0], dir, sizeof dir) == 0) {
            snprintf(gdir, sizeof gdir, "%s/game", dir);
            if (file_exists(gdir, "BUMPY.EXE")) setenv(PORT_DATA_ENV, gdir, 1);
        }
    }
    /* BUMPY.EXE in the game's folder (as in DOS), else beside it (a folder holding the data apart) */
    if (!exe && getenv(PORT_DATA_ENV)) {
        if (file_exists(getenv(PORT_DATA_ENV), "BUMPY.EXE")) snprintf(exebuf, sizeof exebuf, "%s/BUMPY.EXE", getenv(PORT_DATA_ENV));
        else snprintf(exebuf, sizeof exebuf, "%s/../BUMPY.EXE", getenv(PORT_DATA_ENV));
        exe = exebuf;
    }
    if (!exe || bumpy_asm_init(exe) != 0) {
        char msg[1400];
        snprintf(msg, sizeof msg, "Cannot find the game (BUMPY.EXE: %s).\n\nPut the game's files (BUMPY.EXE and the rest of its "
                 "folder) in a folder named \"game\" beside this program, or start it with --data FOLDER.", exe ? exe : "none");
        if (cfg.hidden) fprintf(stderr, PORT_NAME ": %s\n", msg); else plat_message(1, "Bumpy", msg);
        return 2;
    }
    if (check_files) {          /* Every file the game reads, in its folder, before it starts */
        const char *dir = getenv(PORT_DATA_ENV) && *getenv(PORT_DATA_ENV) ? getenv(PORT_DATA_ENV) : ".";
        char list[1600], msg[2000];
        int miss = data_missing(dir, list, sizeof list);
        if (miss) {
            snprintf(msg, sizeof msg, "%d of the game's files %s missing from its folder:\n%s\n\nLooked in: %s\n\n"
                     "Copy the game's files (all of its original folder) there, or start the program with --data FOLDER.",
                     miss, miss == 1 ? "is" : "are", list, dir);
            if (cfg.hidden) fprintf(stderr, PORT_NAME ": %s\n", msg); else plat_message(1, "Bumpy", msg);
            return 4;
        }
        fprintf(stderr, PORT_NAME ": --check-files: all the game's files are in %s\n", dir);
    }
    if (skip_protection) {      /* As if the copy-protection question had been answered right.
                                   world_load asks it while protect_state is 0 and a right answer leaves it 1
                                   (GAME.C copy_protect). The random draws the question makes are
                                   made too, when it would come (diskio.c, world_files_open). */
        extern unsigned char protect_state;
        extern int port_skip_protection;            /* diskio.c: the question's random draws */
        protect_state = 1;
        port_skip_protection = 1;
        fprintf(stderr, PORT_NAME ": --skip-protection: the copy-protection question will not be asked\n");
    }
    {   /* host hazard: world_load writes the world's digit into the names of levelfiles,
           which are string literals: writable in DOS, read-only here. The port gives both file
           tables names of their own. */
        int k;
        for (k = 0; k < 10; k++) if (levelfiles[k].name) levelfiles[k].name = strdup(levelfiles[k].name);
        for (k = 0; k < 19; k++) if (gamefiles[k].name) gamefiles[k].name = strdup(gamefiles[k].name);
        /* The high-score names too: name entry writes their letters */
        for (k = 0; k < 7; k++) if (hiscores[k].name) hiscores[k].name = strdup(hiscores[k].name);
    }
    sound_init(!cfg.hidden && !no_audio, wav);   /* the speaker, the OPL2 and the MPU-401; --no-audio; --audio-wav FILE */
    vga_window_init();          /* A000:0000 in the paragraph map: the emulated VGA (gfx/vga.c) */
    vga_set_mode(3);            /* as DOS starts a program: text mode */
    hooks.scanout = textmode_scanout;   /* The text screen while a text mode is set (sys/textmode.c), else the VGA's */
    hooks.key = port_key;
    if (script) {               /* keys at set times, for tests (the runtime's sys/inscript.c) */
        if (inscript_load(script, port_key, NULL) != 0) return 2;
        hooks.tick = inscript_tick;
    }
    if (getenv("BUMPY_VGASTAT")) { if (script) setenv("BUMPY_SCRIPTED", "1", 1); hooks.tick = vga_stat_tick; }
    timer_session = rp_mode != 0;       /* sys/timer.c: ticks by the frame under record and replay, by the clock in plain play */
    rp_request = rp_mode;               /* RP_OFF, or --record (1) or --replay (2): RECORD.OUT, REPLAY.IN and
                                           STATE.OUT in the current directory, as in DOS */
    if (rp_mode) plat_files_init(".", ".");   /* replay.c's files go through the runtime's file layer; the game's own
                                           files do not (diskio.c, $BUMPY_DATA) */
    /* The black box: a player's run (a window; neither --record nor --replay; not --no-recording)
       records its session under the home directory (--home, else the current directory):
       recordings/YYYYMMDD-HHMMSS/RECORD.OUT. BUMPY_BLACKBOX=1 turns it on for a hidden run (a test). */
    if (!rp_mode && !no_recording && (!cfg.hidden || getenv("BUMPY_BLACKBOX"))) {
        plat_files_init(".", ".");
        if (port_blackbox_start(".") != 0) fprintf(stderr, PORT_NAME ": the black box could not start; this session is not recorded\n");
    }
    {
        int rc = plat_run(&cfg, &hooks, game_thread, NULL);
        port_blackbox_close(0);         /* the recording's last runs, when the window closed with the game still running */
        return rc;
    }
}
