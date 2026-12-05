KIND = 'struct'; TAG = 'fileent'; HEADER = 'bumpy.h'
TEXT = r'''/* a sound effect on a MIDI device (drums, sfx_out): midi_drum_on sends note-on 99h (channel
   10, General MIDI percussion) with this note number and velocity */
struct s_drum { unsigned char note, vel; };
struct s_anim { unsigned char newval, pad; unsigned char *script; };      /* an animation (tileanims: tile grid, wallanims: wall grid): the value the cell takes, the frame script */
struct fileent { char *name; unsigned char drive; char pad; long size; };   /* a data file: name, its drive letter ('z': none), size */'''
