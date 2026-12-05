/* bumpy.h: the structs shared by the C files (readability pass). Each canonical
   definition was reconciled by tools/structrec.py from the files' own copies; the specs are
   in map/structs. Data pointers are far by default (compact model). */
#ifndef BUMPY_H
#define BUMPY_H

/* a blit descriptor (T0203's blitdesc), 0x26 bytes, read by blt_setup/blt_set_ptrs (S0AB9B.ASM). It copies
   a cw x ch rectangle, in cells of 16 x 8 pixels, from (sx, sy) of the source to (x, y) of the
   destination. The four entry points pick the ends:
     blit_mem_to_mem  memory img -> memory dst        blit_mem_to_page  memory img -> screen page dpage
     blit_page_to_mem  screen page spage -> memory dst  blit_page_to_page  screen page spage -> page dpage
   w/h and dstw/dsth are the source and destination sizes (strides; 0x14 x 0x19 for the screen).
   mode: the low byte picks the raster operation (0 copy, 2 and 6 masked copies, 3 OR, 4 AND, 5 XOR).
   The high flags are cleared after use: 0x200 source x + 1 byte, 0x400 destination x + 1 byte,
   0x100 adds the word at +0x26 to source y (past the record; cleared by `and 0FEh`, an original bug?).
   c0-c3: four colour numbers of the pattern the rectangle fill uses (likely). */
struct s_obj { int spage; void *img; int sx, sy, w, h, dpage; void *dst; int x, y, dstw, dsth, mode, cw, ch; unsigned char c0, c1, c2, c3; };

/* s_obj.mode (from the handler table blt_mp_op_jt in S0AB9D.ASM): the raster operation in the low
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

/* palette information (T0203's pals): a header, the 16-colour map, then 16 RGB triples */
struct s_pal { char pad[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };

/* a 0xC2-byte record (the array at DS:A0D8, T0203's bumtab80 and cur_bum point into such records):
   the 6 x 8 board. moncell is the monster's start cell + 1 (0: no monster; monster_cell_ix = moncell - 1,
   0xFF tested as absent); it is drawn with the_mon_spr (mon_spr), walks cell to cell on the path
   scripts monpaths[g_monpath_cur] (mon_set_path, mon_path_step), path being its first one, and kills the ball on
   contact (mon_check_catch: monster_caught_flag, ball_caught). monturn (cur_mon_odds0): where it could go on, a random byte
   (mon_roll, rnd_word) below it makes it turn instead (mon_try_up..mon_try_right). monkind picks its
   sprites (sprite_of_mon = monsprbase[monkind - 1], counted from 1). */
struct s_A0D8 { unsigned char tile[0x30], wall[0x30], item[0x30], startcell, exitcell, nitems, moncell, path, monturn, monkind, pad[0x2B]; };

/* a level record (boardsr0 points to the levels, curlvl10 to the current one): 16 words, then a
   20 x 13 grid of 3-byte cells; 0x32C bytes */
struct s_32C { unsigned w[16]; unsigned char m[20][13][3]; };

/* The small records every file defined alike (copies were textually identical) */
struct s_pt { int x, y; };                      /* a screen point */
/* what bouncing on a tile does, per tile type (tilefx, ball_up_path): bounce is the ball's
   movement script (ball_set_path: g_path, ballpaths[bounce]), anim the tile's animation (tileanim_start:
   tileanims[anim]; 0 none) */
struct s_tilefx { unsigned char bounce, anim; };
/* a sound effect on a MIDI device (drums, sfx_out): midi_drum_on sends note-on 99h (channel
   10, General MIDI percussion) with this note number and velocity */
struct s_drum { unsigned char note, vel; };
struct s_anim { unsigned char newval, pad; unsigned char *script; };      /* an animation (tileanims: tile grid, wallanims: wall grid): the value the cell takes, the frame script */
struct fileent { char *name; unsigned char drive; char pad; long size; };   /* a data file: name, its drive letter ('z': none), size */
struct s_path { unsigned char n, flip; void *steps; };     /* a movement script: n steps of 3 bytes (frame, dx, dy); flip negates dx */
/* a sprite to draw (txt_sprite, the_mon_spr, hud_icons; S0CEC's sprite_list_prep_far): at (x, y), sprite spr of the far
   pointer table bank; flip draws it mirrored (likely); pad holds the engine's flag byte (0x0B),
   the sprite data pointer (0x0C) and two header words (0x10); hx, hy is the hotspot (likely).
   The engine also writes past 0x18, so the blocks behind it are larger. */
struct s_xyz { int x, y, spr; void *bank; unsigned b0:3, b3:1, b4:1, flip:1, b6:1, b7:1; char pad[9]; int hx, hy; };
struct s_hs { char *name; unsigned long score; };              /* a high-score entry */
struct s_animslot { unsigned char state, cell; unsigned char *script; unsigned char frame, pad; int dy, spr; };   /* an animation slot: 0 free / 1 running / 0xFF end of table; the grid cell; the frame script and current frame; y offset and sprite of the frame (bit 0x200: not drawn) */
#endif
