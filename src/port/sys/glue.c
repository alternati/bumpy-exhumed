/* glue.c: the glue table (the runtime's x86/asmrt.c, asm_glues): every place where translated
   code, or the C through bumpy_c_call, reaches a routine that is hand-written C (M7,
   readable C). One entry per entry point of a module taken out
   of src/port/asm2c_spec.py's MODULES. */
#include <stdint.h>
#include "x86/asmrt.h"

uint32_t hugeptr_add(void), hugeptr_sub(void), hugeptr_norm(void);   /* sys/hugeptr.c */

/* sys/speaker.c */
uint32_t speaker_io_delay(void);
uint32_t speaker_off_test(void);
uint32_t speaker_spk_on(void);
uint32_t speaker_spk_off(void);
uint32_t speaker_priority_claim(void);
uint32_t speaker_silence(void);
uint32_t speaker_tone_sweep(void);
uint32_t speaker_noise_sweep(void);
uint32_t speaker_noise(void);
uint32_t speaker_noise_isr(void);
uint32_t speaker_sweep_isr(void);
uint32_t speaker_nsweep_isr(void);

/* sys/gfxrect.c */
uint32_t gfxrect_fill_planar(void);
uint32_t gfxrect_fill_plane_store(void);
uint32_t gfxrect_fill_plane_and(void);
uint32_t gfxrect_fill_far(void);

/* sys/vsync.c */
uint32_t vsync_wait_far(void);
uint32_t vsync_wait_crt(void);
uint32_t vsync_none_tandy(void);
uint32_t vsync_none_mcga(void);
uint32_t vsync_wait_mono(void);

#define HUGEPTR_SEG 0x0CDA
const struct asm_glue asm_glues[] = {
    { HUGEPTR_SEG, 0x0000, hugeptr_add,  "_farptr_add_far" },
    { HUGEPTR_SEG, 0x0045, hugeptr_sub,  "_farptr_sub_far" },
    { HUGEPTR_SEG, 0x0089, hugeptr_norm, "_farptr_norm_far" },
    { 0x0000, 0x9434, speaker_io_delay, "_snd_io_delay" },
    { 0x0000, 0x9439, speaker_off_test, "_snd_off_test" },
    { 0x0000, 0x9440, speaker_spk_on, "_snd_spk_on" },
    { 0x0000, 0x9451, speaker_spk_off, "_snd_spk_off" },
    { 0x0000, 0x945B, speaker_priority_claim, "_snd_priority_claim" },
    { 0x0000, 0x946E, speaker_silence, "_snd_silence" },
    { 0x0000, 0x9488, speaker_tone_sweep, "_snd_tone_sweep" },
    { 0x0000, 0x9502, speaker_noise_sweep, "_snd_noise_sweep" },
    { 0x0000, 0x956D, speaker_noise, "_snd_noise" },
    { 0x0000, 0x95B5, speaker_noise_isr, "noise_isr" },
    { 0x0000, 0x9631, speaker_sweep_isr, "sweep_isr" },
    { 0x0000, 0x96C4, speaker_nsweep_isr, "nsweep_isr" },
    { 0x0AB9, 0x0000, gfxrect_fill_planar, "_rect_fill_planar" },
    { 0x0AB9, 0x0047, gfxrect_fill_plane_store, "_fill_plane_store" },
    { 0x0AB9, 0x00E4, gfxrect_fill_plane_and, "_fill_plane_and" },
    { 0x0AB9, 0x0179, gfxrect_fill_far, "_rect_fill_far" },
    { 0x1036, 0x0000, vsync_wait_far, "_vsync_wait_far" },
    { 0x1036, 0x0015, vsync_wait_crt, "_vsync_wait_crt" },
    { 0x1036, 0x0023, vsync_none_tandy, "_vsync_none_tandy" },
    { 0x1036, 0x0024, vsync_none_mcga, "_vsync_none_mcga" },
    { 0x1036, 0x0025, vsync_wait_mono, "_vsync_wait_mono" },
    { 0, 0, 0, 0 }
};
const int asm_nglues = (int)(sizeof asm_glues / sizeof asm_glues[0]) - 1;
