#!/bin/bash
# usage: run.sh TAG CLOCK SEED "ENV" inst...   -> prints "inst tag seed score"
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
tag=$1; clk=$2; s=$3; envs=$4; shift 4
for f in "$@"; do b=$(basename $f .in); o=claude-v8/eax/out/${tag}_${b}_$s.out
 env $envs ROUTE_CLOCK=$clk ROUTE_SEED=$s EAX_V=0 ./claude-v8/eax/eax < $f > $o 2>/dev/null
 sc=$(./bin/local_scorer $f $o | grep points | awk '{print $2}'); echo "$b $tag s$s $sc"; rm -f $o; done
