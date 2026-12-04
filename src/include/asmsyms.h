/* asmsyms.h: declarations. */
#ifndef ASMSYMS_H
#define ASMSYMS_H

struct s_obj;

/* A7532.ASM */
void sub_17563(char, char *);
char sub_175A2(unsigned char);
char sub_17AB4(unsigned char);

/* A7B4A.ASM */
void sub_17B4A(struct s_obj *);
void sub_17B5A(void *, long, long);
void sub_17BAD(char *);
void sub_17BBD(char);
void sub_17BCA(int);
void sub_17BDD(int);
void sub_17E18(int);
void sub_17B93(void *, int);

/* A808E.ASM */
void *sub_1808E(long, char);
void sub_1809E(void *);

/* A80AC.ASM */
void sub_180AC(void *);
int sub_188E5(void);
void sub_1891E(int);
void sub_18977(void *, void *, int);
int sub_18999(void);
void sub_189A8(void);
void sub_18A07(int, int);

/* A927C.ASM */
void sub_193A4(int);
int sub_193B1(void);

/* A93B8.ASM */
void sub_193C8(void *);
void sub_1942A(void *);
void sub_1946E(void);
void sub_19488(int, int, int, int, int, int, int, int);
void sub_19502(int, int, int, int, int, int);

/* A97A4.ASM */
void sub_197C5(int, int);
void sub_19814(int);
void sub_19821(int, int, int, int);
void sub_19864(void);

/* S0AB9B.ASM */
extern int g_541D;

/* S102C.ASM */
extern int g_689C;

#endif
