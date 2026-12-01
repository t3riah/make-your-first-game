#!/bin/bash
# Boot 11: full user config with gl off (SDL2 fallback renderer, no GL vsync dialog), dummy audio
ROM="$HOME/workspace/game-design-system/repo/08-genesis/starter/out/rom.bin"
LOG="$PWD/blastem11.log"
cd "$PWD"
SDL_AUDIODRIVER=dummy /usr/games/blastem -g "$ROM" >"$LOG" 2>&1 &
BLAST_PID=$!
echo "blastem pid $BLAST_PID display $DISPLAY"
sleep 6
xdotool search --name "BlastEm" getwindowgeometry %@ 2>&1
MAIN=$(xdotool search --name "BlastEm" 2>/dev/null | head -1)
echo "MAIN=$MAIN"
BEFORE=$(ls /home/hatch/blastem_*.png 2>/dev/null | wc -l)
xdotool windowfocus $MAIN; sleep 1
xdotool key p; sleep 1
echo "shots after p: $(ls /home/hatch/blastem_*.png 2>/dev/null | wc -l) (before $BEFORE)"
scrot shot11-title.png 2>&1
# START held 1s
xdotool keydown Return; sleep 1; xdotool keyup Return; sleep 2
scrot shot11-play.png 2>&1
# Run right ~2s
xdotool keydown Right; sleep 2; xdotool keyup Right; sleep 1
scrot shot11-run.png 2>&1
# Jump while running right
xdotool keydown Right; sleep 0.3; xdotool keydown a; sleep 0.5; xdotool keyup a; sleep 0.5; xdotool keyup Right; sleep 1
scrot shot11-jump.png 2>&1
ps -p $BLAST_PID -o pid,etime,%cpu,comm 2>&1
kill $BLAST_PID 2>&1
echo DONE
