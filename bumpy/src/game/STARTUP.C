/* target: STARTUP */
/* opts: -mc -G -O -N -Z */
/* STARTUP.C: the program's entry and what every screen needs.
   Does: main (arguments, start-up, the game loop, shutdown), game_startup (disk-error handler, timer,
   keyboard, joystick, mouse, the video and sound menus, the screen pages, text and the file table), the work buffers (buffers_alloc, buffers_free), frame waits, the
   level palettes, the disk-error and disk-swap prompts, text and numbers at a pixel or a cell, the arrow
   font, and one background cell (bgcell_draw, bgcell_clear).
   Offers: those functions (start.h) and its tables, among them the three tables of 96 (x, y) points for
   tiles, cells and walls, and the level file table.
   Needs: GAME.C for the screens it calls from game_loop (title, menu, map, level), DISKIO.C for files,
   and the assembly drivers through their C stubs (sys.h, blit.h, input.h, music.h).
   File A of the original: its own _DATA (DS:0090-0639) and _BSS block (74 variables). */
/* Boundary: PROVED by the bytes: its own _DATA block (DS:0090-0639) and _BSS block (DS:6BBA), after C0C.OBJ. */
/* Neighbours: uses FARSTUBS (8), GLOBALS (7), DISKIO (6), GFXSTUBS (6), BLITSTUB (5), JOYKEY (4), GAME (3), MEMSTUBS (2), RPMENU (2), TIMER (2), ANIMSLOT (1), GFXMODE (1), GFXSETUP (1), MOUSE (1), MUSIC (1), SFX (1); used by GAME (26), BALLMOVE (3), HISCORE (2), STEPS (2), BOARDFX (1), GFXSETUP (1). */
#include "bumpy.h"
#include <stdlib.h>
#include "anim.h"
#include "blit.h"
#include "disk.h"
#include "dosmem.h"
#include "game.h"
#include "input.h"
#include "music.h"
#include "start.h"
#include "sys.h"

void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was asmsyms.h) */
/* asmsyms.h: declarations. */

struct s_obj;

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

struct fileent levelfiles[10] = {
    { "D1.PAV", 'b', 0, 0x7806L },
    { "D1.DEC", 'b', 0, 0x2F96L },
    { "SPRITE  .BIN", 'a', 0, 0xBB8L },
    { "GRILLE  .VEC", 'a', 0, 0x7D63L },
    { "DDFNT2  .CAR", 'a', 0, 0x7C3L },
    { "BUMPYOBJ.VEC", 'a', 0, 0x7D63L },
    { "BUMPYSPR.BIN", 'a', 0, 0x80E8L },
    { "GRILLOBJ.VEC", 'a', 0, 0x7D63L },
    { "D1.BUM", 'b', 0, 0xB60L },
    { "FLECHE.BIN", 'a', 0, 0x898L }
};

