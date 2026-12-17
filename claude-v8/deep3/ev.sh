#!/bin/bash
# ev.sh TAG ENVSTR BIN INST SEED : one judge-equivalent run (ROUTE_SECONDS=1.85, release caps); appends "TAG inst seed points" to $EVF
cd "$(dirname "$0")"
t=$1;e=$2;b=$3;i=$4;s=$5;o=out/ev_${t}_${i}_$s.out; EVF=${EVF:-ev.txt}
env ${e//,/ } BIGW=12000 BIGSEC=4.5 ROUTE_SECONDS=${RS:-1.85} ROUTE_SEED=$s ./bin/$b < inst/$i.in > $o 2>/dev/null
p=$(../../bin/local_scorer inst/$i.in $o | grep points | awk '{print $2}')
echo "$t $i $s $p" >> $EVF
