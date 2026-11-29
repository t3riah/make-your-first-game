# Game Mad Lib: the fundamental pieces

Every game, regardless of genre, is made from the same pieces.
Change the words, not the structure.

## The pieces

1. Player: who you control, and what one body on screen can do.
2. Goal: what winning looks like, in one sentence.
3. Verb: the 1 to 3 actions you repeat. Depth comes from one verb
   used in many ways, not from many verbs used once.
4. Obstacle: what pushes back. Enemies, gravity, timer, board,
   hazards, opponents.
5. Resource: what you spend or lose. Health, lives, time, moves,
   ammo, money, inventory space.
6. Loop: the minute loop. Do X, get Y, face harder Z, repeat.
   Plus the session loop: start, play, end, score, try again.
7. Win: the exact end condition.
8. Lose: the exact end condition.
9. Ramp: how it gets harder. Faster, more, new tool, new area,
   new enemy, less time.
10. Space: how the world is shown. Single screen, scrolling,
    room by room, grid, overhead map, or overhead plus interior.
11. Feedback: what the player sees when an action works or
    fails. Flash, sound, bounce, score pop, screen shake.

If a piece is missing, the game feels empty or unfair. If a
piece is vague, the player cannot tell if they are winning.

## The Mad Lib

Fill every blank. If you cannot fill one, the spec is not ready.

You are a ___ who must ___.
You do it by ___ing, and sometimes ___ing.
What pushes back is ___.
You have ___ (resource), and you lose it by ___.
You win when ___.
You lose when ___.
Each level or round, ___ gets harder by ___.
The world is shown as ___.
When you succeed you see/hear ___. When you fail you see/hear ___.

Example, filled in plain words, not copied from any game:

You are a runner who must reach the exit.
You do it by running and jumping, and sometimes throwing.
What pushes back is gaps, spikes, and patrolling enemies.
You have 3 hearts, and you lose one by touching an enemy or hazard.
You win when you reach the exit with the key.
You lose when all hearts are gone.
Each level, enemies get faster and gaps get wider.
The world is shown as a side scrolling level.
When you succeed you see a flash and a score pop. When you fail
you see a knockback and a heart break.

## Reusable templates

Pick one as the base, then change the nouns.

### 1. Run and jump
Verb: run, jump.
Obstacle: gaps, hazards, enemies.
Resource: hearts or lives.
Win: reach the exit. Lose: fall or run out of hearts.
Ramp: wider gaps, faster enemies, more hazards.
Best for: platformers, runners.

### 2. Pick up and throw
Verb: pick up, throw, drop.
Obstacle: enemies, blocked paths, high ledges.
Resource: held item, health.
Win: deliver or destroy the target. Lose: health gone.
Ramp: heavier items, more enemies, items with two uses.
Best for: co-op platformers, puzzle action.
Lesson from study: one item can attack, defend, and make a step.

### 3. Key and gate, room by room
Verb: move, pick up, drop, use.
Obstacle: locked doors, puzzles, room hazards.
Resource: keys, items, health.
Win: collect all pieces and reach the final room.
Lose: health gone, or trapped with no key.
Ramp: more rooms, gated items, room scoped effects.
Best for: puzzle adventures, isometric rooms.

### 4. Score chase and survival
Verb: move, shoot, dodge.
Obstacle: waves, timer, spawning enemies.
Resource: time, health, ammo.
Win: survive the time, or beat the score.
Lose: timer ends, or health gone.
Ramp: faster waves, more spawn points.
Best for: arcade, arena, endless.

### 5. Grid and turn puzzle
Verb: move a piece, match, swap, push.
Obstacle: limited moves, blocked tiles, wrong match.
Resource: moves, time.
Win: clear the board or reach the target pattern.
Lose: moves run out, board fills.
Ramp: bigger board, new tile types, fewer moves.
Best for: puzzles, board games, Sokoban style.

### 6. Overworld plus interior
Verb: explore overhead, then run and jump inside.
Obstacle: overworld enemies, interior hazards, gated areas.
Resource: party health, items.
Win: complete each mission objective in order.
Lose: whole party captured or defeated.
Ramp: new vehicles, new gated items, harder interiors.
Best for: adventure games with a city or map.

### 7. Hub tournament
Verb: one clear verb per event, for example race, jump, joust.
Obstacle: clock, opponents, course.
Resource: score, lives per event.
Win: highest total score across events.
Lose: fail enough events to drop out.
Ramp: harder courses, head to head interference.
Best for: sports, mini game collections.

## How to use this with the NES spec

1. Fill the Mad Lib first. That is the game.
2. Pick one template above as the base.
3. Then fill SPEC-TEMPLATE.md with exact numbers: speed in
   pixels per frame, hearts or lives, spawn rules, ramp numbers.
4. Anything not in the Mad Lib is a detail, not a design.
   Palette, tiles, and sounds come last.
