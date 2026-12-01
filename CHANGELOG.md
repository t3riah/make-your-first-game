# Changelog

All notable changes to this project will be documented in this file.
The format is based on Keep a Changelog, and this project adheres to Semantic Versioning.

## [0.4.2] - 2026-12-01

### Fixed
- Genesis starter ground-tile erase bug: falling into the gap no longer erases one 8x8 ground tile at the gap's left edge. `erasePlayer()` in `08-genesis/starter/src/main.c` now restores the level tile under each of the player's 2x2 cells (green ground, yellow flag, blank otherwise) instead of blanking the rect. No change to jump physics, run speed, hearts, gap, flag, or level layout.
- Rebuilt natively with the extracted SGDK 2.11 toolchain (warning-free): `out/rom.bin`, 131,072 bytes, md5 `72c6a4521c8a680ca7f941efdb876a44` (was `7d89bd62b47cbb819da3f27396947e94`), header `SEGA MEGA DRIVE `, domestic name `FIRST LEAP`, reset vector `0x200`, checksum field `0x7ba9` (written by SGDK's `sizebnd`).
- Re-booted headless in BlastEm 0.6.3.4-1build1 (run 12, same scripted input as run 11, about 16 s / about 960 frames, no crash): title, `HEARTS 3`, player at (16, 176), flag at (288, 176), gap fall to 2 hearts and respawn to x 104, running jump clears the gap to x 264. Green ground pixels stay at 57,600 in the run and jump shots after the gap fall (was 57,200 in run 11). Full detail in `08-genesis/starter/BOOT-TEST.md`, screenshot `08-genesis/starter/boot-screenshot.png`.

### Still unproven
- Human play feel for the Genesis starter, win screen (player reached x 264, 8 px short of the flag trigger at x 272) and game over at 0 hearts, audio (none yet by design), real hardware.
- No SNES, Game Boy, or Steam ROM built or tested here yet. The exact unproven steps are written in each guide.
- The Mesen play test for Pip's Leap Level 3 is still owed. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. Pip's Leap code, physics, and Level 3 were not changed in v0.4.2. ROM md5 unchanged at 0a07520e99151ef1d4cf646809d8084d. PS1 starter and `docs/index.html` were not changed in v0.4.2.

## [0.4.1] - 2026-12-01

### Added
- Both v0.4.0 starters now BOOT, verified headless on this machine. Genesis: `08-genesis/starter/out/rom.bin` in BlastEm 0.6.3.4-1build1 (apt), about 16 s / about 960 frames under Xvfb. Title screen renders, START enters the game, player runs right, falls in the gap and loses a heart, respawns, and a running jump clears the gap. Pixel-measured: player at (16, 176), flag at (288, 176), ground 57,600 px (full ground minus the 32 px gap). Full detail, commands, and log in `08-genesis/starter/BOOT-TEST.md`, screenshot `08-genesis/starter/boot-screenshot.png`.
- PS1: `09-ps1/starter/first-game.ps-exe` in PCSX-Redux dev build a4f799db with its bundled OpenBIOS (524,288 bytes, md5 `77db0e3b84968c09a04f35d4fcfb097a`), no commercial BIOS used. Two boots, about 28-29 s each, log `PSYQo Application - starting`, flat-shaded cube spins on dark grey (58,58,58): two screenshots 8 s apart differ by 126,099 px (16.0% of the frame). Full detail, commands, and log in `09-ps1/starter/BOOT-TEST.md`, screenshot `09-ps1/starter/boot-screenshot.png`. DuckStation 0.1-13008 was tried first and does not boot here: it needs a BIOS image and its BIOS directory is empty; no commercial BIOS was downloaded.
- Root README and `01-start-here/WALKTHROUGH.md` now list both starters as boot-tested.

### Known issues
- Genesis starter: falling into the gap erases exactly one 8x8 ground tile at the gap's left edge (green pixels 57,600 to 57,200). Cause is `erasePlayer()` in `src/main.c` blanking tiles once the falling player's row reaches the ground row. Visual only, boot and play are unaffected. Fix direction is in `08-genesis/starter/BOOT-TEST.md`; not fixed in v0.4.1.

### Still unproven
- Human play feel for both starters, win screen and game over for the Genesis starter (player reached x 264, 8 px short of the flag trigger at x 272), exact frame rate / frame count for the PS1 starter (timed in seconds only), audio for both (dummy driver / no sound card here), real hardware, and a DuckStation boot (blocked on a BIOS image).
- No SNES, Game Boy, or Steam ROM was built or tested here yet. The exact unproven steps are written in each guide.
- The Mesen play test for Pip's Leap Level 3 is still owed. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. Pip's Leap code, physics, and Level 3 were not changed in v0.4.1. ROM md5 unchanged at 0a07520e99151ef1d4cf646809d8084d.

## [0.4.0] - 2026-11-30

### Added
- `08-genesis/starter/`: First Leap, an original run-and-jump Genesis starter in C (SGDK 2.11), now BUILT, not just source. `out/rom.bin`, 131,072 bytes, md5 `7d89bd62b47cbb819da3f27396947e94`, header `SEGA MEGA DRIVE `, domestic name `FIRST LEAP`, reset vector `0x200`. Run 2 px/frame, jump -11 with gravity 1, 55 px jump height, one 32 px gap, 3 hearts, yellow flag at x 288. Built natively on this machine from the extracted Doragasu SGDK image, because this VM cannot run containers at all. Two starter fixes were needed: the custom ROM header moved from `src/rom_header.c` (which duplicated SGDK's boot header and failed the link) into `src/boot/rom_head.c`, and the header `notes` field is 40 characters, not 48. Full detail in `08-genesis/starter/README.md` and `08-genesis/GENESIS-GUIDE.md`.
- `09-ps1/starter/`: a flat-shaded spinning PSYQo cube starter in C++20, now BUILT, not just source. `first-game.ps-exe`, 24,576 bytes, md5 `597f4c12becfde7f4db0f533ac1559e5`, magic `PS-X EXE`, entry `0x80010000`, size field `0x5800` matching the 22,528-byte payload. The MIPS toolchain was built from source on this machine (binutils 2.47, GCC 16.2.0, libgcc, libstdc++), after two failed attempts: GCC's tarball failed on file-ownership restore (`set -ex` aborted), and the first GCC build was killed at ~2 hours during libstdc++ configure; libstdc++ then failed on a half-configured directory missing `libtool`, fixed by deleting that directory and reconfiguring. Full detail in `09-ps1/starter/BUILD-LOG.md` and `09-ps1/PS1-GUIDE.md`.
- Root README and `01-start-here/WALKTHROUGH.md` now list the Genesis and PlayStation 1 starters as built.

### Still unproven
- Neither the Genesis ROM nor the PS1 `.ps-exe` has been booted in an emulator. No BlastEm, RetroArch, PCSX-Redux, or DuckStation was installed on this machine. The exact unproven steps are: open `08-genesis/starter/out/rom.bin` in BlastEm, and open `09-ps1/starter/first-game.ps-exe` in PCSX-Redux with OpenBIOS.
- One open note on the Genesis ROM: SGDK's own `sizebnd` wrote checksum `0x80fc`, while the textbook recomputation (sum of 16-bit words from $200) gives `0x3e93`. The value in the ROM is the one SGDK's tool wrote; emulators check the `SEGA` string, not this field.
- No SNES, Game Boy, or Steam ROM was built or tested here yet. The exact unproven steps are written in each guide.
- The Mesen play test for Pip's Leap Level 3 is still owed. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. Pip's Leap code, physics, and Level 3 were not changed in v0.4.0. ROM md5 unchanged at 0a07520e99151ef1d4cf646809d8084d.

## [0.3.0] - 2026-11-29

### Added
- Interactive site, `docs/index.html`, exported from the interactive edition, with a `docs/.nojekyll` file. Pick a platform, play Pip's Leap in the page, fill the Mad Lib builder, and get a spec with exact numbers. Live at https://t3riah.github.io/make-your-first-game/ once GitHub Pages is on. The page is a browser recreation, not the real NES ROM, which stays in `03-pips-leap/game.nes`. The only change to the exported page is a one-line header comment saying so.
- `08-genesis/GENESIS-GUIDE.md`: total-beginner guide, teaches as you go. Tool is SGDK 2.11 in C, no assembly needed to start. Setup for Windows, Linux, and macOS, verified live on the official SGDK pages. Authentic limits in one checklist: 68000 at 7.67 MHz, 64KB work RAM, 64KB video RAM, 320x224, 61 colors from 512, 80 sprites, 20 per line, no floating point, use fix16/fix32. Beginner traps: indexed PNGs only, divisible by 8, at most 15 colors plus transparent per palette, no float, no space in the GDK path. One-page Run and Jump template adapted for Genesis.
- `09-ps1/PS1-GUIDE.md`: total-beginner guide, teaches as you go. Tool is PSYQo in C++ with the PSX.dev VS Code extension. Do NOT start with original Psy-Q. Setup verified live on the PSX.Dev extension page, PCSX-Redux, and DuckStation. Authentic limits in one checklist: MIPS R3000A at 33.8688 MHz, 2MB RAM, 1MB VRAM, 320x240, about 3,000 textured polygons at 60fps, no Z-buffer, no perspective correction. Beginner traps: draw far polygons first, keep polygons small, test with enhancements off, do not download a commercial BIOS. One-page Run and Jump template adapted for PlayStation 1.
- Root README and `01-start-here/WALKTHROUGH.md` now point to `docs/index.html` as the interactive way in, and list Genesis and PlayStation 1 as full guides.

### Still unproven
- No Genesis ROM was built or tested here. The exact unproven step is: download SGDK 2.11, set `GDK`, install Java, copy `sample/basics/hello-world`, run `make`, and open `out/rom.bin` in BlastEm.
- No PS1 build was made or tested here. The exact unproven step is: install VS Code and the PSX.Dev extension, open the panel, install the tools, create a PSYQo cube template, build it, and open the `.ps-exe` in PCSX-Redux.
- The Mesen play test for Pip's Leap Level 3 is still owed. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. Pip's Leap code, physics, and Level 3 were not changed in v0.3.0. ROM md5 unchanged at 0a07520e99151ef1d4cf646809d8084d.

## [0.2.0] - 2026-11-29

### Added
- SNES is the next platform after NES, and the reason is in the changelog, not just in the guide: it is the closest step up, same Mad Lib, same spec, same templates, only the tool and the limits change. Steam is later, because it is a bigger jump to a different engine.
- `05-snes/SNES-GUIDE.md`: total-beginner guide, teaches as you go, plain words. Tool is PVSnesLib in C, no assembly needed to start. Setup for Windows, Mac, and Linux, verified live on the official PVSnesLib pages. Authentic limits in one checklist: 65816 up to 3.58 MHz, 128KB WRAM, 64KB VRAM, 256x224, Mode 1 most common, 256 colors from 32,768, 128 sprites, 32 per scanline, 34 8x8 tiles per line. Beginner traps: no framebuffer, no video memory writes outside VBlank, test on bsnes or Mesen, not old inaccurate emulators.
- `05-snes/SNES-ONE-PAGE-TEMPLATE.md`: the same 11-piece Mad Lib, adapted to SNES, with exact numbers to fill in, and a worked Run and Jump example using SNES numbers.
- `05-snes/SNES-SPEC-TEMPLATE.md`: the NES spec template, adapted for the SNES, with player, tiles, palettes, and cartridge type sections rewritten for LoROM/HiROM and 15 colors per sprite.
- `05-snes/SNES-STARTER.md`: how to copy PVSnesLib hello_world, set PVSNESLIB_HOME, run make, and get a .sfc.
- `06-steam/STEAM-GUIDE.md`: Godot 4 plus the Godot Game Template, Steam Direct $100, Coming Soon page at least 2 weeks, review 1 to 5 days, 21-day wait, GodotSteam for achievements. One-page template adapted for Steam.
- `07-gameboy/GAMEBOY-GUIDE.md`: GBDK-2020 in C, limits 160x144, 40 sprites, 10 per line, 4 shades on the original Game Boy, 56 colors on the Game Boy Color. Trap: video memory outside VBlank, and do not follow pre-2020 tutorials.
- `01-start-here/GLOSSARY.md`: 20 terms, one sentence each, plain definitions for ROM, mapper, sprite, tile, palette, VBlank, emulator, frame, and more.
- `01-start-here/FAQ.md`: 10 questions a total beginner actually asks, with short answers.
- `01-start-here/WALKTHROUGH.md` now names SNES as the next step after NES, and says the Mesen play test for Pip's Leap Level 3 is still owed.

### Fixed
- Root README corrected the Pip's Leap beetle speeds: in level 3, beetle 1 is speed 1 and beetle 2 is speed 2, after the v0.1.1 fairness fix. The old line said speed 2 in level 3 for both beetles.

### Still unproven
- No SNES ROM was built or tested here. The setup steps, links, and limits were checked live on the official PVSnesLib pages and the Breakout tutorial, but the Hello World build was not run on this machine. The exact unproven step is: download the PVSnesLib release, set PVSNESLIB_HOME, run make in snes-examples/hello_world, and open the .sfc in bsnes or Mesen.
- No Game Boy ROM was built or tested here, and no Steam game was built, submitted, or published here. The exact unproven steps are written in each guide.
- The Mesen play test for Pip's Leap Level 3 is still owed. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. Pip's Leap Level 3 and its physics were not changed in v0.2.0.

## [0.1.1] - 2026-11-29

### Fixed
- Level 3 fairness in Pip's Leap. The old spike at x 192 sat 8 pixels before the 208-232 gap with a speed 2 beetle on the same segment, so the jump that cleared the spike landed in the gap. Spike 3 moved from x 192 to x 24, on the first ground segment 0-40. Beetle 1, patrol 124-148, slowed from speed 2 to speed 1, because it shared its segment with spike x 136. All gaps stay 24 pixels, all ground segments and platforms unchanged, beetle 2 stays at speed 2, jump physics, run speed, hearts, and flag unchanged. Level 3 stays harder than level 2: one more gap, one more spike, and one beetle at speed 2.
- The headless bot in test_game.py now attempts all 3 levels and reports whether level 3 clears, instead of stopping at level 2. It plans short hops (a jump lasts 18 frames and travels 36 pixels holding Right, so it holds Right for only k air frames to land at px + 2 + 2k) and times beetles by predicting their position at landing. Two bot bugs found while proving this: it stopped seeing a gap 2 pixels before a segment edge (checked x1 > px + 8 instead of x1 > px), and it walked off an edge when a gap jump was blocked by a beetle at the landing spot instead of waiting.

### Verified
- ROM md5 0a07520e99151ef1d4cf646809d8084d, validate-rom.py OK, mapper 0, 2x16KB PRG, 1x8KB CHR, reset $8000. 60-frame headless run OK, framebuffer sum 209508352.
- All 6 existing headless tests still pass (boot, Start, Right, jump, spike, flag).
- Bot cleared all 3 levels in 538 frames, finishing with 2 hearts, 0 hearts lost in level 3. It lost 2 hearts in level 2 in that run.

### Known gaps
- Level 3 was not human play tested. The new spike at x 24 sits 8 pixels from the level start, so a human should check in Mesen whether the opening feels fair or too sudden. Jump feel, gap fairness, and beetle timing on all levels still need that play test. The bot proves level 3 can be cleared, not that it feels fair.

## [0.1.0] - 2026-11-29

### Added
- NES-first system, checked live across 12 platforms, 12 of 12 verified.
- Walkthrough: play first, pick a platform, pick a template, fill the Mad Lib, fill the spec, build, playtest, ship.
- Game Mad Lib: 11 pieces, 7 reusable templates.
- NES spec template, and a one-page Run and Jump proof template with exact numbers.
- Pip's Leap, original NES run-and-jump proof game, cc65 C with neslib, NROM.
  - ROM: 40,976 bytes, mapper 0, validated. Headless test passed: boot, Start, Right 20 frames, jump, spike hit, flag advances to level 2.
  - Measured jump height 36 pixels, not the spec's about 40. SPEC records the measured 36.
  - Two bugs found and fixed by the headless test: ground segment ends wrapping, and landing on a segment edge falling through.
- Platforms guide for NES, SNES, Game Boy, Genesis, PlayStation 1, Steam PC, fantasy consoles, Switch, PS5/Xbox, core design, art/audio, legal/publishing.

### Known gaps
- Level 3 of Pip's Leap was not bot-cleared in v0.1.0; fixed in v0.1.1, see above. It still needs a human play test in Mesen for fairness.
- Jump feel, gap fairness, and beetle timing still need a desktop play test in Mesen.
- Sound is silence in v1.
- Modern console SDKs, devkit prices, and Lotcheck/TRC details are NDA-gated.
