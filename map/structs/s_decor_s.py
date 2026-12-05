KIND = 'struct'; TAG = 's_decor'; HEADER = 'bumpy.h'
TEXT = r'''/* a level's scenery (decor), 0x32C bytes: one record per level in the world's D1.DEC (D2.DEC ...),
   LEVELS_PER_WORLD of them after a LEVFILE_HDR-byte header in decbuf60 (boardsr0 points to the
   first, curlvl10 to the current one).
   pal: the level's 16 colours, 0x0RGB words stored big-endian (pal_from_level swaps the bytes into
   game_pal); pal_level_apply loads it only if colour 14 is not 0. copy_protect overwrites it.
   bg: the background behind the board, bg[x][y / 2][layer] for x in 0..19 (16-pixel columns) and
   y in 0..25 (8-pixel text rows, 16-pixel cells): a tile number + 1 of the D1.PAV tile sheet
   (ptr_tiles; 0: none). If bg[x][y][0] is above 240, layers 1 .. 250 - bg[x][y][0] are drawn
   instead (bgcell_draw, board_draw_bg). */
struct s_decor { unsigned pal[16]; unsigned char bg[20][13][3]; };'''
