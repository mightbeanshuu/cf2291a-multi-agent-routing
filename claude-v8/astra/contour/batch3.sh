#!/bin/bash
set -eu
while ! grep -qs '^done ctrBlend8 ' contour/blend8.log; do sleep 4; done
export TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25
bash contour/run.sh ctrKin 2090 3 ../astra/contour/family ../astra/contour/family+PERIOD=5+FAMILY=2 ../astra/contour/family+PERIOD=24+FAMILY=.5 ../astra/contour/family+FAMILY=-.5 > contour/kin.log
