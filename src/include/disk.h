/* disk.h: files, drives, the video mode (T7120). */
#ifndef DISK_H
#define DISK_H

struct fileent;

/* T7120.C: (was game */
/* T7120.C */
void sub_172EF(int (*handler)(), void (*cb)());
int sub_174D5(unsigned char drive, int mode);
int sub_1736F(int idx, int mode);
void sub_17307(struct fileent *table);
void sub_17319(int fd);
long sub_1745E(int fd, void *buf, long n, int unused);

#endif
