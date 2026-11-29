#include "neslib.h"

/* Pip's Leap v1: run and jump, single screen, NROM, no text, no music.
   Original game only. See SPEC.md for exact numbers. */

const unsigned char bg_pal[16] = {0x0f,0x30,0x2a,0x27, 0x0f,0x30,0x2a,0x27, 0x0f,0x30,0x2a,0x27, 0x0f,0x30,0x2a,0x27};
const unsigned char spr_pal[16] = {0x0f,0x28,0x16,0x0f, 0x0f,0x16,0x30,0x0f, 0x0f,0x2a,0x30,0x0f, 0x0f,0x10,0x30,0x16};

#define STATE_TITLE 0
#define STATE_PLAY 1
#define STATE_OVER 2
#define STATE_WIN 3

#define GROUND_Y 200
#define PLAT_Y 160
#define PLAT_TOP 168
#define FLAG_X 232
#define FLAG_Y 192

unsigned char state, level, hearts, invuln, paused, redraw;
unsigned char px, py, on_ground;
signed char vy;
unsigned char bx[2], bdir[2], bon[2];
unsigned char i, j, hit;

/* Ground segments per level: x0 (inclusive) to x1 (exclusive). Gaps are
   the 24-pixel spaces between segments. Ground top is y 208. */
const unsigned char seg_count[3] = {3, 4, 5};
const unsigned char seg_x0[3][5] = {{0,96,192,0,0},{0,80,152,224,0},{0,64,120,176,232}};
/* NOTE: segment ends are 255, not 256: 256 does not fit in an unsigned
   char and wraps to 0, which made the rightmost segment never ground. */
const unsigned char seg_x1[3][5] = {{72,168,255,0,0},{56,128,200,255,0},{40,96,152,208,255}};
/* Floating platforms, 48 wide, top y 168, player stands at y 160. */
const unsigned char plat_x0[3][2] = {{80,144},{64,160},{48,128}};
const unsigned char plat_x1[3][2] = {{128,192},{112,208},{96,176}};
/* Spikes, 8x8, sit on ground at y 200. */
const unsigned char spike_count[3] = {1, 2, 3};
const unsigned char spike_x[3][3] = {{128,0,0},{104,176,0},{80,136,192}};
/* Beetles: start x, patrol min, patrol max, speed. */
const unsigned char beetle_count[3] = {1, 2, 2};
const unsigned char beetle_x[3][2] = {{208,0},{84,156},{124,180}};
const unsigned char beetle_min[3][2] = {{200,0},{84,156},{124,180}};
const unsigned char beetle_max[3][2] = {{240,0},{120,196},{148,204}};
const unsigned char beetle_spd[3][2] = {{1,0},{1,1},{2,2}};

unsigned char overlap(unsigned char ax, unsigned char ay, unsigned char bx2, unsigned char by) {
  return (ax > bx2 - 8 && ax < bx2 + 8 && ay > by - 8 && ay < by + 8);
}

/* Support is the sprite's full 8-pixel span, not just its centre:
   a jump that lands 2 pixels onto the next segment must land, not fall.
   Touching counts: a span ending exactly at a segment start (px+8 ==
   seg_x0) lands. The far edge stays strict (seg_x1 > px), so standing
   fully past a segment end still falls. */
unsigned char ground_here(unsigned char px2) {
  for (i = 0; i < seg_count[level - 1]; i++) {
    if (seg_x0[level - 1][i] <= px2 + 8 && seg_x1[level - 1][i] > px2) return 1;
  }
  return 0;
}

unsigned char plat_here(unsigned char px2) {
  for (i = 0; i < 2; i++) {
    if (plat_x0[level - 1][i] <= px2 + 8 && plat_x1[level - 1][i] > px2) return 1;
  }
  return 0;
}

void setup_level(void) {
  px = 16; py = GROUND_Y; vy = 0; on_ground = 1; invuln = 0; paused = 0;
  for (i = 0; i < 2; i++) {
    bon[i] = (i < beetle_count[level - 1]);
    bx[i] = beetle_x[level - 1][i];
    bdir[i] = 1;
  }
  redraw = 1;
}

void draw_level_bg(void) {
  unsigned char tx, ty, s;
  for (s = 0; s < seg_count[level - 1]; s++) {
    for (tx = seg_x0[level - 1][s] / 8; tx * 8 < seg_x1[level - 1][s]; tx++) {
      for (ty = 26; ty < 30; ty++) {
        vram_adr(NTADR_A(tx, ty));
        vram_put(6);
      }
    }
  }
  for (s = 0; s < 2; s++) {
    for (tx = plat_x0[level - 1][s] / 8; tx * 8 < plat_x1[level - 1][s]; tx++) {
      vram_adr(NTADR_A(tx, 21));
      vram_put(7);
    }
  }
}

void lose_heart(void) {
  hearts--;
  invuln = 60;
  if (hearts == 0) state = STATE_OVER;
}

