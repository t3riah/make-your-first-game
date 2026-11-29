# Game Boy Guide: a tiny screen, a tiny budget, a finished game

The Game Boy is a good third step, after the NES and the SNES. It is smaller than both: a tiny screen, four shades of grey, and a handful of sprites. That smallness is the point. A first game fits in your head, and you can finish it.

## What the Game Boy is, in plain words

The Game Boy is a handheld console from 1989. A game for it is a `.gb` file, called a ROM. For the Game Boy Color, it is a `.gbc` file. You test a ROM in an emulator on your computer. You do not need a real Game Boy to start, and you must not download commercial games. Build your own game, from your own code and art.

## The tool: GBDK-2020

GBDK-2020 is the Game Boy Development Kit, a modern, actively maintained descendant of the original GBDK. It bundles a C compiler, an assembler, a linker, and ready-made functions for talking to the Game Boy hardware. You write your game in C, GBDK-2020 compiles it, and out comes a `.gb` file.

- Getting started, official docs: https://gbdk.org/docs/api/docs_getting_started.html
- Releases, download the package for your system: https://github.com/gbdk-2020/gbdk-2020/releases
- A beginner walkthrough, with Visual Studio Code and the BGB emulator: https://laroldsretrogameyard.com/tutorials/gb/getting-started-with-gbdk-2020/

GBDK-2020 is free and open source. Use it, not the old pre-2020 GBDK. Old tutorials will waste your time.

## Setup, step by step

1. Download the latest GBDK-2020 release for your system from https://github.com/gbdk-2020/gbdk-2020/releases and unzip it somewhere simple, for example a folder called `gbdk` in your home directory. There is no installer. Inside is a `bin` folder, and the program that turns your C code into a ROM is called `lcc`.
2. Compile one of the included example projects, to prove your setup works. Each project that builds should make its own `.gb` file. If the examples do not build, fix the setup, do not start your game yet.
3. Copy a template project to start your game. The template folders in the examples start with `template_`. Copy one to a new folder name. If you moved the folder out of the GBDK examples, you must update the `GBDK` path and the path to `lcc` in the Makefile, so it still builds. Type `make` in that folder to check it still builds, then open `main.c` and start changing it.
4. Test in an emulator. BGB, Emulicious, and SameBoy are all free and good choices for a first game. mGBA is also a good choice.

On Windows, avoid folder names with spaces on non-C drives. The official docs note that the compiler can fail there. Keep your project on the C drive, in a folder with no spaces, until you know your setup works.

## Authentic limits: one checklist

- Screen: 160x144 pixels. Smaller than the NES at 256x240, and much smaller than the SNES at 256x224. Design for a small screen. Big text and big sprites, not small details.
- Processor: about 4.19 MHz on the original Game Boy, about 8.38 MHz on the Game Boy Color.
- Memory: 8KB of work RAM and 8KB of video RAM on the original Game Boy. The Game Boy Color has 32KB of work RAM and 16KB of video RAM.
- Colors, original Game Boy: 4 shades of grey. That is it. Design in four shades, and make the game readable in them.
- Colors, Game Boy Color: 32,768 colors total, with at most 56 on screen at once: 8 background palettes of 4 colors each, plus 8 sprite palettes of 3 colors plus transparent each.
- Tiles: 8x8 pixels.
- Sprites: 40 sprites total, 10 per horizontal line. Sprites are 8x8 or 8x16 pixels.
- Sound: 4 sound channels.
- Cartridge: 32KB of ROM needs no memory bank controller. A bigger game needs one, called an MBC. Start under 32KB. Do not pick an MBC yourself unless you know you need it.

## The same system, on a tiny screen

Pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship. The Mad Lib does not change. The numbers get smaller, because the screen and the sprite budget are smaller.

- Run speed: start at 2 pixels per frame, same as Pip's Leap, and measure.
- Jump height: measure it and write it down, do not guess. A jump that looks fine on a NES screen can feel huge on a 160x144 screen.
- Gaps: start at 24 pixels, same as the NES, and test. On a 160-pixel-wide screen, a 24-pixel gap is a bigger share of the screen than on the NES, so it will feel bigger.
- Sprites: at most 40 total, 10 per line. Count them. A player, a few enemies, and a flag is already a good first game. Do not add a crowd.
- Colors: on the original Game Boy, 4 shades. Make the player the darkest shade, the ground a middle shade, and the background the lightest shade, so the player is always easy to see.

## Beginner traps

- Touching video memory, or turning the screen off, outside VBlank. VBlank is the short pause between one screen draw and the next, when the picture is safe to change. The GBDK docs and the coding guidelines explain this. If your game flickers or corrupts the picture, this is the first thing to check.
- Following pre-2020 GBDK tutorials, or old GBTD/GBMB graphics exports without the `const` fix. The official docs say to get the fixed version of GBTD/GBMB, and the coding guidelines explain why. If you use the old tools, your graphics code may not compile, or may fail in a way that looks like your fault.
- Using floats, 32-bit integers, and `printf`-style code everywhere. The Game Boy is slow and small. Use 8-bit values as much as possible, prefer unsigned values, and keep numbers small. The official coding guidelines at https://gbdk.org/docs/api/docs_coding_guidelines.html explain this in detail.
- Exceeding 40 sprites, or 10 per scanline. Extra sprites disappear or flicker, and the game looks broken.
- Drawing tiny detail that no one can see on a 160x144 screen. Draw big, simple shapes, in four shades.

## What is unproven in this guide

No Game Boy ROM was built and tested here for v0.2.0. The setup steps, links, and limits above were checked live on the official GBDK-2020 docs and the beginner walkthrough, but no GBDK-2020 project was built here, and no `.gb` file was run in an emulator here. The exact step that is unproven is: download GBDK-2020, compile an included example, copy a `template_` project, run `make`, and open the `.gb` in BGB, Emulicious, SameBoy, or mGBA. Do that step first, before you trust anything else in this guide.
