/* vsync.c: VSYNC.ASM (segment 1036h, offsets 0000h-0032h) as readable C, M7: the
   translation (asm2c's src/port/x86/vsync.c, now gone) replaced by hand-written C; the module is
   out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   The wait for a vertical retrace. _vsync_wait_far (FARSTUBS' _vsync_wait, the C's frame wait)
   calls the routine for the video adapter through _vsync_wait_jt, a near table in DGROUP indexed
   by _video_mode: colour adapters (modes 0, 1, 2 and 5) wait for a whole retrace on the input
   status register, Tandy and MCGA (3 and 4) return at once. _vsync_wait_mono, the monochrome
   adapter's wait, is in no table.

   Everything a caller can see is as the original leaves it: the registers (AL, DX, BX as the
   routines leave them), the flags of the last test (logic8, as the translation kept them), the
   emulated stack (the saved registers and the return address of the table call) and every port
   read, in order (the runtime's port model answers them). An offset in the table that is not one
   of this module's routines (a _video_mode past the table) goes through the runtime, as the
   translation's call did. */
#include <stdint.h>
#include "x86/asmrt.h"

#define VSYNC_SEG            0x1036

/* ports and bits */
#define PORT_INPUT_STATUS1   0x3DA   /* colour adapter input status register */
#define STATUS_VRETRACE      0x08    /* bit 3: in vertical retrace */
#define PORT_MONO_STATUS     0x3BA   /* monochrome adapter status port */
#define MONO_STATUS_VSYNC    0x80    /* bit 7 */

/* DGROUP variables */
#define DG_VIDEO_MODE        0x541D  /* _video_mode: video adapter type */
#define DG_VSYNC_WAIT_JT     0x6976  /* _vsync_wait_jt: 6 near offsets, by _video_mode */

/* this module's offsets (the table holds them) */
#define OFF_VSYNC_WAIT_CRT   0x0015
#define OFF_VSYNC_NONE_TANDY 0x0023
#define OFF_VSYNC_NONE_MCGA  0x0024
#define OFF_VSYNC_WAIT_MONO  0x0025

/* the return address of _vsync_wait_far's table call */
#define RET_AFTER_JT_CALL    0x000F

uint32_t vsync_wait_far(void);
uint32_t vsync_wait_crt(void);
uint32_t vsync_none_tandy(void);
uint32_t vsync_none_mcga(void);
uint32_t vsync_wait_mono(void);

static uint32_t near_return(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* _vsync_wait_crt (0015h): colour adapters. Waits until the retrace bit of the input status
   register is set, then until it is clear again: one whole retrace has passed. */
uint32_t vsync_wait_crt(void)
{
    DX = PORT_INPUT_STATUS1;
    do {                                        /* in_display: until the retrace begins */
        AL = asm_in8(DX);
        logic8((uint8_t)(AL & STATUS_VRETRACE));
    } while (ZF);
    do {                                        /* in_retrace: until it ends */
        AL = asm_in8(DX);
        logic8((uint8_t)(AL & STATUS_VRETRACE));
    } while (!ZF);
    return near_return();
}

/* _vsync_none_tandy (0023h): Tandy, nothing to wait for */
uint32_t vsync_none_tandy(void)
{
    return near_return();
}

/* _vsync_none_mcga (0024h): MCGA, nothing to wait for */
uint32_t vsync_none_mcga(void)
{
    return near_return();
}

/* _vsync_wait_mono (0025h): monochrome adapter. Waits while bit 7 of the status port is set,
   then until it is set again (AL keeps the masked bit). */
uint32_t vsync_wait_mono(void)
{
    DX = PORT_MONO_STATUS;
    do {                                        /* mono_wait1 */
        AL = asm_in8(DX);
        AL = logic8((uint8_t)(AL & MONO_STATUS_VSYNC));
    } while (!ZF);
    do {                                        /* mono_wait2 */
        AL = asm_in8(DX);
        AL = logic8((uint8_t)(AL & MONO_STATUS_VSYNC));
    } while (ZF);
    return near_return();
}

/* the near call through the table: the return address pushed, then the routine at `off` */
static uint32_t call_wait(uint16_t off, uint16_t retip)
{
    uint32_t (*routine)(void);

    switch (off) {
    case OFF_VSYNC_WAIT_CRT:   routine = vsync_wait_crt;   break;
    case OFF_VSYNC_NONE_TANDY: routine = vsync_none_tandy; break;
    case OFF_VSYNC_NONE_MCGA:  routine = vsync_none_mcga;  break;
    case OFF_VSYNC_WAIT_MONO:  routine = vsync_wait_mono;  break;
    default:
        return asm_call(ASM_JMP(VSYNC_SEG, off), retip);
    }
    push16(retip);
    routine();
    return 0;
}

/* _vsync_wait_far (0000h): far entry, DS = DGROUP. Calls the retrace wait for _video_mode
   through _vsync_wait_jt; DI, SI, BP, DS and ES kept, BX = _video_mode * 2. */
uint32_t vsync_wait_far(void)
{
    uint32_t c;

    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    BX = rw(pDS, DG_VIDEO_MODE);
    BX = (uint16_t)(BX << 1);
    if ((c = call_wait(rw(pDS, BX + DG_VSYNC_WAIT_JT), RET_AFTER_JT_CALL)) != 0) return c;
    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
