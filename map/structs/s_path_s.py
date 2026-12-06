KIND = 'struct'; TAG = 's_path'; HEADER = 'bumpy.h'
TEXT = r'''/* a sound effect on a MIDI device (drums, sfx_out): midi_drum_on sends note-on 99h (channel
   10, General MIDI percussion) with this note number and velocity */
struct s_drum { unsigned char note, vel; };
struct s_anim { unsigned char newval, pad; unsigned char *script; };      /* an animation (tileanims: tile grid, wallanims: wall grid): the value the cell takes, the frame script */
struct fileent { char *name; unsigned char drive; char pad; int32 size; };  /* a data file: name, its drive letter ('z': none), size */
struct s_path { unsigned char n, flip; void *steps; };     /* a movement script: n steps of 3 bytes (frame, dx, dy); flip negates dx */'''
