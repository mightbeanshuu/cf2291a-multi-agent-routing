#!/bin/bash
# job: BIN SECS SEED INSTANCE TAG [ENV...] -> appends "BIN SECS SEED fam t score usertime" to res_TAG.txt
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
W=$P/claude-v8/win
BIN=$1; S=$2; SEED=$3; F=$4; TAG=$5; shift 5
fam=$(basename $(dirname $F)); t=$(basename $F .in)
o=$W/out/${BIN}_${S}_${SEED}_${fam}_${t}_$TAG.out
st=$( { /usr/bin/time -p env "$@" ROUTE_SECONDS=$S ROUTE_SEED=$SEED $W/bin/$BIN < $F > $o 2>/dev/null; } 2>&1 | awk '/user/{print $2}')
v=$($P/bin/local_scorer $F $o | tail -1 | grep -o '[0-9.]*$')
echo "$BIN $S $SEED $fam $t $v $st" >> $W/res_$TAG.txt
