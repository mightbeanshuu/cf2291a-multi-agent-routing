#!/bin/bash
# cmp.sh BASE.cpp NEW.cpp W [tests...] : fixed-width identity + paired cycle ratio (median of R reps); 2 processes at a time
cd "$(dirname "$0")"; B=$1; N=$2; W=$3; shift 3; T=${@:-$(cd ../../../benchmarks/mirror7; ls t*.in | sed 's/.in//')}; R=${R:-3}
bb=$(basename $B .cpp)_$W; nn=$(basename $N .cpp)_$W
[ $bb.fx -nt $B ] || ./mk.sh $B $W >/dev/null || exit 1; [ $nn.fx -nt $N ] || ./mk.sh $N $W >/dev/null || exit 1
O=out/$nn; mkdir -p $O; ok=0; bad=0; ls=0; lf=0; k=0
for t in $T; do f=../../../benchmarks/${D:-mirror7}/$t.in; rs=""; fs=""
 for r in $(seq $R); do
  /usr/bin/time -l ./$bb.fx < $f 2>$O/$t.b >/dev/null & /usr/bin/time -l ./$nn.fx < $f 2>$O/$t.n >/dev/null; wait
  x=$(awk '/cycles elapsed/{print $1}' $O/$t.b); y=$(awk '/cycles elapsed/{print $1}' $O/$t.n); rs="$rs $(awk -v x=$x -v y=$y 'BEGIN{printf "%.3f",x/y}')"
  x=$(awk '/^FBT/{print $2}' $O/$t.b); y=$(awk '/^FBT/{print $2}' $O/$t.n); fs="$fs $(awk -v x=$x -v y=$y 'BEGIN{if(y>0)printf "%.3f",x/y; else print 1}')"
 done
 a=$(grep '^FB ' $O/$t.b | cut -d' ' -f2-3 | md5); c=$(grep '^FB ' $O/$t.n | cut -d' ' -f2-3 | md5)
 if ! grep -q "^FBT" $O/$t.b && ! grep -q "^FBT" $O/$t.n; then s=NOBEAM; elif [ "$a" == "$c" ] && grep -q "^FBT" $O/$t.n; then s=SAME; ok=$((ok+1)); else s=DIFF; bad=$((bad+1)); fi
 med=$(echo $rs | tr ' ' '\n' | sort -g | awk '{a[NR]=$1}END{print a[int((NR+1)/2)]}'); fm=$(echo $fs | tr ' ' '\n' | sort -g | awk '{a[NR]=$1}END{print a[int((NR+1)/2)]}')
 if [ $s != NOBEAM ]; then ls=$(awk -v a=$ls -v m=$med 'BEGIN{print a+log(m)}'); lf=$(awk -v a=$lf -v m=$fm 'BEGIN{print a+log(m)}'); k=$((k+1)); fi
 echo "$t $s cycles x$med beam x$fm ($rs |$fs )"
done
echo "TOTAL $N W=$W identical $ok/$((ok+bad)) geomean cycles x$(awk -v a=$ls -v k=$k 'BEGIN{printf "%.3f",exp(a/k)}') beam-phase x$(awk -v a=$lf -v k=$k 'BEGIN{printf "%.3f",exp(a/k)}')"
