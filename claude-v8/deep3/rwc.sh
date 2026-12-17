#!/bin/zsh
# rwc.sh DUMP INST IDX RW : complete state IDX with a fixed-width-RW beam (bin/rw) on the suffix instance (reuses work/ sub.in from comp.sh); prints idx RW points secs
DF=$1; INST=$2; I=$3; RW=$4; D=/Users/mac/Desktop/codeforces-2291A-multi-agent-routing; C=$D/claude-v8/deep3
w=$C/work/$(basename $DF .txt)_${I}_1_3.7; o=$w/rw$RW.out
t0=$(python3 -c 'import time;print(time.time())')
RW=$RW BIGW=12000 BIGSEC=4.5 ROUTE_SECONDS=30 ROUTE_SEED=1 env ${=FS} $C/bin/rw < $w/sub.in > $o.sub 2>/dev/null
t1=$(python3 -c 'import time;print(time.time())')
python3 -c "
pre=open('$w/pre').read().split();mp=open('$w/map').read().split();so=[int(x)-1 for x in open('$o.sub').read().split()]
suf=[mp[i] for i in so];assert suf[0]==pre[-1],'anchor moved'
print(' '.join(str(int(x)+1) for x in pre+suf[1:]))" > $o
echo "$I $RW $($D/bin/local_scorer $INST $o | grep -oE 'points: [0-9.]+|valid.:false') $(python3 -c "print('%.3f'%($t1-$t0))")"
