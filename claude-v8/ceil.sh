#!/bin/bash
D=/private/tmp/claude-501/s/616620035818/scratchpad/ceil
ROUTE_SEED=1 ./claude-v8/v8e < benchmarks/mirror/$1.in > $D/$1-start.out 2>/dev/null
./claude-v8/fsa benchmarks/mirror/$1.in $D/$1-start.out 120 60 12 0.05 > $D/$1-120.out 2> $D/$1-120.err
