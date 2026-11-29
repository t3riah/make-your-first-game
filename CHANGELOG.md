# Changelog

All notable changes to this project will be documented in this file.
The format is based on Keep a Changelog, and this project adheres to Semantic Versioning.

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
- Level 3 of Pip's Leap was not bot-cleared. Spike at 192 then gap at 208 to 232 needs a late jump, beetles at speed 2. Needs a human play test in Mesen for fairness.
- Jump feel, gap fairness, and beetle timing still need a desktop play test in Mesen.
- Sound is silence in v1.
- Modern console SDKs, devkit prices, and Lotcheck/TRC details are NDA-gated.
