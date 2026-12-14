#!/bin/bash
# q.sh TAG "A-spec" "B-spec" SEEDS SET : paired runs (B = reference usually), summary per family-set; SET = SP|PR|WN|M7|explicit files
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8; M=$F/../benchmarks/mirror7
case $5 in
 SP) S="$M/t10.in $M/t23.in $(ls $F/fam/inst/s*.in)";;
 PR) S="$M/t05.in $M/t08.in $M/t12.in $M/t18.in $M/t21.in $M/t25.in $(ls $F/retune/inst/m*.in)";;
 WN) S="$M/t03.in $M/t04.in $M/t09.in $M/t16.in $M/t17.in $M/t22.in $(ls $F/win/inst/w*.in)";;
 DN) S="$M/t01.in $M/t02.in $M/t11.in $M/t14.in $M/t15.in $M/t24.in $(ls $F/retune/inst/d*.in)";;
 M7) S="$(ls $M/t*.in)";;
 *) S="$5";;
esac
python3 $F/fspec/pair.py $1 "$2" "$3" $4 $S && python3 $F/fspec/st.py $F/fspec/res/$1.txt | tee -a $F/fspec/res/summary.txt
