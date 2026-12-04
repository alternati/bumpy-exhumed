KIND = 'struct'; TAG = 's_32C'; HEADER = 'bumpy.h'
TEXT = r'''/* a level record (boardsr0 points to the levels, curlvl10 to the current one): 16 words, then a
   20 x 13 grid of 3-byte cells; 0x32C bytes */
struct s_32C { unsigned w[16]; unsigned char m[20][13][3]; };'''
