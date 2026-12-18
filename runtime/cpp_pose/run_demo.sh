#!/bin/sh
# Runs yolo26-pose variants on test_data/bus.jpg using WHD (compact 3-channel) input.
# Usage: sh run_demo.sh [a1000|c1200]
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
for v in yolo26n-pose yolo26s-pose yolo26m-pose; do
  "./$BIN/yolo26_pose" -i ../../test_data/bus.jpg -m "$M/$v-$CHIP/$v.meta" --layout whd -o "../../test_data/${v}${SUFFIX}_inferresult.jpg"
done
