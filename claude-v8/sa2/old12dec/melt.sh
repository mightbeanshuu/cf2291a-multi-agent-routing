#!/bin/bash
# melt.sh TAG "ENV" : LS from champion order (seed s) with ENV, 6 tests x seeds 1 2 -> res.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/sa2; M=../../benchmarks/mirror7; export ROUTE_CLOCK=2.55 LS_SEC=4.75
for t in t01 t14 t03 t17 t18 t10; do for s in 1 2; do ( env $2 LS_INIT=out/champ_${t}_$s.out LX_LOCK=out/champ_${t}_$s.out ROUTE_SEED=$s bin/lsr < $M/$t.in > out/m_$1_${t}_$s.out 2>/dev/null; v=$(../../bin/local_scorer $M/$t.in out/m_$1_${t}_$s.out | grep points | cut -d' ' -f2); echo "$1 $s mirror7 $t $v" >> res.txt; rm out/m_$1_${t}_$s.out ) & done; wait; done
python3 cmp.py $1
