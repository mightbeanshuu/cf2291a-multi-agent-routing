#!/bin/bash
# fresh windowed m=0 holdout instances, same recipes as win/gen.sh, new seeds (60000+)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/learn/inst; T=claude-v8/learn/tmp
k=0
while read tag n sl wf hw sp; do
 k=$((k+1))
 for s in 1 2 3; do
  b=$((60000+100*k+s))
  python3 claude-v8/gold/base_ord.py $T/b.in $n $b
  python3 claude-v8/gen_m4.py $T/b.in $T/m.in $((b+1000)) 0 $sl $wf $hw $sp .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/m.in $F/h${tag}_$s.in $((b+2000)) 1 .10 .50 10 >/dev/null
 done
done <<R
w03 440 1.17 .75 .1 0
w09 345 1.095 .75 .1 0
w22 390 1.125 .75 .1 0
w16 150 1.18 .75 .1 0
w17 370 1.055 .50 .1 .385
w04 300 1.04 .50 .1 .385
R
rm -f $T/b.in $T/m.in
