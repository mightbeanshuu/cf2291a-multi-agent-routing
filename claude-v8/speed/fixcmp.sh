#!/bin/bash
# fixcmp.sh SRC.cpp [W] [REPS]: build SRC with harness.py at fixed width W (default 3000; -O2 -ffp-contract=off like the judge's non-FMA x86 GCC)
# and compare every fastBeam output hash and CPU cycles (/usr/bin/time -l; run exits right after the beam phase) against base m.cpp (= releases/v14m).
# base and new run side by side (same machine load); gain = median over REPS of base_cycles/new_cycles - 1.
cd "$(dirname "$0")"; BB=${BASE:-m}; SRC=$1; W=${2:-3000}; R=${3:-5}; T=${T:-"t01 t03 t05 t10 t15 t19"}
b(){ python3 harness.py $1 $2.h.cpp && c++ -O2 -ffp-contract=off -std=c++17 -w -DFIXW=$W -o $2.fx $2.h.cpp; }
[ -f ${BB}_$W.fx -a ${BB}_$W.fx -nt $BB.cpp ] || { b $BB.cpp ${BB}_$W; }
N=$(basename $SRC .cpp)_$W; b $SRC $N || exit 1
ok=1; all=""
for t in $T; do rs=""
 for r in $(seq $R); do
  /usr/bin/time -l ./${BB}_$W.fx < ../../benchmarks/${D:-mirror7}/$t.in 2>$N.m.err >/dev/null & /usr/bin/time -l ./$N.fx < ../../benchmarks/${D:-mirror7}/$t.in 2>$N.n.err >/dev/null; wait
  x=$(grep 'cycles elapsed' $N.m.err | awk '{print $1}'); y=$(grep 'cycles elapsed' $N.n.err | awk '{print $1}'); rs="$rs $(awk -v x=$x -v y=$y 'BEGIN{print x/y}')"
 done
 a=$(grep '^FB ' $N.m.err | cut -d' ' -f2-3 | md5); c=$(grep '^FB ' $N.n.err | cut -d' ' -f2-3 | md5)
 s=SAME; [ "$a" == "$c" ] || { s=DIFF; ok=0; }
 med=$(echo $rs | tr ' ' '\n' | sort -g | awk '{a[NR]=$1}END{print a[int((NR+1)/2)]}'); all="$all $med"
 echo "$t $s gain $(awk -v m=$med 'BEGIN{printf "%+.1f%%",100*(m-1)}')  (ratios:$rs)"
done
echo "TOTAL $SRC W=$W geomean gain $(echo $all | tr ' ' '\n' | awk '{s+=log($1)}END{printf "%+.1f%%",100*(exp(s/NR)-1)}') identical=$ok"
