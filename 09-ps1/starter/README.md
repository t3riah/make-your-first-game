# PS1 starter: Make Your First Game (PSYQo)

Status, 2026-11-30: **BUILT AND VERIFIED (v0.4.0).**
`first-game.ps-exe` exists: 24,576 bytes, md5
`597f4c12becfde7f4db0f533ac1559e5`. Header check passed: magic
`PS-X EXE`, entry point `0x80010000`, destination `0x80010000`,
size field `0x5800` (22,528 bytes), which matches the actual
payload (24,576 - 2,048 header). `make` exited 0 with no errors
or warnings in the build log. See BUILD-LOG.md for the full
story, including the two failed toolchain attempts before it.

**Boot result, 2026-12-01: BOOTS, cube spins.** PCSX-Redux dev
build a4f799db with its bundled OpenBIOS, software GPU,
`first-game.ps-exe` via `-exe`, two runs of ~28 s each.
Screenshot `boot-screenshot.png` shows three faces at once
(blue, magenta, red) on grey; a second shot 8 s later shows a
different orientation, 16.0% of pixels changed. Full details in
BOOT-TEST.md. The exe is untouched (md5
`597f4c12becfde7f4db0f533ac1559e5`). DuckStation was also
installed but does not boot the exe here: it needs a BIOS image
and none is available.

## What this is

The smallest original PS1 starter: a flat-shaded spinning cube
at 320x240, adapted from the PSYQo cube example
(`psyqo/examples/cube/cube.cpp` in pcsx-redux/nugget, MIT).
The cube is the player placeholder. The run-and-jump spec
it will grow into is in SPEC.md. No pad input yet, on purpose:
the PSYQo pad API varies between nugget revisions, so input
is added only after reading the pad example in the checked-out
nugget tree, never by guessing.

Files:

- `main.cpp` — the spinning cube (Application + Scene + frame).
- `Makefile` — PSYQo build, per the official PSYQo getting-started
  doc: `TARGET = first-game`, `TYPE = ps-exe`, C++20, includes
  `third_party/nugget/psyqo/psyqo.mk`.
- `SPEC.md` — the filled run-and-jump spec with exact numbers.
- `README.md` — this file.
- `BUILD-LOG.md` — what was tried here, exact errors, what is next.

`third_party/nugget` is NOT vendored here. Add it as a submodule
when you set up (step 3 below).

## Setup (from the official PSYQo getting-started doc)

The guide's preferred route is the PSX.Dev VS Code extension
(grumpycoders), which installs the tools and templates for you.
The direct route below is documented in
`psyqo/GETTING_STARTED.md` in pcsx-redux/nugget, and is the
fallback when the extension cannot run headless.

### 1. Install Visual Studio Code (desktop app, not browser)

Download the Linux .deb from code.visualstudio.com and install it.
The PSX.Dev extension needs the desktop app because it runs
external tools.

### 2. Install the PSX.Dev extension

In VS Code: Extensions, search `PSX.Dev`, install the one by
grumpycoders. Then Ctrl-Shift-P, `PSX.Dev: Show panel`.

On Linux, install `libfuse2` first, or the AppImage tools the
extension installs will not run. (On Ubuntu 24.04 here the
package is `libfuse2t64`; check what your release names it.)

### 3. Install the tools from the panel, then create the template

In the PSX.Dev panel, install the MIPS toolchain, the PSYQo
templates, and PCSX-Redux. Then create a new project from a
PSYQo template, starting with the cube template. Build it with
the template's build task (usually xmake). You should get a
`.ps-exe` file.

### Direct route (no extension), from GETTING_STARTED.md

On Debian/Ubuntu, install the build dependencies, then build
the MIPS toolchain from source with the official script, in a
new empty directory (it downloads and builds sources there):

```
sudo apt-get install -y build-essential make wget bzip2 xz-utils bison flex texinfo libgmp-dev libmpfr-dev libmpc-dev
wget -O spawn-compiler.sh https://raw.githubusercontent.com/pcsx-redux/nugget/main/tools/linux-mips/spawn-compiler.sh
sudo bash spawn-compiler.sh
```

Or install it as a regular user instead:

```
PREFIX=$HOME/mips-toolchain bash spawn-compiler.sh
export PATH="$HOME/mips-toolchain/bin:$PATH"
```

Do not leave `PREFIX` exported: the Makefiles read it as the
compiler name prefix.

Then, in this folder, add nugget and build:

```
git submodule add https://github.com/pcsx-redux/nugget.git third_party/nugget
make
```

That should create `first-game.ps-exe`. Record its size and md5:

```
ls -l first-game.ps-exe
md5sum first-game.ps-exe
```

## Run it (PCSX-Redux, OpenBIOS, no commercial BIOS)

Do not download a commercial BIOS. PCSX-Redux includes OpenBIOS,
an open replacement, for development. In PCSX-Redux: File, Load
binary, pick `first-game.ps-exe`, then Emulation, Start emulation.
Test at 320x240 with enhancements off (no upscaling, no texture
filtering, no wobble fixes), so you see what a real PS1 shows.
DuckStation is for play testing later, once you have a legal BIOS
of your own; it is not the build-time emulator.

Expected result: a coloured cube spinning on a grey background.
If it does not build, fix the setup first; do not start game code.

## What is unproven

As of 2026-11-30 (v0.4.0), the toolchain and the build are
proven here, and these are not:

- The cube has now been seen spinning on a screen: PCSX-Redux
  + OpenBIOS, Dec 1, 2026 (BOOT-TEST.md). DuckStation has not
  booted it yet: it wants a BIOS image and none is available.
  The pad API, the exact nugget revision, and the jump numbers
  in SPEC.md are unverified against a real run. The cube spins;
  nothing has been played yet.

Next step, in one line: the cube spins (Dec 1, 2026,
BOOT-TEST.md); add pad input from the pad example in the nugget
tree.
