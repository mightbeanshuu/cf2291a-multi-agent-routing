#!/bin/bash
# runs v14s4 at 4.75 and 3.75 on all sets, seeds 1 2 -> out/{set}_{case}_{sec}_{seed}.out ; 2 processes at a time
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
B=claude-v8/blocksa
for seed in 1 2; do for set in mirror7 sparse5 clu1; do for f in benchmarks/$set/t*.in; do c=$(basename $f .in)
 (ROUTE_SEED=$seed ROUTE_SECONDS=4.75 $B/v14s4 < $f > $B/out/${set}_${c}_475_$seed.out 2>/dev/null) &
 (ROUTE_SEED=$seed ROUTE_SECONDS=3.75 $B/v14s4 < $f > $B/out/${set}_${c}_375_$seed.out 2>/dev/null) &
 wait
done; done; done
echo DONE
