#!/bin/bash
# ev.sh TAG ENVSTR BIN INST SEED [K] : one judge-equivalent (K x) run; appends "TAG inst seed points" to ev.txt
cd "$(dirname "$0")"
t=$1;e=$2;b=$3;i=$4;s=$5;k=${6:-1};o=out/ev_${t}_${i}_$s.out; EVF=${EVF:-ev.txt}
rs=$(echo "1.85*$k" | bc -l)
env ${e//,/ } BIGW=12000 BIGSEC=4.5 ROUTE_SECONDS=$rs ROUTE_SEED=$s ./$b < inst/$i.in >$o 2>/dev/null
p=$(../../../bin/local_scorer inst/$i.in $o | grep points | awk '{print $2}')
echo "$t $i $s $p" >> $EVF
