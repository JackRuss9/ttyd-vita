First public version of a native PS Vita port of Paper Mario: The Thousand-Year Door (GameCube), built from the decompilation and the [Paper Cut](https://github.com/LLCOOLT/paper-cut) PC port. There is no emulator.

**No game data is included.** You need your own European disc image (`G8MP01`), as `.ciso`, `.iso` or `.gcm`.

**Install**
1. Install the VPK. The console needs `libshacccg.suprx` in `ur0:data/`.
2. Copy the disc image to `ux0:data/ttyd/`, with any name.

**State**
- Played on a console: the prologue and Chapter 1's area. Later chapters are untested.
- 60 frames a second most of the time at the full 960x544, with drops in Rogueport's square and in some transitions.
- 16:9 or 4:3, music and effects, the game's own saves and an optional autosave.
- D-pad right + Square opens the settings; D-pad left + Circle, the cheats.
- American and Japanese discs do not work yet.

If something fails, open an issue with `ux0:data/ttyd/ttyd.log`.

Unofficial fan project, not affiliated with Nintendo or Intelligent Systems.
