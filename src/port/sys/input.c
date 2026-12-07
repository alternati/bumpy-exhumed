/* input.c: replaces the system part of JOYKEY.ASM and MOUSE.ASM for the port (milestone M3 of
   docs/PORT.md): the int 9 handler's key-down table, filled from the platform's scan codes
   (port_key, the backend's key hook: PC set-1 bytes, break = bit 7, as port 60h gave them), and
   and kb_install and kb_remove, which hook nothing. The table is JOYKEY's own, in DGROUP:
   key_down and the logical joystick (joy_init, joy_define, joy_test) are JOYKEY's routines,
   hand-written C in sys/joykey.c, called here as the C called them. The mouse is initialised and never
   read by the game (docs/PORT.md section 5): mouse_init does nothing. */
#include <stdint.h>

#include "x86/asmrt.h"
#include "../x86/dgwin.h"

/* JOYKEY.ASM's key table, in DGROUP: keytab_ptr is the word after joy_defs (16 far pointers),
   calib_count, the two button bytes, the two limit sets and the saved int 9 vector */
#define KEYTAB_PTR ((uint16_t)(dg_mod_JOYKEY + 0x40 + 2 + 1 + 1 + 4 + 4 + 4))
static int e0;

void port_key(uint8_t scancode)
{
    uint16_t tab;
    if (scancode == 0xE0 || scancode == 0xE1) { e0 = 1; return; }   /* the handler ignores the prefix */
    tab = (uint16_t)(asm_dg_read(KEYTAB_PTR) | asm_dg_read((uint16_t)(KEYTAB_PTR + 1)) << 8);
    asm_dg_write((uint16_t)(tab + (scancode & 0x7F)), (scancode & 0x80) ? 0 : 1);
    e0 = 0;
}

void kb_install(void) { }
void kb_remove(void) { }

/* JOYKEY's near routines, translated (x86/joykey.c), called as the C called them: the arguments
   on the stack, right to left, a far pointer as its segment then its offset */
#define JOYKEY_SEG 0x0000
static void arg(uint16_t v) { push16(v); }

void timer_poll(void);   /* sys/timer.c: plain play's ticks, by the clock */

char key_down(unsigned char scan)
{
    timer_poll();
    arg(scan); bumpy_c_call(0x7AB4); SP = (uint16_t)(SP + 2);
    return (char)AL;
}

void joy_init(void) { bumpy_c_call(0x7532); }

void joy_define(char n, char *def)
{
    uint16_t s, o;
    bumpy_far(def, &s, &o);
    arg(s); arg(o); arg((uint16_t)(int16_t)n);
    bumpy_c_call(0x7563); SP = (uint16_t)(SP + 6);
}

char joy_test(unsigned char n)
{
    timer_poll();
    arg(n); bumpy_c_call(0x75A2); SP = (uint16_t)(SP + 2);
    return (char)AL;
}

void mouse_init(void) { }
