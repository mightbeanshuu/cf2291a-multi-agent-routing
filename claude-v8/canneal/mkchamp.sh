#!/bin/bash
# mkchamp.sh SET SEED CLOCK -> claude-v8/canneal/champ/SET_NAME_sSEED_cCLOCK.ord + .score
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
set=$1; seed=$2; clk=$3
ls benchmarks/$set/*.in | xargs -P 4 -I{} bash -c 'f={}; b=$(basename $f .in); o=claude-v8/canneal/champ/'$set'_${b}_s'$seed'_c'$clk'.ord; s=$(claude-v8/why/champ.sh $f $o '$seed' '$clk'); echo "$b $s" > $o.score'
