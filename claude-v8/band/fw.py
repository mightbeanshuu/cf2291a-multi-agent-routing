#!/usr/bin/env python3
# fw.py TAG SET BIN [ENV=V ...]  -- equal-WIDTH test: pinned width W1*m (m in MULTS), lam/Gest pinned (params.txt); raw beam output.
# baseline = BASEBIN (default ./dk, no env) cached in fwcache.json. Reports mean % vs baseline per instance (avg over m), se over instances.
import sys,os,json,subprocess,concurrent.futures as cf,statistics as st,math
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/band'; ROOT=D.rsplit('/claude-v8',1)[0]
TMP='/private/tmp/claude-501/s/849706899537/scratchpad/bruns'
P={l.split()[0]:l.split() for l in open(D+'/params.txt') if l.strip()}
SETS={'dense':'t01 t03 t11 t15 t17 t21 f01 f02 f04 f05 f08 f11 f12 f14 f18 f21 f25'.split(),'sparse':'s10a t10_e1 s23a t23_e1'.split()}
SETS['sp12']=SETS['sparse']+'s10b s23b t10_e2 t23_e2 gs10a_.05 gs23a_.05 t10 t23'.split()
SETS['all']=SETS['dense']+SETS['sparse']
MULTS=[float(x) for x in os.environ.get('MULTS','0.85,1.0,1.15').split(',')]
tag,setn,bin_=sys.argv[1],sys.argv[2],sys.argv[3]; envs=dict(a.split('=',1) for a in sys.argv[4:])
insts=SETS[setn] if setn in SETS else setn.split(',')
NJ=int(os.environ.get('NJ','3')); SCALE=float(os.environ.get('WSCALE','1'))
VS=float(os.environ.get('VSCALE','1'))
def run(b,envd,i,m,vs=1.0):
    _,lam,g,W,path=P[i]; w=max(200,int(round(int(W)*m*SCALE*vs)))
    env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=str(w),CLAM=lam,CG=g); env.update(envd)
    if 'CLAMX' in envd: env['CLAM']=str(float(lam)*float(envd['CLAMX']))
    out='%s/fw_%s_%s_%s_%.2f_%.2f.out'%(TMP,os.path.basename(b),'_'.join('%s%s'%kv for kv in sorted(envd.items())),i,m,vs)
    with open(ROOT+'/'+path+'.in') as fi, open(out,'w') as fo: subprocess.run([b if b.startswith('/') else D+'/'+b],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',ROOT+'/'+path+'.in',out],capture_output=True,text=True).stdout
    for line in sc.split('\n'):
        if line.startswith('points:'): return float(line.split()[1])
    return float('nan')
cache_f=D+'/fwcache.json'; cache=json.load(open(cache_f)) if os.path.exists(cache_f) else {}
BB=os.environ.get('BASEBIN','dk')
key=lambda i,m:'%s|%s|%.3f|%s'%(BB,i,m,SCALE)
jobs=[('b',i,m) for i in insts for m in MULTS if key(i,m) not in cache]+[('v',i,m) for i in insts for m in MULTS]
res={}
with cf.ThreadPoolExecutor(NJ) as ex:
    fut={ex.submit(run,BB if k=='b' else bin_,{} if k=='b' else envs,i,m,1.0 if k=='b' else VS):(k,i,m) for k,i,m in jobs}
    for f in cf.as_completed(fut): res[fut[f]]=f.result()
for (k,i,m),v in res.items():
    if k=='b': cache[key(i,m)]=v
json.dump(cache,open(cache_f,'w'),indent=0)
pc={i:st.mean(100*(res[('v',i,m)]/cache[key(i,m)]-1) for m in MULTS) for i in insts}
xs=list(pc.values()); se=st.stdev(xs)/math.sqrt(len(xs)) if len(xs)>1 else float('nan')
line='FW %-14s set=%s bin=%s env=%s mults=%s scale=%s vscale=%s: mean %+.3f %% se %.3f wins %d/%d | %s'%(tag,setn,bin_,envs,MULTS,SCALE,VS,st.mean(xs),se,sum(x>0 for x in xs),len(xs),' '.join('%s%+.2f'%(i,pc[i]) for i in insts))
print(line); open(D+'/fw_results.txt','a').write(line+'\n')
