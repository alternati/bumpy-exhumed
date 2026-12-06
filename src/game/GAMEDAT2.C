/* target: GAMEDAT2 */
/* opts: -mc -G -O -N */
/* GAMEDAT2.C: data only (DS:37BE-4C3F): the wall paths (wallpath_*), the tile animation selectors (tasel_*:
   bounce, enter, jump) and the frame tables of the tile and wall animations, with the far-pointer tables into them.
   Offers: its tables (anim.h). Needs: nothing. No code (provisional as a file: see map/units.tsv). */
/* Boundary: NOT PROVED (provisional): the data is in link order, but that it was a file of its own, and where it begins, is our choice. */
/* Neighbours: uses PATHSTEP (35), SFX (1); used by GAME (15), PATHSTEP (4), BOARDFX (1). */
#include "bumpy.h"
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

int frames[303][2] = {
    0x0005, 0x0040, 0x0005, 0x0041, 0x0004, 0x0042, 0x0002, 0x0043,
    0x0002, 0x0044, 0x0002, 0x0045, 0x0005, 0x0046, 0x0005, 0x0047,
    0x0004, 0x0048, 0x0005, 0x0049, 0x0005, 0x004A, 0x0001, 0x004B,
    0x0005, 0x004C, 0x0002, 0x004D, 0x0002, 0x004E, 0x0003, 0x004F,
    0x0003, 0x0050, 0x0003, 0x0051, 0x0003, 0x0052, 0x0005, 0x0053,
    0x0005, 0x0054, 0x0004, 0x0055, 0x0002, 0x0056, 0x0002, 0x0057,
    0x0002, 0x0058, 0x0005, 0x0059, 0x0005, 0x005A, 0x0005, 0x005B,
    0x0005, 0x005C, 0x0005, 0x005D, 0x0004, 0x005E, 0x0003, 0x005F,
    0x0003, 0x0060, 0x0003, 0x0061, 0x0005, 0x0062, 0x0005, 0x0063,
    0x0005, 0x0064, 0x0005, 0x0065, 0x0005, 0x0066, 0x0005, 0x0067,
    0x0004, 0x0068, 0x0003, 0x0069, 0x0003, 0x006A, 0x0005, 0x006B,
    0x0005, 0x006C, 0x0005, 0x006D, 0x0006, 0x006E, 0x0005, 0x006F,
    0x0004, 0x0070, 0x0005, 0x0071, 0x0005, 0x0072, 0x0004, 0x0073,
    0x0002, 0x0074, 0x0002, 0x0075, 0x0002, 0x0076, 0x0003, 0x0077,
    0x0002, 0x0078, 0x0001, 0x0079, 0x0002, 0x007A, 0x0003, 0x007B,
    0x0004, 0x007C, 0x0003, 0x007D, 0x0003, 0x007E, 0x0004, 0x007F,
    0x0004, 0x0080, 0x0003, 0x0081, 0x0003, 0x0082, 0x0004, 0x0083,
    0x0005, 0x0084, 0x0005, 0x0085, 0x0004, 0x0086, 0x0002, 0x0087,
    0x0002, 0x0088, 0x0002, 0x0089, 0x0005, 0x008A, 0x0005, 0x008B,
    0x0005, 0x008C, 0x0005, 0x008D, 0x0005, 0x008E, 0x0005, 0x008F,
    0x0005, 0x0090, 0x0005, 0x0091, 0x0003, 0x0092, 0x0000, 0x0093,
    0x0003, 0x0094, 0x0000, 0x0095, 0x0000, 0x0096, 0x0000, 0x0097,
    0x0000, 0x0098, 0x0002, 0x0099, 0x0003, 0x009A, 0x0005, 0x009B,
    0x0005, 0x009C, 0x0004, 0x009D, 0x0002, 0x009E, 0x0002, 0x00E5,
    0x0002, 0x00E6, 0x0002, 0x009F, 0x0002, 0x00A0, 0x0002, 0x00A1,
    0x0002, 0x00A2, 0x0005, 0x00A3, 0x0005, 0x00A4, 0x0005, 0x00A5,
    0x0005, 0x00A6, 0x0005, 0x00A7, 0x0005, 0x00E7, 0x0004, 0x00E8,
    0x0002, 0x00E9, 0x0002, 0x00EA, 0x0002, 0x00EB, 0x0006, 0x00A3,
    0x0004, 0x00A8, 0x0004, 0x00A9, 0x0004, 0x00AA, 0x0000, 0x00AB,
    0x0004, 0x00AC, 0x0004, 0x00AD, 0x0004, 0x00AE, 0x0004, 0x00AF,
    0x0004, 0x00B0, 0x0004, 0x00B1, 0x0004, 0x00B2, 0x0001, 0x00B3,
    0x0000, 0x00B4, 0x0001, 0x00B5, 0x0002, 0x00B6, 0x0003, 0x00B7,
    0x0004, 0x00B8, 0x0005, 0x00B9, 0x0006, 0x00BA, 0x0003, 0x00BB,
    0x0001, 0x00BC, 0x0002, 0x00BD, 0x0000, 0x00BE, 0x0000, 0x00BF,
    0x0000, 0x00C0, 0x0000, 0x00C1, 0x0000, 0x00C2, 0x0000, 0x00C3,
    0x0000, 0x00C4, 0x0000, 0x00C5, 0x0000, 0x00C6, 0x0000, 0x00C7,
    0x0000, 0x00C8, 0x0000, 0x00C9, 0x0000, 0x00CA, 0x0002, 0x00CB,
    0x0005, 0x00CC, 0x0005, 0x00CD, 0x0005, 0x00CE, 0x0005, 0x00CF,
    0x0005, 0x00D0, 0x0005, 0x00EC, 0x0004, 0x00ED, 0x0002, 0x00EE,
    0x0002, 0x00EF, 0x0002, 0x00F0, 0x0006, 0x00CC, 0x0005, 0x00D1,
    0x0003, 0x00D1, 0x0005, 0x00D2, 0x0003, 0x00D2, 0x0005, 0x00D3,
    0x0003, 0x00D3, 0x0005, 0x00D4, 0x0003, 0x00D4, 0x0005, 0x00D5,
    0x0005, 0x00D6, 0x0004, 0x00D7, 0x0004, 0x00D8, 0x0004, 0x00D9,
    0x0004, 0x00DA, 0x0004, 0x00DB, 0x0004, 0x00DC, 0x0004, 0x00DD,
    0x0005, 0x00DE, 0x0002, 0x00DF, 0x0000, 0x00E0, 0x0000, 0x00E1,
    0x0000, 0x00E2, 0x0000, 0x00E3, 0x0002, 0x00E4, 0x0006, 0x0040,
    0x0000, 0x0200, 0x0003, 0x0040, 0x0003, 0x00CC, 0x0003, 0x0046,
    0x0003, 0x0053, 0x0003, 0x005C, 0x0003, 0x0065, 0x0003, 0x0071,
    0x0003, 0x0084, 0x0000, 0x00CB, 0x0000, 0x0089, 0x0000, 0x0088,
    0xFFE6, 0x003F, 0x0002, 0x0000, 0x0002, 0x0001, 0x0002, 0x0002,
    0x0002, 0x0003, 0x0002, 0x0004, 0x0002, 0x0005, 0x0002, 0x0006,
    0x0011, 0x0007, 0x000E, 0x0008, 0x000C, 0x0009, 0x000A, 0x000A,
    0x0008, 0x000B, 0x0006, 0x000C, 0x0002, 0x000D, 0x0002, 0x000E,
    0x0002, 0x000F, 0x0002, 0x0010, 0x0001, 0x0011, 0x000E, 0x0012,
    0x000C, 0x0013, 0x000A, 0x0014, 0x0008, 0x0015, 0x0006, 0x0016,
    0x0002, 0x0017, 0x0002, 0x0018, 0x0002, 0x0019, 0x0002, 0x001A,
    0x0003, 0x001B, 0x000E, 0x001C, 0x000C, 0x001D, 0x000A, 0x001E,
    0x0008, 0x001F, 0x0006, 0x0020, 0x0002, 0x0021, 0x0005, 0x0022,
    0x0008, 0x0023, 0x000B, 0x0024, 0x000E, 0x0025, 0x0010, 0x0026,
    0x0002, 0x0027, 0x0005, 0x0028, 0x0008, 0x0029, 0x000B, 0x002A,
    0x000E, 0x002B, 0x0010, 0x002C, 0x0004, 0x002D, 0x0004, 0x002E,
    0x0004, 0x002F, 0x0004, 0x0030, 0x0004, 0x0031, 0x0004, 0x0032,
    0x0004, 0x0033, 0x0004, 0x0034, 0x0004, 0x0035, 0x0004, 0x0036,
    0x0004, 0x0037, 0x0002, 0x0038, 0x0002, 0x0039, 0x0002, 0x003A,
    0x0002, 0x003B, 0x0002, 0x003C, 0x0001, 0x003D, 0x0001, 0x003E,
    0x0001, 0x003F, 0x0001, 0x0040, 0x0001, 0x0041, 0x0001, 0x0042,
    0x0002, 0x0043, 0x0002, 0x0044, 0x0002, 0x0045, 0x0002, 0x0046,
    0x0002, 0x0047, 0x0002, 0x0048, 0x0002, 0x0049, 0x0002, 0x004A,
    0x0002, 0x004B, 0x0002, 0x004C, 0x0002, 0x004D, 0x0002, 0x004E,
    0x0002, 0x004F, 0x0002, 0x0050, 0x0002, 0x0051, 0x0002, 0x0052,
    0x0002, 0x0053, 0x0002, 0x0054, 0x0002, 0x0055, 0x0002, 0x0056,
    0x0002, 0x0057, 0x0002, 0x0058, 0x0002, 0x0059, 0x0002, 0x005A,
    0x0002, 0x005B, 0x0002, 0x005C, 0x0002, 0x005D, 0x0002, 0x005E,
    0x0002, 0x005F, 0x0002, 0x0060, 0x0002, 0x0061, 0x0002, 0x0062,
    0x0002, 0x0063, 0x0008, 0x0064, 0x0002, 0x0065, 0x0002, 0x0066,
    0x0002, 0x0067, 0x0002, 0x0068, 0x0000, 0x0200
};
unsigned char tasel_01[48] = {
    0x00, 0x01, 0x3B, 0x05, 0x00, 0x31, 0x32, 0x08, 0x0B, 0x0E, 0x14, 0x00,
    0x1A, 0x1E, 0x35, 0x25, 0x37, 0x28, 0x00, 0x2C, 0x2D, 0x2E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0x00, 0x00, 0x5C, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char tasel_02[48] = {
    0x00, 0x02, 0x3C, 0x06, 0x00, 0x31, 0x32, 0x09, 0x0C, 0x0F, 0x15, 0x00,
    0x1B, 0x1F, 0x36, 0x26, 0x38, 0x29, 0x00, 0x2C, 0x2D, 0x2E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0x00, 0x00, 0x5D, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char tasel_jump[48] = {
    0x00, 0x03, 0x3D, 0x07, 0x00, 0x00, 0x00, 0x0A, 0x0D, 0x10, 0x16, 0x00,
    0x1C, 0x20, 0x22, 0x00, 0x39, 0x2A, 0x00, 0x2C, 0x2D, 0x2E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char tasel_bounce[48] = {
    0x00, 0x04, 0x3E, 0x00, 0x00, 0x00, 0x00, 0x11, 0x12, 0x13, 0x17, 0x00,
    0x1D, 0x21, 0x23, 0x27, 0x3A, 0x2B, 0x00, 0x2C, 0x2D, 0x2E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0x00, 0x00, 0x5F, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
unsigned char tileframe0[48] = {
    0x00, 0x01, 0x8D, 0x07, 0x00, 0x10, 0x12, 0x14, 0x1D, 0x26, 0x32, 0xC5,
    0x45, 0x2F, 0x5C, 0x60, 0x64, 0x69, 0x74, 0x75, 0x85, 0x8B, 0x8C, 0x4A,
    0x49, 0x4B, 0x98, 0x96, 0x94, 0x92, 0x9D, 0xA4, 0x7F, 0x7E, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
int *animframes[199] = {
    0, frames[0], frames[1], frames[2], frames[3], frames[4],
    frames[5], frames[6], frames[7], frames[8], frames[9], frames[10],
    frames[11], frames[12], frames[13], frames[14], frames[15], frames[16],
    frames[17], frames[18], frames[19], frames[20], frames[21], frames[22],
    frames[23], frames[24], frames[25], frames[26], frames[27], frames[28],
    frames[29], frames[30], frames[31], frames[32], frames[33], frames[34],
    frames[35], frames[36], frames[37], frames[38], frames[39], frames[40],
    frames[41], frames[42], frames[43], frames[44], frames[45], frames[46],
    frames[47], frames[48], frames[49], frames[50], frames[51], frames[52],
    frames[53], frames[54], frames[55], frames[56], frames[57], frames[58],
    frames[59], frames[60], frames[61], frames[62], frames[63], frames[64],
    frames[65], frames[66], frames[67], frames[68], frames[69], frames[70],
    frames[71], frames[72], frames[73], frames[74], frames[75], frames[76],
    frames[77], frames[78], frames[79], frames[80], frames[81], frames[82],
    frames[83], frames[84], frames[85], frames[86], frames[87], frames[88],
    frames[89], frames[90], frames[91], frames[92], frames[93], frames[94],
    frames[97], frames[98], frames[99], frames[100], frames[101], frames[102],
    frames[103], frames[104], frames[105], frames[112], frames[113], frames[114],
    frames[115], frames[116], frames[117], frames[118], frames[119], frames[120],
    frames[121], frames[122], frames[123], frames[124], frames[125], frames[126],
    frames[127], frames[128], frames[129], frames[130], frames[131], frames[132],
    frames[133], frames[134], frames[135], frames[136], frames[137], frames[138],
    frames[139], frames[140], frames[141], frames[142], frames[143], frames[144],
    frames[145], frames[146], frames[147], frames[148], frames[149], frames[150],
    frames[151], frames[152], frames[159], frames[160], frames[161], frames[162],
    frames[163], frames[164], frames[165], frames[166], frames[167], frames[168],
    frames[169], frames[170], frames[171], frames[172], frames[173], frames[174],
    frames[175], frames[176], frames[177], frames[178], frames[179], frames[180],
    frames[181], frames[182], frames[95], frames[96], frames[106], frames[107],
    frames[108], frames[109], frames[110], frames[153], frames[154], frames[155],
    frames[156], frames[157], frames[111], frames[158], frames[183], frames[184],
    frames[185], frames[186], frames[187], frames[188], frames[189], frames[190],
    frames[191], frames[192], frames[193], frames[194], frames[195], frames[196],
    0
};
unsigned char wallframe0[32] = {
    0x00, 0x01, 0x03, 0x0E, 0x18, 0x47, 0x22, 0x28, 0x2F, 0x3E, 0x3F, 0x40,
    0x46, 0x4D, 0x5C, 0x5F, 0x61, 0x63, 0x65, 0x69, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
int *wallframes[108] = {
    0, frames[197], frames[198], frames[199], frames[200], frames[201],
    frames[202], frames[203], frames[204], frames[205], frames[206], frames[207],
    frames[208], frames[209], frames[210], frames[211], frames[212], frames[213],
    frames[214], frames[215], frames[216], frames[217], frames[218], frames[219],
    frames[220], frames[221], frames[222], frames[223], frames[224], frames[225],
    frames[226], frames[227], frames[228], frames[229], frames[230], frames[231],
    frames[232], frames[233], frames[234], frames[235], frames[236], frames[237],
    frames[238], frames[239], frames[240], frames[241], frames[242], frames[243],
    frames[244], frames[245], frames[246], frames[247], frames[248], frames[249],
    frames[250], frames[251], frames[252], frames[253], frames[254], frames[255],
    frames[256], frames[257], frames[258], frames[259], frames[260], frames[261],
    frames[262], frames[263], frames[264], frames[265], frames[266], frames[267],
    frames[268], frames[269], frames[270], frames[271], frames[272], frames[273],
    frames[274], frames[275], frames[276], frames[277], frames[278], frames[279],
    frames[280], frames[281], frames[282], frames[283], frames[284], frames[285],
    frames[286], frames[287], frames[288], frames[289], frames[290], frames[291],
    frames[292], frames[293], frames[294], frames[295], frames[296], frames[297],
    frames[298], frames[299], frames[300], frames[301], frames[302], 0
};
/* The wall paths: one table per sideways move, indexed by the wall number of the cell edge the ball would
   cross (the_wall, 0 = no wall; the last 12 entries are unused zeros), giving the path to take. Each table
   holds the move's free path (PATH_HOP_L, PATH_HOP_R, PATH_HOP8_L, PATH_HOP9_R, PATH_FLY_L, PATH_FLY_R,
   PATH_LHOP_L, PATH_LHOP_R) for a wall that lets the ball through and its *_STOP path for one that does not;
   wallpath_01 and wallpath_02 also give PATH_WALL_L and PATH_WALL_R for WALL_BOUNCE (8) and wall 0Dh. Read
   from the tables: WALL_OPEN (13h) lets every move through; WALL_KILL (0Ch) every move but the fly (the kill
   steps then see it); walls 2, 3, 4 let the hop, the fly and the long hop's second cell through; wall 6 only
   to the left and wall 7 only to the right; the hop-8/9 moves and the long hop's first cell pass none of
   those. The first number of each line is the wall number of its first entry. */
unsigned char wallpath_01[32] = {
    /* 00h */ PATH_HOP_L, PATH_HOP_L_STOP, PATH_HOP_L, PATH_HOP_L,
    /* 04h */ PATH_HOP_L, PATH_HOP_L_STOP, PATH_HOP_L, PATH_HOP_L_STOP,
    /* 08h */ PATH_WALL_L, PATH_HOP_L_STOP, PATH_HOP_L_STOP, PATH_HOP_L_STOP,
    /* 0Ch */ PATH_HOP_L, PATH_WALL_L, PATH_HOP_L_STOP, PATH_HOP_L_STOP,
    /* 10h */ PATH_HOP_L_STOP, PATH_HOP_L_STOP, PATH_HOP_L_STOP, PATH_HOP_L,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_02[32] = {
    /* 00h */ PATH_HOP_R, PATH_HOP_R_STOP, PATH_HOP_R, PATH_HOP_R,
    /* 04h */ PATH_HOP_R, PATH_HOP_R_STOP, PATH_HOP_R_STOP, PATH_HOP_R,
    /* 08h */ PATH_WALL_R, PATH_HOP_R_STOP, PATH_HOP_R_STOP, PATH_HOP_R_STOP,
    /* 0Ch */ PATH_HOP_R, PATH_WALL_R, PATH_HOP_R_STOP, PATH_HOP_R_STOP,
    /* 10h */ PATH_HOP_R_STOP, PATH_HOP_R_STOP, PATH_HOP_R_STOP, PATH_HOP_R,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_08[32] = {
    /* 00h */ PATH_HOP8_L, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP,
    /* 04h */ PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP,
    /* 08h */ PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP,
    /* 0Ch */ PATH_HOP8_L, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP,
    /* 10h */ PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L_STOP, PATH_HOP8_L,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_09[32] = {
    /* 00h */ PATH_HOP9_R, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP,
    /* 04h */ PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP,
    /* 08h */ PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP,
    /* 0Ch */ PATH_HOP9_R, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP,
    /* 10h */ PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R_STOP, PATH_HOP9_R,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_25[32] = {
    /* 00h */ PATH_FLY_L, PATH_FLY_L_STOP, PATH_FLY_L, PATH_FLY_L,
    /* 04h */ PATH_FLY_L, PATH_FLY_L_STOP, PATH_FLY_L, PATH_FLY_L_STOP,
    /* 08h */ PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L_STOP,
    /* 0Ch */ PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L_STOP,
    /* 10h */ PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L_STOP, PATH_FLY_L,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_26[32] = {
    /* 00h */ PATH_FLY_R, PATH_FLY_R_STOP, PATH_FLY_R, PATH_FLY_R,
    /* 04h */ PATH_FLY_R, PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R,
    /* 08h */ PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R_STOP,
    /* 0Ch */ PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R_STOP,
    /* 10h */ PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R_STOP, PATH_FLY_R,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_1a2[32] = {
    /* 00h */ PATH_LHOP_L, PATH_LHOP_L_STOP2, PATH_LHOP_L, PATH_LHOP_L,
    /* 04h */ PATH_LHOP_L, PATH_LHOP_L_STOP2, PATH_LHOP_L, PATH_LHOP_L_STOP2,
    /* 08h */ PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2,
    /* 0Ch */ PATH_LHOP_L, PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2,
    /* 10h */ PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2, PATH_LHOP_L_STOP2, PATH_LHOP_L,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_1b2[32] = {
    /* 00h */ PATH_LHOP_R, PATH_LHOP_R_STOP2, PATH_LHOP_R, PATH_LHOP_R,
    /* 04h */ PATH_LHOP_R, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R,
    /* 08h */ PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2,
    /* 0Ch */ PATH_LHOP_R, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2,
    /* 10h */ PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R_STOP2, PATH_LHOP_R,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_1a1[32] = {
    /* 00h */ PATH_LHOP_L, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1,
    /* 04h */ PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1,
    /* 08h */ PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1,
    /* 0Ch */ PATH_LHOP_L, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1,
    /* 10h */ PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L_STOP1, PATH_LHOP_L,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char wallpath_1b1[32] = {
    /* 00h */ PATH_LHOP_R, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1,
    /* 04h */ PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1,
    /* 08h */ PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1,
    /* 0Ch */ PATH_LHOP_R, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1,
    /* 10h */ PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R_STOP1, PATH_LHOP_R,
    /* 14h */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};
unsigned char tasel_enter[42] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C, 0x2D, 0x2E, 0x00, 0x00,
    0x00, 0x3F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x56, 0x5B, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};
void (*pathsteps[64][17])(void) = {
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_none, step_tile_enter, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0 },
    { step_hop_left, step_none, step_none, step_none, step_wall_left_kill, step_move_left, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_hop_right, step_none, step_none, step_none, step_wall_right_kill, step_move_right, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_empty, step_none, step_none, step_move_up, step_keys_no_fire, step_none, step_item_check, step_none, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_move_down, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_item_check, step_keys_no_down, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_empty, step_keys_no_fire, step_none, step_tile_enter, step_above_sound, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0, 0 },
    { step_empty, step_keys_no_fire, step_none, step_none, step_tile_enter, step_above_sound, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0 },
    { step_hop_left_8, step_none, step_wall_left_kill, step_move_left, step_tile_enter, step_jump_key, step_down_key, step_none, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0 },
    { step_hop_right_9, step_none, step_wall_right_kill, step_move_right, step_tile_enter, step_jump_key, step_down_key, step_none, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0 },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_keys_no_down, step_item_check, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_kill_sound, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0 },
    { step_hop_left, step_none, step_none, step_none, step_wall_hit, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0 },
    { step_hop_right, step_none, step_none, step_none, step_wall_hit, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0 },
    { step_hop_left_8, step_none, step_none, step_wall_hit, step_none, step_none, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0 },
    { step_hop_right_9, step_none, step_none, step_wall_hit, step_none, step_none, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0 },
    { step_hop_left, step_none, step_none, step_none, step_wall_left_kill, step_none, step_sound_b, step_none, step_none, step_none, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none },
    { step_hop_right, step_none, step_none, step_none, step_wall_right_kill, step_none, step_sound_b, step_none, step_none, step_none, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none },
    { step_hop_left_8, step_none, step_wall_left_kill, step_none, step_sound_b, step_none, step_none, step_none, step_none, step_none, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, step_none },
    { step_hop_right_9, step_none, step_wall_right_kill, step_none, step_sound_b, step_none, step_none, step_none, step_none, step_none, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, step_none },
    { step_keys_clear, step_wall_left_kill, step_move_left, step_wall_1a, step_item_check, step_move_left, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_keys_clear, step_wall_right_kill, step_move_right, step_wall_1b, step_item_check, step_move_right, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_move_up, step_tile_enter, step_none, step_none, step_none, step_none, step_item_check, step_keys_fire_only, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_move_down, step_tile_enter, step_none, step_none, step_none, step_none, step_item_check, step_keys_fire_only, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_move_left, step_none, step_tile_enter, step_none, step_none, step_none, step_none, step_none, step_item_check, step_keys_fire_only, 0, 0, 0, 0, 0, 0, 0 },
    { step_move_right, step_none, step_tile_enter, step_none, step_none, step_none, step_none, step_none, step_item_check, step_keys_fire_only, 0, 0, 0, 0, 0, 0, 0 },
    { step_hop_left, step_none, step_none, step_none, step_sound_e, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_hop_right, step_none, step_none, step_none, step_sound_e, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_wall_25, step_item_check, step_move_left, step_keys_clear, step_none, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_wall_26, step_item_check, step_move_right, step_keys_clear, step_none, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { step_wall_27, step_item_check, step_wall_hit, step_tile_enter, step_jump_key, step_down_key, step_keys_clear, step_wall_left_kill, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0, 0 },
    { step_wall_28, step_item_check, step_wall_hit, step_tile_enter, step_jump_key, step_down_key, step_keys_clear, step_wall_right_kill, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0, 0 },
    { step_wall_29, step_item_check, step_none, step_sound_b, step_wall_left_kill, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_clear, step_none, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_wall_2a, step_item_check, step_none, step_sound_b, step_wall_right_kill, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_clear, step_none, step_none, step_keys_no_down, 0, 0, 0, 0 },
    { step_empty, step_keys_no_fire, step_none, step_tile_enter, step_above_sound, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0, 0, 0, 0, 0 },
    { step_kill_sound, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_item_check, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_none, step_item_check, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_keys_clear, step_wall_left_kill, step_move_left, step_wall_34, step_item_check, step_none, step_wall_hit, step_wall_left_kill, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none, step_none },
    { step_keys_clear, step_wall_right_kill, step_move_right, step_wall_35, step_item_check, step_none, step_wall_hit, step_wall_right_kill, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down, step_none, step_none },
    { step_keys_clear, step_wall_left_kill, step_move_left, step_wall_34, step_item_check, step_none, step_none, step_none, step_sound_b, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down },
    { step_keys_clear, step_wall_right_kill, step_move_right, step_wall_35, step_item_check, step_none, step_none, step_none, step_sound_b, step_none, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_none, step_none, step_keys_no_down },
    { step_wall_38, step_wall_left_kill, step_wall_hit, step_move_right, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_wall_39, step_wall_right_kill, step_wall_hit, step_move_left, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, step_none, step_none, step_none, step_none, step_none, step_none },
    { step_wall_38, step_wall_left_kill, step_keys_clear, step_none, step_sound_b, step_move_right, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, step_none, step_none, step_none, step_none },
    { step_wall_39, step_wall_right_kill, step_keys_clear, step_none, step_sound_b, step_move_left, step_tile_enter, step_jump_key, step_down_key, step_keys_fire_only, step_item_check, step_none, step_keys_no_down, step_none, step_none, step_none, step_none },
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_none, step_tile_enter, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0 },
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_none, step_tile_enter, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0 },
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_none, step_tile_enter, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0 },
    { step_bounce, step_none, step_none, step_none, step_none, step_none, step_none, step_tile_enter, step_jump_key, step_down_key, step_none, step_none, step_none, step_keys_no_down, 0, 0, 0 }
};
