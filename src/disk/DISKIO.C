/* target: DISKIO */
/* opts: -mc -G -O -k- */
/* DISKIO.C: files and disks, on top of the C library.
   Does: the file table (file_table_set) and files by their index in it (file_open, file_size,
   file_read, file_write, file_close; reads and writes go in chunks of FA00h bytes through a huge
   pointer), the drive and directory calls, a directory listing, the critical-error handler's install,
   disk_check for the disk-swap prompt, and video_mode_set (int 10h).
   Offers: those functions (disk.h). Needs: the C library only; the callers pass their own tables.
   File N of the original: compiled without -N (no stack checks), unlike the game's files, and with its
   own _DATA and three _BSS variables (my reading: a module written apart from the game's files). */
/* Boundary: PROVED by the bytes: compiled without the stack check, unlike the code before it, and word-aligned after the pad byte at 711Fh. */
/* Neighbours: uses nothing; used by STARTUP (5), GAME (4), HISCORE (4). */
#include "bumpy.h"
#include <dos.h>
#include <dir.h>
#include <io.h>
#include "anim.h"
#include "blit.h"
#include "disk.h"
#include "game.h"
#include "music.h"
#include "start.h"

void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_decor;
struct s_level;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_drawspr;

/* STARTUP.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt tile_spr_xy[96];
extern struct s_pt cellxy[96];
extern struct s_pt wall_spr_xy[96];
extern struct s_obj blitdesc;

/* GAME.C */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (ball_up_path) */
extern struct s_hs hiscores[7];
extern struct fileent gamefiles[19];

/* GAMEDAT1.C */
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (sound_dev == 4): a drum note (sfx_out) */
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char wasel_01[32];
extern unsigned char wasel_02[32];
extern unsigned char wasel_08[32];
extern unsigned char wasel_09[32];

unsigned char disk_err_installed = 0;
char cur_disk_letter = 'a';

struct fileent *file_tab;
void (*disk_swap_cb)();
unsigned char disk_id_buf[4];

static void disk_swap_none(void);

/* Int 10h AH=0: sets the video mode (main sets text mode 3 at exit). */
void video_mode_set(unsigned char mode)
{
    _AL = mode;
    _AH = 0;
    geninterrupt(0x10);
}

/* Findfirst/findnext listing of a pattern into a buffer, dirs starred, ESC-L separated; no caller. */
int dir_list(char *pattern, char *out)
{
    struct ffblk ff;
    unsigned char i;
    int n = 0;

    if (findfirst(pattern, &ff, 0x10) == -1)
        return -1;
    do {
        if (ff.ff_name[0] != '.') {
            if (ff.ff_attrib == 0x10)
                out[n++] = '*';
            for (i = 0; ff.ff_name[i] != 0; i++)
                out[n++] = ff.ff_name[i];
            i += (ff.ff_attrib == 0x10);
            for (; i < 14; i++)
                out[n++] = ' ';
        }
    } while (findnext(&ff) == 0 && n < 0x56A);
    for (n = 0; out[n] != 0; n++) {
        if (out[n] == ' ') {
            while (out[n] == ' ')
                n++;
            out[n = n - 2] = 0x1B;
            out[n = n + 1] = 'L';
        }
    }
    return 0;
}

/* Returns getdisk(); no caller. */
int disk_get_drive(void)
{
    return getdisk();
}

/* Returns getcurdir(drive, dir); no caller. */
int disk_get_curdir(int drive, char *dir)
{
    return getcurdir(drive, dir);
}

/* Calls a read/write function in 0xFA00-byte chunks, advancing a huge pointer; returns the total. */
long file_io_chunked(int (*fn)(int, void *, unsigned), int fd, char *buf, long count)
{
    unsigned char err = 0;
    unsigned got = 0;
    long total = 0;
    long tmp;
    unsigned chunk;

    while (count != 0 && !err) {
        if (count > 0xFA00L) {
            chunk = 0xFA00;
            count -= 0xFA00L;
        } else {
            chunk = count;
            count = 0;
        }
        got = fn(fd, buf, chunk);
        err = got != chunk;
        total += got;
        tmp = ((unsigned *)&buf)[0];
        tmp += got;
        ((unsigned *)&buf)[0] = tmp;
        ((unsigned *)&tmp)[0] = 0;
        if (tmp != 0)
            *(long *)&buf += 0x10000000L;
    }
    return total;
}

/* Stores the disk-swap callback and installs the harderr handler. */
void disk_err_install(int (*handler)(), void (*cb)())
{
    disk_swap_cb = cb;
    harderr(handler);
    disk_err_installed = 1;
}

/* Sets the file table (levelfiles, gamefiles) that file_open indexes. */
void file_table_set(struct fileent *table)
{
    file_tab = table;
}

/* Closes a file handle. */
void file_close(int fd)
{
    register int r;
    r = close(fd);
}

/* Opens table entry idx, returns filelength; no caller. */
long file_size(int idx)
{
    int fd;
    long len;

    fd = open(file_tab[idx].name, 0x8000);
    len = filelength(fd);
    close(fd);
    return len;
}

/* Opens file table entry idx, checking the disk (disk_check) and calling the swap callback, up to 10 tries. */
int file_open(int idx, int mode)
{
    unsigned char tries = 0;
    int r;

    if (!disk_err_installed)
        disk_swap_cb = disk_swap_none;
    if (file_tab[idx].drive != 'z') {
        do {
            if ((r = disk_check(file_tab[idx].drive, mode)) != 0)
                disk_swap_cb(file_tab[idx].drive);
        } while (r && tries++ < 10);
    }
    if (tries <= 10) {
        cur_disk_letter = file_tab[idx].drive;
        do {
            if ((r = open(file_tab[idx].name, mode | 0x8004, 0x180)) < 0)
                disk_swap_cb(file_tab[idx].drive);
        } while (r < 0 && tries++ < 10);
    }
    return r;
}

/* Reads n bytes (long) through file_io_chunked(read). */
long file_read(int fd, void *buf, long n, int unused)
{
    long r;
    r = file_io_chunked(read, fd, buf, n);
    return r;
}

/* Writes n bytes (long) through file_io_chunked(write); no caller. */
int file_write(int fd, void *buf, long n, int unused)
{
    long r;
    r = file_io_chunked(write, fd, buf, n);
    return r;
}

/* Setdisk(drive); no caller. */
void disk_set_drive(int drive)
{
    setdisk(drive);
}

/* Chdir(path); no caller. */
int disk_chdir(char *path)
{
    return chdir(path);
}

/* Static empty default swap callback when none was installed. */
static void disk_swap_none(void)
{
}

/* Reads QUELDISK and compares its disk letter with the wanted one ('z' = any); 0 when right. */
int disk_check(unsigned char drive, int mode)
{
    int fd;

    fd = open("QUELDISK", mode | 0x8004, 0x180);
    if (fd > 0) {
        file_read(fd, disk_id_buf, 4L, 0);
        file_close(fd);
        fd = disk_id_buf[0] - drive;
        if (disk_id_buf[0] == 'z' || drive == 'z')
            fd = 0;
    }
    return fd;
}
