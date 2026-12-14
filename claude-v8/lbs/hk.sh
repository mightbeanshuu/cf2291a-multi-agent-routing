#!/bin/zsh
# hk.sh FILE K SEED-TIME : prints file K points
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
o=/private/tmp/claude-501/s/186097679983/scratchpad/hk_${1:t:r}_$2_$3.txt
HOLE_K=$2 ROUTE_SECONDS=$3 ./hole < $B/$1 > $o 2>/dev/null
echo "$1 $2 $3 $($SC $B/$1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
