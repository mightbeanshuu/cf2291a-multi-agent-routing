#!/bin/zsh
# xw.sh INSTANCE ORDER a : exact optimum of window [a,a+35] vs the order's own window
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/lnbs
w=xw/${1:t:r}_$3; b=$(( $3 + 35 ))
python3 sub.py $1 $2 $3 $b $w.in $w.map
k=$(head -1 $w.in | cut -d' ' -f1); seq 1 $k | tr '\n' ' ' > $w.id
own=$(/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer $w.in $w.id | grep -oE 'points: [0-9.]+' | cut -d' ' -f2)
G=$(python3 ../jump/dec.py $w.in $w.id 2>/dev/null | grep -oE 'avgS [0-9.]+' | cut -d' ' -f2)
ex=$(../exact/ex2 $(python3 -c "print($G*.9,$G*1.1)") 5 < $w.in 2>/dev/null | cut -d' ' -f2)
echo "window $3 k $k own $own exact $ex gain $(python3 -c "print('%+.5f%%'%(100*($ex/$own-1)))")"
