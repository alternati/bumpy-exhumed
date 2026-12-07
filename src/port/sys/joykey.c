/* joykey.c: JOYKEY.ASM (segment 0000h, CODE_TEXT, offsets 7532h-7B49h) as readable C, M7: the
   translation (asm2c's src/port/x86/joykey.c, now gone) replaced by hand-written C; the module is
   out of src/port/asm2c_spec.py's MODULES and reached through sys/glue.c.

   The keyboard and the joystick: the logical joystick table (DefJoy, TstJoy: lists of physical
   stick tests and key groups), the game-port reader timed with PIT channel 0, the key-down table
   and the BIOS keyboard buffer flush. The int 9 install and remove (798Ah-7AB4h) were never
   translated: sys/input.c's kb_install, kb_remove and port_key stand for them.

   Each routine does what the original does to the emulated machine, in order: the registers and
   the flags the CPU leaves (CF, ZF, SF, OF, DF; what the original's last flag-setting instruction
   gives at each return), every memory write, port access and push; a call inside the module
   pushes the original's return address (the IP after the call) and runs the callee's C, which
   pops it with its near return. Glue entries are entered with SP at their return address. */
#include <stdint.h>
#include "x86/asmrt.h"

/* segments as loaded */
#define CODE_SEG            (uint16_t)(0x0000 + PORT_LOAD_SEG)   /* this module's: CS */
#define DGROUP_SEG          (uint16_t)(0x103B + PORT_LOAD_SEG)
#define SEG_BIOS_DATA       0x0040

/* JOYKEY's _DATA, in DGROUP */
#define JOY_DEFS            0x4CF2   /* 16 far pointers to the logical joystick definitions */
#define JOY_DEFS_WORDS      32
#define JOY_COUNT           16
#define CALIB_COUNT         0x4D32   /* PIT half-periods counted while reading the port */
#define JOY0_BUTTONS        0x4D34
#define JOY1_BUTTONS        0x4D35
#define JOY0_LIM            0x4D36   /* Y low, X low, Y high, X high */
#define JOY1_LIM            0x4D3A
#define LIM_Y_LOW           0
#define LIM_X_LOW           1
#define LIM_Y_HIGH          2
#define LIM_X_HIGH          3
#define KEYTAB_PTR          0x4D42   /* word: the key-down table's offset */
#define JOY_TX              0x4DC6   /* X axis timing */
#define JOY_TY              0x4DC8   /* Y axis timing */
#define JOY0_MODE           0x4DCA   /* 1 present, 0 absent (probed again), other: never read */
#define JOY1_MODE           0x4DCB

/* in the code segment */
#define MSG_TSTJOY_UNDEF    0x7634
#define MSG_DEFJOY_RANGE    0x7676
#define MSG_TSTJOY_RANGE    0x76C8
#define KB_HOOK             0x7A73   /* far pointer the int 9 handler calls */

/* return addresses of the calls inside the module (the IP after each call) */
#define RET_INIT_CAL0       0x7553
#define RET_INIT_CAL1       0x7559
#define RET_DEFINE_SET      0x7575
#define RET_TEST_STICK      0x75E5
#define RET_STICK_READ      0x7746
#define RET_CAL_READ        0x77F4
#define RET_PROBE_READ      0x7987
#define RET_WAIT_TEST       0x7AE0
#define RET_KBHIT_GETCH     0x7AF1

/* DOS */
#define INT_DOS             0x21
#define DOS_PRINT_STRING    0x09
#define DOS_GETCH           0x08
#define DOS_KBD_STATUS      0x0B

/* BIOS data */
#define BIOS_KBD_HEAD       0x1A     /* head, then tail */
#define BIOS_KBD_BUF_START  0x80

/* ports */
#define PORT_JOYSTICK       0x201
#define PORT_PIT_CH0        0x40
#define PORT_PIT_MODE       0x43
#define PIT_LATCH_MODE3     0x06
#define PIT_OUT_BIT         0x10     /* in the high byte read: the half-period bit tested */
#define DELAY_LOOPS         100
#define TICK_LIMIT          1000

