#!/bin/bash
# usage: runchamp.sh NAME SECONDS
cd "$(dirname "$0")"
n=$1; s=$2
ROUTE_SECONDS=$s ../clu6/t17 < inst/$n.in > champ/${n}_$s.out 2>/dev/null
echo "$n $s $(../../bin/local_scorer inst/$n.in champ/${n}_$s.out | grep points)"
