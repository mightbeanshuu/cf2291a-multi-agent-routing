#!/bin/bash
# cal.sh SECS : run v14Lb on all mirror7 at ROUTE_SECONDS=SECS (2 at a time), print per-test points
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad; O=claude-v8/judgespeed/cal/$1; mkdir -p $O
for i in $(seq -w 1 25); do echo $i; done | xargs -P 2 -I{} sh -c "ROUTE_SECONDS=$1 $S/lb < benchmarks/mirror7/t{}.in > $O/t{}.out"
for i in $(seq -w 1 25); do echo "$i $(./bin/local_scorer benchmarks/mirror7/t$i.in $O/t$i.out | grep -o 'points: [0-9.]*' | cut -d' ' -f2)"; done > $O/pts.txt
rm -f $O/*.out; echo done $1
