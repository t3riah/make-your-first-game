# Changelog

All notable changes to this project will be documented in this file.
The format is based on Keep a Changelog, and this project adheres to Semantic Versioning.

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
