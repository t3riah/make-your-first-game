# Walkthrough: pick a platform, build a whole game

## The promise
You pick a platform. You are walked through the entire game, step by step, using the same principles every time. You finish with a game you can actually play.

## Step 0: Play first
Play Pip's Leap first. It is the proof. Run, jump, dodge, reach the flag. Three levels, three hearts. That is what a finished first game feels like. Then make yours.

The interactive way in is `docs/index.html`, or the live site at https://t3riah.github.io/make-your-first-game/. It plays Pip's Leap in the page, walks you through the Mad Lib, and builds your spec. That page is a browser recreation, not the real NES ROM, which is in `03-pips-leap/game.nes`.

## Step 1: Pick a platform
Start with NES. It is the smallest real set of limits, and the fastest to a working ROM.
The next step after NES is SNES. It is the closest step up: same Mad Lib, same spec, same templates, only the tool and the limits change. See `05-snes/SNES-GUIDE.md`. After SNES, try Game Boy (`07-gameboy/GAMEBOY-GUIDE.md`), then Genesis (`08-genesis/GENESIS-GUIDE.md`), then PlayStation 1 (`09-ps1/PS1-GUIDE.md`), then Steam PC (`06-steam/STEAM-GUIDE.md`), which is a bigger jump to a different engine. Genesis and PlayStation 1 have built starters in v0.4.0: a Genesis ROM and a PS1 `.ps-exe`, both boot-tested headless in v0.4.1 (BlastEm for Genesis, PCSX-Redux with OpenBIOS for PS1).
Later platforms plug into the same steps, only the tool, limits, and ship step change:
NES, SNES, Game Boy, Genesis, PlayStation 1, Steam PC, fantasy consoles, then gated consoles (Switch, PlayStation 5, Xbox) only after you have a playable PC build.

New here? Start with `GLOSSARY.md` for the words, and `FAQ.md` for the questions a total beginner actually asks. You do not need to know any of this before you start. The guides teach as you go.

For each platform, read its limits up front. Do not discover them after you draw art that breaks them.

## Step 2: Pick 1 of 7 templates
1. Run and jump
2. Pick up and throw
3. Key and gate, room by room
4. Score chase and survival
5. Grid and turn puzzle
6. Overworld plus interior
7. Hub tournament

Depth comes from one verb used in many ways, not from many verbs used once.

## Step 3: Fill the Mad Lib
11 pieces, in plain words: Player, Goal, Verb, Obstacle, Resource, Loop, Win, Lose, Ramp, Space, Feedback.
See GAME-MADLIB.md. If a piece is missing, the game feels empty or unfair. If a piece is vague, the player cannot tell if they are winning.

## Step 4: Fill the spec with exact numbers
Use SPEC-TEMPLATE.md, or the one-page proof template for Run and Jump.
Speed in pixels per frame. Hearts or lives. Spawn rules. Win and lose. Ramp numbers.
Palette, tiles, and sounds come last.

## Step 5: Build with the simplest tool for that platform
NES, no code: NESmaker.
NES, C code: cc65 + neslib, from the nesdoug lessons.
NES, assembly: ca65 + pinobatch nrom-template.
Steam PC: Godot 4 + Godot Game Template.
Do not start blank. Copy the working template, then change the nouns.

## Step 6: Playtest, greybox first
Build the smallest playable loop first. Greybox it. Playtest with strangers who get no explanation.
Use the Fun Check: 41 checks, watch silently, log deaths, time, and quit spots.
Cut to the Won't-have list before you add polish.

Still owed: the Mesen play test for Pip's Leap Level 3. A bot cleared all 3 levels in v0.1.1, but no human has played it for feel yet. The new spike at x 24 sits 8 pixels from the Level 3 start, so a human should check whether the opening feels fair or too sudden. Do not change Level 3 or its physics until that play test is done.

## Step 7: Ship
NES: a .nes ROM for emulators, tested in Mesen.
Steam: Steam Direct, $100 per app, Coming Soon page public at least 2 weeks.
Switch, PlayStation, Xbox: gated. Approval, NDA, devkit, certification. Build and prove on PC first, then apply with a playable build and a one-page pitch.
Legal: original code, art, and music only. Emulators are generally legal. Downloaded commercial ROMs and BIOS are not. Use IARC for ratings, free, via a participating storefront.

## What good looks like
A game is an activity with a challenge, rules, and a goal to win. The game design document is the living spine from pitch to ship. Playability, balance, and the player's experience decide whether a game works, not a great plot alone.
