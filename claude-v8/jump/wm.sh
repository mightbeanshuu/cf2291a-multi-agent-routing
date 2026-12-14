#!/bin/zsh
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer; CH=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/band/bd
o=/private/tmp/claude-501/s/186097679983/scratchpad/wm_${1:t:r}_$2.txt
if [[ $2 == def ]]; then ROUTE_SECONDS=1.85 /usr/bin/time -l $CH < $B/$1 > $o 2> $o.e; else WMAX=$2 ROUTE_SECONDS=1.85 /usr/bin/time -l $CH < $B/$1 > $o 2> $o.e; fi
echo "$1 $2 $($SC $B/$1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2) $(grep 'maximum resident' $o.e | awk '{printf "%.0fMB",$1/1048576}')"
