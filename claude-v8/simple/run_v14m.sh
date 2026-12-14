#!/bin/bash
# run v14m on t01..t25, 2 at a time, record wall time and score
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
D=claude-v8/simple/out_v14m
one(){ t=$1; s=$(date +%s.%N 2>/dev/null || python3 -c 'import time;print(time.time())'); 
  /usr/bin/time -p claude-v8/simple/v14m < benchmarks/mirror7/$t.in > $D/$t.out 2> $D/$t.err
  sc=$(./bin/local_scorer benchmarks/mirror7/$t.in $D/$t.out | tail -1 | awk '{print $NF}')
  echo "$t $sc $(grep real $D/$t.err | awk '{print $2}')" > $D/$t.res; }
export -f one; export D
printf "t%02d\n" $(seq 1 25) | xargs -P 2 -I{} bash -c 'one {}'
cat $D/*.res
