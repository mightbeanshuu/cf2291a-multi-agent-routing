#!/bin/bash
# trall.sh NAME INSTFILE SEED [BIN] : multi-shadow trace, oracles = NAME.w* , F = NAME.b.1-8 ; writes ord/NAME.M<seed>.tr ; prints nO
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; E=claude-v8/edge
O=$(ls $E/ord/$1.w* | tr '\n' ','); F=$(ls $E/ord/$1.b.* | tr '\n' ','); nO=$(ls $E/ord/$1.w* | wc -l)
TR_BM=10 ROUTE_ORACLE=$O ROUTE_ORACLE2=$F ROUTE_SEED=$3 ROUTE_CLOCK=2.55 ${4:-$E/bins/tr} < $2 > $E/ord/$1.M$3.out 2> $E/ord/$1.M$3.err
grep -E "^(CALL|SH|BM) " $E/ord/$1.M$3.err > $E/ord/$1.M$3.tr; rm -f $E/ord/$1.M$3.err
echo "$1 seed $3 nO $nO beam $(./bin/local_scorer $2 $E/ord/$1.M$3.out | tail -1)"; rm -f $E/ord/$1.M$3.out
