#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/prune
B=${BIN:-./instb}; ROUTE_FIXW=$3 ROUTE_TARGET=best/$2.out $B < inst/$1.in > tr/$1_$2_W$3.out 2> tr/$1_$2_W$3.log; echo "$1 $2 W$3 beam=$(../../bin/local_scorer inst/$1.in tr/$1_$2_W$3.out | tail -1 | grep -o '[0-9.]*$')"
