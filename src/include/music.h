/* music.h: the MIDI/AdLib music player (MUSIC). */
#ifndef MUSIC_H
#define MUSIC_H

/* MUSIC.ASM */
void blit_mem_to_mem(void *);
void blit_mem_to_page(void *);
void midi_drum_on(int, int);
int music_detect(void);
void music_play(void *, void *, int);
int music_playing(void);
void music_set_device(int);
void music_stop(void);

#endif
