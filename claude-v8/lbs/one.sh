#!/bin/zsh
# one.sh IDX : complete dump state IDX, print idx and global score
I=$1; D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; B=$D/benchmarks/lpd10/t15a.in; CH=/private/tmp/claude-501/s/186097679983/scratchpad/pf9/base
w=work/$I; mkdir -p $w
grep "^$I " ${DF:-d212.txt} | cut -d'|' -f2 > $w/pre
python3 suf.py $B $w/pre $GF $w/sub.in $w/map
ROUTE_SECONDS=${RS:-1.85} $CH < $w/sub.in > $w/sub.out 2>/dev/null
python3 -c "
pre=open('$w/pre').read().split();mp=open('$w/map').read().split();so=[int(x)-1 for x in open('$w/sub.out').read().split()]
suf=[mp[i] for i in so];assert suf[0]==pre[-1],'anchor moved'
print(' '.join(str(int(x)+1) for x in pre+suf[1:]))" > $w/all.out
echo "$I $($D/bin/local_scorer $B $w/all.out | grep -oE 'points: [0-9.]+|valid.:false')"
