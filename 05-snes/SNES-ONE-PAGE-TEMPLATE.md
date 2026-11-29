# One-Page Template: Run and Jump, SNES

Copy this page. Fill every blank in plain words. If you cannot fill one, the game is not ready to build.

## 1. Platform
SNES. PVSnesLib, C. Mode 1, 256x224. 128KB WRAM, 64KB VRAM. 256 colors on screen, from 32,768. 128 sprites, 32 per line.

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
- Space: single screen, side view, no scrolling. Or one scrolling screen, if you have done the single screen version first: ___.
- Feedback: flash on hit, heart disappears, flag at right end. Score and lives as text on screen: ___.

## 4. Exact numbers
- Run speed: 2 pixels per frame to start, same as Pip's Leap on the NES. Change it only after you measure the first version: ___.
- Jump: A press only, only on ground. Starting velocity: ___. Gravity per frame: ___. Measure the height and write it here, do not guess: measured jump height ___ pixels.
- Gaps: ___ pixels wide. Start at 24, same as the NES, and widen only if the jump you measured cannot clear it.
- Ground standing y: ___.
- Flag: x ___, y ___.
- Spike: 8x8 or 16x16, costs 1 heart, ___ frames invuln, knockback ___ pixels left.
- Beetle: 8x8 or 16x16, patrols one ground segment, speed ___ pixels per frame in level 1, ___ in level 2, ___ in level 3.
- Sprites on screen at once: ___ (limit 128 total, 32 per line).
- Colors used: ___ (limit 256 on screen).

## 5. Levels
- Level 1: ___ gaps, ___ spikes, ___ beetles.
- Level 2: ___ gaps, ___ spikes, ___ beetles.
- Level 3: ___ gaps, ___ spikes, ___ beetles, faster.

## 6. Controls
D-pad: move, hold. A: jump, press. Start: start, pause, restart. B and Select: ___.

## 7. Screens
Title, play, pause, game over, victory. What is shown on each, in words: ___.
SNES difference from the NES: you can draw text with `consoleDrawText`, so score and lives can be numbers, not just pictures. Keep the text short.

## 8. Sound
Silence in v1, or one short sound per event: jump ___, hit ___, win ___.
Do not write a full song before the core loop is playable.

## 9. Out of scope
No scrolling in v1 unless the single screen version is already done, no music, no score beyond a simple number, no second player, no boss, no save, no double jump.

## 10. Acceptance test
Boot. Press Start. Press Right 20 frames, player moves right. Press A, player leaves the ground and lands. Touch a spike, lose a heart. Touch the flag, next level starts. Test in bsnes or Mesen, not only in an old emulator.

## Worked example: Pip's Leap, moved to SNES numbers

Pip, a small pebble runner, reaches the flag. Same game as the NES proof, with SNES room to grow.
- Run speed 2 pixels per frame, jump height to measure, gaps 24 pixels.
- Level 1: 2 gaps, 1 spike, 1 beetle. Level 2: 3 gaps, 2 spikes, 2 beetles. Level 3: 4 gaps, 3 spikes, 2 beetles.
- SNES changes: more colors per sprite (15 colors plus transparent, not 3 plus transparent), so Pip can have eyes, shading, and a clearer outline. More sprites on screen, so more beetles are possible, but do not add them in v1. Text on screen for hearts and level, instead of pictures only.
- What is unproven: this SNES version of Pip's Leap was not built or tested here. The numbers above are starting points to measure, not measured results. Measure the jump height and write it in section 4 before you call the template done.
