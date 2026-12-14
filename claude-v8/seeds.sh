#!/bin/bash
# seeds.sh "case1 case2 ..." "seeds" bin1 bin2 ... -> mean per case per bin
D=/private/tmp/claude-501/s/616620035818/scratchpad/sd; mkdir -p $D
CASES=($1); SEEDS=($2); shift 2; BINS=("$@")
jobs=(); for c in "${CASES[@]}"; do for s in "${SEEDS[@]}"; do for i in "${!BINS[@]}"; do jobs+=("$c $s $i"); done; done; done
printf "%s\n" "${jobs[@]}" | xargs -P 8 -L1 bash -c 'c=$0; s=$1; i=$2; B=('"${BINS[*]}"'); ROUTE_SEED=$s ${B[$i]} < benchmarks/mirror/$c.in > '$D'/$c-$s-$i.out 2>/dev/null'
declare -a tot; for i in "${!BINS[@]}"; do tot[$i]=0; done
for c in "${CASES[@]}"; do printf "%-5s" $c; for i in "${!BINS[@]}"; do m=$(for s in "${SEEDS[@]}"; do ./bin/local_scorer benchmarks/mirror/$c.in $D/$c-$s-$i.out | tail -1 | grep -o '[0-9.]*$'; done | awk '{t+=$1}END{printf "%.4f",t/NR}'); printf " %9s" $m; tot[$i]=$(echo "${tot[$i]}+$m"|bc); done; echo; done
printf "%-5s" SUM; for i in "${!BINS[@]}"; do printf " %9s" ${tot[$i]}; done; echo
