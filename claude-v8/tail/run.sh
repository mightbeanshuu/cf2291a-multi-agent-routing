#!/bin/zsh
# run.sh COPY ARM : 12 draws; ARM=w (te 0, time jitter 1.60..1.85) or a TIE_EPS value
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
f=$1; arm=$2; tag=${f:t:r}_$arm
for s in {1..12}; do
  if [[ $arm == w ]]; then rs=$(python3 -c "print(1.60+0.25*($s-1)/11)"); env ROUTE_SECONDS=$rs ./tn < $B/$f > o_$tag.txt 2>/dev/null
  else env TIE_EPS=$arm TIE_SEED=$s ROUTE_SECONDS=1.85 ./tn < $B/$f > o_$tag.txt 2>/dev/null; fi
  echo "$f $arm $s $($SC $B/$f o_$tag.txt | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
done
