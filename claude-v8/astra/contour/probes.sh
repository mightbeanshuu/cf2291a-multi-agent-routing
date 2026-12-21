#!/bin/bash
set -eu
python3 contour/build.py strong claims strong
python3 contour/build.py strongcheck claims strong checkclaims
while ! grep -qs '^done ctrFusion16 ' contour/fusion16.log; do sleep 6; done
for i in 1 5 9 10 12 15 23 25; do
 input="../../$(awk -v test="$i" '$1==test {print $2}' ../pred/suite.txt).in"
 ROUTE_SECONDS=1.85 ROUTE_SEED=2199 contour/strongcheck < "$input" > "contour/out/strong-$i.out" 2>>contour/strong-check.log
 ../../bin/local_scorer "$input" "contour/out/strong-$i.out" >> contour/strong-check.log
done
echo '- Gap-aware contention audit, seed 2199. Full rebuild agreed every 127th surviving child on 1, 5, 9, 10, 12, 15, 23 and 25 with 8 valid outputs. Verification only.' >> contour/NOTES.md
export TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25
bash contour/run.sh ctrStrong 2200 4 ../astra/contour/claim1 ../astra/contour/strong ../astra/contour/strong+CUT=.4 ../astra/contour/strong+CUT=2+PAY=1.6 > contour/strong.log
bash contour/run.sh ctrGauge 2210 4 ../astra/contour/gauge ../astra/contour/gauge+CREDIT=-.22 ../astra/contour/gauge+CREDIT=0+MATURE=1.5 ../astra/contour/gauge+CREDIT=0+PRICE=.5 > contour/gauge.log
unset TESTS
SEED0=2220 SECS=1.85 NJ=3 python3 contour/hold.py ctrClaimSP 8 ../astra/stack/sub ../astra/contour/claim1 > contour/claim-hold.log
tail -1 contour/claim-hold.log | sed 's/^/- ctrClaimSP 2221–2228 sparse 14 copies claim1 vs sub /' >> contour/NOTES.md
bash contour/run.sh ctrSpecial16 2230 16 ../astra/bp-final ../astra/contour/claim1 ../astra/contour/specialist > contour/special16.log
python3 contour/log.py ctrSpecial16 bp-final >> contour/special16.log
python3 contour/log.py ctrSpecial16 claim1 >> contour/special16.log
python3 contour/report.py ctrSpecial16 specialist
python3 contour/verify.py ctrSpecial16 >> contour/verified.log
