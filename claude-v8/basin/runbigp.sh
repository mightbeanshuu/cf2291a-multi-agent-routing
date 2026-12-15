#!/bin/bash
# runbigp.sh INST KIND PAR SEED BEAMSEC : big beam on a perturbed copy, scored on the true instance
cd "$(dirname "$0")"
i=$1;k=$2;p=$3;s=$4;bs=$5;tag=${i}_${k}${p}_${s}_S${bs}
f=bigout/$tag.in; python3 perturb.py inst/$i.in $f $k $p $s
env BIGW=2000000 BIGSEC=$bs ROUTE_SECONDS=$(echo "$bs+5" | bc) ./big < $f > bigout/$tag.out 2>/dev/null
rm -f $f
echo "$tag $(../../bin/local_scorer inst/$i.in bigout/$tag.out | grep -E 'points|reason' | tr '\n' ' ')"
