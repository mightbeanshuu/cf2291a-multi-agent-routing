#!/bin/bash
# g.sh TEST HT PHI [extra env as VAR=VAL ...]
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
t=$1; ht=$2; phi=$3; shift 3
out=/private/tmp/claude-501/s/186097679983/scratchpad/nw/g_${t}_${ht}_${phi}_$$.out
env FHT=$ht FPHI=$phi "$@" claude-v8/orc/fbm < benchmarks/nw9/$t.in > $out 2>/dev/null
echo "$t HT $ht PHI $phi $* $(./bin/local_scorer benchmarks/nw9/$t.in $out | tail -1)"; rm -f $out
