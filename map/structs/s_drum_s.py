KIND = 'struct'; TAG = 's_drum'; HEADER = 'bumpy.h'
TEXT = r'''/* a sound effect on a MIDI device (drums, sfx_out): midi_drum_on sends note-on 99h (channel
   10, General MIDI percussion) with this note number and velocity */
struct s_drum { unsigned char note, vel; };'''
