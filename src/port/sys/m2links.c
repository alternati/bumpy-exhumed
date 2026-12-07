/* m2links.c: milestone M2's stand-ins (docs/PORT.md) for the runtime names whose own files
   M2 does not build yet: the sound layer (runtime/port/sound: BUMPY has its own drivers, M5) and the x86 machine
   (runtime/port/x86: asm2c, M4). Values say "not recording, not replaying"; a function that M2
   should never reach stops the port like a link stub. Each goes when its milestone lands. */
#include <stdint.h>

void port_stub(const char *name);

void audio_speaker(unsigned hz, uint64_t t_us) { (void)hz; (void)t_us; }   /* sound, M5: silent */
uint64_t ail_now_us(void) { return 0; }

void port_dos_int0(void) { port_stub("port_dos_int0 (M4)"); }
void int0_install(void) { }

/* The EXE's DGROUP image (port.h): BUMPY takes nothing from its EXE; the C library's tables the
   runtime reads from it come with M3. */
unsigned char port_dgroup_image[0x10000];

void ail_pit_advance(uint64_t ns) { (void)ns; }    /* sound, M5: nothing to advance */
void kbd_tick_ms(uint32_t ms) { (void)ms; }        /* the x86 keyboard controller (M4): no typematic repeat yet */
