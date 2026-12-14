#!/bin/bash
# usage: ref.sh seed inst...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
s=$1; shift
for f in "$@"; do
 b=$(basename $f .in)
 ROUTE_CLOCK=2.55 ROUTE_SEED=$s ./claude-v8/frag/bin/k1clk < $f > claude-v8/eax/out/ref_${b}_$s.out 2>/dev/null
 sc=$(./bin/local_scorer $f claude-v8/eax/out/ref_${b}_$s.out | grep points | awk '{print $2}')
 echo "$b seed$s $sc"
 rm -f claude-v8/eax/out/ref_${b}_$s.out
done
