# Genesis Guide: your third console

This is the next step after NES and SNES. It is the same system: pick a template, fill the Mad Lib, fill the spec with exact numbers, build, playtest, ship. Only the tool and the limits change.

The Genesis is the Sega Genesis, also called the Mega Drive outside North America. A game for it is a `.bin` file, called a ROM. You test a ROM in an emulator on your computer. An emulator is a program that pretends to be the console. You do not need a real Genesis to start, and you must not download commercial games. Build your own game, from your own code and art.

You do not need to know assembly. You write in C. You do need basic C: variables, functions, loops, arrays. If C is new to you, learn basic C first, then come back here.

## The tool: SGDK 2.11

SGDK is the Sega Genesis Development Kit, a free, open development kit for making Genesis games in C. It gives you a compiler, a library for backgrounds, sprites, controller input, and sound, a resource compiler, and sample projects.

- Home and release notes: https://stephane-d.github.io/SGDK/
- Code and wiki: https://github.com/Stephane-D/SGDK
- Wiki, start here: https://github.com/Stephane-D/SGDK/wiki
- Function reference: https://stephane-d.github.io/SGDK/

SGDK 2.11 is the version this guide uses. It uses GCC for the 68000 processor, and its library and tools are MIT licensed. It needs Java installed, because its custom tools use it.

## Setup, step by step

Do these in order. Stop and fix the step you are on before moving on.

### 1. Download the release for your computer

Go to the SGDK releases page, linked from https://github.com/Stephane-D/SGDK, and download the release for your system. On Windows, the release ships with the compiler and tools already built. That is the easiest route, and SGDK is developed on Windows first.

Unzip it somewhere simple, with no spaces in the folder name. For example, on Windows, `C:\sgdk`. A space in the path breaks the build, and the error will not say why clearly.

On Linux and macOS, there is no prebuilt release in the same way. Use the Docker image that bundles the same toolchain, or the MarsDev environment, both linked from the SGDK page above. Do not try to hand-build the cross-compiler for your first game.

### 2. Install Java

SGDK needs Java, because its custom tools use it. Install a Java runtime first, then check it works by running `java -version` in a terminal. If Java is missing, SGDK tools fail before your code is even read.

### 3. Tell your computer where SGDK lives

Create an environment variable called `GDK`. An environment variable is a named setting your computer keeps, so a program can find something. This one must point at the folder you unzipped in step 1. On Windows, that is `GDK=C:\sgdk`, changed to your folder.

Check it worked by opening a new terminal and printing the variable. If it is empty, the build will fail, and the fix is this step, not your game code.

### 4. Build a sample first

SGDK ships a `sample/` tree. Copy one sample out, for example `sample/basics/hello-world`, into a folder of your own, then run `make` in that folder. You should get `out/rom.bin`. Open that file in an emulator. If it shows the sample, your setup works. If it does not build, fix the setup, do not start your game yet.

Follow the wiki at https://github.com/Stephane-D/SGDK/wiki if the plain `make` step is unclear. The wiki is the first place to look. Many tutorials online are old and contain errors, and SGDK itself says so.

### 5. Make yours from the sample

After the sample builds, copy the hello-world sample as your starting point, and build your game the same way you built Pip's Leap: Mad Lib first, spec second, code third. Change the nouns, not the build.

## Authentic limits: one checklist

Design inside these numbers. Do not discover them after you draw art that breaks them.

- Processor: Motorola 68000 at 7.67 MHz, plus a Z80 at about 3.58 MHz for sound.
- Memory: 64KB of work RAM, 64KB of video RAM, 8KB of sound RAM.
- Screen: 320x224 is the usual mode, 256x224 is also available. Start at 320x224.
- Backgrounds: 2 scrolling playfields, plus a sprite plane. Tiles are 8x8 pixels, 4 bits per pixel.
- Colors: 61 colors on screen at once, chosen from 512 total. There are 4 palettes of 16 colors each. One color in each palette is transparent.
- Sprites: 80 sprites total at 320x224, 20 per horizontal line. A sprite can be 8x8 up to 32x32, in steps of 8.
- Sound: Yamaha YM2612, 6 channels of FM sound, plus a PSG chip with 4 channels.
- No floating point. The Genesis has no FPU, no floating-point unit. Do not use `float` or `double` in game code. Use SGDK's fixed-point types, `fix16` and `fix32`, for speeds and positions that need fractions.
- Art: indexed PNGs only. That means each picture uses a palette, not full color. Each picture must be divisible by 8 in width and height, and use at most 15 colors plus transparent per sprite or tile palette.

Compare with the SNES, so the step is clear: the SNES has 128KB of work RAM and 256 colors on screen. The Genesis has 64KB of work RAM and 61 colors on screen, but a faster main processor and a wider screen at 320 pixels. Its games look different, not worse. The rules are the same, the budget is different.

