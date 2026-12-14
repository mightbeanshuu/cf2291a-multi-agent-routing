#!/bin/bash
# usage: fx/ab.sh BIN TAG "tests" "seeds" ENV_A ENV_B -> paired concurrent A/B at default time
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
BIN=$1; TAG=$2; T=$3; SD=$4; EA=$5; EB=$6; D=claude-v8/fx/out/$TAG; mkdir -p $D
SC(){ ./bin/local_scorer $1 $2 | tail -1 | grep -o '[0-9.]*$'; }
for sd in $SD; do for t in $T; do f=benchmarks/mirror7/$t.in
 env $EA ROUTE_SEED=$sd $BIN < $f > $D/${t}_${sd}_A.out 2>/dev/null &
 env $EB ROUTE_SEED=$sd $BIN < $f > $D/${t}_${sd}_B.out 2>/dev/null &
 wait; a=$(SC $f $D/${t}_${sd}_A.out); b=$(SC $f $D/${t}_${sd}_B.out)
 echo "$t $sd $a $b $(python3 -c "print('%+.3f'%(($b/$a-1)*100))")"
done; done | tee claude-v8/fx/res_$TAG.txt
awk '{s+=$5;n++} END{printf "mean %+.3f%% over %d pairs\n",s/n,n}' claude-v8/fx/res_$TAG.txt
