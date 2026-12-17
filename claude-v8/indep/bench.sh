#!/bin/bash
# usage: bench.sh BIN TAG SEEDS  -> results/TAG.tsv  (family name seed points time)
D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/indep
BIN=$1; TAG=$2; SEEDS=${3:-"1 2 3"}; SECS=${SECS:-1.85}
mkdir -p $D/results $D/out/$TAG
jobs=()
while read fam name path; do for s in $SEEDS; do echo "$fam $name $path $s"; done; done < ${LIST:-$D/list.txt} > $D/out/$TAG/jobs
run1() { fam=$1; name=$2; path=$3; s=$4
  o=$D/out/$TAG/$name.$s.out
  t0=$(python3 -c 'import time;print(time.time())')
  ROUTE_SECONDS=$SECS ROUTE_SEED=$s INDEP_SECONDS=$SECS INDEP_SEED=$s $BIN < $path > $o 2>/dev/null
  t1=$(python3 -c 'import time;print(time.time())')
  p=$(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $path $o | awk '/points/{print $2}')
  echo -e "$fam\t$name\t$s\t$p\t$(python3 -c "print(round($t1-$t0,2))")"
}
export -f run1; export D TAG BIN SECS
cat $D/out/$TAG/jobs | xargs -P 3 -L 1 bash -c 'run1 $0 $1 $2 $3' > $D/results/$TAG.tsv
echo done $TAG
