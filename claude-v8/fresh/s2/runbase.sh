#!/bin/bash
# usage: runbase.sh tag  -> runs champion on all 6 copies sequentially
cd "$(dirname "$0")"
tag=$1
while read name f; do
  /usr/bin/time -p env ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55 ../../clu6/t17 < $f > base/$name.$tag.out 2> base/$name.$tag.time
  s=$(../../../bin/local_scorer $f base/$name.$tag.out 2>&1 | tail -1)
  echo "$name $tag $s $(grep real base/$name.$tag.time)"
done < tests.txt
