#!/bin/bash
# champ.sh INSTANCE_PATH OUTFILE SEED CLOCK [BIN]  -> prints "score" ; keeps OUTFILE
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
inst=$1; out=$2; seed=$3; clk=$4; bin=${5:-claude-v8/frag/bin/k1clk}
ROUTE_SEED=$seed ROUTE_CLOCK=$clk $bin < $inst > $out 2>/dev/null
./bin/local_scorer $inst $out | tail -1 | awk '{print $2}'
