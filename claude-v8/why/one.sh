#!/bin/bash
# one.sh TEST INST CLOCK TAG SEED [BIN] : run champion once, store order in pool, append score to index
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; inst=$2; clk=$3; tag=$4; seed=$5; bin=$6
sc=$($ROOT/claude-v8/why/champ.sh $inst $S/pool/$t/${tag}_${clk}_${seed}.out $seed $clk $bin)
echo "$sc ${tag}_${clk}_${seed}" >> $S/pool/$t/index.txt
