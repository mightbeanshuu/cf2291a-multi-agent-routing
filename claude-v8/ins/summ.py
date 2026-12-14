# summ.py V1 V2 ... : per-case score (mean over seeds), % vs base, adjacency overlap with base route (same case+seed)
import sys,os,glob,collections
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/ins/out'
vs=sys.argv[1:]
def rd(v,k):
    p=f'{R}/{v}/{k}'
    try: sc=float(open(p+'.sc').read().strip())
    except: sc=None
    try: od=open(p+'.out').read().split()
    except: od=None
    return sc,od
def adj(a): return set(zip(a,a[1:]))
keys=sorted(set(os.path.basename(f)[:-3] for f in glob.glob(f'{R}/base/*.sc')))
cases=collections.OrderedDict()
for k in keys: cases.setdefault(k.rsplit('-',1)[0],[]).append(k)
fam=collections.defaultdict(lambda: collections.defaultdict(float)); famov=collections.defaultdict(lambda: collections.defaultdict(list))
print('%-14s'%'case'+''.join('%22s'%v for v in vs))
for c,ks in cases.items():
    line='%-14s'%c
    for v in vs:
        tot=0;btot=0;ov=[];ok=True
        for k in ks:
            sc,od=rd(v,k); bs,bo=rd('base',k)
            if sc is None or bs is None: ok=False;break
            tot+=sc;btot+=bs
            if od and bo and len(od)>1: ov.append(len(adj(od)&adj(bo))/(len(od)-1))
        if not ok: line+='%22s'%'-';continue
        f=c.split('_')[0]; fam[f][v]+=tot; fam[f]['base']+=0; famov[f][v]+=ov
        fam[f][v+'#b']+=btot
        line+='%22s'%('%.3f %+.2f%% o%.0f'%(tot/len(ks),100*(tot/btot-1),100*sum(ov)/max(1,len(ov))))
    print(line)
for f in fam:
    line='%-14s'%('SUM '+f)
    for v in vs:
        if fam[f][v+'#b']: line+='%22s'%('%.2f %+.3f%% o%.0f'%(fam[f][v],100*(fam[f][v]/fam[f][v+'#b']-1),100*sum(famov[f][v])/max(1,len(famov[f][v]))))
    print(line)
