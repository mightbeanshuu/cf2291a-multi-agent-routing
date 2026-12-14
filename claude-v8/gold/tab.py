import sys,collections
# usage: tab.py resfile [resfile...] ; prints per test mean per (bin,secs)
d=collections.defaultdict(list)
for fn in sys.argv[1:]:
    for line in open(fn):
        p=line.split()
        if len(p)<6: continue
        d[(p[0]+'@'+p[1],p[3]+'/'+p[4])].append(float(p[5]))
cfgs=sorted({k[0] for k in d},key=lambda x:(x.split('@')[0],float(x.split('@')[1])))
tests=sorted({k[1] for k in d})
print('%-12s'%'test'+''.join('%18s'%c for c in cfgs))
tot=collections.Counter()
full=collections.Counter()
for t in tests:
    base=d.get((cfgs[0],t))
    row='%-12s'%t
    for c in cfgs:
        v=d.get((c,t))
        if v:
            m=sum(v)/len(v)
            row+='%11.3f(%d)'%(m,len(v))
            if base: row+='%+5.2f'%(100*(m/(sum(base)/len(base))-1))
            else: row+='     '
        else: row+=' '*18
    print(row)
for c in cfgs:
    s=0;sb=0;k=0
    for t in tests:
        v=d.get((c,t));b=d.get((cfgs[0],t))
        if v and b: s+=sum(v)/len(v); sb+=sum(b)/len(b); k+=1
    print('%s: %d tests, sum %.3f vs base %.3f diff %+.3f (%+.3f%%)'%(c,k,s,sb,s-sb,100*(s/sb-1) if sb else 0))
