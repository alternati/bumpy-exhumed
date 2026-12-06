/* target: SFX */
/* opts: -mc -G -O -N -Z */
/* SFX.C: sound effects from C: the device choice at start-up, and one effect as a MIDI drum note or a PC speaker sweep.
   Code only: its variables and tables are defined in GAME.C and STEPS.C (one _BSS block, two _DATA blocks,
   as in the original), and reached through game.h. Split from STEPS.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject: code of the original's second C file (the one of password_input); its end at 711Fh is PROVED (the pad byte before DISKIO). */
/* Neighbours: uses MUSIC (3), SPEAKER (2), GAMEDAT1 (1), SNDMENU (1); used by GAME (2), BALLMOVE (1), BOARDFX (1), GAMEDAT2 (1), MONSTER (1), PATHSTEP (1), STARTUP (1), STEPS (1). */
#include "bumpy.h"
#include "anim.h"
#include "blit.h"
#include "disk.h"
#include "dosmem.h"
#include "game.h"
#include "input.h"
#include "music.h"
#include "start.h"
#include "sys.h"

void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was asmsyms.h) */
/* asmsyms.h: declarations. */

struct s_obj;

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_decor;
struct s_level;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_drawspr;

/* STARTUP.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt tile_spr_xy[96];
extern struct s_pt cellxy[96];
extern struct s_pt wall_spr_xy[96];
extern struct s_obj blitdesc;

/* GAME.C */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (ball_up_path) */
extern struct s_hs hiscores[7];
extern struct fileent gamefiles[19];

/* GAMEDAT1.C */
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (sound_dev == 4): a drum note (sfx_out) */
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char wasel_01[32];
extern unsigned char wasel_02[32];
extern unsigned char wasel_08[32];
extern unsigned char wasel_09[32];

#define OBJ(p) ((struct s_obj *)(p))

/* Unless sound is off (0x8000), masks the chosen device with the detected ones and starts it (music_detect,
   music_set_device). */
void sound_dev_setup(void)
{
    register int m;

    if (sound_dev != SND_NONE) {
        m = music_detect();
        sound_dev = sound_dev & m;
        music_set_device(sound_dev);
    }
}

/* Plays sound effect `effect` unless sound is off. */
void sfx_play(unsigned char effect)
{
    if (sound_dev != SND_NONE)
        sfx_out(effect);
}

/* Sound effect `effect`: a MIDI drum note (sound_dev == 4) or a PC-speaker sweep. */
void sfx_out(unsigned char effect)
{
    /* On a MIDI device every effect is one drum note from the table drums. Otherwise the PC speaker plays
       a sweep: snd_tone_sweep and snd_noise_sweep take a tick channel (always 2) and the sweep's numbers
       (not all identified: see SPEAKER.ASM). Effects named elsewhere in the code: 3 the death, 8 a hop,
       0Bh all items taken, 0Eh an item. */
    if (sound_dev == SND_MT32)
        midi_drum_on(drums[effect].note, drums[effect].vel);
    else
        switch (effect) {
        case 1:
            snd_tone_sweep(2, 30, 1000, 1, 10, 450, 1, 1);
            break;
        case SFX_LONGHOP:
            snd_tone_sweep(2, 40, 800, 1, -10, 450, 1, 1);
            break;
        case SFX_FALL:
            snd_tone_sweep(2, 400, 440, 1, -1, 499, 4, -1);
            break;
        case SFX_TILE_DROP:
            snd_tone_sweep(2, 90, 220, 1, -1, 100, 1, 4);
            break;
        case 5:
            snd_tone_sweep(2, 25, 1000, 1, 10, 440, 1, 2);
            break;
        case 6:
            snd_tone_sweep(2, 20, 1100, 1, 10, 440, 2, 5);
            break;
        case 7:
            snd_tone_sweep(2, 15, 1200, 1, 10, 440, 1, 3);
            break;
        case SFX_HOP:
            snd_tone_sweep(2, 40, 220, 1, -5, 100, 1, 5);
            break;
        case 9:
            snd_tone_sweep(2, 30, 50, 1, 20, 450, 1, 1);
            break;
        case 10:
            snd_tone_sweep(2, 15, 200, 1, 50, 349, 1, 10);
            break;
        case SFX_ALL_ITEMS:
            snd_noise_sweep(2, 40, 20, 499, 1, -4);
            break;
        case 12:
            snd_tone_sweep(2, 30, 1200, 1, 10, 420, 1, 2);
            break;
        case 13:
            snd_tone_sweep(2, 20, 200, 1, 50, 349, 2, 15);
            break;
        case SFX_ITEM:
            snd_tone_sweep(2, 50, 10, 1, 4, 200, 10, 0);
            break;
        case SFX_WALL_BUMP:
            snd_tone_sweep(2, 400, 300, 1, 2, 100, 2, 1);
            break;
        case 16:
            snd_tone_sweep(2, 30, 1200, 1, 10, 420, 1, 2);
            break;
        case SFX_WALL_OPEN:
            snd_noise_sweep(2, 40, 20, 499, 1, -4);
            break;
        case 18:
            snd_noise_sweep(2, 80, 30, 499, 2, -4);
            break;
        case 19:
            snd_tone_sweep(2, 800, 300, 1, 1, 100, 2, 1);
            break;
        case SFX_BOUNCE:
            snd_tone_sweep(2, 50, 10, 1, 4, 200, 10, 0);
            break;
        case SFX_FLY_END:
            snd_tone_sweep(2, 30, 600, 1, 10, 450, 1, 1);
            break;
        }
}

/* Empty: the do-nothing path step and monster-path handler (pathsteps, mon_cell_by_path, mon_after_path). */
void step_none(void)
{
}