/* the joystick */
#define JOY_UP              0x01
#define JOY_DOWN            0x02
#define JOY_LEFT            0x04
#define JOY_RIGHT           0x08
#define JOY_BUTTON1         0x10
#define JOY_BUTTON2         0x20
#define JOY_READ_FAIL       0xFFFF
#define AXES_STICK0         0x0102   /* BH = port bit of X, BL = of Y */
#define AXES_STICK1         0x0408
#define JOYPORT_A_AXES      0x03
#define JOYPORT_B_AXES      0x0C
#define JOYPORT_A_BTN1      0x10
#define JOYPORT_A_BTN2      0x20
#define JOYPORT_B_BTN1      0x40
#define JOYPORT_B_BTN2      0x80
#define CAL_MIN             2        /* a centre reading below this on either axis is bad */
#define JOYDEF_KEY_GROUP    0xFD
#define JOYDEF_KEYS_MARK    0xFE
#define JOYDEF_END          0xFF
#define SCAN_CODE_MASK      0x7F

uint32_t joykey_joy_init(void);
uint32_t joykey_joy_define(void);
uint32_t joykey_joy_def_set(void);
uint32_t joykey_joy_test(void);
uint32_t joykey_joy_status(void);
uint32_t joykey_joy_stick_bits(void);
uint32_t joykey_joy_calibrate(void);
uint32_t joykey_joy_read_pos(void);
uint32_t joykey_joy_port_read(void);
uint32_t joykey_key_down(void);
uint32_t joykey_key_test(void);
uint32_t joykey_key_wait_down(void);
uint32_t joykey_kbhit_dos(void);
uint32_t joykey_dos_getch(void);
uint32_t joykey_kbd_flush(void);
uint32_t joykey_kb_hook_set(void);
uint32_t joykey_set_hook_regs(void);

/* a near call inside the module: the original's return address pushed, the callee's C popping it */
static void near_call(uint32_t (*fn)(void), uint16_t ret)
{
    push16(ret);
    fn();
}

static uint32_t near_ret(void)
{
    SP = (uint16_t)(SP + 2);
    return ASM_RET;
}

/* push bp / mov bp,sp / mov ax,[bp+4] / pop bp: the C's first argument into AX */
static void arg_to_ax(void)
{
    push16(BP);
    BP = SP;
    AX = rw(pSS, (uint16_t)(BP + 4));
    BP = pop16();
}

/* fatal: print the '$'-terminated message at CS:DX and hang (jmp $), as the original does */
static void fatal(uint16_t msg)
{
    DX = msg;
    AX = CODE_SEG;
    SET_DS(AX);
    AH = DOS_PRINT_STRING;
    asm_int(INT_DOS);
    for (;;) { }
}

/* _joy_init (7532h): clear the 16 logical joysticks and calibrate sticks 0 and 1; every register
   and the flags kept */
uint32_t joykey_joy_init(void)
{
    push16(asm_flags());
    push16(AX); push16(BX); push16(CX); push16(DX); push16(SI); push16(DI);
    push16(asm_ds); push16(asm_es);
    AX = DGROUP_SEG;
    SET_DS(AX);
    SET_ES(AX);
    DF = 0;
    DI = JOY_DEFS;
    CX = JOY_DEFS_WORDS;
    AX = 0;
    while (CX) { ww(pES, DI, AX); DI = (uint16_t)(DI + 2); CX--; }   /* rep stosw */
    AX = 0;
    near_call(joykey_joy_calibrate, RET_INIT_CAL0);
    AX = 1;
    near_call(joykey_joy_calibrate, RET_INIT_CAL1);
    SET_ES(pop16()); SET_DS(pop16());
    DI = pop16(); SI = pop16(); DX = pop16(); CX = pop16(); BX = pop16(); AX = pop16();
    asm_set_flags(pop16());
    return near_ret();
}

