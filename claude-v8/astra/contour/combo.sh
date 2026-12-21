#!/bin/bash
set -eu
bash contour/pack.sh dhalf fade fixfade densefade
bash contour/pack.sh fusion fade fixfade densefade claims fixclaim
for name in dhalf fusion; do
 g++ -std=c++23 -O2 -w "contour/$name.cpp" -o "contour/${name}23"
 shasum -a 256 "contour/$name.cpp" > "contour/$name.sha256"
done
while ! grep -qs '^done ctrClaim16 ' contour/claim16.log; do sleep 6; done
python3 contour/report.py ctrClaim16 claim1
bash contour/run.sh ctrFusion16 2160 16 ../astra/bp-final ../astra/contour/dhalf ../astra/contour/fusion > contour/fusion16.log
python3 contour/log.py ctrFusion16 bp-final >> contour/fusion16.log
for a in dhalf fusion; do
 python3 contour/report.py ctrFusion16 "$a"
 cp "contour/ctrFusion16.md" "contour/ctrFusion16-$a.md"
 cp "contour/ctrFusion16.csv" "contour/ctrFusion16-$a.csv"
done
python3 contour/verify.py ctrFusion16 >> contour/verified.log
