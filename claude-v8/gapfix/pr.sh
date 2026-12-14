#!/bin/zsh
# pr.sh FILE RSEL TIME
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
o=/private/tmp/claude-501/s/186097679983/scratchpad/rs_${1:t:r}_$2_$3.txt
RSEL=$2 ROUTE_SECONDS=$3 ./rs < $B/$1 > $o 2>/dev/null
echo "$1 $2 $3 $($SC $B/$1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
