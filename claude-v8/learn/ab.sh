#!/bin/bash
# ab.sh NAME BASEBIN NEWBIN [env for new...] : FIXW pairs over mirror7 + win/retune/fam training instances (2 procs) -> res_NAME.txt
cd "$(dirname "$0")"; N=$1; A=$2; B=$3; shift 3
R=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing
L="$R/benchmarks/mirror7/t01.in $R/benchmarks/mirror7/t02.in $R/benchmarks/mirror7/t03.in $R/benchmarks/mirror7/t04.in $R/benchmarks/mirror7/t05.in $R/benchmarks/mirror7/t08.in $R/benchmarks/mirror7/t09.in $R/benchmarks/mirror7/t10.in $R/benchmarks/mirror7/t11.in $R/benchmarks/mirror7/t12.in $R/benchmarks/mirror7/t14.in $R/benchmarks/mirror7/t15.in $R/benchmarks/mirror7/t16.in $R/benchmarks/mirror7/t17.in $R/benchmarks/mirror7/t18.in $R/benchmarks/mirror7/t21.in $R/benchmarks/mirror7/t22.in $R/benchmarks/mirror7/t23.in $R/benchmarks/mirror7/t25.in"
[ -n "$ABSET" ] && L=$(cat $ABSET)
mkdir -p tmp; : > res_$N.txt
for f in $L; do
 ( $A < $f 2>&1 >/dev/null | grep "^FS" | awk '{print $2}' > tmp/$N.a ) &
 ( env "$@" $B < $f 2>&1 >/dev/null | grep "^FS" | awk '{print $2}' > tmp/$N.b ) ; wait
 echo "$(basename $f) $(paste -sd' ' tmp/$N.a) | $(paste -sd' ' tmp/$N.b)" >> res_$N.txt
done
rm -f tmp/$N.a tmp/$N.b
python3 abs.py res_$N.txt
