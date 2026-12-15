#!/bin/bash
# gc.sh BIN INST K SEED : run BIN at K x judge budget (ROUTE_SECONDS=1.85K, no beam caps); prints "inst k seed points W el"
cd "$(dirname "$0")"
b=$1;i=$2;k=$3;s=$4;o=out/${b}_${i}_k${k}_s$s.out
rs=$(echo "1.85*$k" | bc -l)
e=$(env BIGW=2000000 BIGSEC=1000 ROUTE_SECONDS=$rs ROUTE_SEED=$s ./$b < inst/$i.in 2>&1 >$o | tail -1)
p=$(../../../bin/local_scorer inst/$i.in $o | grep points | awk '{print $2}')
echo "$b $i $k $s $p $(echo $e | grep -o '"W":"[^"]*"') $(echo $e | grep -o '"el":[0-9.]*')"
