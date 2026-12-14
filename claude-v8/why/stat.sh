#!/bin/bash
# stat.sh TEST [grep-pattern]
S=/private/tmp/claude-501/s/186097679983/scratchpad/why
grep -E "${2:-.}" $S/pool/$1/index.txt | sort -n | awk '{s+=$1; ss+=$1*$1; n++; if(n==1)mn=$1; mx=$1} END{m=s/n; printf "n=%d mean=%.4f sd=%.4f min=%.4f max=%.4f\n", n, m, sqrt(ss/n-m*m), mn, mx}'
