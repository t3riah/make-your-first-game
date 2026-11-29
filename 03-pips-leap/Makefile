# neslib-based C game. Build: make. Test: python3 test_movement.py game.nes
# (needs a venv with nes-py and numpy<2; see testing/scripts/run-headless.py)
all: game.nes
game.nes: main.c chr.s tiles.chr nes.cfg lib/crt0.s lib/neslib.h
	ca65 lib/crt0.s -o crt0.o
	cc65 -I lib -Oirs main.c -o main.s
	ca65 main.s -o main.o
	ca65 chr.s -o chr.o
	ld65 -C nes.cfg --mapfile game.map crt0.o main.o chr.o /usr/share/cc65/lib/nes.lib -o game.nes
clean:
	rm -f game.nes game.map *.o main.s
