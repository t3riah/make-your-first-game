#!/usr/bin/env python3
"""Pip's Leap headless test, run with the nes-py venv:
    ~/workspace/nes-venv/bin/python test_game.py game.nes

Checks, in order: boot (title, level 1, 3 hearts, player at 16,200),
Start starts play, Right 20 frames moves right, A jump leaves the
ground and lands back at y 200, a scripted run into the level 1 spike
costs exactly 1 heart, and a scripted run to the flag advances to
level 2. State is read from RAM, not pixels: the BSS layout in main.s
puts state at $0300, level $0301, hearts $0302, px $0306, py $0307,
on_ground $0308, beetle x $030A. The test asserts those known values
after boot, so a wrong layout fails loudly instead of passing silently.

nes_py button bits: A=1, Start=8, Left=64, Right=128.
Jump feel, gap fairness, and beetle timing still need a desktop
play test in Mesen; this test only proves the mechanics fire."""
import sys
from nes_py import NESEnv

A, START, RIGHT = 1, 8, 128

def run(path):
    env = NESEnv(path)
    env.reset()

    def s():
        r = env.ram
        return {'state': int(r[0x300]), 'level': int(r[0x301]),
                'hearts': int(r[0x302]), 'px': int(r[0x306]),
                'py': int(r[0x307]), 'ground': int(r[0x308]),
                'beetle': int(r[0x30A])}

    def step(n, btn=0):
        for _ in range(n):
            env.step(btn)
        return s()

    # Boot.
    st = step(30)
    print(f"boot: {st}")
    assert st['state'] == 0 and st['level'] == 1 and st['hearts'] == 3, "boot failed"
    assert st['px'] == 16 and st['py'] == 200, "player not at level start"

    # Start starts play.
    st = step(5, START)
    st = step(10)
    print(f"after Start: {st}")
    assert st['state'] == 1, "Start did not start play"

    # Right 20 frames moves right, still on the ground.
    a = st['px']
    st = step(20, RIGHT)
    print(f"right: {a} -> {st['px']}")
    assert st['px'] > a and st['py'] == 200, "Right did not move player"

    # Jump: A leaves the ground, then lands back at y 200.
    st = step(1, A)
    low = st['py']
    for _ in range(3):
        st = step(1)
        low = min(low, st['py'])
    print(f"jump apex py={low} (ground 200)")
    assert low < 200, "jump did not leave the ground"
    for _ in range(40):
        st = step(1)
        if st['py'] == 200 and st['ground'] == 1:
            break
    print(f"landed: {st}")
    assert st['py'] == 200 and st['ground'] == 1, "jump did not land"

    # Spike test: scripted bot, fresh run. Jump the gaps, run into the
    # spike at x 128. Hearts must drop 3 -> 2 with no respawn (px > 60).
    env.reset()
    step(30)
    step(5, START)
    step(10)
    hit = None
    for f in range(400):
        st = s()
        btn = RIGHT
        if st['ground'] == 1 and (54 <= st['px'] <= 68 or 150 <= st['px'] <= 164):
            btn = RIGHT | A
        env.step(btn)
        st = s()
        if st['hearts'] == 2:
            hit = (f, st)
            break
        if st['state'] != 1:
            break
    print(f"spike test: {hit}")
    assert hit is not None, "spike never cost a heart"
    assert hit[1]['px'] > 60, "heart lost to a gap fall, not the spike"

    # Flag test: scripted bot, fresh run. Jump gap 1, jump the spike,
    # jump gap 2, jump the beetle if it is close ahead, reach the flag.
    env.reset()
    step(30)
    step(5, START)
    step(10)
    cleared = None
    for f in range(700):
        st = s()
        btn = RIGHT
        if st['ground'] == 1:
            if 54 <= st['px'] <= 68 or 108 <= st['px'] <= 120 or 150 <= st['px'] <= 164:
                btn = RIGHT | A
            elif st['px'] > 180 and st['beetle'] - st['px'] in range(2, 23):
                btn = RIGHT | A
        env.step(btn)
        st = s()
        if st['level'] == 2:
            cleared = (f, st)
            break
        if st['state'] != 1:
            break
    print(f"flag test: {cleared}")
    assert cleared is not None, "flag did not advance to level 2"
    assert cleared[1]['px'] == 16, "level 2 did not start at x 16"
    env.close()
    print("OK Pip's Leap test passed: boot, Start, Right, jump, spike, flag")
    # v0.1.1: the bot must clear all 3 levels, not just reach level 3.
    assert bot_clear_all(sys.argv[1]), "bot did not clear level 3"


# --- Level 3 fairness bot (v0.1.1) ---
# Layout tables from SPEC.md. A jump lasts 18 frames and travels 36px
# holding Right the whole way, so the bot plans short hops: it holds
# Right for only k air frames after takeoff, landing at px + 2 + 2k.
# It jumps a gap or spike only when the planned landing is on ground
# and no beetle is predicted to be there at landing time; otherwise it
# runs closer, waits for a beetle to move, or tanks a spike when it
# has hearts to spare and the landing after the spike is a gap.
SEGMENTS = {1: [(0, 72), (96, 168), (192, 255)],
            2: [(0, 56), (80, 128), (152, 200), (224, 255)],
            3: [(0, 40), (64, 96), (120, 152), (176, 208), (232, 255)]}
