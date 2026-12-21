#!/bin/bash
set -eu
bash contour/pack.sh blend fade fixfade densefade shortlist fixbrief
while ! grep -qs '^done ctrClaims ' contour/claims.log; do sleep 5; done
bash contour/run.sh ctrBlend8 2080 8 ../astra/contour/blend > contour/blend8.log
python3 contour/verify.py ctrSp8 ctrBlend8 >> contour/verified.log
