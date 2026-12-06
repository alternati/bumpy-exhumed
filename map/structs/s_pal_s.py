KIND = 'struct'; TAG = 's_pal'; HEADER = 'bumpy.h'
TEXT = r'''/* a picture header with its palette, 0x63 bytes (PIC_HDR): the first 0x63 bytes of every
   picture file (.VEC: title, password, score screens ...; the pixels follow at + PIC_HDR, see
   GAME's `iobuf + PIC_HDR`) and one entry of the palette table (all_paltab, palette_table_set;
   palette_entry_ofs in GFXMODE.ASM indexes it by n * 0x63). STARTUP's pals is the game's own.
   hdr: 0x23 bytes no code reads (neither the C files nor the palette routines in GFXMODE.ASM).
   map: the 16 EGA palette registers (palette_store_ega/palette_apply_ega, + 0x23; the C files
   fill it from the ega_map_* tables in EGA mode). rgb: 16 VGA DAC triples (palette_store_vga/
   palette_apply_vga, + 0x33; pal_set writes 6-bit values, nibble << 3). */
struct s_pal { char hdr[0x23]; unsigned char map[16]; unsigned char rgb[16][3]; };'''
