#!/bin/bash
# runpert.sh INST KIND PAR SEED ROUTESEED
cd "$(dirname "$0")"
i=$1;k=$2;p=$3;s=$4;rs=$5;tag=${i}_${k}${p}_${s}_${rs}
if [ "$k" = "none" ]; then f=inst/$i.in; else f=pert/$tag.in; python3 perturb.py inst/$i.in $f $k $p $s; fi
ROUTE_SEED=$rs ROUTE_SECONDS=30 ../clu6/t17 < $f > pert/$tag.out 2>/dev/null
echo "$tag $(../../bin/local_scorer inst/$i.in pert/$tag.out | grep -E 'points|reason' | tr '\n' ' ')"
[ "$k" = "none" ] || rm -f $f
