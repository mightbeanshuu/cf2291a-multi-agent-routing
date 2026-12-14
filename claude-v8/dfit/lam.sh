#!/bin/zsh
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/dfit
o=/private/tmp/claude-501/s/186097679983/scratchpad/lam_${1:r:t}_$2_$3.out
RV_LAM=$2 ROUTE_SECONDS=$3 ../review/cx2 < $1 > $o 2>/dev/null
echo "$1 $2 $3 $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
