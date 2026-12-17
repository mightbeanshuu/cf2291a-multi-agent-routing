#!/bin/bash
# gh.sh INST : W1 beam with ghost H = w16 answer forced alive, L = w1 answer tracked; log logs/<b>.glog
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; D=$ROOT/claude-v8/construct
b=$1; read lam g W i <<< "$(grep "^$b " $D/params.txt | awk '{print $2, $3, $4, $5}')"
H=${HREF:-w16}
env ROUTE_SECONDS=1.85 ROUTE_SEED=1 CW=$W CLAM=$lam CG=$g GREF=$D/ref/${b}_$H.out GREFL=$D/ref/${b}_w1.out GLOG=$D/logs/${b}_$H${GSUF}.glog ${BIN:-$D/dg} < $ROOT/$i.in > $D/ref/${b}_gh$H.out 2>/dev/null
echo "$b ghost-run $($ROOT/bin/local_scorer $ROOT/$i.in $D/ref/${b}_gh$H.out | grep points) same_as_w1=$(cmp -s $D/ref/${b}_gh$H.out $D/ref/${b}_w1.out && echo yes || echo no) $(grep -c LOST $D/logs/${b}_$H${GSUF}.glog) lost-lines"
