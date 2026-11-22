# Cryptid Cam

![Cryptid Cam](images/banner.png)

A cryptid photo safari for the Arduboy. It's night in a wilderness that wraps all the way round: pine woods,
a lake, a crashed flying saucer still smoking, and a sky full of clouds. Bigfoot creeps between the trees,
Nessie surfaces in the lake, an alien sneaks round its wrecked ship and Mothman flits between the clouds.
You have five photos. Make them count.

By **jaychugstein** · MIT License · **Arduboy** (no FX chip needed).

**Play it in your browser:** https://jaychugstein.github.io/Cryptid-Cam/ (works on phones too)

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

## How a round works

- Agent Sculder of the FBI gives you the job: get photos of Bigfoot, Nessie, Mothman and the alien.
- You have **5 photos**. A timer starts when you start looking.
- Each cryptid has its own habits. Bigfoot walks out between the trees and sometimes roars, Nessie comes up
  with a splash and swims along the lake, the alien sneaks out from behind its ship or the boulder and
  waves, and Mothman swoops low or perches on a treetop.
- Stare at one too long and it gets spooked and hides. **Hold the camera perfectly still** for a moment
  and they get braver: they come out sooner and spook more slowly.
- Now and then a bird flaps across the sky, and once in a while there's a shooting star.
- After the 5th photo, each one is shown back to you, twice the size, and scored.

## Scoring

- Each photo is scored on how much of the cryptid you caught, pixel by pixel. Behind a tree, a cloud,
  the ship or under the water doesn't count, and nor does anything outside the frame.
  10 points for every 1% you caught (82% is 820, all of it is 1000).
  **PEEKING** (under 50%), **GOOD** (50%+), **GREAT** (80%+), **PERFECT!** (97%+).
- Two cryptids at 50%+ in one photo: **DOUBLE!** points. A bird: **+300**. A shooting star: **+500**.
- A photo of nothing is worth nothing, and gets an insult.
- End bonuses:
  - **All 4 cryptids** (each at least 30% in some photo): +1500
  - …and each cryptid's best photo above 50% / 75% / 85%: +1000 / +2500 / +5000
  - **Speed**, if you got all 4: under 1 / 2 / 3 / 4 / 5 minutes: +1500 / +1000 / +600 / +300 / +100.
    The clock stops the moment you've got the 4th cryptid.
- With 4 cryptids and 5 photos, the spare photo is a free shot: try for a better photo of your weakest
  cryptid, two in one shot for DOUBLE, a bird or a shooting star. It can't spoil your bonuses.
- At the end, the first page lists all 5 photos: who's in each, how much of them, and its points.
  The second page lists each bonus: its points, or why you missed it.
- Your total earns you a title, from **LENS CAP ON** up to **LEGEND OF THE WOODS**.

## Install

Upload `release/CryptidCam.hex` with any Arduboy uploader (for example the Arduboy Web Flasher or the
Arduboy-Python-Utilities), or load `release/CryptidCam.arduboy`, which also has the title picture for an
FX cart.

## Building from source

The sketch is in `CryptidCam/` and needs the **Arduboy2** and **ArduboyTones** libraries.

* **Arduino IDE:** open `CryptidCam/CryptidCam.ino`, pick the Arduboy board, compile and upload.
* **Command line:** `./build.sh` (set the library paths at the top) → `build/CryptidCam.hex`.

All the art is drawn by Python scripts in `art/` (needs numpy, scipy and Pillow):

```
cd art
python3 make_art.py      # every sprite, the title, the scenery and Agent Sculder -> CryptidCam/art.h
```

`agent.py` draws Agent Sculder's portrait and packs it.

## Browser version

`docs/` is a small web page that runs the real game file in the
[Ardens](https://github.com/tiberiusbrown/Ardens) emulator (MIT, by Peter Brown). It's served by GitHub
Pages from the `docs` folder.

## License

MIT — see [LICENSE](LICENSE). Uses the Arduboy2 (BSD 3-Clause) and ArduboyTones (BSD 3-Clause) libraries.
