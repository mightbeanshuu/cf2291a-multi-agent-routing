#!/bin/bash
# seeds.sh TEST CLOCK SEED_FROM SEED_TO [TAG] [INSTPATH] [BIN]
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; clk=$2; a=$3; b=$4; tag=${5:-c}
inst=${6:-$ROOT/benchmarks/nw9/$t.in}
mkdir -p $S/pool/$t
seq $a $b | xargs -P 4 -n 1 $ROOT/claude-v8/why/one.sh $t $inst $clk $tag
