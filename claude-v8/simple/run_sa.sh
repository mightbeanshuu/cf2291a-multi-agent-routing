#!/bin/bash
# usage: run_sa.sh TAG [tests...]   (env SA_* passed through); 2 parallel
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
TAG=$1; shift
D=claude-v8/simple/out_$TAG; mkdir -p $D
TESTS="$@"; [ -z "$TESTS" ] && TESTS=$(printf "t%02d " $(seq 1 25))
one(){ t=$1
  claude-v8/simple/sa < benchmarks/mirror7/$t.in > $D/$t.out 2> $D/$t.err
  sc=$(./bin/local_scorer benchmarks/mirror7/$t.in $D/$t.out | tail -1 | awk '{print $NF}')
  echo "$t $sc $(cat $D/$t.err)" > $D/$t.res; }
export -f one; export D
for t in $TESTS; do echo $t; done | xargs -P 2 -I{} bash -c 'one {}'
for t in $TESTS; do cat $D/$t.res; done
