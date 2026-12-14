#!/bin/zsh
# one2.sh IDX : complete dump state IDX (DF) with the wide beam (bd, WMAX 100000, ROUTE_SECONDS RS) and score globally
I=$1; D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; B=$D/benchmarks/lpd10/t15a.in; CH=$D/claude-v8/band/bd
w=work2/$I; mkdir -p $w
grep "^$I " ${DF} | cut -d'|' -f2 > $w/pre
python3 suf.py $B $w/pre $GF $w/sub.in $w/map
WMAX=100000 ROUTE_SECONDS=${RS:-30} $CH < $w/sub.in > $w/sub.out 2>/dev/null
python3 -c "
pre=open('$w/pre').read().split();mp=open('$w/map').read().split();so=[int(x)-1 for x in open('$w/sub.out').read().split()]
suf=[mp[i] for i in so];assert suf[0]==pre[-1]
print(' '.join(str(int(x)+1) for x in pre+suf[1:]))" > $w/all.out
echo "$I $($D/bin/local_scorer $B $w/all.out | grep -oE 'points: [0-9.]+|valid.:false')"
