#!/bin/bash
# one.sh NAME INST SEED BIN ENVS...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; f=$2; seed=$3; bin=$4; shift 4
case $f in m9:*) inst=benchmarks/mirror9/${f#m9:}.in;; *) inst=benchmarks/lp16/$f.in;; esac
o=claude-v8/twin/out/$name/${f/:/_}_s$seed
env "$@" TW_SEED=$seed $bin < $inst > $o.out 2> $o.err
./bin/local_scorer $inst $o.out | tail -1 | awk '{print $2}' > $o.score
