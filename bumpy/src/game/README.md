# game/: the game in C

What is said here is read from the code and the tables, each with the place that shows it. What a thing
is *for* in play is an inference and is marked "(inferred)". Names are ours (src/README.md).

## Files

| file | holds |
| --- | --- |
| `STARTUP.C` | `main`, start-up and shutdown, buffers, palettes, text helpers. File A of the original. |
| `GLOBALS.C` | every variable of the game (one `_BSS` block; a name sets a variable's place: `make rename`). |
| `GAME.C` | the level loop, the frame, the keys, the ball's path handlers, the board, loading, menu, map, end screens. |
| `BALLMOVE.C`, `MONSTER.C`, `GFXSETUP.C`, `HISCORE.C` | code-only parts of GAME.C's subject, cut by us. |
| `STEPS.C` | the path data of the ball and the monster, the password entry, the HUD. File C of the original. |
| `PATHSTEP.C`, `BOARDFX.C` | code-only: the step handlers, and what the ball does to the board (cut by us). |
| `GAMEDAT1.C`, `GAMEDAT2.C` | data only: animations, their selectors and sounds, wall paths, frame tables. |
| `ANIMSLOT.ASM` | the animation slot records; assembly because of one alignment byte (its header). |

Each file's header says what it offers and needs, how sure its boundary is, and (the `Neighbours:` line,
written by `tools/neighbours.py`) which files it uses and which use it.

## The board

- 8 columns by 6 rows, 48 cells (`BOARD_COLS`, `BOARD_CELLS`). A level (`struct s_level`) has three
  48-byte grids, `tile[]`, `wall[]`, `item[]`, the number of items, the exit cell and the monster's cell.
- A **tile** is the platform in a cell; the ball stands on the tile of its own cell and meets the tile of
  the cell above when it goes up. A **wall** is on the edge between a cell and its right neighbour:
  `wall[i]` is cell i's right edge, so the left edge of cell i is `wall[i - 1]` (ball_hop_left reads
  `cell_ix - 1`, ball_hop_right `cell_ix`). An **item** lies in a cell and is collected on entering it.
- The numbers with a name are in `include/bumpy.h` (`TILE_*`, `WALL_*`, `ITEM_*`), each with its proof.

## Paths: how the ball moves

- The ball is always on a **path**: a numbered list of steps (`bpath_*`/`bsteps_*` in STEPS.C; 65 path
  numbers). `ball_set_path(n)` starts one; a step moves the sprite and may call a step handler of
  PATHSTEP.C (a sound, a key mask, an animation, a move of one cell).
- When a path ends, `ball_after_path[path]` (GAME.C) is called: `ball_land` for most, a handler of its
  own for the rest (`PATH_RISE`, `PATH_HANG`, `PATH_TELEPORT`, `PATH_EXIT` ...).
- `ball_land` falls if there is no tile (or a drop animation is running), else reads the keys, and the
  tile under the ball decides the move: `tilemove_l[tile]` with the left key, `tilemove_r[tile]` with the
  right key, `tilemove[tile]` with none. An entry is a move code for `ball_do_move` (0 bounce, 1/2 hop
  left/right, 3 up, 8/9 the second hop, 1Ah/1Bh the long hop, anything else a path number). On most tiles
  the three tables give hop left, hop right and bounce; the tiles below with "whatever the key" have the
  same entry in all three.
