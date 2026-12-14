#!/bin/bash
# scr1.sh CFG INST W : CFG like "X_H0=0.5,X_L0=1"
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
c=$1;i=$2;w=$3;o=scr/${i}_${c//[=,]/_}_$w.out
env ${c//,/ } ROUTE_FIXW=$w ${BIN:-./hvi} < inst/$i.in > $o 2>/dev/null
echo "$c $i $w $(../../bin/local_scorer inst/$i.in $o | tail -1 | grep -o '[0-9.]*$')"
