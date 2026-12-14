#!/usr/bin/env python3
# ab.py TAG SECS(comma) BIN0[,ENV=..] BIN1 ...   paired over the 10 faithful copies x secs (NJ=2 parallel)
# INSTS env: comma list overriding the copy set (paths relative to repo root)
import sys,subprocess,os,concurrent.futures as cf,statistics as st,math
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D=ROOT+'/claude-v8/asa'
SP='/private/tmp/claude-501/s/186097679983/scratchpad/asa'
os.makedirs(SP,exist_ok=True)
DEF=('dense:claude-v8/dfit/g15_.05_.24 dense:claude-v8/dfit/g15_.08_.24 dense:claude-v8/dfit/gt03a_.05 dense:claude-v8/dfit/gt17a_.05 '
     'c13:claude-v8/sp2/h13_.06 c13:claude-v8/sp2/h13b sparse:claude-v8/sp2/gs10a_.05 sparse:claude-v8/sp2/gs23a_.05 '
     'clu:claude-v8/sp2/gc06a_.05 clu:claude-v8/sp2/gc19a_.05').split()
insts=[x.split(':') for x in (os.environ['INSTS'].split(',') if 'INSTS' in os.environ else DEF)]
insts=[(a[0],a[1]) if len(a)==2 else ('x',a[0]) for a in insts]
tag,secs=sys.argv[1],sys.argv[2].split(',')
bins=sys.argv[3:]
NJ=int(os.environ.get('NJ','2'))
def run(b,i,s):
    parts=b.split(','); exe=parts[0]; env=dict(os.environ); env['ROUTE_SECONDS']=s.split(':')[0]
    if ':' in s: env['ROUTE_SEED']=s.split(':')[1]
    for p in parts[1:]:
        k,v=p.split('=',1); env[k]=v
    out=SP+'/%s_%d_%s_%s.out'%(tag,bins.index(b),i.replace('/','_'),s.replace(':','_'))
    ip=ROOT+'/'+i+'.in'
    with open(ip) as fi, open(out,'w') as fo:
        r=subprocess.run([exe],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    pts=-1
    for line in sc.split('\n'):
        if line.startswith('points:'): pts=float(line.split()[1])
    return pts
jobs=[(b,i,s) for _,i in insts for s in secs for b in bins]
res={}
with cf.ThreadPoolExecutor(NJ) as ex:
    fut={ex.submit(run,*j):j for j in jobs}
    for f in cf.as_completed(fut):
        res[fut[f]]=f.result()
log=open(D+'/results.txt','a')
def P(*a):
    s=' '.join(str(x) for x in a); print(s); log.write(s+'\n'); log.flush()
P('=== %s secs=%s insts=%d'%(tag,secs,len(insts)))
for k,b in enumerate(bins): P('  B%d = %s'%(k,b.replace(D+'/','')))
for f,i in insts:
    P('  %-6s %-24s'%(f,i.split('/')[-1]),' '.join('%.4f'%st.mean([res[(b,i,s)] for s in secs]) for b in bins),' | '+' '.join('%.3f'%res[(b,i,s)] for b in bins for s in secs))
base=bins[0]
fams={}
for f,i in insts: fams.setdefault(f,[]).append(i)
for b in bins[1:]:
    for fn,fl in list(fams.items())+[('ALL',[i for _,i in insts])]:
        d=[100*(res[(b,i,s)]/res[(base,i,s)]-1) for i in fl for s in secs]
        # per-copy means, se over copies (copy = unit)
        pc=[st.mean([100*(res[(b,i,s)]/res[(base,i,s)]-1) for s in secs]) for i in fl]
        se=st.stdev(pc)/math.sqrt(len(pc)) if len(pc)>1 else float('nan')
        sep=st.stdev(d)/math.sqrt(len(d)) if len(d)>1 else float('nan')
        P('  B%d vs B0 %-6s mean %+.3f %% se(copy) %.3f se(pair) %.3f wins %d/%d'%(bins.index(b),fn,st.mean(d),se,sep,sum(x>0 for x in d),len(d)))
