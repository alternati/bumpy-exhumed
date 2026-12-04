/* input.h: joystick, keyboard and mouse (A7532, A927C). */
#ifndef INPUT_H
#define INPUT_H

/* A7532.ASM */
void joy_define(char, char *);
void joy_init(void);
char joy_test(unsigned char);
void kb_install(void);
void kb_remove(void);
char key_down(unsigned char);

/* A927C.ASM */
void mouse_init(void);
void rnd_seed(int);
int rnd_word(void);

#endif