/* _joy_define (7563h): DefJoy(int n, void far *def), the C entry of _joy_def_set */
uint32_t joykey_joy_define(void)
{
    push16(BP);
    BP = SP;
    push16(asm_ds); push16(asm_es); push16(SI); push16(DI);
    AX = rw(pSS, (uint16_t)(BP + 4));
    AH = 0;
    {
        uint16_t off = rw(pSS, (uint16_t)(BP + 6)), seg = rw(pSS, (uint16_t)(BP + 8));
        SI = off;
        SET_ES(seg);
    }
    near_call(joykey_joy_def_set, RET_DEFINE_SET);
    DI = pop16(); SI = pop16(); SET_ES(pop16()); SET_DS(pop16());
    BP = pop16();
    return near_ret();
}

/* _joy_def_set (757Bh): joy_defs[AL] = ES:SI; AL of 16 or more: the DefJoy message, and a hang */
uint32_t joykey_joy_def_set(void)
{
    push16(asm_ds);
    DX = DGROUP_SEG;
    SET_DS(DX);
    sub8(AL, JOY_COUNT, 0);
    if (!CF) fatal(MSG_DEFJOY_RANGE);
    AX = (uint16_t)(AX * 4);
    BX = DGROUP_SEG;
    SET_DS(BX);
    BX = add16(JOY_DEFS, AX, 0);
    ww(pDS, BX, SI);
    AX = asm_es;
    ww(pDS, (uint16_t)(BX + 2), AX);
    SET_DS(pop16());
    return near_ret();
}

/* _joy_test (75A2h): TstJoy(int n). Walks logical joystick n's definition: a byte below FDh is a
   stick (its bits ORed in), FDh opens key groups: a result byte, then scan codes, each down one
   ORing the result in, until FDh (the next group), FEh (the end of the keys: DS popped) or FFh
   (the end; the original pops nothing there, as it pops nothing at FFh outside the keys).
   Returns the bits in AX (AH = 0). n of 16 or more, or undefined: a message and a hang. */
uint32_t joykey_joy_test(void)
{
    arg_to_ax();
    push16(asm_ds); push16(asm_es); push16(SI); push16(DI);
    DX = DGROUP_SEG;
    SET_DS(DX);
    AH = 0;
    sub16(AX, JOY_COUNT, 0);
    if (!CF) fatal(MSG_TSTJOY_RANGE);
    AX = (uint16_t)(AX * 4);
    BX = (uint16_t)(JOY_DEFS + AX);
    {
        uint16_t off = rw(pDS, BX), seg = rw(pDS, (uint16_t)(BX + 2));
        SI = off;
        SET_ES(seg);
    }
    AX = logic16((uint16_t)(asm_es | SI));
    if (ZF) fatal(MSG_TSTJOY_UNDEF);
    DX = 0;
    for (;;) {                                  /* the physical sticks */
        AL = rb(pES, SI);
        SI = (uint16_t)(SI + 1);
        sub8(AL, JOYDEF_KEY_GROUP, 0);
        if (!CF) break;
        push16(DX); push16(SI);
        near_call(joykey_joy_stick_bits, RET_TEST_STICK);
        SI = pop16(); DX = pop16();
        DL = (uint8_t)(DL | CH);
    }
    sub8(AL, JOYDEF_END, 0);
    if (!ZF) {
        push16(asm_ds);
        AX = DGROUP_SEG;
        SET_DS(AX);
        BX = rw(pDS, KEYTAB_PTR);
        for (;;) {                              /* the key groups */
            AL = rb(pES, SI);
            SI = (uint16_t)(SI + 1);
            sub8(AL, JOYDEF_KEY_GROUP, 0);
            if (CF) {
                DH = AL;                        /* the group's result bits */
                for (;;) {
                    AL = rb(pES, SI);
                    SI = (uint16_t)(SI + 1);
                    sub8(AL, JOYDEF_KEY_GROUP, 0);
                    if (!CF) break;
                    AL = (uint8_t)(AL & SCAN_CODE_MASK);
                    AL = rb(pDS, (uint16_t)(BX + AL));   /* xlat: keytab[scan] */
                    AL = logic8(AL);
                    if (!ZF) DL = (uint8_t)(DL | DH);
                }
            }
            sub8(AL, JOYDEF_KEYS_MARK, 0);
            if (ZF) { SET_DS(pop16()); break; }
            sub8(AL, JOYDEF_END, 0);
            if (ZF) break;
        }
    }
    DI = pop16(); SI = pop16(); SET_ES(pop16()); SET_DS(pop16());
    AL = DL;
    AH = logic8(0);
    return near_ret();
}

