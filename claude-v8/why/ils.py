# ils.py TEST SECONDS WORKERS [start=best|name] [T0=2] [lssec=0.6] : iterated perturbation + lsx polish, accept on TRUE objective (per worker chain)
import sys, os, subprocess, random, time
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from lib import *
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; S='/private/tmp/claude-501/s/186097679983/scratchpad/why'
t=sys.argv[1]; secs=float(sys.argv[2]); NW=int(sys.argv[3]); start=sys.argv[4] if len(sys.argv)>4 else 'best'
T0=sys.argv[5] if len(sys.argv)>5 else '2'; lssec=sys.argv[6] if len(sys.argv)>6 else '0.6'
inst=ROOT+'/benchmarks/nw9/%s.in'%t
if not os.path.exists(inst): inst=ROOT+'/benchmarks/m9s/%s.in'%t
I=Inst(inst); n=I.n; pd=S+'/pool/'+t
L=sorted([(float(l.split()[0]),l.split()[1]) for l in open(pd+'/index.txt') if len(l.split())==2],reverse=True)
name=L[0][1] if start=='best' else start
p0=rd(pd+'/'+name+'.out'); s0=I.stats(p0)['pts']; print('start %s %.4f'%(name,s0),flush=True)
def perturb(p,rnd):
    p=p[:]; kind=rnd.random()
    if kind<0.4:   # k random segment relocations
        for _ in range(rnd.randint(2,6)):
            L=rnd.randint(1,8); i=rnd.randint(0,n-L); seg=p[i:i+L]; del p[i:i+L]
            j=min(max(i+rnd.randint(-40,40),0),len(p)); p[j:j]=seg
    elif kind<0.7: # double bridge inside a window
        w=rnd.randint(20,80); a=rnd.randint(0,n-w); c=sorted(rnd.sample(range(a+1,a+w),3))
        p=p[:a]+p[c[1]:c[2]]+p[c[0]:c[1]]+p[a:c[0]]+p[c[2]:]
    else:          # shuffle-free window rotation: swap two adjacent blocks
        w=rnd.randint(10,60); a=rnd.randint(0,n-w); m=rnd.randint(a+1,a+w-1); p=p[:a]+p[m:a+w]+p[a:m]+p[a+w:]
    return p
def chain(w):
    rnd=random.Random(1000*w+int(time.time())); cur=p0[:]; cs=s0; best=p0[:]; bs=s0; it=0; t0=time.time()
    f_in=S+'/ils_%s_%d_%d.ord'%(t,os.getpid(),w); f_out=f_in+'.out'
    while time.time()-t0<secs:
        q=perturb(cur,rnd); open(f_in,'w').write(' '.join(str(x+1) for x in q)+'\n')
        subprocess.run('LS_INIT=%s LX_T0=%s LS_SEC=%s ROUTE_SEED=%d %s/claude-v8/lsx/bin/lsx < %s > %s 2>/dev/null'%(f_in,T0,lssec,rnd.randint(1,10**6),ROOT,inst,f_out),shell=True)
        try: r=rd(f_out)
        except: continue
        if sorted(r)!=list(range(n)): continue
        sc=I.stats(r)['pts']; it+=1
        if sc>=cs-0.0005*cs*rnd.random()*0: 
            if sc>cs: cur=r; cs=sc
        if sc>bs: bs=sc; best=r[:]; print('  w%d it %d %.0fs new best %.4f'%(w,it,time.time()-t0,bs),flush=True)
    for f in (f_in,f_out):
        try: os.remove(f)
        except: pass
    return bs,best,it
with ThreadPoolExecutor(NW) as ex: res=list(ex.map(chain,range(NW)))
bs,best,_=max(res,key=lambda x:x[0]); print('ILS end: best %.4f (start %.4f) iters %s'%(bs,s0,[r[2] for r in res]))
if bs>s0+1e-9:
    nm='ils_%d'%os.getpid(); open(pd+'/'+nm+'.out','w').write(' '.join(str(x+1) for x in best)+'\n'); open(pd+'/index.txt','a').write('%.10f %s\n'%(bs,nm))
