#!/bin/bash
# runfsa.sh t SECS T0 T1 W  : warm-start fsa from v14a1ts 4.75 seed1 output
P=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; G=$P/claude-v8/gold
t=$1; S=$2; T0=$3; T1=$4; W=$5
F=$P/benchmarks/mirror7/$t.in; st=$G/out/v14a1ts_4.75_1_mirror7_$t.out; o=$G/out/fsa_${t}_${S}_${T0}_${T1}_${W}.out
msg=$($P/claude-v8/fsa $F $st $S $W $T0 $T1 2>&1 >$o)
b=$($P/bin/local_scorer $F $st | tail -1 | grep -o '[0-9.]*$'); v=$($P/bin/local_scorer $F $o | tail -1 | grep -o '[0-9.]*$')
echo "fsa $t S$S T$T0-$T1 W$W start $b end $v | $msg" >> $G/res_fsa.txt
