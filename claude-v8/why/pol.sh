#!/bin/bash
# pol.sh TEST SRCNAME(pool name, or 'fbm') LSSEC T0 SEED [extra env VAR=VAL ...] : lsx polish of a pool order (or fresh fbm raw) -> pool (tag po)
ROOT=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; src=$2; ls=$3; t0=$4; seed=$5; shift 5
inst=$ROOT/benchmarks/nw9/$t.in; [ -f $inst ] || inst=$ROOT/benchmarks/m9s/$t.in
cd $ROOT
if [ "$src" = fbm ]; then init=$S/polraw_${t}_$$.out; env FHT=1 FPHI=.45 FBR=4 FW=2000 claude-v8/orc/fbm < $inst > $init 2>/dev/null; else init=$S/pool/$t/$src.out; fi
name=po${ls}_${t0}_${seed}_$$
env LS_INIT=$init LX_T0=$t0 LS_SEC=$ls ROUTE_SEED=$seed "$@" claude-v8/lsx/bin/lsx < $inst > $S/pool/$t/$name.out 2>/dev/null
[ "$src" = fbm ] && rm -f $init
sc=$(./bin/local_scorer $inst $S/pool/$t/$name.out | tail -1 | awk '{print $2}')
echo "$sc $name" >> $S/pool/$t/index.txt
echo "$t $name $* -> $sc"
