#!/bin/bash
# pair.sh OUT SEEDS... : paired benefit test at ROUTE_CLOCK=2.55 on benchmarks/lp16 (16 tests).
# Per (seed,test): orig and lean run side by side, then mid and fast side by side (max 2 solver processes); order of the two batches alternates.
# Appends "seed test orig lean mid fast" (points) to OUT. Outputs are deleted immediately.
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
B=$ROOT/claude-v8/fast/bin; T=/private/tmp/claude-501/s/186097679983/scratchpad/pair; mkdir -p $T
out=$1; shift
cd $ROOT
run(){ ROUTE_SEED=$1 ROUTE_CLOCK=2.55 $B/$2 < benchmarks/lp16/$3.in > $T/$2.out 2>/dev/null; }
sc(){ ./bin/local_scorer benchmarks/lp16/$2.in $T/$1.out 2>/dev/null | grep -o 'points: .*' | cut -d' ' -f2; }
i=0
for s in "$@"; do for f in benchmarks/lp16/*.in; do t=$(basename $f .in); i=$((i+1))
  if [ $((i%2)) = 0 ]; then run $s orig $t & run $s rlean $t & wait; run $s rmid $t & run $s rfast $t & wait
  else run $s rmid $t & run $s rfast $t & wait; run $s orig $t & run $s rlean $t & wait; fi
  echo "$s $t $(sc orig $t) $(sc rlean $t) $(sc rmid $t) $(sc rfast $t)" >> $out
  rm -f $T/*.out
done; done
