# ana.py RESFILE [BASE] : per-config mean over seeds of the set sum, difference to base, standard error (unpaired, from per-seed sums), and split dense / sparse+clustered
import sys, collections, math
rows=collections.defaultdict(list)
for line in open(sys.argv[1]):
    p=line.split('|')
    if len(p)<2: continue
    h=p[0].split(); name=h[0]; t=p[1].split(); d={t[i]:float(t[i+1]) for i in range(0,len(t),2)}
    rows[name].append(d)
base=sys.argv[2] if len(sys.argv)>2 else 'base'
def stat(ds,keys):
    s=[sum(d[k] for k in keys) for d in ds]; m=sum(s)/len(s); v=sum((x-m)**2 for x in s)/(len(s)-1) if len(s)>1 else float('nan'); return m,v,len(s)
keys=sorted(rows[base][0]); dense=[k for k in keys if k.startswith('t')]; other=[k for k in keys if not k.startswith('t')]
bm={}
for nm,ks in (('all',keys),('dense',dense),('other',other)): bm[nm]=stat(rows[base],ks)
print("base: n=%d all %.3f (sd %.3f) dense %.3f (sd %.3f) other %.3f (sd %.3f)"%(bm['all'][2],bm['all'][0],math.sqrt(bm['all'][1]),bm['dense'][0],math.sqrt(bm['dense'][1]),bm['other'][0],math.sqrt(bm['other'][1])))
out=[]
for name,ds in rows.items():
    if name==base: continue
    r=[name,len(ds)]
    for nm,ks in (('all',keys),('dense',dense),('other',other)):
        m,v,k=stat(ds,ks); b=bm[nm]; pv=b[1] if (k<3 or v!=v) else (v*(k-1)+b[1]*(b[2]-1))/(k+b[2]-2)  # pooled variance; with <3 seeds use the base variance
        se=math.sqrt(pv*(1/k+1/b[2])); r+=[m-b[0],se]
    out.append(r)
out.sort(key=lambda r:-r[2])
print("%-8s seeds  d_all  (se)   z    | d_dense (se)   z   | d_other (se)"%"config")
for r in out: print("%-8s %d   %+7.3f (%.3f) %+5.1f | %+7.3f (%.3f) %+5.1f | %+7.3f (%.3f)"%(r[0],r[1],r[2],r[3],r[2]/r[3],r[4],r[5],r[4]/r[5],r[6],r[7]))
