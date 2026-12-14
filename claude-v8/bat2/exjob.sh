#!/bin/bash
# exjob.sh SET CASE TAG (env EX_*) -> ex/TAG/SET_CASE_{i}.out, .log
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
S=$1;C=$2;T=$3;mkdir -p ex/$T
./eax ../../benchmarks/$S/$C.in ex/$T/${S}_$C pool/${S}_${C}_*.out > ex/$T/${S}_$C.log 2>&1
