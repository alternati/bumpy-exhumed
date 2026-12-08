/* RPMENU.C: the two start-up menus in the replay builds (docs/PORT.md). Both
   the replay DOS build and the port compile it ([port] shared); the exact build does not
   (hookgame.h's VIDEO_MENU and SOUND_MENU are the original calls under Turbo C without REPLAY).

   The menus wait for a function key inside assembly (GFXMODE's video menu: F2 EGA, F3 VGA;
   SNDMENU's sound menu: F5 none, F6 speaker, F7 AdLib, F8 MPU-401), where no hook reaches, so the
   choice is the read: a session records it after the menu ran, and its replays, in DOS
   and in the port, take it from the recording and run neither menu.

   With BUMPY_MENUS set in the environment ([replay] session_env: the session "menus"), the menus
   are run and compared with DOS:
   - a replay takes the recorded choice first, presses its key in JOYKEY's key table (DOS: the
     table itself, public _keytab; the port: sys/input.c's port_key, as a key event), runs the
     menu, which sees the key down and returns, and releases the key; the choice the menu made is
     the one the game goes on with, so a menu that chose otherwise shows in the dumps;
   - recording and replay alike then take a checkpoint (5 after the video menu, 6 after the sound
     menu) whose dump holds the game's sections and the 80 by 25 text screen (section TEXT, rpgame.h:
     DOS's B800h, the port's sys/textmode.c), not the VGA's planes, which hold DOS's text mode and
     nothing in the port (CHECKPOINT_STATE, Exhume's replay.c).
   Without BUMPY_MENUS everything is as without it, so the other sessions and their goldens do
   not change. */
/* Boundary: none: not in the original; the replay builds' own file. */
/* Neighbours: uses GFXMODE (1), SNDMENU (1), JOYKEY (1); used by STARTUP.C (2, through hookgame.h). */
#include <stdlib.h>
#include "bumpy.h"
#include "blit.h"
#include "sys.h"

#ifdef __TURBOC__
#include <dos.h>
extern char keytab[];                   /* JOYKEY.ASM: nonzero while the key is down */
static void menu_key(unsigned char scan, int down) { keytab[scan] = (char)(down ? 1 : 0); }
unsigned char far *rp_text_screen(void) { return (unsigned char far *)MK_FP(0xB800, 0); }
#else
void port_key(unsigned char scancode); /* sys/input.c: a key event, as port 60h gave it */
unsigned char *textmode_screen(void);   /* sys/textmode.c: B800h's 80 by 25 cells */
static void menu_key(unsigned char scan, int down) { port_key((unsigned char)(down ? scan : scan | 0x80)); }
unsigned char *rp_text_screen(void) { return textmode_screen(); }
#endif

#define CK_VIDEO_MENU 5
#define CK_SOUND_MENU 6

int rp_menu_text;                       /* rpgame.h's RP_DUMP: the TEXT section, at the two checkpoints */

static int menus_on(void)
{
    static int on = -1;
    if (on < 0) on = getenv("BUMPY_MENUS") != 0;
    return on;
}

static void menu_checkpoint(int n)
{
    rp_menu_text = 1;
    CHECKPOINT_STATE(n);
    rp_menu_text = 0;
}

/* the scan code of the key that makes the choice: GFXMODE's F2 (1) and F3 (2); SNDMENU's table */
static unsigned char video_key(int16 mode) { return (unsigned char)(mode == 1 ? 0x3C : 0x3D); }
static unsigned char sound_key(uint16 dev)
{
    return (unsigned char)(dev == 0x8000 ? 0x3F : dev == 0 ? 0x40 : dev == 1 ? 0x41 : 0x42);
}

void rp_video_menu(void)
{
    if (menus_on() && rp_replaying()) {
        unsigned char k = video_key((int16)SND_READ(RPSRC_MENU, video_mode));
        menu_key(k, 1);
        video_menu();
        menu_key(k, 0);
    } else {
        if (!rp_replaying()) video_menu();
        video_mode = SND_READ(RPSRC_MENU, video_mode);
    }
    if (menus_on()) menu_checkpoint(CK_VIDEO_MENU);
}

void rp_sound_menu(void)
{
    if (menus_on() && rp_replaying()) {
        unsigned char k = sound_key((uint16)SND_READ(RPSRC_MENU, sound_dev));
        menu_key(k, 1);
        sound_menu();
        menu_key(k, 0);
    } else {
        if (!rp_replaying()) sound_menu();
        sound_dev = SND_READ(RPSRC_MENU, sound_dev);
    }
    if (menus_on()) menu_checkpoint(CK_SOUND_MENU);
}