/* three tables of 96 (x, y) points: GAME reads cellxy and wall_spr_xy by name (the first link) */
struct s_pt tile_spr_xy[96] = {
    0x0000, 0x0018, 0x0028, 0x0018, 0x0050, 0x0018, 0x0078, 0x0018,
    0x00A0, 0x0018, 0x00C8, 0x0018, 0x00F0, 0x0018, 0x0118, 0x0018,
    0x0000, 0x0038, 0x0028, 0x0038, 0x0050, 0x0038, 0x0078, 0x0038,
    0x00A0, 0x0038, 0x00C8, 0x0038, 0x00F0, 0x0038, 0x0118, 0x0038,
    0x0000, 0x0058, 0x0028, 0x0058, 0x0050, 0x0058, 0x0078, 0x0058,
    0x00A0, 0x0058, 0x00C8, 0x0058, 0x00F0, 0x0058, 0x0118, 0x0058,
    0x0000, 0x0078, 0x0028, 0x0078, 0x0050, 0x0078, 0x0078, 0x0078,
    0x00A0, 0x0078, 0x00C8, 0x0078, 0x00F0, 0x0078, 0x0118, 0x0078,
    0x0000, 0x0098, 0x0028, 0x0098, 0x0050, 0x0098, 0x0078, 0x0098,
    0x00A0, 0x0098, 0x00C8, 0x0098, 0x00F0, 0x0098, 0x0118, 0x0098,
    0x0000, 0x00B8, 0x0028, 0x00B8, 0x0050, 0x00B8, 0x0078, 0x00B8,
    0x00A0, 0x00B8, 0x00C8, 0x00B8, 0x00F0, 0x00B8, 0x0118, 0x00B8,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_pt cellxy[96] = {
    0x0008, 0x0008, 0x0030, 0x0008, 0x0058, 0x0008, 0x0080, 0x0008,
    0x00A8, 0x0008, 0x00D0, 0x0008, 0x00F8, 0x0008, 0x0120, 0x0008,
    0x0008, 0x0028, 0x0030, 0x0028, 0x0058, 0x0028, 0x0080, 0x0028,
    0x00A8, 0x0028, 0x00D0, 0x0028, 0x00F8, 0x0028, 0x0120, 0x0028,
    0x0008, 0x0048, 0x0030, 0x0048, 0x0058, 0x0048, 0x0080, 0x0048,
    0x00A8, 0x0048, 0x00D0, 0x0048, 0x00F8, 0x0048, 0x0120, 0x0048,
    0x0008, 0x0068, 0x0030, 0x0068, 0x0058, 0x0068, 0x0080, 0x0068,
    0x00A8, 0x0068, 0x00D0, 0x0068, 0x00F8, 0x0068, 0x0120, 0x0068,
    0x0008, 0x0088, 0x0030, 0x0088, 0x0058, 0x0088, 0x0080, 0x0088,
    0x00A8, 0x0088, 0x00D0, 0x0088, 0x00F8, 0x0088, 0x0120, 0x0088,
    0x0008, 0x00A8, 0x0030, 0x00A8, 0x0058, 0x00A8, 0x0080, 0x00A8,
    0x00A8, 0x00A8, 0x00D0, 0x00A8, 0x00F8, 0x00A8, 0x0120, 0x00A8,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_pt wall_spr_xy[96] = {
    0x0020, 0x0000, 0x0048, 0x0000, 0x0070, 0x0000, 0x0098, 0x0000,
    0x00C0, 0x0000, 0x00E8, 0x0000, 0x0110, 0x0000, 0x0138, 0x0000,
    0x0020, 0x0020, 0x0048, 0x0020, 0x0070, 0x0020, 0x0098, 0x0020,
    0x00C0, 0x0020, 0x00E8, 0x0020, 0x0110, 0x0020, 0x0138, 0x0020,
    0x0020, 0x0040, 0x0048, 0x0040, 0x0070, 0x0040, 0x0098, 0x0040,
    0x00C0, 0x0040, 0x00E8, 0x0040, 0x0110, 0x0040, 0x0138, 0x0040,
    0x0020, 0x0060, 0x0048, 0x0060, 0x0070, 0x0060, 0x0098, 0x0060,
    0x00C0, 0x0060, 0x00E8, 0x0060, 0x0110, 0x0060, 0x0138, 0x0060,
    0x0020, 0x0080, 0x0048, 0x0080, 0x0070, 0x0080, 0x0098, 0x0080,
    0x00C0, 0x0080, 0x00E8, 0x0080, 0x0110, 0x0080, 0x0138, 0x0080,
    0x0020, 0x00A0, 0x0048, 0x00A0, 0x0070, 0x00A0, 0x0098, 0x00A0,
    0x00C0, 0x00A0, 0x00E8, 0x00A0, 0x0110, 0x00A0, 0x0138, 0x00A0,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
};

struct s_obj *blt_work = &blitdesc;
uint16 game_pal[16] = {
    0x0000, 0x0300, 0x0006, 0x0420, 0x0444, 0x0066, 0x0606, 0x0440, 0x0660, 0x0404, 0x0044, 0x0222, 0x0040, 0x0004, 0x0050, 0x0777
};

/* _BSS, DS:6BBA-75ED, in address order.  No original names are known (no
   sibling build), so every name here is chosen: Turbo C emits _BSS in order of
   a key of the name (profiles/borland-tc101/bssorder.py), and the letter
   before each trailing digit is picked to make that order the address order.
   The gap/spare/unused arrays are spans no code in this file touches; their
   sizes come from the gaps between referenced labels. */
unsigned char f_never_read70;                     /* DS:6BBA, name chosen */
unsigned char f_never_read90;                    /* DS:6BBB, name chosen */
int16 k_never_read90;                          /* DS:6BBC, name chosen */
int16 s_never_read90;                          /* DS:6BBE, name chosen */
int16 c_unread0;                          /* DS:6BC0, name chosen */
int16 k_unread0;                          /* DS:6BC2, name chosen */
unsigned char r_unread0;                  /* DS:6BC4, name chosen */
unsigned char f_unread_0;                    /* DS:6BC5, name chosen */
unsigned char f_unread_1;                    /* DS:6BC6, name chosen */
unsigned char f_unread_3;                  /* DS:6BC7, name chosen */
unsigned char f_unread_2;                    /* DS:6BC8, name chosen */
unsigned char not_read_0;                    /* DS:6BC9, name chosen */
struct s_decor *curlvl10;              /* DS:6BCA, name chosen */
int16 c_not_read;                          /* DS:6BCE, name chosen */
int16 f_not_read;                          /* DS:6BD0, name chosen */
struct s_decor *boardsr0;              /* DS:6BD2, name chosen */
int16 k_not_read;                             /* DS:6BD6, name chosen */
int16 n_not_read;                          /* DS:6BD8, name chosen */
int16 v_not_read;                          /* DS:6BDA, name chosen */
int16 v_never_read_90;                          /* DS:6BDC, name chosen */
unsigned char f_set_once;                   /* DS:6BDE, name chosen */
unsigned char f_wr_only;                   /* DS:6BDF, name chosen */
int16 k_wr_only;                            /* DS:6BE0, name chosen */
int16 s_wr_only;                            /* DS:6BE2, name chosen */
char *cmdarg60;                     /* DS:6BE4, name chosen */
void *decbuf60;                     /* DS:6BE8, name chosen */
unsigned char c_wr_only_0;                   /* DS:6BEC, name chosen */
char spare1[5];                         /* DS:6BED, name chosen */
struct s_level *bumtab80;               /* DS:6BF2, name chosen */
unsigned char no_reader_0;                   /* DS:6BF6, name chosen */
int16 c_unread_a0;                            /* DS:6BF8, name chosen */
char k_pad_z0[44];                       /* DS:6BFA, name chosen */
unsigned char not_read_b0;                   /* DS:6C26, name chosen */
char s_pad_z0[5];                        /* DS:6C27, name chosen */
void *far_arrow_spr_buf;                      /* DS:6C2C, name chosen */
void *blitbuf0;                     /* DS:6C30, name chosen */
unsigned char not_read_m0;                   /* DS:6C34, name chosen */
char g_spare_y0[9];                          /* DS:6C35, name chosen */
int16 n_wr_only0;                            /* DS:6C3E, name chosen */
int16 v_wr_only0;                            /* DS:6C40, name chosen */
struct s_pal pals;                    /* DS:6C42, name chosen */
char g_filler_v0[0x301];                      /* DS:6CA5, name chosen */
void *ptr_tiles;                        /* DS:6FA6, name chosen */
unsigned char set_once_50;                  /* DS:6FAA, name chosen */
char g_filler_x0;                              /* DS:6FAB, name chosen */
char all_paltab[0x364];                   /* DS:6FAC, name chosen (the palette table, palette_table_set; was glyphsp0) */
int16 the_stage;                          /* DS:7310, name chosen */
unsigned char set_once_80;                  /* DS:7312, name chosen */
char spare_p0;                           /* DS:7313, name chosen */
unsigned char set_once_81;                  /* DS:7314, name chosen */
int16 limit;                            /* DS:7316, name chosen */
char unused00[3];                       /* DS:7318, name chosen */
unsigned char not_read_y0;                  /* DS:731B, name chosen */
char g_filler_z0[0x34];                       /* DS:731C, name chosen */
struct s_obj blitdesc;                    /* DS:7350, name chosen */
char unused10[0x154];                   /* DS:7376, name chosen */
char g_blt_a_desc[0x2A];                       /* DS:74CA, name chosen */
char g_blt_b_desc[0xD2];                       /* DS:74F4, name chosen */
unsigned char s_unread_z0;                  /* DS:75C6, name chosen */
int16 never_read60;                           /* DS:75C8, name chosen */
char g_padding_w0[4];                          /* DS:75CA, name chosen */
unsigned char stateav0;                 /* DS:75CE, name chosen */
unsigned char levdone;                  /* DS:75CF, name chosen */
struct s_level *cur_bum;                /* DS:75D0, name chosen */
char a_pad90[6];                         /* DS:75D4, name chosen */
void *fntmem;                       /* DS:75DA, name chosen */
void *bumbufv0;                     /* DS:75DE, name chosen */
unsigned char b_unread_byte_w0;                   /* DS:75E2, name chosen */
char unused1[7];                        /* DS:75E3, name chosen */
unsigned char never_read_0;                   /* DS:75EA, name chosen */
unsigned char col_r;                    /* DS:75EB, name chosen */
unsigned char col_g;                    /* DS:75EC, name chosen */
unsigned char col_b;                    /* DS:75ED, name chosen */
unsigned char unusedea[0x32C];               /* DS:75EE-7919 (0x32C bytes, the size of a struct s_decor): nothing references it, but the space is there (the first link); owner STARTUP by convention, could equally be the start of GAME; name chosen to sort last (bssnames.py) */

void video_mode_set OLDSTYLE((unsigned char));   /* old-style in DOS: the caller pushes an int (portable.h) */
/* One-time start-up: graphics, input, file table, then zero the game state
   and point curlvl10/cur_bum at the first level. */
void clip_full(void);

/* main: only when argc is 1 and the buffers were got: initialise, set the graphics mode, load the font
   and the arrow, run the game, free, take the keyboard and timer handlers out, text mode 3, exit(0).
   Otherwise it returns at once. */
GAME_MAIN(void, (char argc, char * *argv))   /* void main(char argc, char **argv): portable.h */
{
    if (argc == 1 && !buffers_alloc()) {
        cmdarg60 = argv[1];
        game_startup();
        gfx_mode_set();
        font_arrow_load();
        game_loop();
        buffers_free();
        kb_remove();
        timer_remove();
        video_mode_set(3);
        exit(0);
    }
}

/* World 1, the blit blocks (blit_setup), the sound device; then game_run again and again while it returns
   with g_finished_board or balldead set, so until a game ends with both clear (F10 in a level clears
   them). */
void game_loop(void)
{
    world_id = 1;
    blit_setup();
    sound_dev_setup();
    do {
        game_run();
    } while (g_finished_board != 0 || balldead != 0);
}

/* The disk error hooks, the palette table, timer, keyboard, joystick and mouse, the video and sound
   menus, two screen pages, the text window and colours, the level file table; then the game's variables
   (most of those set here are never read: their names say so), the first level's pointers and the clip
   window. */
void game_startup(void)
{
    disk_err_install(disk_err_retry, disk_swap_prompt);
    palette_table_set(all_paltab);
    timer_install();
    kb_install();
    joy_init();
    mouse_init();
    joy_define(0, joy0_def);
    VIDEO_MENU();
    SOUND_MENU();
    screen_pages_init(2);
    text_reset();
    text_window_set(0, 0, 319, 199);
    text_page_set(1);
    text_colors_set(14, 1);
    file_table_set(levelfiles);
    set_once_81 = not_read_0 = set_once_80 = the_stage = c_wr_only_0 = 0;
    stateav0 = col_r = col_g = col_b = f_never_read70 = not_read_y0 = 0;
    never_read60 = n_wr_only0 = v_wr_only0 = c_unread0 = k_unread0 = f_unread_2 = not_read_m0 = 0;
    f_unread_0 = 1;
    r_unread0 = 20;
    b_unread_byte_w0 = set_once_50 = 0;
    f_unread_1 = f_wr_only = s_unread_z0 = levdone = 0;
    k_never_read90 = s_never_read90 = c_unread_a0 = 0;
    c_not_read = k_not_read = 0;
    f_not_read = v_never_read_90 = 0;
    n_not_read = v_not_read = 0;
    not_read_b0 = no_reader_0 = 1;
    k_wr_only = s_wr_only = 0;
    limit = 108;
    f_set_once = f_never_read90 = 0;
    f_unread_3 = 9;
    never_read_0 = 0;
    curlvl10 = &boardsr0[the_stage];
    cur_bum = &bumtab80[the_stage];
    clip_full();
}

/* Builds the flip table, sets the clip window to the whole screen and the draw page to 1. */
void clip_full(void)
{
    flip_table_init();
    clip_rect_set(0, 0, 319, 199);
    draw_page_set(1);
}

/* Allocates the font, arrow, D1.PAV, sprite bank, level, blit, I/O and .BUM buffers; FFh if one of the
   last six fails (the first two, font and arrow, are not checked), else 0. */
unsigned char buffers_alloc(void)
{
    unsigned char err = 0;

    fntmem = dosmem_alloc(1987L, 1);
    far_arrow_spr_buf = dosmem_alloc(2200L, 1);
    if ((ptr_tiles = dosmem_alloc(PAV_HDR + 30720L, 1)) == 0)   /* D1.PAV: 20 x 24 tiles of 16 x 8 pixels, 4 bits a pixel */
        err = 0xFF;
    if (!err)
        if ((game_sheet = dosmem_alloc(0x15C70L, 1)) == 0)
            err = 0xFF;
    if (!err) {
        if ((decbuf60 = dosmem_alloc(LEVFILE_HDR + LEVELS_PER_WORLD * (int32)sizeof(struct s_decor), 1)) == 0)
            err = 0xFF;
        else
            boardsr0 = (struct s_decor *)((char *)decbuf60 + LEVFILE_HDR);
    }
    if (!err)
        if ((blitbuf0 = dosmem_alloc(1280L, 1)) == 0)
            err = 0xFF;
    if (!err)
        if ((iobuf = dosmem_alloc(PIC_HDR + 32000L, 1)) == 0)   /* a picture (.VEC): header, then 320 x 200 pixels, 4 bits a pixel */
            err = 0xFF;
    if (!err) {
        if ((bumbufv0 = dosmem_alloc(LEVFILE_HDR + LEVELS_PER_WORLD * (int32)sizeof(struct s_level), 1)) == 0)
            err = 0xFF;
        else
            bumtab80 = (struct s_level *)((char *)bumbufv0 + LEVFILE_HDR);
    }
    return err;
}

/* Free the buffers buffers_alloc allocated. */
void buffers_free(void)
{
    dosmem_free(bumbufv0);
    dosmem_free(iobuf);
    dosmem_free(blitbuf0);
    dosmem_free(decbuf60);
    dosmem_free(game_sheet);
    dosmem_free(ptr_tiles);
    dosmem_free(far_arrow_spr_buf);
    dosmem_free(fntmem);
}

/* Call vsync_wait n times. */
void frames_wait(unsigned char n)
{
    while (n--)
        vsync_wait();
}

/* Takes the level's palette (pal_from_level) as long as levdone is 0 and the level's colour 14 is not 0;
   the first level whose colour 14 is 0 sets levdone, and no level palette is taken after that. Then
   applies game_pal. */
void pal_level_apply(void)
{
    if (!levdone && curlvl10->pal[14] != 0)
        pal_from_level();
    else
        levdone = 1;
    pal_set(game_pal);
}

/* Copies the level's 16 palette words (curlvl10->pal) into game_pal, bytes swapped. */
void pal_from_level(void)
{
    unsigned char i;
    unsigned v, lo, hi;

    for (i = 0; i < 16; i++) {
        v = curlvl10->pal[i];
        lo = (v & 0xFF) << 8;
        hi = (v & 0xFF00) >> 8;
        game_pal[i] = lo | hi;
    }
}

/* Harderr handler: returns 1 (retry); passed to disk_err_install by game_startup. */
int disk_err_retry(void)
{
    return 1;
}

/* Disk-swap prompt: saves the strip of page 0 the message covers (20 units wide, 1 high, at row 20) to
   blitbuf0, shows the message, waits for a key, restores the strip and waits for the key to be released. */
void disk_swap_prompt(void)
{
    text_page_set(0);
    blt_work->spage = 0;
    blt_work->sx = 0;
    blt_work->sy = 20;
    FAR_PUT(blt_work->dst, blitbuf0);
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->dstw = 20;
    blt_work->dsth = 1;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 20;
    blt_work->ch = 1;
    blit_page_to_mem(blt_work);
    text_at_cell("INSERT THE OTHER DISK AND PRESS A KEY !", 3, 20);
    cmd = 0;
    while (!cmd)
        input_poll();
    FAR_PUT(blt_work->img, blitbuf0);
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 20;
    blt_work->h = 1;
    blt_work->dpage = 0;
    blt_work->x = 0;
    blt_work->y = 20;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 20;
    blt_work->ch = 1;
    blit_mem_to_page(blt_work);
    while (cmd != 0) {
        cmd = 0;
        input_poll();
    }
}

/* Draw s at text cell (x, y), 8x8 cells. */
void text_at_cell(char *s, unsigned char x, unsigned char y)
{
    int px, py;

    px = x * 8;
    py = y * 8 + 7;
    text_goto(px, py);
    text_print(s);
}

/* Draw s at pixel (x, y). */
void text_at(char *s, int x, int y)
{
    text_goto(x, y);
    text_print(s);
}

/* Draws n in decimal as `digits` characters at (x, y), with leading zeros; for more than 7 digits it
   prints OVER FLOW ! instead. */
void num_text_draw(uint32 n, unsigned char digits, int x, int y)
{
    char c;
    char buf[9];
    unsigned char i;

    if (digits <= 7) {
        for (i = 0; i <= digits; buf[i++] = ' ')
            ;
        buf[digits] = 0;
        while (digits-- > 0) {
            c = n;
            c -= (n /= 10) * 10;
            buf[digits] = c + '0';
        }
        text_at(buf, x, y);
    } else {
        text_at("OVER FLOW !", x, y);
    }
}

/* Sets the palette. In EGA the argument is not used: the colour map is ega_map_game. Otherwise from 16
   words 0RGBh, each component times 8. Green and blue are cut out by subtracting col_r and col_g, which
   are globals that are always 0, not the r and g just computed: so the green byte is (word >> 4) << 3
   and the blue byte the low byte << 3, cut to 8 bits, and each carries the low bit of the component above
   it in its bit 7. */
void pal_set(uint16 *pal)
{
    struct s_pal *p = &pals;
    unsigned char j, i, r, g, b;

    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = &pals;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_game[i];
    } else {
        for (j = 0; j < 16; j++) {
            r = pal[j] >> 8;
            g = (uint16)(pal[j] - (col_r << 8)) >> 4;   /* unsigned 16-bit in DOS: the cast keeps it so on the host */
            b = pal[j] - ((col_r << 8) + (col_g << 4));
            p->rgb[j][0] = r << 3;
            p->rgb[j][1] = g << 3;
            p->rgb[j][2] = b << 3;
        }
    }
    palette_store(&pals, 0);
    palette_apply(0);
    vsync_wait();
}

/* Load DDFNT2.CAR and FLECHE.BIN (file table entries 4 and 9). */
void font_arrow_load(void)
{
    int h;

    h = file_open(4, 4);
    file_read(h, fntmem, levelfiles[4].size, 0);
    file_close(h);
    font_set(fntmem);
    h = file_open(9, 4);
    file_read(h, far_arrow_spr_buf, levelfiles[9].size, 0);
    file_close(h);
    sprite_bank_fixup(far_arrow_spr_buf);
}

/* Draw the tile(s) of background cell (x, y) on page `page` from the D1.PAV tile sheet: `tile` is
   curlvl10->bg[x][y / 2][0]; at most 240 it is the tile number + 1 of the one layer, above 240 layers
   1 .. 250 - tile are drawn. The cell is one column wide and two rows high (one row at y = 24).
   Tile n is at column n % 20, row pair n / 20 of the 20 x 24-cell sheet. */
void bgcell_draw(unsigned char tile, int x, int y, int page)
{
    unsigned char end, k;
    int row, col;

    FAR_PUT(blt_work->img, (char *)ptr_tiles + PAV_HDR);
    blt_work->w = 20;
    blt_work->h = 24;
    blt_work->dpage = page;
    blt_work->mode = BLT_MASK;
    blt_work->cw = 1;
    if (y == 24)
        blt_work->ch = 1;
    else
        blt_work->ch = 2;
    if (tile > 240) {
        k = 1;
        end = 251 - tile;
    } else {
        k = 0;
        end = 1;
    }
    for (; k < end; k++) {
        tile = curlvl10->bg[x][y >> 1][k] - 1;
        row = tile / 20 * 2;
        col = tile - row * 10;
        blt_work->sx = col;
        blt_work->sy = row;
        blt_work->x = x;
        blt_work->y = y;
        blit_mem_to_page(blt_work);
    }
}

/* Fills background cell (x, y) of page `page` with colour 0 (rect_fill through blt_work): one column wide,
   two rows high (one row at y = 24). */
void bgcell_clear(int x, int y, int page)
{
    blt_work->dpage = page;
    blt_work->x = x;
    blt_work->y = y;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 1;
    if (y == 24)
        blt_work->ch = 1;
    else
        blt_work->ch = 2;
    blt_work->c0 = 0;
    blt_work->c1 = 0;
    blt_work->c2 = 0;
    blt_work->c3 = 0;
    rect_fill(blt_work);
}
