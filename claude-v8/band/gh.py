#!/usr/bin/env python3
# gh.py TAG [ENV=V ...] : ghost test on all copies with a w16 ref. W1 pinned beam (bd), H = w16 answer forced alive, L = w1 tracked.
# Reports per copy: #levels H had to be forced (FORCEH = H not selected by the beam's own rule), output == H?, points.
import sys,os,subprocess,concurrent.futures as cf
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; C=ROOT+'/claude-v8/construct'; D=ROOT+'/claude-v8/band'
TMP='/private/tmp/claude-501/s/849706899537/scratchpad/bruns'
P={l.split()[0]:l.split() for l in open(C+'/params.txt') if l.strip()}
INST=[i for i in P if os.path.exists(C+'/ref/%s_w16.out'%i)]
if 'GI' in os.environ: INST=os.environ['GI'].split(',')
tag=sys.argv[1]; envs=dict(a.split('=',1) for a in sys.argv[2:]); BIN=os.environ.get('BIN',D+'/bd')
def run(i):
    _,lam,g,W,path=P[i]; log='%s/logs/%s_%s.glog'%(D,i,tag); out='%s/gh_%s_%s.out'%(TMP,i,tag)
    W=str(int(round(int(W)*float(envs.get('WMUL','1')))));env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=W,CLAM=lam,CG=g,GREF=C+'/ref/%s_w16.out'%i,GREFL=C+'/ref/%s_w1.out'%i,GLOG=log); env.update(envs)
    with open(ROOT+'/'+path+'.in') as fi, open(out,'w') as fo: subprocess.run([BIN],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=env)
    fh=sum(1 for l in open(log) if l.startswith('FORCEH')); fl=sum(1 for l in open(log) if l.startswith('FORCEL'))
    lost=sum(1 for l in open(log) if l.startswith('LOST 0'))
    sameH=open(out).read().split()==open(C+'/ref/%s_w16.out'%i).read().split()
    sc=subprocess.run([ROOT+'/bin/local_scorer',ROOT+'/'+path+'.in',out],capture_output=True,text=True).stdout
    pts=next((float(l.split()[1]) for l in sc.split('\n') if l.startswith('points:')),float('nan'))
    os.remove(log) if os.environ.get('KEEPLOG')!='1' else None
    return i,fh,fl,lost,sameH,pts
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','3'))) as ex: R=list(ex.map(run,INST))
line='GH %-16s env=%s | forcedH total %d | forcedL total %d | out==H %d/%d | %s'%(tag,envs,sum(r[1] for r in R),sum(r[2] for r in R),sum(r[4] for r in R),len(R),' '.join('%s:%d/%d%s'%(r[0],r[1],r[2],'' if r[4] else '*') for r in R))
print(line); open(D+'/gh_results.txt','a').write(line+'\n')
