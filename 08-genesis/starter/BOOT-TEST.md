# First Leap: headless boot test (BlastEm, Dec 1, 2026)

## Verdict

**The ROM boots and plays.** Title screen renders, START enters the game,
the player runs right, falls into the gap and loses a heart, respawns,
and a running jump clears the gap. No crash, no blank screen. Run 12
(Dec 1, 2026, v0.4.2) re-booted the rebuilt ROM after the ground-tile
erase fix and verified the fix: green ground stays at 57,600 px after
the gap fall, no tile erased.

## Run 12: re-boot after the ground-tile fix (v0.4.2)

- Run 12, Dec 1, 2026, about 06:35 EST. Same scripted input as run 11
  (`run-boot12.sh`, a copy of `run-boot11.sh` writing `shot12-*.png`
  and `blastem12.log` so the run 11 evidence is preserved):
  Enter (START, held 1 s), Right (held 2 s), then Right + A (jump).
  BlastEm alive about 16 s (about 960 frames), no crash, no blank
  screen. Log SHA1 `27b7396dc73003efba2149bce771a7cabf79ded6`.
- ROM: `out/rom.bin`, rebuilt after the fix, 131,072 bytes, md5
  `72c6a4521c8a680ca7f941efdb876a44` (was
  `7d89bd62b47cbb819da3f27396947e94` in v0.4.1). Header unchanged:
  `SEGA MEGA DRIVE `, domestic name `FIRST LEAP`, reset vector
  `0x200`, checksum field `0x7ba9` (written by SGDK's `sizebnd`;
  see the checksum note in README.md). Build was warning-free.
- Fix, in `src/main.c`: `erasePlayer()` no longer blanks the
  player's 2x2 tile rect. It now restores the level tile under each
  cell: green for ground tiles (rows 24-27, outside the gap),
  yellow for flag tiles (36-37, 22-23), blank otherwise. No change
  to jump physics, run speed, hearts, gap, flag, or level layout.
- Measured from pixels, same geometry as run 11 (screen colours
  read (255,49,49) red, (49,174,49) green, (255,206,49) yellow):
  - **Title** (`shot12-title.png`): white text only, no red/green/
    yellow, same as run 11.
  - **Play** (`shot12-play.png`, also copied to
    `boot-screenshot.png`): red player 16x16 at game (16.0, 176.8),
    yellow flag at (288.0, 176.8), green ground 57,600 px.
  - **Run** (`shot12-run.png`): player at game x 104.0 on the
    ground, green ground **57,600 px** (was 57,200 in run 11: the
    one erased tile is gone). The player fell in the gap, lost a
    heart, respawned, and ran to x 104, exactly as in run 11.
  - **Jump** (`shot12-jump.png`): player at game x 264.0 on the
    ground, green ground **57,600 px**, hearts still 2. The running
    jump still clears the gap.

## Emulator

- BlastEm, apt package `blastem 0.6.3.4-1build1` (binary reports
  `blastem 0.6.3-pre`), installed with `apt-get install -y blastem`
  (also pulled in `libglew2.2`). Binary is `/usr/games/blastem`,
  which is not on the default PATH.
- System packages do not survive a VM replacement. Reinstall with the
  command above before re-running this test on a fresh VM.

## Boot command

Run from `08-genesis/starter/boot-test/` (script `run-boot11.sh` there):

```
xvfb-run -a -s "-screen 0 1024x768x24" ./run-boot11.sh
```

which runs, inside the virtual display:

```
SDL_AUDIODRIVER=dummy /usr/games/blastem -g out/rom.bin
```

Two environment facts matter; both were found the hard way over runs
1-10 (all scripts and screenshots kept in `boot-test/`):

1. **Audio:** with no audio device BlastEm shows a modal `Fatal Error:
   Unable to open SDL audio: ALSA: Couldn't open audio device` and the
   game never renders. `SDL_AUDIODRIVER=dummy` fixes it.
2. **Video/config:** with the stock GL path BlastEm pops a modal
   `BlastEm Info: Failed to set vsync to off: That operation is not
   supported` under Xvfb and sits idle behind it (0.5% CPU) until the
   dialog is dismissed. The working setup is a user config at
   `~/.config/blastem/blastem.cfg` that is a full copy of
   `/etc/blastem/default.cfg` with `gl off` (SDL2 fallback renderer).
   With that config there is no dialog, the window is 800x600, and
   keyboard input works. Warning: a *partial* user config (only a
   `video { vsync on }` section) suppressed the dialog but also broke
   all keyboard input: no key reached the emulator in any of the runs
   that used it, including BlastEm's own screenshot key. Do not use a
   partial config; copy the whole default and change one line.
   (Note: the log still prints `SDL2 Render Driver: opengl` even with
   `gl off` plus `-g`; the observed behaviour is what changed, not
   the log line.)

Input was driven with `xdotool` against the BlastEm window:
Enter (START, held 1 s), Right (held 2 s), then Right + A (jump).

## Run

