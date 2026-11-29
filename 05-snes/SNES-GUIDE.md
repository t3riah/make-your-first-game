# SNES Guide: your second game

This is the next step after NES. It is the closest step up. You use the same system: pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship. Only the tool and the limits change.

You do not need to know assembly. You write in C. You do need basic C: variables, functions, loops, arrays. If C is new to you, learn basic C first, then come back here. PVSnesLib itself says this plainly: trying to learn C and SNES programming at the same time will slow you down a lot.

## What the SNES is, in plain words

The SNES is the Super Nintendo, the 16-bit console that followed the NES. A game for it is a `.sfc` file, called a ROM. You test a ROM in an emulator on your computer. An emulator is a program that pretends to be the console. You do not need a real SNES to start, and you must not download commercial games. Build your own game, from your own code and art.

## The tool: PVSnesLib

PVSnesLib is a small, open, free development kit for making SNES games in C. It gives you a compiler, a linker, and ready-made functions for backgrounds, sprites, controller input, and sound. It also comes with example projects.

- Home: https://github.com/alekmaul/pvsneslib
- Setup: https://github.com/alekmaul/pvsneslib/wiki/Installation
- Hello World, step by step: https://github.com/alekmaul/pvsneslib/wiki/Compiling-helloworld-example
- A full game built in C, part by part: https://mhughson.github.io/mbh-pvsneslib-breakout-tutorial/

PVSnesLib is free, MIT licensed, and has prebuilt releases for Windows, Linux, and macOS.

## Setup, step by step

Do these in order. Stop and fix the step you are on before moving on.

### 1. Download the release for your computer

Go to the PVSnesLib releases page, linked from https://github.com/alekmaul/pvsneslib, and download the archive for your system: Windows, Linux, or macOS. The archive name looks like `pvsneslib_64b_<os>.zip`, where `<os>` is `linux`, `windows`, or `darwin` (macOS).

Unzip it somewhere simple, with no spaces in the folder name. For example, on Windows, `C:/snesdev`. On Linux or macOS, a folder in your home directory, such as `~/pvsneslib`.

The path, and every folder under it, cannot contain spaces. This is a hard rule from the setup guide, not a preference. A space in the path breaks the build.

### 2. Windows only: install MSYS2 and make

On Windows, PVSnesLib needs a Unix-like terminal to run its scripts and makefiles. Install MSYS2 UCRT64, as the setup guide says. Then, in the MSYS2 UCRT64 terminal, run:

```
pacman -Suuy
pacman -S make
```

Restart MSYS2 after that update. Always use the MSYS2 UCRT64 terminal to build, not a normal Windows command window.

On Linux and macOS, skip this step. You already have a terminal.

### 3. Tell your computer where PVSnesLib lives

Create an environment variable called `PVSNESLIB_HOME`. An environment variable is a named setting your computer keeps, so a program can find something. This one must point at the folder you unzipped in step 1.

- Windows, in MSYS2 UCRT64, using Unix-style slashes: `setx PVSNESLIB_HOME "/c/snesdev"` (change the path to yours).
- Linux, for the current terminal only: `export PVSNESLIB_HOME=/path/to/pvsneslib`. To keep it, add that line to the `.profile` file in your home directory.
- macOS, in a terminal inside your PVSnesLib folder: `export PVSNESLIB_HOME=$(pwd)`. This one is not saved when you close the terminal, so you will need to run it again, or add it to your shell profile file.

Check it worked by opening a new terminal and printing the variable. If it is empty, the build will fail, and the fix is this step, not your game code.

### 4. Build Hello World first

Go to `snes-examples/hello_world` inside your PVSnesLib folder and run `make`. You should get a `.sfc` file. Open that file in an emulator. If it shows Hello World, your setup works. If it does not build, fix the setup, do not start your game yet.

Follow the Hello World tutorial at https://github.com/alekmaul/pvsneslib/wiki/Compiling-helloworld-example if the plain `make` step is unclear. Since PVSnesLib version 4.6, the ROM header is made for you from a few settings in your Makefile (ROMNAME, ROMTITLE, and similar), so you no longer hand-edit `hdr.asm`.

### 5. Build one real game from a tutorial, then make yours

Build the Breakout tutorial at https://mhughson.github.io/mbh-pvsneslib-breakout-tutorial/ next. It builds a complete game in C: paddle, ball, bricks, score, lives, win and game over. It is in four parts. Do Part 1 first. You need basic C for it: variables, functions, loops, arrays, pointers, and structs.

After that, copy the `hello_world` example as your starting point, as described in `SNES-STARTER.md`, and build your game the same way you built Pip's Leap: Mad Lib first, spec second, code third.

