import sys,re,glob,os
os.chdir('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing')
name,insts,seed,envs=sys.argv[1],sys.argv[2].split(),sys.argv[3],sys.argv[4]
ch={};tw={}
for f in glob.glob('claude-v8/canneal/champ/lp16_*_s1_c2.55.ord.score'):
    a,b=open(f).read().split(); ch[a]=float(b)
for f in glob.glob('claude-v8/twin/champ/m9_t??.score'):
    a,b=open(f).read().split(); ch[a]=float(b)
for d in ('fin_lp16','fin_m9'):
    for f in glob.glob('claude-v8/twin/out/%s/*_s1.score'%d):
        k=os.path.basename(f)[:-len('_s1.score')]
        try: tw[k]=float(open(f).read())
        except: pass
tot=ctot=ttot=0;parts=[];diag=[]
for f in insts:
    k=f.replace(':','_'); base='claude-v8/lk/out/%s/%s_s%s'%(name,k,seed)
    try: s=float(open(base+'.score').read())
    except: s=0.0
    e=open(base+'.err').read()
    m=re.search(r'cB ([\d.]+) Gpl ([\d.]+) E ([\d.]+) Wpl ([\d.]+).*?\| sa ([\d.]+) desc ([\d.]+) \(imp0 (\d+)\) \| kicks (\d+) acc (\d+) imp (\d+) \| lkCalls (\d+) close (\d+) imp (\d+) depth([\d ]+)',e)
    c=ch.get(k); t=tw.get(k)
    tot+=s; ctot+=c or 0; ttot+=t or 0
    parts.append('%s %.3f(c%+.2f%% t%+.2f%%)'%(f,s,100*(s/c-1) if c else 0,100*(s/t-1) if t else 0))
    if m:
        g=m.groups()
        diag.append('%s cB%s G%s E%s W%s sa%s desc%s i0=%s k%s/%s/%s d[%s]'%(f,g[0],g[1],g[2],g[3],g[4],g[5],g[6],g[7],g[8],g[9],g[13].strip()))
line='- %s s%s [%s]: sum %.3f | vs champ %+.3f%% | vs twin %+.3f%% | %s\n  diag: %s'%(name,seed,envs,tot,100*(tot/ctot-1) if ctot else 0,100*(tot/ttot-1) if ttot else 0,' '.join(parts),' | '.join(diag))
print(line)
open('claude-v8/lk/LOG.md','a').write(line+'\n')
