#!/bin/zsh
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/dfit
o=/private/tmp/claude-501/s/186097679983/scratchpad/bw_${1:t:r}_$2.out
FBDX=$2 WMAX=100000 ROUTE_SECONDS=30 ../band/bd < $1 > $o 2>/dev/null
echo "$1 FBDX $2 $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
