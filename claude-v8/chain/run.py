#!/usr/bin/env python3
# run.py TAG JOBFILE  ; jobfile lines: label|bin|ENV=V,ENV=V|inst|seed ; 2 parallel; appends to res.csv
import sys,subprocess,os,concurrent.futures as cf,time
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
SC='/private/tmp/claude-501/s/186097679983/scratchpad/chain'
os.makedirs(SC,exist_ok=True)
tag,jf=sys.argv[1],sys.argv[2]
NJ=int(os.environ.get('NJ','2'))
jobs=[l.strip().split('|') for l in open(jf) if l.strip() and not l.startswith('#')]
def ip(i): return i if i.startswith('/') else ROOT+'/benchmarks/'+i+'.in'
def run(j):
    lab,b,envs,i,s=j
    env=dict(os.environ); env['ROUTE_SEED']=s
    for p in envs.split(','):
        if p: k,v=p.split('=',1); env[k]=v
    out='%s/%s_%s_%s_%s.out'%(SC,tag,lab,i.replace('/','_'),s)
    t=time.time()
    with open(ip(i)) as fi, open(out,'w') as fo:
        r=subprocess.run([b],stdin=fi,stdout=fo,stderr=subprocess.PIPE,env=env)
    dt=time.time()-t
    sc=subprocess.run([ROOT+'/bin/local_scorer',ip(i),out],capture_output=True,text=True).stdout
    pts=-1
    for line in sc.split('\n'):
        if line.startswith('points:'): pts=float(line.split()[1])
    diag=' '.join(x for x in r.stderr.decode().split('\n') if x.startswith('BEAM') or x.startswith('CH'))[-200:]
    return '%s,%s,%s,%s,%.6f,%.1f,%s'%(tag,lab,i,s,pts,dt,diag)
with cf.ThreadPoolExecutor(NJ) as ex, open('res.csv','a') as f:
    for r in ex.map(run,jobs):
        print(r,flush=True); f.write(r+'\n'); f.flush()
