#!/usr/bin/env bash
# Downloads Paper Cut at the version this port is made from and applies the patch. Once, or again with --force.
set -euo pipefail
source "$(dirname "$0")/config.sh"
if [[ -d $SRC/.git && "${1:-}" != --force ]]; then
  echo "$SRC is there already (--force: throw its changes away and patch it again)"
  exit 0
fi
mkdir -p "$SRC"
[[ -d $SRC/.git ]] || git init -q "$SRC"
git -C "$SRC" fetch -q --depth 1 "$PAPERCUT_URL" "$PAPERCUT_COMMIT"
git -C "$SRC" checkout -q --force FETCH_HEAD
git -C "$SRC" submodule update -q --init --depth 1 extern/aurora
git -C "$SRC" apply "$ROOT/patches/paper-cut.patch"
echo "Ready: scripts/build.sh"
