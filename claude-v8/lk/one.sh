#!/bin/bash
# one.sh NAME INST SEED BIN ENVS...
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; f=$2; seed=$3; bin=$4; shift 4
case $f in m9:*) inst=benchmarks/mirror9/${f#m9:}.in; k=m9_${f#m9:};; *) inst=benchmarks/lp16/$f.in; k=$f;; esac
o=claude-v8/lk/out/$name/${f/:/_}_s$seed
init=""
if [ -n "$POLISH" ]; then
  case $f in m9:*) init=claude-v8/twin/champ/${k}_s1.ord;; *) init=claude-v8/canneal/champ/lp16_${f}_s1_c2.55.ord;; esac
  [ "$POLISH" = splice ] && init=claude-v8/splice/ord/$f.1
fi
if [ -n "$init" ]; then env "$@" TW_SEED=$seed TW_INIT=$init $bin < $inst > $o.out 2> $o.err
else env "$@" TW_SEED=$seed $bin < $inst > $o.out 2> $o.err; fi
./bin/local_scorer $inst $o.out | tail -1 | awk '{print $2}' > $o.score
