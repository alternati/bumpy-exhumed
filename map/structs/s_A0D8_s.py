KIND = 'struct'; TAG = 's_A0D8'; HEADER = 'bumpy.h'
TEXT = r'''/* a 0xC2-byte record (the array at DS:A0D8, T0203's bumtab80 and cur_bum point into such records) */
struct s_A0D8 { unsigned char tile[0x30], wall[0x30], item[0x30], startcell, exitcell, nitems, moncell, path, monturn, monkind, pad[0x2B]; };'''
