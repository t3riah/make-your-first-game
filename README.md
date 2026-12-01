# Make Your First Game

A total beginner can start here with no knowledge. The tool teaches as you go.

Pick a platform. Get walked through the entire game, step by step, using the same principles every time. Finish with a game you can actually play.

## Start here

The interactive way in: open `docs/index.html`, or the live site at https://t3riah.github.io/make-your-first-game/. Pick a platform, play Pip's Leap in the page, fill the Mad Lib builder, and get a spec with exact numbers. That page is a browser recreation, not the real NES ROM.

1. Play Pip's Leap first. It is the proof. See `03-pips-leap/game.nes`, a real NES ROM. Open it in Mesen or FCEUX. Run, jump, dodge, reach the flag. Three levels, three hearts.
2. Read `01-start-here/WALKTHROUGH.md`. Seven steps: play first, pick a platform, pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship.
3. Read `01-start-here/NES-FIRST-SYSTEM.md`. The full system, with all 12 platforms, tools, limits, templates, and legal notes, checked live Nov 28, 2026.

## The spine

From Game Design Essentials (Briar Lee Mitchell, 2012): a game is an activity with a challenge, rules, and a goal to win. The game design document is the living spine from pitch to ship.

Fill these 11 pieces, in plain words, before you build:
Player, Goal, Verb, Obstacle, Resource, Loop, Win, Lose, Ramp, Space, Feedback.

Then pick 1 of 7 templates:
Run and jump, Pick up and throw, Key and gate room by room, Score chase and survival, Grid and turn puzzle, Overworld plus interior, Hub tournament.

## Templates

- `02-templates/GAME-MADLIB.md` - the 11 pieces, with a filled example
- `02-templates/ONE-PAGE-PROOF-TEMPLATE.md` - Run and Jump, NES, exact numbers
- `02-templates/SPEC-TEMPLATE.md` - full NES spec, one game per spec

## Pip's Leap: the proof game

Original only. No copied characters, art, music, or levels.

You are Pip, a small pebble runner. Run right, jump gaps, jump over spikes and patrolling beetles, reach the flag at the right end of each level. 3 hearts.

- Run: 2 pixels per frame
- Jump: A press only, on ground. Initial velocity -9, gravity +1, max fall 6. Measured height 36 pixels.
- Gaps: 24 pixels wide
- Flag: x 232, y 192
- Spike: costs 1 heart, 60 frames invuln, knockback 16 pixels left
- Beetle: patrols one ground segment, speed 1 in levels 1 and 2. In level 3, beetle 1 is speed 1 and beetle 2 is speed 2, after the v0.1.1 fairness fix.

Build it: `cd 03-pips-leap && make` (cc65 2.19, NROM, 32KB PRG, 8KB CHR).
Test it: see `03-pips-leap/README.md` and `03-pips-leap/SPEC.md`.
Headless test passed Nov 29, 2026: boot, Start, Right 20 frames, jump, spike hit, flag advances to level 2. A bot cleared levels 1 and 2.
Still needs a human play test in Mesen: jump feel, gap fairness, beetle timing. v0.1.1 fixed level 3 fairness (spike 3 moved from x 192 to x 24, beetle 1 slowed to speed 1) and a bot cleared all 3 levels in 538 frames with 2 hearts left. The new spike at x 24 sits 8 pixels from the level start, so a human should check whether the opening feels fair or too sudden.

## Platforms

See `04-platforms/PLATFORMS.md` for the one-line guide to all 12: NES, SNES, Game Boy, Genesis, PlayStation 1, Nintendo Switch, PlayStation 5 / Xbox, Steam PC, fantasy consoles, core design, art and audio, legal and publishing.

NES first. SNES is the next step after NES: same system, bigger budget, see `05-snes/SNES-GUIDE.md`. Then Game Boy (`07-gameboy/GAMEBOY-GUIDE.md`), then Genesis (`08-genesis/GENESIS-GUIDE.md`), then PlayStation 1 (`09-ps1/PS1-GUIDE.md`), then Steam PC (`06-steam/STEAM-GUIDE.md`), where Godot 4 is simplest. Genesis and PlayStation 1 now have built starters, not just guides: `08-genesis/starter/out/rom.bin` (131,072 bytes, built with SGDK 2.11) and `09-ps1/starter/first-game.ps-exe` (24,576 bytes, built with PSYQo). Both now boot headless, verified Dec 1, 2026 (v0.4.1): the Genesis ROM in BlastEm 0.6.3, the PS1 `.ps-exe` in PCSX-Redux with OpenBIOS. See each starter's `BOOT-TEST.md`. Switch and PS5 / Xbox are gated: no public export, approval plus devkit plus certification first. Build and prove on PC first.

New here? Start with `01-start-here/GLOSSARY.md` for the words, and `01-start-here/FAQ.md` for the questions a total beginner actually asks.

## Legal

Original code, art, and music only. Emulators are generally legal. Downloaded commercial ROMs and BIOS are not. Owning a cartridge does not make downloading someone else's ROM legal. Do not use Nintendo or Sony logos, characters, music, BIOS, or assets in homebrew.

License: MIT, see LICENSE.
