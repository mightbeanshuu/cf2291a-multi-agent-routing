#!/bin/bash
# pcrep.sh BIN.pc test... : sample each test, aggregate per source line
cd "$(dirname "$0")"; B=$1; shift; S=/private/tmp/claude-501/s/186097679983/scratchpad/pc; mkdir -p $S; rm -f $S/all.txt
for t in "$@"; do PCPROF=$S/$t.txt ./$B < ../../../benchmarks/mirror7/$t.in >/dev/null 2>&1; cat $S/$t.txt >> $S/all.txt; done
grep LIB: $S/all.txt | sort | uniq -c | sort -rn | head -8
grep -v LIB: $S/all.txt | sort | uniq -c | awk '{print "0x"$2, $1}' > $S/u.txt
atos -o $B -arch arm64 -l 0x100000000 $(awk '{print $1}' $S/u.txt) 2>/dev/null | sed -E 's/.*\(([^()]*)\)$/\1/' > $S/l.txt
T=$(cat $S/all.txt | wc -l | tr -d " "); paste -d' ' <(awk '{print $2}' $S/u.txt) $S/l.txt | awk -v T=$T '{L[$2]+=$1}END{for(k in L)printf "%5d %5.1f%% %s\n",L[k],100*L[k]/T,k}' | sort -rn | head -${TOP:-45} > $S/rep.txt
echo "samples $T"; while read c p f; do ln=${f##*:}; fl=${f%:*}; [ "$ln" -gt 0 ] 2>/dev/null && src=$(sed -n ${ln}p ${B%.pc}.c.cpp | cut -c1-140) || src=""; echo "$c $p $f | $src"; done < $S/rep.txt
