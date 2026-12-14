#!/bin/bash
# runbest.sh NAME SECS SEED -> best/NAME_SECS_SEED.out and score line
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
n=$1;s=$2;sd=$3;o=best/${n}_${s}_${sd}.out
ROUTE_SECONDS=$s ROUTE_SEED=$sd ./v14s < inst/$n.in > $o 2>/dev/null
echo "$n $s $sd $(../../bin/local_scorer inst/$n.in $o | tail -1 | grep -o '[0-9.]*$')"
