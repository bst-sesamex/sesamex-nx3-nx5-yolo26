#!/bin/sh
set -e
cd "$(dirname "$0")"
CHIP=$(echo "${1:-c1200}" | tr '[:upper:]' '[:lower:]' | sed 's/^-//')
if [ -n "${BSNN_ROOT:-}" ]; then
  export LD_LIBRARY_PATH="$BSNN_ROOT/lib:$LD_LIBRARY_PATH"
fi
M=../../model/$CHIP
BIN=build-$CHIP
SUFFIX=""
[ "$CHIP" = "a1000" ] && SUFFIX="-a1000"
for v in yolo26s-depth yolo26s-depth yolo26m-depth; do
  "./$BIN/yolo26_depth" -i ../../test_data/bus.jpg -m "$M/$v-$CHIP/$v.meta" --layout whd -o "../../test_data/${v}${SUFFIX}_inferresult.jpg"
done
