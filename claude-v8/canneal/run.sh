#!/bin/bash
# run.sh NAME SET CHAMPTAG "params..."  -> res_NAME.txt lines: inst champ polished gain%
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; set=$2; tag=$3; params=$4; R=claude-v8/canneal
mkdir -p $R/out/$name
for f in benchmarks/$set/*.in; do b=$(basename $f .in); echo "$name $f $R/champ/${set}_${b}_${tag}.ord"; done | \
  xargs -P 4 -L 1 bash -c 'claude-v8/canneal/one.sh $0 $1 $2 "'"$params"'"' | sort > $R/res_$name.txt
awk -v n=$name '{s+=$4; if($4>m||NR==1)m=$4; c++} END{printf "%s: n=%d mean %+.4f%% max %+.4f%%\n",n,c,s/c,m}' $R/res_$name.txt
