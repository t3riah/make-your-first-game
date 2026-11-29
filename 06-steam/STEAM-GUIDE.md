# Steam Guide: your game on a PC store

Steam is a bigger jump than SNES. The SNES is the same system with a bigger budget. Steam is a different engine, a different way to build, and a store with paperwork, a fee, and a review. Do Steam after the NES, and after the SNES if you can. Do not start here.

## What Steam is, in plain words

Steam is a shop for PC games. A player buys or downloads your game there, and Steam handles the download, updates, and payments. You build the game on your computer, then you submit it to Steam, and Steam checks it before it goes live.

## The tool: Godot 4

Godot is a free, open-source game engine. An engine is a program that does the hard parts for you: drawing, sound, input, and saving. You write your game in GDScript, a language that reads a lot like Python, inside Godot.

Download Godot from its official site, and use Godot 4, not Godot 3, for a new game.

Start from a template, do not start blank. The Godot Game Template, by Crystal Bit, is a generic starter project for Godot games. It handles the boring parts: menus, settings, scene changes with transitions, and pausing, so you only build the core loop.

- Template: https://github.com/crystal-bit/godot-game-template
- Demo and more: https://crystalbit.itch.io/godot-game-template

The template is MIT licensed. It has a placeholder menu and a placeholder gameplay scene. Replace the gameplay scene with your game. Its `release.sh` script can export Windows, Linux, and Mac builds, and it has GitHub Actions for automatic builds.

## The same system, in Godot

Pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship. The Mad Lib does not change. The numbers change, because a PC has no tile or sprite limit like a console. That freedom is a trap: without limits, a first game grows forever. Keep the NES discipline. One screen, one verb, three levels, exact numbers.

### One-page template, adapted for Steam

- Player: ___
- Goal: ___
- Verb: ___ (1 to 3 actions, same rule as before)
- Obstacle: ___
- Resource: 3 hearts. Lose 1 by ___.
- Loop: ___, get ___, face harder ___.
- Win: ___. Lose: ___.
- Ramp: level 1 ___, level 2 ___, level 3 ___.
- Space: one screen, 2D, no scrolling in v1.
- Feedback: flash, sound, score pop.
- Controls: keyboard and gamepad, say which key does what, in a table.
- Out of scope in v1: multiplayer, online features, achievements, leaderboards, Workshop, save files beyond a simple best score. Add Steam features only after the core loop is fun without them.

## Steam features, only after the core loop works

Godot does not have Steam built in. You add it with a plugin, after your game is playable.

GodotSteam is a plugin that gives Godot access to the Steamworks SDK: achievements, stats, Cloud saves, lobbies, and the Steam overlay. Find it in the Godot Asset Library, under Steam, at https://store.godotengine.org/search/?query=%23steam

Do not add GodotSteam, multiplayer, or online features before the core loop is fun. A game that is not fun offline is not fun with achievements.

## Shipping on Steam: Steam Direct

This is the part the engine does not do for you. Steam Direct is the way a new developer gets a game on Steam.

- Official page: https://partner.steamgames.com/steamdirect/
- Fee: $100 for each product, paid when you submit. It is not refundable, but Valve pays it back after your product reaches $1,000 in Adjusted Gross Revenue.
- Paperwork: sign the digital paperwork, then complete bank, tax, and identity verification. Valve says this takes 15 to 30 days.
- Waiting period: 21 days between paying the fee and releasing your first game.
- Coming Soon page: your store page must be public as a Coming Soon page for at least 2 weeks before release.
- Review: before your store page or game build goes live, Valve runs your game, checks your store page, and checks the build is configured correctly. Valve says this takes 1 to 5 days.

Start the Steam clock early. Build the store page while you build the game, not after it. Do not pay the $100 fee until the game is playable, because the 21-day wait and the review start from there, and a fee paid for an unfinished game does not make the game finished.

## Beginner traps

- Starting in a heavy 3D engine for a first small 2D game. Godot 4 in 2D is the simpler path here.
- Building from scratch instead of using the Godot Game Template. The template already has menus, settings, and scene changes. Rebuilding those is a week of work for no new gameplay.
- Adding Steamworks, multiplayer, or extra systems before the core loop is fun.
- Paying the $100 fee and building the store page last. Start the store page early, ship one playable greybox loop first.
- Assuming Steam promotes your game for you. Steam is a shop, not a marketing team. The Coming Soon page and wishlist are your job.

## What is unproven in this guide

No Steam game was built, submitted, or published here for v0.2.0. The Godot Game Template link, the Steam Direct fee, waiting period, Coming Soon rule, and review times above were checked live on the official pages, but no Godot project was built here, no Steamworks account was opened, and no fee was paid. Do not claim a Steam game exists until a Godot build runs on a PC and a store page exists.
