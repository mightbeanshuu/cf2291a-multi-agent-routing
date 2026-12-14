import sys, math
def load(f):
    d={}
    for l in open(f):
        p=l.split()
        if len(p)>=2: d[p[0]]=float(p[1]) if p[1]!='' else 0.0
    return d
b=load(sys.argv[1]); c=load(sys.argv[2])
fams={'mirror9':[], 'copies':[], 'lpd10':[], 'ms7e':[]}
diffs=[]
for k in sorted(b):
    if k not in c: continue
    d=(c[k]/b[k]-1)*100; diffs.append(d); fams[k.split('_')[0]].append(d)
    if len(sys.argv)<4: print('%-18s base %.5f new %.5f  %+.3f%%'%(k,b[k],c[k],d))
def st(x):
    if not x: return 'n/a'
    m=sum(x)/len(x); se=(sum((y-m)**2 for y in x)/max(1,len(x)-1))**.5/len(x)**.5
    return 'mean %+.3f%% se %.3f n %d W/L %d/%d'%(m,se,len(x),sum(1 for y in x if y>1e-9),sum(1 for y in x if y<-1e-9))
for f in fams: print(f, st(fams[f]))
print('ALL', st(diffs), 'total base %.3f new %.3f'%(sum(b[k] for k in c if k in b), sum(c[k] for k in c if k in b)))
