# First Leap: Genesis starter (SGDK 2.11)

A smallest-possible original run-and-jump starter for the Sega Genesis,
built with SGDK 2.11 in C. No copied art, music, or levels: the player,
ground, and flag are solid-colour tiles generated in code, and there is
no sound yet.

## Build status

**Built and verified on this machine, Dec 1, 2026 (v0.4.2).**
`out/rom.bin` exists: 131,072 bytes, md5
`72c6a4521c8a680ca7f941efdb876a44` (was
`7d89bd62b47cbb819da3f27396947e94` in v0.4.1, before the erase fix).
Header check passed: first 16 bytes read `SEGA MEGA DRIVE `,
domestic name `FIRST LEAP`, reset vector `0x200`, size is a
multiple of 131,072, and SGDK's own `sizebnd` tool wrote the
checksum field (`0x7ba9` on this build). One open note:
recomputing the checksum by the textbook Genesis rule (sum of
16-bit words from $200) gives `0x3e93`, not the `sizebnd` value,
and reverse-engineering `sizebnd`'s exact algorithm did not settle
it in the time spent. The value in the ROM is the one SGDK's own
tool wrote, and emulators check the `SEGA` string, not this field,
so this is recorded, not treated as a failure. Build was
warning-free.

## Boot test (Dec 1, 2026, v0.4.2, run 12)

**Booted and played headless in BlastEm 0.6.3** (apt package
`0.6.3.4-1build1`, binary `/usr/games/blastem`). Full report:
`BOOT-TEST.md`. Screenshot: `boot-screenshot.png`.

What was seen, measured from pixels: title screen (`FIRST LEAP /
A RUN AND JUMP STARTER / PRESS START`); after START, `HEARTS 3`,
red 16x16 player exactly at (16, 176), green ground with the 32 px
gap, yellow 16x16 flag exactly at (288, 176). Holding Right ran the
player into the gap, cost 1 heart (`HEARTS 2`), respawned at x 16.
A running jump cleared the gap and landed at x 264, 8 px short of
the flag. No crash, no blank screen.

Two setup facts: BlastEm needs `SDL_AUDIODRIVER=dummy` (no audio
device here, otherwise a fatal audio dialog blocks the boot) and a
full user config with `gl off` (otherwise a vsync dialog blocks the
boot; a partial config also breaks all keyboard input).

**Fixed in v0.4.2:** falling into the gap used to erase one 8x8
ground tile at the gap edge (`erasePlayer()` in `main.c` blanked
the player's tile rect once the falling player reached ground row
24). `erasePlayer()` now restores the level tile under each cell
(green ground, yellow flag, blank otherwise). Run 12 verified it:
green ground stays at 57,600 px in the run and jump shots after
the gap fall. No change to jump physics, run speed, hearts, gap,
flag, or level layout.

Still unproven after the boot test: human play feel, win screen
(player stopped 8 px short of the flag), game over at 0 hearts,
and sound (none yet by design).

## Mad Lib

- Player: a red square, runs at 2 pixels per frame.
- Jump: A, B, or C, press only, on the ground only.
- Gap: 32 pixels wide. One gap in level 1.
- Hearts: 3. Falling into the gap costs 1 heart and restarts the player.
- Flag: a yellow square at x 288. Touch it to win.
- Levels: 1. Win by reaching the flag. Lose when hearts reach 0.

## Spec (exact numbers, whole numbers only)

| Item | Number |
| --- | --- |
| Screen | 320 x 224, tiles 8 x 8 |
| Player size | 16 x 16, starts at x 16, y 176 |
| Run speed | 2 pixels per frame (RIGHT, LEFT also 2) |
| Jump initial velocity | -11 pixels per frame |
| Gravity | 1 per frame |
| Max fall speed | 8 pixels per frame |
| Jump height | 55 pixels (10 + 9 + 8 + 7 + 6 + 5 + 4 + 3 + 2 + 1) |
| Jump air time | 22 frames, 44 pixels of horizontal range |
| Gap | 32 pixels wide, x 160 to 191 |
| Gap clearance | Full jump carries 44 pixels, 12 to spare |
| Ground top | y 192 (tile row 24) |
| Pit floor (lose a heart) | y 224 |
| Flag | x 288, y 176, 16 x 16 |
| Hearts | 3 |
| Floating point | None. No `float` or `double` anywhere. |

## Setup

1. Install Java, then check it: `java -version`.
2. Get SGDK 2.11. On Windows, download the release from
   https://github.com/Stephane-D/SGDK and unzip it somewhere with no
   spaces in the path, for example `C:\sgdk`. On Linux there is no
   prebuilt release in the same way: use the Docker image
   `hldtux/docker-sgdk:v2.11` (or `registry.gitlab.com/doragasu/docker-sgdk:v2.11`),
   or the MarsDev environment, both linked from the SGDK page above.
   Do not hand-build the cross-compiler for your first game.
3. Set `GDK` to the SGDK folder. On Windows, `GDK=C:\sgdk`. Check it
   in a new terminal; if it is empty, the build fails.
