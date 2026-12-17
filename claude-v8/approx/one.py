#!/usr/bin/env python3
# one.py BIN INST [ENV=V ...] : one pinned-width run (params from band/params.txt; CW=W1*WM) -> points, beam cpu (AXT), stderr tail
import sys,os,subprocess
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; TMP='/private/tmp/claude-501/s/849706899537/scratchpad/ax'
os.makedirs(TMP,exist_ok=True)
P={l.split()[0]:l.split() for l in open(ROOT+'/claude-v8/band/params.txt') if l.strip()}
b,i=sys.argv[1],sys.argv[2]; envs=dict(a.split('=',1) for a in sys.argv[3:])
_,lam,g,W,path=P[i]; w=int(int(W)*float(envs.pop('WM','1')))
env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=str(w),CLAM=lam,CG=g,AXT='1'); env.update(envs)
out=TMP+'/one_%s_%s.out'%(os.path.basename(b),i)
r=subprocess.run([b],stdin=open(ROOT+'/'+path+'.in'),stdout=open(out,'w'),stderr=subprocess.PIPE,text=True,env=env)
sc=subprocess.run([ROOT+'/bin/local_scorer',ROOT+'/'+path+'.in',out],capture_output=True,text=True).stdout
pts=[l for l in sc.split('\n') if l.startswith('points:')]
print(i,'W',w,pts,'|',' '.join(l for l in r.stderr.split('\n') if l.startswith('AXT') or l.startswith('PHASE') or l.startswith('GEN')))
if envs.get('AXS'): print('\n'.join(l for l in r.stderr.split('\n') if not l.startswith('AXT'))[-2500:])
