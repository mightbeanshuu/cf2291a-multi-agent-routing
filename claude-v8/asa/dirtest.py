#!/usr/bin/env python3
# dirtest.py TAG SECS INST... : champion forward vs on mirrored instance (pre-built in asa/rev/), NJ=2
import sys,subprocess,os,concurrent.futures as cf,statistics as st
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';D=ROOT+'/claude-v8/asa';SP='/private/tmp/claude-501/s/186097679983/scratchpad/asa'
BIN=os.environ.get('BIN',D+'/champ')
tag=sys.argv[1];secs=sys.argv[2].split(',');insts=sys.argv[3:]
def rpath(i): return D+'/rev/'+i.replace('/','_')+'.in'
for i in insts:
    if not os.path.exists(rpath(i)): subprocess.run(['python3',D+'/rev.py',ROOT+'/'+i+'.in',rpath(i)])
def run(i,s,d):
    env=dict(os.environ);env['ROUTE_SECONDS']=s
    ip=ROOT+'/'+i+'.in';src=ip if d==0 else rpath(i)
    out=SP+'/dt_%s_%s_%s_%d.out'%(tag,i.replace('/','_'),s,d)
    with open(src) as fi: r=subprocess.run([BIN],stdin=fi,capture_output=True,text=True,env=env)
    a=r.stdout.split()
    if d: a=a[::-1]
    open(out,'w').write(' '.join(a)+'\n')
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    for line in sc.split('\n'):
        if line.startswith('points:'): return float(line.split()[1])
    return -1
jobs=[(i,s,d) for i in insts for s in secs for d in (0,1)]
res={}
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','2'))) as ex:
    fut={ex.submit(run,*j):j for j in jobs}
    for f in cf.as_completed(fut): res[fut[f]]=f.result()
log=open(D+'/results.txt','a')
def P(x): print(x);log.write(x+'\n');log.flush()
P('=== dirtest %s secs=%s'%(tag,secs))
for i in insts:
    f=[res[(i,s,0)] for s in secs];r=[res[(i,s,1)] for s in secs]
    P('  %-34s fwd %s  rev %s  rev-fwd %+.3f %%'%(i,' '.join('%.3f'%x for x in f),' '.join('%.3f'%x for x in r),100*(st.mean(r)/st.mean(f)-1)))
