#!/bin/bash
# m1.sh INST TAG WIDTH  (env passed)  -> merged/<inst>_<tag>.out, log line
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; D=$R/claude-v8/eax; t=$(echo $1 | tr / _); mkdir -p $D/merged
$D/mrg $3 $D/par/$t/*.out < $R/benchmarks/$1.in > $D/merged/${t}_$2.out 2> $D/merged/${t}_$2.err
echo "$1 $2 $(grep K= $D/merged/${t}_$2.err)"