## What changes from the SNES, and what stays the same

Stays the same: the Mad Lib, the 7 templates, the spec with exact numbers, the loop of build, playtest, ship. A run and jump game is still run and jump. The player still runs at a speed you pick, jumps with a height you measure, and loses a heart when hit.

Changes: the tool (SGDK in C, instead of PVSnesLib in C), the limits above, and the screen (320x224 instead of 256x224). You get more room sideways, and fewer colors. You also get no floating point, so speeds and gravity must be whole numbers or fixed-point numbers, written down in the spec.

## One-page template: Run and Jump on Genesis

Copy this, fill the blanks, measure the jump before you trust it.

- Player: ___ , runs at ___ pixels per frame. Start with 2.
- Jump: A press only, on ground. Initial velocity ___ , gravity ___ per frame, max fall ___ . Measure the height in pixels: ___ . Start with the Pip's Leap numbers, then measure again on Genesis, because the screen is wider.
- Gap: ___ pixels wide. Pip's Leap used 24. On a 320-wide screen, a gap can be wider, but measure it: a jump must cross it with room to land.
- Hearts: ___ . Start with 3.
- Spike: costs 1 heart, ___ frames invincible, knockback ___ pixels left.
- Enemy: ___ , patrols from ___ to ___ , speed ___ pixels per frame. Genesis has no floating point, so speed is a whole number, or a fixed-point number from SGDK.
- Flag or goal: x ___ , y ___ . On a 320-wide screen, the flag sits further right than on the NES.
- Levels: ___ levels. Level 1 has ___ gaps, ___ spikes, ___ enemies. Each next level adds ___ , and no level adds two new things at once.
- Win: reach the goal in the last level. Lose: hearts reach 0.
- Art: indexed PNGs only, divisible by 8, at most 15 colors plus transparent per palette. Draw the player, the spike, the enemy, and the flag first. Nothing else until the loop plays.

## Beginner traps

- Do not use `float` or `double`. There is no FPU. Use whole numbers, or `fix16` and `fix32` from SGDK.
- Do not feed SGDK full-color pictures. Use indexed PNGs only, divisible by 8, at most 15 colors plus transparent per palette. A picture that breaks this rule will not build, or will look wrong.
- Do not treat the Genesis like a modern computer screen. There is no framebuffer you can draw pixels into directly. Everything is tiles, sprites, and palettes, loaded into video memory.
- Do not put a space in your SGDK folder path, or in your project path. It breaks the build, and the error message will not say why clearly.
- Do not learn C, 68000 assembly, and Genesis hardware all at once. Write in C with SGDK, and learn the hardware one limit at a time, as your game needs it.
- Do not follow old tutorials without checking the SGDK wiki first. SGDK itself warns that many tutorials online are outdated or contain errors.

## Emulators: which one, and what to test

Use BlastEm for testing. It aims to copy the real hardware closely. A game that works on a loose emulator can fail on a real Genesis or on an accurate one, so check your game on BlastEm before you call it done.

Test the same things you tested on the NES: boot, Start starts play, Right moves right, jump leaves the ground and lands, a hit costs a heart, the flag or goal advances the level. Then play it yourself, with no notes, and write down where you died, where you waited, and where you were confused. Those notes are the next fix list.

## What is unproven in this guide

A Genesis ROM **was** built and verified here for v0.4.0 (Nov 30,
2026): `starter/out/rom.bin`, 131,072 bytes, md5
`7d89bd62b47cbb819da3f27396947e94`, `SEGA MEGA DRIVE ` header,
`FIRST LEAP` name, reset vector `0x200`. Full detail, including
the exact native build command and the two starter fixes it
needed, is in `starter/README.md`.

What is still unproven: booting that ROM in BlastEm and playing
it. No BlastEm or RetroArch was installed on this machine. Do the
playtest in BlastEm before you trust the jump numbers by feel.
One open note, also in the starter README: SGDK's own `sizebnd`
wrote checksum `0x80fc`, while the textbook recomputation gives
`0x3e93`; the value in the ROM is the one SGDK's tool wrote.

Status Nov 30, 2026: Louie approved the native run in words
("Approve both native runs"), and the extracted Doragasu toolchain
was run natively and built the ROM. The Docker route is dead on
this machine (the daemon only starts with
`dockerd --iptables=false --bridge=none --storage-driver=vfs`,
`docker pull` fails with a TLS handshake timeout through the
egress proxy, `hldtux/docker-sgdk:v2.11` is ARM64-only, and this
VM cannot run containers at all: `setns: operation not permitted`
even for a trivial image). System packages do not survive a VM
replacement; docker.io and Java must be reinstalled in any new
session before retrying, but the extracted toolchain in
`~/workspace/.scratch/sgdk-root/` survives, because only
`~/workspace` persists.

The Mesen play test for Pip's Leap Level 3 on the NES is also still owed, and is separate from this guide.
