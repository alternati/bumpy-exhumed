"""The symbol names the play tools read by name. This file is in exhume.toml [rename] also, so
`make rename` carries a renamed variable or function into it (play_pretty read dn1 by name and
broke after dn1 -> slot_next1); the tools take every symbol name from here, not from string literals. The keys (upper case)
are stable: a rename changes only the quoted value (lower-case keys were renamed too)."""
# ball and board (DS variables, from symbols.tsv)
PATH = 'fl1'                            # the ball's path
CELL = 'cell_ix'                    # the ball's cell
TILE_UNDER = 'g_tileu'                    # the tile under the ball
PATH_STEP = 'cur_path_step_ch'  # the step number in the path
PHASE = 'phase'                        # toggled once a main-loop pass (mon_path_step)
TILE_FRAME = 'slot_next0'              # the tile-animation frame byte just read
WALL_FRAME = 'slot_next1'              # the wall-animation frame byte just read
WALL_CELL = 'b_wanim_square'                          # the cell whose wall was looked up
WALL = 'the_wall'                  # the wall cell_get_wall looked up
# functions (symbols.tsv 0000:XXXX)
LOOP_A = 'mon_think'                # called once a main-loop pass: the hold point
LOOP_B = 'mon_check_catch'    # called right after it: step_loop's second point
COPY_PROTECT = 'copy_protect'
HOP_LEFT = 'ball_hop_left'
MAIN = 'main'                          # the call stack's outermost C function (frames.chain)
# Quoted words in tools/*.py that are symbols.tsv names but not lookups (controls/rename.sh skips
# them): a level record's field (bumdec) and a file mode
NOT_LOOKUPS = ('exit', 'wb')
