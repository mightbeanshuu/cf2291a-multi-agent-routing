#!/bin/bash
# fair.sh TEST SEED FRAC : arm A = champion full time; arm B = champion half time + suffix re-solve half time. Prints both scores.
cd "$(dirname "$0")/.."; t=$1; s=$2; fr=$3; d=tail/f.$t.$s.$fr; mkdir -p $d
( ROUTE_CLOCK=2.55 ROUTE_SEED=$s frag/bin/k1clk < ../benchmarks/mirror7/$t.in > $d/a.out 2>/dev/null ) &
( ROUTE_CLOCK=5.1 ROUTE_SEED=$s frag/bin/k1clk < ../benchmarks/mirror7/$t.in > $d/h.out 2>/dev/null
  python3 tail/sub.py make ../benchmarks/mirror7/$t.in $d/h.out $fr $d/s.in
  ROUTE_CLOCK=5.1 ROUTE_SEED=$s frag/bin/k1clk < $d/s.in > $d/s.out 2>/dev/null
  python3 tail/sub.py splice ../benchmarks/mirror7/$t.in $d/h.out $fr $d/s.out $d/b.out ) &
wait
a=$(../bin/local_scorer ../benchmarks/mirror7/$t.in $d/a.out | awk '/points/{print $2}')
h=$(../bin/local_scorer ../benchmarks/mirror7/$t.in $d/h.out | awk '/points/{print $2}')
b=$(../bin/local_scorer ../benchmarks/mirror7/$t.in $d/b.out | awk '/valid|points/{printf "%s ",$2}')
echo "$t s$s fr$fr full $a half $h half+suffix $b"
rm -rf $d
