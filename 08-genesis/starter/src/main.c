/*
 * FIRST LEAP - a run-and-jump starter for the Sega Genesis (SGDK 2.11)
 *
 * Original code written for Make Your First Game v0.4.0. No copied art,
 * music, or levels: the player, ground, and flag are solid-colour tiles
 * generated in code below, and there is no sound yet.
 *
 * Spec (whole numbers only, no float or double anywhere):
 *   Screen          320 x 224, tiles are 8 x 8
 *   Player          16 x 16 square, starts at x 16, y 176
 *   Run speed       2 pixels per frame (RIGHT, LEFT also works at 2)
 *   Jump            A, B, or C, press only, on the ground only.
 *                   Initial velocity -11, gravity 1 per frame,
 *                   max fall speed 8.
 *                   Jump height = 10 + 9 + 8 + 7 + 6 + 5 + 4 + 3
 *                   + 2 + 1 = 55 pixels (discrete sum).
 *                   Air time 22 frames, so at speed 2 the jump
 *                   carries 44 pixels horizontally.
 *   Gap             32 pixels wide, x 160 to 191. A full jump clears
 *                   it with 12 pixels to spare.
 *   Flag (goal)     x 288, y 176. Touch it to win.
 *   Hearts          3. Falling into the gap costs 1 heart and the
 *                   player restarts at x 16. Hearts at 0 is game over.
 *   Ground top      y 192 (tile row 24). Floor of the pit is y 224:
 *                   falling past it is what costs the heart.
 */

#include <genesis.h>

/* --- spec numbers --- */
#define SCREEN_W        320
#define GROUND_Y        192
#define PLAYER_W        16
#define PLAYER_H        16
#define START_X         16
#define START_Y         (GROUND_Y - PLAYER_H)
#define RUN_SPEED       2
#define JUMP_VEL        (-11)
#define GRAVITY         1
#define MAX_FALL        8
#define GAP_X           160
#define GAP_W           32
#define GAP_END         (GAP_X + GAP_W)
#define FLAG_X          288
#define HEARTS_START    3
#define PIT_Y           224

/* --- tile indices (loaded at TILE_USER_INDEX, the safe user base) --- */
#define TILE_BLANK      (TILE_USER_INDEX + 0)
#define TILE_WHITE      (TILE_USER_INDEX + 1)
#define TILE_RED        (TILE_USER_INDEX + 2)
#define TILE_GREEN      (TILE_USER_INDEX + 3)
#define TILE_YELLOW     (TILE_USER_INDEX + 4)

/* --- palette indices (palette 0) --- */
#define COL_BLACK       0
#define COL_WHITE       1
#define COL_RED         2
#define COL_GREEN       3
#define COL_YELLOW      4

/* --- game states --- */
#define STATE_TITLE     0
#define STATE_PLAY      1
#define STATE_WIN       2
#define STATE_OVER      3

/* One solid 8x8 tile per colour. Each row is 8 pixels, 4 bits each,
 * so a solid tile is eight copies of the same 32-bit word. Tile 0 is
 * all palette colour 0 (black), which is the erase tile. */
static const u32 solidTiles[5 * 8] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x11111111, 0x11111111, 0x11111111, 0x11111111,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x22222222, 0x22222222, 0x22222222, 0x22222222,
    0x33333333, 0x33333333, 0x33333333, 0x33333333,
    0x33333333, 0x33333333, 0x33333333, 0x33333333,
    0x44444444, 0x44444444, 0x44444444, 0x44444444,
    0x44444444, 0x44444444, 0x44444444, 0x44444444
};

static s16 playerX;
static s16 playerY;
static s16 playerVelY;
static s16 oldTileX;
static s16 oldTileY;
static u16 hearts;
static u16 state;
static bool onGround;

/* Is the player's centre over the gap? The centre is used so the
 * player can stand with a foot over the edge, as on the NES. */
static bool overGap(void)
{
    s16 centreX = playerX + (PLAYER_W / 2);
    return (centreX >= GAP_X) && (centreX < GAP_END);
}

static void drawPlayer(void)
{
    s16 tileX = playerX / 8;
    s16 tileY = playerY / 8;
    VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(0, 0, 0, 0, TILE_RED),
                        tileX, tileY, 2, 2);
    oldTileX = tileX;
    oldTileY = tileY;
}

/* Erasing must restore whatever level tile was underneath the
 * player, never blank it. The player is drawn on BG_A, the same
 * plane as the ground and the flag, so a plain blank erase wipes
 * level tiles: when the falling player reached ground row 24 it
 * erased exactly one 8x8 ground tile at the gap's left edge
 * (v0.4.1 bug). Ground is rows 24-27 outside the gap; the flag
 * is tiles (36-37, 22-23); everything else under the player is
 * blank. */
static bool isGroundTile(s16 col, s16 row)
{
    return (row >= GROUND_Y / 8) && (row < GROUND_Y / 8 + 4) &&
           ((col * 8 + 8 <= GAP_X) || (col * 8 >= GAP_END));
}

static bool isFlagTile(s16 col, s16 row)
{
    return (col >= FLAG_X / 8) && (col < FLAG_X / 8 + 2) &&
           (row >= (GROUND_Y - PLAYER_H) / 8) &&
           (row < (GROUND_Y - PLAYER_H) / 8 + 2);
}

