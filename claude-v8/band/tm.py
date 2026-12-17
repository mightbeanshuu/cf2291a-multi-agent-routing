#!/usr/bin/env python3
# tm.py TAG [ENV=V ...]: CPU-time ratio variant/base (bd BM=0) at pinned W1 on 6 dense + 2 sparse copies (user+sys CPU via wait4).
import sys,os,subprocess,concurrent.futures as cf,statistics as st,resource
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; C=ROOT+'/claude-v8/construct'; D=ROOT+'/claude-v8/band'
P={l.split()[0]:l.split() for l in open(C+'/params.txt') if l.strip()}
INST=os.environ.get('TI','t01,t03,t11,f05,f12,f18,s10a,t23_e1').split(',')
tag=sys.argv[1]; envs=dict(a.split('=',1) for a in sys.argv[2:]); BIN=os.environ.get('BIN',D+'/bd')
def run(i,e):
    _,lam,g,W,path=P[i]; env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=W,CLAM=lam,CG=g); env.update(e)
    fi=open(ROOT+'/'+path+'.in'); p=subprocess.Popen([BIN],stdin=fi,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,env=env)
    _,_,ru=os.wait4(p.pid,0); fi.close(); return ru.ru_utime+ru.ru_stime
jobs=[(i,k) for i in INST for k in (0,1)]
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','3'))) as ex: R=dict(zip(jobs,ex.map(lambda j:run(j[0],{'BM':'0'} if j[1]==0 else envs),jobs)))
rat={i:R[(i,1)]/R[(i,0)] for i in INST}
line='TM %-16s env=%s | CPU ratio mean %.2f | %s'%(tag,envs,st.mean(rat.values()),' '.join('%s:%.2f'%(i,rat[i]) for i in INST))
print(line); open(D+'/tm_results.txt','a').write(line+'\n')
