#!/usr/bin/env python3
# run.py RESFILE PAR < jobs ; job line: TAG BIN INST SEED ENV(k=v,k=v or -)
import sys,subprocess,os,concurrent.futures as cf
D=os.path.dirname(os.path.abspath(__file__)); I=os.path.join(D,'../speed/b3/inst'); SC=os.path.join(D,'../../bin/local_scorer')
res=sys.argv[1]; par=int(sys.argv[2])
jobs=[l.split() for l in sys.stdin if l.strip()]
def run(j):
    tag,b,inst,seed,envs=j
    env=dict(os.environ); env['SA_SEED']=seed; env['ROUTE_SEED']=seed
    if envs!='-':
        for kv in envs.split(','): k,v=kv.split('='); env[k]=v
    o=os.path.join(D,'out',f'{tag}_{inst}_{seed}.out')
    with open(os.path.join(I,inst+'.in')) as fi, open(o,'w') as fo:
        p=subprocess.run([os.path.join(D,b) if not b.startswith('/') else b],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env,text=True)
    s=subprocess.run([SC,os.path.join(I,inst+'.in'),o],capture_output=True,text=True).stdout
    pts=[l.split()[1] for l in s.splitlines() if l.startswith('points')]
    line=f"{tag} {inst} {seed} {pts[0] if pts else 'ERR'}"
    with open(os.path.join(D,res),'a') as f: f.write(line+'\n')
    return line
with cf.ThreadPoolExecutor(par) as ex:
    for l in ex.map(run,jobs): print(l,flush=True)
