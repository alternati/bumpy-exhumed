/* random.c: replaces RANDOM.ASM (rnd_seed_far, rnd_word_far) and PTRSTUBS.ASM's near entries
   rnd_seed and rnd_word (docs/PORT.md, M4: hand-written C, compared with the original by
   tools/fuzzasm.py). No hardware: three state words, a mix of adds, xors and rotates. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/* BUMPY_RNDTRACE=1 logs each seed and each draw's state (tests/gameopts.sh) */
static int trace = -1;
void (*rnd_draw_hook)(void);   /* A test hook (diskio.c, BUMPY_TEST_WORLD_DONE) */
static int tracing(void) { if (trace < 0) trace = getenv("BUMPY_RNDTRACE") != NULL; return trace; }

uint16_t rnd_value, rnd_mix_b, rnd_mix_c;       /* DGROUP: _rnd_value, _rnd_mix_b, _rnd_mix_c */

static uint16_t ror1(uint16_t v) { return (uint16_t)(v >> 1 | v << 15); }

/* rnd_seed_far: AX is the seed; the other two state words are cleared */
void rnd_seed(int seed)
{
    rnd_value = (uint16_t)seed;
    rnd_mix_b = 0;
    rnd_mix_c = 0;
    if (tracing()) fprintf(stderr, "bumpy: rnd seed %04X\n", rnd_value);
}

/* rnd_word_far: the next value, in AX */
int rnd_word(void)
{
    uint16_t bp, ax;
    uint32_t sum;
    bp = (uint16_t)((uint16_t)(rnd_mix_c + 0x2432) ^ rnd_mix_b ^ rnd_value);
    ax = (uint16_t)(ror1(bp) - rnd_value);
    ax = (uint16_t)((uint16_t)((ax ^ rnd_mix_b) + 0x1C12) ^ bp);
    ax = ror1(ax);
    sum = (uint32_t)ax + bp;                    /* add ax,bp; rcr ax,1: the carry comes in on top */
    ax = (uint16_t)((uint16_t)sum >> 1 | (sum >> 16) << 15);
    rnd_value = (uint16_t)((uint16_t)(rnd_value + bp) ^ 0x3812 ^ ax);
    rnd_mix_b = ax;
    rnd_mix_c = bp;
    if (rnd_draw_hook) rnd_draw_hook();
    if (tracing()) fprintf(stderr, "bumpy: rnd draw %04X %04X %04X\n", rnd_value, rnd_mix_b, rnd_mix_c);
    return (int16_t)rnd_value;
}
