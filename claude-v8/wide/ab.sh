#!/bin/bash
# ab.sh TAG SEED "ENV_A" "ENV_B" files...  -> runs w1 with env A and env B concurrently per file; appends "file a b" to res_TAG.txt
W=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/wide; P=$W/../..
TAG=$1; SEED=$2; EA=$3; EB=$4; shift 4; D=/private/tmp/claude-501/s/186097679983/scratchpad/ab_$TAG_$$; mkdir -p $D
for f in "$@"; do b=$(echo $f | sed 's#.*/benchmarks/##; s#/#_#g; s#.in$##')
 (env ROUTE_SEED=$SEED $EA $W/${BINA:-w1} < $f > $D/$b-a.out 2>/dev/null) & (env ROUTE_SEED=$SEED $EB $W/${BINB:-w1} < $f > $D/$b-b.out 2>/dev/null) & wait
 a=$($P/bin/local_scorer $f $D/$b-a.out | tail -1 | grep -o '[0-9.]*$'); bb=$($P/bin/local_scorer $f $D/$b-b.out | tail -1 | grep -o '[0-9.]*$')
 echo "$b $SEED $a $bb" >> $W/res_$TAG.txt
done; rm -rf $D
