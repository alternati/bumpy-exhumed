/* timer.c: replaces TIMER.ASM's interrupt install for the port (milestone M3 of docs/PORT.md).
   The 500 Hz int 8 handler and its tick channels are game logic that the music and the speaker
   effects run on: they come with the translated TIMER, MUSIC and SPEAKER (M4, M5). Until then the
   install and the removal do nothing, and stopping a channel that never ran does nothing. */
void timer_install(void) { }
void timer_remove(void) { }
void timer_chan_stop(int chan) { (void)chan; }
