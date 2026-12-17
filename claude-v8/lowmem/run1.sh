#!/bin/bash
# run1.sh BIN [extra env] : run BIN on the 8 measurement copies at ROUTE_SECONDS=1.85, print peak RSS MB, FBW lines, points
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
SP=/private/tmp/claude-501/s/849706899537/scratchpad/lowmem; mkdir -p $SP
B=$1
for i in mirror9/t01 mirror9/t03 mirror9/t11 mirror9/t15 mirror9/t17 mirror9/t21 lp16/s10a ms7e/t10_e1; do
  f=$R/benchmarks/$i.in; o=$SP/$(basename $B)_$(echo $i|tr / _).out
  e=$( { ROUTE_SECONDS=${SECS:-1.85} /usr/bin/time -l $B < $f > $o; } 2>&1 )
  mb=$(echo "$e" | awk '/maximum resident/{printf "%.1f",$1/1048576}')
  fbw=$(echo "$e" | grep '^FBW' | awk '{printf "%s/%s ",$3,$4}')
  pts=$($R/bin/local_scorer $f $o | awk '/points:/{print $2}')
  echo "$i MB=$mb pts=$pts W(alloc/avg)=$fbw"
done
