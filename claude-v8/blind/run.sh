#!/bin/bash
# usage: run.sh BIN TAG [tests...]  (env passed through); prints test score champ
BIN=$1; TAG=$2; shift 2
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad
OUT=$S/$TAG; mkdir -p $OUT
TESTS="$@"; [ -z "$TESTS" ] && TESTS=$(seq -w 1 25)
run1() { i=$1; ROUTE_CLOCK=${ROUTE_CLOCK:-2.55} $BIN < $ROOT/benchmarks/mirror7/t$i.in > $OUT/t$i.out 2>$OUT/t$i.err; }
export -f run1; export BIN OUT ROOT
echo $TESTS | tr ' ' '\n' | xargs -P 2 -I{} bash -c 'run1 {}'
for i in $TESTS; do
  a=$($ROOT/bin/local_scorer $ROOT/benchmarks/mirror7/t$i.in $OUT/t$i.out | grep points | awk '{print $2}')
  b=$($ROOT/bin/local_scorer $ROOT/benchmarks/mirror7/t$i.in $S/champ/t$i.out | grep points | awk '{print $2}')
  echo "t$i $a $b"
done | awk '{d=($2-$3)/$3*100; s+=$2; c+=$3; printf "%s %.4f %.4f %+.2f%%\n",$1,$2,$3,d} END {printf "TOTAL %.3f %.3f\n",s,c}'
