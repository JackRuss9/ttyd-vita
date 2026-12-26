#!/usr/bin/env bash
# Builds the VPK: scripts/build.sh [eur|usa|jpn]. No game data is needed.
set -euo pipefail
source "$(dirname "$0")/config.sh"
case ${1:-eur} in
  eur) id=G8MP01 ;; usa) id=G8ME01 ;; jpn) id=G8MJ01 ;;
  *) echo "Usage: scripts/build.sh [eur|usa|jpn]" >&2; exit 1 ;;
esac
B=$WORK/build-${1:-eur}
cmake -S "$SRC" -B "$B" -G Ninja --toolchain "$ROOT/vita/cmake/vita-clang.cmake" -DCMAKE_BUILD_TYPE=Release \
  -DTTYD_VERSION=$id -DTTYD_VITA_DIR="$ROOT/vita" -DTTYD_BACKEND=headless -DTTYD_HEADLESS_LTO=OFF \
  -DTTYD_NO_DISC_ASSETS=ON -DTTYD_DIRECT=OFF -DTTYD_HEADLESS_ONLINE_WS=OFF -DPAPERCUT_ALLOW_DEP_DOWNLOAD=ON > "$B.log"
cmake --build "$B" --target vpk -j "$JOBS"
echo "== $B/ttyd-vita.vpk"
