#!/bin/bash
# fresh holdout siblings of mirror7 ordinary tests not covered by win/inst: dense (wf .21, m=0) and precedence (m>0) recipes, 2 seeds each
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/retune/inst; T=claude-v8/retune/tmp
k=0
while read tag n mn sl wf hw sp; do k=$((k+1))
 for s in 1 2; do b=$((40000+100*k+s))
  python3 claude-v8/gold/base_ord.py $T/b.in $n $b
  python3 claude-v8/gen_m4.py $T/b.in $T/m.in $((b+1000)) $mn $sl $wf $hw $sp .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/m.in $F/${tag}_$s.in $((b+2000)) 1 .10 .50 10 >/dev/null
 done
done <<R
d01 275 0 1.70 .21 .1 0
d02 350 0 1.47 .21 .1 0
d11 200 0 1.65 .21 .1 0
d14 315 0 1.59 .21 .1 0
d15 425 0 1.47 .21 .1 0
m05 390 4 1.04 .75 .1 0
m08 270 2 1.23 .75 .1 0
m12 390 10 1.015 .50 .1 .385
m18 445 4 1.055 .75 .1 0
m21 290 2 1.245 .75 .1 0
m25 420 10 1.01 .50 .1 .385
R
rm -f $T/*.in
