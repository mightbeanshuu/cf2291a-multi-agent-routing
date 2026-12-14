import re,collections
from statistics import mean
fm=collections.defaultdict(list)
for fn in ('res/frc1.txt','res/frc2.txt'):
    for l in open(fn):
        p=l.split()
        m=re.match(r'(s\d+)_(\d+)_',p[1]) if len(p)>3 else None
        if m: fm[(p[0],int(m.group(2)))].append(float(p[3]))
st=collections.defaultdict(dict)
for l in open('res/study1.txt'):
    m=re.match(r'(\S+) STUDY W=(\d+) j=(\d+) narrow=([\d.]+) comp=([-\d.]+)',l)
    b,W,j,nar,c=m.group(1),int(m.group(2)),int(m.group(3)),float(m.group(4)),float(m.group(5))
    st[(b,j)][W]=c;st[(b,j)]['nar']=nar
def rank(a):
    s=sorted(range(len(a)),key=lambda i:a[i]);r=[0]*len(a)
    for k,i in enumerate(s):r[i]=k
    return r
def rho(x,y):
    n=len(x);rx,ry=rank(x),rank(y);return 1-6*sum((a-b)**2 for a,b in zip(rx,ry))/(n*(n*n-1))
insts=sorted({b for b,j in st})
res=collections.defaultdict(list);pick=collections.defaultdict(list)
for b in insts:
    js=sorted(j for bb,j in st if bb==b);y=[mean(fm[(b,j)]) for j in js]
    line=b
    for key in ('nar',300,1000,2500):
        x=[st[(b,j)][key] for j in js];r=rho(x,y);res[key].append(r)
        jb=max(range(len(js)),key=lambda i:x[i]);pick[key].append(y[jb]-mean(y))
        line+=f" {key}:rho={r:+.2f},pickGain={y[jb]-mean(y):+.3f}"
    print(line)
for key in ('nar',300,1000,2500):print(key,'mean rho %.2f'%mean(res[key]),'mean pick gain vs pool-mean %.4f'%mean(pick[key]))
