#!/bin/bash
# tab.sh SETDIR/TEST SEED CLOCKA CLOCKMAIN CLOCKTAIL TAILFRAC [BIN] : arm A = one run at CLOCKA; arm B = run at CLOCKMAIN, then re-solve of the
# last TAILFRAC of the order as an exact sub-instance at CLOCKTAIL, keep the better. (ROUTE_CLOCK is a slowdown factor: time ~ 4.75/clock.)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; t=$1; s=$2; BIN=${7:-claude-v8/sp11/bins/v_m5}
d=/private/tmp/claude-501/s/186097679983/scratchpad/tab.$(echo $t | tr '/' '_').$s.$$; mkdir -p $d
ROUTE_CLOCK=$3 ROUTE_SEED=$s $BIN < benchmarks/$t.in > $d/a.out 2>/dev/null
ROUTE_CLOCK=$4 ROUTE_SEED=$s $BIN < benchmarks/$t.in > $d/h.out 2>/dev/null
python3 claude-v8/tail/sub.py make benchmarks/$t.in $d/h.out $6 $d/s.in
ROUTE_CLOCK=$5 ROUTE_SEED=$s $BIN < $d/s.in > $d/s.out 2>/dev/null
python3 claude-v8/tail/sub.py splice benchmarks/$t.in $d/h.out $6 $d/s.out $d/b.out 2>/dev/null
a=$(./bin/local_scorer benchmarks/$t.in $d/a.out | awk '/points/{print $2}')
h=$(./bin/local_scorer benchmarks/$t.in $d/h.out | awk '/points/{print $2}')
b=$(./bin/local_scorer benchmarks/$t.in $d/b.out 2>/dev/null | awk '/points/{print $2}')
echo "$t s$s A $a main $h tail ${b:-0}"
rm -rf $d
