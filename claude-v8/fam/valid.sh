#!/bin/bash
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=$P/claude-v8/fam; B=$1; mkdir -p $F/out/valid; : > $F/out/valid/$B.txt
one(){ f=$1; t=$(basename $f .in); o=$F/out/valid/$B-$t.out
 /usr/bin/time -p sh -c "ROUTE_SECONDS=1 $F/bin/$B < $f > $o 2>/dev/null" 2> $o.t
 echo "$t $(awk '/user/{print $2}' $o.t) $($P/bin/local_scorer $f $o 2>&1 | tail -1)" >> $F/out/valid/$B.txt; }
fs=($P/benchmarks/*.in); for ((i=0;i<${#fs[@]};i+=2)); do one ${fs[$i]} & [ $((i+1)) -lt ${#fs[@]} ] && one ${fs[$((i+1))]} & wait; done
echo "runs $(wc -l < $F/out/valid/$B.txt) invalid $(grep -vc points $F/out/valid/$B.txt)"; grep -v points $F/out/valid/$B.txt; sort -k2 -n $F/out/valid/$B.txt | tail -1
