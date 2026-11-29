# NES game spec template (C pipeline, neslib)

Copy this file, fill it in, and send it with any asset files. One game
per spec. Leave a section as "agent picks, original only" if you do
not care, and the agent will say so in the build notes. Do not leave
a required number blank; NES code needs exact numbers.

## 1. Game in one paragraph
Title (working title is fine), genre, single player or 2 player,
and the one sentence goal. Example: "Collect all coins in each room
without touching an enemy."

## 2. Core loop, in order
Number the steps the player repeats. Example: 1. Move. 2. Collect.
3. Door opens. 4. Next room, faster enemies.

## 3. Win, lose, score
Win condition, lose condition, lives or health (exact number),
score or timer, and what happens on game over (restart, title, etc).

## 4. Controls
Use this table. Say press (one action, use pad_trigger) or hold
(continuous, use pad_poll) for each button.

| Button | Action | Press or hold |
| --- | --- | --- |
| D-pad | Move player | Hold |
| A | Jump / confirm | Press |
| B | Attack / cancel | Press |
| Start | Pause / start | Press |
| Select | (unused, or say what) | |

## 5. Player
Speed in pixels per frame (the prototype uses 2), sprite size
(8x8 or 8x16, single tile or metasprite), jump height and gravity
if any, collision box in pixels, and what the player looks like
in words or in an attached PNG.

## 6. Enemies, obstacles, pickups
One block per thing, with these fields: what it is, how it moves
(pattern, speed, direction changes), spawn rule (where, how often,
how many at once), collision effect, and points if any. If it does
not move, say so. Do not write "smart AI" without the rule.

## 7. Levels and maps
Map size in tiles or screens, scrolling yes or no, how levels
change (new layout, faster, more enemies), and the layout itself:
either a tile grid using letters or numbers with a legend, or a
plain description the agent can turn into a grid and show you.

## 8. Tiles, sprites, palettes
List every tile and sprite. For each: size, what it depicts, and
its 4 colours (NES palette codes if you know them, colour names
if you do not; the agent picks codes and lists them). Remember:
4 colours per sprite, one is transparent; 4 colours per background
palette group. Attach PNGs if you have art, drawn in those colours.

## 9. Sound
For each sound: name, when it plays, and a short description
("short blip", "coin ding", "low thud"). For music: mood, tempo
(fast, slow), loop yes or no, and one track per screen if needed.
If no music is supplied, write "agent placeholder or silence"
and the agent will not invent a melody and call it yours.

## 10. Screens
Title, play, pause, game over. For each: what is shown, what
buttons do, and how you get to the next screen.

## 11. Difficulty
Starting values, and the ramp: per level, per minute, or per
score. Give numbers, not "gets harder".

## 12. Assets supplied
List files attached, with format: PNG tiles (8 pixel multiples,
4 colours per tile), FamiTracker .ftm or FamiStudio project for
music, or "none, agent invents original placeholders". Never send
copyrighted sprites, music, or characters to copy. The agent will
build original art and sound in that style instead.

## 13. Size and mapper
Default: NROM, 32KB PRG, 8KB CHR, 2KB RAM, no scrolling beyond
one screen, no expansion audio. If your game needs more (big
levels, many tiles, scrolling worlds), say so here and the agent
will pick a mapper (UNROM, MMC1, etc) and tell you why. Do not
pick a mapper yourself unless you know you need it.

## 14. Out of scope
What this version must NOT do. This keeps the first build small
and testable.

## 15. Acceptance test
How the agent must prove it works, in button terms. Example:
"Press Right 20 frames, player moves right. Touch the coin, it
respawns elsewhere. Touch an enemy, lose a life." The agent runs
the headless version of this test where possible and lists what
still needs your play test on desktop in Mesen.
