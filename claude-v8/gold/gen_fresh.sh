#!/bin/bash
# fresh seeds of the mirror7 t10 recipe (sparse) and t06 recipe (geo clustered) + clu1-model variant of each t06 seed
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/gold/fresh; T=$F/tmp; mkdir -p $T
for s in 1 2 3 4 5 6 7 8; do
  python3 claude-v8/gen_sparse_r.py $T/sb$s.in 450 $((5000+s)) >/dev/null
  python3 claude-v8/gen_m4.py $T/sb$s.in $T/sm$s.in $((6000+s)) 0 1.60 .21 .1 0 .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/sm$s.in $F/s10_$s.in $((7000+s)) 1 .02 .09 .5 >/dev/null
done
for s in 1 2 3 4 5 6; do
  python3 claude-v8/gold/base_ord.py $T/gb$s.in 450 $((8000+s))
  python3 claude-v8/gen_geo.py $T/gb$s.in $T/gg$s.in $((8100+s)) .2 20 15 2 20 .06 >/dev/null
  python3 claude-v8/gen_m4.py $T/gg$s.in $F/g06_$s.in $((8200+s)) 0 1.46 .21 .1 0 .02 >/dev/null
  python3 claude-v8/gen_clu.py $F/g06_$s.in $F/c06_$s.in $((8300+s)) >/dev/null
done
