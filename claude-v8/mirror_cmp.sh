#!/bin/bash
# usage: mirror_cmp.sh SEED bin1 bin2 ...  -> per-case scores on benchmarks/mirror + totals
D=/private/tmp/claude-501/s/616620035818/scratchpad/mir; mkdir -p $D
SEED=$1; shift; BINS=("$@"); declare -a tot; for i in "${!BINS[@]}"; do tot[$i]=0; done
for f in benchmarks/mirror/t*.in; do
  b=$(basename $f .in); printf "%-5s" $b
  for i in "${!BINS[@]}"; do (ROUTE_SEED=$SEED ${BINS[$i]} < $f > $D/$b-$i.out 2>/dev/null) & done; wait
  for i in "${!BINS[@]}"; do v=$(./bin/local_scorer $f $D/$b-$i.out | tail -1 | grep -o '[0-9.]*$'); printf " %8.4f" $v; tot[$i]=$(echo "${tot[$i]}+$v"|bc); done; echo
done
printf "%-5s" SUM; for i in "${!BINS[@]}"; do printf " %8.3f" ${tot[$i]}; done; echo
