/* input.h: joystick, keyboard and mouse (A7532, A927C). */
#ifndef INPUT_H
#define INPUT_H

/* A7532.ASM */
void joy_define(char, char *);
char joy_test(unsigned char);
char key_down(unsigned char);

/* A927C.ASM */
void rnd_seed(int);
int rnd_word(void);

#endif
