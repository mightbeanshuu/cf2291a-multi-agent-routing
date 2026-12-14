# ga.py TEST SECONDS [K=6] [M=20] [deltas=10,15,25] [clock=2.55] [tag=ga] : beam-GA. child = champion on soft union-masked instance of K parents from top-M.
import sys, os, subprocess, random, time, numpy as np
from concurrent.futures import ThreadPoolExecutor
ROOT='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'; S='/private/tmp/claude-501/s/186097679983/scratchpad/why'
t=sys.argv[1]; secs=float(sys.argv[2]); K=int(sys.argv[3]) if len(sys.argv)>3 else 6; M=int(sys.argv[4]) if len(sys.argv)>4 else 20
deltas=[float(x) for x in (sys.argv[5] if len(sys.argv)>5 else '10,15,25').split(',')]; clk=sys.argv[6] if len(sys.argv)>6 else '2.55'; tag=sys.argv[7] if len(sys.argv)>7 else 'ga'
inst=ROOT+'/benchmarks/nw9/%s.in'%t
if not os.path.exists(inst): inst=ROOT+'/benchmarks/m9s/%s.in'%t
tk=open(inst).read().split(); n=int(tk[0])
S0=np.array(tk[3+4*n:3+4*n+n*n],float).reshape(n,n)
head=' '.join(tk[:3])+'\n'+''.join(' '.join(tk[3+4*i:7+4*i])+'\n' for i in range(n))
Rtxt=''.join(' '.join(tk[3+4*n+n*n+i*n:3+4*n+n*n+(i+1)*n])+'\n' for i in range(n))
rest=tk[3+4*n+2*n*n:]; m=int(rest[0]); tail=rest[0]+'\n'+''.join(rest[1+2*k]+' '+rest[2+2*k]+'\n' for k in range(m)); w=rest[1+2*m:]; tail+=''.join(w[2*i]+' '+w[2*i+1]+'\n' for i in range(n))
NOBEST=int(os.environ.get('NOBEST','1')); pd=S+'/pool/'+t
def pool():
    L=[]
    for ln in open(pd+'/index.txt'):
        a=ln.split()
        if len(a)==2:
            try: L.append((float(a[0]),a[1]))
            except: pass
    L.sort(reverse=True); D=[]
    for x in L:
        if not D or abs(D[-1][0]-x[0])>1e-7: D.append(x)
    return D
def rd(name): return [int(x)-1 for x in open(pd+'/'+name+'.out').read().split()]
cnt=[0]
def child(i):
    L=pool()[:M]; rnd=random.Random(time.time()*1000+i)
    par=[x[1] for x in rnd.sample(L[(1 if NOBEST else 0):],min(K,len(L)-1))]
    d=rnd.choice(deltas); ok=np.zeros((n,n),bool)
    for nm in par:
        p=rd(nm); ok[p[:-1],p[1:]]=True
    Sm=np.where(ok,S0,np.maximum(S0-d,0.0))
    tmp=S+'/ga_%s_%d_%d.in'%(t,os.getpid(),i)
    with open(tmp,'w') as f:
        f.write(head); f.write(''.join(' '.join('%.3f'%x for x in Sm[r])+'\n' for r in range(n))); f.write(Rtxt); f.write(tail)
    seed=rnd.randint(1,10**6); name='%s_%d_%d'%(tag,os.getpid(),i); out=pd+'/'+name+'.out'
    subprocess.run('ROUTE_SEED=%d ROUTE_CLOCK=%s %s/claude-v8/frag/bin/k1clk < %s > %s 2>/dev/null'%(seed,clk,ROOT,tmp,out),shell=True)
    os.remove(tmp)
    r=subprocess.run([ROOT+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout.strip().split('\n')[-1].split()
    sc=float(r[1]) if len(r)>1 else 0.0
    if sc>L[min(len(L)-1,M-1)][0] and all(abs(sc-x[0])>1e-7 for x in L):
        with open(pd+'/index.txt','a') as f: f.write('%.10f %s\n'%(sc,name))
    else: os.remove(out)
    return sc,d,L[0][0]
t0=time.time(); i=0; best0=pool()[0][0]; print('start best %.4f'%best0,flush=True)
NW=int(os.environ.get("NW","4"))
with ThreadPoolExecutor(NW) as ex:
    while time.time()-t0<secs:
        res=list(ex.map(child,range(i,i+NW))); i+=NW
        if i%(8*NW)==0: print('%4d s children %d best %.4f  last %s'%(time.time()-t0,i,pool()[0][0],' '.join('%.3f/%g'%(r[0],r[1]) for r in res)),flush=True)
print('end best %.4f (start %.4f)'%(pool()[0][0],best0))
