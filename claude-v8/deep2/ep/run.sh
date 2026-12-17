#!/bin/bash
# run.sh CASE MODE WIDTH : fixed-width continuation probe, prints case mode width points cpu
cd "$(dirname "$0")"
c=$1;m=$2;w=$3
CONT_MODE=$m CONT_WEIGHT=1 ./cprobe inst/$c.in ref/$c.out $w 0 > out/${c}_m${m}_w$w.out 2> out/${c}_m${m}_w$w.err
p=$(../../../bin/local_scorer inst/$c.in out/${c}_m${m}_w$w.out | grep points | awk '{print $2}')
cpu=$(grep -o '"cpu":[0-9.]*' out/${c}_m${m}_w$w.err | cut -d: -f2)
echo "$c $m $w $p $cpu" | tee -a res.txt
