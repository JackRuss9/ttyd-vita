# The sources this port is made from.
PAPERCUT_URL=https://github.com/LLCOOLT/paper-cut
PAPERCUT_COMMIT=54e435273d2869407240c7a021265a0f0490f4c8
ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
WORK=${WORK:-$ROOT/work}
SRC=$WORK/paper-cut
: "${VITASDK:?Set VITASDK to the VitaSDK installation}"
export VITASDK
JOBS=${JOBS:-$(nproc)}
