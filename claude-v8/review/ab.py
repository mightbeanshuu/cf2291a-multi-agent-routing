#!/usr/bin/env python3
# ab.py TAG SECS(comma) INSTS(comma; 'STD' = standard set) BIN0[,ENV=..] BIN1 ...  (paired over insts x secs; NJ parallel)
import sys,subprocess,os,concurrent.futures as cf,statistics as st,math
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D=ROOT+'/claude-v8/review'
SP='/private/tmp/claude-501/s/186097679983/scratchpad/rv'
os.makedirs(SP,exist_ok=True)
STD=['lpd10/'+x for x in 't01a t01b t03a t03b t14a t14b t15a t15b t17a t17b'.split()]+['ms7e/t10_e1','ms7e/t23_e1','nowin/a01','nowin/a15','lpc8/c06a','mirror9/t13']
FAITH=['faith/'+x for x in 'a09_2 a09_3 a09_4 a09_6 a22_1 a22_2 a22_3 a22_4 a22_5 a22_6'.split()]
tag,secs=sys.argv[1],sys.argv[2].split(',')
insts=[]
for x in sys.argv[3].split(','):
    insts+= STD if x=='STD' else FAITH if x=='FAITH' else [x]
bins=sys.argv[4:]
NJ=int(os.environ.get('NJ','2'))
def inst_path(i):
    if i.startswith('faith/'): return ROOT+'/claude-v8/faith/copies/'+i[6:]+'.in'
    return ROOT+'/benchmarks/'+i+'.in'
def run(b,i,s):
    parts=b.split(','); exe=parts[0]; env=dict(os.environ); env['ROUTE_SECONDS']=s
    for p in parts[1:]:
        k,v=p.split('=',1); env[k]=v
    out=SP+'/%s_%d_%s_%s.out'%(tag,bins.index(b),i.replace('/','_'),s)
    with open(inst_path(i)) as fi, open(out,'w') as fo:
        r=subprocess.run([exe],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',inst_path(i),out],capture_output=True,text=True).stdout
    pts=-1
    for line in sc.split('\n'):
        if line.startswith('points:'): pts=float(line.split()[1])
    os.remove(out)
    return pts
jobs=[(b,i,s) for i in insts for s in secs for b in bins]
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
for i in insts:
    P('  %-14s'%i,' '.join('%.4f'%st.mean([res[(b,i,s)] for s in secs]) for b in bins))
base=bins[0]
fams={}
for i in insts: fams.setdefault(i.split('/')[0],[]).append(i)
for b in bins[1:]:
    out=[]
    for fn,fl in list(fams.items())+([('ALL',insts)] if len(fams)>1 else []):
        d=[100*(res[(b,i,s)]/res[(base,i,s)]-1) if res[(base,i,s)]>0 else 0 for i in fl for s in secs]
        se=st.stdev(d)/math.sqrt(len(d)) if len(d)>1 else 0
        out.append('%s %+.3f%% se %.3f (%d/%d)'%(fn,st.mean(d),se,sum(x>0 for x in d),len(d)))
    P('  %s vs B0: '%(b.replace(D+'/',''))+' | '.join(out))
