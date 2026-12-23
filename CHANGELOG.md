# Changelog

## 1.0.4 (December 2026)

- SHARES now counts only the shares the pool accepts. Before, it counted every share found, even one that was turned down or lost on the way. The share lights wait for the pool's yes too.
- The Pool page has a new line, Rejected: how many shares the pool has turned down since the app opened.
- When a backup pool is standing in for yours, the stats screen says "on backup" and the Pool page says "Backup pool".
- Fixed: once on a backup, the app could stay there until the backup dropped out. Now it tries your own pool again every 10 minutes.
- Shares found just before the connection drops are no longer sent to the next pool, which could only reject them.
- The small number 9 is easier to tell from a 3.
- The hashing code, heat guard, freeze checks and power-dip protection are unchanged. No overclocking and no voltage changes.

## 1.0.3 (December 2026)

- Faster hashing code. The software guesser is laid out by hand for the POOM's chip, with everything that's the same for every guess worked out ahead of time: about 57 steps a round, down from 94.
- Two new ways of hashing. The speed test tries them all, fits the software guesser into the circuit's waits one step at a time, and keeps the fastest way that gives the right answers.
- The screen is only redrawn when something on it changes. It looks exactly the same as before, but it's drawn about a tenth as often, so more of the chip goes to guessing.
- A new Speed page, after Pool: the way of hashing that was picked, the startup speed, how long one hashing step takes, and how much of the chip the screen and lights use.
- SD card backup: your setup and records are copied to jaychugstein/saves on the SD card. If the POOM's memory is wiped, the app picks up where you left off.
- Settings show a line under each choice saying what it does. The Pool page's row is now called Name.
- The small letters w and W and the % sign are easier to read.
- If the hashing circuit ever stops answering, the app steps back to software at once, without waiting for the freeze check to restart the POOM.
- The heat guard, freeze checks and power-dip protection are unchanged. No overclocking and no voltage changes.

## 1.0.2 (December 2026)

- Faster: about 143 KH/s on a real POOM, up from 130.
- While the hashing circuit works on one guess, the app already writes in the next one, and the chip makes extra guesses of its own in software instead of waiting.
- The speed test now tries each way of hashing when the app opens, checks it against plain software, and keeps the fastest one that gives the right answers. The slowest it can pick is 1.0.1's way.
- Every guess that could count is worked out again in software before it's used, and two guesses in every batch are spot-checked. Three wrong answers, or a circuit that stays busy, and it steps back to a plainer way.
- The heat guard, freeze checks and power-dip protection are unchanged. No overclocking and no voltage changes.

## 1.0.1 (December 2026)

- The pool list marks FindMyBlock as Jay's pick, with one line about each pool.
- Once you're set up, the title's scratch ticket reveals GOOD LUCK! instead of PRESS A TO PLAY, since it starts mining by itself.
- The SD card helper on the install page no longer flashes the Arduboy logo.

## 1.0 (December 2026)

The first release.

- Solo Bitcoin mining on the POOM: about 130 KH/s on the chip's own hashing circuit, checked against software every time it opens.
- Four solo pools built in: FindMyBlock, NMMiner Solo, NMMiner AU and NerdMiner.io, or type your own. It moves on to the next if one stops answering.
- Addresses starting with bc1q, bc1p, 1 or 3. A typo is caught, and the app tells you which letter looks wrong.
- Uses the Wi-Fi already saved on your POOM.
- A scratch-ticket title with its own sounds, and lights that follow the POOM's layout.
- Stats, Odds and Pool screens, with every number kept short enough to fit its box.
- Heat guard, a cap on the lights, careful saving, and Left + A + B to leave from anywhere.
- The screen dims after a minute and switches off after ten, so nothing burns into it.