4. This starter needs no extra files. Its `Makefile` is one line:
   `include $(GDK)/makefile.gen`.

On this machine (Linux x86_64, Ubuntu, Nov 29, 2026) the Docker route
was attempted and is BLOCKED, not just unproven:

- `docker` and `java` were both missing at the start. No BlastEm or
  RetroArch was found either.
- `apt-get install -y docker.io default-jre-headless` was attempted
  repeatedly. Early attempts failed with
  `E: Could not get lock /var/lib/dpkg/lock-frontend`, held by a system
  os-intent replay process that kept re-taking the lock.
- Later attempts failed differently: `E: Couldn't find any package by
  regex 'docker.io'` and `E: Unable to locate package
  default-jre-headless`. The package lists no longer resolved the
  names even though `apt-cache policy` had listed them earlier.
- A final attempt (`apt-get update`, then the install) triggered an
  approval request that was not answered in time, so the install was
  not performed. It still needs the user's approval before anyone
  retries it. Do not re-run the install until that approval is given.
- The official SGDK pages were checked live: SGDK 2.11 is current,
  its Docker files were removed upstream, and the recommended Linux
  route is the Doragasu image
  (`registry.gitlab.com/doragasu/docker-sgdk:v2.11`) or
  `hldtux/docker-sgdk:v2.11` on Docker Hub.

Update Nov 29, 2026, evening (Louie approved the install that day via
"Approve both installs and build them"):

- The install DID run this time and succeeded: `apt-get update`
  (4 min 7 s, 1184 kB fetched, some index files failed: nodesource
  InRelease, mirror.cogentco.com noble / noble-updates / noble-security
  InRelease, backports universe Packages; the main lists resolved
  anyway), then `apt-get install -y docker.io default-jre-headless`
  exit 0. Docker 29.1.3 and OpenJDK 21.0.13.1 installed and verified
  (`docker --version`, `java -version`). Logs:
  `~/workspace/.scratch/apt-update.log`,
  `~/workspace/.scratch/apt-install.log`.
- NOTE: the VM was replaced mid-task and wiped the install; the
  commands above were run a second time after the reset and succeeded
  again. System packages do NOT survive a VM replacement; only
  `~/workspace` and `~` persist. Any future session must reinstall
  docker.io and default-jre-headless first.
- The Docker daemon does NOT start on its own (no systemd here) and
  the default start fails: `iptables ... Permission denied (you must
  be root)`. It starts with
  `dockerd --iptables=false --bridge=none` (log at
  `~/workspace/.scratch/dockerd-vfs.log`). Default storage driver
  overlayfs then fails on container start (`failed to mount ...
  fstype: overlay ... invalid argument`), so the daemon must run with
  `--storage-driver=vfs`.
- `docker pull` fails for BOTH images: `TLS handshake timeout`
  against registry-1.docker.io and registry.gitlab.com, while curl
  through the same proxy reaches both registries fine. The daemon's
  Go client cannot complete the TLS handshake through the egress
  proxy. Workaround that worked: fetch the image through the registry
  HTTP API with curl and `docker load` it. Script:
  `~/workspace/.scratch/fetch-sgdk-image.py` (Docker Hub) and
  `~/workspace/.scratch/fetch-doragasu.py` (GitLab). Image tarballs:
  `~/workspace/.scratch/sgdk-v2.11.tar` (hldtux),
  layers in `~/workspace/.scratch/doragasu-img/`.
- `hldtux/docker-sgdk:v2.11` is ARM64-only (config architecture
  arm64, created 2025-11-22). It cannot run on this amd64 host.
  `registry.gitlab.com/doragasu/docker-sgdk:v2.11` is amd64
  (created 2025-04-16), 8 layers, 552.8 MB, same layout
  (`GDK=/sgdk`, workdir `/m68k`, entrypoint
  `make -f /sgdk/makefile.gen`). Its layers are downloaded and
  size-verified.
- BLOCKER, hard: this VM cannot run containers at all. Even a trivial
  empty image fails with `runc create failed: ... join container
  mntns: setns: operation not permitted`. The Docker route is dead
  on this machine, not just slow.
- Workaround staged but NOT run: the doragasu image layers were
  extracted (GNU tar, `--no-same-owner --no-same-permissions`,
  because chown to other uids/gids is also refused) to
  `~/workspace/.scratch/sgdk-root/`, which now holds a full `/sgdk`
  tree (`makefile.gen`, `bin/`, `inc/`, `lib/`, `tools/`). The native
  build would be `GDK=$HOME/workspace/.scratch/sgdk-root/sgdk make`
  from this folder. That step was STOPPED before running anything
  from the extracted tree: the extracted content failed an
  execution-risk check, so it needs Louie's explicit go-ahead to run
  the toolchain natively on the host (same binaries as the approved
  Docker image, but outside a container). Do NOT run it until he
  says so.

Update Nov 30, 2026: Louie approved the native run in words
("Approve both native runs"). The extracted toolchain was run
natively and the build SUCCEEDED. The VM was replaced again after
that approval, so Docker and Java are once again NOT installed on
the host, but the extracted toolchain in
`~/workspace/.scratch/sgdk-root/` survives (only `~/workspace`
persists across replacements). The native build that worked:

