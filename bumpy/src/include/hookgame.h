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
#define RPSRC_MENU   3      /* video_menu, sound_menu: the choice */

#define KEY_DOWN(k)       SND_READ(RPSRC_KEY, key_down(k))
#define JOY_TEST(n)       SND_READ(RPSRC_JOY, joy_test(n))
#define MUSIC_PLAYING()   SND_READ(RPSRC_MUSIC, music_playing())
#define MUSIC_DETECT()    SND_READ(RPSRC_MUSIC, music_detect())

/* The two start-up menus wait for a function key inside assembly (GFXMODE's video menu, F2
   or F3; SNDMENU's sound menu, F5 to F8), where no hook reaches; all they leave behind is the
   choice, video_mode or sound_dev (and the never-read g_530E). So the menu is the read: under
   REPLAY and in the port the choice is recorded after the menu ran, and a replay does not run the
   menu (no text screen, no keys needed) and takes the choice from the recording (unless
   the session sets BUMPY_MENUS, src/replay/RPMENU.C). Under Turbo C the original call. */
#if defined(__TURBOC__) && !defined(REPLAY)
#define VIDEO_MENU()      video_menu()
#define SOUND_MENU()      sound_menu()
#else
/* src/replay/RPMENU.C, the same as before unless the session sets BUMPY_MENUS (then a
   replay runs both menus with the recorded choice's key down, and both builds dump the text
   screen after each) */
void rp_video_menu(void);
void rp_sound_menu(void);
#define VIDEO_MENU()      rp_video_menu()
#define SOUND_MENU()      rp_sound_menu()
#endif

/* In the replay DOS build only, the frame wait, the timer's install and
   removal and the sound entries go through src/replay/RPSOUND.C, which (with RPSOUND set in DOS)
   ticks TIMER from the frame wait as the port does and logs the sound devices' port writes. Names
   only: the exact build and the port see the original calls. */
#if defined(__TURBOC__) && defined(REPLAY)
#define vsync_wait        rp_vsync_wait
#define timer_install     rp_timer_install
#define timer_remove      rp_timer_remove
#define snd_tone_sweep    rp_snd_tone_sweep
#define snd_noise_sweep   rp_snd_noise_sweep
#define snd_silence       rp_snd_silence
#define music_detect      rp_music_detect
#define music_set_device  rp_music_set_device
#define music_play        rp_music_play
#define music_playing     rp_music_playing   /* The title's music ticks by its polls */
#define music_stop        rp_music_stop
#define midi_drum_on      rp_midi_drum_on
#endif

#endif
