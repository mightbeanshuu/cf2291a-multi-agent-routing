#!/bin/zsh
# arm.sh FILE TIME ENVSPEC(name=val or none)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sp2
o=/private/tmp/claude-501/s/186097679983/scratchpad/e2_${1:r}_$2_$3.out
if [ "$3" = none ]; then ROUTE_SECONDS=$2 ../review/cx3 < $1 > $o 2>/dev/null; else env $3 ROUTE_SECONDS=$2 ../review/cx3 < $1 > $o 2>/dev/null; fi
echo "$1 $2 $3 $(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $1 $o | grep -oE 'points: [0-9.]+|valid[^,]*false' | head -1)"
