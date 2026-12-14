# lsset.py LABEL NW TAILLEN W [VAR=VAL...] : run lsra on the 9 sparse orders (D0 = n - TAILLEN), keep better of input/output,
# verify with ./bin/local_scorer, append a line to lsra/results.txt and lsra/LOG.md. env TBTESTS to change the set, LSBIN binary.
import sys, os, subprocess, re
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; L=ROOT+'/claude-v8/lsra'; S=L+'/scratch'
label=sys.argv[1]; NW=int(sys.argv[2]); TL=sys.argv[3]; W=sys.argv[4]; env=dict(a.split('=',1) for a in sys.argv[5:])
tests=os.environ.get('TBTESTS','sp11/t10,sp11/t23,sp11/t30,sp11/t31,sp11/t41,sp11/t42,sp11/t43,sp11/t44,nw9/s10').split(',')
BIN=os.environ.get('LSBIN',L+'/lsra')
def run(t):
    inst=ROOT+'/benchmarks/'+t+'.in'; ordf=L+'/ord/'+t.replace('/','_')+'.ord'; n=int(open(inst).readline().split()[0])
    tl=int(round(n*float(TL[1:]))) if TL.startswith('f') else int(TL)   # 'f0.6667' = fraction of n
    out=S+'/ls_%s_%d.out'%(t.replace('/','_'),os.getpid()); e=dict(os.environ); e.update(env)
    with open(out,'w') as fo: r=subprocess.run([BIN,inst,ordf,str(n-tl),W],stdout=fo,stderr=subprocess.PIPE,text=True,env=e)
    line=r.stderr.strip().split('\n')[-1]
    sc=float(subprocess.run([ROOT+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()[1])
    s0=float(subprocess.run([ROOT+'/bin/local_scorer',inst,ordf],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()[1])
    os.remove(out); cpu=float(re.search(r'cpu ([\d.]+)',line).group(1)); bb=float(re.search(r'beam-best ([\d.]+)',line).group(1))
    mm=re.search(r'\(([\d.]+)/state\)',line); eps=float(mm.group(1)) if mm else 0.0
    return t,100*(sc/s0-1),cpu,100*(bb/s0-1),eps,tl
with ThreadPoolExecutor(NW) as ex: res=list(ex.map(run,tests))
g=[r[1] for r in res]; c=[r[2] for r in res]; raw=[r[3] for r in res]
line='%-14s tail %s W %s %s | mean gain %+.3f %% (raw beam %+.3f %%) | mean cpu %.2f s | est/state %.1f | '%(label,TL,W,' '.join('%s=%s'%kv for kv in env.items()),sum(g)/len(g),sum(raw)/len(raw),sum(c)/len(c),sum(r[4] for r in res)/len(res))+' '.join('%s %+.2f'%(r[0].split('/')[1],r[1]) for r in res)
print(line); open(L+'/results.txt','a').write(line+'\n'); open(L+'/LOG.md','a').write('- RESULT '+line+'\n')
