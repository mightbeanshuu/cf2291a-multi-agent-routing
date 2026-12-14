cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam; . ./sets.sh
F=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/fam
for x in 9.5 19; do for f in $SPT; do t=$(basename $f .in)
 o=$F/out/ts_${x}_$t.out; env ROUTE_SECONDS=$x ROUTE_SEED=1 $F/bin/v14a1ts < $f > $o 2>/dev/null
 echo "$t $x $($F/../../bin/local_scorer $f $o | tail -1 | grep -o '[0-9.]*$')" >> res/ts.txt
done & done; wait; touch tmp/q4.done
