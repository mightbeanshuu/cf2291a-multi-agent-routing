#!/bin/bash
# valid.sh BIN : run BIN on every benchmarks/*.in (2 at a time), print validity + points + wall time
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; T=/private/tmp/claude-501/s/186097679983/scratchpad; B=$1
one(){ b=$(basename $1 .in); s=$(date +%s.%N 2>/dev/null || python3 -c 'import time;print(time.time())'); t0=$(python3 -c 'import time;print(time.time())'); $B < $1 > $T/$b.out 2>/dev/null; t1=$(python3 -c 'import time;print(time.time())'); echo "$b $(./bin/local_scorer $1 $T/$b.out | grep -E 'valid|points' | tr '\n' ' ') time $(python3 -c "print(round($t1-$t0,2))")"; rm -f $T/$b.out; }
export -f one; export B T
ls benchmarks/*.in | xargs -P 2 -n 1 bash -c 'one $0'