/* _joy_status (7717h): joyN_mode of stick (arg & 1) in AX; the sign test after AH = 0 never
   fires (the original's), so FFh comes back as 255 */
uint32_t joykey_joy_status(void)
{
    arg_to_ax();
    push16(asm_ds); push16(BX);
    BX = DGROUP_SEG;
    SET_DS(BX);
    BX = JOY0_MODE;
    AL = logic8((uint8_t)(AL & 1));
    if (!ZF) BX = JOY1_MODE;
    AL = rb(pDS, BX);
    AH = 0;
    AX = logic16(AX);
    if (SF) AX = logic16(0);
    BX = pop16(); SET_DS(pop16());
    return near_ret();
}

/* _joy_stick_bits (773Ch): read stick AL & 1; CH = its direction bits against the calibrated
   limits (X from AH: left, right; Y from AL: up, down) and its buttons (port bits low), kept in
   joyN_buttons; CH = 0 when the read fails */
uint32_t joykey_joy_stick_bits(void)
{
    uint16_t lim, buttons;
    uint8_t btn1, btn2;

    push16(asm_ds);
    BX = DGROUP_SEG;
    SET_DS(BX);
    push16(AX);
    near_call(joykey_joy_port_read, RET_STICK_READ);
    BX = pop16();
    CH = 0;
    sub16(AX, JOY_READ_FAIL, 0);
    if (ZF) { SET_DS(pop16()); return near_ret(); }
    BX = logic16((uint16_t)(BX & 1));
    if (ZF) { lim = JOY0_LIM; buttons = JOY0_BUTTONS; btn1 = JOYPORT_A_BTN1; btn2 = JOYPORT_A_BTN2; }
    else    { lim = JOY1_LIM; buttons = JOY1_BUTTONS; btn1 = JOYPORT_B_BTN1; btn2 = JOYPORT_B_BTN2; }
    sub8(AH, rb(pDS, lim + LIM_X_LOW), 0);
    if (CF) CH = (uint8_t)(CH | JOY_LEFT);
    else {
        sub8(AH, rb(pDS, lim + LIM_X_HIGH), 0);
        if (!CF) CH = (uint8_t)(CH | JOY_RIGHT);
    }
    sub8(AL, rb(pDS, lim + LIM_Y_LOW), 0);
    if (CF) CH = (uint8_t)(CH | JOY_UP);
    else {
        sub8(AL, rb(pDS, lim + LIM_Y_HIGH), 0);
        if (!CF) CH = (uint8_t)(CH | JOY_DOWN);
    }
    DX = PORT_JOYSTICK;
    AL = asm_in8(DX);
    AL = (uint8_t)~AL;
    logic8((uint8_t)(AL & btn1));
    if (!ZF) CH = (uint8_t)(CH | JOY_BUTTON1);
    logic8((uint8_t)(AL & btn2));
    if (!ZF) CH = logic8((uint8_t)(CH | JOY_BUTTON2));
    wb(pDS, buttons, CH);
    SET_DS(pop16());
    return near_ret();
}

