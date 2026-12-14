#!/bin/bash
# runjob.sh TAG BIN SET CASE SEED  (env passed) -> runs/TAG/SET_CASE_SEED.out (+ .err)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
T=$1;BIN=$2;S=$3;C=$4;SD=$5;mkdir -p runs/$T
ROUTE_SEED=$SD $BIN < ../../benchmarks/$S/$C.in > runs/$T/${S}_${C}_$SD.out 2> runs/$T/${S}_${C}_$SD.err
