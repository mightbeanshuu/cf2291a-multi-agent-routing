#!/bin/bash
# tr.sh INST ORACLE_ORDER SEED OUT_PREFIX [BIN] : run k1tr with oracle; writes OUT_PREFIX.out (beam result) and OUT_PREFIX.tr (TR/IN lines only)
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
cd $ROOT; bin=${5:-claude-v8/orc/k1tr}
ROUTE_ORACLE=$2 ROUTE_SEED=$3 ROUTE_CLOCK=2.55 $bin < $1 > $4.out 2> $4.err
grep -E "^(TR|IN) " $4.err > $4.tr; rm -f $4.err
echo "$(./bin/local_scorer $1 $4.out | tail -1) (beam result with oracle forced) ; oracle $(./bin/local_scorer $1 $2 | tail -1)"
