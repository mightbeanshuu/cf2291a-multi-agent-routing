#!/bin/bash
# tr.sh INSTFILE ORACLE ORDER2 SEED OUTPREFIX [BIN] [TR_BM] : shadow trace; writes PREFIX.tr (CALL/SH/BM lines) ; prints beam result
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
bin=${6:-claude-v8/edge/bins/tr}
TR_BM=${7:-0} ROUTE_ORACLE=$2 ROUTE_ORACLE2=$3 ROUTE_SEED=$4 ROUTE_CLOCK=2.55 $bin < $1 > $5.out 2> $5.err
grep -E "^(CALL|SH|BM) " $5.err > $5.tr; rm -f $5.err
echo "beam result $(./bin/local_scorer $1 $5.out | tail -1) ; oracle $(./bin/local_scorer $1 $2 | tail -1) ; order2 $(./bin/local_scorer $1 $3 | tail -1)"
