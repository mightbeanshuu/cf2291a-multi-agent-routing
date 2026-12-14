#!/usr/bin/env python3
# pairsum.py FILE : per-seed 16-test sums and paired differences vs orig (mean, standard error over seeds)
import sys,collections,math
d=collections.defaultdict(lambda:[0.0]*4);cnt=collections.Counter()
for l in open(sys.argv[1]):
    p=l.split()
    if len(p)!=6:print('BAD LINE',l.strip());continue
    for i in range(4):d[p[0]][i]+=float(p[2+i])
    cnt[p[0]]+=1
names=['orig','lean','mid','fast'];seeds=[s for s in d if cnt[s]==16]
print('complete seeds',len(seeds),'(incomplete:',[s for s in d if cnt[s]!=16],')')
for s in seeds:print('seed',s,' '.join('%s %.3f'%(names[i],d[s][i]) for i in range(4)))
for i in range(1,4):
    x=[d[s][i]-d[s][0] for s in seeds];n=len(x);m=sum(x)/n;sd=math.sqrt(sum((v-m)**2 for v in x)/(n-1)) if n>1 else 0
    print('%s - orig: mean %+.3f  se %.3f  (t=%.2f, n=%d)  diffs %s'%(names[i],m,sd/math.sqrt(n),m/(sd/math.sqrt(n)) if sd else 0,n,' '.join('%+.2f'%v for v in x)))
