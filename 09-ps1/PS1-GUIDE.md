# PlayStation 1 Guide: your first 3D console

This is a bigger step than NES, SNES, or Genesis. It is the same system: pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship. Only the tool and the limits change, and this time the screen is 3D, not tiles and sprites alone.

The PlayStation 1 is Sony's first PlayStation, from 1994. A game for it is usually a disc image, a `.bin` and `.cue` pair, or an `.iso`, but while you are learning you run a `.ps-exe` file, a small program, directly in an emulator. You test in an emulator on your computer. You do not need a real PlayStation to start, and you must not download commercial games or a commercial BIOS. Build your own game, from your own code and art.

You do need C++ for this one, not just C. PSYQo is written in modern C++. If C++ is new to you, learn basic C++ first, then come back here. Do not learn C++, 3D graphics, and PlayStation hardware all at once.

## The tool: PSYQo, plus the PSX.Dev extension

PSYQo is a modern C++ library for making PlayStation 1 games. It gives you an application and scene structure, GPU commands, controller input, CD-ROM access, and sound, without making you write raw hardware code for every frame.

The PSX.Dev extension for Visual Studio Code installs the tools and libraries for you, and gives you project templates for new games. That is the route this guide uses.

- PSX.Dev extension: http://marketplace.visualstudio.com/items?itemName=grumpycoders.psx-dev
- PCSX-Redux, emulator and tools: https://github.com/grumpycoders/pcsx-redux
- PCSX-Redux documentation: https://pcsx-redux.consoledev.net
- DuckStation, emulator for play testing: https://www.duckstation.org/

Do NOT start with original Psy-Q. Psy-Q was Sony's official SDK, from the 1990s. Its tools were made for 32-bit Windows 95, its license terms require you to be a licensed PlayStation developer, and it is not the easy route on a modern computer. PSYQo is built on the Psy-Q toolchain, but it is the modern way in, and the PSX.Dev extension is how you get it.

## Setup, step by step

Do these in order. Stop and fix the step you are on before moving on.

### 1. Install Visual Studio Code

Install Visual Studio Code, the editor, not Visual Studio. The PSX.Dev extension runs inside it, and it needs to run external tools, so it does not work from the browser version of VS Code. Use the desktop app.

### 2. Install the PSX.Dev extension

In VS Code, open Extensions, search for PSX.Dev, and install the extension by grumpycoders. Then press Ctrl-Shift-P, type `PSX.Dev: Show panel`, and open the panel. The panel has the tools and the templates. The extension targets Windows, Linux Ubuntu, Arch Linux, and macOS, and Windows and Linux Ubuntu are the ones most tested, so if you are on another setup, expect rough edges.

On Linux, install `libfuse2` first, or the AppImage tools the extension installs will not run.

### 3. Install the tools from the panel

In the PSX.Dev panel, install the tools it offers: the MIPS toolchain, the PSYQo templates, and PCSX-Redux for testing. Let the extension install them. Do not hand-install a toolchain first, or you will end up with two toolchains fighting each other.

### 4. Create a PSYQo template project

In the panel, create a new project from a PSYQo template. Start with the cube template, not a blank project. It is the Hello World of PS1: a spinning cube, built and running, so you know the chain works before you write game code.

Build it with the template's build task, usually xmake. You should get a `.ps-exe` file. Open that file in PCSX-Redux, with File, Load binary, then Emulation, Start emulation. If the cube shows, your setup works. If it does not build, fix the setup, do not start your game yet.

### 5. Make yours from the template

After the cube builds, keep the template's structure: an application, a scene, a frame function, and a GPU flip each frame. Build your game the same way you built Pip's Leap: Mad Lib first, spec second, code third. Start with a flat 2D run and jump, or a simple 3D cube that runs and jumps, before you try a full 3D world.

## Authentic limits: one checklist

Design inside these numbers. Do not discover them after you draw art that breaks them.

- Processor: MIPS R3000A at 33.8688 MHz.
- Memory: 2MB of work RAM, 1MB of video RAM.
- Screen: 320x240 is the usual mode. Higher resolutions exist, but start at 320x240.
- 3D: about 3,000 textured polygons at 60 frames per second, as a rough budget, not a promise. Keep your first game far under that.
- No Z-buffer. The PS1 does not remember how far away each pixel is, so polygons are drawn in the order you send them, and the order matters. A polygon drawn later covers one drawn earlier, even if it is behind it.
- No perspective correction. Textures stretch and wobble as they move, especially on large polygons. That wobble is normal on real PS1 hardware. Small polygons wobble less, so keep polygons small.
- Colors: 24-bit color, but video RAM is shared between the frame buffer and textures, so the more texture you use, the less room for the picture.
- Sound: SPU, 24 channels, CD-quality audio from disc, or small samples in memory.
- Storage: CD-ROM. A game ships on a disc, built with a tool like mkpsxiso, which takes a list of files and makes a `.bin` and `.cue` pair. While learning, you do not need a disc. Run the `.ps-exe` in the emulator first.
- BIOS: the PlayStation needs a BIOS to start. Do not download a commercial BIOS. PCSX-Redux includes OpenBIOS, an open replacement, for development. DuckStation needs a BIOS dumped from your own console, so use PCSX-Redux while you are building, and DuckStation for play testing once you have a legal BIOS of your own.