SPIKES = {1: [128], 2: [104, 176], 3: [24, 80, 136]}
BEETLES = {1: [(200, 240, 1)], 2: [(84, 120, 1), (156, 196, 1)],
           3: [(124, 148, 1), (180, 204, 2)]}
AIR_FRAMES = 18


def ground_at(level, px):
    for x0, x1 in SEGMENTS[level]:
        if x0 <= px + 8 and x1 > px:
            return True
    return False


def pred_beetle(bx, bdir, spd, mn, mx, frames=AIR_FRAMES):
    x, d = bx, bdir
    for _ in range(frames):
        if d:
            if x + spd >= mx:
                d = 0
            else:
                x += spd
        else:
            if x <= mn + spd:
                d = 1
            else:
                x -= spd
    return x


def beetle_clear(level, target, st, frames=AIR_FRAMES):
    for i, (mn, mx, spd) in enumerate(BEETLES[level]):
        bx = st['beetle0'] if i == 0 else st['beetle1']
        bd = st['bdir0'] if i == 0 else st['bdir1']
        if abs(pred_beetle(bx, bd, spd, mn, mx, frames) - target) < 10:
            return False
    return True


def bot_clear_all(path):
    env = NESEnv(path)
    env.reset()

    def s():
        r = env.ram
        return {'state': int(r[0x300]), 'level': int(r[0x301]),
                'hearts': int(r[0x302]), 'invuln': int(r[0x303]),
                'px': int(r[0x306]), 'py': int(r[0x307]),
                'ground': int(r[0x308]), 'beetle0': int(r[0x30A]),
                'beetle1': int(r[0x30B]), 'bdir0': int(r[0x30C]),
                'bdir1': int(r[0x30D])}

    def step(n, btn=0):
        for _ in range(n):
            env.step(btn)
        return s()

    step(30)
    step(5, START)
    step(10)
    air_hold = 0
    frames = 0
    log = []
    last_hearts = 3
    while frames < 15000:
        st = s()
        frames += 1
        if st['hearts'] < last_hearts:
            log.append((frames, st['level'], st['hearts'], st['px']))
            last_hearts = st['hearts']
        if st['state'] == 3:
            print(f"bot: WIN, level 3 cleared in {frames} frames, "
                  f"hearts {st['hearts']}, heart-loss log {log}")
            env.close()
            return True
        if st['state'] == 2:
            print(f"bot: GAME OVER in {frames} frames at {st}, log {log}")
            env.close()
            return False
        if st['state'] == 0:
            env.step(START)
            continue
        if st['ground'] == 0:
            if air_hold > 0:
                env.step(RIGHT)
                air_hold -= 1
            else:
                env.step(0)
            continue
        air_hold = 0
        level, px = st['level'], st['px']
        jump = None
        # Current segment: the one whose end is still past px. Note
        # x1 > px, not x1 > px + 8: at px = seg_end - 8 the span check
        # still counts as ground, and using px + 8 here made the bot
        # stop seeing the gap 2px before the edge and walk off it.
        for x0, x1 in SEGMENTS[level]:
            if x1 > px:
                nxt = next((a for a, b in SEGMENTS[level] if a > x1), None)
                if nxt is not None and x1 - px <= 10:
                    jump = (nxt + 4, 'gap')
                break
        if jump is None:
            for sx in SPIKES[level]:
                if 0 < sx - px <= 22:
                    jump = (sx + 10, 'spike')
                    break
        if jump is None:
            for i, (mn, mx, spd) in enumerate(BEETLES[level]):
                bx = st['beetle0'] if i == 0 else st['beetle1']
                if -8 < bx - px <= 24:
                    for target in range(bx + 10, 256, 2):
                        if ground_at(level, target) and \
                                beetle_clear(level, target, st):
                            jump = (target, 'beetle')
                            break
                    if jump:
                        break
        if jump is not None:
            target, kind = jump
            k = (target - px) // 2 - 1
            if ground_at(level, target) and 0 <= k <= 17:
                if beetle_clear(level, target, st):
                    env.step(RIGHT | A)
                    air_hold = k
                    continue
                # A planned gap jump in range but blocked by a beetle
                # at the landing spot: wait for the beetle to move, do
                # NOT run right. Running right here walks off the
                # segment end into the gap, which is worse than
                # waiting: the bot fell at px 154 in level 3 exactly
                # this way before this fix.
                if kind == 'gap':
                    env.step(0)
                    continue
            # k out of range means the target is still too far: run
            # right to get closer. (Waiting here deadlocks: at px 62
            # in level 1, k is 18 and never changes unless px moves.)
        env.step(RIGHT)
    print(f"bot: TIMEOUT in {frames} frames at {s()}, log {log}")
    env.close()
    return False

if __name__ == '__main__':
    run(sys.argv[1])
