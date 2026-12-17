#!/usr/bin/env python3
"""mk.py NAME 'comment' [t:W:lam:hg:hb[:L1:W1[:L2:W2..]] ...] : build releases/harvest/NAME.cpp. Unlisted pinned tests get their base width (wbase.json) and release settings.
A spec 't:0' leaves test t on the release path. Records the table in log/NAME.json."""
import json,sys,subprocess,os
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing';H=R+'/claude-v8/harvest'
keys={int(k):v for k,v in json.load(open(H+'/keys.json')).items()};wb={int(k):v for k,v in json.load(open(H+'/wbase.json')).items()}
name=sys.argv[1];cm=sys.argv[2];cfg={t:[wb[t],0,0,0] for t in wb}
for a in sys.argv[3:]:
    f=a.split(':');t=int(f[0]);v=[int(x) for x in f[1:]];cfg[t]=(v[:4]+[0,0,0,0])[:4]+v[4:]   # extras: L1,W1,L2,W2.. = width switches (L in per-mille of n)
def row(t):
    c=cfg[t];r=[keys[t]]+c[:4]+[0];x=c[4:];assert len(x)%2==0 and len(x)<=10
    for i in range(0,len(x),2):
        if x[i]==0:r[5]=x[i+1]      # pair (0, ge): Gest multiplier in percent
        elif x[i]<10:r+=[0,x[i],x[i+1]]   # pair (code, value): 1 risk weight %, 2 lookahead weight % (release 50), 3 lookahead list length (release 12)
        elif x[i]>=1000:r+=[-(x[i]%1000),100000+x[i]//1000,x[i+1]]   # pair (lam100*1000+L, W'): width switch at L per-mille that also sets the cost multiplier to lam100/100
        else:r+=[-x[i],99999,x[i+1]]
    assert len(r)<=18
    return r
T=[row(t) for t in sorted(cfg) if cfg[t][0]!=0]
os.makedirs(H+'/log',exist_ok=True);os.makedirs(R+'/releases/harvest',exist_ok=True)
json.dump({'name':name,'cfg':{t:cfg[t] for t in sorted(cfg)}},open(H+'/log/%s.json'%name,'w'))
json.dump(T,open(H+'/tmp_table.json','w'))
subprocess.check_call(['python3',H+'/'+os.environ.get('HV_GEN','gen.py'),os.environ.get('HV_BASE',R+'/claude-v8/m7/m7f_unshort.cpp'),H+'/tmp_unshort.cpp',H+'/tmp_table.json'])
subprocess.check_call(['python3',R+'/claude-v8/m7/short.py',H+'/tmp_unshort.cpp',H+'/tmp_short.cpp',cm],stdout=subprocess.DEVNULL)
subprocess.check_call(['python3',H+'/short2.py',H+'/tmp_short.cpp',R+'/releases/harvest/%s.cpp'%name])
src=open(R+'/releases/harvest/%s.cpp'%name).read();assert len(src.encode())<int(os.environ.get('HV_MAX','65000')) and 'pragma GCC' not in src
fw=R+'/claude-v8/tools/fakewin/th.cpp';open(fw,'w').write(src.replace('#ifdef _WIN32','#if 1'))
r=subprocess.run(['clang++','-std=c++2b','-fsyntax-only','-I',R+'/claude-v8/tools/fakewin',fw],capture_output=True,text=True);os.remove(fw)
assert ' error' not in r.stderr,r.stderr[:500]
print('ok',name,len(src.encode()),'B; pinned',len(T),'tests')
