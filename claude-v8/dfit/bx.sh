#!/bin/zsh
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/dfit
o=/private/tmp/claude-501/s/186097679983/scratchpad/bx_${1:r}_$2_$3.out
FBDX=$2 ROUTE_SECONDS=$3 ../band/bd < $1 > $o 2>/dev/null
echo "$1 FBDX $2 T $3 $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
