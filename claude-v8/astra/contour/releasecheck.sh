#!/bin/bash
set -eu
bash contour/pack.sh claim1 claims fixclaim
g++ -std=c++23 -O2 -w contour/claim1.cpp -o contour/claim23
shasum -a 256 contour/claim1.cpp > contour/claim1.sha256
while ! grep -qs '^done ctrReg ' contour/reg.log; do sleep 5; done
bash contour/run.sh ctrClaim16 2140 16 ../astra/bp-final ../astra/contour/claim1 > contour/claim16.log
python3 contour/log.py ctrClaim16 bp-final >> contour/claim16.log
python3 contour/verify.py ctrClaim16 >> contour/verified.log
