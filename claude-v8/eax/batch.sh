#!/bin/bash
# usage: batch.sh TAG CLOCK "ENV" SETS(w|nw|wnw) SEEDS...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/eax
W="benchmarks/mirror7/t01.in benchmarks/mirror7/t14.in benchmarks/mirror7/t02.in benchmarks/mirror7/t15.in claude-v8/retune/inst/d01_1.in claude-v8/retune/inst/d14_1.in"
NW="claude-v8/eax/inst/t01nw.in claude-v8/eax/inst/t14nw.in claude-v8/eax/inst/t02nw.in claude-v8/eax/inst/t15nw.in claude-v8/eax/inst/d01_1nw.in claude-v8/eax/inst/d14_1nw.in"
tag=$1; clk=$2; envs=$3; sets=$4; shift 4
L=""; [[ $sets == *w* && $sets != nw ]] && L="$W"; [[ $sets == *nw* ]] && L="$L $NW"
for s in "$@"; do ./run.sh $tag $clk $s "$envs" $L; done
