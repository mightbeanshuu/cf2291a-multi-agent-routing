import collections,sys
d=collections.defaultdict(lambda:collections.defaultdict(list))
for l in open(sys.argv[1]):
    a=l.split()
    if len(a)==4: d[a[0]][a[1]].append(float(a[3]))
base=sys.argv[2]
arms=sorted({k for f in d for k in d[f]}-{base})
for k in arms:
    rs=[100*(sum(d[f][k])/len(d[f][k])/(sum(d[f][base])/len(d[f][base]))-1) for f in d if d[f][k] and d[f][base]]
    m=sum(rs)/len(rs); sd=(sum((r-m)**2 for r in rs)/(len(rs)-1))**.5
    print(k,'n',len(rs),'mean %+.3f%% se %.3f'%(m,sd/len(rs)**.5),' '.join('%+.2f'%r for r in rs))
