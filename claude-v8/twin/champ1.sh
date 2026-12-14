#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
t=$1; seed=${2:-1}
s=$(claude-v8/why/champ.sh benchmarks/mirror9/$t.in claude-v8/twin/champ/m9_${t}_s$seed.ord $seed 2.55)
if [ "$seed" = 1 ]; then echo "m9_$t $s" > claude-v8/twin/champ/m9_$t.score; else echo "m9_$t $s" > claude-v8/twin/champ/m9_${t}_s$seed.score; fi
