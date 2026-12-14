#!/bin/bash
# run.sh TAG "Bspec" SEEDS SET(M7|HOLD) : A = base (fb, feedback off)
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8; M=$F/../benchmarks/mirror7
case $4 in
 M7) I=$(for t in 01 02 03 04 05 08 09 10 11 12 14 15 16 17 18 21 22 23 25; do echo $M/t$t.in; done);;
 HOLD) I="$(ls $F/retune/inst/d*.in $F/retune/inst/m*.in $F/win/inst/w*.in $F/fam/inst/s*.in)";;
esac
python3 $F/apfb/pair.py $1 "fb" "$2" $3 $I
echo "== $1 ($2, seeds $3, $4)"; python3 $F/apfb/fam.py $F/apfb/res/$1.txt
