#!/bin/sh
# Runs all yolo26-obb variants on test_data/boats.jpg using WHD (compact 3-channel) input.
# yolo26l-obb / yolo26x-obb are 2-part splits: -m <part1.meta> --m2 <part2.meta>.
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
for v in yolo26n-obb yolo26s-obb yolo26m-obb; do
  "./$BIN/yolo26_obb" -i ../../test_data/boats.jpg -m "$M/$v-$CHIP/$v.meta" -o "../../test_data/${v}${SUFFIX}_inferresult.jpg"
done
for v in yolo26l-obb yolo26x-obb; do
  "./$BIN/yolo26_obb" -i ../../test_data/boats.jpg -m "$M/$v-part1-$CHIP/$v-part1.meta" \
    --m2 "$M/$v-part2-$CHIP/$v-part2.meta" -o "../../test_data/${v}${SUFFIX}_inferresult.jpg"
done
