#!/bin/bash
# fx.sh BIN : run a FIXW binary on the 8 copies; print per-instance peak MB, beam time, PROF line, hash list
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
for i in ${INSTS:-mirror9/t01 mirror9/t03 mirror9/t11 mirror9/t15 mirror9/t17 mirror9/t21 lp16/s10a ms7e/t10_e1}; do
  f=$R/benchmarks/$i.in
  e=$( { ROUTE_SECONDS=1.85 /usr/bin/time -l $1 < $f > /dev/null; } 2>&1 )
  mb=$(echo "$e" | awk '/maximum resident/{printf "%.1f",$1/1048576}')
  t=$(echo "$e" | awk '/^FBT/{print $2}')
  pf=$(echo "$e" | grep '^PROF' | cut -d' ' -f2-)
  h=$(echo "$e" | awk '/^FB /{printf "%s,",substr($3,1,8)}')
  echo "$i MB=$mb T=$t [$pf] $h"
done
