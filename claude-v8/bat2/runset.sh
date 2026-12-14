#!/bin/bash
# runset.sh TAG BIN [env...] : all 37 cases x seeds 1,2, 2 parallel; then jobs file runs/TAG.jobs for cmp.py
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/bat2
T=$1;BIN=$2;shift;shift; rm -f runs/$T.jobs; mkdir -p runs/$T
while read s c; do for sd in 1 2; do echo "$T $BIN $s $c $sd"; echo "$s $c none runs/$T/${s}_${c}_$sd.out 0 $sd" >> runs/$T.jobs; done; done < jobs_ex.txt | env "$@" xargs -P 2 -L 1 ./runjob.sh
python3 cmp.py runs/$T.jobs
