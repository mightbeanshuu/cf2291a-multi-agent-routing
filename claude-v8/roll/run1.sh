#!/bin/bash
# run1.sh tXX : rollout autopsy dump + completions (K=60, W 400/2000/8000)
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
t=$1; case $t in t05|t12|t22) exit 0;; esac
ROUTE_ROLL=1 ROUTE_ROLLK=60 ROUTE_ROLLW=1,16,400,2000,8000 $D/claude-v8/roll/dev < $D/benchmarks/mirror7/$t.in > $D/claude-v8/roll/out/$t.out 2> $D/claude-v8/roll/out/$t.err
$D/bin/local_scorer $D/benchmarks/mirror7/$t.in $D/claude-v8/roll/out/$t.out | grep points > $D/claude-v8/roll/out/$t.pts
