/* bumpy.h: the structs shared by the C files (readability pass). Each canonical
   definition was reconciled by tools/structrec.py from the files' own copies; the specs are
   in map/structs. Data pointers are far by default (compact model). */
#ifndef BUMPY_H
#define BUMPY_H

#include "portable.h"   /* Exhume's portability macros: the original tokens under Turbo C (docs/PORT.md) */

/* FARFIELD and FAR_PUT (docs/PORT.md M4): a far pointer inside a record that the assembly
   reads at its DOS offsets (s_obj: img, dst; s_drawspr: bank). Under Turbo C they are the original
   tokens, `void *` and `field = pointer`, so the bytes are the same (the gate proves it). In the port
   the field is the 4 bytes DOS had (a uint32: offset low, segment high; the port packs structs), and FAR_PUT stores the host pointer as the
   segment:offset the translated assembly finds it at (src/port/x86/dgwin.c). The C only stores these
   fields; it never reads one back. */
#ifdef __TURBOC__
#define FARFIELD void *
#define FAR_PUT(field, p) field = p
#else
void bumpy_far_put(uint32 *field, const void *p);
#define FARFIELD uint32
#define FAR_PUT(field, p) bumpy_far_put(&(field), (p))
#endif
/* a blit descriptor (STARTUP's blitdesc), 0x26 bytes, read by blt_setup/blt_set_ptrs (GFXMODE.ASM). It copies
   a cw x ch rectangle, in cells of 16 x 8 pixels, from (sx, sy) of the source to (x, y) of the
   destination. The four entry points pick the ends:
     blit_mem_to_mem  memory img -> memory dst        blit_mem_to_page  memory img -> screen page dpage
     blit_page_to_mem  screen page spage -> memory dst  blit_page_to_page  screen page spage -> page dpage
   w/h and dstw/dsth are the source and destination sizes (strides; 0x14 x 0x19 for the screen).
   mode: the low byte picks the raster operation (0 copy, 2 and 6 masked copies, 3 OR, 4 AND, 5 XOR).
   The high flags are cleared after use: 0x200 source x + 1 byte, 0x400 destination x + 1 byte,
   0x100 adds the word at +0x26 to source y (past the record; cleared by `and 0FEh`, an original bug?).
   c0-c3: four colour numbers of the pattern the rectangle fill uses (likely). */
struct s_obj { int16 spage; FARFIELD img; int16 sx, sy, w, h, dpage; FARFIELD dst; int16 x, y, dstw, dsth, mode, cw, ch; unsigned char c0, c1, c2, c3; };

/* Named constants, each proved by the assembly the C calls.
   video_mode: the order of the start-up menu's lines in GFXMODE.ASM (F1..F6 store 0..5) */
enum video_mode_no { VIDEO_CGA, VIDEO_EGA, VIDEO_VGA, VIDEO_TANDY, VIDEO_MCGA, VIDEO_VGA256 };   /* an enum: Turbo C++ 1.01
   gives the same bytes as with #define (proved by the gate) */
/* sound_dev: what SNDMENU.ASM stores for F5..F8 (music_set_device takes it as a device mask). It is a
   uint16 (sys.h): SND_NONE is 0x8000, an unsigned constant under Turbo C; with an int16 the
   host would compare it with 32768 and never see "no sound". */
#define SND_NONE     0x8000     /* F5: no sound */
#define SND_SPEAKER  0          /* F6: PC speaker */
#define SND_ADLIB    1          /* F7 */
#define SND_MT32     4          /* F8: an MPU-401 MIDI device */
/* joy_test()'s result bits and the input byte cmd (JOYKEY.ASM, _joy_stick_bits) */
enum joy_bits { JOY_UP = 1, JOY_DOWN = 2, JOY_LEFT = 4, JOY_RIGHT = 8, JOY_FIRE = 0x10 };
/* key_down()'s argument: a keyboard scan code (JOYKEY.ASM's key table is indexed by it) */
#define SCAN_ESC     1
#define SCAN_P       0x19
#define SCAN_CTRL    0x1D
#define SCAN_F       0x21
#define SCAN_F1      0x3B
#define SCAN_F2      0x3C
#define SCAN_F3      0x3D
#define SCAN_F4      0x3E
#define SCAN_F5      0x3F
#define SCAN_F10     0x44

