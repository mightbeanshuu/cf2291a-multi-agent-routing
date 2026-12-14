#!/bin/bash
# dense.sh TEST : background batch of distinct methods with 2 workers; progress in scratch log
W=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/why
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
t=$1; cd $W
echo "== $t M3 long polish from fbm / different seeds (300 s)"; ( ./pol.sh $t fbm 300 4 11 & ./pol.sh $t fbm 300 3 12 & wait )
echo "== $t M1 more fbm+polish variants (60 s)"; ( ./fbmp.sh $t 1 .5 3 2000 60 4 3 & ./fbmp.sh $t 1 .4 5 2000 60 4 4 & wait ); ( ./fbmp.sh $t .9 .45 4 4000 60 4 5 & ./fbmp.sh $t 1.1 .5 4 2000 60 4 6 & wait )
echo "== $t M1b beam-GA soft union over mixed pool (300 s, 2 workers)"; NW=2 NOBEST=0 python3 ga.py $t 300 4 40 4,8,15 2.55 gam
echo "== $t M2 ILS from best (360 s, 2 workers)"; python3 ils.py $t 360 2 best 2 0.6
echo "== $t best now: $(sort -rn $S/pool/$t/index.txt | head -3 | tr '\n' ' ')"
