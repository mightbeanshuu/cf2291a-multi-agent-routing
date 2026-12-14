#!/usr/bin/env python3
"""Deterministic width x config table: runs r2 with fixed widths (no time dependence) and records per-round beam scores.
usage: wtable.py TAG WLIST 'ENV=V;ENV=V' inst-glob...   (rounds = as configured, each at width W)"""
import sys,os,subprocess,re,glob,json
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
tag=sys.argv[1]; Ws=[int(x) for x in sys.argv[2].split(',')]; envs=dict(kv.split('=',1) for kv in sys.argv[3].split(';') if kv)
files=sorted(sum([glob.glob(ROOT+'/'+g) for g in sys.argv[4:]],[]))
BIN=os.environ.get('WT_BIN',ROOT+'/claude-v8/agents/review2/r2')
def run(job):
    f,W=job; e=dict(os.environ); e.update(envs)
    nr=int(envs.get('R2_ROUNDS','2'))
    e.update(ROUTE_DEBUG='1',ROUTE_SECONDS='300',R2_FBSEC='280',R2_EXIT='1',R2_W=','.join([str(W)]*nr))
    err=subprocess.run([BIN],stdin=open(f),stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,env=e).stderr.decode()
    rs=re.findall(r'round (\d+) cap=(\d+) W0=\d+ avgW=\d+ sec=([0-9.]+) score=(-?[0-9.]+)',err)
    return dict(tag=tag,inst=os.path.basename(os.path.dirname(f))+'/'+os.path.basename(f)[:-3],W=W,scores=[float(x[3]) for x in rs],secs=[float(x[2]) for x in rs])
jobs=[(f,W) for W in sorted(Ws,reverse=True) for f in files]
with ThreadPoolExecutor(int(os.environ.get('WT_P','3'))) as ex: res=list(ex.map(run,jobs))
with open(ROOT+'/claude-v8/agents/review2/results/wt_%s.jsonl'%tag,'a') as fo:
    for r in res: fo.write(json.dumps(r)+'\n')
by={}
for r in res: by.setdefault(r['inst'],{})[r['W']]=r
nr=max(len(r['scores']) for r in res)
tot={(W,i):0.0 for W in Ws for i in range(nr)}
for inst in sorted(by):
    row='%-14s'%inst
    for W in Ws:
        r=by[inst][W]
        for i in range(nr):
            v=r['scores'][i] if i<len(r['scores']) else float('nan'); tot[(W,i)]+=v; row+=' %8.4f'%v
        row+=' |'
    print(row)
print('%-14s'%'SUM'+''.join(''.join(' %8.3f'%tot[(W,i)] for i in range(nr))+' |' for W in Ws))
print('widths',Ws,'rounds per width',nr)
