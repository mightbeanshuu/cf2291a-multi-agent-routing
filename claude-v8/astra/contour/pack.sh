#!/bin/bash
set -eu
key=$1; shift
python3 contour/build.py "${key}dev" "$@"
python3 horizon/compact.py "contour/${key}dev.cpp" "contour/$key.cpp"
wc -c "contour/$key.cpp"
test "$(wc -c < "contour/$key.cpp")" -le 65535
clang++ -O2 -std=c++20 -w "contour/$key.cpp" -o "contour/$key"
