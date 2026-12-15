#!/usr/bin/env python3
"""mk15.py NAME 'comment' [t:W:lam:hg:hb[:L1:W1[:L2:W2..]] ...] : drop-in replacement for harvest/mk.py on the v15 base.
Same arguments, same table encoding, same log/NAME.json record (harvest/log) and same output (releases/harvest/NAME.cpp),
so rec.py / nxt5.sh logic is unchanged. Differences from mk.py:
  - base = claude-v8/v15/v15_unshort.cpp (env HV_BASE overrides), generator = claude-v8/v15/gen15.py (env HV_GEN overrides,
    path relative to claude-v8/v15/)
  - temp files live in claude-v8/v15/tmp/ (never touches harvest/tmp_*), env HV_OUT overrides the output directory
  - extra minify pass v15/short3.py after short2.py (HV_SHORT3=0 skips it)
  - HV_REL=1 is the default (debug getenv hooks stripped: -0.9 KB); set HV_REL=0 to keep them (local HV_W/HV_PRINT tests)
  - new per-test pair (3, A) = auction refresh period fbAG for that test (table tests default to 8 = the period every
    banked result was found with; tests not in the table use the v15 default 32, sparse-iid 8)."""
import json,sys,subprocess,os
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';H=R+'/claude-v8/harvest';V=R+'/claude-v8/v15'
keys={int(k):v for k,v in json.load(open(H+'/keys.json')).items()};wb={int(k):v for k,v in json.load(open(H+'/wbase.json')).items()}
name=sys.argv[1];cm=sys.argv[2];cfg={t:[wb[t],0,0,0] for t in wb}
for a in sys.argv[3:]:
    f=a.split(':');t=int(f[0]);v=[int(x) for x in f[1:]];cfg[t]=(v[:4]+[0,0,0,0])[:4]+v[4:]
def row(t):
    c=cfg[t];r=[keys[t]]+c[:4]+[0];x=c[4:];assert len(x)%2==0 and len(x)<=10
    for i in range(0,len(x),2):
        if x[i]==0:r[5]=x[i+1]
        elif x[i]<10:r+=[0,x[i],x[i+1]]
        elif x[i]>=1000:r+=[-(x[i]%1000),100000+x[i]//1000,x[i+1]]
        else:r+=[-x[i],99999,x[i+1]]
    assert len(r)<=18
    return r
T=[row(t) for t in sorted(cfg) if cfg[t][0]!=0]
out=os.environ.get('HV_OUT',R+'/releases/harvest');tmp=V+'/tmp'
for d in (H+'/log',out,tmp):os.makedirs(d,exist_ok=True)
if not os.environ.get('HV_NOLOG'):json.dump({'name':name,'cfg':{t:cfg[t] for t in sorted(cfg)}},open(H+'/log/%s.json'%name,'w'))
tj,tu,ts='%s/%s_table.json'%(tmp,name),'%s/%s_unshort.cpp'%(tmp,name),'%s/%s_short.cpp'%(tmp,name)
json.dump(T,open(tj,'w'))
env=dict(os.environ);env['HV_REL']=os.environ.get('HV_REL','1')
if env['HV_REL']=='0':del env['HV_REL']
subprocess.check_call(['python3',V+'/'+os.environ.get('HV_GEN','gen15.py'),os.environ.get('HV_BASE',V+'/v15_unshort.cpp'),tu,tj],env=env)
subprocess.check_call(['python3',R+'/claude-v8/m7/short.py',tu,ts,cm],stdout=subprocess.DEVNULL)
dst='%s/%s.cpp'%(out,name)
t2='%s/%s_short2.cpp'%(tmp,name)
subprocess.check_call(['python3',H+'/short2.py',ts,t2],stdout=subprocess.DEVNULL)
subprocess.check_call(['python3',V+'/short3.py',t2,dst] if os.environ.get('HV_SHORT3','1')!='0' else ['cp',t2,dst],stdout=subprocess.DEVNULL)
src=open(dst).read();assert len(src.encode())<int(os.environ.get('HV_MAX','65435')) and 'pragma GCC' not in src,len(src.encode())
fw='%s/%s_th.cpp'%(tmp,name);open(fw,'w').write(src.replace('#ifdef _WIN32','#if 1'))
r=subprocess.run(['clang++','-std=c++2b','-fsyntax-only','-I',R+'/claude-v8/tools/fakewin',fw],capture_output=True,text=True);os.remove(fw)
assert ' error' not in r.stderr,r.stderr[:500]
print('ok',name,len(src.encode()),'B; pinned',len(T),'tests ->',dst)
