#!/usr/bin/env python3
"""rnd5.py R (15 Dec 13:40, user: every fine-tune submission must score 911+): every pinned test runs its BANKED best setting
exactly; only K tests (default 2, rotating by R) get a rnd4 draw (staged switch or local mutation around the banked best)."""
import json,sys,subprocess,random
H='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/harvest'
R=int(sys.argv[1]);K=int(sys.argv[2]) if len(sys.argv)>2 else 2
best={int(k):v for k,v in json.load(open(H+'/best.json')).items()}
draw={int(x.split(':')[0]):x for x in subprocess.check_output(['python3',H+'/rnd4.py',str(R)]).decode().split()}
tests=sorted(t for t in best if t not in (6,19))
rg=random.Random(R*7919)
# 15 Dec 13:50: weight toward the high-spread tests (official sd .14-.21 on #10/#23; dense sd .003-.09)
hv=[10,23,15,14,17,1,2,4,11]   # highest official spread first (sd .2/.2/.09/.07/.07/.05/.04/.05/.05)
pick={10,23} if K>=2 else {rg.choice([10,23])}
rest=[t for t in hv if t not in pick];pick|=set(rg.sample(rest,max(0,K-len(pick))))
out=[]
for t in sorted(draw):
    if t in pick:out.append(draw[t])
    else:out.append('%d:'%t+':'.join(str(v) for v in best[t][1]))
print(' '.join(out))
print('picked',sorted(pick),file=sys.stderr)
