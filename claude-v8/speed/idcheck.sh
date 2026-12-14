#!/bin/bash
# idcheck.sh SRC.cpp W : fastBeam output hashes of SRC vs base m.cpp at fixed width W on all benchmarks/mirror7 tests
cd "$(dirname "$0")"; BB=${BASE:-m}; SRC=$1; W=$2
b(){ python3 harness.py $1 $2.h.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=$W -o $2.fx $2.h.cpp; }
[ -f ${BB}_$W.fx -a ${BB}_$W.fx -nt $BB.cpp ] || b $BB.cpp ${BB}_$W; N=$(basename $SRC .cpp)_$W; b $SRC $N || exit 1
O=id_$N${D:+_$D}; mkdir -p $O; same=0; diff=0
for f in ../../benchmarks/${D:-mirror7}/t*.in; do t=$(basename $f .in); (./${BB}_$W.fx < $f 2>$O/$t.m >/dev/null; ./$N.fx < $f 2>$O/$t.n >/dev/null) & while [ $(jobs -r | wc -l) -ge 4 ]; do sleep 0.2; done; done; wait
for f in ../../benchmarks/${D:-mirror7}/t*.in; do t=$(basename $f .in); if cmp -s <(grep '^FB ' $O/$t.m | cut -d' ' -f2-3) <(grep '^FB ' $O/$t.n | cut -d' ' -f2-3); then same=$((same+1)); else diff=$((diff+1)); echo "DIFF $t"; fi; done
echo "idcheck $SRC W=$W: $same identical, $diff different (beam calls per test: $(grep -c '^FB ' $O/t01.m) on t01)"
