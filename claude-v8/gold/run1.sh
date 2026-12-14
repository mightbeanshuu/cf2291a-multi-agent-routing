#!/bin/bash
# job: BIN SECS SEED INSTANCE  -> out/<bin>_<secs>_<seed>_<fam>_<t>.out ; append score line to res_<tag>.txt
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
G=$P/claude-v8/gold
BIN=$1; S=$2; SEED=$3; F=$4; TAG=$5
fam=$(basename $(dirname $F)); t=$(basename $F .in)
o=$G/out/${BIN}_${S}_${SEED}_${fam}_${t}.out
st=$( { /usr/bin/time -p env ROUTE_SECONDS=$S ROUTE_SEED=$SEED $G/bin/$BIN < $F > $o 2>/dev/null; } 2>&1 | awk '/user/{print $2}')
v=$($P/bin/local_scorer $F $o | tail -1 | grep -o '[0-9.]*$')
echo "$BIN $S $SEED $fam $t $v $st" >> $G/res_$TAG.txt
