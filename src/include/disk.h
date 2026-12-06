/* disk.h: files, drives, the video mode (DISKIO). */
#ifndef DISK_H
#define DISK_H

struct fileent;

/* DISKIO.C: DISKIO */
void disk_err_install(int (*handler)(), void (*cb)());
int disk_check(unsigned char drive, int mode);
int file_open(int idx, int mode);
void file_table_set(struct fileent *table);
void file_close(int fd);
long file_read(int fd, void *buf, long n, int unused);

#endif
