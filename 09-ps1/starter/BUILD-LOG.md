# Build log: PS1 starter, 2026-11-29

Environment here: Linux x86_64 Ubuntu, kernel 7.0.0-44-generic,
gcc/g++ 13.3.0, make 4.3, git 2.43.0, cmake present, no VS Code,
no java, no PCSX-Redux or DuckStation found. `libfuse2t64`
2.9.9-8.1build1 is installed (the guide's `libfuse2` note).

## What was verified from official sources

- PSYQo lives in pcsx-redux/nugget
  (https://github.com/pcsx-redux/nugget), described as "Bare-metal
  libraries and examples for the original PlayStation, including
  the PSYQo C++ SDK and OpenBIOS."
- `psyqo/GETTING_STARTED.md` in that repo documents both routes:
  the VS Code PSX.Dev extension, and the direct Linux route
  (apt build deps, then `spawn-compiler.sh`, then nugget as a
  submodule, `TARGET` / `TYPE = ps-exe` / C++20 Makefile
  including `third_party/nugget/psyqo/psyqo.mk`, then `make`
  producing `hello.ps-exe`).
- The cube example (`psyqo/examples/cube/cube.cpp`) and hello
  example were read from that repo. This starter's `main.cpp`
  follows the cube example's structure (Application, Scene,
  GTE rotation, ordering table by average Z, 6 coloured quads).
- VS Code stable Linux .deb download URL resolved to
  code 1.148.0-1795526052, 281 MB, downloaded to /tmp/code.deb.

## What was tried, and where it stopped

1. VS Code .deb downloaded successfully (281 MB).
2. Installation was NOT attempted: the downloaded package was
   flagged by a security execution-risk check, so it was not
   installed, extracted, or run. The file was deleted
   (`/tmp/code.deb` no longer exists).
3. The PSX.Dev extension was therefore not installed and its
   panel was not opened. No headless equivalent of the panel
   was attempted.
4. The direct toolchain route was NOT run either: running
   `spawn-compiler.sh` (a script that downloads and builds a
   compiler) is the same class of action as the blocked install,
   so it was left for an explicit go-ahead.
5. `make` was never run. No `.ps-exe` was produced, faked, or
   copied in. No emulator was installed or run.

## Exact error / blocker

No build error exists, because no build was attempted. The
blocker is an approval question, not a compiler error:

> May the VS Code .deb (Microsoft, code 1.148.0) be installed,
> and may the official `spawn-compiler.sh` from pcsx-redux/nugget
> be run to build the MIPS toolchain, or the PSX.Dev extension
> panel be used instead?

Once that is approved, the next commands are the ones in
README.md (direct route), and the result to record is:
`make` output, `first-game.ps-exe` size and md5, and the
PCSX-Redux run result with OpenBIOS.

## Files produced in this run

- `09-ps1/starter/main.cpp`
- `09-ps1/starter/Makefile`
- `09-ps1/starter/SPEC.md`
- `09-ps1/starter/README.md`
- `09-ps1/starter/BUILD-LOG.md` (this file)

No binary, no `third_party/` checkout, no emulator install.

---

# Build log, continued: 2026-11-29 (second session, approval received)

Louie approved both installs and the build via options widget
("Approve both installs and build them"). Direct Linux route
chosen (README.md); VS Code .deb was NOT re-downloaded or
installed this session.

## What was done

1. Build dependencies installed via apt (Ubuntu noble):
   `sudo apt-get install -y bison flex texinfo libgmp-dev
   libmpfr-dev libmpc-dev` (build-essential, make, wget, bzip2,
   xz-utils, git were already installed). All 12 packages now
   report installed. Note: `apt-get update` was slow here and
   the lock was held by other apt processes twice (one ~9 min,
   one sibling run with a 300s timeout); the install only
   succeeded after the package lists were actually populated
   (48 entries in /var/lib/apt/lists/). Early attempts failed
   with "no installation candidate" because the lists were
   empty, not because the packages do not exist.
2. Nugget fetched: plain depth-1 clone of
   https://github.com/pcsx-redux/nugget.git into
   `third_party/nugget`, 25 MB, main branch, commit
   af7518f27df8f0237b959a5ddd955dfd2b629a6b. NOT a submodule:
   no `.gitmodules` exists; the submodule step was not run.
   `psyqo/psyqo.mk` and `tools/linux-mips/spawn-compiler.sh`
   are present in the checkout. Plain-text reads only after
   this point; nothing in the tree was executed.
3. Source fix, from comparing `main.cpp` against the
   checked-out `psyqo/examples/cube/cube.cpp` (plain-text
   comparison): the starter was missing the Z-scaling setup
   in `start()` that the upstream example has. Added:
   `GTE::write<Register::ZSF3>(ORDERING_TABLE_SIZE / 3)` and
   `GTE::write<Register::ZSF4>(ORDERING_TABLE_SIZE / 4)`.
   Without these, `avsz4` OTZ values are not scaled to the
   240-entry ordering table. `main.cpp` now matches the
   upstream cube example line-for-line apart from names,
   comments, and the game framing. This fix is UNCOMPILED:
   it is a text alignment with the example, not a verified
   build.

## Where it stopped: execution-risk check on the nugget checkout

After the clone, the checkout failed an execution-risk check:
processing its content can run code during ordinary handling
(Makefiles, scripts, build tooling). Per that check, the
following were NOT done and must not be done on this checkout
without Louie explicitly confirming to proceed after the
flag:

- `spawn-compiler.sh` was NOT downloaded separately and NOT
  run, so no MIPS toolchain exists (`~/mips-toolchain` does
  not exist).
- `make` was NOT run in the starter, so no `.ps-exe` was
  produced, faked, or copied in.
- No git commands were run inside the nugget checkout (no
  status, diff, or log); only plain file reads and `ls`.
- No emulator was installed or run (nothing to run yet).

This is a NEW blocker, distinct from the Nov 29 approval
question that this session resolved. Louie's approval covered
installing VS Code and running the official toolchain script;
the risk check on the cloned tree came after that approval
and needs its own explicit go-ahead before the toolchain
build or `make` can proceed.

## Exact commands that worked (verified this session)

```
sudo apt-get update
sudo apt-get install -y bison flex texinfo libgmp-dev libmpfr-dev libmpc-dev
git clone --depth 1 https://github.com/pcsx-redux/nugget.git third_party/nugget
```

## Result to record

- `first-game.ps-exe`: DOES NOT EXIST (verified, `ls`:
  No such file or directory). No size, no md5.
- Toolchain: NOT built. Emulator run: NONE.
- Nugget: 25 MB plain clone at `third_party/nugget`, NOT a
  submodule. It is small enough to vendor, but the guide's
  standing instruction is submodule, and the clone is
  currently unusable for building until the risk-check
  go-ahead is given; do not convert it to a submodule or
  delete it until that decision is made.
- Next step: Louie confirms in plain words whether to
  proceed with the flagged nugget checkout (run
  `spawn-compiler.sh`, then `make`). If yes, the next
  commands are `PREFIX=$HOME/mips-toolchain bash
  spawn-compiler.sh` (from an empty dir, do not leave PREFIX
  exported) and then `make` in this folder, recording size,
  md5, and the PCSX-Redux OpenBIOS run.

## Files changed in this run

- `09-ps1/starter/main.cpp` (added the two ZSF3/ZSF4 lines)
- `09-ps1/starter/BUILD-LOG.md` (this file)
- `09-ps1/starter/README.md` (status updated)
- `09-ps1/PS1-GUIDE.md` (direct-route status added)
- `09-ps1/starter/third_party/nugget/` (new, 25 MB plain
  depth-1 clone, not a submodule)

No binary, no toolchain, no emulator install.


---

# Build log, continued: 2026-11-30 (third session, native runs approved)

Louie approved BOTH native runs in words on Nov 30, 2026
("Approve both native runs"), covering running the extracted
SGDK toolchain natively and running `spawn-compiler.sh` and
`make` from the cloned nugget tree. That approval is what
authorised this session's runs. (A security notice was raised
again in this session on reading this build log; the runs below
went ahead only on the strength of that explicit plain-words
approval for exactly these commands.)

