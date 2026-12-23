# Lucky Little Lottery

<p align="center">
  <img src="pictures/header.png" alt="Lucky Little Lottery's title screen: a scratch ticket">
</p>

<p align="center">
  <a href="https://jaychugstein.github.io/POOM-Apps/#LuckyLittleLottery"><img src="https://jaychugstein.github.io/POOM-Apps/images/install.png" alt="Install on your POOM" width="200"></a>
</p>

**Your POOM buys a lottery ticket about 143,000 times a second. Every one is a real shot at a real Bitcoin block. The odds are terrible, and that's the fun.**

Lucky Little Lottery is a solo Bitcoin miner for the [POOM](https://github.com/The-POOM/the_poom) handheld. Leave it open and it guesses for as long as you like. If one guess ever wins, the whole block reward, 3.125 BTC plus fees, goes straight to your own Bitcoin address. Nobody shares it with you, and nobody takes a cut.

<p align="center">
  <img src="pictures/title.gif" alt="The title: letters drop onto a scratch ticket, the silver panel is scratched off, and the POOM's lights follow along">
</p>

**Version 1.0.4** · [What you see](#what-you-see) · [The odds](#the-odds) · [Setting it up](#setting-it-up) · [The pools](#the-pools) · [Speed and safety](#speed-and-safety) · [Put it on your POOM](#put-it-on-your-poom)

## What you see

<p align="center">
  <img src="pictures/screens.png" alt="The Stats, Odds and Pool screens">
</p>

Press **Left** and **Right** to flip between four screens.

- **Stats:** how fast it's guessing, in KH/s (thousands of guesses a second), and whether it's mining. Below that are your **best** guess so far, how many **shares** the pool has accepted, and how long it's been running. Your best is shown as odds: "1 in 335M" means that guess was as lucky as one in 335 million.
- **Odds:** how hard Bitcoin is right now, your odds of winning today, and how long you'd wait on average. It's usually billions of years. That's the joke, and also the point.
- **Pool:** which pool you're on, how hard a share is there, when the pool last accepted one, how many it has rejected since you opened the app, and your Wi-Fi signal.
- **Speed:** which way of hashing the speed test picked, how fast it was at startup, how long one hashing step takes, and how much of the chip the screen and lights use.

The numbers are live. Difficulty comes from the pool, and your speed is measured as it runs. The screen is only redrawn when something on it changes, so it looks just as smooth while more of the chip goes to guessing.

### The lights

- **Mining:** all nine lights breathe slowly in soft green.
- **A share:** about a second of party lights.
- **A new best:** four seconds of party lights and a chime.
- **Too hot:** they pulse red while it cools down.
- **A block:** they flash gold, and the screen says BLOCK FOUND. Good luck.

You can set them to on, party only or off, with three brightness levels, in **Settings**. Each setting has a line under it saying what it does.

### Easy on the screen

The POOM's screen is an OLED. Like any OLED, a picture left on it for days can burn in and leave a faint shadow for good. A miner is exactly the kind of thing you leave running, so by default the screen **dims after a minute** and **switches off after ten**. The lights keep breathing green, so you can still see it's mining. Press any button and the screen comes back. A found block wakes it by itself. If you'd rather keep it lit, set **Screen** to **Always on** in Settings.

<p align="center">
  <img src="pictures/speed.jpg" alt="Lucky Little Lottery mining on a real POOM: 146 KH/s, 293 shares, 23 °C" width="520">
</p>

<p align="center"><i>On a real POOM: mining at 146 KH/s, with its lights going off for a share.</i></p>

## The odds

Here's the honest maths, at the POOM's 146 KH/s and Bitcoin's difficulty in December 2026 (about 135 trillion).

To find a block, one guess has to beat odds of about **1 in 578,000,000,000,000,000,000,000**. Your POOM makes 146,000 of those guesses every second. That works out to:

| | Your POOM's chance of a block |
| --- | --- |
| **Today** | 1 in 46 trillion |
| **This year** | 1 in 126 billion |
| **Average wait** | 126 billion years |

To put that in perspective:

- **The universe is about 13.8 billion years old.** Your average wait is about **nine universes** long. The Sun will burn out long before your turn comes up.
- **A single Lotto 6/49 ticket** (1 in 13,983,816) is about **3.3 million times** more likely to win the jackpot than your POOM is to find a block today.
- In fact, your POOM finding a block today is only about **4 times likelier** than you **winning the 6/49 jackpot two draws in a row**.
- An American is about **83,000 times** more likely to be **struck by lightning** this year than your POOM is to find a block this year.
- Mining for a whole year gives you about the same odds as **flipping a coin and getting heads 37 times in a row**. Mining today is more like 45 heads in a row.
- If someone picked **one person at random out of everyone on Earth**, you'd be about **15 times** more likely to be the one picked than your POOM is to find a block this year.

**Every guess is a fresh ticket.** Nothing builds up, and the POOM is never "due". A guess made in the first second has exactly the same chance as one made after ten years.

**And yet, it happens.** Solo miners do find blocks, using machines millions to billions of times faster than a POOM. FindMyBlock counts 26 solo blocks across all solo pools in the past 12 months. Each one paid a single person the whole reward.

The **Odds** screen works all of this out live, from your real speed and Bitcoin's real difficulty. The numbers change every two weeks or so, when the difficulty changes.

## Setting it up

<p align="center">
  <img src="pictures/setup.png" alt="The setup screens">
</p>

You type everything on the POOM itself. It asks once, then remembers:

1. **Wi-Fi.** If your POOM already has a network saved in its own settings, it uses that and skips this step.
2. **Your Bitcoin address.** Pick the kind that matches your wallet (it starts with **bc1q**, **bc1p**, or **1 or 3**), then type the rest. Only your public receiving address is needed. **Never type your seed words into anything.**
3. **A pool.** See below.

**Typos are caught.** Every Bitcoin address carries its own checksum, so a mistyped one can't slip through. If a letter is off, the app works out which one and tells you: *"Typo in address. Letter 17 looks wrong."* It catches two swapped letters as well. Press **A** and it takes you straight to that letter to fix it.

After that, it opens straight to your stats. Each time, it plays the title (the scratch ticket reveals **GOOD LUCK!**), tunes itself up for about ten seconds and starts guessing.

### Buttons

| Button | What it does |
| --- | --- |
| A | Select |
| B | Back. On the stats screen it asks "Stop mining?" |
| Left and Right | Flip between Stats, Odds, Pool and Speed |
| A on the stats screen | Settings: lights, brightness, sound, screen (sleeps or always on), pool, address, Wi-Fi, start over |
| Hold Left + A + B for 2 seconds | Back to the POOM's menu, from anywhere |

On the Wi-Fi password keyboard, the Shift key switches between lower case, upper case and symbols.

### SD card backup

If there's an SD card in your POOM, the app keeps a copy of your setup and records on it, in the **jaychugstein/saves** folder. If the POOM's own memory is ever wiped, the app picks up where you left off. It never formats the card or touches anything else on it. **Start over** erases the copy too.

## The pools

A **solo pool** does the paperwork of mining for you: it hands out the work and checks the answers. If your POOM finds a block, the whole reward is paid to your own address. Along the way, the pool counts **shares**. They're near-misses that prove your POOM is really working, and they're how you watch your POOM on the pool's website. Look up your Bitcoin address there and you'll find it listed as **POOM-Miner**, with the worker name **poom**.

All four pools take every kind of address the app does.

### [FindMyBlock](https://findmyblock.xyz) · Jay's pick

**Website:** [findmyblock.xyz](https://findmyblock.xyz) · **In the app:** `eu.findmyblock.xyz:3335`

The most interesting of the four. It charges no fee and needs no account, and a block you find is paid in full to your address. What makes it fun is the website: live leaderboards, a hall of miners' records, and the pool's combined chance of finding a block. There's also a chart of the latest Bitcoin blocks, drawn wider the longer each one took to find. It's a good place to watch your little POOM line up against everyone else. In the app's pool list it's marked **Jay's pick**. It's built on the open-source Public Pool.

### [NMMiner Solo](https://solobtc.nmminer.com)

**Website:** [solobtc.nmminer.com](https://solobtc.nmminer.com) · **In the app:** `solobtc.nmminer.com:3333`

Free and open source, built on Public Pool for NMMiner's own tiny ESP32 miners, so it's made for devices like the POOM. It has the easiest shares of the four, so this is where you'll see the most of them. A good pick if you like watching numbers go up.

### [NMMiner AU](https://au.solobtc.nmminer.com)

**Website:** [au.solobtc.nmminer.com](https://au.solobtc.nmminer.com) · **In the app:** `au.solobtc.nmminer.com:3333`

The same NMMiner pool, on a server in Australia. Pick it if you're nearer that side of the world.

### [NerdMiner.io](https://nerdminer.io)

**Website:** [nerdminer.io](https://nerdminer.io) · **In the app:** `pool.nerdminer.io:3333`

A community-run pool that's been going since 2023, kept up by donations rather than run as a business. It has no fee, no account and no sign-up. Its shares are much harder to get than the others', so they come along rarely. It's for people who don't need to see much happening.

### Type your own

Choose **Type my own** and enter any pool as `name:port`. If your pool stops answering, the app moves on to the next one on the list and tries yours again every 10 minutes. While it's on a backup, the stats screen says **on backup** instead of mining, and the Pool page shows which one. Shares found on a backup show up on that pool's website, not on yours.

## Speed and safety

It guesses at about **146 KH/s** on a real POOM, up from 130 in version 1.0.1. A pool's website works out your speed from the shares it gets, so its number jumps around. The one on your POOM is the one to trust. The fastest known miner on this chip, NMMiner, gets up to 150 KH/s on its own hardware.

How it gets there:

- It uses the chip's built-in SHA-256 hashing circuit, writes only the parts of each guess that change, and only reads a whole answer when it could be a share.
- On the POOM's chip, the circuit sits on a slow 40 MHz connection, so most of the time goes to talking to it. Since 1.0.2, while the circuit works on one guess, the app already writes in the next one. And instead of just waiting for the circuit, the chip makes extra guesses of its own in plain software.
- Since 1.0.3, the software guesser's code is laid out by hand for this chip, with everything that's the same for every guess worked out ahead of time, and the speed test fits its work into the circuit's waits one step at a time.
- Each time it opens, a speed test tries every way of hashing, checks each one against plain software, and keeps the fastest one that gives the right answers. If none of the new ways is faster, it uses 1.0.1's way.
- Every guess that could be a share or a new best is worked out again in plain software before it counts, and two guesses in every batch are spot-checked. If the circuit ever disagrees, or stays busy, the app steps back to a plainer way, so a guess is never wrong, only slower.
- The guessing loop runs from the chip's fastest internal memory, and pauses for Wi-Fi and the screen only about twice a second. The screen is redrawn only when something on it changes.
- It never starts Bluetooth, Thread, Zigbee or any part it doesn't need, and runs the chip at its full rated 240 MHz with power saving off.

What keeps your POOM safe:

- **No overclocking and no voltage changes.** Nothing is pushed past what the chip is rated for. The 1.0.2 and 1.0.3 speed-ups only change the order and layout of the same steps.
- **Heat guard.** Full speed up to 65 °C, then a little less work for every degree. It stops at 75 °C and starts again below 55 °C. The chip's own hardware alarm at 75 °C backs it up, and if the temperature sensor ever can't be read, it stops mining to be safe.
- Freeze checks and power-dip protection stay on. Since 1.0.3, if the hashing circuit ever stops answering, the app steps back to software at once, without waiting for the freeze check to restart the POOM.
- The lights are capped at a quarter of full power.
- Stats are saved every 10 minutes and when you leave, so the memory chip doesn't wear out.
- **No burn-in.** The screen dims after a minute and switches off after ten, so nothing gets burned into it.

## What it doesn't do

- **It won't make you money.** At 146 KH/s, the average wait for a block is billions of years. It's a lottery ticket that never stops printing, and a fun way to watch Bitcoin work. It's not an investment.
- **It never asks for your seed words or private keys.** It only needs the public address that you'd give someone to pay you.
- **It never sends anything anywhere but your pool.** It talks to the pool you pick and nothing else.

## Put it on your POOM

<p align="center">
  <a href="https://jaychugstein.github.io/POOM-Apps/#LuckyLittleLottery"><img src="https://jaychugstein.github.io/POOM-Apps/images/install.png" alt="Install on your POOM" width="200"></a>
</p>

1. Open **[the install page](https://jaychugstein.github.io/POOM-Apps/#LuckyLittleLottery)** in **Chrome or Edge** on a computer.
2. Switch your POOM off and plug it in, using its right-side port. Hold **A** while you switch it on.
3. Click **Install** under Lucky Little Lottery, and pick **USB JTAG/serial debug unit**.
4. Switch the POOM off and on. Lucky Little Lottery starts.

To open it again later: **THE GAMER**, then **GAME SLOT**, then **PLAY CURRENT GAME**. Your POOM needs firmware 1.0.19 or newer.

**To keep it on your SD card**, click **Put it on my SD card** on the install page instead. It goes in the **JC Collection** folder. Then open **THE GAMER**, **GAME SLOT**, **LOAD NEW BIN**, then **JC Collection**, and pick it.

**Got an SD card reader?** Copy `release/LuckyLittleLottery.bin` onto the card, then open **THE GAMER**, **GAME SLOT**, **LOAD NEW BIN** and pick it.

<details>
<summary>Build it yourself</summary>

You need [ESP-IDF](https://github.com/espressif/esp-idf) 6.1, the version the POOM uses.

```
idf.py set-target esp32c5
idf.py build
```

The app is `build/lucky_little_lottery.bin`. It runs from the POOM's game slot.

</details>

## For tinkerers

| File | What's in it |
| --- | --- |
| `main/app.c` | Every screen, the buttons, the title, the lights, the heat guard and saving |
| `main/miner.c` | The hashing loop, the hardware circuit and the speed test |
| `main/swfast.h` | The software guesser, made by `test/gen/gen_swfast.py` |
| `main/mine.c` | SHA-256, block headers, difficulty and address checks |
| `main/net.c` | Wi-Fi and the pool connection (Stratum) |
| `main/hw.c` | The POOM's screen, buttons, lights, buzzer, temperature sensor and SD card backup |
| `main/gfx.c` | Drawing and lettering |
| `test/t_core.c` | Checks hashing and addresses on a computer |
| `test/pool_ref.js` | Checks block headers against Public Pool's rules |
| `test/host/` | Runs the whole app on a computer: every screen, setup, the SD card backup, a check that the screen looks the same as 1.0.2, and a check that no number ever grows out of its box |
| `test/net/` | Runs the pool connection against pretend pools: accepted and rejected shares, and going to a backup and back |
| `test/turbo/` | Checks every way of hashing, and the software guesser, against plain SHA-256 |

## Licence

MIT. See [LICENSE](LICENSE) and [CREDITS.md](CREDITS.md). Made by Jay Chugstein.

Lucky Little Lottery isn't connected with any lottery, or with the pools above. They're run by other people, and their fees and rules can change. Check a pool's website before you rely on it.

*Somewhere out there is the one guess that wins. It's probably not yours. It might be.*
