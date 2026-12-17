#!/usr/bin/env python3
# tim.py [-r REPS] [-i inst,inst] [-j JOBS] BIN_A BIN_B ... : interleaved FIXW timing (A,B,..,A,B,.. per rep), median of REPS per instance.
# prints per-instance median beam time FBT and PROF phases, ratio A/X (speed-up of X over A), geomean dense/sparse/all.
import sys,subprocess,os,statistics as st,math,argparse,concurrent.futures as cf
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
ap=argparse.ArgumentParser();ap.add_argument('-r',type=int,default=3);ap.add_argument('-i',default='mirror9/t01,mirror9/t03,mirror9/t11,mirror9/t15,mirror9/t17,mirror9/t21,lp16/s10a,ms7e/t10_e1');ap.add_argument('-j',type=int,default=1);ap.add_argument('-m',default='min');ap.add_argument('bins',nargs='+')
a=ap.parse_args();ins=a.i.split(',')
def run(b,f):
    env=dict(os.environ);env['ROUTE_SECONDS']='1.85'
    p=subprocess.run([b],stdin=open(R+'/benchmarks/'+f+'.in'),capture_output=True,text=True,env=env)
    t=float([l for l in p.stderr.split('\n') if l.startswith('FBT')][0].split()[1])
    fc=[l for l in p.stderr.split('\n') if l.startswith('FBC')]
    if os.environ.get('MET','cyc')=='cyc' and fc: t=int(fc[0].split()[1])/1e9
    if os.environ.get('MET')=='ins' and fc: t=int(fc[0].split()[2])/1e9
    pf=[l for l in p.stderr.split('\n') if l.startswith('PROF')]
    pf=[float(x) for x in pf[0].split()[1:5]] if pf else [0,0,0,0]
    return t,pf
res={(b,f):[] for b in a.bins for f in ins}
jobs=[(b,f) for r in range(a.r) for f in ins for b in (a.bins if r%2==0 else a.bins[::-1])]
with cf.ThreadPoolExecutor(a.j) as ex:
    futs=[(j,ex.submit(run,*j)) for j in jobs]
    for j,fu in futs: res[j].append(fu.result())
geo={b:{'d':[],'s':[]} for b in a.bins}
for f in ins:
    line=f.split('/')[-1].ljust(8)
    AG=min if a.m=='min' else st.median
    t0=AG(x[0] for x in res[(a.bins[0],f)])
    for b in a.bins:
        ts=[x[0] for x in res[(b,f)]];t=AG(ts);ph=[AG(x[1][k] for x in res[(b,f)]) for k in range(4)]
        line+=' | %s %.3f x%.3f [%s]'%(os.path.basename(b)[:10],t,t0/t,' '.join('%.3f'%v for v in ph))
        geo[b]['s' if ('s10' in f or 't10' in f or 'gs' in f) else 'd'].append(math.log(t0/t))
    print(line)
for b in a.bins:
    d,s=geo[b]['d'],geo[b]['s'];al=d+s
    g=lambda v:math.exp(sum(v)/len(v)) if v else float('nan')
    print('%-14s geo dense x%.3f sparse x%.3f all x%.3f'%(os.path.basename(b),g(d),g(s),g(al)))
