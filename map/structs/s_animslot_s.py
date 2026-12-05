KIND = 'struct'; TAG = 's_animslot'; HEADER = 'bumpy.h'
TEXT = r'''/* a sprite to draw (txt_sprite, the_mon_spr, hud_icons; S0CEC's sprite_list_prep_far): at (x, y), sprite spr of the far
   pointer table bank; flip draws it mirrored (likely); pad holds the engine's flag byte (0x0B),
   the sprite data pointer (0x0C) and two header words (0x10); hx, hy is the hotspot (likely).
   The engine also writes past 0x18, so the blocks behind it are larger. */
struct s_drawspr { int x, y, spr; void *bank; unsigned b0:3, b3:1, b4:1, flip:1, b6:1, b7:1; char pad[9]; int hx, hy; };
struct s_hs { char *name; unsigned long score; };              /* a high-score entry */
struct s_animslot { unsigned char state, cell; unsigned char *script; unsigned char frame, pad; int dy, spr; };   /* an animation slot: 0 free / 1 running / 0xFF end of table; the grid cell; the frame script and current frame; y offset and sprite of the frame (bit 0x200: not drawn) */'''