/* s_obj.mode (from the handler table blt_mp_op_jt in GFXBLTMP.ASM): the raster operation in the low
   byte, flags above it that the blitter clears after use */
#define BLT_COPY    0
#define BLT_MASKN   2       /* masked copy, mask inverted */
#define BLT_OR      3
#define BLT_AND     4
#define BLT_XOR     5
#define BLT_MASK    6       /* masked copy */
#define BLT_SYADD   0x100   /* add the word after the record to source y */
#define BLT_SXHALF  0x200   /* source x + 1 byte (half a cell) */
#define BLT_DXHALF  0x400   /* destination x + 1 byte */

/* the level files of a world (STARTUP's levelfiles; world_load, buffers_alloc) */
#define LEVELS_PER_WORLD 15     /* records in D1.DEC and D1.BUM: 2 + 15 * 0x32C = 0x2F96, 2 + 15 * 0xC2 = 0xB60 */
#define LEVFILE_HDR 2           /* bytes before the first record of D1.DEC and D1.BUM (not read) */
#define PAV_HDR     6           /* bytes before the pixels of the D1.PAV tile sheet (not read) */
#define PIC_HDR     0x63        /* bytes before the pixels of a picture: a struct s_pal */

/* a picture header with its palette, 0x63 bytes (PIC_HDR): the first 0x63 bytes of every
   picture file (.VEC: title, password, score screens ...; the pixels follow at + PIC_HDR, see
   GAME's `iobuf + PIC_HDR`) and one entry of the palette table (all_paltab, palette_table_set;
   palette_entry_ofs in GFXMODE.ASM indexes it by n * 0x63). STARTUP's pals is the game's own.
   hdr: 0x23 bytes no code reads (neither the C files nor the palette routines in GFXMODE.ASM).
   map: the 16 EGA palette registers (palette_store_ega/palette_apply_ega, + 0x23; the C files
   fill it from the ega_map_* tables in EGA mode). rgb: 16 VGA DAC triples (palette_store_vga/
   palette_apply_vga, + 0x33; pal_set writes 6-bit values, nibble << 3). */