## Authentic limits: one checklist

Design inside these numbers. Do not discover them after you draw art that breaks them.

- Processor: Ricoh 5A22, a 65816 chip, up to 3.58 MHz. Faster than the NES, still slow by modern standards.
- Memory: 128KB of work RAM (WRAM), 64KB of video RAM (VRAM), 512 bytes of palette memory (CGRAM), 544 bytes of sprite memory (OAM).
- Screen: 256x224 on a North American TV, 256x239 on a European TV. Higher resolutions exist but are rarely used. Start at 256x224.
- Background modes: Mode 1 is the most common. It gives you two layers with 16 colors each, plus one layer with 4 colors. Start in Mode 1.
- Colors: 256 colors on screen at once, chosen from 32,768 total. Each color is 15-bit, 5 bits each for red, green, and blue.
- Tiles: 8x8 pixels, same as the NES.
- Sprites: 128 sprites total, 32 per horizontal line, 34 8x8 tiles per line. A sprite has 15 colors plus transparent.
- Sound: SPC700 chip, 8 channels, 64KB of sound RAM.
- Cartridge type: LoROM or HiROM. LoROM is the simpler starting point. FastROM is a speed setting, not a different cartridge. Do not pick a cartridge type yourself unless you know you need it; the starter template and the tutorial pick one for you.

Compare with the NES, so the step up is clear: NES has 2KB of work RAM and 25 colors on screen. SNES has 128KB of work RAM and 256 colors on screen. That is why the SNES can hold bigger levels, more colors, and more sprites, and why its games look richer. The rules are the same, the budget is bigger.

## What changes from the NES, and what stays the same

Stays the same: the Mad Lib, the 7 templates, the spec with exact numbers, the loop of build, playtest, ship. A run and jump game is still run and jump. The player still runs at a speed you pick, jumps with a height you measure, and loses a heart when hit.

Changes: the tool (PVSnesLib in C, instead of cc65 with neslib), the limits above, and the screen (256x224 instead of 256x240). You also get text on screen for free in the Hello World example, through `consoleDrawText`, so a SNES first game can show a score and lives as numbers, where Pip's Leap on the NES showed them as pictures. Do not let that tempt you into a long game design document before the core loop is playable. Greybox first, same as before.

## Beginner traps

- Do not treat the SNES like a modern computer screen. There is no framebuffer you can draw pixels into directly. Everything is tiles, sprites, and palettes, loaded into video memory.
- Do not write to video memory outside VBlank. VBlank is the short pause between one screen draw and the next, when the picture is safe to change. Writing outside it corrupts the picture. The library handles much of this for you, but do not fight it by writing to video memory yourself in the middle of a frame.
- Do not use 512x448 resolution, or too many sprites on one line, for a first game. Start in Mode 1 at 256x224, with one small game.
- Do not test only on an old, inaccurate emulator. Test on bsnes or Mesen, which aim to copy the real hardware closely. A game that works on an old emulator can fail on a real SNES or on an accurate one. Old tutorials from the ZSNES era can teach you habits that do not work now; prefer the official PVSnesLib wiki and the Breakout tutorial linked above.
- Do not learn C, 65816 assembly, and SNES hardware all at once. Write in C with PVSnesLib, and learn the hardware one limit at a time, as your game needs it.
- Do not put a space in your PVSnesLib folder path. It breaks the build, and the error message will not say why clearly.

## Emulators: which one, and what to test

Use bsnes or Mesen for testing. Both are free, and both aim to be accurate. Snes9x is a lighter, faster choice that runs on older computers, and it is fine for a quick check, but check your game on bsnes or Mesen before you call it done.

Test the same things you tested on the NES: boot, Start starts play, Right moves right, jump leaves the ground and lands, a hit costs a heart, the flag or goal advances the level. Then play it yourself, with no notes, and write down where you died, where you waited, and where you were confused. Those notes are the next fix list.

## What is unproven in this guide

No SNES ROM was built and tested here for v0.2.0. The setup steps, links, and limits above were checked live on the official PVSnesLib pages and the Breakout tutorial, but the Hello World build was not run on this machine, and no SNES game was built here. The exact step that is unproven is: download the PVSnesLib release, set `PVSNESLIB_HOME`, run `make` in `snes-examples/hello_world`, and open the `.sfc` in bsnes or Mesen. Do that step first, before you trust anything else in this guide, and report back if it fails. Do not claim a SNES ROM exists until that step passes.

The Mesen play test for Pip's Leap Level 3 on the NES is also still owed, and is separate from this guide.
