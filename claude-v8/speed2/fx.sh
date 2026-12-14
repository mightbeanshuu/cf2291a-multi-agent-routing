#!/bin/bash
# fx.sh BASE.cpp NEW.cpp W [tests] : fixed-width beam phase; paired (2 procs) time ratio base/new (median of R) + max beam score of each
cd "$(dirname "$0")"; B=$1; N=$2; W=$3; shift 3; T=${@:-t10 t23 t03 t17 t18 t14}; R=${R:-1}
bb=$(basename $B .cpp)_$W; nn=$(basename $N .cpp)_$W
[ $bb.fx -nt $B ] || ./mk.sh $B $W >/dev/null || exit 1; [ $nn.fx -nt $N ] || ./mk.sh $N $W >/dev/null || exit 1
O=out/fx; mkdir -p $O; ls=0; k=0; ds=0
for t in $T; do f=../../benchmarks/${D:-mirror7}/$t.in; [ -f $f ] || f=$t; t=$(basename $f .in); fs=""
 for r in $(seq $R); do
  ./$bb.fx < $f 2>$O/$t.b >/dev/null & ./$nn.fx < $f 2>$O/$t.n >/dev/null; wait
  x=$(awk '/^FBT/{print $2}' $O/$t.b); y=$(awk '/^FBT/{print $2}' $O/$t.n); fs="$fs $(awk -v x=$x -v y=$y 'BEGIN{if(y>0)printf "%.3f",x/y; else print 1}')"
 done
 sa=$(awk '/^FBS/{if($2>m)m=$2}END{printf "%.4f",m}' $O/$t.b); sn=$(awk '/^FBS/{if($2>m)m=$2}END{printf "%.4f",m}' $O/$t.n)
 fm=$(echo $fs | tr ' ' '\n' | sort -g | awk '{a[NR]=$1}END{print a[int((NR+1)/2)]}')
 ls=$(awk -v a=$ls -v m=$fm 'BEGIN{print a+log(m)}'); k=$((k+1)); ds=$(awk -v a=$ds -v x=$sa -v y=$sn 'BEGIN{print a+y-x}')
 echo "$t speed x$fm ($fs ) score $sa -> $sn"
done
echo "TOTAL $N W=$W geomean beam speed x$(awk -v a=$ls -v k=$k 'BEGIN{printf "%.3f",exp(a/k)}') sum dscore $ds"
