#!/usr/bin/env bash
# Writes patches/paper-cut.patch again from the changes in work/paper-cut.
set -euo pipefail
source "$(dirname "$0")/config.sh"
git -C "$SRC" diff --ignore-submodules=all --binary "$PAPERCUT_COMMIT" > "$ROOT/patches/paper-cut.patch"
