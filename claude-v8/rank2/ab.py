#!/usr/bin/env python3
# ab.py TAG SECONDS SEEDS INSTS BIN1[,ENV=..] BIN2 ...   (paired; 2 parallel jobs)
import sys,subprocess,os,itertools,concurrent.futures as cf,statistics as st,math
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D=ROOT+'/claude-v8/rank2'
tag,secs,seeds,insts=sys.argv[1],sys.argv[2],[int(x) for x in sys.argv[3].split(',')],sys.argv[4].split(',')
bins=sys.argv[5:]
NJ=int(os.environ.get('NJ','2'))
os.makedirs('/private/tmp/claude-501/s/186097679983/scratchpad/r2out',exist_ok=True)
def inst_path(i):
    if i.startswith('/'): return i
    return ROOT+'/benchmarks/'+i+'.in'
def run(b,i,s):
    parts=b.split(','); exe=parts[0]; env=dict(os.environ); env['ROUTE_SECONDS']=secs; env['ROUTE_SEED']=str(s)
    for p in parts[1:]:
        k,v=p.split('=',1); env[k]=v
    out='/private/tmp/claude-501/s/186097679983/scratchpad/r2out/%s_%d_%s_%d.out'%(tag,bins.index(b),i.replace('/','_'),s)
    with open(inst_path(i)) as fi, open(out,'w') as fo:
        r=subprocess.run([exe],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',inst_path(i),out],capture_output=True,text=True).stdout
    pts=-1
    for line in sc.split('\n'):
        if line.startswith('points:'): pts=float(line.split()[1])
    err=r.stderr.decode()[-300:].strip().replace('\n',' | ')
    os.remove(out)
    return pts,err
jobs=[(b,i,s) for i in insts for s in seeds for b in bins]
res={}
with cf.ThreadPoolExecutor(NJ) as ex:
    fut={ex.submit(run,*j):j for j in jobs}
    for f in cf.as_completed(fut):
        res[fut[f]]=f.result()
log=open(D+'/results.txt','a')
def P(*a):
    s=' '.join(str(x) for x in a); print(s); log.write(s+'\n')
P('=== %s secs=%s seeds=%s insts=%s'%(tag,secs,seeds,insts))
for k,b in enumerate(bins): P('  B%d = %s'%(k,b))
for i in insts:
    row=[]
    for b in bins:
        v=[res[(b,i,s)][0] for s in seeds]; row.append('%.4f'%st.mean(v))
    P('  %-14s'%i,' '.join(row))
base=bins[0]
fams={}
for i in insts: fams.setdefault(i.split('/')[0],[]).append(i)
for b in bins[1:]:
    out=[]
    for fn,fl in list(fams.items())+([('ALL',insts)] if len(fams)>1 else []):
        d=[100*(res[(b,i,s)][0]/res[(base,i,s)][0]-1) for i in fl for s in seeds]
        se=st.stdev(d)/math.sqrt(len(d)) if len(d)>1 else 0
        out.append('%s %+.3f%% se %.3f w %d/%d'%(fn,st.mean(d),se,sum(x>0 for x in d),len(d)))
    P('  %s vs B0: '%(b.split('/')[-1])+' | '.join(out))
if os.environ.get('ERR'):
    for j,(p,e) in sorted(res.items()): P('  ERR',j[0].split('/')[-1],j[1],j[2],p,e)
