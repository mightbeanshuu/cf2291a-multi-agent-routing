#!/bin/bash
# frc.sh INST PREFIXFILE [K] -> "inst file score"
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/rollout
D=/private/tmp/claude-501/s/186097679983/scratchpad;o=$D/frc_$$.out
ROUTE_PFALL=1 ROUTE_PFFILE=$2 ROUTE_PFK=${3:-.1} ROUTE_PFDIAG=1 ./pf < sets/${SET:-sp}/$1.in > $o 2>$D/frc_$$.err
echo "$1 ${2##*/} ${3:-.1} $(../../bin/local_scorer sets/${SET:-sp}/$1.in $o | tail -1 | grep -o '[0-9.]*$') $(grep MAIN $D/frc_$$.err|tr '\n' ' ')";rm -f $o $D/frc_$$.err