/* _joy_calibrate (77D9h): stick AX (0, else 1) marked present, then read at its centre: the
   limits are Y/2, X/2 and the bytes of 2*AX - AX/2 (the word arithmetic of the original, a carry
   crossing from the Y byte into the X byte). No answer: mode 0 (AX = FF00h); an axis below 2:
   a 65536-turn delay loop, mode FFh (AX = FFFFh). */
uint32_t joykey_joy_calibrate(void)
{
    push16(asm_ds);
    BX = DGROUP_SEG;
    SET_DS(BX);
    BX = JOY0_MODE;
    AX = logic16(AX);
    if (!ZF) BX = JOY1_MODE;
    CL = 1;
    wb(pDS, BX, CL);
    BX = AX;
    push16(AX); push16(BX);
    near_call(joykey_joy_port_read, RET_CAL_READ);
    BX = pop16(); CX = pop16();
    sub16(AX, JOY_READ_FAIL, 0);
    if (ZF) {
        AL = 0;                                 /* absent */
    } else {
        int bad;
        sub8(AH, CAL_MIN, 0);
        bad = CF;
        if (!bad) { sub8(AL, CAL_MIN, 0); bad = CF; }
        if (!bad) {
            CX = AX;
            AL = (uint8_t)(AL >> 1);
            AH = (uint8_t)(AH >> 1);
            DX = AX;
            CX = (uint16_t)(CX + CX - DX);
            AX = DGROUP_SEG;
            SET_DS(AX);
            BX = logic16((uint16_t)(BX & 1));
            {
                uint16_t lim = ZF ? JOY0_LIM : JOY1_LIM;
                wb(pDS, lim + LIM_Y_LOW, DL);
                wb(pDS, lim + LIM_X_LOW, DH);
                wb(pDS, lim + LIM_Y_HIGH, CL);
                wb(pDS, lim + LIM_X_HIGH, CH);
            }
            SET_DS(pop16());
            return near_ret();
        }
        push16(CX);                             /* mov cx,0 / loop $: 65536 turns, CX back to 0 */
        CX = 0;
        CX = pop16();
        AX = 0xFFFF;
    }
    BX = JOY0_MODE;
    CX = logic16(CX);
    if (!ZF) BX = JOY1_MODE;
    wb(pDS, BX, AL);
    SET_DS(pop16());
    return near_ret();
}

/* the body of _joy_port_read (7861h), shared with _joy_read_pos's fall-through: read stick
   AL & 1 from the game port; AH = X timing / 2, AL = Y timing / 2, or AX = FFFFh. Mode 1 is read,
   mode 0 probed (the probe marks the stick present and always fails: the original's dead
   compare), any other mode fails. The flags are kept (pushf ... popf). */
