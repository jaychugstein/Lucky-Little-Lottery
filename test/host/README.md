# Running the app on a computer

These run the real `main/app.c` with stand-ins for the POOM's hardware.

```
gcc -O1 -w -I. -I../../main -o sim sim.c ../../main/app.c ../../main/gfx.c ../../main/mine.c -lm
./sim        # full setup, every screen saved to shots/
./sim 3      # tries to break it
./sim 5      # the title, frame by frame

head -n $(grep -n "^void app_main(void);" sim.c | cut -d: -f1) sim.c > simstubs.h
gcc -O1 -w -DGFX_LOG -I. -I../../main -o stress stress.c ../../main/gfx.c ../../main/mine.c -lm
./stress     # every screen with huge and tiny numbers: nothing may touch a box edge, the screen edge or other text
```

```
gcc -O1 -w -I. -I../../main -o backup backup.c ../../main/gfx.c ../../main/mine.c -lm
./backup     # the SD card backup: saving, restoring, a missing or damaged card
gcc -O1 -w -I. -I../../main -o viewtest viewtest.c ../../main/gfx.c ../../main/mine.c -lm
./viewtest   # 10 minutes of mining: the screen must look the same as 1.0.2 at every moment
```

The pool connection has its own test in `test/net/`: `./run.sh`
