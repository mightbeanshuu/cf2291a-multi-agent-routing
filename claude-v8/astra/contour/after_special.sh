#!/bin/bash
set -eu
while ! grep -qs '^done ctrSpecial16 ' contour/special16.log; do sleep 8; done
SEED0=2260 SECS=1.85 NJ=3 python3 contour/hold_dense.py ctrHDD 4 ../astra/stack/sub ../astra/contour/dhalf ../astra/contour/fusion > contour/dense-hold.log
tail -2 contour/dense-hold.log | sed 's/^/- ctrHDD 2261–2264 dense and planted copies (B1 dhalf, B2 fusion) /' >> contour/NOTES.md
