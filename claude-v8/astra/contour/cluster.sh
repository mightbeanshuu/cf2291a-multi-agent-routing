#!/bin/bash
set -eu
while ! grep -qs '^done ctrKin ' contour/kin.log; do sleep 5; done
TESTS=6,19 bash contour/run.sh ctrPivot 2100 14 ../astra/contour/pivot ../astra/contour/pivot+HEAT=1+PIV=.45 ../astra/contour/pivot+GUIDE=0 ../astra/contour/pivot+PIV=.09+HEAT=.62 > contour/pivot.log
