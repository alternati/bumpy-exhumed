/* diskio.c: the port's DISKIO.C (src/disk/DISKIO.C is `port: dos-only`). The same functions, on the
   host's files: the file table the game passes (levelfiles, gamefiles), files opened by their index in
   it, read whole. The game's folder is $BUMPY_DATA, or the current directory. Names are the table's
   (8.3, upper case, "SPRITE  .BIN" with the padding of the original): the padding is dropped and the
   name is tried as written, then in lower case, so a folder copied from DOS or from a case-sensitive
   file system both work. Milestone M2 of docs/PORT.md: reads only; the game writes no file.

   As DOS: file_read asks for the table's size and gets the file's (the sizes are capacities,
   docs/PORT.md section 7), and disk_check reads QUELDISK as DISKIO.C does. Not as DOS: after ten
   failed opens file_open returns -1 instead of disk_check's answer (FINDINGS.md: a fix, as no disk
   swap can happen on a host), and the critical-error handler is only recorded. */
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* The host's open, read and close (declared above), not compat.h's Borland ones, which it maps them to. */
#include "compat.h"
#undef open
#undef read
#undef write
#undef close
#include "bumpy.h"
#include "disk.h"

unsigned char disk_err_installed = 0;
char cur_disk_letter = 'a';
struct fileent *file_tab;
void (*disk_swap_cb)();
unsigned char disk_id_buf[4];

/* the host's O_RDONLY: compat.h redefines the name as Borland's value, 1, which is the host's O_WRONLY
   (every read returned nothing and the game asked for the other disk). On
   Windows also the host's binary flag (_O_BINARY, 0x8000 in MSVCRT; compat.h takes the name O_BINARY
   for Borland's): without it the C library reads in text mode, a read stops at the first 1Ah byte
   and drops CRs, unpack_chunks got 2B1h bytes of a 4626h-byte file, and the wrong length sent
   HUGEPTR's clear over DGROUP's jump tables (docs/PORT.md, M7). */
#ifdef _WIN32
#define HOST_RDONLY _O_BINARY
#else
#define HOST_RDONLY 0
#endif

static int open_name(const char *name)
{
    char clean[64], path[1024];
    const char *dir = getenv("BUMPY_DATA");
    size_t n = 0, i;
    int fd;

    for (i = 0; name[i] && n < sizeof clean - 1; i++)
        if (name[i] != ' ')
            clean[n++] = name[i];
    clean[n] = 0;
    snprintf(path, sizeof path, "%s/%s", dir && *dir ? dir : ".", clean);
    if ((fd = open(path, HOST_RDONLY)) >= 0)
        return fd;
    for (i = 0; clean[i]; i++)
        clean[i] = (char)tolower((unsigned char)clean[i]);
    snprintf(path, sizeof path, "%s/%s", dir && *dir ? dir : ".", clean);
    return open(path, HOST_RDONLY);
}

void disk_err_install(int (*handler)(), void (*cb)())
{
    (void)handler;
    disk_swap_cb = cb;
    disk_err_installed = 1;
}

void file_table_set(struct fileent *table)
{
    file_tab = table;
}

void file_close(int fd)
{
    close(fd);
}

int32 file_read(int fd, void *buf, int32 n, int unused)
{
    int32 total = 0;
    ssize_t got;

    (void)unused;
    while (total < n && (got = read(fd, (char *)buf + total, (size_t)(n - total))) > 0)
        total += (int32)got;
    return total;
}

int disk_check(unsigned char drive, int mode)
{
    int fd;

    (void)mode;
    fd = open_name("QUELDISK");
    if (getenv("BUMPY_DISKTRACE")) fprintf(stderr, "bumpy: disk_check drive %02X fd %d\n", drive, fd);
    if (fd > 0) {
        memset(disk_id_buf, 0, sizeof disk_id_buf);
        file_read(fd, disk_id_buf, 4L, 0);
        file_close(fd);
        if (getenv("BUMPY_DISKTRACE")) fprintf(stderr, "bumpy: QUELDISK %02X\n", disk_id_buf[0]);
        fd = disk_id_buf[0] - drive;
        if (disk_id_buf[0] == 'z' || drive == 'z')
            fd = 0;
    }
    return fd;
}

int file_open(int idx, int mode)
{
    int tries = 0, r = 0;

    if (file_tab[idx].drive != 'z') {
        do {
            if ((r = disk_check(file_tab[idx].drive, mode)) != 0 && disk_swap_cb)
                disk_swap_cb(file_tab[idx].drive);
        } while (r && tries++ < 10);
    }
    if (r)
        return -1;
    if (getenv("BUMPY_DISKTRACE")) fprintf(stderr, "bumpy: file_open %d %s\n", idx, file_tab[idx].name);
    cur_disk_letter = (char)file_tab[idx].drive;
    if ((r = open_name(file_tab[idx].name)) < 0) {
        fprintf(stderr, "bumpy: cannot open %s (set BUMPY_DATA to the game's folder)\n", file_tab[idx].name);
        return -1;
    }
    return r;
}

/* Int 10h AH=0 in DOS (DISKIO.C): main sets text mode 3 at exit, and so does a replay's end
   (rpgame.h's RP_SHUTDOWN). The emulated card's mode set, as the translated assembly's
   int 10h does it (x86/dgwin.c). */
void vga_set_mode(int m);
void video_mode_set(unsigned char mode)
{
    vga_set_mode(mode & 0x7F);
}
