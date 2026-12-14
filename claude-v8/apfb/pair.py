#!/usr/bin/env python3
# pair.py TAG "A-spec" "B-spec" SEEDS INST... : A and B run concurrently (exactly 2 solver processes), ROUTE_CLOCK=2.55, limit 4.75.
# spec = "BIN [K=V ...]" (BIN relative to apfb/bin). Appends "inst seed a b" to res/TAG.txt, deletes outputs.
import sys,os,subprocess,re
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';F=D+'/claude-v8/apfb'
def spec(s):
    t=s.split();env={'ROUTE_'+k:v for k,v in (x.split('=',1) for x in t[1:])};return F+'/bin/'+t[0],env
tag,sa,sb,seeds=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4].split(',');insts=sys.argv[5:]
ba,ea=spec(sa);bb,eb=spec(sb)
res=open(F+'/res/'+tag+'.txt','a')
def score(inst,out):
    r=subprocess.run([D+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout
    m=re.search(r'points:\s*([0-9.]+)',r);return float(m.group(1)) if m else 0.0
for s in seeds:
    for inst in insts:
        base={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')};base['ROUTE_SEED']=s;base['ROUTE_CLOCK']='2.55'
        nm=os.path.basename(inst)[:-3];oa=F+'/out/%s_%s_%s_a.out'%(tag,nm,s);ob=oa[:-5]+'b.out'
        pa=subprocess.Popen([ba],stdin=open(inst),stdout=open(oa,'w'),stderr=subprocess.DEVNULL,env={**base,**ea})
        pb=subprocess.Popen([bb],stdin=open(inst),stdout=open(ob,'w'),stderr=subprocess.DEVNULL,env={**base,**eb})
        pa.wait();pb.wait()
        a=score(inst,oa);b=score(inst,ob);os.remove(oa);os.remove(ob)
        res.write('%s %s %.6f %.6f\n'%(nm,s,a,b));res.flush()
