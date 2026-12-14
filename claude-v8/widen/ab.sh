#!/bin/zsh
# ab.sh: width arm test. arms: base x(0.94,0.97,1.00) vs x(1.14,1.17,1.20); 10 lpd10 copies; W0 = official base for matching test family
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
typeset -A W0; W0=(t01 8165 t03 5650 t14 6626 t15 4802 t17 6524)
for f in t01a t01b t03a t03b t14a t14b t15a t15b t17a t17b; do
  w=${W0[${f[1,3]}]}
  for m in 94 97 100 114 117 120; do
    W=$(( w * m / 100 ))
    t0=$(python3 -c 'import time;print(time.process_time())')
    env HV_W=$W ./hb < $B/lpd10/$f.in > o_ab.txt
    sc=$($SC $B/lpd10/$f.in o_ab.txt | grep -oE "points: [0-9.]+" | cut -d' ' -f2)
    echo "$f $m $sc"
  done
done