- Run 11, Dec 1, 2026, about 06:25 EST. BlastEm alive about 16 s
  (about 960 frames at the nominal 60 fps NTSC rate; BlastEm 0.6.3
  has no frame counter, so the frame count is wall-clock derived and
  cross-checked against player movement below). CPU about 34% while
  emulating. Process exited cleanly when killed; no crash.
- ROM: `out/rom.bin`, 131,072 bytes, md5
  `7d89bd62b47cbb819da3f27396947e94`, unchanged by this test
  (no rebuild was needed, none was done).

## What was on screen (measured from pixels, not eyeballed)

Screenshots are 1024x768 captures of the virtual display. BlastEm
window 800x600 at (112, 84); the 320x224 game is scaled 2.5x to
800x560 with 20 px bars top and bottom, so game coordinate =
(screen - 112) / 2.5 horizontally, (screen - 104) / 2.5 vertically.
Colours match the palette in `src/main.c` exactly
(red `0xE02020`, green `0x20A020`, yellow `0xE0C020`, white text).

- **Title** (`boot-test/shot11-title.png`): white text only, no
  red/green/yellow. `FIRST LEAP / A RUN AND JUMP STARTER / PRESS START`
  at game x 73-246, y 82-120. Exactly the title screen in `main.c`.
- **Play, after START** (`boot-screenshot.png`, copy of
  `boot-test/shot11-play.png`): `HEARTS 3` at game (9-71, 10-16).
  Red player 16x16 at game (16.0-31.6, 176.8-192.4): exactly the
  start position (16, 176). Green ground y 192.8-224.4, 57,600
  screen px: full ground minus the 32 px gap (320-32) x 32 tiles at
  2.5x scale is exactly 57,600 px, so the gap is present and 32 px
  wide. Yellow flag 16x16 at game (288.0-303.6, 176.8-192.4):
  exactly (288, 176).
- **Run, after holding Right 2 s** (`boot-test/shot11-run.png`):
  `HEARTS 2`, player at game x 104.0-119.6 on the ground. The player
  ran right, fell into the gap, lost one heart, respawned at x 16,
  and ran right again to x 104 while Right was still held: 68 frames
  to the gap edge plus about 10 falling frames plus about 42 frames
  after respawn accounts for the position within a few frames at
  60 fps. Heart loss and respawn both work as designed.
- **Jump, after Right + A** (`boot-test/shot11-jump.png`): player at
  game x 264.0-279.6 on the ground, just left of the flag (win needs
  x 272). Hearts still 2: the running jump carried the player over
  the gap with no second heart lost. Jump works as designed.

## Emulator log excerpt (`boot-test/blastem11.log`)

```
width: 800, height: 600
SDL2 Render Driver: opengl
Window created with size: 800 x 600
config says: 512
Initialized audio at frequency 48000 with a 1024 sample buffer, 32-bit float format
Added 19 game controller mappings from gamecontrollerdb.txt
Product ID: 00000001
SHA1: c008ea392c90f6c90aba49373a21c35566734420
Not found in ROM DB, examining header

IO port 1 connected to gamepad #1 with type '6-button gamepad'
IO port 2 connected to gamepad #2 with type '6-button gamepad'
IO port EXT connected to device 'None'
Loaded SRAM from /home/hatch/.local/share/blastem/rom/save.sram
Saving screenshot to /home/hatch/blastem_20261201_062553.png
Saved SRAM to /home/hatch/.local/share/blastem/rom/save.sram
```

(`X connection to :100 broken` at the end is the script killing the
virtual display after BlastEm was already killed, not a crash. The
earlier `Fatal Error` audio dialog and the vsync dialog appear only
without the `SDL_AUDIODRIVER=dummy` / `gl off` setup above.)

## One bug found in run 11, FIXED in run 12 (v0.4.2)

After the player falls into the gap, the green pixel count dropped
from 57,600 to 57,200 screen px: exactly one 8x8 ground tile was
missing at the gap's left edge (visible as a small step in the
ground in `shot11-run.png` and `shot11-jump.png`). Cause, from
reading `src/main.c`: `erasePlayer()` filled the player's old 2x2
tile rect with blank, and once the falling player's `playerY / 8`
reached row 24 it erased a ground tile. Fix: `erasePlayer()` now
restores the level tile under each cell (green ground, yellow flag,
blank otherwise) instead of blanking. Run 12 verified it: green
stays at 57,600 px in the run and jump shots after the gap fall.
No other game numbers changed.

## Still unproven

- Human play feel: jump height (55 px), run speed, and gap
  clearance were verified by pixel positions and frame math, not by
  a person playing it.
- Controls on real hardware or a real keyboard: input here was
  scripted `xdotool` key events, not a human at a keyboard.
- Level completion: the player reached x 264, 8 px short of the
  flag trigger (x 272); no win screen (`YOU WIN!`) was observed,
  and game over at 0 hearts was not observed either.
- Sound: there is none yet by design, and audio was a dummy driver.
- The checksum-field note in the README (SGDK `sizebnd` value
  `0x7ba9` on this build, `0x80fc` on the v0.4.1 build, vs textbook
  recomputation `0x3e93`) is unchanged: BlastEm boots the ROM
  regardless.
