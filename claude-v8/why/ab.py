# ab.py NAME NW SEEDS(e.g. 1,2) SET(std|sparse|all|list of inst paths comma) BIN [VAR=VAL ...] : run BIN at ROUTE_CLOCK 2.55, print per-instance mean and total; append to ab_results.txt
import sys, os, subprocess, time
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; S='/private/tmp/claude-501/s/186097679983/scratchpad/why'
name=sys.argv[1]; NW=int(sys.argv[2]); seeds=[int(x) for x in sys.argv[3].split(',')]; st=sys.argv[4]; binp=sys.argv[5]; env=dict(a.split('=',1) for a in sys.argv[6:])
STD=['nw9/d01','nw9/d14','nw9/d15','nw9/s10','nw9/s23','m9s/t01','m9s/t14','m9s/t03','m11/t10']
SETS={'std':STD,'sparse':['nw9/s10','nw9/s23','m11/t10','m11/t23'],'dense':['nw9/d01','nw9/d14','nw9/d15','m9s/t01','m9s/t14','m9s/t03']}
insts=SETS[st] if st in SETS else st.split(',')
clk=env.pop('CLK','2.55')
def run(job):
    t,seed=job; inst=ROOT+'/benchmarks/'+t+'.in'; out=S+'/ab_%s_%s_%d_%d.out'%(name,t.replace('/','_'),seed,os.getpid())
    e=dict(os.environ); e.update(env); e['ROUTE_SEED']=str(seed); e['ROUTE_CLOCK']=clk
    with open(inst) as fi, open(out,'w') as fo: subprocess.run([binp],stdin=fi,stdout=fo,stderr=subprocess.DEVNULL,env=e,cwd=ROOT)
    r=subprocess.run([ROOT+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()
    os.remove(out); return t,seed,float(r[1]) if len(r)>1 else 0.0
jobs=[(t,s) for s in seeds for t in insts]
with ThreadPoolExecutor(NW) as ex: res=list(ex.map(run,jobs))
per={t:[x[2] for x in res if x[0]==t] for t in insts}
line='%-22s %s seeds=%s | total %.3f | '%(name,' '.join('%s=%s'%kv for kv in env.items()),sys.argv[3],sum(sum(v)/len(v) for v in per.values()))+' '.join('%s %.3f'%(t.split('/')[1],sum(v)/len(v)) for t,v in per.items())
print(line); open(os.path.dirname(os.path.abspath(__file__))+'/ab_results.txt','a').write(line+'\n')
