# Paper Mario: The Thousand-Year Door for the PS Vita

A native port, in its first steps, of the GameCube game to the PS Vita. It builds
[Paper Cut](https://github.com/LLCOOLT/paper-cut), the PC port of the game's
[decompilation](https://github.com/LLCOOLT/ttyd). There is no emulator.

> **Early.** The game runs, is drawn and saves on a console, too slowly in the busier rooms; sound, widescreen and
> a much faster way to draw the rooms are being tested.
> **No game data is included**: it reads your own disc.

| | |
| --- | --- |
| The game's code on the Vita | runs on a console at 60 frames a second (nothing drawn) |
| Disc image | European (`G8MP01`), as `.ciso`, `.iso` or `.gcm`. The other two build, untested |
| Picture | the GXM renderer of [tww-vita](https://github.com/JackRuss9/tww-vita) |
| Saves | the game's own memory card |
| Sound | music and effects |
| Settings | D-pad right + Square in the game (`ux0:data/ttyd/settings.txt`) |
| Cheats | D-pad left + Circle in the game (`ux0:data/ttyd/cheats.txt`) |

## Building

Linux or WSL with [VitaSDK](https://vitasdk.org), `clang` 18 or later, `llvm`, `cmake` 3.25+, `ninja`, `git` and `python3`:

```sh
export VITASDK=/usr/local/vitasdk
scripts/setup.sh        # once: downloads and patches Paper Cut into work/
scripts/build.sh eur    # work/build-eur/ttyd-vita.vpk
```

`scripts/build.sh` still makes the program without the picture; how the renderer is added by hand is in
[NOTES.md](NOTES.md). That build needs `libshacccg.suprx` in `ur0:data/`.

Copy your disc image to `ux0:data/ttyd/`, with any name. The log is `ux0:data/ttyd/ttyd.log`.

What is known so far is in [NOTES.md](NOTES.md) (in Spanish).

## Licence

MIT, as Paper Cut ([LICENSE](LICENSE)). An unofficial fan project, not affiliated with Nintendo or Intelligent Systems.
