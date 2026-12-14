#!/bin/zsh
# usage: run_matrix.sh MODE  -> writes results/MODE.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ejc
B=../../benchmarks; MODE=$1; mkdir -p results out
OUTF=results/$MODE.txt; : > $OUTF
for f in lpd10/t15a lpd10/t01a ms7e/t10_e1 ms7e/t23_e1 nowin/a01 nowin/a15; do
  nm=$(echo $f|tr / _)
  for st in 1.85 4.7 smith; do
    if [ $st = smith ]; then S=smith; else S=starts/${nm}_$st.out; fi
    if [ $MODE = A ]; then res=$(./ejc $B/$f.in $S out/${nm}_${st}_A.out A 30 1 8 8 30 200 2>/dev/null);
    else res=$(REPAIR=2 BRB=4,3,2,1 ./ejc $B/$f.in $S out/${nm}_${st}_B.out B 30 1 6 8 30 0 2>/dev/null); fi
    sc=$(../../bin/local_scorer $B/$f.in out/${nm}_${st}_$MODE.out | grep points)
    echo "== $nm $st $MODE | scorer $sc" >> $OUTF; echo "$res" >> $OUTF
  done
done
echo DONE >> $OUTF
