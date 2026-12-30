# Paper Mario: The Thousand-Year Door for the PS Vita

A native port of the GameCube game to the PS Vita. It builds
[Paper Cut](https://github.com/LLCOOLT/paper-cut), the PC port of the game's
[decompilation](https://github.com/LLCOOLT/ttyd), for the console's own processor and graphics chip. There is no emulator.

**No game data is included**: it reads your own disc.

## State

In testing, by one player so far: the prologue and Chapter 1's area (Petal Meadows, Petalburg, Hooktail Castle's outside) have
been played on a console, with their battles, menus, cutscenes and saves. Later chapters are untested on a console.

| | |
| --- | --- |
| Speed | 60 frames a second most of the time so far, at the screen's full 960x544. Rogueport's main square is the heaviest room measured and can go below; so can some transitions |
| Picture | 16:9 or 4:3, by the GXM renderer of [tww-vita](https://github.com/JackRuss9/tww-vita) |
| Sound | music and effects |
| Saves | the game's own memory card, and an optional autosave |
| Disc | European (`G8MP01`), as `.ciso`, `.iso` or `.gcm`. The American and Japanese versions are not supported yet |

Known issues: the first time something is drawn its shader may be compiled, which can stop the picture for a moment.

## Playing

1. Install the VPK. The console needs `libshacccg.suprx` in `ur0:data/`.
2. Copy your disc image to `ux0:data/ttyd/`, with any name.

| Buttons, during the game | |
| --- | --- |
| D-pad right + Square | Settings: autosave, frame skip, volumes, 4:3 or 16:9, text speed, frames a second on screen, and the advanced ones |
| D-pad left + Circle | Cheats: automatic action commands, guards and Stylish moves, Bingo, experience, coins, HP, FP and Star Power, and others. All off at first |

They are kept in `settings.txt` and `cheats.txt` in the same folder. The log, for reporting a problem, is `ttyd.log` there.

## Building

Linux or WSL with [VitaSDK](https://vitasdk.org), `clang` 18 or later, `llvm`, `cmake` 3.25+, `ninja`, `git` and `python3`:

```sh
export VITASDK=/usr/local/vitasdk
scripts/setup.sh        # once: downloads and patches Paper Cut into work/
scripts/build.sh eur    # work/build-eur/ttyd-vita.vpk
```

`scripts/build.sh` alone still makes the program without the picture; how the renderer is added by hand is in
[NOTES.md](NOTES.md) (in Spanish), with what each test version changed and why.

## Licence

MIT, as Paper Cut ([LICENSE](LICENSE)). An unofficial fan project, not affiliated with Nintendo or Intelligent Systems.
