#!/bin/bash
# run.sh TAG INST K SEED [ENV...] : big at K x judge (ROUTE_SECONDS=1.85K). K=1: release caps; K>1: beam caps lifted (incl. path-family beam)
cd "$(dirname "$0")"
t=$1;i=$2;k=$3;s=$4;shift 4
rs=$(echo "1.85*$k" | bc -l)
o=out/${t}_${i}_k${k}_s$s.out; e=out/${t}_${i}_k${k}_s$s.err
if [ "$k" = "1" ]; then E="BIGW=12000 BIGSEC=4.5"; else E="BIGW=2000000 BIGSEC=1000 BIGSP=1000"; fi
/usr/bin/time -l env $E ROUTE_SECONDS=$rs ROUTE_SEED=$s "$@" ./big < inst/$i.in > $o 2>$e
r=$(grep -E " real|maximum resident" $e | awk '{print $1}' | tr '\n' ' ')
p=$(../../bin/local_scorer inst/$i.in $o | grep points | awk '{print $2}')
echo "$t $i $k $s $p $r $*" | tee -a res.txt
