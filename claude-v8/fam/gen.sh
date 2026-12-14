#!/bin/bash
# fresh instances for fam agent: s23 (mirror7 t23 recipe, slack 1.52), g19 (t19 recipe, n 270, slack 1.49), g06_7..8 (t06 recipe)
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/fam/inst; T=claude-v8/fam/tmp
for s in 1 2 3 4 5 6 7 8; do
  python3 claude-v8/gen_sparse_r.py $T/sb$s.in 450 $((15000+s)) >/dev/null
  python3 claude-v8/gen_m4.py $T/sb$s.in $T/sm$s.in $((16000+s)) 0 1.52 .21 .1 0 .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/sm$s.in $F/s23_$s.in $((17000+s)) 1 .02 .09 .5 >/dev/null
done
for s in 1 2 3 4 5 6; do
  python3 claude-v8/gold/base_ord.py $T/hb$s.in 270 $((18000+s))
  python3 claude-v8/gen_geo.py $T/hb$s.in $T/hg$s.in $((18100+s)) .2 20 15 2 20 .06 >/dev/null
  python3 claude-v8/gen_m4.py $T/hg$s.in $F/g19_$s.in $((18200+s)) 0 1.49 .21 .1 0 .02 >/dev/null
done
for s in 7 8; do
  python3 claude-v8/gold/base_ord.py $T/gb$s.in 450 $((8000+s))
  python3 claude-v8/gen_geo.py $T/gb$s.in $T/gg$s.in $((8100+s)) .2 20 15 2 20 .06 >/dev/null
  python3 claude-v8/gen_m4.py $T/gg$s.in $F/g06_$s.in $((8200+s)) 0 1.46 .21 .1 0 .02 >/dev/null
done
for s in 1 2 3 4 5 6 7 8; do ln -sf ../../gold/fresh/s10_$s.in $F/s10_$s.in; done
for s in 1 2 3 4 5 6; do ln -sf ../../gold/fresh/g06_$s.in $F/g06_$s.in; ln -sf ../../gold/fresh/c06_$s.in $F/c06_$s.in; done
