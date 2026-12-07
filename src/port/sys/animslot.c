/* animslot.c: replaces ANIMSLOT.ASM, which is only data (docs/PORT.md, M4): the tile and wall
   animation slots (12-byte records, struct s_animslot; the last of each list has FFh, the end),
   their pointer tables, and logical joystick 0's definition. anim.h declares the slots as
   unsigned char (the game's C only clears their first byte), so this file does not include it.
   In DOS the slots are adjacent; here each is its own array, reached through the tables. */
unsigned char tanim_slot0[12], tanim_slot1[12], tanim_slot2[12];
unsigned char tanim_slot_end[12] = { 0xFF };
void *tanim_slots[4] = { tanim_slot0, tanim_slot1, tanim_slot2, tanim_slot_end };
unsigned char wanim_slot0[12], wanim_slot1[12], wanim_slot2[12], wanim_slot3[12];
unsigned char wanim_slot_end[12] = { 0xFF };
void *wanim_slots[5] = { wanim_slot0, wanim_slot1, wanim_slot2, wanim_slot3, wanim_slot_end };
/* stick 0, then keys: 1 up (48h), 2 down (50h), 4 left (4Bh), 8 right (4Dh), 10h fire (1Ch Enter,
   74h, 39h Space) */
char joy0_def[22] = {
    0x00, (char)0xFE, 0x01, 0x48, (char)0xFD, 0x02, 0x50, (char)0xFD, 0x04, 0x4B, (char)0xFD, 0x08,
    0x4D, (char)0xFD, 0x10, 0x1C, 0x74, 0x39, (char)0xFD, (char)0xFE, (char)0xFF, 0x00 };
