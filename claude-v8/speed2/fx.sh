#!/bin/bash
# fx.sh BIN : run fixed-width binary on tset, print per-instance beam hashes and beam time
B=$1; T=${2:-tset.txt}
while read f; do
  r=$( { ./$B < $f > /dev/null; } 2>&1 )
  h=$(echo "$r" | grep '^FB ' | awk '{print $3}' | tr '\n' ',')
  t=$(echo "$r" | grep '^FBT' | awk '{print $2}')
  echo "$(basename $f) $t $h"
done < $T
