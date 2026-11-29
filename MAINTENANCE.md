# Maintenance

## Versioning
Semantic Versioning. VERSION holds the current version, e.g. 0.1.0.
- Patch (0.1.1): typo fixes, small clarifications, bug fixes in Pip's Leap that do not change the game.
- Minor (0.2.0): a new template, a new platform guide, a new level, a new tool path.
- Major (1.0.0): the walkthrough is proven end to end by a total beginner, with a human play test in Mesen, and at least one other platform fully worked through.

## How to ship an update
1. Make the change in the working copy at `~/workspace/game-design-system/repo/`.
2. Bump VERSION.
3. Add an entry to CHANGELOG.md, dated, under Unreleased, then move it under the new version on release. Keep the Known gaps section honest.
4. Rebuild Pip's Leap if code changed: `cd 03-pips-leap && make`, then validate the ROM and run `test_game.py`. Record the result in `03-pips-leap/README.md`.
5. Push the full tree with the GitHub helper. The helper push replaces the whole tree, so the manifest must list every file that should exist. Generate it from the repo directory, do not hand-list it.
6. Tag the release: `vX.Y.Z` on the release commit, so a recipient can download that exact version.

## What stays in the repo
Original work only. No copied characters, art, music, or levels. No credentials, no private data, no personal information.
Build artifacts (*.o, *.map, main.s) are not committed. See .gitignore. The built ROM `03-pips-leap/game.nes` IS committed, so a beginner can play it without building.

## Known gaps, kept current
- Level 3 of Pip's Leap needs a human play test in Mesen.
- Modern console SDKs, devkit prices, and Lotcheck/TRC details are NDA-gated.
- Update the platforms guide when a tool version changes, and note the old version in CHANGELOG.md.
