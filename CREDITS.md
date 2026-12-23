# Credits

**Lucky Little Lottery** by Jay Chugstein.

This project stands on other people's work:

- **NerdMiner v2** by BitMaker-hub, https://github.com/BitMaker-hub/NerdMiner_v2 (MIT License, Copyright (c) 2023 Bitmaker). The best known tiny Bitcoin miner. We studied how it talks to pools and how it uses the chip's hashing hardware. Its idea of running a software miner next to the hardware one is what 1.0.2 does in the circuit's waits.
- **HAN Miner** (HAN SOLO Miner) by Valerio Vaccaro, https://github.com/valerio-vaccaro/HAN (Copyright (c) 2022 Valerio Vaccaro), the project NerdMiner grew from.
- **Blockstream Jade**, https://github.com/Blockstream/Jade, whose hashing code NerdMiner built on.
- **pool.nerdminers.org**, looked after by golden-guy, a free pool for tiny miners.
- **The pools in the Pool menu**, which let tiny miners like this one take part for free: **NMMiner Solo** and **NMMiner AU** (solobtc.nmminer.com), **NerdMiner.io** (pool.nerdminer.io) and **FindMyBlock** (findmyblock.xyz, run by Pixel). None of their code is in the app.
- **nerdminer-axehub** by dwespl, https://github.com/dwespl/nerdminer-axehub (MIT License), **SparkMiner** by SneezeGUI, https://github.com/SneezeGUI/SparkMiner (GPL-3.0), and **ESPressMiner32** by brenner23, https://github.com/brenner23/ESPressMiner32. We learned from their speed ideas. No SparkMiner code is used, because its licence would then cover this whole app.
- **Jersey 10** lettering by The Soft Type Project Authors, https://github.com/scfried/soft-type-jersey, and **Tiny5** by The Tiny5 Project Authors, https://github.com/Gissio/font_tiny5. Both SIL Open Font License 1.1. In Tiny5, the letters w and W and the % sign were redrawn for this app in 1.0.3 so they read clearly on the POOM's small screen.
- **NMMiner** by NMminer1024, https://github.com/NMminer1024/NMMiner. Its published ESP32-C5 speed, 150 KH/s, is our target, and showed that the POOM's chip could go faster. Its notes that a slower screen refresh speeds up hashing helped shape 1.0.3. Its source code is not public and none of it is used here.

- **THE POOM firmware**, https://github.com/The-POOM/the_poom (MIT License, Copyright (c) 2026 THE POOM). The pin map (including the SD card's, for the 1.0.3 backup), screen setup, saved Wi-Fi location, the jaychugstein/saves folder for saves on the SD card, and the Left + A + B exit watcher's memory area come from it.
- **cJSON** by Dave Gamble and cJSON contributors, https://github.com/DaveGamble/cJSON (MIT License), included as main/cJSON.c and main/cJSON.h with its notice at the top of each file.
- **Public Pool** by Benjamin Wilson, https://github.com/benjamin-wilson/public-pool. The tests check this app's block headers and shares against the rules in its source. None of its code is in the app.
- **ESP-IDF** by Espressif, https://github.com/espressif/esp-idf (Apache License 2.0), the framework the app is built with. Its ESP32-C5 clock settings showed why the hashing circuit is slow to talk to on this chip, which led to the 1.0.2 speed-up.

Neither the POOM app nor the browser preview contains miner code from NerdMiner, HAN, Jade or the other miner projects above: the hashing, pool and address code was written fresh. The NerdMiner notice is kept below as thanks for what we learned from it.

```
MIT License

Copyright (c) 2023 Bitmaker

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

Previous work:
HAN Miner - Copyright (c) 2022 Valerio Vaccaro
```


## Fonts

```
Copyright 2023 The Soft Type Project Authors (https://github.com/scfried/soft-type-jersey)

This Font Software is licensed under the SIL Open Font License, Version 1.1.
This license is copied below, and is also available with a FAQ at:
http://scripts.sil.org/OFL


-----------------------------------------------------------
SIL OPEN FONT LICENSE Version 1.1 - 26 February 2007
-----------------------------------------------------------

PREAMBLE
The goals of the Open Font License (OFL) are to stimulate worldwide
development of collaborative font projects, to support the font creation
efforts of academic and linguistic communities, and to provide a free and
open framework in which fonts may be shared and improved in partnership
with others.

The OFL allows the licensed fonts to be used, studied, modified and
redistributed freely as long as they are not sold by themselves. The
fonts, including any derivative works, can be bundled, embedded,
redistributed and/or sold with any software provided that any reserved
names are not used by derivative works. The fonts and derivatives,
however, cannot be released under any other type of license. The
requirement for fonts to remain under this license does not apply
to any document created using the fonts or their derivatives.

DEFINITIONS
"Font Software" refers to the set of files released by the Copyright
Holder(s) under this license and clearly marked as such. This may
include source files, build scripts and documentation.

"Reserved Font Name" refers to any names specified as such after the
copyright statement(s).

"Original Version" refers to the collection of Font Software components as
distributed by the Copyright Holder(s).

"Modified Version" refers to any derivative made by adding to, deleting,
or substituting -- in part or in whole -- any of the components of the
Original Version, by changing formats or by porting the Font Software to a
new environment.

"Author" refers to any designer, engineer, programmer, technical
writer or other person who contributed to the Font Software.

PERMISSION & CONDITIONS
Permission is hereby granted, free of charge, to any person obtaining
a copy of the Font Software, to use, study, copy, merge, embed, modify,
redistribute, and sell modified and unmodified copies of the Font
Software, subject to the following conditions:

1) Neither the Font Software nor any of its individual components,
in Original or Modified Versions, may be sold by itself.

2) Original or Modified Versions of the Font Software may be bundled,
redistributed and/or sold with any software, provided that each copy
contains the above copyright notice and this license. These can be
included either as stand-alone text files, human-readable headers or
in the appropriate machine-readable metadata fields within text or
binary files as long as those fields can be easily viewed by the user.

3) No Modified Version of the Font Software may use the Reserved Font
Name(s) unless explicit written permission is granted by the corresponding
Copyright Holder. This restriction only applies to the primary font name as
presented to the users.

4) The name(s) of the Copyright Holder(s) or the Author(s) of the Font
Software shall not be used to promote, endorse or advertise any
Modified Version, except to acknowledge the contribution(s) of the
Copyright Holder(s) and the Author(s) or with their explicit written
permission.

5) The Font Software, modified or unmodified, in part or in whole,
must be distributed entirely under this license, and must not be
distributed under any other license. The requirement for fonts to
remain under this license does not apply to any document created
using the Font Software.

TERMINATION
This license becomes null and void if any of the above conditions are
not met.

DISCLAIMER
THE FONT SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO ANY WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT
OF COPYRIGHT, PATENT, TRADEMARK, OR OTHER RIGHT. IN NO EVENT SHALL THE
COPYRIGHT HOLDER BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,
INCLUDING ANY GENERAL, SPECIAL, INDIRECT, INCIDENTAL, OR CONSEQUENTIAL
DAMAGES, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF THE USE OR INABILITY TO USE THE FONT SOFTWARE OR FROM
OTHER DEALINGS IN THE FONT SOFTWARE.

```

Tiny5: Copyright 2026 The Tiny5 Project Authors (https://github.com/Gissio/font_tiny5), under the same licence text.
