#!/usr/bin/env python3
# tim2.py [-r REPS] [-i insts] [-j J] BIN... : interleaved FIXW runs; per instance MIN over reps of wall beam time (FBT) and of beam cycles (FBC);
# prints ratio base/X for both metrics + instructions; geomeans dense/sparse/all.
import sys,subprocess,os,math,argparse,concurrent.futures as cf
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
ap=argparse.ArgumentParser();ap.add_argument('-r',type=int,default=5);ap.add_argument('-i',default='mirror9/t01,mirror9/t03,mirror9/t15,mirror9/t21,lp16/s10a,ms7e/t10_e1');ap.add_argument('-j',type=int,default=1);ap.add_argument('bins',nargs='+')
a=ap.parse_args();ins=a.i.split(',')
def run(b,f):
    env=dict(os.environ);env['ROUTE_SECONDS']='1.85'
    p=subprocess.run([b],stdin=open(R+'/benchmarks/'+f+'.in'),capture_output=True,text=True,env=env)
    t=float([l for l in p.stderr.split('\n') if l.startswith('FBT')][0].split()[1])
    c,i=[int(x) for x in [l for l in p.stderr.split('\n') if l.startswith('FBC')][0].split()[1:3]]
    return t,c/1e9,i/1e9
res={(b,f):[] for b in a.bins for f in ins}
jobs=[(b,f) for r in range(a.r) for f in ins for b in (a.bins if r%2==0 else a.bins[::-1])]
with cf.ThreadPoolExecutor(a.j) as ex:
    futs=[(j,ex.submit(run,*j)) for j in jobs]
    for j,fu in futs: res[j].append(fu.result())
G={b:[[],[],[],[],[],[]] for b in a.bins}
for f in ins:
    sp='s10' in f or 't10' in f or 'gs' in f or 's23' in f or 't23' in f
    m0=[min(x[k] for x in res[(a.bins[0],f)]) for k in range(3)]
    line=f.split('/')[-1].ljust(7)
    for b in a.bins:
        m=[min(x[k] for x in res[(b,f)]) for k in range(3)]
        line+=' | %s wall %.3f x%.3f cyc %.2fG x%.3f ins x%.3f'%(os.path.basename(b)[:8],m[0],m0[0]/m[0],m[1],m0[1]/m[1],m0[2]/m[2])
        for k in range(3): G[b][k+(3 if sp else 0)].append(math.log(m0[k]/m[k]))
    print(line,flush=True)
g=lambda v:math.exp(sum(v)/len(v)) if v else float('nan')
for b in a.bins:
    d=G[b]
    print('%-10s wall: dense x%.3f sparse x%.3f all x%.3f | cyc: dense x%.3f sparse x%.3f all x%.3f | ins: dense x%.3f sparse x%.3f'%(os.path.basename(b),g(d[0]),g(d[3]),g(d[0]+d[3]),g(d[1]),g(d[4]),g(d[1]+d[4]),g(d[2]),g(d[5])))
