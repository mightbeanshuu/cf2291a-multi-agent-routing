#!/bin/bash
# cw.sh INST W TAG [ENV=V ...]: pinned-width beam (raw beam output) with lam/Gest pinned from params.txt; writes ref/<b>_<TAG>.out
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; D=$ROOT/claude-v8/construct
i=$1; W=$2; tag=$3; shift 3; b=$(basename $i)
read lam g <<< "$(grep "^$b " $D/params.txt | awk '{print $2, $3}')"
st=$(date +%s.%N)
env ROUTE_SECONDS=1.85 ROUTE_SEED=1 CW=$W CLAM=$lam CG=$g "$@" ${BIN:-$D/dg} < $ROOT/$i.in > $D/ref/${b}_$tag.out 2>/dev/null
en=$(date +%s.%N)
echo "$b $tag W=$W $(echo "$en - $st" | bc | cut -c1-6)s $($ROOT/bin/local_scorer $ROOT/$i.in $D/ref/${b}_$tag.out | grep points)"
