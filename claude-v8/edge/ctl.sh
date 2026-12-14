#!/bin/bash
# control: more base seeds on parents (5-8), more wide seeds (3,4) on parents and edge copies; appends to ctl.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; E=claude-v8/edge
for t in m9s/t01 m9s/t17 sp11/t10; do nm=p$(basename $t); [ $nm = pt10 ] && nm=p10
 for s in 5 6 7 8; do echo "$s"; done | xargs -P 2 -I{} bash -c "echo \"base $t s{} \$($E/run1.sh $E/bins/base benchmarks/$t.in {} 2.55 $E/ord/$nm.b.{})\"" >> $E/ctl.txt; done
for s in 3 4; do
 for pr in "m9s/t01 pt01" "lp16/t01a t01a" "m9s/t17 pt17" "lp16/t17a t17a" "sp11/t10 p10" "lp16/s10a s10a"; do set -- $pr
  echo "wide.3 $1 s$s $($E/run1.sh $E/bins/wide benchmarks/$1.in $s 0.3 $E/ord/$2.w3.$s)" >> $E/ctl.txt; done; done
echo DONE >> $E/ctl.txt
