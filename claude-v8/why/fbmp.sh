#!/bin/bash
# fbmp.sh TEST HT PHI BR W LSSEC T0 SEED : fbm + lsx polish -> pool (tag fb)
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; ht=$2; phi=$3; br=$4; w=$5; ls=$6; t0=$7; seed=$8
inst=$ROOT/benchmarks/nw9/$t.in
name=fb_${ht}_${phi}_${br}_${w}_${ls}_${t0}_${seed}; raw=$S/fbraw_${t}_$$.out
cd $ROOT
env FHT=$ht FPHI=$phi FBR=$br FW=$w claude-v8/orc/fbm < $inst > $raw 2>/dev/null
r=$(./bin/local_scorer $inst $raw | tail -1 | awk '{print $2}')
LS_INIT=$raw LX_T0=$t0 LS_SEC=$ls ROUTE_SEED=$seed claude-v8/lsx/bin/lsx < $inst > $S/pool/$t/$name.out 2>/dev/null
rm -f $raw
sc=$(./bin/local_scorer $inst $S/pool/$t/$name.out | tail -1 | awk '{print $2}')
echo "$sc $name" >> $S/pool/$t/index.txt
echo "$t $name raw $r polished $sc"
