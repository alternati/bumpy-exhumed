/* main.c: the port's main and the diagnostics the runtime calls (runtime/port/port.h). Milestone M2
   of docs/PORT.md: no window, no input, no sound, no replay yet (M3): main runs the game's
   main (STARTUP.C's, renamed game_main by compat.h) on this thread, and the first link stub the game
   reaches stops the port with its name (port_halt). -v sets port_trace. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "portgame.h"
#include "port.h"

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

/* M2: the game's thread is this one, so a halt ends the program; exit status 3 says "halted". */
void port_halt(const char *why)
{
    fprintf(stderr, PORT_NAME ": halt: %s\n", why);
    fflush(stderr);
    exit(3);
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

int main(int argc, char *argv[])
{
    char *args[2] = { "BUMPY.EXE", NULL };
    int i;

    for (i = 1; i < argc; i++)
        if (!strcmp(argv[i], "-v")) port_trace = 1;
    fprintf(stderr, PORT_NAME ": M2 build: running the game's main\n");
    PORT_GAME_MAIN(1, args);   /* void in the original: its return value is not used (portable.h, GAME_MAIN) */
    fprintf(stderr, PORT_NAME ": the game's main returned\n");
    return 0;
}
