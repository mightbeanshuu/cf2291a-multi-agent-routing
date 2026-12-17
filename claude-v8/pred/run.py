#!/usr/bin/env python3
"""run.py TAG REPS BIN... : run every BIN on the 25-test faithful suite (suite.txt), judge-emulated
(ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55 unless SECS/CLK set), seeds 1..REPS, interleaved; append rows to runs.csv
(tag,bin,test,rep,points)."""
import sys,os,subprocess,random,concurrent.futures as cf
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';D=ROOT+'/claude-v8/pred'
SP='/private/tmp/claude-501/s/849706899537/scratchpad/pred';os.makedirs(SP,exist_ok=True)
S=[l.split() for l in open(D+'/suite.txt') if l.strip()]
tag,reps,bins=sys.argv[1],int(sys.argv[2]),sys.argv[3:]
NJ=int(os.environ.get('NJ','2'));SECS=os.environ.get('SECS','4.75');CLK=os.environ.get('CLK','2.55')
def run(b,t,p,r):
    env=dict(os.environ,ROUTE_SECONDS=SECS,ROUTE_CLOCK=CLK,ROUTE_SEED=str(r+1+int(os.environ.get('SEED0','0'))))
    out='%s/%s_%s_%s_%d.out'%(SP,tag,os.path.basename(b),t,r);ip=ROOT+'/'+p+'.in'
    with open(ip) as fi,open(out,'w') as fo:subprocess.run([b if b.startswith('/') else D+'/'+b],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip,out],capture_output=True,text=True).stdout
    for l in sc.split('\n'):
        if l.startswith('points:'):return float(l.split()[1])
    return float('nan')
jobs=[]
for r in range(reps):
    for t,p in S:
        o=bins[:];random.shuffle(o);jobs+=[(b,t,p,r) for b in o]
with cf.ThreadPoolExecutor(NJ) as ex, open(D+'/runs.csv','a') as f:
    fut={ex.submit(run,*j):j for j in jobs}
    for x in cf.as_completed(fut):
        b,t,p,r=fut[x];f.write('%s,%s,%s,%d,%.10f\n'%(tag,os.path.basename(b),t,r,x.result()));f.flush()
print('done',tag)
