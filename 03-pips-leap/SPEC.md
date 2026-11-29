# Pip's Leap: spec, filled from the Mad Lib

Original game, no copied characters, art, music, or levels from
any game. It borrows principles only: one verb used in many ways,
depth from one jump used over gaps, onto platforms, and over
hazards, and a visible map of progress.

## Mad Lib, filled

You are Pip, a small pebble runner, who must reach the flag at
the right end of each level. You do it by running and jumping.
What pushes back is gaps, spikes, and patrolling beetles. You
have 3 hearts, and you lose one by touching a spike or a beetle,
or by falling in a gap (respawn at level start). You win when
you reach the flag in level 3. You lose when all hearts are
gone. Each level, gaps, spikes, and beetles get more numerous,
and beetles get faster in level 3. The world is a single
screen, side view, no scrolling. When you succeed the flag is
reached and a heart is restored. When you fail you flash, a
heart disappears, and you are knocked back or respawned.

## Core loop, in order

1. Run right with the D-pad.
2. Jump gaps with A, land on ground or a floating platform.
3. Jump over spikes and beetles, or take the hit and lose a heart.
4. Reach the flag at x 232 to clear the level.
5. Next level: more gaps, more spikes, faster beetles.
   Clearing a level restores 1 heart, up to 3.

## Win, lose

Win: reach the flag in level 3, then the victory scene shows.
Lose: hearts reach 0, then the game over scene shows.
Start restarts from level 1 in both cases. No score is tracked
in v1, because there is no text rendering yet. Progress is
shown as hearts and the level's ground layout.

## Controls

| Button | Action | Press or hold |
| --- | --- | --- |
| D-pad Left/Right | Run | Hold |
| D-pad Up/Down | Unused in v1 | |
| A | Jump, only when on ground or a platform | Press |
| B | Unused in v1 | |
| Start | Start game, pause during play, restart after win or loss | Press |
| Select | Unused in v1 | |

## Player

Pip, a small pebble runner. Speed 2 pixels per frame. Sprite
8x8, single tile, placeholder art (yellow pebble with two dark
eyes). Collision box 8x8. Clamped to x 8 to 240. Standing y:
200 on ground, 160 on a platform. Jump: A press only, only
when on ground or a platform. Initial vertical velocity -9,
gravity +1 per frame, max fall speed 6. Measured jump height
36 pixels (apex y 164), air distance about 36 pixels at run
speed. The spec said about 40 pixels high; the measured value
is 36, and 36 is what ships in v1.

## Enemies, obstacles, pickups

- Gap: does not move. 24 pixels wide, between ground
  segments. Falling in costs 1 heart and respawns Pip at
  level start (x 16, y 200). No points in v1.
- Spike: 8x8, does not move, sits on ground at y 200.
  Collision: touching it costs 1 heart, gives 60 frames of
  invincibility with flashing, and knocks Pip back 16 pixels
  left. No points in v1.
- Beetle: 8x8, patrols left and right on one ground segment,
  turns at its patrol ends. Speed: level 1 and 2 use 1 pixel
  per frame; level 3 beetle 1 uses 1, beetle 2 uses 2. Count:
  level 1 has 1, level 2 has 2, level 3 has 2. Collision:
  same as a spike, 1 heart, 60 frames invincibility,
  knockback 16 left.
- Flag: 8x8, does not move, at x 232, y 192. Touching it
  while standing on the ground clears the level, restores 1
  heart up to 3, and starts the next level. Level 3 flag
  wins the game.
- Floating platform: 48 pixels wide, top y 168, Pip stands
  at y 160. 2 per level. Pip can jump up through a platform
  from below and land on it while falling. Walking off a
  platform starts a fall.

## Levels and maps

One screen, 256 by 240, no scrolling. Ground top is y 208,
tiles rows 26 to 29. Platforms are one tile row, row 21.
Layouts are fixed positions, not random, so a test can be
repeated. Segment ends are 255, not 256: 256 does not fit in
an unsigned char and wraps to 0, which made the rightmost
segment never count as ground. That bug was found by the
headless test and fixed before shipping v1.

Ground segments are x0 (inclusive) to x1 (exclusive).
Gaps are the 24-pixel spaces between segments.

Level 1: 2 gaps, 1 spike, 1 beetle speed 1.
- Ground: 0-72, 96-168, 192-255. Gaps: 72-96, 168-192.
- Platforms: 80-128, 144-192, top y 168.
- Spike: x 128.
- Beetle: start 208, patrol 200-240, speed 1.

Level 2: 3 gaps, 2 spikes, 2 beetles speed 1.
- Ground: 0-56, 80-128, 152-200, 224-255. Gaps: 56-80,
  128-152, 200-224.
- Platforms: 64-112, 160-208, top y 168.
- Spikes: x 104, 176.
- Beetles: start 84, patrol 84-120, speed 1; start 156,
  patrol 156-196, speed 1.

