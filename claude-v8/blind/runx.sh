#!/bin/bash
# usage: runx.sh BIN TAG DIR  -> runs BIN and champion (cached) on all DIR/*.in, prints name ours champ diff
BIN=$1; TAG=$2; DIR=$3
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad
OUT=$S/$TAG; CH=$S/champx; mkdir -p $OUT $CH
export BIN OUT CH ROOT
ls $DIR/*.in | xargs -P 2 -I{} bash -c 'f={}; b=$(basename $f .in); ROUTE_CLOCK=2.55 ROUTE_SEED=${ROUTE_SEED:-1} $BIN < $f > $OUT/$b.out 2>/dev/null; if [ ! -s $CH/$b.out ]; then ROUTE_CLOCK=2.55 ROUTE_SEED=1 $ROOT/claude-v8/frag/bin/k1clk < $f > $CH/$b.out 2>/dev/null; fi'
for f in $DIR/*.in; do b=$(basename $f .in)
  a=$($ROOT/bin/local_scorer $f $OUT/$b.out | grep points | awk '{print $2}')
  c=$($ROOT/bin/local_scorer $f $CH/$b.out | grep points | awk '{print $2}')
  echo "$b $a $c"
done | awk '{d=($2-$3)/$3*100; s+=$2; c+=$3; printf "%s %.4f %.4f %+.2f%%\n",$1,$2,$3,d} END {printf "TOTAL %.3f %.3f %+.3f%%\n",s,c,(s-c)/c*100}'
