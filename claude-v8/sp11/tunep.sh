#!/bin/bash
# tune.sh SET SEED NAME [-Dflags...]   -> prints NAME sum per-test
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SET=$1;SEED=$2;NAME=$3;shift 3
D=claude-v8/sp11;mkdir -p $D/bins $D/out/$NAME.$SET.$SEED
[ -x $D/bins/$NAME ] || clang++ -std=c++17 -O2 "$@" $D/k1p.cpp -o $D/bins/$NAME || exit 1
res=$(ls benchmarks/$SET/*.in | xargs -P 4 -n 1 /private/tmp/claude-501/s/186097679983/scratchpad/one.sh_wrap $D/bins/$NAME $D/out/$NAME.$SET.$SEED 2.55 $SEED | sort)
rm -rf $D/out/$NAME.$SET.$SEED
echo "$NAME $SET s$SEED $(echo "$res" | awk '{s+=$NF} END{printf "%.3f",s}') | $(echo "$res" | awk '{printf "%s %.2f ",$1,$NF}')"
