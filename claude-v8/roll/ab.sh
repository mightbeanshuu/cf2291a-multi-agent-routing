#!/bin/bash
# ab.sh TAG "ENV_A" "ENV_B" INSTANCES... : same-time pairs (A and B launched together), prints per-instance points
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
R=$D/claude-v8/roll
tag=$1; ea=$2; eb=$3; shift 3
mkdir -p $R/ab/$tag
for f in "$@"; do
  b=$(basename $f .in)
  env $ea $R/lrr < $f > $R/ab/$tag/$b.A.out 2>/dev/null &
  env $eb $R/lrr < $f > $R/ab/$tag/$b.B.out 2>/dev/null &
  wait
  pa=$($D/bin/local_scorer $f $R/ab/$tag/$b.A.out | grep points | awk '{print $2}')
  pb=$($D/bin/local_scorer $f $R/ab/$tag/$b.B.out | grep points | awk '{print $2}')
  echo "$b $pa $pb"
done
