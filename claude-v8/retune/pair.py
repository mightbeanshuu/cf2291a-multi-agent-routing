#!/usr/bin/env python3
# pair.py TAG "A-spec" "B-spec" SEEDS INST... : A and B run concurrently (exactly 2 solver processes) per (instance, seed).
# spec = "BIN [K=V ...]" (BIN relative to retune/bin). Env MODE: judge (default; limit 4.75 in source, ROUTE_TS = per-test judge/local ratio)
#   | s185 (ROUTE_SECONDS=1.85, TS 1) | s475 (ROUTE_SECONDS=4.75, TS 1). Appends "inst seed a b" to res/TAG.txt, deletes outputs.
import sys,os,subprocess,re
D='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';F=D+'/claude-v8/retune'
RAT={1:3.07,2:2.98,3:2.59,4:2.92,5:3.14,6:2.64,8:3.12,9:2.67,10:2.10,11:2.64,12:2.12,14:2.30,15:1.85,16:2.23,17:2.11,18:1.97,19:2.23,21:2.67,22:2.59,23:2.29,25:2.34}
def ts(path):
    b=os.path.basename(path);m=re.match(r'[a-z]*?(\d\d)',b)
    return RAT.get(int(m.group(1)),2.59) if m else 2.59
def spec(s):
    t=s.split();env={k:v for k,v in (x.split('=',1) for x in t[1:])};return F+'/bin/'+t[0],env
tag,sa,sb,seeds=sys.argv[1],sys.argv[2],sys.argv[3],sys.argv[4].split(',');insts=sys.argv[5:]
mode=os.environ.get('MODE','judge');os.makedirs(F+'/out',exist_ok=True)
ba,ea=spec(sa);bb,eb=spec(sb)
res=open(F+'/res/'+tag+'.txt','a')
def score(inst,out):
    r=subprocess.run([D+'/bin/local_scorer',inst,out],capture_output=True,text=True).stdout
    m=re.search(r'points:\s*([0-9.]+)',r);return float(m.group(1)) if m else 0.0
for s in seeds:
    for inst in insts:
        base={k:v for k,v in os.environ.items() if not k.startswith('ROUTE_')};base['ROUTE_SEED']=s
        if mode=='judge':base['ROUTE_TS']=base['ROUTE_CLOCK']=str(ts(inst))
        elif mode=='u255':base['ROUTE_TS']=base['ROUTE_CLOCK']='2.55'
        elif mode=='s185':base['ROUTE_SECONDS']='1.85'
        elif mode=='s475':base['ROUTE_SECONDS']='4.75'
        nm=os.path.basename(inst)[:-3];oa=F+'/out/%s_%s_%s_a.out'%(tag,nm,s);ob=oa[:-5]+'b.out'
        pa=subprocess.Popen([ba],stdin=open(inst),stdout=open(oa,'w'),stderr=subprocess.DEVNULL,env={**base,**ea})
        pb=subprocess.Popen([bb],stdin=open(inst),stdout=open(ob,'w'),stderr=subprocess.DEVNULL,env={**base,**eb})
        pa.wait();pb.wait()
        a=score(inst,oa);b=score(inst,ob);os.remove(oa);os.remove(ob)
        res.write('%s %s %.6f %.6f\n'%(nm,s,a,b));res.flush()
