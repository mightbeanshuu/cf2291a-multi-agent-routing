#!/bin/bash
# runbig.sh INST BEAMSECONDS  (beam width calibrated to time, no width cap; +5 s for the post-beam phase)
cd "$(dirname "$0")"
i=$1; s=$2
r=$( { /usr/bin/time -l env BIGW=2000000 BIGSEC=$s ROUTE_SECONDS=$(echo "$s+5" | bc) ./big < inst/$i.in > bigout/${i}_S$s.out 2>/dev/null; } 2>&1 | grep -E "real|maximum resident" | awk '{print $1}' | tr '\n' ' ')
echo "$i beam_s=$s real/maxrss=$r $(../../bin/local_scorer inst/$i.in bigout/${i}_S$s.out | grep points)"
