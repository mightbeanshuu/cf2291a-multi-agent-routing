#!/bin/bash
# runrev.sh INST SEED : forward and reversed release run at judge-equivalent 1.85
cd "$(dirname "$0")"
i=$1;s=$2
BIGW=12000 BIGSEC=4.5 ROUTE_SECONDS=1.85 ROUTE_SEED=$s ./big < inst/r$i.in > out/rev_${i}_s$s.raw 2>/dev/null
python3 -c "import sys;o=open('out/rev_${i}_s$s.raw').read().split();print(' '.join(reversed(o)))" > out/rev_${i}_s$s.out
p=$(../../bin/local_scorer inst/$i.in out/rev_${i}_s$s.out | grep points | awk '{print $2}')
echo "rev $i $s $p" | tee -a res_rev.txt