```
cd 08-genesis/starter
PATH="$HOME/workspace/.scratch/sgdk-root/usr/bin:$HOME/workspace/.scratch/sgdk-root/sgdk/bin:$HOME/workspace/.scratch/sgdk-root/sgdk/tools:$PATH" \
GDK="$HOME/workspace/.scratch/sgdk-root/sgdk" \
make JAVA="$HOME/workspace/.scratch/sgdk-root/usr/lib/jvm/java-17-openjdk-amd64/bin/java"
```

Why the `JAVA=` override: the `java` on the host is gone, and the
one inside the extracted rootfs is a symlink to the absolute path
`/usr/lib/jvm/...`, which does not exist on the host. The real
binary at `sgdk-root/usr/lib/jvm/java-17-openjdk-amd64/bin/java`
works when called by its full path. `PATH` also needs the SGDK
`bin/` and `tools/` folders for `bintos`, `sjasm`, `mac68k`, and
`convsym`, and `usr/bin/` for `m68k-elf-gcc` and friends.

Two source fixes were needed before the build passed, both in the
starter, not in SGDK:

1. The starter's `src/rom_header.c` defined `rom_header` a second
   time: SGDK already compiles its own `src/boot/rom_head.c` into
   the ROM, so the link failed with `multiple definition of
   'rom_header'`. Fix: the custom FIRST LEAP header now lives in
   `src/boot/rom_head.c` (SGDK's makefile never overwrites a file
   already there), and `src/rom_header.c` is deleted.
2. The header's `notes` field is 40 characters, not 48 (SGDK
   `sys.h` `ROMHeader`). The starter comment said 48, and the
   48-character notes string warned `initializer-string for array
   of 'char' is too long`. It is now 39 characters, and the build
   is warning-free.

## Build

```
cd 08-genesis/starter
make
```

You should get `out/rom.bin`. On this machine use the native
command above, with `GDK` pointing at the extracted toolchain.

With Docker instead of a local SGDK install, from this folder:

```
docker run --rm -v "$PWD:/m68k" -t hldtux/docker-sgdk:v2.11
```

Note: `hldtux/docker-sgdk:v2.11` is ARM64-only, so that command
does not work on an amd64 host. Use the doragasu image
(`registry.gitlab.com/doragasu/docker-sgdk:v2.11`) instead, or the
native route above.

## Verify the ROM

```
file out/rom.bin
hexdump -C out/rom.bin | head -5
md5sum out/rom.bin
ls -l out/rom.bin
```

The header check: the first 16 bytes must read `SEGA MEGA DRIVE `.
The file should be a multiple of 131072 bytes (SGDK pads the ROM).
Verified Dec 1, 2026 (v0.4.2): size 131,072 bytes, md5
`72c6a4521c8a680ca7f941efdb876a44`, header `SEGA MEGA DRIVE `,
domestic name `FIRST LEAP`, reset vector `0x200`, checksum field
`0x7ba9` (written by SGDK's `sizebnd`; see the open note in Build
status about the textbook recomputation giving `0x3e93`). The
v0.4.1 ROM was md5 `7d89bd62b47cbb819da3f27396947e94`, checksum
`0x80fc`.

## Run it in BlastEm

1. Install BlastEm (https://www.retrodev.com/blastem/).
2. Open `out/rom.bin` in BlastEm.
3. Title screen: press START (Enter on the keyboard by default, or
   the Genesis START button on a controller).
4. RIGHT runs right, LEFT runs left, A/B/C jumps. Cross the gap,
   touch the yellow flag to win. Falling in the gap costs a heart.
5. After a win or a game over, press START to play again.

## Playtest checklist

- Boot: title screen shows.
- START starts play.
- RIGHT moves right, LEFT moves left.
- Jump leaves the ground and lands; height feels like 55 pixels.
- The gap can be crossed with a full jump, and falling in costs 1 heart.
- Touching the flag wins; hearts at 0 is game over; START restarts.
- Play it with no notes and write down where you died, waited, or
  were confused. Those notes are the next fix list.

## Files

- `src/main.c` - the whole game: title, play, win, game over.
- `src/boot/rom_head.c` - Genesis ROM header (name, serial,
  regions), FIRST LEAP. SGDK copies its own boot files here on
  the first build; this file is the customised copy, not SGDK's
  default (which says SAMPLE PROGRAM).
- `src/boot/sega.s` - SGDK startup code, copied by the makefile.
- `Makefile` - one line, includes SGDK's `makefile.gen`.
- `out/rom.bin` - the built ROM (131,072 bytes). The rest of
  `out/` is intermediate build output; `.gitignore` keeps all of
  `out/` out except `out/rom.bin`.
- `README.md` - this file.

## Next steps (not in this starter)

- A spike that costs a heart on touch, with invincibility frames.
- An enemy that patrols between two x positions.
- A second level that adds one new thing, not two.
- Art as indexed PNGs (divisible by 8, at most 15 colours plus
  transparent per palette) and sound through the YM2612.
