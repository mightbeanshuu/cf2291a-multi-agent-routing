#!/bin/bash
# fresh windowed m=0 instances from the make_m6 recipes (noise .02) + gen_sr rmax 1 p90 .10 p50 .50 lowmax 10
# recipe: tag n slack wf hw spread
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/win/inst; T=claude-v8/win/tmp
k=0
while read tag n sl wf hw sp; do
 k=$((k+1))
 for s in 1 2 3 4; do
  b=$((20000+100*k+s))
  python3 claude-v8/gold/base_ord.py $T/b_${tag}_$s.in $n $b
  python3 claude-v8/gen_m4.py $T/b_${tag}_$s.in $T/m_${tag}_$s.in $((b+1000)) 0 $sl $wf $hw $sp .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/m_${tag}_$s.in $F/${tag}_$s.in $((b+2000)) 1 .10 .50 10 >/dev/null
 done
done <<R
w03 440 1.17 .75 .1 0
w09 345 1.095 .75 .1 0
w22 390 1.125 .75 .1 0
w16 150 1.18 .75 .1 0
w17 370 1.055 .50 .1 .385
w04 300 1.04 .50 .1 .385
R
