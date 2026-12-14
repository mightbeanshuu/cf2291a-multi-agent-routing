#!/bin/bash
# seedi.sh BIN TEST X0 [VAR=VAL..] : beam seeded with the champion's state at level X0 (BIN = ./ins or ./fb3)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fbx
bin=$1; t=$2; x0=$3; shift 3; out=/private/tmp/claude-501/s/186097679983/scratchpad/fbx/seed_${t}_${x0}_$$.out
env FORACLE=champ/$t.out FOSEED=$x0 "$@" $bin < ../../benchmarks/nw9/$t.in > $out 2>/dev/null
echo "$(basename $bin) $t seed@$x0 $* -> $(../../bin/local_scorer ../../benchmarks/nw9/$t.in $out | tail -1)"; rm -f $out