Level 3: 4 gaps, 3 spikes, 2 beetles (speed 1 and speed 2).
- Ground: 0-40, 64-96, 120-152, 176-208, 232-255. Gaps:
  40-64, 96-120, 152-176, 208-232.
- Platforms: 48-96, 128-176, top y 168.
- Spikes: x 24, 80, 136.
- Beetles: start 124, patrol 124-148, speed 1; start 180,
  patrol 180-204, speed 2.

Support rule: ground and platform checks use Pip's full
8-pixel span, not just the centre. A jump landing 2 pixels
onto the next segment lands. Touching counts: a span ending
exactly at a segment start lands. The far edge stays strict,
so standing fully past a segment end still falls. This rule
was added after the headless bot showed a jump landing
exactly on a segment boundary falling through.

## Tiles, sprites, palettes

Placeholder 8x8 tiles, generated by make_tiles.py into
tiles.chr, all original: 1 Pip, 2 spike, 3 beetle, 4 flag,
5 heart, 6 ground, 7 platform. Sprite palettes: Pip yellow
and black, spike and heart red, beetle green and black, flag
grey pole and red cloth. Background palette: white top,
green ground, orange platform, black backdrop.

## Sound

Silence in v1, placeholder only. No melody is invented here.

## Screens

Title: Pip standing on the ground at x 120 with the flag at
the right end, a spike, and 3 hearts top left. Press Start
to play. Play: hearts top left, ground, platforms, spikes,
beetles, flag at the right end. Pause: Start toggles pause,
sprites freeze. Game over: spikes and beetles only, no Pip,
no hearts. Press Start to restart. Victory: Pip in the
centre with the flag and 3 hearts. Press Start to restart.
Text is out of scope in v1, because the prototype pipeline
has no text rendering yet. Screens are sprite scenes, and
this README explains what each scene means.

## Difficulty

Level 1: 2 gaps, 1 spike, 1 beetle speed 1. Level 2: 3
gaps, 2 spikes, 2 beetles speed 1. Level 3: 4 gaps, 3
spikes, 2 beetles, one speed 1 and one speed 2. Hearts: 3,
plus 1 restored per level cleared, capped at 3. Level 3
stays harder than level 2 overall: one more gap, one more
spike, and one beetle at speed 2.

## Size and mapper

Default NROM, 32KB PRG, 8KB CHR, 2KB RAM, no scrolling.

## Out of scope in v1

No scrolling, no text, no music, no score, no second
player, no boss, no save, no double jump. Those are v2
decisions, not silent additions.

## Acceptance test

Boot, press Start, press Right 20 frames, player moves
right. Press A, player leaves the ground and lands back at
y 200. Touching a spike or beetle costs a heart. Touching
the flag advances the level. Headless test covers boot,
Start, Right, jump, spike hit, and flag advance on level 1,
all passing. A scripted bot also attempts all 3 levels and
reports whether level 3 clears; see test_game.py.

Bot result, v0.1.1: the bot cleared all 3 levels in 538
frames, finishing with 2 hearts, and lost 0 hearts in
level 3. It lost 2 hearts in level 2 in that run, at px 152
and then a gap fall respawning at px 16, entering level 3
with 2 hearts after the level-clear restore. The bot also
needed two fixes of its own before it could prove the game:
it stopped seeing a gap 2 pixels before a segment edge
because it checked x1 > px + 8 instead of x1 > px, and it
walked off an edge when a gap jump was blocked by a beetle
at the landing spot instead of waiting for the beetle to
move. Both are fixed in test_game.py.

Level 3 fairness fix, v0.1.1: the old level 3 was unfair,
not just hard. Its spike at x 192 sat on the 176-208
segment, 8 pixels before the 208-232 gap, with a beetle
patrolling 180-204 at speed 2 on the same segment. To clear
the spike you had to jump before x 184, but a full jump
travels about 36 pixels, so you landed in the gap. The
jump that saved you from the spike killed you in the gap.
What changed: spike 3 moved from x 192 to x 24, on the
first ground segment 0-40, so the 176-208 segment is now a
clean run to the final gap, and the last jump is a plain gap
jump. Beetle 1, patrol 124-148, slowed from speed 2 to
speed 1, because it shared its segment with spike x 136, a
double hazard at speed 2. What stayed: 3 spikes in level 3,
2 beetles, all gaps 24 pixels, all ground segments and
platforms unchanged, beetle 2 at speed 2 on patrol 180-204,
jump physics, run speed, hearts, and flag unchanged. Level
3 stays harder than level 2: one more gap, one more spike,
and one beetle at speed 2.

Jump feel, gap fairness, and beetle timing on all levels
still need a desktop play test in Mesen, with a human
deciding the timing. The headless bot only proves the
mechanics fire and a level can be cleared, not that it
feels fair.
