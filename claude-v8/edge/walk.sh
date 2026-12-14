#!/bin/bash
# walk.sh INST INITORDER OUT [T0] [SEC] [SEED]
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
LS_INIT=$2 LX_T0=${4:-4} LS_SEC=${5:-60} ROUTE_SEED=${6:-1} claude-v8/lsx/bin/lsx < benchmarks/lp16/$1.in > $3 2>/dev/null
echo "walk $1 from $2 T0=${4:-4} sec=${5:-60} -> $(./bin/local_scorer benchmarks/lp16/$1.in $3 | tail -1)"
