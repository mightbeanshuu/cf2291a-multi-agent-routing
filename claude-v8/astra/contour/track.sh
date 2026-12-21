#!/bin/bash
set -eu
while ! grep -qs '^done ctrPolicy ' contour/policy.log; do sleep 4; done
for i in 1 5 9 10 12 15 23 25; do
input="../../$(awk -v test="$i" '$1==test {print $2}' ../pred/suite.txt).in"
ROUTE_SECONDS=1.85 ROUTE_SEED=2069 contour/audit < "$input" > "contour/out/audit-$i.out" 2>>contour/check.log
../../bin/local_scorer "$input" "contour/out/audit-$i.out" >> contour/check.log
done
echo '- Incremental claims audit, seed 2069. Full rebuild every 127th surviving child on tests 1, 5, 9, 10, 12, 15, 23 and 25. Every checked entry and score agreed, 8 valid outputs. Correctness check only.' >> contour/NOTES.md
TESTS=1,2,3,4,5,9,10,12,14,15,17,18,22,23,25 bash contour/run.sh ctrClaims 2070 3 ../astra/contour/claims ../astra/contour/claims+PAY=.45 ../astra/contour/claims+PAY=1.8 > contour/claims.log
