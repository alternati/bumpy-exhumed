/* target: DATA4C40 */
/* opts: -mc -G -O -N */

/* Sound channel records (12 bytes each) and the two far-pointer tables over
   them that T0BF9 and T5C87 walk; the users declare the records as
   unsigned char and reach them through the tables as struct s_ch. */
struct s_ch { unsigned char on, x1; unsigned char *data; unsigned char cur, pad; int v8, vA; };

unsigned char g_4C40[12] = { 0 };
unsigned char g_4C4C[12] = { 0 };
unsigned char g_4C58[12] = { 0 };
unsigned char g_4C64[12] = { 0xFF };
struct s_ch *g_4C70[4] = {
    (struct s_ch *)g_4C40,
    (struct s_ch *)g_4C4C,
    (struct s_ch *)g_4C58,
    (struct s_ch *)g_4C64
};
unsigned char g_4C80[12] = { 0 };
unsigned char g_4C8C[12] = { 0 };
unsigned char g_4C98[12] = { 0 };
unsigned char g_4CA4[12] = { 0 };
unsigned char g_4CB0[12] = { 0xFF };
unsigned char *g_4CBC[5] = {
    g_4C80,
    g_4C8C,
    g_4C98,
    g_4CA4,
    g_4CB0
};
char g_4CD0[22] = {
    0x00, 0xFE, 0x01, 0x48, 0xFD, 0x02, 0x50, 0xFD, 0x04, 0x4B, 0xFD, 0x08,
    0x4D, 0xFD, 0x10, 0x1C, 0x74, 0x39, 0xFD, 0xFE, 0xFF, 0x00
};
