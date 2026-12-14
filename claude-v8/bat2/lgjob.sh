#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
S=$1;C=$2; LG_OUT=lg/${S}_$C.out ./lag ../../benchmarks/$S/$C.in best/${S}_$C.out pool/${S}_${C}_*.out > lg/${S}_$C.log 2>&1
