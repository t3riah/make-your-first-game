# PS1 starter spec: Run and Jump, one cube

Filled from the one-page template in `../PS1-GUIDE.md`. All numbers
are starting values to measure on screen, not verified results.
Nothing below has been playtested: no build exists yet (see README.md).

- Player: a flat-shaded cube ("Pip cube"), runs at 2 units per frame.
  One unit is one pixel on the 320x240 screen, measured on screen.
- Jump: press only, on ground. Initial velocity 8, gravity 1 per frame,
  max fall 8. Measure the height on screen in pixels before trusting it.
- Gap: 32 pixels wide. A jump must cross it with room to land.
- Hearts: 3.
- Hazard: a red floor spike block, costs 1 heart, 60 frames invincible,
  knockback 16 pixels.
- Enemy: a green cube, patrols from x 80 to x 160, speed 1 per frame.
- Goal: a yellow cube, at x 280, y 200. Reach it to clear the level.
- Levels: 3 levels. Level 1 has 1 gap, 1 hazard, 1 enemy. Each next
  level adds one gap OR one hazard OR one enemy, never two new things.
- Polygons: whole scene far under 3,000 textured polygons. This starter
  is 1 cube = 6 quads = 12 triangles. A level of a few dozen boxes is fine.
- Win: reach the goal in the last level. Lose: hearts reach 0.
- Art: original only. No Sony logos, no commercial characters, music,
  or BIOS. Small polygons wobble less than large ones.
- Draw order: far polygons first, near last. There is no Z-buffer,
  so the ordering table in `main.cpp` decides what covers what.

## What this starter is, right now

Only the spinning cube in `main.cpp`: the player placeholder, with
no movement, jump, hearts, hazard, enemy, or goal yet. Those are the
next steps, in this order, once the cube builds and runs:

1. Build the cube and see it spin in PCSX-Redux (OpenBIOS).
2. Add pad input, reading the pad example in the checked-out
   nugget tree first; do not guess the pad API.
3. Add left/right movement at 2 units per frame, then the jump
   numbers above, measuring height on screen.
4. Add one gap, one hazard, one enemy, then the goal, one at a time.
