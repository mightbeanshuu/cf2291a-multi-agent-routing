#!/bin/zsh
# comp.sh DUMPFILE INST IDX RS SEED : complete dump state IDX (prefix field 2) with the release (bigc, FSPAR=1 keeps sparse routing) at ROUTE_SECONDS=RS; prints "idx seed points"
DF=$1; INST=$2; I=$3; RS=$4; SD=$5; D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; C=$D/claude-v8/deep3
w=$C/work/$(basename $DF .txt)_${I}_${SD}_$RS; mkdir -p $w
grep "^$I " $DF | cut -d'|' -f2 > $w/pre
python3 $D/claude-v8/lbs/suf.py $INST $w/pre ${GF:-36200} $w/sub.in $w/map
BIGW=12000 BIGSEC=4.5 ROUTE_SECONDS=$RS ROUTE_SEED=$SD env ${=FS} $D/claude-v8/deep2/cmpl/bigc < $w/sub.in > $w/sub.out 2>/dev/null
python3 -c "
pre=open('$w/pre').read().split();mp=open('$w/map').read().split();so=[int(x)-1 for x in open('$w/sub.out').read().split()]
suf=[mp[i] for i in so];assert suf[0]==pre[-1],'anchor moved'
print(' '.join(str(int(x)+1) for x in pre+suf[1:]))" > $w/all.out
echo "$I $SD $($D/bin/local_scorer $INST $w/all.out | grep -oE 'points: [0-9.]+|valid.:false')"
