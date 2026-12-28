# sound/: music and sound effects

- `MUSIC.ASM` (assembly in the original): plays a standard MIDI file from memory (format 0 or 1, up to 16
  tracks) on a tick channel of the timer; outputs: MPU-401 (MT-32), AdLib (OPL2, patches of 30 bytes,
  `STRUC OPLPATCH`) and the PC speaker. Its header lists what the player does not decode (running status
  and others); the one shipped song, BUMPY.MID, needs none of it (tools/midcheck.py).
- `SPEAKER.ASM`: the PC speaker effects: three tick handlers (tone sweep, noise, noise sweep) on tick
  channel 2, with a priority rule between effects.
- `SNDMENU.ASM`, segment 102Ch: the start-up menu in text mode; F5..F8 choose the device (`_sound_dev`).
- `SFX.C`: `sfx_play(n)` for the game. Two number spaces: on the speaker and the AdLib n is a case of
  sfx_out's switch (`SFX_*`), on the MT-32 an index into `drums[]` (`SFXM_*`); the callers pick by
  `sound_dev`.

Needs: `sys/TIMER.ASM` (tick channels). Open: MUSIC has 33 instructions with bare hex literals (register
sweeps' bounds, dead patch calls), and several routines with no caller (docs/FINDINGS.md).
