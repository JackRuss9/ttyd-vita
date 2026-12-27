# Paper Mario: The Thousand-Year Door for the PS Vita

A native port, in its first steps, of the GameCube game to the PS Vita. It builds
[Paper Cut](https://github.com/LLCOOLT/paper-cut), the PC port of the game's
[decompilation](https://github.com/LLCOOLT/ttyd). There is no emulator.

> **Not playable yet.** The game runs at full speed on a console without a picture; the build that draws it is
> being tested. There is no sound and nothing is saved.
> **No game data is included**: it reads your own disc.

| | |
| --- | --- |
| The game's code on the Vita | runs on a console at 60 frames a second (nothing drawn) |
| Disc image | European (`G8MP01`), as `.ciso`, `.iso` or `.gcm`. The other two build, untested |
| Picture | the GXM renderer of [tww-vita](https://github.com/JackRuss9/tww-vita): right on a PC, not seen on a console yet |
| Sound, saves, settings | later |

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
