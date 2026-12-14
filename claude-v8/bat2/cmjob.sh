#!/bin/bash
# cmjob.sh SET CASE TAG  (env passed through) -> cm/TAG/SET_CASE.{out,log}
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
S=$1;C=$2;T=$3;mkdir -p cm/$T
./cmsa ../../benchmarks/$S/$C.in pool/${S}_${C}_*.out > cm/$T/${S}_$C.out 2> cm/$T/${S}_$C.log
