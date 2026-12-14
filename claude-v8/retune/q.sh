#!/bin/bash
# q.sh QUEUEFILE : runs lines "TAG|Aspec|Bspec|seeds|set" sequentially (2 procs at a time via pair.py), prints summary per line
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/retune; M=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks/mirror7
set_files(){ case $1 in
 ORD) for t in 01 02 03 04 05 08 09 11 12 14 15 16 17 18 21 22 25; do echo $M/t$t.in; done;;
 SP) echo $M/t10.in $M/t23.in;;
 CLU) echo $M/t06.in $M/t19.in;;
 M7) ls $M/t*.in;;
 *) eval echo $1;;
 esac; }
while IFS='|' read tag a b seeds set; do [ -z "$tag" ] && continue; [[ $tag == \#* ]] && continue
 [ -f $F/res/$tag.txt ] && { echo "skip $tag"; continue; }
 python3 $F/pair.py $tag "$a" "$b" $seeds $(set_files "$set")
 python3 $F/st.py $F/res/$tag.txt | tee -a $F/res/summary.txt
done < $1
