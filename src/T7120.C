/* target: T7120 */
/* opts: -mc -G -O -k- */
#include <dos.h>
#include <dir.h>
#include <io.h>

struct disk_file {
    char *name;
    unsigned char drive;
    char pad[5];
};

unsigned char g_4CE6 = 0;
char g_4CE7 = 'a';

struct disk_file *g_A1B4;
void (*g_A1B8)();
unsigned char g_A1BA[4];

static void sub_174D4(void);

void sub_17120(unsigned char mode)
{
    _AL = mode;
    _AH = 0;
    geninterrupt(0x10);
}

int sub_1712C(char *pattern, char *out)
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

int sub_1721D(void)
{
    return getdisk();
}

int sub_17221(int drive, char *dir)
{
    return getcurdir(drive, dir);
}

long sub_17235(int (*fn)(int, void *, unsigned), int fd, char *buf, long count)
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

void sub_172EF(int (*handler)(), void (*cb)())
{
    g_A1B8 = cb;
    harderr(handler);
    g_4CE6 = 1;
}

void sub_17307(struct disk_file *table)
{
    g_A1B4 = table;
}

void sub_17319(int fd)
{
    register int r;
    r = close(fd);
}

long sub_1732A(int idx)
{
    int fd;
    long len;

    fd = open(g_A1B4[idx].name, 0x8000);
    len = filelength(fd);
    close(fd);
    return len;
}

int sub_174D5(unsigned char drive, int mode);

int sub_1736F(int idx, int mode)
{
    unsigned char tries = 0;
    int r;

    if (!g_4CE6)
        g_A1B8 = sub_174D4;
    if (g_A1B4[idx].drive != 'z') {
        do {
            if ((r = sub_174D5(g_A1B4[idx].drive, mode)) != 0)
                g_A1B8(g_A1B4[idx].drive);
        } while (r && tries++ < 10);
    }
    if (tries <= 10) {
        g_4CE7 = g_A1B4[idx].drive;
        do {
            if ((r = open(g_A1B4[idx].name, mode | 0x8004, 0x180)) < 0)
                g_A1B8(g_A1B4[idx].drive);
        } while (r < 0 && tries++ < 10);
    }
    return r;
}

int sub_1745E(int fd, void *buf, long n, int unused)
{
    long r;
    r = sub_17235(read, fd, buf, n);
    return r;
}

int sub_1748A(int fd, void *buf, long n, int unused)
{
    long r;
    r = sub_17235(write, fd, buf, n);
    return r;
}

void sub_174B6(int drive)
{
    setdisk(drive);
}

int sub_174C3(char *path)
{
    return chdir(path);
}

static void sub_174D4(void)
{
}

int sub_174D5(unsigned char drive, int mode)
{
    int fd;

    fd = open("QUELDISK", mode | 0x8004, 0x180);
    if (fd > 0) {
        sub_1745E(fd, g_A1BA, 4L, 0);
        sub_17319(fd);
        fd = g_A1BA[0] - drive;
        if (g_A1BA[0] == 'z' || drive == 'z')
            fd = 0;
    }
    return fd;
}
