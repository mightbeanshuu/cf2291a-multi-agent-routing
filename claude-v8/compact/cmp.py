#!/usr/bin/env python3
# cmp.py BASEBIN NEWBIN [-d DIR] [-r REPS] [tests...] : run base & new concurrently (2 procs) at fixed width per test;
# reports beam-phase time ratio (FBT base/new, median of reps), max beam score delta %, peak RSS MB, hash identity.
import sys,subprocess,os,re,statistics,math,argparse
ap=argparse.ArgumentParser();ap.add_argument('a');ap.add_argument('b');ap.add_argument('-d',default='mirror7');ap.add_argument('-r',type=int,default=1);ap.add_argument('t',nargs='*')
A=ap.parse_args();R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
D=R+'/benchmarks/'+A.d;T=A.t or sorted(f[:-3] for f in os.listdir(D) if f.endswith('.in'))
def run(b,f):
    return subprocess.Popen(['/usr/bin/time','-l',b],stdin=open(f),stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,text=True)
def parse(e):
    fbt=re.findall(r'^FBT ([\d.]+)',e,re.M);fs=[float(x) for x in re.findall(r'^FS ([-\d.]+)',e,re.M)];h=re.findall(r'^FB (\S+ \S+)',e,re.M)
    rss=re.findall(r'(\d+)\s+maximum resident set size',e);return (float(fbt[0]) if fbt else None),fs,h,(int(rss[0])/2**20 if rss else 0)
lr=[];ds=[];same=0;tot=0;rows=[];calls=[]
for t in T:
    f=D+'/'+t+'.in';rat=[]
    for r in range(A.r):
        p=run(A.a,f);q=run(A.b,f);ea=p.communicate()[1];eb=q.communicate()[1]
        ta,fa,ha,ra=parse(ea);tb,fb,hb,rb=parse(eb)
        if ta and tb:rat.append(ta/tb)
    if not rat:print(t,'NOBEAM');continue
    m=statistics.median(rat);lr.append(math.log(m))
    sa=max(fa) if fa else 0;sb=max(fb) if fb else 0;d=100*(sb-sa)/sa if sa else 0;ds.append(d)
    tot+=1;same+=(ha==hb)
    cd=[100*(y-x)/x for x,y in zip(fa,fb) if x>0];calls+=cd
    print('%s FBT %.3f/%.3f x%.3f  max-score %.4f %.4f d=%+.4f%%  rss %.0f/%.0f MB %s'%(t,ta,tb,m,sa,sb,d,ra,rb,'SAME' if ha==hb else 'diff'),flush=True)
import statistics as st
se=st.stdev(calls)/len(calls)**.5 if len(calls)>1 else 0
print('CALLS %d mean d %+.4f%% +- %.4f (SE)  mean|d| %.4f%%'%(len(calls),st.mean(calls),se,st.mean(abs(x) for x in calls)))
print('TOTAL n=%d identical %d  geomean beam speedup x%.3f  mean d %+.4f%%  mean|d| %.4f%%'%(tot,same,math.exp(sum(lr)/len(lr)),sum(ds)/len(ds),sum(abs(x) for x in ds)/len(ds)))
