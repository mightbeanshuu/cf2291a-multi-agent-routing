#!/usr/bin/env python3
# ident.py BIN_A BIN_B [names] : pinned-width raw beam output (CW=W1 CLAM CG from band/params.txt, seed 1) of two diag builds; same/diff per copy
import sys,os,subprocess,concurrent.futures as cf
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';TMP='/private/tmp/claude-501/s/849706899537/scratchpad/r1m/id';os.makedirs(TMP,exist_ok=True)
P=[l.split() for l in open(ROOT+'/claude-v8/band/params.txt') if l.strip()]
A,B=sys.argv[1],sys.argv[2];names=sys.argv[3].split(',') if len(sys.argv)>3 else None
def run(b,row):
    i,lam,g,W,path=row;env=dict(os.environ,ROUTE_SECONDS='1.85',ROUTE_SEED='1',CW=W,CLAM=lam,CG=g)
    out='%s/%s_%s.out'%(TMP,os.path.basename(b),i)
    subprocess.run([b],stdin=open(ROOT+'/'+path+'.in'),stdout=open(out,'w'),stderr=subprocess.DEVNULL,env=env)
    sc=subprocess.run([ROOT+'/bin/local_scorer',ROOT+'/'+path+'.in',out],capture_output=True,text=True).stdout
    pts=[l.split()[1] for l in sc.split('\n') if l.startswith('points:')]
    return open(out).read(),(pts[0] if pts else 'nan')
rows=[r for r in P if names is None or r[0] in names]
with cf.ThreadPoolExecutor(int(os.environ.get('NJ','3'))) as ex:
    fa={r[0]:ex.submit(run,A,r) for r in rows};fb={r[0]:ex.submit(run,B,r) for r in rows}
    for r in rows:
        (oa,pa),(ob,pb)=fa[r[0]].result(),fb[r[0]].result()
        print('%-10s %s  A %s  B %s'%(r[0],'SAME' if oa==ob and oa.strip() else 'DIFF',pa,pb),flush=True)