- Every sideways move has a free path, a `*_STOP` path (the board's edge, or a wall that stops it) and a
  `*_BLOCK` path (a `TILE_BLOCK` in the next cell). The move's `wallpath_*` table (GAMEDAT2.C), indexed by
  the wall number, gives the free path or the stop path.
- Going up, `tilefx[tile above].bounce` is the path: `PATH_RISE` (nothing above: one cell up),
  `PATH_RISE_BUMP` (most tiles), `PATH_HANG` under `TILE_CLIMB`, `PATH_BURST_UP` under a killing tile.

## Tiles, as the code and tables show them

| tile | name | shown by |
| --- | --- | --- |
| 0 | `TILE_NONE` | ball_land lets the ball fall |
| 2 | `TILE_DROP` | step_down_key: the down key starts its drop animation, then the ball falls |
| 3 | `TILE_REST` | ball_land_rest: keys read every third landing; `tilemove[3]` is `PATH_REST` |
| 5, 6 | `TILE_RAMP_L`, `TILE_RAMP_R` (picture: ramps) | `tilemove*`: hop left (5), hop right (6), whatever the key (inferred: conveyors) |
| 0Ah | `TILE_CARRY` | with no key the ball hops on the way it was going (tile0a_next_move) |
| 0Bh | `TILE_BLOCK` | shuts the monster's way sideways; the ball takes the `*_BLOCK` paths beside it |
| 0Eh | `TILE_CLIMB` | above the ball: it goes up to it and hangs |
| 0Fh | `TILE_TELEPORT` | ball_enter_teleport; ball_teleport moves the ball to the next one |
| 11h | `TILE_CRUMBLE` | its bounce animation leaves `TILE_NONE`; with no key `tilemove` gives path 11h, not read |
| 12h, 1Fh | `TILE_KILL_A`, `TILE_KILL_B` | ball_stay_down: the ball bursts; `tilemove*` give `PATH_BURST` whatever the key |
| 13h, 19h | `TILE_SPRING` (picture: four coils), `TILE_OPEN` | `tilemove*`: up, whatever the key; 19h counts as no tile for cell_has_tile |
| 14h, 15h | `TILE_LAUNCH_L`, `TILE_LAUNCH_R` (picture: a plank with a raised arm) | `tilemove*`: long hop left (14h), right (15h), whatever the key |
| 16h | `TILE_LIFT` | ball_lift_start and the ball_lift_* handlers |
| 17h, 18h | `TILE_TILT_L`, `TILE_TILT_R` (picture: tilted planks) | `tilemove*`: hop left (17h), right (18h), whatever the key |
| 1Eh | `TILE_KILL_BELOW` (picture: points underneath) | `tilefx` gives `PATH_BURST_UP` under it |
| 20h | `TILE_EXIT` | the open exit: the last item's animation on the exit cell leaves it; `tilemove*` give `PATH_EXIT` |

## Walls

| wall | name | shown by (wallpath_*, wasel_*, wallanims[]) |
| --- | --- | --- |
| 1 | (no name) | stops every move and stays |
| 2, 3, 4 | `WALL_PASS_3/2/1` | let the hop, fly and long hop through; each meeting turns 2 into 3, 3 into 4, 4 into 1 |
| 5 | `WALL_GATE` | opens when one kind of match wall is left (wall_match_check, wall_open_step) |
| 6, 7 | `WALL_ONEWAY_L/R` | pass to the left only, to the right only |
| 8 | `WALL_BOUNCE` | the ball bumps and flies back (ball_wall_l_end, ball_wall_r_end) |
| 9, 0Ah, 0Bh | `WALL_BREAK_3/2/1` | stop the ball; 9 becomes 0Ah, 0Ah becomes 0Bh, 0Bh becomes no wall |
| 0Ch | `WALL_KILL` | touching it kills (step_wall_left_kill, step_wall_right_kill) |
| 0Dh | `WALL_HOLD` | holds the ball (`PATH_STUCK_*`) until the down key |
| 0Eh-11h | `WALL_MATCH_FIRST`..`END` | each hit turns one into the next, 11h into 0Eh; when all on the board are alike the gates open |
| 12h | (no name) | stops the ball and stays; what else it does was not read |
| 13h | `WALL_OPEN` | lets every move through and becomes no wall; counts as no wall for cell_has_wall |

## Items, the exit, the monster

- item_collect: every item scores 250; `ITEM_BONUS_A` and `ITEM_BONUS_B` score 9,750 and 49,750 more,
  `ITEM_LIFE` gives a ball. `ITEM_LIFE` and `ITEM_UNCOUNTED` do not count towards the level's items; when
  the count reaches 0 the exit cell's animation runs and the exit opens.
- The monster (MONSTER.C) moves cell by cell on its own paths (`mpath_*`); mon_think picks a direction among
  the open ones; mon_check_catch tests its box against the ball's.
- Sound effects are `sfx_play(n)`; two number spaces, `SFX_*` (speaker, AdLib) and `SFXM_*` (MT-32 drum).

## What the shipped levels use (tools/levelstats.py, the nine D?.BUM files)

The only writes into the grids are the level's load (GAME.C) and an animation's end value (BOARDFX.C), so a
number that is in no level and is no animation's end value never exists in play.

- Tiles in the levels: 1-3, 5-0Ah, 0Ch-16h, 19h-1Fh. **`TILE_BLOCK` (0Bh) is in no level and no animation
  leaves it:** the `*_BLOCK` paths, mon_think's two tests and ball_unhang_end's test of it cannot happen
  with these levels. Tiles 17h, 18h, 20h, 21h come only from animations; tile 4 from neither.
- Walls in the levels: 1-13h, and 15h in two cells. Wall 15h is past the tables' 20 filled entries: the
  wallpath_* tables give 0 for it, which is the plain bounce (the ball is stopped), and wasel_* give no
  animation.
- Items in the levels: 1-30h. `ITEM_UNCOUNTED` is in three cells, `ITEM_LIFE` in 34, the two bonus items
  in 19 and 8.

## Open questions

- Tiles 5, 6, 13h-15h, 17h, 18h and 1Eh are named from the tables and their pictures (`tools/tilesheet.py`
  draws every tile and item from the sprite bank into build/); no code compares them. Tile 21h (a saucer
  like the open exit 20h without its top; left by animations 5Ch-5Fh, not read) has no name.
  Walls are sprites too: a wall frame's number + F1h (`wallanim_render`), so the tool draws them:
  upright bars, 16 pixels wide. Wall 12h is `WALL_STOP_THIN`, a short thin bar that stops every move and stays.
  The pictures agree with the older names: tile 0Bh is a 32 x 32 crate, 12h and 1Fh carry points, 0Fh is a
  device, 3 drips. Bounce path 2Bh (`tilefx` under tiles 5, 6, 14h, 15h) was not read.
- The per-tile sound tables (`hopsnd_*`, `bouncesnd_*`, `upsnd_*`, `wallsnd_*`) and the animation selectors
  (`tasel_*`, `wasel_*`) hold sound and animation numbers as numbers.
- Which of GAMEDAT1, GAMEDAT2 and ANIMSLOT were files of the original is not proved (their headers).
