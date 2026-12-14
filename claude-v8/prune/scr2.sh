#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
c=$1;i=$2;w=$3;o=scr/${i}_${c//[=,]/_}_$w.out
t=$( { env ${c//,/ } ROUTE_FIXW=$w ${BIN:-./hvi} < inst/$i.in > $o; } 2>&1 | grep FBT | awk '{print $2}')
echo "${c}@$w $i $w $(../../bin/local_scorer inst/$i.in $o | tail -1 | grep -o '[0-9.]*$') $t"
