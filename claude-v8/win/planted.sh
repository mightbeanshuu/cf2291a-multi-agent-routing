#!/bin/bash
# planted diagnostic: base score sA (v14a1 seed 1), plant at delta, rerun v14a1 seed 1 on planted instance
W=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/win; P=$W/plant; SC=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/bin/local_scorer
one(){ t=$1
  ROUTE_SECONDS=4.75 ROUTE_SEED=1 $W/bin/v14a1 < $P/$t.in > $P/$t.base.out 2>/dev/null
  sA=$($SC $P/$t.in $P/$t.base.out | tail -1 | grep -o '[0-9.]*$')
  for d in 0 0.0075 0.015 0.03; do
    tg=$(python3 -c "print($sA*(1+$d))")
    info=$(python3 $W/plant.py $P/$t.in $P/$t.planted $tg $P/${t}_d$d.in)
    sp=$($SC $P/${t}_d$d.in $P/$t.planted | tail -1 | grep -o '[0-9.]*$')
    ROUTE_SECONDS=4.75 ROUTE_SEED=1 $W/bin/v14a1 < $P/${t}_d$d.in > $P/${t}_d$d.out 2>/dev/null
    s=$($SC $P/${t}_d$d.in $P/${t}_d$d.out | tail -1 | grep -o '[0-9.]*$')
    rc=$(python3 $W/rec.py $P/$t.planted $P/${t}_d$d.out)
    echo "$t sA $sA delta $d planted $sp v14a1 $s ratio $(python3 -c "print('%+.3f%%'%(100*($s/$sp-1)))") $rc | $(echo $info | grep -o 's_p.*rp [0-9.]*')" >> $W/res_planted.txt
  done; }
export -f one; export W P SC
printf "p03_1\np22_1\np17_1\np03_2\np22_2\np17_2\n" | xargs -P 2 -I{} bash -c 'one {}'
