/* portlog.c: the port-write log of a whole session (docs/PORT.md, M5). BUMPY_PORTLOG=FILE:
   every OUT the translated sound code makes to a sound device, one line each, "DEVICE PORT VALUE"
   in hex, in the order made: spk (the PIT's channel 2 and its command, 42h, 43h; the speaker gate,
   61h), adlib (388h, 389h), mpu (330h, 331h). Other ports (the PIC's EOI, the VGA) are not logged.
   tools/portlog.py compares two logs device by device, write for write. Called from sys/sound.c's
   asm_out_hook (Exhume), so the log sees exactly what reaches the devices. */
#include <stdio.h>
#include <stdlib.h>
#include "x86/asmrt.h"

static FILE *f;

static const char *device(uint16_t port)
{
    if (port == 0x42 || port == 0x43 || port == 0x61) return "spk";
    if (port == 0x388 || port == 0x389) return "adlib";
    if (port == 0x330 || port == 0x331) return "mpu";
    return NULL;
}

/* called by sys/sound.c's out hook for every OUT of the translated code */
void portlog_out(uint16_t port, uint8_t v)
{
    const char *d = f ? device(port) : NULL;
    if (d) fprintf(f, "%s %X %02X\n", d, port, v);
}

void portlog_init(void)
{
    const char *p = getenv("BUMPY_PORTLOG");
    if (!p || !*p) return;
    f = fopen(p, "w");
    if (!f) { fprintf(stderr, "bumpy: BUMPY_PORTLOG: cannot write %s\n", p); return; }
    setvbuf(f, NULL, _IOLBF, 0);       /* the port may end by a halt: every line out as it is made */
}
