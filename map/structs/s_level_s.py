KIND = 'struct'; TAG = 's_level'; HEADER = 'bumpy.h'
TEXT = r'''/* a level's board, 0xC2 bytes: one record per level in the world's D1.BUM (D2.BUM ...),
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
struct s_level { unsigned char tile[BOARD_CELLS], wall[BOARD_CELLS], item[BOARD_CELLS], startcell, exitcell, nitems, moncell, path, monturn, monkind, pad[0x2B]; };'''
