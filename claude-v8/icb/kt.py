#!/usr/bin/env python3
"""kt.py TAG SEEDS VARIANTS... : variant 'hr1' or 'F:D' (icb). Writes rows tag,variant,copy,seed,points,s0,s1 to kt.csv. SECS=1.85 NJ=4 SEED0."""
import sys,os,subprocess,random,re,concurrent.futures as cf
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';D=ROOT+'/claude-v8/icb'
SP='/private/tmp/claude-501/s/849706899537/scratchpad/icb';os.makedirs(SP,exist_ok=True)
C=os.environ.get('COPIES','claude-v8/allf/f01 claude-v8/allf/f02 claude-v8/allf/f14 benchmarks/mirror9/t15 claude-v8/allf/f18 claude-v8/allf/f21 claude-v8/gap2/inst/gs10a claude-v8/gap2/inst/gs23a').split()
tag,seeds,vs=sys.argv[1],int(sys.argv[2]),sys.argv[3:]
NJ=int(os.environ.get('NJ','4'));SECS=os.environ.get('SECS','1.85');S0=int(os.environ.get('SEED0','0'))
def run(v,c,s):
    env=dict(os.environ,ROUTE_SECONDS=SECS,ROUTE_SEED=str(s+1+S0))
    if v=='hr1':b=D+'/bin/hr1'
    else:
        f,d=v.split(':');b=D+'/bin/icb';env.update(ICB_F=f,ICB_D=d,ICB_NP=os.environ.get('NP','1'))
    out='%s/%s_%s_%s_%d.out'%(SP,tag,v.replace(':','_'),os.path.basename(c),s);ip=ROOT+'/'+c+'.in'
    with open(ip) as fi,open(out,'w') as fo:er=subprocess.run([b],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env,text=True).stderr
    m=re.search(r'ICB s0 (\S+) s1 (\S+)',er);s0,s1=(m.group(1),m.group(2)) if m else ('','')
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    pt=float('nan')
    for l in sc.split('\n'):
        if l.startswith('points:'):pt=float(l.split()[1])
    return pt,s0,s1
jobs=[]
for s in range(seeds):
    for c in C:
        o=vs[:];random.shuffle(o);jobs+=[(v,c,s) for v in o]
with cf.ThreadPoolExecutor(NJ) as ex,open(D+'/kt.csv','a') as f:
    fut={ex.submit(run,*j):j for j in jobs}
    for x in cf.as_completed(fut):
        v,c,s=fut[x];pt,s0,s1=x.result();f.write('%s,%s,%s,%d,%.10f,%s,%s\n'%(tag,v,os.path.basename(c),s+S0,pt,s0,s1));f.flush()
print('done',tag)
