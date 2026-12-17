#!/bin/bash
# fxt.sh "BINS" "INSTS" REPS : on VM, interleaved fixed-width timing; prints inst bin hash time (main round)
ssh azureuser@20.196.221.17 "cd ~/deep4; for r in \$(seq $3); do for i in $2; do for b in $1; do echo \$i \$b \$(./bin/\${b}_fx < inst/\$i.in 2>&1 >/dev/null | grep '^FB ' | tail -1 | cut -d' ' -f3,4); done; done; done" | python3 -c "
import sys,collections
d=collections.defaultdict(list);h={}
for l in sys.stdin:
    i,b,hs,t=l.split();d[(i,b)].append(float(t));h[(i,b)]=hs
bins='$1'.split();insts='$2'.split()
for i in insts:
    b0=min(d[(i,bins[0])])
    print(i,' '.join(f'{b}:{min(d[(i,b)]):.3f}({b0/min(d[(i,b)]):.3f}x,{\"=\" if h[(i,b)]==h[(i,bins[0])] else \"DIFF\"})' for b in bins))
"
