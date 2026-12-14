#!/bin/bash
# run_full.sh T  -> v6c for 0.4s then fsa for 4.0s
O=/private/tmp/claude-501/s/616620035818/scratchpad/full
ROUTE_SECONDS=0.4 ./bin/solver-v6c < benchmarks/mirror/$1.in > $O/$1-s.out 2>/dev/null
./claude-v8/fsa benchmarks/mirror/$1.in $O/$1-s.out 4.0 60 8 0.1 > $O/$1-f.out 2>/dev/null
