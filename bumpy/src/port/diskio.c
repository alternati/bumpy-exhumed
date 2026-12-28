/* diskio.c: the port's DISKIO.C (src/disk/DISKIO.C is `port: dos-only`). The same functions, on the
   host's files: the file table the game passes (levelfiles, gamefiles), files opened by their index in
   it, read whole. The game's folder is $BUMPY_DATA, or the current directory. Names are the table's
   (8.3, upper case, "SPRITE  .BIN" with the padding of the original): the padding is dropped and the
   name is tried as written, then in lower case, so a folder copied from DOS or from a case-sensitive
   file system both work. Milestone M2 of docs/PORT.md: reads only; the game writes no file.

   As DOS: file_read asks for the table's size and gets the file's (the sizes are capacities,
   docs/PORT.md section 7), and disk_check reads QUELDISK as DISKIO.C does. Not as DOS: after ten
   failed opens file_open returns -1 instead of disk_check's answer (docs/FINDINGS.md: a fix, as no disk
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

/* --skip-protection (main.c sets port_skip_protection): what the copy-protection question
   does to the random numbers, at the moment it would come, without asking it. world_load asks it
   (GAME.C copy_protect, its only caller) when world_id > 1 and protect_state is 0, then reads the
   world's files: levelfiles[0] first, which nothing else opens. copy_protect seeds the generator with
   title_wait_seed and draws until a draw's low four bits are 2 or more (the platform it asks about);
   a right answer leaves it there. Nothing between its return and that open uses the generator, so
   doing it here leaves the same state. Once a run, as protect_state, which nothing clears.
   BUMPY_RNDTRACE=1 logs the generator's state here, with or without the option (tests/gameopts.sh). */
int port_skip_protection;
extern struct fileent levelfiles[10];
extern uint16_t rnd_value, rnd_mix_b, rnd_mix_c;        /* sys/random.c */
extern unsigned char world_id;                           /* game.h */
extern int16 title_wait_seed;                            /* game.h */
void rnd_seed(int seed);
int rnd_word(void);
/* BUMPY_TEST_WORLD_DONE=1, a test: at the first random draw after world 1's files (the first frame
   of a level: the game draws only in levels and in the question), all of world 1's levels are
   marked done, so when that level ends (a life lost) world_all_done is true and the game takes the
   finished-world path: world_id++, password_show, world_load, the question. */
extern void (*rnd_draw_hook)(void);                      /* sys/random.c */
static void test_world_done(void)
{
    extern unsigned char *s_map_table;
    int i;
    for (i = 1; s_map_table[i * 9] != 0xFF; i++)
        s_map_table[i * 9] = 1;
    rnd_draw_hook = 0;
    fprintf(stderr, "bumpy: BUMPY_TEST_WORLD_DONE: world 1's %d levels marked done\n", i - 1);
}

static void world_files_open(void)
{
    static int skipped;
    if (port_skip_protection && !skipped && world_id > 1) {
        int k;
        skipped = 1;
        rnd_seed(title_wait_seed);
        while ((k = rnd_word() & 0x0F) < 2)
            ;
        fprintf(stderr, "bumpy: --skip-protection: world %d entered without the question; its random draws made (seed %04X, platform %d)\n",
                world_id, (unsigned)(uint16_t)title_wait_seed, k);
    }
    if (getenv("BUMPY_TEST_WORLD_DONE") && world_id == 1)   /* a test (tests/gameopts.sh): see below */
        rnd_draw_hook = test_world_done;
    if (getenv("BUMPY_RNDTRACE"))
        fprintf(stderr, "bumpy: rnd at world %d's files: %04X %04X %04X\n", world_id, rnd_value, rnd_mix_b, rnd_mix_c);
}

int file_open(int idx, int mode)
{
    if (file_tab == levelfiles && idx == 0)
        world_files_open();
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
