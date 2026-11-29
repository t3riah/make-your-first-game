# Simplest Game Design System: NES First

Louie choice, Nov 28, 2026: prove it on NES first. Then Steam, then modern consoles.
Research: 12 of 12 lanes checked live, Nov 28-29, 2026. No invented links.

## Spine: fill before you build

From Game Design Essentials (Mitchell, 2012, read in full Nov 16) and the NES Mad Lib at ~/workspace/nes-dev-pipelines/GAME-MADLIB.md

A game is an activity with a challenge, rules, and a goal to win. The GDD is the living spine from pitch to ship.

Fill these 11 pieces, in plain words:
1. Player
2. Goal
3. Verb: 1 to 3 actions you repeat
4. Obstacle
5. Resource: health, lives, time, moves, ammo
6. Loop: minute loop, plus session loop
7. Win: exact end condition
8. Lose: exact end condition
9. Ramp: how it gets harder, with numbers
10. Space: single screen, scrolling, room by room, grid, overhead
11. Feedback: flash, sound, bounce, score pop

Then pick one of 7 templates:
1. Run and jump
2. Pick up and throw
3. Key and gate, room by room
4. Score chase and survival
5. Grid and turn puzzle
6. Overworld plus interior
7. Hub tournament

Then fill the NES spec at ~/workspace/nes-dev-pipelines/SPEC-TEMPLATE.md with exact numbers: speed in pixels per frame, hearts or lives, spawn rules, win/lose.

## NES: simplest path in order

### 1. No code: NESmaker
Best for a first game. No-code GUI, prebuilt genre modules (platformer, adventure, maze, shooter), built-in pixel, sprite, and screen editors, one-click ROM build.
- https://www.thenew8bitheroes.com/buynesmaker
- Paid. Windows only. Not installed here, no license bought.

### 2. C code: cc65 + neslib
Best for a coder who wants real code without assembly. Plain C, short lessons, downloadable examples.
- nesdoug, How to Program an NES Game in C: https://nesdoug.com/2018/09/05/01-our-first-program/
- Free. Already here: 01-cc65-c in ~/workspace/nes-dev-pipelines, ROM built and validated.

### 3. Assembly: ca65 + pinobatch nrom-template
Best for full control and authenticity. Use the template, do not start blank.
- Template: https://github.com/pinobatch/nrom-template
- Free. Already here: 02-ca65-asm in ~/workspace/nes-dev-pipelines, ROM built and validated.

Reference to check any limit against:
- NESdev Wiki, Programming guide: https://www.nesdev.org/wiki/Programming_guide
- Free.

### NES authentic limits: one-page checklist
- CPU: Ricoh 2A03 6502 at 1.79 MHz
- RAM: 2KB work RAM
- Screen: 256x240, 256x224 visible
- Tiles: 8x8, 256 tiles per pattern table
- Sprites: 64 total, 8 per scanline
- Color: 25 on screen, from 54 usable of 64. 4 background palettes and 4 sprite palettes, 3 colors plus shared backdrop each. Background palette granularity 16x16.
- Default mapper: NROM, 32KB PRG-ROM, 8KB CHR-ROM, 2KB RAM, no scrolling beyond one screen
- PPU writes only in vblank. CPU talks to PPU only via $2000-$2007.
- Reset scroll after PPU writes: $2000 once, $2005 twice, or the screen shows only the top-left.

### Beginner trap
Do not draw or code as if limits do not apply, and do not write to the PPU outside vblank. More than 25 colors, more than 8 sprites per line, or per-pixel palettes means flicker, dropped sprites, or corrupt scroll. Do not start on MMC1/MMC3 or raw assembly with no template.

### Test
Mesen or FCEUX. Headless test where possible. Then play test on desktop in Mesen.

## Core design: one-page GDD

Use the Unity one-page template, free:
- https://unity.com/blog/one-page-game-design-document
- Title, one-sentence concept, core loop in 3 to 4 verbs, goal/win/lose, controls, Must/Should/Could/Won't-have, look and sound, inspiration, audience, Done means, milestones.

Level design, free book:
- The Level Design Book: https://book.leveldesignbook.com/

Playtest checklist, 41 checks:
- The Fun Check: https://www.aigamebootcamp.com/guides/fun-check
- Watch silently, log deaths, time, quit spots. Ask after play: Frustrating, Favourite, Wanted, Wand, Doing, Describe.

Trap: do not write a long multi-page GDD and add features, story, art, and polish before the core loop is playable. Greybox first, playtest with strangers who get no explanation, then cut to the Won't-have list.

## Art and audio: simplest free tools

- Pixel art: Piskel, https://www.piskelapp.com/ - free, browser, 32x32 canvas, onion skinning, GIF and spritesheet export.
- Palettes: Lospec, https://lospec.com/palette-list - free, start with PICO-8 16, Sweetie 16, Endesga 16/32, or Game Boy 4.
- Chiptune: BeepBox, https://beepbox.co/ - free, browser, click notes on a grid, square/triangle/sawtooth/noise, WAV/MIDI export, song saved in the URL.
- NES audio: FamiStudio or Dn-FamiTracker, 2 pulse plus 1 triangle plus 1 noise channel.

Rules: start 16x16, 4 to 16 colors, 2 to 4 frame idle/walk. Scale with nearest-neighbour only, never smooth scaling.

## Other platforms: one line each

