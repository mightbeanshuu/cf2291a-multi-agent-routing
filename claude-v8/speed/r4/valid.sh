#!/bin/bash
# valid.sh BIN : run BIN at ROUTE_SECONDS=1 on all benchmarks/*.in (2 at a time), score with local_scorer, report invalid ones
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; B=$1; O=/private/tmp/claude-501/s/186097679983/scratchpad/valid_$(basename $B); mkdir -p $O; bad=0; n=0
run(){ ROUTE_SECONDS=1 $B < $1 > $O/$(basename $1 .in).out 2>/dev/null; }
L=($F/benchmarks/*.in); for ((i=0;i<${#L[@]};i+=2)); do run ${L[i]} & [ -n "${L[i+1]}" ] && run ${L[i+1]} & wait; done
for f in ${L[@]}; do n=$((n+1)); r=$($F/bin/local_scorer $f $O/$(basename $f .in).out 2>&1 | head -1); echo "$r" | grep -q 'valid: yes' || { bad=$((bad+1)); echo "INVALID $(basename $f): $r"; }; done
echo "valid $((n-bad))/$n"
