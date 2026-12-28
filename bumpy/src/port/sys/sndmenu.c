/* sndmenu.c: SNDMENU.ASM's _sound_menu_far (102Ch:0000h) as readable C; its asm2c
   translation x86/sndmenu.c is gone. The start-up sound menu: 80x25 text mode, the title on row 1,
   the device lines the detection left shown (one flag each) on consecutive rows from row 10, column
   33, then F5..F8 polled through FARSTUBS's _key_test_far until one is down; the choice goes to
   _sound_dev. Replays never run it (the choice is recorded), but the menus session does
   (src/replay/RPMENU.C), against the original's text and choices.

   As the original, instruction for instruction: the BIOS and DOS calls through asm_int (x86/dgwin.c
   models int 10h AH=0 and 2 and int 21h AH=9, and sys/textmode.c draws the screen), the far calls
   with their original return addresses, the registers saved and restored in the original's order,
   and the routine's own flags (the far keyboard test's ZF decides). */
#include "x86/asmrt.h"

#define SNDMENU_SEG          0x102C
#define DGROUP_SEG           0x103B          /* + PORT_LOAD_SEG */

#define INT_VIDEO            0x10
#define INT_DOS              0x21
#define VIDEO_MODE_TEXT80    0x02            /* AH=0: 80x25 text */
#define BIOS_SET_CURSOR      0x02
#define DOS_PRINT_STRING     0x09

/* DGROUP */
#define TITLE_STR            0x6840          /* "BUMPY (C) LORICIEL 1992$" */
#define DEV_STRS             0x6858          /* four $-terminated lines, MENU_LINE_SIZE apart */
#define SOUND_DEV            0x689C          /* _sound_dev: the choice */
#define DEV_SHOWN            0x689E          /* four flags, 1 = show that line */
#define MENU_LINE_SIZE       0x11
#define MENU_LINES           4
#define TITLE_ROWCOL         0x0101          /* row 1, column 1 */
#define FIRST_LINE_ROWCOL    0x0A21          /* row 10, column 33 */

/* FARSTUBS: AL = scan code, ZF clear when that key is down; and the never-reached flush */
#define KEY_TEST_FAR         ASM_JMP(0x0000, 0x97AA)
#define KBD_FLUSH_FAR        ASM_JMP(0x0000, 0x97AE)

static const struct { uint8_t scan; uint16_t ret; uint16_t dev; } keys[MENU_LINES] = {
    { 0x3F, 0x004F, 0x8000 },               /* F5: NO SOUND */
    { 0x40, 0x0058, 0x0000 },               /* F6: PC BASE (speaker) */
    { 0x41, 0x0061, 0x0001 },               /* F7: ADLIB */
    { 0x42, 0x006A, 0x0004 },               /* F8: MT32 (MPU-401) */
};

uint32_t sndmenu_sound_menu_far(void);

/* _sound_menu_far: far, no arguments */
uint32_t sndmenu_sound_menu_far(void)
{
    uint32_t c;
    int k;

    push16(DI);
    push16(SI);
    push16(BP);
    push16(asm_ds);
    push16(asm_es);
    AX = (uint16_t)(DGROUP_SEG + PORT_LOAD_SEG);
    SET_DS(AX);
    AX = VIDEO_MODE_TEXT80;                 /* AH = 0: set the mode */
    asm_int(INT_VIDEO);

    /* the title */
    SI = TITLE_STR;
    BH = (uint8_t)(BH ^ BH);
    DX = TITLE_ROWCOL;
    AH = BIOS_SET_CURSOR;
    asm_int(INT_VIDEO);
    AH = DOS_PRINT_STRING;
    DX = SI;
    asm_int(INT_DOS);

    /* the device lines that are shown, on consecutive rows */
    SI = DEV_STRS;
    DI = DEV_SHOWN;
    BH = 0;
    CX = MENU_LINES;
    DX = FIRST_LINE_ROWCOL;
    do {
        sub8(rb(pDS, DI), 0x1, 0);
        if (ZF) {
            AH = BIOS_SET_CURSOR;
            asm_int(INT_VIDEO);
            push16(DX);
            AH = DOS_PRINT_STRING;
            DX = SI;
            asm_int(INT_DOS);
            DX = pop16();
            DH = (uint8_t)(DH + 1);
        }
        SI = (uint16_t)(SI + MENU_LINE_SIZE);
        DI = (uint16_t)(DI + 1);
    } while (--CX);

    /* F5..F8, in that order, until one is down */
    for (;;) {
        for (k = 0; k < MENU_LINES; k++) {
            AL = keys[k].scan;
            if ((c = asm_callf(KEY_TEST_FAR, SNDMENU_SEG + PORT_LOAD_SEG, keys[k].ret)) != 0) return c;
            if (!ZF) break;
        }
        if (k < MENU_LINES) break;
    }
    ww(pDS, SOUND_DEV, keys[k].dev);
    (void)KBD_FLUSH_FAR;                    /* the original's call after the choices is never reached */

    SET_ES(pop16());
    SET_DS(pop16());
    BP = pop16();
    SI = pop16();
    DI = pop16();
    SP = (uint16_t)(SP + 4);
    return ASM_RETF;
}
