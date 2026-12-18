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
for v in yolo26n-sem yolo26s-sem yolo26m-sem yolo26l-sem yolo26x-sem; do
  "./$BIN/yolo26_sem" -i ../../test_data/inference_512x1024.jpg -m "$M/$v-$CHIP/$v.meta" --layout whd -o "../../test_data/${v}${SUFFIX}_inferresult.jpg"
done