Compare with the Genesis, so the step is clear: the Genesis has 64KB of work RAM and draws tiles and sprites. The PS1 has 2MB of work RAM and draws 3D polygons, but it has no Z-buffer and no perspective correction, so 3D on it is honest and wobbly, not modern. The rules are the same, the budget is bigger, and the picture is 3D.

## What changes from the Genesis, and what stays the same

Stays the same: the Mad Lib, the 7 templates, the spec with exact numbers, the loop of build, playtest, ship. A run and jump game is still run and jump. The player still runs at a speed you pick, jumps with a height you measure, and loses a heart when hit.

Changes: the tool (PSYQo in C++, instead of SGDK in C), the limits above, and the picture (3D polygons instead of tiles and sprites). You also get a scene structure from PSYQo: an application, a scene, a frame function. Use it. Do not fight it by writing raw hardware code for your first game.

## One-page template: Run and Jump on PS1

Copy this, fill the blanks, measure the jump before you trust it.

- Player: ___ , runs at ___ units per frame. Start with a small whole number, and write down what one unit means in your game, for example one unit is one pixel on a 320x240 screen, or one step in 3D space.
- Jump: press only, on ground. Initial velocity ___ , gravity ___ per frame, max fall ___ . Measure the height: ___ . On PS1, measure it on screen, in pixels, not in 3D units you guessed.
- Gap: ___ wide. Pip's Leap used 24 pixels on a 256-wide screen. On a 320-wide screen, a gap can be wider, but measure it: a jump must cross it with room to land.
- Hearts: ___ . Start with 3.
- Hazard: ___ , costs 1 heart, ___ frames invincible, knockback ___ .
- Enemy: ___ , patrols from ___ to ___ , speed ___ per frame.
- Goal: ___ , at x ___ , y ___ . Reach it to clear the level.
- Levels: ___ levels. Level 1 has ___ gaps, ___ hazards, ___ enemies. Each next level adds ___ , and no level adds two new things at once.
- Polygons: keep the whole scene far under 3,000 textured polygons. Count them. A cube is 12 triangles. A level made of a few dozen boxes is fine. A level made of thousands of small pieces is not.
- Win: reach the goal in the last level. Lose: hearts reach 0.
- Art: original only. No Sony logos, no commercial characters, music, or BIOS. Small textures wobble less than large ones.

## Beginner traps

- Do not start with original Psy-Q. Use PSYQo and the PSX.Dev extension, as above.
- Do not test only on ePSXe. It does not enforce real limits the way PCSX-Redux and DuckStation do. Test on PCSX-Redux while building, and on DuckStation before you call it done.
- Do not download a commercial BIOS. Use OpenBIOS in PCSX-Redux for development.
- Do not draw polygons in the wrong order. There is no Z-buffer, so the order you send them is the order they cover each other. Draw far things first, near things last.
- Do not use large textured polygons for a first game. They wobble. Use small polygons, and test the wobble on real hardware limits, not on a modern emulator with enhancements turned on.
- Do not turn on emulator enhancements for your play test. Upscaling, texture filtering, and wobble fixes hide the real look. Test at 320x240, with enhancements off, so you see what a real PS1 shows.
- Do not learn C++, 3D graphics, and PlayStation hardware all at once. Write in C++ with PSYQo, and learn the hardware one limit at a time, as your game needs it.
- Do not build a disc first. Run the `.ps-exe` in the emulator first. Make a disc image only when the game plays.

## Emulators: which one, and what to test

Use PCSX-Redux while building. It is the emulator made for development, with a debugger, a VRAM viewer, and OpenBIOS, so you can run your `.ps-exe` without a commercial BIOS. Use DuckStation for play testing, once you have a legal BIOS of your own, because it focuses on playability and accuracy.

Test the same things you tested on the NES: boot, Start starts play, Right moves right, jump leaves the ground and lands, a hit costs a heart, the goal advances the level. Then play it yourself, with no notes, and write down where you died, where you waited, and where you were confused. Those notes are the next fix list.

## What is unproven in this guide

A PS1 build **was** made and verified here for v0.4.0 (Nov 30,
2026): `starter/first-game.ps-exe`, 24,576 bytes, md5
`597f4c12becfde7f4db0f533ac1559e5`, magic `PS-X EXE`, entry
`0x80010000`, size field matching the payload. The toolchain
was built from source on this machine (binutils 2.47, GCC
16.2.0, libgcc, libstdc++), and `make` exited 0 with no errors
or warnings. Full detail, including the two failed toolchain
attempts before it, is in `starter/BUILD-LOG.md`.

What is still unproven: booting that `.ps-exe` in PCSX-Redux
and seeing the cube. No PCSX-Redux or DuckStation was installed
on this machine. Do that step before you trust the cube by
sight, and report back if it fails.

The Mesen play test for Pip's Leap Level 3 on the NES is also still owed, and is separate from this guide.
