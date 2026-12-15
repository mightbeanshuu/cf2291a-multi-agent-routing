#!/bin/bash
# fx.sh "BINS" "INSTS" : fixed-width binaries, interleaved per instance; prints inst bin beam_secs hashes
cd "$(dirname "$0")"
for i in $2; do for b in $1; do
 r=$( { ./$b < inst/$i.in > /dev/null; } 2>&1 )
 echo "$i $b $(echo "$r" | grep '^FBT' | awk '{print $2}') $(echo "$r" | grep '^FB ' | awk '{print $3}' | tr '\n' ',')"
done; done
