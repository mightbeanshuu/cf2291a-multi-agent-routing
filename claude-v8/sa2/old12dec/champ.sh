#!/bin/bash
# champion reference: k1clk, ROUTE_CLOCK=2.55, seeds 1 2, 6 target tests; 2 procs at a time
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2
R=../../benchmarks/mirror7
for t in t01 t14 t03 t17 t18 t10; do
 for s in 1 2; do
  ( ROUTE_CLOCK=2.55 ROUTE_SEED=$s ../frag/bin/k1clk < $R/$t.in > out/champ_${t}_$s.out 2>/dev/null
    sc=$(../../bin/local_scorer $R/$t.in out/champ_${t}_$s.out 2>&1 | grep points | cut -d" " -f2)
    echo "champ $t $s $sc" >> champ.txt ) &
 done
 wait
done
