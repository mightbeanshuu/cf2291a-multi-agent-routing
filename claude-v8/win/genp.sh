#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/win/plant; T=claude-v8/win/tmp
k=0
while read tag n sl wf hw sp; do
 k=$((k+1))
 for s in 1 2; do
  b=$((30000+100*k+s))
  python3 claude-v8/gold/base_ord.py $T/pb_${tag}_$s.in $n $b
  python3 claude-v8/win/gen_m4p.py $T/pb_${tag}_$s.in $T/pm_${tag}_$s.in $((b+1000)) 0 $sl $wf $hw $sp .02
  python3 claude-v8/gen_sr.py $T/pm_${tag}_$s.in $F/${tag}_$s.in $((b+2000)) 1 .10 .50 10 >/dev/null
  cp $T/pm_${tag}_$s.in.planted $F/${tag}_$s.planted
 done
done <<R
p03 440 1.17 .75 .1 0
p22 390 1.125 .75 .1 0
p17 370 1.055 .50 .1 .385
R
