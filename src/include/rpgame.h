/* rpgame.h: BUMPY's bindings for Exhume's runtime/replay/replay.c (docs/PORT.md, M3). Only
   replay.c includes it: the replay DOS build (Turbo C with -DREPLAY) and the port. The gate
   never compiles it.

   BUMPY's C reads the outside world only by polling: key_down, joy_test, music_playing and
   music_detect, all through SND_READ (hookgame.h). It reads no key events, no mouse, no
   clock: the KEY, MOUSE, JOY and TIME bindings below are stand-ins that nothing calls, and
   the clock of the dumps' headers is a constant 0 (a real one would differ between two
   replays). A recording stops when F12 is held at a poll (RP_STOP_HELD). */
#ifndef RPGAME_H
#define RPGAME_H

#include "bumpy.h"

/* What the bindings name, declared here as the subsystem headers declare it: tools/headermove.py
   regenerates those headers and refuses a header that includes them. */
extern uint16 sound_dev;                /* sys.h */
void timer_remove(void);
void kb_remove(void);                   /* input.h */
char key_down(unsigned char);
extern int16 the_stage;                 /* start.h */
void buffers_free(void);
extern int16 video_mode;                /* blit.h */
extern unsigned char cur_life_ball;     /* game.h */
extern unsigned char world_id;
extern unsigned char balldead;
extern unsigned char cell_ix;
extern unsigned char gameend;
extern int16 the_bx_cur;
extern int16 the_by_cur;
extern int32 s_game_score_cur;
extern unsigned char buf_board[194];
extern uint16 rnd_value, rnd_mix_b, rnd_mix_c;   /* RANDOM.ASM (the port: sys/random.c) */

void video_mode_set OLDSTYLE((unsigned char));   /* STARTUP.C */
/* src/replay/RPMENU.C: set at the start-up menus' two checkpoints (BUMPY_MENUS), whose dumps
   hold the 80 by 25 text screen (TEXT: character and attribute a cell, B800h's layout) */
extern int rp_menu_text;
unsigned char far *rp_text_screen(void);

static uint32 rp_bumpy_clock;           /* never written: the C has no clock */
static unsigned char rp_bumpy_keys[1];
static int16 rp_bumpy_w[2];

#define RP_MAGIC            "BUMR"
#define RP_CLOCK            rp_bumpy_clock
#define RP_KEY_READ()       0
#define RP_KEYSTATE         rp_bumpy_keys
#define RP_KEYSTATE_LEN     1
#define RP_STOP_SCAN        0x58
#define RP_STOP_HELD()      key_down(0x58)          /* F12 in JOYKEY.ASM's key table */
#define RP_MOUSE_READ()     ((void)0)
#define RP_MOUSE_DX         rp_bumpy_w[0]
#define RP_MOUSE_DY         rp_bumpy_w[1]
#define RP_BUTTONS_READ()   0
#define RP_JOY_READ()       ((void)0)
#define RP_JOY_X            rp_bumpy_w[0]
#define RP_JOY_Y            rp_bumpy_w[1]
#define RP_JOYB_READ()      ((void)0)
#define RP_JOYB_0           rp_bumpy_w[0]
#define RP_JOYB_1           rp_bumpy_w[1]
/* the end of main (STARTUP.C) */
#define RP_SHUTDOWN()       (buffers_free(), kb_remove(), timer_remove(), video_mode_set(3))
#define RP_TICK_US          2000        /* TIMER.ASM: 500 Hz */
#define RP_PIT_DIVISOR      0x0951
#define RP_NULL_SUM_FROM    0
#define RP_NULL_SUM         0x0E31      /* the bytes DS:0..30h of BUMPY.EXE's DGROUP, summed */

/* The game's state in a dump: STAT, the small variables; BORD, the work copy of the level
   (buf_board, DS:A0E4). Both exist from the start, so there is no "level loaded" test. */
/* The RAND section is the game's own generator (two of its three state words; the third
   is STAT's last word), not Borland's rand seed, which BUMPY does not link. */
#define RP_RAND_SEED()      ((uint32)rnd_value | (uint32)rnd_mix_b << 16)
#define RP_LEVEL            1
#define RP_DUMP(full, level, fb) { \
    section("STAT", 18); \
    dump_word(video_mode); dump_word(sound_dev); \
    dump_word(world_id); dump_word(the_stage); dump_word(cur_life_ball); \
    dump_word(the_bx_cur); dump_word(the_by_cur); \
    dump_word(cell_ix | balldead << 8); dump_word(rnd_mix_c); \
    section("SCOR", 6); dump_dword(s_game_score_cur); dump_word(gameend); \
    section("BORD", 194); dump_bytes(buf_board, 194); \
    dump_rand(); dump_null(); dump_counts(); \
    if (rp_menu_text) { section("TEXT", 4000); dump_far(rp_text_screen(), 4000); } \
    if (full) dump_screen(); }
#define RP_NSECTIONS(full, level, fb)   (6 + (rp_menu_text ? 1 : 0) + ((full) ? 3 : 0))

#endif
