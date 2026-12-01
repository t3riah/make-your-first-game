# Boot test: PS1 starter v0.4.0 — 2026-12-01

Result: **BOOTS. The cube spins.** `first-game.ps-exe` runs under
PCSX-Redux with the bundled OpenBIOS, no crash, no blank screen.
Verified twice in a row with identical log output.

## Emulator

- **PCSX-Redux, dev build a4f799db** (changeset
  `a4f799dbbcbabc760aa20039e532f7cd16b91a39`, built 2026-12-01
  00:36:03 UTC, from `pcsx-redux -version`).
- Installed at `~/workspace/emulators/pcsx-redux/` (extracted
  AppImage; the zip it came in is kept next to it).
- Install command: downloaded the current dev Linux x64 zip from
  the project's distrib.app manifest
  (`https://distrib.app/storage/manifests/pcsx-redux/dev-linux-x64/manifest.json`,
  build 698, 92,948,653 bytes, md5
  `5ead19eb7702cc42760202cede3d8b37`, verified after download),
  unzipped it, ran the AppImage with `--appimage-extract`.
  Note: the PCSX-Redux GitHub repo publishes no releases and no
  tags (API returns empty lists); the AppImage comes from
  distrib.app, which is the link the project's own README gives.
  The `https://distrib.app/pub/org/pcsx-redux/project/dev-linux-x64`
  URL itself is a JavaScript page, not the binary; the direct
  asset URL comes from the manifest JSON above.

## BIOS

- **OpenBIOS, bundled with PCSX-Redux.** No commercial BIOS was
  downloaded or used. File:
  `squashfs-root/usr/share/pcsx-redux/resources/openbios.bin`
  inside the install dir, 524,288 bytes, md5
  `77db0e3b84968c09a04f35d4fcfb097a`. The emulator log confirms
  `Loaded BIOS: .../openbios.bin` and `OpenBIOS detected
  (649bf5aa)`.

## Command run

Display: private Xvfb on `:97` (`Xvfb :97 -ac -screen 0
1024x768x24`), `DISPLAY=:97`. Display :98 was already in use by
another agent's emulator run that day, so :97 was picked to
avoid colliding with it.

```
pcsx-redux -stdout -noupdate -portable=/tmp/pcsx-redux-portable \
  -softgpu -fastboot \
  -bios ~/workspace/emulators/pcsx-redux/squashfs-root/usr/share/pcsx-redux/resources/openbios.bin \
  -exe ~/workspace/game-design-system/repo/09-ps1/starter/first-game.ps-exe \
  -run
```

Flags: `-softgpu` (software GPU renderer, avoids the OpenGL /
vsync problems Xvfb has — see the DuckStation notes below),
`-fastboot` (skip the BIOS shell), `-noupdate` (suppresses the
first-run update-check popup that covered part of the screen on
the first boot), `-portable=/tmp/pcsx-redux-portable` (settings
and fresh memory cards kept out of the home directory).

## Run

- Two boots, each run for ~28–29 seconds of wall time, then
  stopped by killing the emulator (exit 255 is the SIGTERM from
  that kill, not a crash). Both boots produced the same log.
- Screenshots taken of the Xvfb root window at ~20 s and ~28 s
  into the run.

## What was seen

- A flat-shaded cube spinning on a dark grey background, exactly
  as the README expects.
- Screenshot `boot-screenshot.png` (saved next to this file,
  1024x768, md5 `743cf66fafc45724467fa5c1ef265b2a`, taken ~20 s
  into the second boot): three faces visible at once — blue
  (0,0,255), magenta (255,0,255), red (255,0,0) — on grey
  (58,58,58).
- The ~28 s shot shows a single blue face at a different
  orientation: the cube had rotated between the two shots.
- Pixel counts (measured with PIL, not eyeballed): in the saved
  shot, background grey 593,020 px (75.4%), blue 142,910 px
  (18.2%), magenta 30,380 px (3.9%), red 8,784 px (1.1%);
  non-background pixels 193,412, bounding box x 314–855,
  y 56–624. Between the two clean shots, 126,099 pixels (16.0%
  of the frame) differ — that is the cube moving, not a static
  image. First boot's pair differed by 135,908 px (17.3%).
- No crash, no error dialog, no BIOS screen stuck on display.
  The emulator window (`PCSX-Redux`) stayed up for the whole run.

## Emulator log excerpt (identical on both boots)

```
Loaded BIOS: /home/hatch/workspace/emulators/pcsx-redux/squashfs-root/usr/share/pcsx-redux/resources/openbios.bin
OpenBIOS detected (649bf5aa)
PS-X Realtime Kernel OpenBios - build id unknown.
Copyright (C) 2019-2026 PCSX-Redux authors.
KERNEL SETUP!
Hijacked shell, loading /home/hatch/workspace/game-design-system/repo/09-ps1/starter/first-game.ps-exe...
Successful: new PC = 80010000...
*** PSYQo Application - starting ***
Current heap start: 0x80017f48
Current heap end: 0x80017f58
```

Full log: `/tmp/pcsx-boot.log` (45 lines; the ALSA "cannot find
card '0'" lines are the VM having no sound card — audio fell
back to the dummy driver, which does not affect the boot).
No errors after `PSYQo Application - starting`.

## The binary, after the test

No rebuild was needed and none was done: the bug was never in
our code. `first-game.ps-exe` is untouched, still 24,576 bytes,
md5 `597f4c12becfde7f4db0f533ac1559e5`. The MIPS toolchain at
`~/mips-toolchain` still exists (GCC 16.2.0 verified) — the VM
replacement did not wipe it.

## DuckStation, tried first and set aside

DuckStation 0.1-13008-g8877d6af6 (master), AppImage from the
`preview` release (published 2026-12-01T05:29:45Z), 96,280,864
bytes, md5 `8cb9164ace4d8d653b6ba958947c477e`, installed at
`~/workspace/emulators/duckstation/` (extracted AppImage).
It did **not** boot the exe: it stops at a `Process Startup
Failed` dialog with an empty message, and its log stops after
memory allocation. Its BIOS directory is empty, and DuckStation
needs a BIOS image to start; none is available here and no
commercial BIOS was downloaded. Two smaller DuckStation
findings, for the record: under Xvfb it pops a `Failed to set
vsync to off` dialog (software GL has no vsync control), and
`-exe` alone does not satisfy `-batch` — batch mode wants a
positional boot filename. DuckStation stays installed as the
second emulator; PCSX-Redux is the one that works here.

## Still unproven

- Human play feel and controls: this build has no pad input by
  design, so nothing was played.
- Level completion: there are no levels yet.
- Frame rate / exact frame count: the runs were timed in seconds
  (~28 s each), not frames; no frame counter was instrumented.
  The cube visibly rotates, so frames are being produced, but no
  fps number was measured.
- Audio: the VM has no sound card; audio ran on the dummy
  driver and was not listened to.
- Real hardware: emulator only, as expected at this stage.
- DuckStation boot: still blocked on a BIOS image (see above);
  only the PCSX-Redux + OpenBIOS path is proven.
