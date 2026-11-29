# SNES game spec template (PVSnesLib, C)

Copy this file, fill it in, and send it with any asset files. One game per spec. Leave a section as "agent picks, original only" if you do not care, and the agent will say so in the build notes. Do not leave a required number blank; SNES code needs exact numbers.

This is the NES spec template, adapted for the SNES. The structure is the same. Sections 5, 8, and 13 are the ones that change most.

## 1. Game in one paragraph
Title (working title is fine), genre, single player or 2 player, and the one sentence goal. Example: "Collect all coins in each room without touching an enemy."

## 2. Core loop, in order
Number the steps the player repeats. Example: 1. Move. 2. Collect. 3. Door opens. 4. Next room, faster enemies.

## 3. Win, lose, score
Win condition, lose condition, lives or health (exact number), score or timer, and what happens on game over (restart, title, etc). On the SNES you can show score and lives as text, using the console text functions in the Hello World example. Say whether the score is a number on screen, a picture, or not shown in v1.

## 4. Controls
Use this table. Say press (one action) or hold (continuous) for each button. The SNES controller has more buttons than the NES: D-pad, A, B, X, Y, L, R, Start, Select.

| Button | Action | Press or hold |
| --- | --- | --- |
| D-pad | Move player | Hold |
| A | Jump / confirm | Press |
| B | Attack / cancel | Press |
| X | ___ | ___ |
| Y | ___ | ___ |
| L / R | ___ | ___ |
| Start | Pause / start | Press |
| Select | (unused, or say what) | ___ |

Do not assign a button just because it exists. Unused is a valid answer.

## 5. Player
Speed in pixels per frame (start at 2, the same as Pip's Leap on the NES, and measure before you change it), sprite size (8x8, 16x16, or a larger sprite made of several 8x8 tiles), jump height and gravity if any (starting velocity, gravity per frame, measured height in pixels), collision box in pixels, and what the player looks like in words or in an attached PNG.

SNES difference: a sprite has 15 colors plus transparent, not 3 plus transparent as on the NES. Say how many colors your player sprite uses, and keep it under 15. Total sprites on screen at once must stay under 128, and under 32 per horizontal line.

## 6. Enemies, obstacles, pickups
One block per thing, with these fields: what it is, how it moves (pattern, speed, direction changes), spawn rule (where, how often, how many at once), collision effect, and points if any. If it does not move, say so. Do not write "smart AI" without the rule.

## 7. Levels and maps
Map size in tiles or screens, scrolling yes or no, how levels change (new layout, faster, more enemies), and the layout itself: either a tile grid using letters or numbers with a legend, or a plain description the agent can turn into a grid and show you.

Start with one screen, no scrolling, in Mode 1 at 256x224. Add scrolling only after the single screen version works.

## 8. Tiles, sprites, palettes
List every tile and sprite. For each: size, what it depicts, and its colors. Remember: a SNES sprite has 15 colors plus transparent, a background layer in Mode 1 has 16 colors, and 256 colors can be on screen at once from 32,768 total. Attach PNGs if you have art, drawn in those colors.

Do not draw art in unlimited colors and expect the SNES to show them. Pick the palette first, then draw inside it.

## 9. Sound
For each sound: name, when it plays, and a short description ("short blip", "coin ding", "low thud"). For music: mood, tempo (fast, slow), loop yes or no, and one track per screen if needed. If no music is supplied, write "agent placeholder or silence" and the agent will not invent a melody and call it yours.

The SNES sound chip has 8 channels and 64KB of sound RAM. That is more room than the NES, but the rule is the same: one short sound per event in v1, no full song before the core loop is playable.

## 10. Screens
Title, play, pause, game over. For each: what is shown, what buttons do, and how you get to the next screen. Say what text is on each screen, in words, and keep it short.

## 11. Difficulty
Starting values, and the ramp: per level, per minute, or per score. Give numbers, not "gets harder".

## 12. Assets supplied
List files attached, with format: PNG tiles (8 pixel multiples, colors per tile as in section 8), or "none, agent invents original placeholders". Never send copyrighted sprites, music, or characters to copy. The agent will build original art and sound in that style instead.

## 13. Size and cartridge type
Default: LoROM, Mode 1, 256x224, no scrolling beyond one screen in v1. If your game needs more (big levels, many tiles, scrolling worlds), say so here and the agent will pick a cartridge type (LoROM, HiROM, FastROM) and tell you why. Do not pick a cartridge type yourself unless you know you need it.

## 14. Out of scope
What this version must NOT do. This keeps the first build small and testable.

## 15. Acceptance test
How the agent must prove it works, in button terms. Example: "Press Right 20 frames, player moves right. Touch the coin, it respawns elsewhere. Touch an enemy, lose a life." The agent runs the headless version of this test where possible and lists what still needs a play test in bsnes or Mesen. For the SNES, say which emulator the test was run in, by name.