static uint32_t port_read(void)
{
    uint16_t mode;
    uint8_t axes;

    push16(asm_flags());                        /* pushf; cli */
    push16(asm_ds);
    BX = DGROUP_SEG;
    SET_DS(BX);
    AL = logic8((uint8_t)(AL & 1));
    if (ZF) { BX = AXES_STICK0; mode = JOY0_MODE; axes = JOYPORT_A_AXES; }
    else    { BX = AXES_STICK1; mode = JOY1_MODE; axes = JOYPORT_B_AXES; }
    AL = rb(pDS, mode);
    AL = dec8(AL);
    if (ZF) goto read;
    AL = inc8(AL);
    if (ZF) goto probe;
    goto fail;

read:
    /* wait for both axis one-shots to drop (CX turns in all, loopnz) */
    DX = PORT_JOYSTICK;
    CX = 0;
settle:
    AL = asm_in8(DX);
    logic8((uint8_t)(BL & AL));
    if (--CX && !ZF) goto settle;
    if (CX) {
        logic8((uint8_t)(BH & AL));
        if (--CX && !ZF) goto settle;
    }
    if (!CX) goto fail;
    /* fire the one-shots */
    DX = PORT_JOYSTICK;
    asm_out8(DX, AL);
    AL = asm_in8(DX);
    logic8((uint8_t)(BH & AL));
    if (ZF) {
        logic8((uint8_t)(BL & AL));
        if (ZF) {
            /* no axis up yet: latch the PIT, a short delay, then wait for a half-period edge */
            AL = PIT_LATCH_MODE3;
            asm_out8(PORT_PIT_MODE, AL);
            push16(CX);
            CX = 0;                             /* mov cx,100 / loop $ */
            CX = pop16();
            do {
                AL = asm_in8(PORT_PIT_CH0); AH = AL; AL = asm_in8(PORT_PIT_CH0);
                AH = logic8((uint8_t)(AH & PIT_OUT_BIT));
            } while (ZF);
            do {
                AL = asm_in8(PORT_PIT_CH0); AH = AL; AL = asm_in8(PORT_PIT_CH0);
                AH = logic8((uint8_t)(AH & PIT_OUT_BIT));
            } while (!ZF);
        }
    }
    /* count PIT half-periods until each axis bit drops: X's count in joy_tx, Y's in joy_ty */
    CX = 0;
    ww(pDS, CALIB_COUNT, CX);
    CX = TICK_LIMIT;
tick:
    do {
        AL = asm_in8(PORT_PIT_CH0); AH = AL; AL = asm_in8(PORT_PIT_CH0);
        AH = logic8((uint8_t)(AH & PIT_OUT_BIT));
    } while (ZF);
    ww(pDS, CALIB_COUNT, (uint16_t)(rw(pDS, CALIB_COUNT) + 1));
    AL = asm_in8(DX);
    BL = logic8(BL);
    if (!ZF) {
        logic8((uint8_t)(BL & AL));
        if (ZF) {                               /* Y done */
            AX = rw(pDS, CALIB_COUNT);
            ww(pDS, JOY_TY, AX);
            BL = 0;
            BH = logic8(BH);
            if (ZF) goto result;
            goto tock;
        }
        BH = logic8(BH);
        if (ZF) goto tock;
    }
    logic8((uint8_t)(BH & AL));
    if (ZF) {                                   /* X done */
        AX = rw(pDS, CALIB_COUNT);
        ww(pDS, JOY_TX, AX);
        BH = 0;
        BL = logic8(BL);
        if (ZF) goto result;
    }
tock:
    do {
        AL = asm_in8(PORT_PIT_CH0); AH = AL; AL = asm_in8(PORT_PIT_CH0);
        logic8((uint8_t)(AH & PIT_OUT_BIT));
    } while (!ZF);
    if (--CX) goto tick;
    goto fail;

result:
    DX = logic16(rw(pDS, JOY_TX));
    if (SF) DX = logic16(0);
    CL = 1;
    DX = (uint16_t)(DX >> 1);
    AX = logic16(rw(pDS, JOY_TY));
    if (SF) AX = logic16(0);
    CL = 1;
    AX = (uint16_t)(AX >> 1);
    AH = DL;
    goto done;

probe:
    /* fail if an axis bit of the port is set, else mark the stick present */
    DX = PORT_JOYSTICK;
    AL = asm_in8(DX);
    AL = logic8((uint8_t)(AL & axes));
    if (!ZF) goto fail;
    AL = 1;
    wb(pDS, mode, AL);
    AX = mode == JOY0_MODE ? 0 : 1;
    push16(BX); push16(AX);
    AX = 0xFFFF;
    sub16(AX, 0xFFFF, 0);                       /* always equal */
    AX = pop16(); BX = pop16();
    if (!ZF) {                                  /* never: read again, now in mode 1 */
        push16(BX);
        near_call(joykey_joy_port_read, RET_PROBE_READ);
        BX = pop16();
        goto done;
    }
fail:
    AX = JOY_READ_FAIL;
done:
    SET_DS(pop16());
    asm_set_flags(pop16());
    return near_ret();
}

/* _joy_read_pos (785Ah): the C entry of _joy_port_read, the stick from the stack */
uint32_t joykey_joy_read_pos(void)
{
    arg_to_ax();
    return port_read();
}

