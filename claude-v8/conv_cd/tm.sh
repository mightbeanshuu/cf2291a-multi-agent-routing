#!/bin/bash
# tm.sh REPS "bins" "insts" [HBIT] : min user time over REPS interleaved runs at fixed iterations
cd "$(dirname "$0")"; R=$1; B=$2; I=$3; H=${4:-12000000}; SP=/private/tmp/claude-501/s/849706899537/scratchpad
for i in $I; do for b in $B; do echo -n > $SP/tm_${b}_$i.txt; done; done
for r in $(seq $R); do for i in $I; do for b in $B; do
 /usr/bin/time -p env HBIT=$H ROUTE_SECONDS=100 ROUTE_SEED=1 bin/$b < ../deep2/inst/$i.in > /dev/null 2> $SP/tt_$b.txt; grep user $SP/tt_$b.txt | awk '{print $2}' >> $SP/tm_${b}_$i.txt
done; done; done
for i in $I; do echo -n "$i:"; for b in $B; do echo -n " $b $(sort -n $SP/tm_${b}_$i.txt | head -1)"; done; echo; done
