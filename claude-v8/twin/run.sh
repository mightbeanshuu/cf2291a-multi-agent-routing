#!/bin/bash
# run.sh NAME "ENV=.. ENV=.." "inst list (lp16 names or m9:tNN)" [SEED] [BIN]  -> appends line to LOG.md and res.txt
cd /Users/mac/Desktop/codeforces-2291A-multi-agent-routing
name=$1; envs=$2; insts=${3:-"t01a t15a s10a s23a c06a t17a"}; seed=${4:-1}; bin=${5:-claude-v8/twin/twin}
mkdir -p claude-v8/twin/out/$name
for f in $insts; do echo $f; done | xargs -P 3 -I{} claude-v8/twin/one.sh $name {} $seed $bin $envs
python3 - "$name" "$insts" "$seed" "$envs" <<'PY'
import sys,re
name,insts,seed,envs=sys.argv[1],sys.argv[2].split(),sys.argv[3],sys.argv[4]
ch={}
for l in open('claude-v8/canneal/champ/'+'x' if False else '/dev/null'): pass
import glob,os
for f in glob.glob('claude-v8/canneal/champ/lp16_*_s1_c2.55.ord.score'):
    a,b=open(f).read().split(); ch[a]=float(b)
for f in glob.glob('claude-v8/twin/champ/*.score'):
    a,b=open(f).read().split(); ch[a]=float(b)
tot=0;ctot=0;parts=[];diag=[]
for f in insts:
    k=f.replace(':','_'); base='claude-v8/twin/out/%s/%s_s%s'%(name,k,seed)
    try: s=float(open(base+'.score').read())
    except: s=0.0
    e=open(base+'.err').read()
    m=re.search(r'cB ([\d.]+) Gpl ([\d.]+) E ([\d.]+) mdisp ([\d.]+) maxdisp (\d+) Mprop/s ([\d.]+)',e)
    c=ch.get(f.replace('m9:','m9_'),None)
    tot+=s
    if c: ctot+=c; parts.append('%s %.3f(%+.2f%%)'%(f,s,100*(s/c-1)))
    else: parts.append('%s %.3f'%(f,s))
    if m: diag.append('%s cB%s G%s E%s md%s mx%s %sM/s'%((f,)+m.groups()))
line='- %s s%s [%s]: sum %.3f vs champ %.3f (%+.3f%%) | %s\n  diag: %s'%(name,seed,envs,tot,ctot,100*(tot/ctot-1) if ctot else 0,' '.join(parts),' | '.join(diag))
print(line)
open('claude-v8/twin/LOG.md','a').write(line+'\n')
PY
