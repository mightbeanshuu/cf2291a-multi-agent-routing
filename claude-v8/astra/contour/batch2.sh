#!/bin/bash
set -eu
while ! grep -qs '^done ctrSp8 ' contour/sp8.log; do sleep 4; done
export TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25
bash contour/run.sh ctrPolicy 2060 3 ../astra/contour/policy ../astra/contour/policy+PIS=0 ../astra/contour/policy+PINEXT=0 ../astra/contour/policy+PIW=.2+PINEXT=12 > contour/policy.log
