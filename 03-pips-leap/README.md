# Pip's Leap

An original NES game, built in the C pipeline from the
sprite-move example. No copied characters, art, music, or levels.

## What it is

You are Pip, a small pebble runner. Run right, jump gaps,
jump over spikes and patrolling beetles, and reach the flag
at the right end of each level. 3 hearts. Touching a spike
or beetle costs 1 heart, with 60 frames of flashing
invincibility and a 16-pixel knockback left. Falling in a
gap costs 1 heart and respawns you at the level start.
Clearing a level restores 1 heart, up to 3. Reach the flag
in level 3 to win.

## Controls

- D-pad Left/Right: run, hold
- A: jump, press, only when on the ground or a platform
- Start: start, pause during play, restart after win or loss
- B, Select, D-pad Up/Down: unused in v1

## Screens, without text

There is no text rendering in v1, so screens are sprite scenes:
- Title: Pip standing on the ground at x 120, flag at the
  right end, a spike, 3 hearts top left. Start to play.
- Play: hearts top left, ground, platforms, spikes, beetles,
  flag at the right end.
- Pause: Start toggles, sprites freeze.
- Game over: spikes and beetles only, no Pip, no hearts.
  Start to restart.
- Victory: Pip in the centre with the flag and 3 hearts.
  Start to restart.

## Build and test

Build: make (cc65 2.19, cl65/ca65/ld65, NROM)
Tiles: python3 make_tiles.py regenerates tiles.chr
Validate: python3 ../../testing/scripts/validate-rom.py game.nes
Test: ~/workspace/nes-venv/bin/python test_game.py game.nes
Headless 60 frames: ~/workspace/nes-venv/bin/python ../../testing/scripts/run-headless.py game.nes 60

Verified Nov 29, 2026, v0.1.1: ROM 40,976 bytes, mapper 0,
2x16KB PRG, 1x8KB CHR, reset $8000, md5
0a07520e99151ef1d4cf646809d8084d. Headless test passed:
boot (title, level 1, 3 hearts, player at 16,200), Start
starts play, Right 20 frames 16 -> 56, jump apex py 174 in
the first frames and measured full jump height 36 pixels,
spike hit 3 -> 2 hearts with knockback to x 108, flag
advances to level 2. 60-frame headless run: framebuffer sum
209508352. A scripted bot cleared all 3 levels in 538
frames, finishing with 2 hearts, 0 hearts lost in level 3.

Level 3 fairness fix, v0.1.1: the old spike at x 192 sat
8 pixels before the 208-232 gap with a speed 2 beetle on
the same segment, so the jump that cleared the spike landed
in the gap. Spike 3 moved to x 24, beetle 1 slowed from
speed 2 to speed 1. See SPEC.md for the full reasoning.

Two bugs found and fixed by the headless test: segment ends
of 256 wrapped to 0 in an unsigned char, so the rightmost
ground segment never counted as ground; and landing used
only the sprite centre, so a jump landing on a segment
boundary fell through. Landing now uses the full 8-pixel
span, and touching a segment start counts.

## Still needs your play test

Jump feel, gap fairness, and beetle timing on all levels
still need a desktop play test in Mesen. The headless bot
proves level 3 can be cleared, not that it feels fair to a
human, and the new spike at x 24 sits 8 pixels from the
level start, so a human should check whether the opening
feels fair or too sudden. Sound is silence in v1. See
SPEC.md for exact numbers.

## Files

- main.c: game code, cc65 C with neslib
- SPEC.md: filled spec, exact numbers per level
- Makefile, nes.cfg, chr.s, lib/: copied from the working
  sprite-move example, not rebuilt from scratch
- tiles.chr: original placeholder tiles, from make_tiles.py
- test_game.py: headless test, reads game state from RAM
- game.map: linker map, BSS layout used by the test