/* _joy_port_read (7861h) */
uint32_t joykey_joy_port_read(void)
{
    return port_read();
}

/* the body of _key_test (7ABBh), shared with _key_down's fall-through: AX = keytab[AL & 7Fh],
   flags from and ax,ax */
static uint32_t key_test(void)
{
    push16(asm_ds); push16(BX); push16(DI);
    BX = DGROUP_SEG;
    SET_DS(BX);
    DI = rw(pDS, KEYTAB_PTR);
    AH = 0;
    AL = (uint8_t)(AL & SCAN_CODE_MASK);
    DI = (uint16_t)(DI + AX);
    AL = rb(pDS, DI);
    DI = pop16(); BX = pop16(); SET_DS(pop16());
    AX = logic16(AX);
    return near_ret();
}

/* _key_down (7AB4h): key_down(scan), the C entry of _key_test */
uint32_t joykey_key_down(void)
{
    arg_to_ax();
    return key_test();
}

/* _key_test (7ABBh) */
uint32_t joykey_key_test(void)
{
    return key_test();
}

/* _key_wait_down (7AD5h): wait until key (the stack argument) is down */
uint32_t joykey_key_wait_down(void)
{
    arg_to_ax();
    do {
        push16(AX);
        near_call(joykey_key_test, RET_WAIT_TEST);
        AX = pop16();
    } while (ZF);
    return near_ret();
}

/* kbhit_dos (7AE4h): a character from DOS if one waits, else 0; flags from and ax,ax */
uint32_t joykey_kbhit_dos(void)
{
    push16(SI); push16(DI);
    AH = DOS_KBD_STATUS;
    asm_int(INT_DOS);
    AL = logic8(AL);
    if (!ZF) near_call(joykey_dos_getch, RET_KBHIT_GETCH);
    AH = 0;
    AX = logic16(AX);
    DI = pop16(); SI = pop16();
    return near_ret();
}

/* _dos_getch (7AF8h): a character from DOS without echo, in AL */
uint32_t joykey_dos_getch(void)
{
    push16(SI); push16(DI);
    AH = DOS_GETCH;
    asm_int(INT_DOS);
    DI = pop16(); SI = pop16();
    return near_ret();
}

/* _kbd_flush (7B01h): empty the BIOS keyboard buffer: head = tail = the buffer's start */
uint32_t joykey_kbd_flush(void)
{
    push16(asm_ds); push16(AX); push16(BX);
    AX = SEG_BIOS_DATA;
    SET_DS(AX);
    BX = BIOS_KBD_BUF_START;
    AX = rw(pDS, BX);
    BX = BIOS_KBD_HEAD;
    ww(pDS, BX, AX);
    ww(pDS, (uint16_t)(BX + 2), AX);
    BX = pop16(); AX = pop16(); SET_DS(pop16());
    return near_ret();
}

/* _kb_hook_set (7B1Ah): kb_hook (CS:7A73h) = the far pointer on the stack */
uint32_t joykey_kb_hook_set(void)
{
    push16(BP);
    BP = SP;
    push16(AX); push16(asm_ds);
    AX = CODE_SEG;
    SET_DS(AX);
    AX = rw(pSS, (uint16_t)(BP + 4));
    ww(CODE_TEXT, KB_HOOK, AX);
    AX = rw(pSS, (uint16_t)(BP + 6));
    ww(CODE_TEXT, KB_HOOK + 2, AX);
    SET_DS(pop16()); AX = pop16();
    BP = pop16();
    return near_ret();
}

/* set_hook_regs (7B36h): kb_hook = DX:AX */
uint32_t joykey_set_hook_regs(void)
{
    push16(asm_ds); push16(AX);
    AX = CODE_SEG;
    SET_DS(AX);
    AX = pop16();
    ww(CODE_TEXT, KB_HOOK, AX);
    ww(CODE_TEXT, KB_HOOK + 2, DX);
    SET_DS(pop16());
    return near_ret();
}
