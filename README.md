# Cryptid Cam

![Cryptid Cam](images/banner.png)

A cryptid photo safari in three cases. Agent Sculder of the FBI needs proof, and you're the photographer.
Track Bigfoot and a UFO through the pine woods, Nessie and Mothman at a misty lake, and the alien hiding
round its smoking saucer at a desert crash site. Every case you get fewer photos. Make them count.

By **Jay Chugstein** (jaychugstein) · MIT License · Made for the **Arduboy FX and FX-C** (it uses the FX flash chip).

## Get it

- **In your browser:** [play it now](https://jaychugstein.github.io/Cryptid-Cam/) (works on phones too)
- **On your Arduboy, the easy way:** [open this page and click once](https://jaychugstein.github.io/Arduboy-Collection/). It puts all 15 of my games on an FX or FX-C, this one included, and replaces what's on there now
- **Just this game, on an Arduboy FX-C** (USB-C socket): [download CryptidCam-FX-C.arduboy](https://github.com/jaychugstein/Cryptid-Cam/raw/main/release/CryptidCam-FX-C.arduboy)
- **Just this game, on an Arduboy FX** (micro USB socket): get CryptidCam.arduboy from [Releases](https://github.com/jaychugstein/Cryptid-Cam/releases/latest)
- To put a download on, open the [Arduboy Web Flasher](https://bateske.github.io/ArduboyWebFlasher/) in Chrome or Edge and pick the file
- **On your POOM:** [install it from this page](https://jaychugstein.github.io/POOM-Apps/#arduboy)
- **All 15 of my games together:** [The Jay Chugstein Collection](https://github.com/jaychugstein/Arduboy-Collection)

![](images/screenshot1.png) ![](images/screenshot2.png)
![](images/screenshot3.png) ![](images/screenshot4.png)
![](images/screenshot5.png) ![](images/screenshot6.png)
![](images/screenshot7.png) ![](images/screenshot8.png)

## Controls

B (the outer button) is the main button.

| Button | What it does |
|---|---|
| Arrows | Move the viewfinder. Push it against the left or right edge to look round |
| B | Take a photo · start · next screen · show a whole speech bubble |
| A (title screen) | Sound on or off (remembered) |

## The three cases

| Case | Place | Find | Photos |
|---|---|---|---|
| 1 | Pine Woods | Bigfoot and a UFO | 3 |
| 2 | Misty Lake | Nessie and Mothman | 2 |
| 3 | Crash Site | The alien | 1 |

- Agent Sculder briefs you before each case (and explains where the rest of the film went).
- To **crack a case**, get at least **50%** of every cryptid in it into a photo. Miss one and the case is
  closed, and so is your career.
- Each cryptid has its own habits. Bigfoot slips between the pines, the UFO drifts between the clouds,
  Nessie surfaces and swims along the lake, Mothman swoops low, perches on treetops or hides in the clouds
  (watch for his eyes), and the alien ducks between the wreck, the smoke and the boulders.
- Stare at one too long and it gets spooked and hides. **Hold the camera perfectly still** and they get
  braver: they come out sooner and spook more slowly.
- **Sculder is hiding in every case too.** Now and then he pops up out of a hole in the ground. Catch him
  more than halfway up, all inside the frame, and you get **+1 PHOTO**.
- After each case, every photo is shown back to you, twice the size, and scored. Then the case sheet adds it up.

## Scoring

- Each photo is scored on how much of the cryptid you caught, pixel by pixel. Behind a tree, a cactus,
  a cloud, the smoke or the wreck doesn't count, and nor does anything outside the frame.
  10 points for every 1% (82% is 820). **PEEKING** (under 50%), **GOOD** (50%+), **GREAT** (80%+), **PERFECT!** (97%+).
- Two cryptids at 50%+ in one photo: **DOUBLE!** points. A bird: **+300**. A shooting star: **+500**.
- A photo of nothing is worth nothing, and gets an insult.
- Each case: **+1000** for cracking it, and a speed bonus for cracking it in under 1 / 2 / 3 minutes:
  **+600 / +300 / +100**.
- Find Sculder in **all 3 cases**: **+1500**.
- At the end, the Case File lists each case, your total and your rank, from **LENS CAP ON** up to
  **LEGEND OF THE WOODS**. Your best score is saved.

## Install

Load `release/CryptidCam.arduboy` (FX) or `release/CryptidCam-FX-C.arduboy` (FX-C) with any FX-aware uploader or cart builder (for example the Arduboy Cart
Builder, the Arduboy Web Flasher or the Arduboy-Python-Utilities). Or use the separate files, which are for the FX:
`release/CryptidCam.hex`, `release/CryptidCam-fxdata.bin` (the FX data) and `release/CryptidCam-fxsave.bin`
(the save area, for your best score).

## Building from source

The sketch is in `CryptidCam/` and needs the **Arduboy2**, **ArduboyFX** and **ArduboyTones** libraries.

* **Arduino IDE:** open `CryptidCam/CryptidCam.ino`, pick an Arduboy FX board, compile, then upload
  `CryptidCam/fxdata/fxdata.bin` as the FX development data.
* **Command line:** `./build.sh` (set the library paths at the top) → `build/CryptidCam.hex`.

All the art and everything Sculder says is made by Python scripts in `art/` (needs numpy, scipy and Pillow):

```
cd art
python3 make_art.py      # every sprite, the title, the scenery, Agent Sculder and his speech -> CryptidCam/fxdata/, fxdata.h and art.h
```

`agent.py` draws Agent Sculder, `cactus.py` the desert cactus, and `speech.py` holds every speech bubble.

## Browser version

`docs/` is a small web page that runs the real game files in the
[Ardens](https://github.com/tiberiusbrown/Ardens) emulator (MIT, by Peter Brown). It's served by GitHub
Pages from the `docs` folder.

## Credits

Made by Jay Chugstein (jaychugstein). I didn't make the parts below. These people did, and I'm grateful to every one of them.

| What | Who | Licence |
| --- | --- | --- |
| [Arduboy2](https://github.com/MLXXXp/Arduboy2) | Scott Allen, from the [Arduboy library](https://github.com/Arduboy/Arduboy) by Kevin Bates and others | BSD-3-Clause |
| [ArduboyFX](https://github.com/MrBlinky/ArduboyFX) | Mr.Blinky | CC0 |
| [ArduboyTones](https://github.com/MLXXXp/ArduboyTones) | Scott Allen | MIT |
| [Arduino AVR core](https://github.com/arduino/ArduinoCore-avr) | Arduino and its contributors | LGPL-2.1 |
| [Ardens](https://github.com/tiberiusbrown/Ardens), the emulator that runs the browser version | Peter Brown | [MIT](docs/ARDENS_LICENSE.txt) |

The [Arduboy](https://www.arduboy.com) was created by Kevin Bates. This is a fan-made game. It isn't made, approved or supported by Arduboy.

## License

MIT. See [LICENSE](LICENSE).
