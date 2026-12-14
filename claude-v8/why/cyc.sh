#!/bin/bash
# cyc.sh TEST ROUNDS LSSEC T0LIST(comma, one per worker) [extra env] : iterated warm annealing. each round: one lsx walk per worker from the pool-best; results go to the pool.
W=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/why
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; rounds=$2; ls=$3; t0s=$(echo $4 | tr ',' ' '); shift 4
for r in $(seq 1 $rounds); do
  b=$(sort -rn $S/pool/$t/index.txt | head -1 | cut -d' ' -f2); w=0
  for t0 in $t0s; do w=$((w+1)); $W/pol.sh $t $b $ls $t0 $((r*100+w+$$)) "$@" & done > $S/cyc_$$.tmp; wait
  echo "round $r from $b : $(awk '{printf "%s=%s ", $2, $NF}' $S/cyc_$$.tmp) best $(sort -rn $S/pool/$t/index.txt | head -1)"
done; rm -f $S/cyc_$$.tmp
