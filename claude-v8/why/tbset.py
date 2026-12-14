# tbset.py LABEL NW TAILLEN W [VAR=VAL...] : run tailbeam on the 9 sparse orders in scratch tb/ (D0 = n - TAILLEN); print mean gain %, mean cpu, per-test gains; append to tb_results.txt
import sys, os, subprocess, re
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; S='/private/tmp/claude-501/s/186097679983/scratchpad/why'
label=sys.argv[1]; NW=int(sys.argv[2]); TL=int(sys.argv[3]); W=sys.argv[4]; env=dict(a.split('=',1) for a in sys.argv[5:])
tests=os.environ.get('TBTESTS','sp11/t10,sp11/t23,sp11/t30,sp11/t31,sp11/t41,sp11/t42,sp11/t43,sp11/t44,nw9/s10').split(',')
def run(t):
    inst=ROOT+'/benchmarks/'+t+'.in'; ordf=os.environ.get('TBDIR',S+'/tb')+'/'+t.replace('/','_')+'.ord'; n=int(open(inst).readline().split()[0])
    out=S+'/tbs_%s_%d.out'%(t.replace('/','_'),os.getpid()); e=dict(os.environ); e.update(env)
    with open(out,'w') as fo: r=subprocess.run([ROOT+'/claude-v8/why/tailbeam',inst,ordf,str(n-TL),W],stdout=fo,stderr=subprocess.PIPE,text=True,env=e)
    line=r.stderr.strip().split('\n')[-1]
    sc=float(subprocess.run([ROOT+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()[1])
    s0=float(subprocess.run([ROOT+'/bin/local_scorer',inst,ordf],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()[1])
    keep=os.environ.get('KEEP')
    if keep:
        os.makedirs(keep,exist_ok=True); import shutil; shutil.copy(out, keep+'/'+t.replace('/','_')+'.ord')
    os.remove(out); cpu=float(re.search(r'cpu ([\d.]+)',line).group(1)); bb=float(re.search(r'beam-best ([\d.]+)',line).group(1))
    return t,100*(sc/s0-1),cpu,100*(bb/s0-1)
with ThreadPoolExecutor(NW) as ex: res=list(ex.map(run,tests))
g=[r[1] for r in res]; c=[r[2] for r in res]; raw=[r[3] for r in res]
line='%-18s tail %d W %s %s | mean gain %+.3f %% (raw beam %+.3f %%) | mean cpu %.2f s | '%(label,TL,W,' '.join('%s=%s'%kv for kv in env.items()),sum(g)/len(g),sum(raw)/len(raw),sum(c)/len(c))+' '.join('%s %+.2f'%(r[0].split('/')[1],r[1]) for r in res)
print(line); open(ROOT+'/claude-v8/why/tb_results.txt','a').write(line+'\n')
