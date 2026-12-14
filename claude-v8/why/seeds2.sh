#!/bin/bash
# seeds2.sh TEST CLOCK SEED_FROM SEED_TO NW [TAG]
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; clk=$2; a=$3; b=$4; nw=$5; tag=${6:-c}
inst=$ROOT/benchmarks/nw9/$t.in; [ -f $inst ] || inst=$ROOT/benchmarks/m9s/$t.in
mkdir -p $S/pool/$t
seq $a $b | xargs -P $nw -n 1 $ROOT/claude-v8/why/one.sh $t $inst $clk $tag
