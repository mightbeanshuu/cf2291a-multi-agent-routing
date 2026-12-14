# h.py CASES SEEDS TAG=ENV... : run configs (2 processes total), print score + overlap with v14s4 baseline (blocksa/out *_475_seed)
# CASES: comma list of set/case or set names ; config 'base' = v14s4 binary
import sys,os,subprocess,concurrent.futures as cf
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';A=R+'/claude-v8/asgn';BL=R+'/claude-v8/blocksa/out'
cases=[]
for c in sys.argv[1].split(','):
    if '/' in c: cases.append(tuple(c.split('/')))
    else: cases+= [(c,f[:-3]) for f in sorted(os.listdir(R+'/benchmarks/'+c)) if f.endswith('.in')]
seeds=sys.argv[2].split(',');cfgs=[]
for a in sys.argv[3:]:
    tag,_,env=a.partition('=');cfgs.append((tag,dict(x.split(':') for x in env.split()) if env else {}))
SEC=os.environ.get('SEC','4.75')
def score(inf,outf):
    r=subprocess.run([R+'/bin/local_scorer',inf,outf],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    try: return float(r.split()[-1])
    except: return 0.0
def links(f):
    try: t=open(f).read().split()
    except: return set()
    return set(zip(t,t[1:]))
def run(job):
    tag,env,(s,c),seed=job
    inf=f'{R}/benchmarks/{s}/{c}.in';outf=f'{A}/out/{tag}_{s}_{c}_{seed}.out'
    e=dict(os.environ);e.update(env);e['ROUTE_SEED']=seed;e['ROUTE_SECONDS']=SEC
    b=A+'/v14s4' if tag.startswith('base') else A+'/'+env.get('BIN','v14a')
    with open(inf) as fi,open(outf,'w') as fo,open(outf+'.err','w') as fe: subprocess.run([b],stdin=fi,stdout=fo,stderr=fe,env=e)
    sc=score(inf,outf);bl=links(f'{BL}/{s}_{c}_475_{seed}.out');me=links(outf)
    ov=len(bl&me)/max(1,len(bl))
    return job,sc,ov
jobs=[(t,e,c,sd) for sd in seeds for c in cases for (t,e) in cfgs]
res={}
with cf.ThreadPoolExecutor(int(os.environ.get('PAR','2'))) as ex:
    for job,sc,ov in ex.map(run,jobs): res[(job[0],job[2],job[3])]=(sc,ov)
bs={}
for (s,c) in cases:
    for sd in seeds: bs[(s,c,sd)]=score(f'{R}/benchmarks/{s}/{c}.in',f'{BL}/{s}_{c}_475_{sd}.out')
print('%-14s %-5s'%('case','seed')+' %9s'%'blk475'+''.join(' %16s'%t[:16] for t,_ in cfgs))
tot={t:0 for t,_ in cfgs};tb=0;fam={}
for sd in seeds:
  for (s,c) in cases:
    b=bs[(s,c,sd)];tb+=b;line='%-14s %-5s %9.4f'%(s+'/'+c,sd,b)
    for t,_ in cfgs:
        sc,ov=res[(t,(s,c),sd)];tot[t]+=sc;line+=' %9.4f(%4.0f%%)'%(sc,100*ov)
        fam.setdefault((s,t),[0,0]);fam[(s,t)][0]+=sc
    for t,_ in cfgs: fam[(s,t)][1]+=b
    print(line)
print('%-20s %9.3f'%('SUM',tb)+''.join(' %16.3f'%tot[t] for t,_ in cfgs))
for s in sorted(set(x[0] for x in cases)):
    print('%-20s'%('fam '+s)+''.join(' %s %+.3f%%'%(t,100*(fam[(s,t)][0]/fam[(s,t)][1]-1)) for t,_ in cfgs))
