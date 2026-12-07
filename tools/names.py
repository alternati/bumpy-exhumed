"""The symbol names the play tools read by name. This file is in exhume.toml [rename] also, so
`make rename` carries a renamed variable or function into it (play_pretty read dn1 by name and
broke after dn1 -> slot_next1); the tools take every symbol name from here, not from string literals. The keys (upper case)
are stable: a rename changes only the quoted value (lower-case keys were renamed too)."""
# ball and board (DS variables, from symbols.tsv)
PATH = 'g_path'                            # the ball's path
CELL = 'cell_ix'                    # the ball's cell
TILE_UNDER = 'g_tileu'                    # the tile under the ball
PATH_STEP = 'cur_path_step_ch'  # the step number in the path
PHASE = 'phase'                        # toggled once a main-loop pass (mon_path_step)
TILE_FRAME = 'slot_next0'              # the tile-animation frame byte just read
WALL_FRAME = 'slot_next1'              # the wall-animation frame byte just read
WALL_CELL = 'b_wanim_square'                          # the cell whose wall was looked up
WALL = 'the_wall'                  # the wall cell_get_wall looked up
LEVEL_NOW = 'level_now'                # The pointer to the level record in play
MONSTER_CELL = 'monster_cell_ix'      # the monster's cell
ITEMS_LEFT = 'num_items'               # items still to take
EXIT_OPEN = 'exit_open_cur'            # 1 once the exit is open
BALL_OUT = 'ball_out_b0'               # 1 when the ball has left through the exit
FINISHED = 'g_finished_board'          # 1 when the level is finished
DEAD = 'balldead'                      # 1 when the ball is dead
MON_SPR = 'mon_spr'                    # The monster's sprite record (struct s_drawspr)
MODE_AVAIL = 'mode_avail'              # Six bytes, 1 = the video menu prints that mode's line
MENU_STRS = 'menu_mode_strs'           # the menu's six 15-byte lines
# functions (symbols.tsv 0000:XXXX)
LOOP_A = 'mon_think'                # called once a main-loop pass: the hold point
LOOP_B = 'mon_check_catch'    # called right after it: step_loop's second point
COPY_PROTECT = 'copy_protect'
HOP_LEFT = 'ball_hop_left'
MAIN = 'main'                          # the call stack's outermost C function (frames.chain)
# Quoted words in tools/*.py that are symbols.tsv names but not lookups (controls/rename.sh skips
# them): a level record's field (bumdec) and a file mode
NOT_LOOKUPS = ('exit', 'wb')

# _DATA words that hold page-flip and timer state, not game state: they differ between two
# sessions as a hold falls at another point of the page flip or the timer ticks (tracediff --names
# --clock skips them). In a TLINK map's publics: rect_queue's span holds the page table screen_pages/screen_pages_seg
# (A000h/A200h, swapped by each flip); tick_channels the 6 tick channels and the tick counters (54F6h on);
# draw_base_seg the draw page; blit_dst_seg and page_blit_req page segments (SPRITES, GFXTEXT).
CLOCK = ('rect_queue', 'tick_channels', 'tick_channels_ptr', 'tick_counters', 'draw_base_seg', 'blit_dst_seg', 'page_blit_req', '_StartTime',   # and the C runtime's start time
         'screen_pages_seg')   # The page segments (A000h/A200h) swap at each flip; compared by name only since
                               # frames.ds_symbols reads the publics another module refers to (no `idle` in the map)
VIDEO_MODE = 'video_mode'              # The mode the video menu chose, 0..5
ASM_PAIR = 'joy_stick_bits'    # Assembly functions without a frame that the menus call every
ASM_FAR = 'blit_page_to_page'  # pass; their hold points are of the kinds 'pair' and 'far-pair' (frames.hold_point)
ASM_EXITS = 'music_stop'       # Three rets, so three hold points; called when the title ends
MENU_RUN = 'menu_run'           # The main menu's loop, looked for on the call stack
# The frame tables of GAMEDAT1.C
TILE_FRAME0 = 'tileframe0'             # tile number -> its first animation frame
WALL_FRAME0 = 'wallframe0'             # wall number -> its first animation frame
TILE_FRAMES = 'frames'                 # the {dy, sprite} pairs of the tile animations
TILE_FRAME_PTRS = 'animframes'         # frame number -> a pair of TILE_FRAMES
WALL_FRAME_PTRS = 'wallframes'         # frame number -> a pair of the wall table
LEVEL_FILES = 'levelfiles'             # The level file table (STARTUP.C; tools/datafiles.py)
GAME_FILES = 'gamefiles'               # The game file table (GAME.C; tools/datafiles.py)