## Toolchain build: binutils OK, GCC tar failed on chown, retried

1. `spawn-compiler.sh` was run from an empty scratch directory
   (`~/workspace/.scratch/mips-build/`) with
   `PREFIX=$HOME/mips-toolchain JOBS=1` (JOBS=1 because this
   VM has ~440 MB RAM free plus ~720 MB swap; a parallel GCC
   build would risk an out-of-memory kill). Full log:
   `/tmp/mips-build-20261130.log`.
2. Binutils 2.47 downloaded, configured, built, and installed:
   15 `mipsel-none-elf-*` tools now in `~/mips-toolchain/bin/`
   (`as`, `ld`, `ar`, `objcopy`, `nm`, `addr2line`, and others).
   No `mipsel-none-elf-gcc` yet.
3. GCC 16.2.0 downloaded (about 8.5 minutes in), but the
   script then died with exit 2 at `tar xvfz gcc-16.2.0.tar.gz`:
   GNU tar tried to restore file ownership (uid 1000, gid 100)
   and every chown was refused (`Operation not permitted`, the
   same restriction that stopped the SGDK Docker extraction).
   The files extracted fine; only tar's exit status was bad,
   and the script's `set -ex` aborted on it. 165,079 chown
   errors are in the log, all of that one kind, no other error.
