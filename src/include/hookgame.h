/* hookgame.h: BUMPY's reads of the outside world, for the record and replay hooks of Exhume's
   portable.h (which includes this file first; an 8.3 name: the DOS build stages it). Milestone
   M3 of docs/PORT.md.

   BUMPY's C reads the world only through four assembly routines, each a poll of state that an
   interrupt handler or the hardware changes behind the game's back: the key-down table of the int 9
   handler (key_down), the logical joystick over it and the game port (joy_test), and the music
   driver (music_playing, music_detect). portable.h's hook for such a read is SND_READ(source, x): x
   itself under Turbo C, so the bytes are the original's (the gate proves it); under REPLAY and in the
   port the value is recorded, or replayed in place of the read. The first argument only says which
   read it is. The C never reads a clock: its timing is vsync_wait and these polls. rnd_word is a pure
   generator, seeded once from title_wait_seed (a count of these polls), so it needs no hook. */
#ifndef HOOKGAME_H
#define HOOKGAME_H

#define RPSRC_KEY    0      /* key_down */
#define RPSRC_JOY    1      /* joy_test */
#define RPSRC_MUSIC  2      /* music_playing, music_detect */

#define KEY_DOWN(k)       SND_READ(RPSRC_KEY, key_down(k))
#define JOY_TEST(n)       SND_READ(RPSRC_JOY, joy_test(n))
#define MUSIC_PLAYING()   SND_READ(RPSRC_MUSIC, music_playing())
#define MUSIC_DETECT()    SND_READ(RPSRC_MUSIC, music_detect())

#endif
