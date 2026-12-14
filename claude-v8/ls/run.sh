#!/bin/bash
# run.sh TAG SEED INSTANCE CMD...   (CMD reads stdin, writes stdout); appends "TAG SEED fam inst score cpu" to res.txt
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
D=$P/claude-v8/ls
TAG=$1; SEED=$2; F=$3; shift 3
fam=$(basename $(dirname $F)); t=$(basename $F .in)
o=$D/out/${TAG}_${SEED}_${fam}_${t}.out
st=$( { /usr/bin/time -p env ROUTE_SEED=$SEED SA_SEED=$SEED LS_SEED=$SEED "$@" < $F > $o 2>$o.err; } 2>&1 | awk '/user/{print $2}')
v=$($P/bin/local_scorer $F $o | tail -1 | grep -o '[0-9.]*$')
echo "$TAG $SEED $fam $t $v $st" >> $D/res.txt
echo "$TAG $SEED $fam $t $v $st"
