/* target: T7120 */
/* opts: -mc -G -O -k- */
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

extern unsigned char cur_path_step_ch;  /* DS:792A, name chosen */
void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_32C;
struct s_A0D8;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_xyz;

/* T0203.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt tile_spr_xy[96];
extern struct s_pt cellxy[96];
extern struct s_pt wall_spr_xy[96];
extern struct s_obj blitdesc;

/* T0BF9.C */
extern unsigned char s_anim_timer0;  /* DS:855D, name chosen */
extern unsigned char column_of_ball;  /* DS:855E, name chosen */
extern int save_col0;  /* DS:A0CA, name chosen */
extern int cur_y_cnt;  /* DS:A0CC, name chosen */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (ball_up_path) */
extern struct s_hs hiscores[7];
extern struct fileent gamefiles[19];

/* DATA25AE.C */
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

void video_mode_set(unsigned char mode)
{
    _AL = mode;
    _AH = 0;
    geninterrupt(0x10);
}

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

int disk_get_drive(void)
{
    return getdisk();
}

int disk_get_curdir(int drive, char *dir)
{
    return getcurdir(drive, dir);
}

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

void disk_err_install(int (*handler)(), void (*cb)())
{
    disk_swap_cb = cb;
    harderr(handler);
    disk_err_installed = 1;
}

void file_table_set(struct fileent *table)
{
    file_tab = table;
}

void file_close(int fd)
{
    register int r;
    r = close(fd);
}

long file_size(int idx)
{
    int fd;
    long len;

    fd = open(file_tab[idx].name, 0x8000);
    len = filelength(fd);
    close(fd);
    return len;
}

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

long file_read(int fd, void *buf, long n, int unused)
{
    long r;
    r = file_io_chunked(read, fd, buf, n);
    return r;
}

int file_write(int fd, void *buf, long n, int unused)
{
    long r;
    r = file_io_chunked(write, fd, buf, n);
    return r;
}

void disk_set_drive(int drive)
{
    setdisk(drive);
}

int disk_chdir(char *path)
{
    return chdir(path);
}

static void disk_swap_none(void)
{
}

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
