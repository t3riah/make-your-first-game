# SNES Starter: from Hello World to your game

## What is unproven here

No SNES ROM was built and tested here for v0.2.0. The steps below were checked live on the official PVSnesLib pages, but the build was not run on this machine. The exact step that is unproven is: download the PVSnesLib release, set `PVSNESLIB_HOME`, run `make` in `snes-examples/hello_world`, and open the `.sfc` in bsnes or Mesen. Do that step first. Do not claim a SNES ROM exists until it passes.

## 1. Install PVSnesLib

Follow `SNES-GUIDE.md` and the official setup page: https://github.com/alekmaul/pvsneslib/wiki/Installation

Download the release for your system, unzip it with no spaces in the path, set `PVSNESLIB_HOME`, and on Windows use MSYS2 UCRT64 with `make` installed.

## 2. Build Hello World

Go to `snes-examples/hello_world` inside your PVSnesLib folder and run `make`. You should get a `.sfc` file.

Open it in bsnes or Mesen. If it shows Hello World, your setup works.

The Hello World tutorial is at https://github.com/alekmaul/pvsneslib/wiki/Compiling-helloworld-example

Since PVSnesLib version 4.6, the ROM header is made for you from settings in your Makefile (ROMNAME, ROMTITLE, and similar). You no longer hand-edit `hdr.asm`.

## 3. Copy Hello World, do not start blank

Copy the `hello_world` folder to a new folder for your game, for example `my-game`, inside `snes-examples` or next to it. Keep the Makefile, and change only the game name and title at first.

A project Makefile in PVSnesLib looks like this in shape, from the Breakout tutorial at https://mhughson.github.io/mbh-pvsneslib-breakout-tutorial/:

```
export PVSNESLIB_HOME ?= $(abspath $(CURDIR)/../..)
export ROMNAME := my-game
export ROMTITLE := MY GAME
include $(PVSNESLIB_HOME)/devkitsnes/snes_rules
```

Do not copy that block blindly. Read the Breakout tutorial's Makefile section and the Hello World example's Makefile in your own install, and use the one that matches your PVSnesLib version. If the two disagree, trust the example in your install.

Your code lives in a `src` folder, in a file called `main.c` or similar. The main function is the entry point, as in any C program. It starts with `#include <snes.h>`.

## 4. Build your game

In your game folder, run `make`. Fix the first error, then run `make` again. The output is a `.sfc` file with your ROMNAME.

Test it in bsnes or Mesen after every small change, not after a whole day of changes. A small change that breaks the build is easy to find. A whole day of changes is not.

## 5. If the build fails

Check these, in order:
1. Is `PVSNESLIB_HOME` set, and does it point at the folder you unzipped, with no spaces in the path?
2. Are you in the right terminal? On Windows, MSYS2 UCRT64, not a normal command window.
3. Did Hello World build? If Hello World does not build, your game will not build either. Fix the setup first.
4. Did you change the Makefile? Compare it with the Hello World Makefile in your install, line by line.

If you are stuck after those four, ask in the PVSnesLib Discord community, linked from https://github.com/alekmaul/pvsneslib, and say: your system, your PVSnesLib version, the exact command you ran, and the first error message, word for word.
