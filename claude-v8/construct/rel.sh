#!/bin/bash
# rel.sh INST [SECS] [SEED] [BIN]: one run with DIAG, prints score and beam params
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; R=/private/tmp/claude-501/s/849706899537/scratchpad/cruns
i=$1; s=${2:-1.85}; sd=${3:-1}; bin=${4:-$ROOT/claude-v8/construct/dg}; b=$(basename $i)_${s}_$sd
ROUTE_SECONDS=$s ROUTE_SEED=$sd DIAG=1 $bin < $ROOT/$i.in > $R/rel_$b.out 2> $R/rel_$b.err
echo "$b $($ROOT/bin/local_scorer $ROOT/$i.in $R/rel_$b.out | grep points) $(grep -E '^RD' $R/rel_$b.err | tr '\n' ' ')"
