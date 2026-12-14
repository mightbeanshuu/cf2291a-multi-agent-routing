#!/bin/bash
# usage: llm/polish.sh BIN TAG [SECONDS]  -> runs BIN INST ORDER on blocksa/out/*_375_*.out (2 at a time), res/TAG.txt: set case seed s375 s475 spol
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
L=claude-v8/llm; O=claude-v8/blocksa/out; BIN=$1; TAG=$2; SEC=${3:-1.0}; mkdir -p $L/res $L/pol/$TAG
SC(){ ./bin/local_scorer $1 $2 | tail -1 | grep -o '[0-9.]*$'; }
one(){ s=$1 c=$2 sd=$3; POLISH_SECONDS=$SEC POLISH_SEED=$sd $BIN benchmarks/$s/$c.in $O/${s}_${c}_375_$sd.out > $L/pol/$TAG/${s}_${c}_$sd.out 2> $L/pol/$TAG/${s}_${c}_$sd.err; }
jobs=(); for sd in 1 2; do for s in mirror7 sparse5 clu1; do for f in benchmarks/$s/t*.in; do jobs+=("$s $(basename $f .in) $sd"); done; done; done
i=0; while [ $i -lt ${#jobs[@]} ]; do one ${jobs[$i]} & i=$((i+1)); [ $i -lt ${#jobs[@]} ] && { one ${jobs[$i]} & }; i=$((i+1)); wait; done
for j in "${jobs[@]}"; do set -- $j; f=benchmarks/$1/$2.in
  echo "$1 $2 $3 $(SC $f $O/$1_$2_375_$3.out) $(SC $f $O/$1_$2_475_$3.out) $(SC $f $L/pol/$TAG/$1_$2_$3.out)"; done > $L/res/$TAG.txt
python3 claude-v8/blocksa/summ.py $L/res/$TAG.txt
awk '$6==""||$6==0{print "INVALID/ZERO:",$0}' $L/res/$TAG.txt | head
