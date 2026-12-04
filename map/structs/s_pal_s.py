KIND = 'struct'; TAG = 's_pal'; HEADER = 'bumpy.h'
TEXT = r'''/* palette information (T0203's pals): a header, the 16-colour map, then 16 RGB triples */
struct s_pal { char pad[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };'''
