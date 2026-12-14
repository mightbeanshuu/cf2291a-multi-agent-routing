# ctl.py LABEL NW TAILLEN CLK : control = champion re-solve of the same tail on the exact sub-instance (claude-v8/tail/sub.py), then keep the better order.
import sys, os, subprocess, time, resource
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; S=ROOT+'/claude-v8/lsra/scratch'
label=sys.argv[1]; NW=int(sys.argv[2]); TL=int(sys.argv[3]); clk=sys.argv[4]
tests=os.environ.get('TBTESTS','sp11/t10,sp11/t23,sp11/t30,sp11/t31,sp11/t41,sp11/t42,sp11/t43,sp11/t44,nw9/s10').split(',')
def score(inst,f):
    r=subprocess.run([ROOT+'/bin/local_scorer',inst,f],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()
    return float(r[1]) if len(r)>1 else 0.0
def run(t):
    inst=ROOT+'/benchmarks/'+t+'.in'; ordf=os.environ.get('TBDIR',ROOT+'/claude-v8/lsra/ord')+'/'+t.replace('/','_')+'.ord'; n=int(open(inst).readline().split()[0])
    frac=(TL-0.02)/n; assert int(n*(1-frac))==n-TL
    b=S+'/ctl_%s_%d'%(t.replace('/','_'),os.getpid())
    subprocess.run(['python3',ROOT+'/claude-v8/tail/sub.py','make',inst,ordf,str(frac),b+'.in'],check=True)
    e=dict(os.environ); e['ROUTE_SEED']='1'; e['ROUTE_CLOCK']=clk
    cmd='/usr/bin/time -p %s/claude-v8/frag/bin/k1clk < %s.in > %s.sub 2>%s.time'%(ROOT,b,b,b)
    subprocess.run(cmd,shell=True,env=e)
    cpu=0.0
    for ln in open(b+'.time'):
        a=ln.split()
        if len(a)==2 and a[0] in('user','sys'): cpu+=float(a[1])
    s0=score(inst,ordf); sc=0.0
    try:
        subprocess.run(['python3',ROOT+'/claude-v8/tail/sub.py','splice',inst,ordf,str(frac),b+'.sub',b+'.out'],check=True,capture_output=True)
        sc=score(inst,b+'.out')
    except Exception as ex: pass
    keep=os.environ.get('KEEP')
    if keep:
        os.makedirs(keep,exist_ok=True); import shutil; shutil.copy(b+'.out' if sc>s0 else ordf, keep+'/'+t.replace('/','_')+'.ord')
    for x in ('.in','.map','.sub','.time','.out'):
        try: os.remove(b+x)
        except: pass
    return t,100*(max(sc,s0)/s0-1),cpu,100*(sc/s0-1)
with ThreadPoolExecutor(NW) as ex: res=list(ex.map(run,tests))
g=[r[1] for r in res]; c=[r[2] for r in res]; raw=[r[3] for r in res]
line='%-18s tail %d CLK %s CONTROL champion re-solve | mean gain %+.3f %% (raw %+.3f %%) | mean cpu %.2f s | '%(label,TL,clk,sum(g)/len(g),sum(raw)/len(raw),sum(c)/len(c))+' '.join('%s %+.2f'%(r[0].split('/')[1],r[1]) for r in res)
print(line); open(ROOT+'/claude-v8/lsra/results.txt','a').write(line+'\n'); open(ROOT+'/claude-v8/lsra/LOG.md','a').write('- RESULT '+line+'\n')
