#!/bin/bash
# fresh seeds of ordinary recipes: dense t15 (n 425, slack 1.47, wf .21) and windowed t03 (n 440, slack 1.17, wf .75); S/R by gen_sr rmax 1 p90 .10 p50 .50 lowmax 10
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing; F=claude-v8/gold/fresh; T=$F/tmp
for s in 1 2 3 4; do
  python3 claude-v8/gold/base_ord.py $T/db$s.in 425 $((9000+s)); python3 claude-v8/gen_m4.py $T/db$s.in $T/dm$s.in $((9100+s)) 0 1.47 .21 .1 0 .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/dm$s.in $F/d15_$s.in $((9200+s)) 1 .10 .50 10 >/dev/null
  python3 claude-v8/gold/base_ord.py $T/wb$s.in 440 $((9300+s)); python3 claude-v8/gen_m4.py $T/wb$s.in $T/wm$s.in $((9400+s)) 0 1.17 .75 .1 0 .02 >/dev/null
  python3 claude-v8/gen_sr.py $T/wm$s.in $F/w03_$s.in $((9500+s)) 1 .10 .50 10 >/dev/null
done
