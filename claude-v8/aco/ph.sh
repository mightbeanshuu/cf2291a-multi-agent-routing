#!/bin/zsh
# ph.sh FILE ARM(R_B) TIME
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
r=${2%_*}; b=${2#*_}; o=/private/tmp/claude-501/s/186097679983/scratchpad/ph_${1:t:r}_$2_$3.txt
PH_R=$r PH_B=$b ROUTE_SECONDS=$3 ./aco < $B/$1 > $o 2>/dev/null
echo "$1 $2 $3 $($SC $B/$1 $o | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
