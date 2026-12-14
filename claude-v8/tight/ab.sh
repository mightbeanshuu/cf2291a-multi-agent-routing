#!/bin/bash
# ab.sh SEED : paired A (ROUTE_NOTIGHT=1) vs B (tight) at ROUTE_SECONDS=1.85, both at once
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
T=claude-v8/tight; O=$T/out; mkdir -p $O
for f in benchmarks/mirror7/t{05,08,12,18,21,25}.in benchmarks/mirror8/t{05,08,12,18,21,25}.in benchmarks/tune/{a,b}{05,12,18,25}.in; do
  [ -f $f ] || continue; k=$(echo $f | tr '/' '_')
  ROUTE_SEED=$1 ROUTE_SECONDS=1.85 ROUTE_NOTIGHT=1 $T/t1 < $f > $O/A_$k & ROUTE_SEED=$1 ROUTE_SECONDS=1.85 $T/t1 < $f > $O/B_$k; wait
  a=$(./bin/local_scorer $f $O/A_$k | grep -o 'points: [0-9.]*' | cut -d' ' -f2); b=$(./bin/local_scorer $f $O/B_$k | grep -o 'points: [0-9.]*' | cut -d' ' -f2)
  echo "$k $1 $a $b"; rm -f $O/A_$k $O/B_$k
done
