#!/bin/zsh
# run2.sh COPY ARM : 16 draws; ARM=w (eps 0, time 1.80..1.90) or eps value at time 1.80..1.90 with TIE_SEED
B=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
f=$1; arm=$2; tag=${f:t:r}_$arm
for s in {1..16}; do rs=$(python3 -c "print(1.80+0.10*($s-1)/15)")
  if [[ $arm == w ]]; then env ROUTE_SECONDS=$rs ./tn < $B/$f > o2_$tag.txt 2>/dev/null
  else env TIE_EPS=$arm TIE_SEED=$s ROUTE_SECONDS=$rs ./tn < $B/$f > o2_$tag.txt 2>/dev/null; fi
  echo "$f $arm $s $($SC $B/$f o2_$tag.txt | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)"
done
