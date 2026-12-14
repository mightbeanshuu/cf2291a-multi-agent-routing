#!/bin/bash
# usage: llm/sa8.sh TAG LSSEC STARTSEC [extra env]  standalone gem8 from short v14a1 start; compare to v14s4@4.75 seed1
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad; L=claude-v8/llm; TAG=$1; LS=$2; ST=$3; D=$L/sa/$TAG; mkdir -p $D
one(){ s=$1; c=$2; f=benchmarks/$s/$c.in; ROUTE_SECONDS=$ST $S/v14a1 < $f > $D/${s}_${c}_st.out 2>/dev/null; POLISH_SECONDS=$LS POLISH_SEED=1 $L/gem8 $f $D/${s}_${c}_st.out > $D/${s}_${c}_g.out 2>$D/${s}_${c}.err; }
jobs=(); for s in mirror7 sparse5 clu1; do for f in benchmarks/$s/t*.in; do jobs+=("$s $(basename $f .in)"); done; done
i=0; while [ $i -lt ${#jobs[@]} ]; do one ${jobs[$i]} & i=$((i+1)); [ $i -lt ${#jobs[@]} ] && { one ${jobs[$i]} & }; i=$((i+1)); wait; done
SC(){ ./bin/local_scorer $1 $2 | tail -1 | grep -o '[0-9.]*$'; }
for j in "${jobs[@]}"; do set -- $j; f=benchmarks/$1/$2.in; echo "$1 $2 $(SC $f $D/$1_$2_st.out) $(SC $f claude-v8/blocksa/out/$1_$2_475_1.out) $(SC $f $D/$1_$2_g.out)"; done > $L/res/sa_$TAG.txt
awk '{s[$1]+=$3; b[$1]+=$4; g[$1]+=$5} END{for(k in s) printf "%s start=%.3f v14s4@4.75=%.3f gem8=%.3f  vs-beam %+.3f%%\n",k,s[k],b[k],g[k],(g[k]/b[k]-1)*100}' $L/res/sa_$TAG.txt
