#!/bin/bash
# diag.sh NAME_A NAME_B tests... : run bin/A.d and bin/B.d concurrently at 4.75 s seed 1; print FBW lines (rd Wm Wavg secs) + score
cd "$(dirname "$0")"; A=$1; B=$2; shift 2; mkdir -p out/diag
for t in "$@"; do f=../../benchmarks/mirror7/$t.in; [ -f $f ] || f=$t
 n=$(basename $f .in)
 ROUTE_SECONDS=${SECS:-4.75} ROUTE_SEED=${SEED:-1} ./bin/$A.d < $f > out/diag/$n.a 2> out/diag/$n.a.e & ROUTE_SECONDS=${SECS:-4.75} ROUTE_SEED=${SEED:-1} ./bin/$B.d < $f > out/diag/$n.b 2> out/diag/$n.b.e; wait
 sa=$(../../bin/local_scorer $f out/diag/$n.a | tail -1 | grep -o '[0-9.]*$'); sb=$(../../bin/local_scorer $f out/diag/$n.b | tail -1 | grep -o '[0-9.]*$')
 echo "$n A: $(grep ^FBW out/diag/$n.a.e | tr '\n' ' ') $sa | B: $(grep ^FBW out/diag/$n.b.e | tr '\n' ' ') $sb"
done
