#!/bin/bash
# lin.sh TEST STARTNAME ROUNDS LSSEC T0 TAG : single-lineage iterated warm walk (one worker); result stored as pool/<TAG>.out ; prints score per round
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; cur=$S/pool/$t/$2.out; rounds=$3; ls=$4; t0=$5; tag=$6
inst=$ROOT/benchmarks/nw9/$t.in; [ -f $inst ] || inst=$ROOT/benchmarks/m9s/$t.in; [ -f $inst ] || inst=$ROOT/benchmarks/m11/$t.in
cd $ROOT; cp $cur $S/pool/$t/$tag.out; line="$t $2 start $(./bin/local_scorer $inst $cur | tail -1 | awk '{print $2}')"
for r in $(seq 1 $rounds); do
  env LS_INIT=$S/pool/$t/$tag.out LX_T0=$t0 LS_SEC=$ls ROUTE_SEED=$((r+7)) claude-v8/lsx/bin/lsx < $inst > $S/pool/$t/$tag.tmp 2>/dev/null
  mv $S/pool/$t/$tag.tmp $S/pool/$t/$tag.out
  line="$line -> $(./bin/local_scorer $inst $S/pool/$t/$tag.out | tail -1 | awk '{print $2}')"
done
sc=$(./bin/local_scorer $inst $S/pool/$t/$tag.out | tail -1 | awk '{print $2}'); echo "$sc $tag" >> $S/pool/$t/index.txt
echo "$line"
