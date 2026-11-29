# One-Page Proof Template: Run and Jump, NES

Copy this page. Fill every blank in plain words. If you cannot fill one, the game is not ready to build.

## 1. Platform
NES. NROM. 256x240. 2KB RAM. 64 sprites, 8 per line. 25 colors on screen.

## 2. Game in one sentence
You are ___ who must ___.

## 3. Mad Lib
- Player: ___
- Goal: ___
- Verb: run, jump
- Obstacle: gaps, spikes, patrolling ___
- Resource: 3 hearts. Lose 1 by ___.
- Loop: run, jump, dodge, reach the flag, next level, harder.
- Win: reach the flag in level 3.
- Lose: hearts reach 0.
- Ramp: level 1 ___, level 2 ___, level 3 ___.
- Space: single screen, side view, no scrolling.
- Feedback: flash on hit, heart disappears, flag at right end.

## 4. Exact numbers
- Run speed: 2 pixels per frame
- Jump: A press only, only on ground. Initial velocity -9, gravity +1 per frame, max fall 6. Measured height about 36 pixels.
- Gaps: 24 pixels wide
- Ground standing y: 200
- Flag: x 232, y 192
- Spike: 8x8, costs 1 heart, 60 frames invuln, knockback 16 pixels left
- Beetle: 8x8, patrols one ground segment, speed 1 in levels 1 and 2, speed 2 in level 3

## 5. Levels
- Level 1: 2 gaps, 1 spike, 1 beetle
- Level 2: 3 gaps, 2 spikes, 2 beetles
- Level 3: 4 gaps, 3 spikes, 2 beetles, one speed 1, one speed 2

## 6. Controls
D-pad: move, hold. A: jump, press. Start: start, pause, restart. B and Select: unused.

## 7. Screens
Title, play, pause, game over, victory. No text in v1. Sprite scenes only.

## 8. Sound
Silence in v1.

## 9. Out of scope
No scrolling, no text, no music, no score, no second player, no boss, no save, no double jump.

## 10. Acceptance test
Boot. Press Start. Press Right 20 frames, player moves right. Press A, player leaves the ground and lands. Touch a spike, lose a heart. Touch the flag, next level starts.

## Worked example: Pip's Leap
See SPEC.md in 03-pips-leap. Pip, a small pebble runner, reaches the flag. v0.1.1 fixed level 3: spike 3 moved from x 192 to x 24, beetle 1 slowed to speed 1, and a bot cleared all 3 levels in 538 frames with 2 hearts left. A human play test in Mesen is still owed for feel, including whether the spike 8 pixels from the level 3 start feels fair.