static void erasePlayer(void)
{
    s16 dx, dy, col, row;
    u16 tile;
    for (dy = 0; dy < 2; dy++)
    {
        for (dx = 0; dx < 2; dx++)
        {
            col = oldTileX + dx;
            row = oldTileY + dy;
            if (isGroundTile(col, row))
                tile = TILE_GREEN;
            else if (isFlagTile(col, row))
                tile = TILE_YELLOW;
            else
                tile = TILE_BLANK;
            VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(0, 0, 0, 0, tile),
                                col, row, 1, 1);
        }
    }
}

static void drawHearts(void)
{
    char buf[16];
    /* Whole-number hearts, drawn as text: "HEARTS 3". */
    buf[0] = 'H'; buf[1] = 'E'; buf[2] = 'A'; buf[3] = 'R';
    buf[4] = 'T'; buf[5] = 'S'; buf[6] = ' ';
    buf[7] = (char)('0' + hearts);
    buf[8] = 0;
    VDP_drawText(buf, 1, 1);
}

static void drawLevel(void)
{
    u16 col;
    VDP_clearPlane(BG_A, TRUE);
    /* Ground rows 24 to 27, in two runs split by the gap. */
    for (col = 0; col < 40; col++)
    {
        if ((col * 8 + 8 <= GAP_X) || (col * 8 >= GAP_END))
        {
            VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(0, 0, 0, 0, TILE_GREEN),
                                col, GROUND_Y / 8, 1, 4);
        }
    }
    /* Flag: a 16x16 yellow square at x 288, standing on the ground. */
    VDP_fillTileMapRect(BG_A, TILE_ATTR_FULL(0, 0, 0, 0, TILE_YELLOW),
                        FLAG_X / 8, (GROUND_Y - PLAYER_H) / 8, 2, 2);
    drawHearts();
}

static void resetPlayer(void)
{
    playerX = START_X;
    playerY = START_Y;
    playerVelY = 0;
    onGround = TRUE;
}

static void startGame(void)
{
    hearts = HEARTS_START;
    resetPlayer();
    drawLevel();
    drawPlayer();
    state = STATE_PLAY;
}

static void loseHeart(void)
{
    hearts--;
    drawHearts();
    if (hearts == 0)
    {
        VDP_drawText("GAME OVER", 15, 12);
        VDP_drawText("PRESS START", 14, 14);
        state = STATE_OVER;
    }
    else
    {
        erasePlayer();
        resetPlayer();
        drawPlayer();
    }
}

int main(bool hardReset)
{
    u16 joy;
    u16 prevJoy = 0;
    u16 pressed;
    s16 prevY;

    VDP_setScreenWidth320();
    VDP_setScreenHeight224();

    PAL_setColor(COL_BLACK, RGB24_TO_VDPCOLOR(0x000000));
    PAL_setColor(COL_WHITE, RGB24_TO_VDPCOLOR(0xFFFFFF));
    PAL_setColor(COL_RED, RGB24_TO_VDPCOLOR(0xE02020));
    PAL_setColor(COL_GREEN, RGB24_TO_VDPCOLOR(0x20A020));
    PAL_setColor(COL_YELLOW, RGB24_TO_VDPCOLOR(0xE0C020));

    VDP_loadTileData(solidTiles, TILE_USER_INDEX, 5, DMA);

    VDP_drawText("FIRST LEAP", 15, 10);
    VDP_drawText("A RUN AND JUMP STARTER", 9, 12);
    VDP_drawText("PRESS START", 14, 14);
    state = STATE_TITLE;

    while (TRUE)
    {
        joy = JOY_readJoypad(JOY_1);
        pressed = joy & (u16)(~prevJoy);
        prevJoy = joy;

        if (state == STATE_TITLE)
        {
            if (pressed & BUTTON_START)
            {
                startGame();
            }
        }
        else if (state == STATE_PLAY)
        {
            if (joy & BUTTON_RIGHT)
            {
                if (playerX + RUN_SPEED <= SCREEN_W - PLAYER_W)
                    playerX += RUN_SPEED;
            }
            if (joy & BUTTON_LEFT)
            {
                if (playerX - RUN_SPEED >= 0)
                    playerX -= RUN_SPEED;
            }

            /* Jump: a press only, on the ground only. */
            if ((pressed & (BUTTON_A | BUTTON_B | BUTTON_C)) && onGround)
            {
                playerVelY = JUMP_VEL;
                onGround = FALSE;
            }

            /* Gravity, whole numbers only. prevY is kept so landing
             * only happens when the player crosses the ground line
             * from above; once below it (in the gap) there is no
             * landing on the far side, only the pit. */
            playerVelY += GRAVITY;
            if (playerVelY > MAX_FALL)
                playerVelY = MAX_FALL;
            prevY = playerY;
            playerY += playerVelY;

            /* Landing: only when falling, only when crossing the
             * ground line from above, only where ground exists.
             * Anywhere else the player is airborne, including while
             * falling into the gap, so no jump can save them there. */
            if ((playerVelY >= 0) && (prevY <= START_Y) &&
                (playerY >= START_Y) && !overGap())
            {
                playerY = START_Y;
                playerVelY = 0;
                onGround = TRUE;
            }
            else
            {
                onGround = FALSE;
            }

            erasePlayer();
            drawPlayer();

            if (playerY >= PIT_Y)
            {
                loseHeart();
            }
            else if (playerX + PLAYER_W >= FLAG_X)
            {
                VDP_drawText("YOU WIN!", 16, 12);
                VDP_drawText("PRESS START", 14, 14);
                state = STATE_WIN;
            }
        }
        else if ((state == STATE_WIN) || (state == STATE_OVER))
        {
            if (pressed & BUTTON_START)
            {
                startGame();
            }
        }

        /* Always call this at the end of the frame. */
        SYS_doVBlankProcess();
    }

    return 0;
}
