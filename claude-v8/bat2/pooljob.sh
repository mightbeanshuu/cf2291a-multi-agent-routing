#!/bin/bash
# pooljob.sh SET CASE KIND SEED  (KIND f=forward, r=reversed) -> pool/SET_CASE_KIND_SEED.out
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
S=$1;C=$2;K=$3;SD=$4;O=pool/${S}_${C}_${K}${SD}.out
if [ $K = f ]; then ROUTE_SEED=$SD ./v14s4 < ../../benchmarks/$S/$C.in > $O 2>/dev/null
else ROUTE_SEED=$SD ./v14s4 < rev/${S}_$C.in > $O.tmp 2>/dev/null; python3 inst.py unrev $O.tmp $O; rm -f $O.tmp; fi
