KIND = 'struct'; TAG = 's_tilefx'; HEADER = 'bumpy.h'
TEXT = r'''/* what bouncing on a tile does, per tile type (tilefx, ball_up_path): bounce is the ball's
   movement script (ball_set_path: g_path, ballpaths[bounce]), anim the tile's animation (tileanim_start:
   tileanims[anim]; 0 none) */
struct s_tilefx { unsigned char bounce, anim; };'''