struct s_pal { char hdr[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };

/* Sound effects: what the game code passes to sfx_play. Two number spaces (SFX.C, sfx_out): on the
   PC speaker and the AdLib the number is a case of sfx_out's switch (SFX_*); on the MT-32 it is an index
   into the table drums[] (SFXM_*). Named after the handlers that play them; the numbers that only tables
   hold (tile and wall animations' sounds) are not named. */
#define SFX_LONGHOP     2       /* ball_longhop_left, ball_longhop_right */
#define SFX_FALL        3       /* a long falling tone: every death (SFXM_DEATH), and the teleport, landing on TILE_EXIT and map_enter_level (SFXM_TELEPORT) */
#define SFX_TILE_DROP   4       /* step_down_key: the down key on TILE_DROP (the MT-32 plays SFXM_BOUNCE) */
#define SFX_HOP         8       /* step_hop_left_8, step_hop_right_9 */
#define SFX_ALL_ITEMS   0x0B    /* item_collect: the last item (the exit opens); step_sound_b */
#define SFX_ITEM        0x0E    /* item_collect: any other item; step_sound_e */
#define SFX_WALL_BUMP   0x0F    /* ball_wall_l_end, ball_wall_r_end */
#define SFX_WALL_OPEN   0x11    /* wall_open_step */
#define SFX_BOUNCE      0x14    /* ball_rise_end, ball_stay_down, ball_up_path, ball_land_nokey */
#define SFX_FLY_END     0x15    /* ball_fly_l_end, ball_fly_r_end */
#define SFXM_BOUNCE     9       /* MT-32: with SFX_BOUNCE and SFX_TILE_DROP */
#define SFXM_DEATH      0x0D    /* MT-32: ball_fall_off, mon_check_catch and the kill steps (the speaker plays SFX_FALL) */
#define SFXM_WALL_OPEN  0x0E    /* MT-32: with SFX_WALL_OPEN */
#define SFXM_ITEM       0x21    /* MT-32: with SFX_ITEM */
#define SFXM_LONGHOP    0x26    /* MT-32: with SFX_LONGHOP */
#define SFXM_TELEPORT   0x28    /* MT-32: the teleport, landing on TILE_EXIT, map_enter_level (the speaker plays SFX_FALL) */
#define SFXM_FLY_END    0x2A    /* MT-32: with SFX_FLY_END; ball_rise_end plays it with SFX_BOUNCE */
#define SFXM_WALL_BUMP  0x2B    /* MT-32: with SFX_WALL_BUMP */
#define SFXM_ALL_ITEMS  0x2C    /* MT-32: with SFX_ALL_ITEMS */
#define SFXM_HOP        0x2F    /* MT-32: with SFX_HOP */

/* The board: 8 columns by 6 rows of cells, numbered row by row from the top left. Proved by struct
   s_level's arrays, by the steps of 8 to the cell above or below, by ball_teleport's wrap at 30h and by
   ball_land (a ball with nothing under it in the last row falls off the board). */
#define BOARD_COLS      8
#define BOARD_CELLS     0x30
#define BOARD_LAST_ROW  (BOARD_CELLS - BOARD_COLS)  /* 28h: the first cell of the bottom row */
#define BOARD_LAST_COL   (BOARD_COLS - 1)            /* 7: column_of_ball and the monster's column in the rightmost column */
#define MONSTER_NONE    0xFF    /* monster_cell_ix (from s_level.moncell) of a level without a monster: every monster routine tests it first */
/* The ball's path numbers (g_path, done_path_no, ball_set_path), only those with an end handler of their own
   in ball_after_path[] (GAME.C); the 45 paths that end in ball_land are moves and stay numbers. */
#define PATH_HOP_L      1       /* set by ball_hop_left when nothing is in the way (wallpath_01 keeps it) */
#define PATH_HOP_R      2       /* set by ball_hop_right, as PATH_HOP_L */
#define PATH_RISE       3       /* ends in ball_rise_end */
#define PATH_FALL       4       /* set by ball_fall */
#define PATH_REST       5       /* ends in ball_rest_wait */
#define PATH_RISE_BUMP   6       /* set by ball_up_path on the top row; tilefx gives it under most tiles: the ball bumps and comes down */
#define PATH_RISE_BLOCK 7       /* tilefx gives it under a TILE_BLOCK */
#define PATH_HOP8_L     8       /* set by ball_hop_left_8 when nothing is in the way (wallpath_08 keeps it) */
#define PATH_HOP9_R     9       /* set by ball_hop_right_9, as PATH_HOP8_L */
#define PATH_HANG       0x0A    /* ends in ball_hang_end */
#define PATH_HANG_WAIT  0x0B    /* ends in ball_hang_wait */
#define PATH_UNHANG     0x0C    /* ends in ball_unhang_end */
#define PATH_STAY_DOWN  0x0D    /* set by ball_stay_down; ends in ball_on_keys */
#define PATH_TELEPORT   0x0E    /* set by ball_enter_teleport; ends in ball_teleport */
#define PATH_RISE_B     0x0F    /* set by ball_teleport; ends in ball_rise_end, as PATH_RISE */
#define PATH_BURST      0x10    /* ends in ball_burst_end (so does PATH_BURST_UP) */
#define PATH_HOP_L_STOP 0x12    /* set by ball_hop_left in column 0, or at a wall that stops the ball */
#define PATH_HOP_R_STOP 0x13    /* set by ball_hop_right in the last column, or at a wall that stops it */
#define PATH_HOP8_L_STOP 0x14   /* set by ball_hop_left_8 in column 0, or at a wall that stops the ball */
#define PATH_HOP9_R_STOP 0x15   /* set by ball_hop_right_9 in the last column, or at a wall that stops it */
#define PATH_HOP_L_BLOCK 0x16   /* set by ball_hop_left beside a TILE_BLOCK */
#define PATH_HOP_R_BLOCK 0x17   /* set by ball_hop_right beside a TILE_BLOCK */
#define PATH_HOP8_L_BLOCK 0x18  /* set by ball_hop_left_8 beside a TILE_BLOCK */
#define PATH_HOP9_R_BLOCK 0x19  /* set by ball_hop_right_9 beside a TILE_BLOCK */
#define PATH_LHOP_L     0x1A    /* set by ball_longhop_left when both cells to the left are free */
#define PATH_LHOP_R     0x1B    /* set by ball_longhop_right, as PATH_LHOP_L */
#define PATH_LIFT_WAIT  0x1C    /* ends in ball_lift_wait */
#define PATH_LIFT_UP    0x1D    /* set by ball_lift_up when the cell above is free; ends in ball_lift_move_end */
#define PATH_LIFT_DOWN  0x1E    /* set by ball_lift_down, as PATH_LIFT_UP */
#define PATH_LIFT_LEFT  0x1F    /* set by ball_lift_left */
#define PATH_LIFT_RIGHT 0x20    /* set by ball_lift_right */
#define PATH_WALL_L     0x21    /* wallpath_01 gives it for walls 8 and 0Dh; ends in ball_wall_l_end */
#define PATH_WALL_R     0x22    /* wallpath_02 gives it for the same walls; ends in ball_wall_r_end */
#define PATH_STUCK_R    0x23    /* set by ball_wall_r_end on a wall other than WALL_BOUNCE; ends in ball_stuck_r_wait */
#define PATH_STUCK_L    0x24    /* set by ball_wall_l_end, as PATH_STUCK_R; ends in ball_stuck_l_wait */
#define PATH_FLY_L      0x25    /* set by ball_left_25; ends in ball_fly_l_end, which sets it again */
#define PATH_FLY_R      0x26    /* set by ball_right_26; ends in ball_fly_r_end */
#define PATH_FLY_L_STOP 0x27    /* set by ball_fly_l_end in column 0, or at a wall that stops the ball */
#define PATH_FLY_R_STOP 0x28    /* set by ball_fly_r_end in the last column, or at a wall that stops it */
#define PATH_FLY_L_BLOCK 0x29   /* set by ball_left_25 beside a TILE_BLOCK */
#define PATH_FLY_R_BLOCK 0x2A   /* set by ball_right_26 beside a TILE_BLOCK */
#define PATH_BURST_UP   0x2C    /* tilefx gives it under TILE_KILL_A and tile 1Eh; ends in ball_burst_end */
#define PATH_FELL_OFF   0x2D    /* set by ball_fall_off; ends in ball_fell_off_end */
#define PATH_DYING      0x2E    /* set by the kill steps; ends in ball_dying_step */
#define PATH_UP_CRUMBLE 0x2F    /* set by ball_go_up on TILE_CRUMBLE; ends in ball_up_path */
#define PATH_EXIT       0x30    /* ends in ball_exit_end */
#define PATH_FLY_L_END  0x32    /* set by ball_fly_l_end on down or fire, with SFX_FLY_END */
#define PATH_FLY_R_END  0x33    /* set by ball_fly_r_end, as PATH_FLY_L_END */
#define PATH_LHOP_L_STOP2 0x34  /* set by ball_longhop_left: the board's edge or a wall (wallpath_1a2) after one cell */
#define PATH_LHOP_R_STOP2 0x35  /* set by ball_longhop_right, as PATH_LHOP_L_STOP2 (wallpath_1b2) */
#define PATH_LHOP_L_BLOCK2 0x36 /* set by ball_longhop_left: a TILE_BLOCK two cells to the left */
#define PATH_LHOP_R_BLOCK2 0x37 /* set by ball_longhop_right: a TILE_BLOCK two cells to the right */
#define PATH_LHOP_L_STOP1 0x38  /* set by ball_longhop_left: the board's edge or a wall (wallpath_1a1) at once */
#define PATH_LHOP_R_STOP1 0x39  /* set by ball_longhop_right, as PATH_LHOP_L_STOP1 (wallpath_1b1) */
#define PATH_LHOP_L_BLOCK1 0x3A /* set by ball_longhop_left: a TILE_BLOCK in the next cell to the left */
#define PATH_LHOP_R_BLOCK1 0x3B /* set by ball_longhop_right: a TILE_BLOCK in the next cell to the right */
#define PATH_BOUNCE_VAR1 0x3C   /* set by ball_bounce in place of path 0 (the plain bounce) when mon_roll is above EBh */
#define PATH_BOUNCE_VAR2 0x3D   /* ... above D7h */
#define PATH_BOUNCE_VAR3 0x3E   /* ... above C3h */
#define PATH_BOUNCE_VAR4 0x3F   /* ... above AFh */
/* Tile numbers (s_level.tile[], and g_tileu, the tile under the ball), only those a handler proves:
   the others stay numbers in the code. */
#define TILE_NONE       0       /* no tile: ball_land lets the ball fall */
#define TILE_DROP       2       /* step_down_key: the down key starts its drop animation, then ball_land lets the ball fall */
#define TILE_REST       3       /* ball_land: ball_land_rest, the keys are read only every third landing */
/* Tiles 5, 6, 13h-15h, 17h, 18h and 1Eh: no code compares them. What they do is in the tables
   (tilemove, tilemove_l and tilemove_r give the same move whatever the key; tilefx for 1Eh); the names
   come from that and from the tile's picture drawn by tools/tilesheet.py, and are this header's own. */
#define TILE_RAMP_L     5       /* a ramp rising to the right: the ball always hops left off it */
#define TILE_RAMP_R     6       /* a ramp rising to the left: the ball always hops right */
#define TILE_CARRY      0x0A    /* ball_land_keys: with no key the ball hops on the way it was going, or back from
                                   where it was stopped (ball_end_tile0a, tile0a_next_move[path]); name chosen */
#define TILE_BLOCK      0x0B    /* mon_think: shuts the monster's way sideways; the ball takes the *_BLOCK paths beside it (name chosen). In no shipped level: src/game/README.md */
#define TILE_CLIMB      0x0E    /* above the ball: ball_rise_end and ball_land_nokey go up to it, not bounce */
#define TILE_TELEPORT   0x0F    /* ball_enter_teleport; ball_teleport moves the ball to the next one */
#define TILE_CRUMBLE    0x11    /* its bounce animation (tasel_bounce[11h] = 2Bh) leaves TILE_NONE, its jump animation
                                   (2Ah) leaves it; ball_go_up leaves it by PATH_UP_CRUMBLE (name chosen) */
#define TILE_KILL_A     0x12    /* ball_stay_down: the ball bursts (ball_burst_end) */
#define TILE_SPRING     0x13    /* four coil-like columns: the ball always goes up (ball_go_up) */
#define TILE_LAUNCH_L   0x14    /* a plank with an arm raised at the right: always the long hop left */
#define TILE_LAUNCH_R   0x15    /* its mirror image: always the long hop right */
#define TILE_LIFT       0x16    /* ball_land starts the lift (ball_lift_start); the ball_lift_* handlers test it */
#define TILE_TILT_L     0x17    /* a plank tilted up to the right: the ball always hops left */
#define TILE_TILT_R     0x18    /* tilted the other way: always hops right */
#define TILE_OPEN       0x19    /* cell_has_tile: counts as no tile, like TILE_NONE */
#define TILE_KILL_BELOW 0x1E    /* points on its underside: tilefx gives PATH_BURST_UP to a ball rising under it */
#define TILE_KILL_B     0x1F    /* ball_stay_down: the ball bursts, as on TILE_KILL_A */
/* Wall numbers (s_level.wall[]: the wall at the right edge of a cell) and item numbers (s_level.item[]), only
   those a handler proves */
#define TILE_EXIT       0x20    /* the open exit: item_collect's animation 59h on exitsquare leaves it; tilemove[20h] is
                                   PATH_EXIT; ball_land plays the teleport sound on it */
/* Walls. Only the numbers the code compares have a use; the others are proved by the tables alone (the
   wallpath_* tables: which move passes; the wasel_* tables and wallanims[]: the number the wall has after
   the ball met it) and are named here to read the level data. No code names WALL_PASS_*, WALL_ONEWAY_*,
   WALL_BREAK_* or WALL_HOLD: they are this header's own. */
#define WALL_PASS_3     2       /* lets the hop, the fly and the long hop through; each meeting turns it into WALL_PASS_2 */
#define WALL_PASS_2     3       /* the same, and becomes WALL_PASS_1 */
#define WALL_PASS_1     4       /* the same, and becomes wall 1, which stops every move and stays */
#define WALL_GATE       5       /* wall_match_check: queued to open when one kind of match wall is left (name chosen) */
#define WALL_ONEWAY_L   6       /* lets the ball through to the left only, and stays */
#define WALL_ONEWAY_R   7       /* lets the ball through to the right only, and stays */
#define WALL_BOUNCE     8       /* ball_wall_l_end, ball_wall_r_end: the ball bumps and flies back; the other wall with
                                   these paths, 0Dh, holds the ball (PATH_STUCK_*) until the down key */
#define WALL_BREAK_3    9       /* stops the ball and becomes WALL_BREAK_2 */
#define WALL_BREAK_2    0x0A    /* stops the ball and becomes WALL_BREAK_1 */
#define WALL_BREAK_1    0x0B    /* stops the ball and becomes no wall */
#define WALL_KILL       0x0C    /* step_wall_left_kill, step_wall_right_kill: touching it kills */
#define WALL_HOLD       0x0D    /* PATH_WALL_L/R, then PATH_STUCK_L/R: holds the ball until the down key */
#define WALL_MATCH_FIRST 0x0E   /* wall_match_check: walls 0Eh to 11h are the kinds it compares; a hit turns each into
                                   the next and 11h into 0Eh (wallanims) */
#define WALL_MATCH_END  0x12    /* one past the last of them */
#define WALL_STOP_THIN  0x12    /* the same number, as a wall of the level data (12 cells in 5 levels): stops every move
                                   and stays, as wall 1 does (wallpath_*; wasel_* give it animation 0Fh, whose newval is
                                   12h); drawn as a short thin bar. No code names it: the header's own */
#define WALL_OPEN       0x13    /* cell_has_wall: counts as no wall, like 0 */
#define ITEM_UNCOUNTED  1       /* item_collect: scored like any item, not counted among the level's items */
#define ITEM_LIFE       0x23    /* item_score: one more ball; item_collect does not count it among the level's items */
#define ITEM_BONUS_A    0x2F    /* item_score: 2616h more points */
#define ITEM_BONUS_B    0x30    /* item_score: C256h more points */

/* a level's board, 0xC2 bytes: one record per level in the world's D1.BUM (D2.BUM ...),
   LEVELS_PER_WORLD of them after a LEVFILE_HDR-byte header in bumbufv0 (bumtab80 points to the
   first, cur_bum to the current one); level_copy copies the current one into buf_board (GAME,
   DS:A0E4, 194 bytes), which level_now (DS:A0D8) points to and play changes.
   tile, wall, item: the 6 x 8 board, cell = row * 8 + column (0: empty); startcell and exitcell
   are the ball's start and the exit cell + 1 (0: cell 0), nitems the items to collect.
   moncell is the monster's start cell + 1 (0: no monster; monster_cell_ix = moncell - 1,
   0xFF tested as absent); it is drawn with the_mon_spr (mon_spr), walks cell to cell on the path
   scripts monpaths[g_monpath_cur] (mon_set_path, mon_path_step), path being its first one, and kills the ball on
   contact (mon_check_catch: monster_caught_flag, ball_caught). monturn (cur_mon_odds0): where it could go on, a random byte
   (mon_roll, rnd_word) below it makes it turn instead (mon_try_up..mon_try_right). monkind picks its
   sprites (sprite_of_mon = monsprbase[monkind - 1], counted from 1; read from cur_bum only, level_copy
   does not copy it). pad: the last 0x2B bytes, which no code reads or writes. */
struct s_level { unsigned char tile[BOARD_CELLS], wall[BOARD_CELLS], item[BOARD_CELLS], startcell, exitcell, nitems, moncell, path, monturn, monkind, pad[0x2B]; };

/* a level's scenery (decor), 0x32C bytes: one record per level in the world's D1.DEC (D2.DEC ...),
   LEVELS_PER_WORLD of them after a LEVFILE_HDR-byte header in decbuf60 (boardsr0 points to the
   first, curlvl10 to the current one).
   pal: the level's 16 colours, 0x0RGB words stored big-endian (pal_from_level swaps the bytes into
   game_pal); pal_level_apply loads it only if colour 14 is not 0. copy_protect overwrites it.
   bg: the background behind the board, bg[x][y / 2][layer] for x in 0..19 (16-pixel columns) and
   y in 0..25 (8-pixel text rows, 16-pixel cells): a tile number + 1 of the D1.PAV tile sheet
   (ptr_tiles; 0: none). If bg[x][y][0] is above 240, layers 1 .. 250 - bg[x][y][0] are drawn
   instead (bgcell_draw, board_draw_bg). */
struct s_decor { uint16 pal[16]; unsigned char bg[20][13][3]; };

/* The small records every file defined alike (copies were textually identical) */
struct s_pt { int16 x, y; };                    /* a screen point */
/* what bouncing on a tile does, per tile type (tilefx, ball_up_path): bounce is the ball's
   movement script (ball_set_path: g_path, ballpaths[bounce]), anim the tile's animation (tileanim_start:
   tileanims[anim]; 0 none) */
struct s_tilefx { unsigned char bounce, anim; };
/* a sound effect on a MIDI device (drums, sfx_out): midi_drum_on sends note-on 99h (channel
   10, General MIDI percussion) with this note number and velocity */
struct s_drum { unsigned char note, vel; };
struct s_anim { unsigned char newval, pad; unsigned char *script; };      /* an animation (tileanims: tile grid, wallanims: wall grid): the value the cell takes, the frame script */
struct fileent { char *name; unsigned char drive; char pad; int32 size; };  /* a data file: name, its drive letter ('z': none), size */
struct s_path { unsigned char n, flip; void *steps; };     /* a movement script: n steps of 3 bytes (frame, dx, dy); flip negates dx */
/* a sprite to draw (txt_sprite, the_mon_spr, hud_icons; SPRITES's sprite_list_prep_far): at (x, y), sprite spr of the far
   pointer table bank; flip draws it mirrored; pad holds the engine's flag byte (0x0B),
   the sprite data pointer (0x0C) and two header words (0x10); hx, hy is the hotspot (likely).
   The engine also writes past 0x18, so the blocks behind it are larger.
   The flag bits at 0x0A, as SPRITES's EGA/VGA code tests them: shown (80h): drawn at all, a
   sprite with it clear is skipped (also the CGA and Tandy culls); swap23 (40h): ega_spr_draw takes
   the plane patterns 1, 2, 8, 4 for 1, 2, 4, 8: planes 2 and 3 change places (other colours); flip
   (20h): mirrored about the hotspot, and sprite_list_prep_far mirrors the image; snap8 (01h): x is
   rounded to a byte column ((x + 4) & ~7). b1, b3, b4: the engine tests none of them; the game
   clears b3 and b4 at start. Seen on screen by poking a record in play: shown, swap23,
   snap8 (the drawn x steps by 8, not 4) and flip's placement (2 pixels left for the ball); the poked
   flip does not mirror the image itself (156 of 157 pixels as before): sprite_list_prep_far mirrors
   only a packed sprite (format byte bit 40h) as it unpacks it, its mirror path for plain images is
   dead code, and the game's one sheet, BUMSPJEU.BIN, holds no packed sprite (511 sprites, all
   format 00h on disk, 03h after sprite_bank_fixup). A packed copy made in memory is mirrored on screen. */
struct s_drawspr { int16 x, y, spr; FARFIELD bank; uint16 snap8:1, b1:2, b3:1, b4:1, flip:1, swap23:1, shown:1; char pad[9]; int16 hx, hy; };
struct s_hs { char *name; uint32 score; };                     /* a high-score entry */
struct s_animslot { unsigned char state, cell; unsigned char *script; unsigned char frame, pad; int16 dy, spr; };  /* an animation slot: 0 free / 1 running / 0xFF end of table; the grid cell; the frame script and current frame; y offset and sprite of the frame (bit 0x200: not drawn) */
/* Tables that every C source declares the same way (this block stood, word for word, in 13
   sources; no generated header can own these names, so they are declared here, in the one header kept by
   hand). */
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

/* Three step lists that are the ends of longer ones: path 0's steps (bsteps_00) run on into
   ball_reset_path, paths 1 and 2's into unstick_l_path and unstick_r_path. Each pair was two arrays
   that only DOS's layout joined; now one array (STEPS.C, declared in anim.h), and the name is the
   address inside it. Here, not in anim.h: tools/headermove.py writes that header. */
#define ball_reset_path ((int16 *)(bsteps_00 + 24))   /* the last 10 steps of bsteps_00 */
#define unstick_l_path  ((int16 *)(bsteps_01 + 54))   /* the last 4 steps of bsteps_01 */
#define unstick_r_path  ((int16 *)(bsteps_02 + 54))   /* the last 4 steps of bsteps_02 */

/* ball_path_handler calls pathsteps[g_path][step]
   with step up to 17 in a table of 17 handlers a path: the step runs on into the next path's row
   (session 3: step 17, the first handler of path g_path + 1). DOS lays the rows end to end, and so
   does the host, so the same handler runs; on the host the index is written as the flat one it is,
   so that it is defined C. Under Turbo C the original tokens (the gate proves the bytes). */
#ifdef __TURBOC__
#define PATHSTEP(path, step) pathsteps[path][step]
#else
#define PATHSTEP(path, step) ((&pathsteps[0][0])[(path) * 17 + (step)])
#endif

#endif
