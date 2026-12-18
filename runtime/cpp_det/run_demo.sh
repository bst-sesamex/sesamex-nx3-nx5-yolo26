#!/bin/sh
# Runs the packages of one chip on test_data/bus.jpg. All packages use the WHD (compact 3-channel) input.
# yolo26l-det / yolo26x-det are 2-part splits: -m <part1.meta> --m2 <part2.meta>.
# Usage: sh run_demo.sh [a1000|c1200]   (default: a1000)
set -e
cd "$(dirname "$0")"
CHIP=$(echo "${1:-a1000}" | tr '[:upper:]' '[:lower:]')
case "$CHIP" in
  a1000|c1200) ;;
  *) echo "usage: sh run_demo.sh [a1000|c1200]" >&2; exit 1 ;;
esac
if [ -n "${BSNN_ROOT:-}" ]; then
  export LD_LIBRARY_PATH="$BSNN_ROOT/lib:$LD_LIBRARY_PATH"
fi
M=../../model/$CHIP
BIN=build-$CHIP
for v in yolo26m-det yolo26s-det yolo26n-det; do
  "./$BIN/yolo26m_det" -i ../../test_data/bus.jpg -m "$M/$v-$CHIP/$v.meta" --layout whd -o "../../test_data/out_$v-$CHIP.jpg"
done
for v in yolo26l-det yolo26x-det; do
  [ -f "$M/$v-part1-$CHIP/$v-part1.meta" ] || continue
  "./$BIN/yolo26m_det" -i ../../test_data/bus.jpg -m "$M/$v-part1-$CHIP/$v-part1.meta" \
    --m2 "$M/$v-part2-$CHIP/$v-part2.meta" --layout whd -p 1 -o "../../test_data/out_$v-$CHIP.jpg"
done