void main(void) {
  unsigned char pad, trig, spr, prev = 0;
  unsigned char old_feet, new_feet, cx;
  state = STATE_TITLE; level = 1; hearts = 3;
  setup_level();
  pal_bg(bg_pal);
  pal_spr(spr_pal);
  ppu_off();
  vram_adr(NTADR_A(0, 0));
  vram_fill(0, 1024);
  ppu_on_all();

  for (;;) {
    if (redraw) {
      ppu_off();
      vram_adr(NTADR_A(0, 0));
      vram_fill(0, 1024);
      draw_level_bg();
      ppu_on_all();
      redraw = 0;
    }

    pad = pad_poll(0);
    trig = pad & ~prev;
    prev = pad;

    if (state == STATE_TITLE) {
      if (trig & PAD_START) { state = STATE_PLAY; level = 1; hearts = 3; setup_level(); }
    } else if (state == STATE_OVER || state == STATE_WIN) {
      if (trig & PAD_START) { state = STATE_PLAY; level = 1; hearts = 3; setup_level(); }
    } else if (state == STATE_PLAY) {
      if (trig & PAD_START) paused = !paused;
      if (!paused) {
        if (pad & PAD_LEFT && px > 8) px -= 2;
        if (pad & PAD_RIGHT && px < 240) px += 2;

        /* Walked off an edge: start falling. */
        if (on_ground) {
          cx = px;
          if (py == GROUND_Y && !ground_here(cx)) on_ground = 0;
          if (py == PLAT_Y && !plat_here(cx)) on_ground = 0;
        }

        if ((trig & PAD_A) && on_ground) { vy = -9; on_ground = 0; }

        if (!on_ground) {
          old_feet = py + 8;
          vy += 1;
          if (vy > 6) vy = 6;
          py += vy;
          new_feet = py + 8;
          cx = px;
          if (vy > 0 && new_feet >= 208 && old_feet <= 208 && ground_here(cx)) {
            py = GROUND_Y; vy = 0; on_ground = 1;
          } else if (vy > 0 && new_feet >= PLAT_TOP && old_feet <= PLAT_TOP && plat_here(cx) && py < GROUND_Y) {
            py = PLAT_Y; vy = 0; on_ground = 1;
          }
        }

        if (invuln > 0) invuln--;

        /* Beetles patrol their ground segment. */
        for (i = 0; i < 2; i++) {
          if (!bon[i]) continue;
          if (bdir[i]) {
            if (bx[i] + beetle_spd[level - 1][i] >= beetle_max[level - 1][i]) bdir[i] = 0;
            else bx[i] += beetle_spd[level - 1][i];
          } else {
            if (bx[i] <= beetle_min[level - 1][i] + beetle_spd[level - 1][i]) bdir[i] = 1;
            else bx[i] -= beetle_spd[level - 1][i];
          }
        }

        /* Fell in a gap: lose a heart, respawn at level start. */
        if (py > 232) {
          lose_heart();
          if (state == STATE_PLAY) { px = 16; py = GROUND_Y; vy = 0; on_ground = 1; }
        }

        /* Spike or beetle hit: lose a heart, knock back 16 left. */
        if (state == STATE_PLAY && invuln == 0) {
          hit = 0;
          for (i = 0; i < spike_count[level - 1]; i++) {
            if (overlap(px, py, spike_x[level - 1][i], GROUND_Y)) hit = 1;
          }
          for (i = 0; i < 2; i++) {
            if (bon[i] && overlap(px, py, bx[i], GROUND_Y)) hit = 1;
          }
          if (hit) {
            lose_heart();
            if (px < 24) px = 8; else px -= 16;
          }
        }

        /* Flag: touch it while standing on the ground to clear the level.
           py == 200 stops a mid-air win over the level 3 gap at 208-232. */
        if (state == STATE_PLAY && px >= 224 && py == GROUND_Y) {
          if (level >= 3) { state = STATE_WIN; }
          else {
            level++;
            if (hearts < 3) hearts++;
            setup_level();
          }
        }
      }
    }

    spr = 0;
    oam_clear();
    if (state == STATE_TITLE) {
      spr = oam_spr(120, GROUND_Y, 1, 0, spr);
      spr = oam_spr(FLAG_X, FLAG_Y, 4, 3, spr);
      spr = oam_spr(spike_x[0][0], GROUND_Y, 2, 1, spr);
      for (j = 0; j < hearts; j++) spr = oam_spr(8 + j * 8, 8, 5, 1, spr);
    } else if (state == STATE_OVER) {
      for (i = 0; i < spike_count[level - 1]; i++) spr = oam_spr(spike_x[level - 1][i], GROUND_Y, 2, 1, spr);
      for (i = 0; i < 2; i++) if (bon[i]) spr = oam_spr(bx[i], GROUND_Y, 3, 2, spr);
    } else if (state == STATE_WIN) {
      spr = oam_spr(120, 120, 1, 0, spr);
      spr = oam_spr(FLAG_X, FLAG_Y, 4, 3, spr);
      for (j = 0; j < 3; j++) spr = oam_spr(8 + j * 8, 8, 5, 1, spr);
    } else {
      for (j = 0; j < hearts; j++) spr = oam_spr(8 + j * 8, 8, 5, 1, spr);
      for (i = 0; i < spike_count[level - 1]; i++) spr = oam_spr(spike_x[level - 1][i], GROUND_Y, 2, 1, spr);
      for (i = 0; i < 2; i++) if (bon[i]) spr = oam_spr(bx[i], GROUND_Y, 3, 2, spr);
      spr = oam_spr(FLAG_X, FLAG_Y, 4, 3, spr);
      if (!(invuln > 0 && (invuln & 4))) spr = oam_spr(px, py, 1, 0, spr);
    }
    oam_hide_rest(spr);
    ppu_wait_nmi();
  }
}
