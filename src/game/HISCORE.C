/* target: HISCORE */
/* opts: -mc -G -O -N -Z */
/* HISCORE.C: the high score screen, list and name entry.
   Code only: its variables and tables are defined in GAME.C (one _BSS block and one _DATA block,
   as in the original), and reached through game.h. Split from GAME.C: see docs/MATCHING.md. */
/* Boundary: CHOSEN by us, by subject. The bytes prove two C files in 0BF9h-711Fh and that the first ends somewhere in 4263h-5C87h. */
/* Neighbours: uses GLOBALS (7), GAME (5), GFXSTUBS (5), DISKIO (4), BLITSTUB (2), STARTUP (2), STEPS (2), FARSTUBS (1), GFXMODE (1), JOYKEY (1), MUSIC (1); used by GAME (1). */
#include "bumpy.h"
#include "anim.h"
#include "blit.h"
#include "disk.h"
#include "dosmem.h"
#include "game.h"
#include "input.h"
#include "music.h"
#include "start.h"
#include "sys.h"

void step_wall_left_kill(void);
void step_keys_fire_only(void);

/* (was asmsyms.h) */
/* asmsyms.h: declarations. */

struct s_obj;

/* (was game.h) */
/* game.h: the game: the C files' functions and data. */

struct s_path;
struct s_decor;
struct s_level;
struct s_animslot;
struct s_hs;
struct s_obj;
struct s_pal;
struct s_drawspr;

/* STARTUP.C: three tables of 96 (x, y) points */
extern struct fileent levelfiles[10];
extern struct s_pt tile_spr_xy[96];
extern struct s_pt cellxy[96];
extern struct s_pt wall_spr_xy[96];
extern struct s_obj blitdesc;

/* GAME.C */
extern struct s_tilefx tilefx[48];  /* per tile type: the ball's bounce and the tile's animation (ball_up_path) */
extern struct s_hs hiscores[7];
extern struct fileent gamefiles[19];

/* GAMEDAT1.C */
extern struct s_drum drums[49];  /* sound effect n on a MIDI device (sound_dev == 4): a drum note (sfx_out) */
extern struct s_pt tilexy[96];
extern struct s_pt wallxy[96];
extern unsigned char wasel_01[32];
extern unsigned char wasel_02[32];
extern unsigned char wasel_08[32];
extern unsigned char wasel_09[32];

#define OBJ(p) ((struct s_obj *)(p))

#pragma option -a  /* as in the second half of GAME.C, where this code was */

/* High score screen. */
void hiscore_show(void)
{
    long n;
    unsigned char i;
    register int fd;

    file_table_set(gamefiles);
    the_io_ptr = iobuf;
    fd = file_open(3, 4);
    n = file_read(fd, the_io_ptr, gamefiles[3].size, 0);
    file_close(fd);
    unpack_chunks(the_io_ptr, n, 0x7D63L);
    if (video_mode == VIDEO_EGA) {
        g_palette_of_pic = (struct s_pal *)the_io_ptr;
        for (i = 0; i < 16; i++)
            g_palette_of_pic->map[i] = ega_map_score[i];
    }
    screen_wipe();
    blt_work->img = the_io_ptr + PIC_HDR;
    blt_work->sx = 0;
    blt_work->sy = 0;
    blt_work->w = 0x14;
    blt_work->h = 0x19;
    blt_work->dpage = 1;
    blt_work->x = 0;
    blt_work->y = 0;
    blt_work->mode = BLT_COPY;
    blt_work->cw = 0x14;
    blt_work->ch = 0x19;
    blit_mem_to_page(blt_work);
    palette_store(the_io_ptr, 0);
    palette_apply(0);
    page_flip(1);
    vsync_wait();
    blt_work->dpage = 0;
    blt_work->cw = 1;
    blt_work->ch = 2;
    hiscore_list();
}

/* Shows the table, inserts a new score. */
void hiscore_list(void)
{
    unsigned char i, pos;
    char *save;
    unsigned char j, ch, found, k;

    draw_page_set(0);
    found = 0;
    for (i = 0; i < 7; i++) {
        recptr = &hiscores[i];
        if (recptr->score < s_game_score_cur && !found) {
            found = 1;
            pos = i;
            save = hiscores[6].name;
            for (k = 6; k > i; k--) {
                hiscores[k].name = hiscores[k - 1].name;
                hiscores[k].score = hiscores[k - 1].score;
            }
            recptr->name = save;
            for (k = 0; k < 8; k++)
                recptr->name[k] = 'A';
            recptr->score = s_game_score_cur;
        }
        txt_sprite->y = (i << 4) + 0x41;
        for (j = 0; j < 8; j++) {
            if ((ch = recptr->name[j]) == '.')
                ch = (found && pos == i) ? 0x5B : 0x20;
            txt_sprite->spr = ch + 0x175;
            txt_sprite->x = j << 4;
            if (ch != ' ')
                sprite_draw(b_glyph);
        }
        num_sprite_draw(recptr->score, 7, 0xB0, (i << 4) + 0x41);
    }
    if (found)
        hiscore_name_enter(pos);
    else
        key_wait();
    draw_page_set(1);
}

/* Edits a name. */
void hiscore_name_enter(unsigned char row)
{
    unsigned char key, pos, blink;
    int ch;

    /* The name is edited in place in the table's row (eight places, starting from A). ch is the sprite of
       the letter under the cursor, character + 175h, as in password_input, which this function repeats
       almost line for line. */
    pos = 0;
    recptr = &hiscores[row];
    ch = 0x1B6;
    recptr->name[pos] = 'A';
    blt_work->x = pos;
    blt_work->y = (row << 1) + 8;
    letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
    /* Until fire. Up and down step the letter through sprites 1ACh to 1D0h (1D0h stands for a full stop);
       left and right store it and move over the eight places; with no key the letter blinks. Unlike
       password_input, blink is never set before it is counted: the first phase of the blink depends on
       what the stack held. */
    while (((key = joy_test(0)) & JOY_FIRE) != JOY_FIRE) {
        if ((key & JOY_UP) && ch > 0x1AC) {
            ch--;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
        } else if ((key & JOY_DOWN) && ch < 0x1D0) {
            ch++;
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            letter_entry_draw((row << 4) + 0x41, pos, ch, 1);
        } else if ((key & JOY_LEFT) && pos != 0) {
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            pos--;
            ch = (unsigned char)recptr->name[pos];
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sprite_draw(b_glyph);
            letter_entry_draw((row << 4) + 0x41, pos, ch, 0);
        } else if ((key & JOY_RIGHT) && pos < 7) {
            if (ch == 0x1D0)
                ch = 0x1A3;
            ch = ch - 0x175;
            recptr->name[pos] = ch;
            pos++;
            ch = (unsigned char)recptr->name[pos];
            if (ch == '.')
                ch = '[';
            ch = ch + 0x175;
            sprite_draw(b_glyph);
            letter_entry_draw((row << 4) + 0x41, pos, ch, 0);
        } else {
            blink++;
            if (blink & 8)
                rect_fill(blt_work);
            else
                sprite_draw(b_glyph);
            frames_wait(1);
        }
    }
    sprite_draw(b_glyph);
}
