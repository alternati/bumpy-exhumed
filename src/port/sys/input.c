/* input.c: replaces the system part of JOYKEY.ASM and MOUSE.ASM for the port (milestone M3 of
   docs/PORT.md): the int 9 handler's key-down table, filled from the platform's scan codes
   (port_key, the backend's key hook: PC set-1 bytes, break = bit 7, as port 60h gave them), and
   key_down, which reads it. kb_install and kb_remove hook nothing. The mouse is initialised and never
   read by the game (docs/PORT.md section 5): mouse_init does nothing. The logical joystick
   (joy_init, joy_define, joy_test) is game logic over this table and the game port: still stubs. */
#include <stdint.h>

static volatile unsigned char key_table[128];   /* 1 while the key of this scan code is down */
static int e0;

void port_key(uint8_t scancode)
{
    if (scancode == 0xE0 || scancode == 0xE1) { e0 = 1; return; }   /* the handler ignores the prefix */
    key_table[scancode & 0x7F] = (scancode & 0x80) ? 0 : 1;
    e0 = 0;
}

void kb_install(void) { }
void kb_remove(void) { }

char key_down(unsigned char scan)
{
    return (char)key_table[scan & 0x7F];
}

void mouse_init(void) { }
