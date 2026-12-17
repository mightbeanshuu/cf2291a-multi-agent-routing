import sys,collections,math
rows=[l.split() for l in open(sys.argv[1]) if l.strip()]
base,arm,w=sys.argv[2],sys.argv[3],sys.argv[4]
d=collections.defaultdict(dict)
for c,m,ww,p,cpu in rows:
    if ww==w: d[c][m]=(float(p),float(cpu))
ds=[];cb=ca=0
for c in sorted(d):
    if base in d[c] and arm in d[c]:
        x=100*(d[c][arm][0]/d[c][base][0]-1);ds.append(x);cb+=d[c][base][1];ca+=d[c][arm][1]
        print('%-14s %+.3f'%(c,x))
m=sum(ds)/len(ds);sd=math.sqrt(sum((x-m)**2 for x in ds)/(len(ds)-1))
print('n %d mean %+.3f %% se %.3f wins %d cpu %.1f -> %.1f (x%.2f)'%(len(ds),m,sd/math.sqrt(len(ds)),sum(x>0 for x in ds),cb,ca,ca/cb))