### SNES
Best simple tool: PVSnesLib, C instead of 65816 assembly.
- Tutorial: https://mhughson.github.io/mbh-pvsneslib-breakout-tutorial/
- Repo: https://github.com/alekmaul/pvsneslib
- Limits: 65816 up to 3.58 MHz, 128KB WRAM, 256x224, Mode 1 most common, 256 colors on screen from 32,768, 128 sprites, 32 per scanline.
- Trap: do not treat it like a framebuffer. No direct pixel drawing, no VRAM writes outside VBlank.

### Game Boy / Game Boy Color
Best simple tool: GBDK-2020, C instead of SM83 assembly.
- Docs: https://gbdk.org/docs/api/docs_getting_started.html
- Cheat sheet: https://gbdev.io/gb-asm-tutorial/cheatsheet.html
- Limits: 160x144, DMG 4 shades, GBC 56 colors on screen, 40 sprites, 10 per scanline, 4 sound channels.
- Trap: do not touch VRAM outside VBlank, and do not follow pre-2020 GBDK tutorials.

### Sega Genesis / Mega Drive
Best simple tool: SGDK 2.11, C instead of 68000 assembly.
- Repo: https://github.com/Stephane-D/SGDK
- Graphics guide: https://megacatstudios.medium.com/sega-genesis-mega-drive-vdp-graphics-guide-v1-2a-e14093f71a33
- Limits: 68000 at 7.67 MHz, 64KB RAM, 320x224, 61 colors on screen, 80 sprites, 20 per scanline, no FPU, use fix16/fix32, never float.
- Trap: indexed PNGs only, divisible by 8, max 15 colors per sprite/tile palette.

### PlayStation 1
Best simple tool: PSYQo with the PSX.dev VS Code extension. Do not start with original Psy-Q.
- Start: https://www.psx.dev/getting-started
- Quickstart: https://www.psx.dev/quickstart
- Limits: MIPS R3000A 33.8688 MHz, 2MB RAM, 1MB VRAM, 320x240, about 3,000 textured polys at 60fps, no Z-buffer, no perspective correction, affine texture warping.
- Trap: testing only on ePSXe does not enforce real limits. Test on DuckStation and real hardware.

### Fantasy consoles / emulator-friendly
Best simple tool: TIC-80, free and open. One window, built-in code, sprite, map, SFX, and music editors.
- Learn: https://tic80.com/learn
- Course: https://borbware.github.io/tic80-basics/tic80-basics/0-what-is-tic80
- PICO-8 resources: https://www.lexaloffle.com/pico-8.php?page=resources - $14.99, 128x128, 16 colors, 32k cart.
- Trap: do not put logic in draw code, do not forget cls() every frame, and do not start new work on LIKO-12, archived Jan 2024.

### Steam PC
Best simple tool: Godot 4 with GDScript, plus Godot Game Template.
- Template: https://raw.githubusercontent.com/crystal-bit/godot-game-template/main/readme.md
- Steam checklist, 99 steps: https://ludovite.com/templates/steam-store-submission
- Steamworks for Godot: https://store.godotengine.org/asset/godotsteam/godotsteam-gdextension/?url_changed=true
- Facts: Steam Direct $100 per app, recouped after $1,000 adjusted gross revenue. Coming Soon page public at least 2 weeks. Store/build reviews typically 3 to 5 business days each.
- Trap: do not build from scratch instead of a template, and do not pay the $100 fee or build the store page last. Ship one playable greybox loop first.

### Nintendo Switch: gated
No public or legal Switch export for any engine. Free registration, NDA, approval, devkit, Lotcheck.
- Register: https://developer.nintendo.com/register
- Unity console page: http://unity.com/solutions/console
- Godot console explainer: https://godotengine.org/consoles/
- Trap: a retail Switch cannot run unsigned dev builds. Homebrew Godot builds do not ship to the eShop.

### PlayStation 5 / Xbox Series: gated
Build and prove the game on PC first, then apply with a playable build and a one-page pitch.
- Xbox: https://learn.microsoft.com/en-us/gaming/game-publishing/onboarding/onboarding-join-id-at-xbox
- Godot consoles: https://docs.godotengine.org/en/4.3/tutorials/platform/consoles.html
- Godot has no official PS5/Xbox export. W4 Games middleware is $800 per year per platform Starter, under $300k revenue, or use a porting house.
- Trap: downloading Unity, Unreal, or Godot does not equal PS5/Xbox export.

## Legal and publishing

- IARC questionnaire is free and instant, via a participating storefront, and generates ESRB, PEGI, USK, and other ratings at once: https://globalratings.com/faq/
- Steam Direct: https://partner.steamgames.com/steamdirect/
- Nintendo Developer FAQ: https://developer.nintendo.com/faq
- Emulators are generally legal. Downloaded commercial ROMs and BIOS are not. Owning a cartridge does not make downloading someone else's ROM legal. Abandonware is not public domain.
- Do not use Nintendo or Sony logos, characters, music, BIOS, or assets in homebrew. Do not understate content on the IARC/ESRB questionnaire.
- Console certification cheat sheet: https://code-note-vr.vercel.app/console-development---certification - plan at least 2 cert rounds, 2 to 4 weeks for PlayStation.

## Gaps to note

Modern console SDKs, devkit prices, and Lotcheck/TRC details are NDA-gated. Switch, PS5, and Xbox paths here rely on official portal pages and middleware pricing, not the SDKs themselves. Some retro tutorials are outdated for current tool versions: Ohsat SGDK, pre-2020 GBDK. LIKO-12 is archived. Psy-Q is not recommended for new PS1 work, PSYQo is.

## Next step

Pick one NES template, fill the Mad Lib in plain words, then fill the SPEC template with exact numbers. That is the first build.
