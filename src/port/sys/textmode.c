/* textmode.c: the PC's text mode for the port's window. BUMPY's two start-up menus, the
   video (F2/F3) and the sound (F5-F8), are text-mode screens in DOS: GFXMODE and SNDMENU set mode 3
   with int 10h, place the cursor (int 10h AH=2) and print with DOS (int 21h AH=9), which the port
   models in x86/dgwin.c. Until an earlier pass that text went only to the log; now it is also kept as the
   80 by 25 screen the BIOS keeps at B800h, characters and attributes, and the window shows it while
   a text mode is set: 640 by 400 pixels, the cells 8 by 16, in the 16 colours of the text palette.
   The font is the runtime's (ui/font.c: Spleen 8x16, BSD 2-Clause, ASCII 32..126), not IBM's, so the
   letters differ in shape from DOS's; the layout, the cells and the colours are the BIOS's.
   The game's thread writes the screen; the platform's thread reads it in textmode_scanout. A replay
   never shows the menus (their choices come from the recording), so the sessions do not see this;
   but the session that runs them (BUMPY_MENUS, src/replay/RPMENU.C) dumps this screen. */
#include <stdint.h>
#include <string.h>
#include "port.h"

#define COLS 80
#define ROWS 25
#define CELL_W 8
#define CELL_H 16
#define ATTR_DEFAULT 0x07           /* light grey on black, what a mode set leaves */

extern const unsigned char settings_font[256][16];   /* the runtime's ui/font.c */

static volatile int text_on;
static volatile uint8_t screen[ROWS][COLS][2];       /* character, attribute */
static int cur_row, cur_col;

/* The text palette (the attribute controller's defaults through the DAC), 6 bits a component */
static const uint8_t text_rgb6[16][3] = {
    {0, 0, 0}, {0, 0, 42}, {0, 42, 0}, {0, 42, 42}, {42, 0, 0}, {42, 0, 42}, {42, 21, 0}, {42, 42, 42},
    {21, 21, 21}, {21, 21, 63}, {21, 63, 21}, {21, 63, 63}, {63, 21, 21}, {63, 21, 63}, {63, 63, 21}, {63, 63, 63},
};

/* int 10h AH=0: the text modes (0-3, 7) clear the screen and show it; a graphics mode hides it */
void textmode_mode(int mode)
{
    int r, c;
    mode &= 0x7F;
    text_on = mode <= 3 || mode == 7;
    if (!text_on) return;
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++) { screen[r][c][0] = ' '; screen[r][c][1] = ATTR_DEFAULT; }
    cur_row = cur_col = 0;
}

/* The screen as B800h holds it (80 by 25 cells, character then attribute), for the replay's
   dump at the start-up menus (src/replay/RPMENU.C, section TEXT) */
unsigned char *textmode_screen(void) { return (unsigned char *)screen; }

/* int 10h AH=2 */
void textmode_cursor(int row, int col)
{
    cur_row = row; cur_col = col;
}

/* int 21h AH=9, a character at a time: as DOS writes to the console (CR, LF, BS; the rest at the
   cursor with the attribute already there; the line wraps; the screen does not scroll here: the
   menus fit) */
void textmode_putc(int ch)
{
    ch &= 0xFF;
    if (ch == '\r') { cur_col = 0; return; }
    if (ch == '\n') { if (cur_row < ROWS - 1) cur_row++; return; }
    if (ch == '\b') { if (cur_col > 0) cur_col--; return; }
    if (cur_row >= 0 && cur_row < ROWS && cur_col >= 0 && cur_col < COLS) screen[cur_row][cur_col][0] = (uint8_t)ch;
    if (++cur_col >= COLS) { cur_col = 0; if (cur_row < ROWS - 1) cur_row++; }
}

/* The platform's scanout: the text screen while a text mode is set, else the VGA's picture */
void textmode_scanout(uint8_t *pix, int *w, int *h, uint8_t rgb6[768])
{
    int r, c, y, x;
    if (!text_on) { vga_scanout(pix, w, h, rgb6); return; }
    *w = COLS * CELL_W; *h = ROWS * CELL_H;
    memset(rgb6, 0, 768);
    memcpy(rgb6, text_rgb6, sizeof text_rgb6);
    for (r = 0; r < ROWS; r++)
        for (c = 0; c < COLS; c++) {
            uint8_t ch = screen[r][c][0], at = screen[r][c][1];
            for (y = 0; y < CELL_H; y++) {
                uint8_t bits = settings_font[ch][y];
                uint8_t *p = pix + (size_t)(r * CELL_H + y) * (COLS * CELL_W) + c * CELL_W;
                for (x = 0; x < CELL_W; x++) p[x] = (bits & (0x80 >> x)) ? (at & 15) : (at >> 4 & 7);
            }
        }
}
