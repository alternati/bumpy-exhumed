/* input.h: joystick, keyboard and mouse (JOYKEY, MOUSE). */
#ifndef INPUT_H
#define INPUT_H

/* JOYKEY.ASM */
void joy_define(char, char *);
void joy_init(void);
char joy_test(unsigned char);
void kb_install(void);
void kb_remove(void);
char key_down(unsigned char);
extern char keytab[];  /* JOYKEY.ASM: nonzero while the key is down */

/* MOUSE.ASM */
void mouse_init(void);

#endif
