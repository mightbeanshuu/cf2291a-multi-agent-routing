#!/bin/bash
# runu.sh TAG MODINST ORIGINST K SEED
cd "$(dirname "$0")"
t=$1;mi=$2;oi=$3;k=$4;s=$5
rs=$(echo "1.85*$k" | bc -l)
if [ "$k" = "1" ]; then E="BIGW=12000 BIGSEC=4.5"; else E="BIGW=2000000 BIGSEC=1000 BIGSP=1000"; fi
env $E ROUTE_SECONDS=$rs ROUTE_SEED=$s ./big < inst/$mi.in > out/${t}_k${k}_s$s.out 2>/dev/null
p=$(../../bin/local_scorer inst/$oi.in out/${t}_k${k}_s$s.out | grep points | awk '{print $2}')
echo "$t $oi k$k s$s $p" | tee -a res_u.txt
