#!/bin/bash
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2; M=../../benchmarks/mirror7
t=$1; m=$2; w=$3; ps=$4; st=$5
/usr/bin/time -p ../lns $M/$t.in out/ls_$t.out $m $w $ps $st > out/lns_${t}_$m_$w.out 2>out/lns_${t}_$m.err
echo "$t M=$m W=$w P=$ps S=$st $(../../bin/local_scorer $M/$t.in out/lns_${t}_$m_$w.out | grep points) $(grep user out/lns_${t}_$m.err)"
