#!/bin/bash
# one.sh NAME INSTFILE CHAMPORD "params" -> prints "inst champ polished gain%"
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; f=$2; c=$3; params=$4; R=claude-v8/canneal; b=$(basename $f .in)
o=$R/out/$name/${b}.ord
$R/canneal $f $c $o $params 2> $R/out/$name/${b}.err
s0=$(./bin/local_scorer $f $c | tail -1 | awk '{print $2}'); s1=$(./bin/local_scorer $f $o | tail -1 | awk '{print $2}')
echo "$b $s0 $s1 $(awk -v a=$s0 -v b=$s1 'BEGIN{printf "%+.4f", 100*(b/a-1)}')"
