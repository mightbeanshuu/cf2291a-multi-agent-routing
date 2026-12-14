#!/bin/bash
# usage: polish.sh TAG [env assignments...]  -> runs bsa on out/*_375_*.out (2 at a time), writes res/TAG.txt: set case seed s375 s475 spol + stderr stats
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
B=claude-v8/blocksa; TAG=$1; shift; mkdir -p $B/res $B/pol/$TAG
SC(){ ./bin/local_scorer $1 $2 | tail -1 | grep -o '[0-9.]*$'; }
run(){ local set=$1 c=$2 seed=$3; local f=benchmarks/$set/$c.in
  env "$@" BSA_SEED=$seed $B/bsa $f $B/out/${set}_${c}_375_$seed.out > $B/pol/$TAG/${set}_${c}_$seed.out 2> $B/pol/$TAG/${set}_${c}_$seed.err; }
jobs=()
for seed in 1 2; do for set in mirror7 sparse5 clu1; do for f in benchmarks/$set/t*.in; do jobs+=("$set $(basename $f .in) $seed"); done; done; done
i=0; while [ $i -lt ${#jobs[@]} ]; do
  set -- ${jobs[$i]}; (cd . ; s=$1 c=$2 sd=$3; f=benchmarks/$s/$c.in; env $ENVS BSA_SEED=$sd $B/bsa $f $B/out/${s}_${c}_375_$sd.out > $B/pol/$TAG/${s}_${c}_$sd.out 2> $B/pol/$TAG/${s}_${c}_$sd.err) &
  i=$((i+1)); if [ $i -lt ${#jobs[@]} ]; then set -- ${jobs[$i]}; (s=$1 c=$2 sd=$3; f=benchmarks/$s/$c.in; env $ENVS BSA_SEED=$sd $B/bsa $f $B/out/${s}_${c}_375_$sd.out > $B/pol/$TAG/${s}_${c}_$sd.out 2> $B/pol/$TAG/${s}_${c}_$sd.err) & fi
  i=$((i+1)); wait
done
for j in "${jobs[@]}"; do set -- $j; f=benchmarks/$1/$2.in
  echo "$1 $2 $3 $(SC $f $B/out/$1_$2_375_$3.out) $(SC $f $B/out/$1_$2_475_$3.out) $(SC $f $B/pol/$TAG/$1_$2_$3.out)"; done > $B/res/$TAG.txt
