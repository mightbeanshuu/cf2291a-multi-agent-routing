#!/bin/bash
# um.sh TEST K mode delta minc clock seed [pattern] : union-mask of top-K pool orders -> champion -> true score (order appended to pool as um_*)
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; K=$2; mode=$3; delta=$4; minc=$5; clk=$6; seed=$7; pat=${8:-.}
inst=$ROOT/benchmarks/nw9/$t.in; [ -f $inst ] || inst=$ROOT/benchmarks/m9s/$t.in
files=$(grep -E "$pat" $S/pool/$t/index.txt | sort -rn | head -$K | awk -v d=$S/pool/$t '{printf "%s/%s.out ", d, $2}')
tmp=$S/um_${t}_$$.in; name=um_${K}_${mode}${delta}_${minc}_${clk}_${seed}_$$
python3 $ROOT/claude-v8/why/mk.py mask $inst $tmp $mode $delta $minc $files 2>/dev/null
cd $ROOT
ROUTE_SEED=$seed ROUTE_CLOCK=$clk claude-v8/frag/bin/k1clk < $tmp > $S/pool/$t/$name.out 2>/dev/null
rm -f $tmp
sc=$(./bin/local_scorer $inst $S/pool/$t/$name.out | tail -1 | awk '{print $2}')
echo "$sc $name" >> $S/pool/$t/index.txt
echo "$t K=$K $mode $delta minc=$minc clk=$clk seed=$seed -> $sc (best parent $(grep -E "$pat" $S/pool/$t/index.txt | sort -rn | head -1 | cut -d' ' -f1))"
