/* portgame.h: BUMPY's bindings for Exhume's port runtime (runtime/README.md, "The project's side").
   Port-only: src/port is in [project] exclude, so the DOS build never sees it. compat.h brings it
   into the game's C too, so it declares only the port's names. Milestone M1 of docs/PORT.md:
   only what the measuring tools need; the rest (_ctype, the exit chain, the black box, the window,
   finding the game) comes with M3. */
#ifndef PORTGAME_H
#define PORTGAME_H

#define PORT_NAME "bumpy"           /* the prefix of the port's messages */
#define PORT_GAME_MAIN game_main    /* STARTUP.C's main, run on the game's thread by the port's main */
#define PORT_DGROUP_PARA 0x103Bu    /* DGROUP's load paragraph ([binary] dgroup_para) */
#define PORT_GAME_EXE "BUMPY.EXE"   /* the file that marks the game's folder (sys/gamedir.c; M3) */
#define PORT_GAME_FOLDER "BUMPY"    /* the folder that holds it in an install (sys/gamedir.c) */
#define PORT_DATA_ENV "BUMPY_DATA"  /* the game's folder, as src/port/diskio.c reads it */

/* The black box (Exhume's runtime/port/sys/blackbox.c; docs/PORT.md, M6): every player's
   session is recorded to HOME/recordings/YYYYMMDD-HHMMSS/RECORD.OUT, the newest five kept. BUMPY keeps
   no file of its own in the home directory (it writes none: no saved games, no configuration), so
   nothing is staged: the one name below never exists there. */
#define PORT_BLACKBOX 1
#define BLACKBOX_STAGE "BUMPY-STAGES-NOTHING"

/* The port's side of the replay builds' start-up menus (src/replay/RPMENU.C). */
void port_key(unsigned char scancode);  /* sys/input.c: a key event, as port 60h gave it */
unsigned char *textmode_screen(void);   /* sys/textmode.c: B800h's 80 by 25 cells */

#endif