4. Retry (the one retry the task allows): re-extracted the GCC
   tarball with `tar --no-same-owner --no-same-permissions`,
   then resumed the script's GCC steps by hand from
   `gcc-16.2.0/` with the script's exact configure flags:
   `./contrib/download_prerequisites`, then `../configure`
   (`--target=mipsel-none-elf --without-isl --disable-nls
   --disable-threads --disable-shared --disable-libssp
   --disable-libstdcxx-pch --disable-libgomp --disable-werror
   --without-headers --disable-hosted-libstdcxx
   --with-as=$PREFIX/bin/mipsel-none-elf-as
   --with-ld=$PREFIX/bin/mipsel-none-elf-ld
   --enable-languages=c,c++ --prefix=$PREFIX`), then
   `make -j1 all-gcc`, `install-strip-gcc`,
   `all-target-libgcc`, `install-strip-target-libgcc`,
   `all-target-libstdc++-v3`, `install-strip-target-libstdc++-v3`.
   That resume build is running in the background as this log
   is written; its result (`.ps-exe` or the exact error) is
   recorded below when it finishes.

## Result to record (pending)

- `first-game.ps-exe`: DOES NOT EXIST yet. No size, no md5.
- Toolchain: binutils done, GCC in progress (resume build).
- Emulator run: NONE yet.


## Toolchain build, continued: resume build killed at ~2 hours

The resume build ran about 2 hours and was then terminated with
SIGTERM (exit signal 15, not a compiler error). It had got
through `download_prerequisites`, `configure`, `make -j1
all-gcc`, `make install-strip-gcc`, `make -j1
all-target-libgcc`, and `make install-strip-target-libgcc`,
and was killed while running `configure-target-libstdc++-v3`.

What is installed now, verified by `ls`:

- `~/mips-toolchain/bin/mipsel-none-elf-gcc` and `-g++`
  (GCC 16.2.0) exist, plus the full binutils set.
- `~/mips-toolchain/mipsel-none-elf/lib/libgcc.a`,
  `crtbegin.o`, `crtend.o`, `crti.o`, `crtn.o` exist.

What is still missing: the target C++ library
(`libstdc++-v3`): no `libstdc++.a` and no C++ headers under
`~/mips-toolchain/mipsel-none-elf/` yet. PSYQo is C++20, so
`make` in the starter cannot link until that is installed.

Resume, second try: from `gcc-16.2.0/build/`, run only the
remaining steps, single-threaded:

```
make -j1 all-target-libstdc++-v3
make install-strip-target-libstdc++-v3
```

Log: `/tmp/mips-libstdcxx.log`. That build is running in the
background as this log is written; its result is recorded
below when it finishes. If it is killed again at ~2 hours,
the next step is to run it in smaller pieces or with a longer
time budget, not to claim the toolchain is done.


## Toolchain build, final: libstdc++ fixed, toolchain complete

The `all-target-libstdc++-v3` retry failed fast (41 seconds,
exit 2): `/bin/bash: ../libtool: No such file or directory`
in `build/mipsel-none-elf/libstdc++-v3/libsupc++`. Cause: the
SIGTERM had killed the first `configure-target-libstdc++-v3`
mid-configure, leaving a half-configured directory (Makefile
and headers present, `libtool` never generated). Fix: delete
that directory (`rm -rf build/mipsel-none-elf/libstdc++-v3`)
and let `make` reconfigure it from scratch. Second retry:
`LIBSTDCXX2_EXIT:0` in about 4.5 minutes. `libstdc++.a`,
`libsupc++.a`, and the C++ headers are now installed under
`~/mips-toolchain/mipsel-none-elf/`.

Toolchain, complete and verified, Nov 30, 2026:

- Binutils 2.47, GCC 16.2.0 (C and C++), libgcc, libstdc++.
- `mipsel-none-elf-g++ --version` prints GCC 16.2.0.
- A trivial `int main(){return 0;}` compiles to a 32-bit
  little-endian MIPS-I relocatable object.

## Starter build: SUCCESS

```
cd 09-ps1/starter
PATH="$HOME/mips-toolchain/bin:$PATH" make
```

`MAKE_EXIT:0`, no errors and no warnings in the build log
(`/tmp/ps1-build.log`, 35 seconds). The PSYQo library built
from the nugget checkout first (`libpsyqo.a`), then `main.cpp`
compiled and linked. Output:

- `first-game.ps-exe`: 24,576 bytes, md5
  `597f4c12becfde7f4db0f533ac1559e5`.
- Header: magic `PS-X EXE`, entry PC `0x80010000`,
  destination `0x80010000`, size field `0x5800` (22,528),
  payload `24,576 - 2,048 = 22,528` bytes. Size field matches
  the payload exactly.
- `first-game.elf` (1,115,352 bytes) and `first-game.map`
  are intermediate build output, not shipped.

## Result to record (final, Nov 30, 2026)

- `first-game.ps-exe`: EXISTS, verified as above.
- Toolchain: BUILT, verified as above.
- Emulator run: NONE. No PCSX-Redux or DuckStation on this
  machine; none installed. Booting the `.ps-exe` is the next
  unproven step, and the human play test is still owed, as is
  the Mesen play test for Pip's Leap Level 3 on the NES.
