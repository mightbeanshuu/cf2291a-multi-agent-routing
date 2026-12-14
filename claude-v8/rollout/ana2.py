import re,collections,sys
from statistics import mean,pstdev
frc,study,basefiles=sys.argv[1],sys.argv[2],sys.argv[3:]
base=collections.defaultdict(list)
for fn in basefiles:
    for l in open(fn):
        p=l.split();base[p[0]].append(float(p[1]))
fm=collections.defaultdict(list)
for l in open(frc):
    p=l.split();m=re.match(r'([a-z]\d+)_(\d+)_',p[1]) if len(p)>3 else None
    if m and p[3]: fm[(p[0],int(m.group(2)))].append(float(p[3]))
st=collections.defaultdict(dict)
for l in open(study):
    m=re.match(r'(\S+) STUDY W=(\d+) j=(\d+) narrow=([\d.]+) comp=([-\d.]+)',l)
    b,W,j=m.group(1),int(m.group(2)),int(m.group(3));st[(b,j)][W]=float(m.group(5));st[(b,j)]['nar']=float(m.group(4))
def rank(a):
    s=sorted(range(len(a)),key=lambda i:a[i]);r=[0]*len(a)
    for k,i in enumerate(s):r[i]=k
    return r
def rho(x,y):
    n=len(x);rx,ry=rank(x),rank(y);return 1-6*sum((a-b)**2 for a,b in zip(rx,ry))/(n*(n*n-1))
R=collections.defaultdict(list);G=collections.defaultdict(list)
print("inst  base(mean of seeds)  forcedMean  forcedSD  forcedMax  | rho(narrowPool) rho(W300comp) | pickBestNarrow-vs-base(%)")
for b in sorted({b for b,j in st}):
    js=sorted(j for bb,j in st if bb==b and (b,j) in fm);y=[mean(fm[(b,j)]) for j in js]
    xs={k:[st[(b,j)][k] for j in js] for k in ('nar',300)}
    for k in xs:R[k].append(rho(xs[k],y))
    jb=max(range(1,len(js)),key=lambda i:xs['nar'][i]);bm=mean(base[b]) if base[b] else float('nan')
    sel=y[jb] if xs['nar'][jb]>xs['nar'][0] else bm
    G['sel'].append(100*(sel/bm-1));G['mean'].append(100*(mean(y)/bm-1));G['max'].append(100*(max(y)/bm-1))
    print(f"{b} {bm:9.4f} {mean(y):9.4f} {pstdev(y):7.4f} {max(y):9.4f} | {R['nar'][-1]:+.2f} {R[300][-1]:+.2f} | {G['sel'][-1]:+.3f}")
print("mean rho narrowPool %.2f  W300 %.2f ; forced-random-prefix vs base %+.3f%% ; oracle max of %d %+.3f%% ; PF-rule (free portfolio) %+.3f%%"%(mean(R['nar']),mean(R[300]),mean(G['mean']),len(js),mean(G['max']),mean(G['sel'])))
