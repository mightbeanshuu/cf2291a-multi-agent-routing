#!/bin/bash
# seed.sh TEST X0 [VAR=VAL..] : beam seeded with the champion's frontier state at level X0
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fbx
t=$1; x0=$2; shift 2; out=/private/tmp/claude-501/s/186097679983/scratchpad/fbx/seed_${t}_${x0}_$$.out
env FORACLE=champ/$t.out FOSEED=$x0 "$@" ./fb2 < ../../benchmarks/nw9/$t.in > $out 2>/dev/null
echo "$t seed@$x0 $* -> $(../../bin/local_scorer ../../benchmarks/nw9/$t.in $out | tail -1)"; rm -f $out
