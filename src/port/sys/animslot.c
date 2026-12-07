/* animslot.c: replaces ANIMSLOT.ASM, which is only data (docs/PORT.md, M4): the tile and wall
   animation slots (12-byte records, struct s_animslot; the last of each list has FFh, the end),
   their pointer tables, and logical joystick 0's definition. anim.h declares the slots as
   unsigned char (the game's C only clears their first byte), so this file does not include it.
   In DOS the slots are adjacent; here each is its own array, reached through the tables. */
/* A slot is struct s_animslot, 12 bytes in DOS and 16 here (its script pointer is a host
   pointer; only the C reads the slots), so each array is 16 bytes: with 12, tileanim_step's stores
   ran into the next slot and over the list's end mark. */
#define SLOT 16
unsigned char tanim_slot0[SLOT], tanim_slot1[SLOT], tanim_slot2[SLOT];
unsigned char tanim_slot_end[SLOT] = { 0xFF };
void *tanim_slots[4] = { tanim_slot0, tanim_slot1, tanim_slot2, tanim_slot_end };
unsigned char wanim_slot0[SLOT], wanim_slot1[SLOT], wanim_slot2[SLOT], wanim_slot3[SLOT];
unsigned char wanim_slot_end[SLOT] = { 0xFF };
void *wanim_slots[5] = { wanim_slot0, wanim_slot1, wanim_slot2, wanim_slot3, wanim_slot_end };
/* stick 0, then keys: 1 up (48h), 2 down (50h), 4 left (4Bh), 8 right (4Dh), 10h fire (1Ch Enter,
   74h, 39h Space) */
char joy0_def[22] = {
    0x00, (char)0xFE, 0x01, 0x48, (char)0xFD, 0x02, 0x50, (char)0xFD, 0x04, 0x4B, (char)0xFD, 0x08,
    0x4D, (char)0xFD, 0x10, 0x1C, 0x74, 0x39, (char)0xFD, (char)0xFE, (char)0xFF, 0x00 };
