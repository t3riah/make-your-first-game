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

if __name__ == '__main__':
    run(sys.argv[1])
