#!/bin/bash
set -eu
while ! grep -qs '^done ctrPivot ' contour/pivot.log; do sleep 5; done
export TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25
bash contour/run.sh ctrReg 2120 3 ../astra/contour/paircost ../astra/contour/paircost+RCW=.85 ../astra/contour/paircost+LATE=0 ../astra/contour/paircost+RCW=-.3 > contour/reg.log
