KIND = 'struct'; TAG = 's_animslot'; HEADER = 'bumpy.h'
TEXT = r'''/* a sprite to draw (txt_sprite, the_mon_spr, hud_icons; SPRITES's sprite_list_prep_far): at (x, y), sprite spr of the far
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
struct s_animslot { unsigned char state, cell; unsigned char *script; unsigned char frame, pad; int16 dy, spr; };  /* an animation slot: 0 free / 1 running / 0xFF end of table; the grid cell; the frame script and current frame; y offset and sprite of the frame (bit 0x200: not drawn) */'''
