#!/usr/bin/env python3
# fw.py TAG SET [ENV=V ...] -- equal-WIDTH quality + pinned-width beam CPU of bin/axd+ENV vs bin/axd (no env), paired & interleaved.
# pinned width W1*m (m in MULTS), lam/Gest pinned (band/params.txt); raw beam output scored. CPU = beam-phase clock() (AXT line).
# env WMV=x scales the VARIANT width only (for equal-time-at-pinned-width checks).
import sys,os,subprocess,concurrent.futures as cf,statistics as st,math,random
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/approx'; ROOT=D.rsplit('/claude-v8',1)[0]
TMP='/private/tmp/claude-501/s/849706899537/scratchpad/ax'; os.makedirs(TMP,exist_ok=True)
P={l.split()[0]:l.split() for l in open(ROOT+'/claude-v8/band/params.txt') if l.strip()}
SETS={'dense':'t01 t03 t11 t15 t17 t21 f01 f02 f04 f05 f08 f11 f12 f14 f18 f21 f25'.split(),'sparse':'s10a t10_e1 s23a t23_e1'.split(),
      'd8':'t01 t03 t11 t15 f05 f12 f18 f25'.split()}
SETS['sp8']=SETS['sparse']+'s10b s23b gs10a_.05 gs23a_.05'.split()
MULTS=[float(x) for x in os.environ.get('MULTS','0.85,1.0,1.15').split(',')]
tag,setn=sys.argv[1],sys.argv[2]; envs=dict(a.split('=',1) for a in sys.argv[3:])
BIN=os.environ.get('BIN',D+'/bin/axd'); BASE=os.environ.get('BASE',D+'/bin/axd'); WMV=float(os.environ.get('WMV','1'))
insts=SETS[setn] if setn in SETS else setn.split(',')
NJ=int(os.environ.get('NJ','3'))
def run(k,i,m):
    _,lam,g,W,path=P[i]; w=max(200,int(round(int(W)*m*(WMV if k else 1))))
    env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=str(w),CLAM=lam,CG=g,AXT='1')
    if k: env.update(envs)
    out='%s/fw_%s_%d_%s_%.2f.out'%(TMP,tag,k,i,m)
    with open(ROOT+'/'+path+'.in') as fi, open(out,'w') as fo:
        r=subprocess.run([BIN if k else BASE],stdin=fi,stdout=fo,stderr=subprocess.PIPE,text=True,env=env)
    cpu=float('nan')
    for l in r.stderr.split('\n'):
        if l.startswith('AXT') and int(l.split()[2])>=w: cpu=float(l.split()[6])
    sc=subprocess.run([ROOT+'/bin/local_scorer',ROOT+'/'+path+'.in',out],capture_output=True,text=True).stdout
    for line in sc.split('\n'):
        if line.startswith('points:'): return float(line.split()[1]),cpu
    return float('nan'),cpu
jobs=[]
for i in insts:
    for m in MULTS:
        o=[0,1]; random.shuffle(o); jobs+=[(k,i,m) for k in o]
res={}
with cf.ThreadPoolExecutor(NJ) as ex:
    fut={ex.submit(run,*j):j for j in jobs}
    for f in cf.as_completed(fut): res[fut[f]]=f.result()
pc={i:st.mean(100*(res[(1,i,m)][0]/res[(0,i,m)][0]-1) for m in MULTS) for i in insts}
cr={i:math.exp(st.mean(math.log(res[(0,i,m)][1]/res[(1,i,m)][1]) for m in MULTS)) for i in insts}
xs=list(pc.values()); se=st.stdev(xs)/math.sqrt(len(xs)) if len(xs)>1 else float('nan')
sp=math.exp(st.mean(math.log(x) for x in cr.values()))
line='FW %-12s set=%s env=%s wmv=%s: dQ %+.3f %% se %.3f wins %d/%d | speedup x%.3f | %s'%(tag,setn,envs,WMV,st.mean(xs),se,sum(x>0 for x in xs),len(xs),sp,' '.join('%s%+.2f/x%.2f'%(i,pc[i],cr[i]) for i in insts))
print(line); open(D+'/fw_results.txt','a').write(line+'\n')
