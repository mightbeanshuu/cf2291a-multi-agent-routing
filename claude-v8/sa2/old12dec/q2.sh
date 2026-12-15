#!/bin/bash
# q2.sh "ENV" BIN : quick t01 t03 seed 1, prints stderr line + score
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2; M=../../benchmarks/mirror7; export ROUTE_CLOCK=2.55 LS_SEC=4.75
for t in ${3:-t01 t03}; do ( env PT_V=1 ROUTE_SEED=1 $1 $2 < $M/$t.in 2>out/q_$t.err > out/q_$t.out; echo "$t $(head -1 out/q_$t.err) $(../../bin/local_scorer $M/$t.in out/q_$t.out | grep points)"; rm out/q_$t.* ) & done; wait
