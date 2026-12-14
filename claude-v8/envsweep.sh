#!/bin/bash
# envsweep.sh BIN "seeds" "ENV1" "ENV2" ...   (ENV like "ROUTE_FINISH_SECONDS=1.2 ROUTE_EPOCH=0.8")
D=/private/tmp/claude-501/s/616620035818/scratchpad/env; mkdir -p $D
BIN=$1; SEEDS=($2); shift 2; CFG=("$@")
jobs=(); for f in benchmarks/mirror/t*.in; do for s in "${SEEDS[@]}"; do for i in "${!CFG[@]}"; do jobs+=("$f $s $i"); done; done; done
printf "%s\n" "${jobs[@]}" | xargs -P 7 -L1 bash -c 'f=$0; s=$1; i=$2; C=("'"${CFG[0]}"'" "'"${CFG[1]}"'" "'"${CFG[2]}"'" "'"${CFG[3]}"'" "'"${CFG[4]}"'"); env ${C[$i]} ROUTE_SEED=$s '$BIN' < $f > '$D'/$(basename $f .in)-$s-$i.out 2>/dev/null'
for i in "${!CFG[@]}"; do t=0; for f in benchmarks/mirror/t*.in; do for s in "${SEEDS[@]}"; do v=$(./bin/local_scorer $f $D/$(basename $f .in)-$s-$i.out | tail -1 | grep -o '[0-9.]*$'); t=$(echo "$t+$v"|bc); done; done; echo "[${CFG[$i]}] mean total $(echo "scale=3;$t/${#SEEDS[@]}"|bc)"; done
