# Platforms: one line each

Checked live Nov 28, 2026. 12 of 12 lanes verified. Full detail in 01-start-here/NES-FIRST-SYSTEM.md.

## NES
Simplest tool: NESmaker, no code. Then cc65 C with neslib, then ca65 assembly with pinobatch nrom-template.
Limits: 6502 at 1.79 MHz, 2KB RAM, 256x240, 64 sprites, 8 per line, 25 colors, NROM 32KB PRG, 8KB CHR.
Trap: PPU writes only in vblank.

## SNES
Simplest tool: PVSnesLib, C instead of 65816 assembly.
Limits: 65816 up to 3.58 MHz, 128KB WRAM, 256x224, Mode 1 most common, 256 colors, 128 sprites, 32 per line.
Trap: do not treat it like a framebuffer.

## Game Boy / Game Boy Color
Simplest tool: GBDK-2020, C instead of SM83 assembly.
Limits: 160x144, DMG 4 shades, GBC 56 colors, 40 sprites, 10 per line, 4 sound channels.
Trap: do not touch VRAM outside VBlank. Do not follow pre-2020 GBDK tutorials.

## Sega Genesis / Mega Drive
Simplest tool: SGDK 2.11, C instead of 68000 assembly.
Limits: 68000 at 7.67 MHz, 64KB RAM, 320x224, 61 colors, 80 sprites, 20 per line, no FPU, use fix16/fix32.
Trap: indexed PNGs only, divisible by 8, max 15 colors per sprite/tile palette.

## PlayStation 1
Simplest tool: PSYQo with the PSX.dev VS Code extension. Do not start with original Psy-Q.
Limits: MIPS R3000A 33.8688 MHz, 2MB RAM, 1MB VRAM, 320x240, about 3,000 textured polys at 60fps, no Z-buffer, no perspective correction.
Trap: testing only on ePSXe does not enforce real limits. Test on DuckStation and real hardware.

## Fantasy consoles
Simplest tool: TIC-80, free and open. One window, built-in code, sprite, map, SFX, and music editors.
PICO-8: $14.99, 128x128, 16 colors, 32k cart.
Trap: do not put logic in draw code, do not forget cls() every frame, do not start new work on LIKO-12, archived Jan 2024.

## Steam PC
Simplest tool: Godot 4 with GDScript, plus Godot Game Template.
Facts: Steam Direct $100 per app, recouped after $1,000 adjusted gross revenue. Coming Soon page public at least 2 weeks. Reviews typically 3 to 5 business days.
Trap: do not build from scratch instead of a template, and do not pay the $100 fee or build the store page last.

## Nintendo Switch: gated
No public or legal Switch export for any engine. Free registration, NDA, approval, devkit, Lotcheck.
Trap: a retail Switch cannot run unsigned dev builds.

## PlayStation 5 / Xbox Series: gated
Build and prove the game on PC first, then apply with a playable build and a one-page pitch.
Godot has no official PS5/Xbox export. W4 Games middleware is $800 per year per platform Starter, under $300k revenue, or use a porting house.
Trap: downloading Unity, Unreal, or Godot does not equal PS5/Xbox export.

## Core design
One-page GDD: Unity template, free. Level design: The Level Design Book, free. Playtest: The Fun Check, 41 checks.
Trap: do not write a long GDD before the core loop is playable. Greybox first.

## Pixel art and chiptune audio
Piskel, free, browser, for pixel art. Lospec, free, for palettes. BeepBox, free, browser, for chiptune.
Rules: start 16x16, 4 to 16 colors, 2 to 4 frame idle/walk. Scale with nearest-neighbour only.

## Legal and publishing
IARC questionnaire is free and instant, via a participating storefront, and generates ESRB, PEGI, USK, and other ratings at once.
Steam Direct: $100 per game. Nintendo Developer Portal: registration free.
Emulators are generally legal. Downloaded commercial ROMs and BIOS are not.
