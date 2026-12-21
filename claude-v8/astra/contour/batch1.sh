#!/bin/bash
set -eu
while ! grep -q '^done ctrHalf8 ' contour/half8.log; do sleep 4; done
SEED0=2030 SECS=1.85 NJ=3 python3 contour/hold.py ctrSP 4 ../astra/stack/sub ../astra/contour/sp22 > contour/hold.log
tail -1 contour/hold.log | sed 's/^/- ctrSP 2031–2034 sparse 14 copies sp22 vs sub /' >> contour/NOTES.md
TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25 bash contour/run.sh ctrBalance 2040 3 ../astra/contour/balance ../astra/contour/balance+LAGW=-4 ../astra/contour/balance+MEM=0+LAGW=12 > contour/balance.log
bash contour/run.sh ctrSp8 2050 8 ../astra/contour/sp22 > contour/sp8.log
